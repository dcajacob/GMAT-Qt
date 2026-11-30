// SPDX-License-Identifier: Apache-2.0
#include "PovModelInternal.hpp"
#include <algorithm>

namespace GmatQtPov {
void Parser::transform(Model &model,const QString &kind,bool leaveEnd)
{
   QScopedValueRollback<int> nested(depth,depth+1);
   if (depth>128) fail("Nesting exceeds the static mesh reader's limit.");
   expect(kind); osg::Matrixd matrix;
   if (kind=="transform") {
      expect("{");
      prepareDirectives();
      if (token.kind==Token::Word) if (const auto *named=symbol<osg::Matrixd>(token,token.text)) { matrix=*named; next(); }
      while (!closeBlock(leaveEnd)) {
         Model item;
         if (token.text!="translate" && token.text!="rotate" && token.text!="scale" && token.text!="matrix" && token.text!="transform")
            fail("Unsupported transform '"+token.text+"'.");
         const auto operation=token.text; transform(item,operation); matrix*=item.matrix;
      }
   } else if (kind=="matrix") {
      expect("<"); std::array<double,12> entries;
      for (size_t i=0;i<entries.size();++i) { if (i) expect(","); entries[i]=scalar(); }
      expect(">");
      matrix.set(entries[0],entries[1],entries[2],0,entries[3],entries[4],entries[5],0,
                 entries[6],entries[7],entries[8],0,entries[9],entries[10],entries[11],1);
   } else {
      const auto values=vectorValue(3);
      osg::Vec3d v(values[0],values[1],values[2]);
      if (kind=="translate") matrix=osg::Matrixd::translate(v);
      else if (kind=="scale") {
         // POV uses zero here to mean no scaling along that coordinate.
         for (int axis=0;axis<3;++axis) if (v[axis]==0) v[axis]=1;
         matrix=osg::Matrixd::scale(v);
      } else {
         constexpr double radians=3.14159265358979323846/180.0;
         matrix=osg::Matrixd::rotate(v.x()*radians,osg::Vec3d(1,0,0))*
                osg::Matrixd::rotate(v.y()*radians,osg::Vec3d(0,1,0))*
                osg::Matrixd::rotate(v.z()*radians,osg::Vec3d(0,0,1));
      }
   }
   osg::Matrixd inverse;
   if (!inverse.invert(matrix)) fail("A model transform must be nonsingular.");
   for (int row=0;row<4;++row) for (int column=0;column<4;++column)
      if (!std::isfinite(inverse(row,column))) fail("A model transform exceeds display precision.");
   model.matrix*=matrix;
   for (int row=0;row<4;++row) for (int column=0;column<4;++column)
      if (!std::isfinite(model.matrix(row,column))) fail("Nonfinite model transform.");
}

bool Parser::modifier(Model &model)
{
   const auto kind=token.text;
   if (kind=="translate" || kind=="rotate" || kind=="scale" || kind=="matrix" || kind=="transform") {
      transform(model,kind); return true;
   }
   if (kind=="texture" || kind=="pigment" || kind=="finish") {
      if (kind=="texture" && model.textureLayer) fail("Layered textures are unsupported.");
      if (!model.textureLayer) model.material=displayMaterial();
      model.material.overlay(materialBlock(kind));
      model.textureLayer=true;
      return true;
   }
   if (kind=="uv_mapping" || kind=="double_illuminate" || kind=="no_shadow" || kind=="hierarchy") {
      next();
      const auto *number=symbol<Tuple>(token,token.text);
      if (token.kind==Token::Number || (number && number->size()==1) ||
          (token.kind==Token::Symbol && (token.text=="(" || token.text=="!" || token.text=="+" || token.text=="-")) ||
          (token.kind==Token::Word && isNumericFunction(token.text))) scalar();
      return true;
   }
   if (kind=="uv_vectors" && model.faces.size()==1) {
      next();
      for (int i=0;i<3;++i) { if (i) expect(","); vectorValue(2); }
      return true;
   }
   if (kind=="inverse") {
      if (model.kind==Model::Kind::Patch && !model.instance)
         fail("Inverse requires a supported closed solid, not an individual triangle patch.");
      model.inverse=!model.inverse; next(); return true;
   }
   if (kind=="inside_vector") {
      next(); const auto direction=vector();
      if (std::hypot(direction.x(),direction.y(),direction.z())==0)
         fail("An inside_vector must be nonzero.");
      model.insideVector=direction; return true;
   }
   return false;
}

Node Parser::object(bool leaveEnd,bool meshTriangle)
{
   QScopedValueRollback<int> nested(depth,depth+1);
   if (depth>128) fail("Nesting exceeds the static mesh reader's limit.");
   prepareDirectives();
   if (token.kind!=Token::Word) fail("Expected an object type or identifier.");
   const auto kind=token.text; const int sourceLine=token.line; const auto sourceFile=token.file;
   if (const auto *named=symbol<Node>(token,kind)) {
      auto result=std::make_shared<Model>(); const auto prototype=*named;
      result->file=sourceFile; result->line=sourceLine;
      result->children.push_back(prototype); result->instance=true;
      result->material=prototype->material; result->textureLayer=prototype->textureLayer;
      if (!leaveEnd) next(); return result;
   }
   if (kind=="mesh2") return mesh2(leaveEnd);
   if (isFinitePrimitive(kind)) return primitive(leaveEnd);
   if (kind!="triangle" && kind!="smooth_triangle" && kind!="mesh" && !isCsgObject(kind) && kind!="object")
      fail("Unsupported object '"+kind+"'; use static meshes or supported finite primitives.");
   next(); expect("{"); auto result=std::make_shared<Model>();
   result->file=sourceFile; result->line=sourceLine;
   if (kind=="mesh") result->kind=Model::Kind::Mesh;
   else if (kind=="union") result->kind=Model::Kind::Union;
   else if (kind=="intersection") result->kind=Model::Kind::Intersection;
   else if (kind=="difference") result->kind=Model::Kind::Difference;
   else if (kind=="merge") result->kind=Model::Kind::Merge;
   if (kind=="triangle" || kind=="smooth_triangle") {
      Triangle face; face.smooth=kind=="smooth_triangle"; face.line=sourceLine; face.file=sourceFile;
      for (int i=0;i<3;++i) {
         if (i) expect(","); face.vertices[i]=vector();
         if (face.smooth) { expect(","); face.normals[i]=vector(); }
      }
      result->faces.push_back(face);
   } else if (kind=="object") result=object();
   while (!closeBlock(leaveEnd)) {
      if (token.kind==Token::End) fail("Unterminated object.");
      if (meshTriangle && token.text=="texture_list") {
         if (result->textureLayer) fail("A mesh triangle cannot combine corner textures with another material statement.");
         expect("texture_list"); expect("{");
         auto corners=std::make_shared<std::array<Material,3>>();
         for (int corner=0;corner<3;++corner) {
            if (corner) take(",");
            prepareDirectives();
            const auto *named=token.kind==Token::Word ? symbol<MaterialSymbol>(token,token.text) : nullptr;
            if (!named || named->first!="texture") fail("A mesh triangle texture list needs three declared texture identifiers.");
            (*corners)[corner]=displayMaterial(); (*corners)[corner].overlay(named->second);
            next();
         }
         expect("}");
         result->faces.front().cornerMaterials=std::move(corners);
         result->textureLayer=true;
         continue;
      }
      if (meshTriangle && result->faces.front().cornerMaterials &&
          (token.text=="texture" || token.text=="pigment" || token.text=="finish"))
         fail("A mesh triangle cannot combine corner textures with another material statement.");
      if (modifier(*result)) continue;
      if (token.text=="#") { directive(); continue; }
      if (isCsgObject(kind)) result->children.push_back(object());
      else if (kind=="mesh" && (token.text=="triangle" || token.text=="smooth_triangle")) {
         auto child=object(false,true);
         if (!child->matrix.isIdentity()) fail("Transforms belong on the mesh, not an individual mesh triangle.");
         for (auto face:child->faces) {
            control.check(); face.material.overlay(child->material); result->faces.push_back(std::move(face));
         }
      } else fail("Unsupported object modifier '"+token.text+"'.");
   }
   if (result->faces.empty() && result->children.empty() && result->kind!=Model::Kind::Empty)
      sourceError(Token{{},sourceLine,Token::Word,sourceFile},"Empty mesh object.");
   return result;
}

Node Parser::primitive(bool leaveEnd)
{
   const auto kind=token.text; const int sourceLine=token.line; const auto sourceFile=token.file;
   next(); expect("{");
   osg::Vec3d first,second;
   double firstRadius=0.0,secondRadius=0.0;
   QString spindleMode="union";
   bool radiusInverse=false;
   if (kind=="torus") {
      firstRadius=scalar(); expect(","); secondRadius=scalar();
      radiusInverse=(firstRadius<0)!=(secondRadius<0);
      if (firstRadius<0 || secondRadius<0)
         qWarning().noquote()<<sourceLocation(sourceFile,sourceLine)+": Signed torus radii toggle inversion; magnitudes set the dimensions.";
      firstRadius=std::abs(firstRadius); secondRadius=std::abs(secondRadius);
      if (!std::isfinite(firstRadius+secondRadius) || firstRadius+secondRadius>std::numeric_limits<float>::max())
         fail("Torus dimensions exceed display precision.");
      prepareDirectives();
      if (isCsgObject(token.text)) { spindleMode=token.text; next(); }
   } else {
      first=vector(); expect(",");
      if (kind=="sphere") {
         firstRadius=scalar();
         if (firstRadius<=0) fail("A sphere radius must be positive.");
      } else if (kind=="box") {
         second=vector();
         for (int axis=0;axis<3;++axis)
            if (first[axis]==second[axis]) fail("A box must have nonzero extent on every axis.");
      } else if (kind=="cylinder") {
         second=vector(); expect(","); firstRadius=secondRadius=scalar();
         if (firstRadius<=0) fail("A cylinder radius must be positive.");
      } else {
         firstRadius=scalar(); expect(","); second=vector(); expect(","); secondRadius=scalar();
         if (firstRadius<0 || secondRadius<0 || (firstRadius==0 && secondRadius==0))
            fail("Cone radii must be nonnegative, with at least one positive radius.");
      }
   }
   auto result=std::make_shared<Model>(); bool open=false;
   result->kind=Model::Kind::Primitive; result->file=sourceFile; result->line=sourceLine;
   result->inverse=radiusInverse;
   while (!closeBlock(leaveEnd)) {
      if (token.kind==Token::End) fail("Unterminated primitive.");
      if (token.text=="open" && (kind=="cylinder" || kind=="cone")) { open=true; next(); continue; }
      if (kind=="torus" && token.text=="sturm") {
         // This selects a ray-root solver in POV-Ray; display tessellation
         // has no polynomial root-solving mode, but consumes its optional flag.
         next(); const auto *number=symbol<Tuple>(token,token.text);
         if (token.kind==Token::Number || (number && number->size()==1) ||
             (token.kind==Token::Symbol && (token.text=="(" || token.text=="!" || token.text=="+" || token.text=="-")) ||
             (token.kind==Token::Word && isNumericFunction(token.text))) scalar();
         continue;
      }
      if (modifier(*result)) continue;
      if (token.text=="#") { directive(); continue; }
      fail("Unsupported "+kind+" modifier '"+token.text+"'.");
   }
   result->closed=!open;
   auto flat=[&](const osg::Vec3d &a,const osg::Vec3d &b,const osg::Vec3d &c) {
      Triangle face; face.line=sourceLine; face.file=sourceFile; face.vertices={a,b,c};
      result->faces.push_back(std::move(face));
   };
   auto smooth=[&](const osg::Vec3d &a,const osg::Vec3d &b,const osg::Vec3d &c,
                   const osg::Vec3d &na,const osg::Vec3d &nb,const osg::Vec3d &nc) {
      Triangle face; face.line=sourceLine; face.file=sourceFile; face.vertices={a,b,c};
      face.normals={na,nb,nc}; face.smooth=true;
      result->faces.push_back(std::move(face));
   };
   if (kind=="box") {
      std::array<osg::Vec3d,8> corners;
      for (int index=0;index<8;++index) for (int axis=0;axis<3;++axis)
         corners[index][axis]=(index&(1<<axis)) ? std::max(first[axis],second[axis]) : std::min(first[axis],second[axis]);
      // Each quad is counterclockwise as seen from outside in model space.
      constexpr int faces[6][4]={{0,4,6,2},{1,3,7,5},{0,1,5,4},
                                  {2,6,7,3},{0,2,3,1},{4,5,7,6}};
      for (const auto &face:faces) {
         control.check();
         flat(corners[face[0]],corners[face[1]],corners[face[2]]);
         flat(corners[face[0]],corners[face[2]],corners[face[3]]);
      }
      return result;
   }
   // Display tessellation is deterministic. Smooth normals come from the
   // analytic surface; native model transforms and instance reuse stay shared
   // with imported triangle meshes. Caps retain separate flat normals.
   constexpr int slices=64,stacks=32;
   constexpr double pi=3.14159265358979323846;
   if (kind=="torus") {
      const double major=firstRadius,minor=secondRadius;
      const bool spindle=minor>major;
      if (minor==0 || (!spindle && spindleMode=="intersection") ||
          (major==0 && spindleMode=="difference")) {
         result->kind=Model::Kind::Empty;
         if (!spindle && spindleMode=="intersection")
            qWarning().noquote()<<sourceLocation(sourceFile,sourceLine)+": Intersection spindle mode has no surface for this torus.";
         return result;
      }
      const double ratio=minor>=major ? major/minor : 1.0;
      const double tipY=minor*std::sqrt(std::max(0.0,(1-ratio)*(1+ratio)));
      // Revolve a circular section about Y. Splitting at exact axis tips
      // avoids collapsed or inverted strips in horn and spindle variants.
      auto sheet=[&](double center,double limit,bool periodic) {
         std::vector<Triangle> faces;
         struct Corner { osg::Vec3d point,normal; };
         auto corner=[&](int slice,int stack) {
            const double theta=2*pi*(slice%slices)/slices;
            const osg::Vec3d radial(std::cos(theta),0,std::sin(theta));
            if (!periodic && (stack==0 || stack==stacks)) {
               const double sign=stack==0 ? -1.0 : 1.0;
               const auto n=tipY>0 ? osg::Vec3d(0,sign,0) : radial*(-center/minor);
               return Corner{osg::Vec3d(0,sign*tipY,0),n};
            }
            const int section=periodic ? stack%stacks : stack;
            const double phi=-limit+2*limit*section/stacks;
            const double cosine=periodic && section==0 ? -1.0 : std::cos(phi);
            const double sine=periodic && section==0 ? 0.0 : std::sin(phi);
            return Corner{radial*(center+minor*cosine)+osg::Vec3d(0,minor*sine,0),
                          radial*cosine+osg::Vec3d(0,sine,0)};
         };
         auto triangle=[&](const Corner &a,const Corner &b,const Corner &c) {
            Triangle face; face.file=sourceFile; face.line=sourceLine; face.smooth=true;
            face.vertices={a.point,b.point,c.point}; face.normals={a.normal,b.normal,c.normal};
            faces.push_back(std::move(face));
         };
         for (int stack=0;stack<stacks;++stack) for (int slice=0;slice<slices;++slice) {
            control.check();
            const auto a=corner(slice,stack),b=corner(slice+1,stack);
            const auto c=corner(slice+1,stack+1),d=corner(slice,stack+1);
            if (periodic || stack>0) triangle(a,d,b);
            if (periodic || stack+1<stacks) triangle(b,d,c);
         }
         return faces;
      };
      auto outer=sheet(major,spindle ? std::acos(-ratio) : pi,major>minor);
      if (!spindle || major==0 || spindleMode=="merge") {
         result->faces=std::move(outer); return result;
      }
      auto inner=sheet(-major,std::acos(ratio),false);
      if (spindleMode=="intersection") { result->faces=std::move(inner); return result; }
      if (spindleMode=="union")
         result->solidFaces=std::make_shared<const std::vector<Triangle>>(outer);
      else for (auto &face:inner) {
         // The spindle is outside a difference's solid, while its authored
         // shading normal convention remains directed out of the spindle.
         std::swap(face.vertices[1],face.vertices[2]);
         std::swap(face.normals[1],face.normals[2]);
      }
      result->faces=std::move(outer);
      result->faces.insert(result->faces.end(),std::make_move_iterator(inner.begin()),std::make_move_iterator(inner.end()));
      return result;
   }
   if (kind=="sphere") {
      auto direction=[&](int stack,int slice) {
         if (stack==0) return osg::Vec3d(0,1,0);
         if (stack==stacks) return osg::Vec3d(0,-1,0);
         const double theta=pi*stack/stacks,phi=2*pi*(slice%slices)/slices;
         return osg::Vec3d(std::sin(theta)*std::cos(phi),std::cos(theta),std::sin(theta)*std::sin(phi));
      };
      for (int stack=0;stack<stacks;++stack) for (int slice=0;slice<slices;++slice) {
         control.check();
         const auto a=direction(stack,slice),b=direction(stack+1,slice);
         const auto c=direction(stack+1,slice+1),d=direction(stack,slice+1);
         // Do not emit collapsed triangles at either exact pole.
         if (stack>0) smooth(first+a*firstRadius,first+d*firstRadius,first+b*firstRadius,a,d,b);
         if (stack+1<stacks) smooth(first+d*firstRadius,first+c*firstRadius,first+b*firstRadius,d,c,b);
      }
      return result;
   }
   const auto displacement=second-first;
   const double height=std::hypot(displacement.x(),displacement.y(),displacement.z());
   if (!std::isfinite(height) || height==0)
      sourceError(Token{{},sourceLine,Token::Word,sourceFile},"A cylinder or cone needs distinct finite endpoints.");
   const auto axis=displacement/height;
   // Choose the least aligned coordinate axis to avoid an unstable basis.
   int referenceAxis=0;
   if (std::abs(axis.y())<std::abs(axis[referenceAxis])) referenceAxis=1;
   if (std::abs(axis.z())<std::abs(axis[referenceAxis])) referenceAxis=2;
   osg::Vec3d reference(0,0,0); reference[referenceAxis]=1;
   auto u=axis^reference; u/=std::hypot(u.x(),u.y(),u.z());
   const auto v=axis^u;
   const double radiusDifference=firstRadius-secondRadius;
   const double slant=std::hypot(height,radiusDifference);
   if (!std::isfinite(slant))
      sourceError(Token{{},sourceLine,Token::Word,sourceFile},"Primitive dimensions exceed display precision.");
   auto radial=[&](double slice) {
      const double angle=2*pi*slice/slices;
      return u*std::cos(angle)+v*std::sin(angle);
   };
   auto sideNormal=[&](const osg::Vec3d &direction) {
      return direction*(height/slant)+axis*(radiusDifference/slant);
   };
   for (int slice=0;slice<slices;++slice) {
      control.check();
      const auto r0=radial(slice),r1=radial((slice+1)%slices);
      const auto a=first+r0*firstRadius,d=first+r1*firstRadius;
      const auto b=second+r0*secondRadius,c=second+r1*secondRadius;
      const auto n0=sideNormal(r0),n1=sideNormal(r1),tipNormal=sideNormal(radial(slice+0.5));
      // A cone tip has one surface triangle, not a degenerate second face.
      if (firstRadius>0) smooth(a,d,b,n0,n1,secondRadius>0 ? n0 : tipNormal);
      if (secondRadius>0) smooth(d,c,b,firstRadius>0 ? n1 : tipNormal,n1,n0);
      if (!open) {
         if (firstRadius>0) flat(first,d,a);
         if (secondRadius>0) flat(second,b,c);
      }
   }
   return result;
}

Node Parser::mesh2(bool leaveEnd)
{
   const Token origin=token;
   const int sourceLine=token.line; const auto sourceFile=token.file; expect("mesh2"); expect("{");
   auto result=std::make_shared<Model>();
   result->kind=Model::Kind::Mesh; result->file=sourceFile; result->line=sourceLine;
   std::vector<osg::Vec3d> vertices,normals;
   std::vector<Tuple> uv;
   using Indices=std::array<int,3>;
   struct Face { Indices vertices; std::optional<Indices> textures; };
   std::vector<Face> faces;
   std::vector<Indices> normalIndices,uvIndices;
   std::vector<Material> textures;
   bool haveVertices=false,haveNormals=false,haveUv=false,haveFaces=false;
   bool haveNormalIndices=false,haveUvIndices=false,haveTextures=false;
   auto indexTuple=[&](const Tuple &tuple) {
      if (tuple.size()!=3) fail("An index tuple needs three components.");
      Indices result;
      for (int i=0;i<3;++i) {
         if (tuple[i]<0 || tuple[i]!=std::floor(tuple[i]) || tuple[i]>std::numeric_limits<int>::max()) fail("Invalid mesh index.");
         result[i]=static_cast<int>(tuple[i]);
      }
      return result;
   };
   auto indices=[&]() { return indexTuple(value()); };
   auto textureIndex=[&](const Tuple &tuple) {
      if (tuple.size()!=1 || tuple[0]<0 || tuple[0]!=std::floor(tuple[0]) ||
          tuple[0]>std::numeric_limits<int>::max()) fail("Invalid texture index.");
      return static_cast<int>(tuple[0]);
   };
   while (!closeBlock(leaveEnd)) {
      const auto part=token.text;
      if (part=="vertex_vectors" || part=="normal_vectors" || part=="uv_vectors") {
         if ((part=="vertex_vectors" && haveVertices) || (part=="normal_vectors" && haveNormals) || (part=="uv_vectors" && haveUv))
            fail("Duplicate mesh vector list.");
         next(); expect("{"); const int size=count(); take(",");
         for (int i=0;i<size;++i) {
            const auto tuple=vectorValue(part=="uv_vectors" ? 2U : 3U);
            if (part=="uv_vectors") uv.push_back(tuple);
            else (part=="vertex_vectors" ? vertices : normals).emplace_back(tuple[0],tuple[1],tuple[2]);
            if (i+1<size) expect(","); else take(",");
         }
         expect("}"); if (part=="vertex_vectors") haveVertices=true;
         if (part=="normal_vectors") haveNormals=true;
         if (part=="uv_vectors") haveUv=true;
      } else if (part=="texture_list") {
         if (haveTextures) fail("Duplicate texture list.");
         next(); expect("{"); const int size=count(); take(",");
         for (int i=0;i<size;++i) { textures.push_back(materialBlock("texture")); take(","); }
         expect("}"); haveTextures=true;
      } else if (part=="face_indices" || part=="normal_indices" || part=="uv_indices") {
         if ((part=="face_indices" && haveFaces) || (part=="normal_indices" && haveNormalIndices) || (part=="uv_indices" && haveUvIndices))
            fail("Duplicate mesh index list.");
         next(); expect("{"); const int size=count(); take(",");
         std::optional<Indices> pendingFace;
         for (int i=0;i<size;++i) {
            const auto entry=pendingFace ? *pendingFace : indices();
            pendingFace.reset();
            if (part=="face_indices") {
               Face face{entry,{}};
               if (take(",") && token.text!="}") {
                  // Parse an expression once to distinguish the next face from
                  // a texture selector. Its first token need not reveal its
                  // type (a vector function can also have a scalar .x suffix).
                  auto candidate=value();
                  if (candidate.size()==3) pendingFace=indexTuple(candidate);
                  else {
                     const int texture=textureIndex(candidate);
                     face.textures=Indices{texture,texture,texture};
                     if (take(",") && token.text!="}") {
                        candidate=value();
                        if (candidate.size()==3) pendingFace=indexTuple(candidate);
                        else {
                           const int second=textureIndex(candidate); expect(",");
                           const int third=count(); face.textures=Indices{texture,second,third};
                           take(",");
                        }
                     }
                  }
               }
               faces.push_back(face);
            } else { (part=="normal_indices" ? normalIndices : uvIndices).push_back(entry); take(","); }
         }
         if (pendingFace) fail("Too many face index entries.");
         expect("}");
         if (part=="face_indices") haveFaces=true;
         if (part=="normal_indices") haveNormalIndices=true;
         if (part=="uv_indices") haveUvIndices=true;
      } else if (!modifier(*result)) fail("Unsupported mesh2 field '"+part+"'.");
   }
   if (!haveVertices || !haveFaces || vertices.empty() || faces.empty()) sourceError(origin,"mesh2 needs vertices and faces.");
   if (normalIndices.size()>faces.size() || uvIndices.size()>faces.size()) sourceError(origin,"Too many normal or UV index entries.");
   if (!haveNormalIndices && !normals.empty() && normals.size()!=vertices.size()) sourceError(origin,"Explicit normal indices are required for this mesh.");
   for (size_t i=0;i<faces.size();++i) {
      control.check();
      Triangle face; face.line=sourceLine; face.file=sourceFile;
      for (int corner=0;corner<3;++corner) {
         const int index=faces[i].vertices[corner];
         if (size_t(index)>=vertices.size()) sourceError(origin,"Vertex index exceeds its list.");
         face.vertices[corner]=vertices[index];
      }
      if (i<normalIndices.size() || (!haveNormalIndices && !normals.empty())) {
         face.smooth=true; const auto &list=i<normalIndices.size() ? normalIndices[i] : faces[i].vertices;
         for (int corner=0;corner<3;++corner) {
            if (size_t(list[corner])>=normals.size()) sourceError(origin,"Normal index exceeds its list.");
            face.normals[corner]=normals[list[corner]];
         }
      }
      if (i<uvIndices.size()) for (const int index:uvIndices[i]) if (size_t(index)>=uv.size()) sourceError(origin,"UV index exceeds its list.");
      if (faces[i].textures) {
         const auto &indices=*faces[i].textures;
         for (const int index:indices)
            if (size_t(index)>=textures.size()) sourceError(origin,"Texture index exceeds its list.");
         if (indices[0]==indices[1] && indices[0]==indices[2]) {
            face.material=displayMaterial(); face.material.overlay(textures[indices[0]]);
         } else {
            auto corners=std::make_shared<std::array<Material,3>>();
            for (int corner=0;corner<3;++corner) {
               (*corners)[corner]=displayMaterial(); (*corners)[corner].overlay(textures[indices[corner]]);
            }
            face.cornerMaterials=std::move(corners);
         }
      }
      result->faces.push_back(std::move(face));
   }
   return result;
}

osg::Matrixd Parser::transformBlock(bool leaveEnd)
{
   Model model; transform(model,"transform",leaveEnd); return model.matrix;
}
void Parser::nextDirectiveToken()
{
   next();
   if (token.kind==Token::Symbol && token.text==";") next();
}
bool Parser::conditionalPredicate(const QString &kind,bool repeatedWhile)
{
   bool result;
   if (kind=="ifdef" || kind=="ifndef") {
      {
         QScopedValueRollback<bool> raw(rawIdentifier,true);
         next(); expect("(");
      }
      const auto identifier=identifierValue(true);
      result=identifier.has_value();
      if (kind=="ifndef") result=!result;
      next();
   } else {
      next(); expect("("); const auto predicate=expression();
      if (predicate.size()!=1) fail("A conditional directive requires a scalar predicate.");
      result=repeatedWhile ? std::abs(predicate.front())>=PovEpsilon : povTrue(predicate.front());
   }
   // Keep the closing token unread by the next stage until the chosen branch
   // is known. Advancing here could already expand an inactive include.
   if (token.kind!=Token::Symbol || token.text!=")") fail("Expected ')' after a conditional predicate.");
   return result;
}
void Parser::validateControlContext(size_t count,const std::optional<Control> &owner,const Token &origin)
{
   if (controls.size()!=count || (owner &&
       (controls.back().identity!=owner->identity || controls.back().kind!=owner->kind || controls.back().taken!=owner->taken ||
        controls.back().elseSeen!=owner->elseSeen || controls.back().labelSeen!=owner->labelSeen ||
        controls.back().selection!=owner->selection)))
      sourceError(origin,"A predicate changed its enclosing control directive.");
}
void Parser::conditional(const QString &kind,const Token &origin)
{
   if (kind=="if" || kind=="ifdef" || kind=="ifndef") {
      if (controls.size()>=200) sourceError(origin,"Control directive nesting exceeds 200 levels.");
      const size_t previousCount=controls.size();
      const std::optional<Control> owner=controls.empty() ? std::nullopt : std::optional<Control>(controls.back());
      const bool selected=conditionalPredicate(kind);
      validateControlContext(previousCount,owner,origin);
      if (controlIdentity==std::numeric_limits<quint64>::max()) sourceError(origin,"Conditional identity capacity exceeded.");
      Control frame; frame.opening=origin; frame.identity=++controlIdentity; frame.taken=selected;
      controls.push_back(std::move(frame));
      if (selected) nextDirectiveToken();
      else token=lexer.skipControl(origin,controls.size());
      return;
   }
   if (controls.empty()) sourceError(origin,"Unmatched #"+kind+" directive.");
   if (kind=="end") {
      if (controls.back().kind==ControlKind::Macro)
         sourceError(origin,"A control #end cannot close an invoking macro.");
      if (controls.back().kind==ControlKind::If || controls.back().kind==ControlKind::Switch) {
         if (controls.back().kind==ControlKind::Switch && !controls.back().labelSeen)
            sourceError(origin,"A switch must contain a case or range label.");
         controls.pop_back(); nextDirectiveToken();
      }
      else finishLoop(origin);
      return;
   }
   if (controls.back().kind==ControlKind::Switch && kind=="else") { switchDefault(origin); return; }
   if (controls.back().kind!=ControlKind::If) sourceError(origin,"Conditional branch marker is not in an if directive.");
   if (controls.back().elseSeen) sourceError(origin,"A conditional cannot have a branch after #else.");
   if (kind=="else") {
      controls.back().elseSeen=true;
      if (!controls.back().taken) {
         controls.back().taken=true; nextDirectiveToken(); return;
      }
   } else if (!controls.back().taken) {
      const size_t previousCount=controls.size(); const auto owner=controls.back();
      const bool selected=conditionalPredicate(kind);
      validateControlContext(previousCount,owner,origin);
      if (selected) {
         controls.back().taken=true; nextDirectiveToken(); return;
      }
   }
   token=lexer.skipControl(controls.back().opening,controls.size());
}
double Parser::loopCounter(const Control &loop) const
{
   if (!loop.counterScope) sourceError(loop.opening,"Missing for-loop counter scope.");
   const auto found=loop.counterScope->values.find(loop.counter);
   const auto *number=found==loop.counterScope->values.end() ? nullptr : std::get_if<Tuple>(found->second.get());
   if (!number || number->size()!=1 || !std::isfinite(number->front()))
      sourceError(loop.opening,"A for-loop counter must remain defined and scalar.");
   return number->front();
}
void Parser::loop(const QString &kind,const Token &origin)
{
   if (controls.size()>=200) sourceError(origin,"Control directive nesting exceeds 200 levels.");
   const size_t previousCount=controls.size();
   const std::optional<Control> owner=controls.empty() ? std::nullopt : std::optional<Control>(controls.back());
   Control frame; frame.opening=origin;
   if (kind=="while") {
      frame.kind=ControlKind::While; frame.replay=token; frame.bookmark=lexer.bookmark();
      frame.taken=conditionalPredicate(kind);
   } else {
      frame.kind=ControlKind::For;
      {
         QScopedValueRollback<bool> raw(rawIdentifier,true);
         next(); expect("(");
      }
      if (token.kind!=Token::Word || lexer.nextIsSymbol("["))
         fail("A for-loop counter must be an identifier, not an array element.");
      frame.counter=token.text; frame.counterScope=token.scope;
      // Native #for introduces/replaces a local float before reading its
      // initial expression; an outer same-name symbol remains shadowed.
      storeBinding(frame.counterScope->values[frame.counter],Tuple{0.0},origin,control);
      next(); expect(",");
      const double start=scalar(); storeBinding(frame.counterScope->values[frame.counter],Tuple{start},origin,control);
      expect(","); frame.bound=scalar();
      if (take(",") && !(token.kind==Token::Symbol && token.text==")")) frame.step=scalar();
      if (token.kind!=Token::Symbol || token.text!=")") fail("Expected ')' after a for-loop header.");
      if (std::abs(frame.step)<PovEpsilon) sourceError(origin,"A for-loop increment must be nonzero.");
      const double current=loopCounter(frame);
      frame.taken=frame.step>0 ? current<frame.bound+PovEpsilon : current>frame.bound-PovEpsilon;
      frame.replay=token; frame.bookmark=lexer.bookmark();
   }
   validateControlContext(previousCount,owner,origin);
   if (controlIdentity==std::numeric_limits<quint64>::max()) sourceError(origin,"Control identity capacity exceeded.");
   frame.identity=++controlIdentity;
   const bool selected=frame.taken; controls.push_back(std::move(frame));
   if (selected) nextDirectiveToken();
   else token=lexer.skipControl(origin,controls.size(),SourceLexer::Skip::End);
}
void Parser::finishLoop(const Token &origin)
{
   const Control frame=controls.back();
   if (!frame.taken) { controls.pop_back(); nextDirectiveToken(); return; }
   if (origin.file!=frame.opening.file) sourceError(origin,"A running loop must end in the file where it started.");
   if (!frame.bookmark) sourceError(origin,"Missing loop source bookmark.");
   lexer.restore(*frame.bookmark); token=frame.replay;
   bool selected;
   if (frame.kind==ControlKind::For) {
      const double current=loopCounter(frame),advanced=current+frame.step;
      if (!std::isfinite(advanced)) sourceError(origin,"A for-loop counter became nonfinite.");
      selected=frame.step>0 ? !(advanced>frame.bound+PovEpsilon) : !(advanced<frame.bound-PovEpsilon);
      if (selected && advanced==current) sourceError(origin,"A for-loop increment does not advance its counter.");
      storeBinding(frame.counterScope->values[frame.counter],Tuple{advanced},origin,control);
   } else {
      const size_t count=controls.size();
      selected=conditionalPredicate("while",true);
      validateControlContext(count,frame,origin);
   }
   controls.back().taken=selected;
   if (selected) nextDirectiveToken();
   else token=lexer.skipControl(frame.opening,controls.size(),SourceLexer::Skip::End);
}
void Parser::breakControl(const Token &origin)
{
   size_t target=controls.size();
   while (target && controls[target-1].kind==ControlKind::If) --target;
   if (!target) sourceError(origin,"#break requires an enclosing loop, switch or macro.");
   if (controls[target-1].kind==ControlKind::Macro) {
      controls.resize(target); returnMacro(); next(); return;
   }
   if (controls[target-1].kind==ControlKind::Switch && !controls[target-1].labelSeen)
      sourceError(origin,"A switch must begin with a case or range label before #break.");
   const size_t nested=controls.size()-target;
   controls.resize(target); controls.back().taken=false;
   token=lexer.skipControl(controls.back().opening,controls.size(),SourceLexer::Skip::End,nested);
}
void Parser::switchBlock(const Token &origin)
{
   if (controls.size()>=200) sourceError(origin,"Control directive nesting exceeds 200 levels.");
   const size_t count=controls.size();
   const std::optional<Control> owner=controls.empty() ? std::nullopt : std::optional<Control>(controls.back());
   next(); expect("("); const auto selection=expression();
   if (selection.size()!=1) fail("A switch selector must be scalar.");
   if (token.kind!=Token::Symbol || token.text!=")") fail("Expected ')' after a switch selector.");
   validateControlContext(count,owner,origin);
   if (controlIdentity==std::numeric_limits<quint64>::max()) sourceError(origin,"Control identity capacity exceeded.");
   Control frame; frame.kind=ControlKind::Switch; frame.opening=origin;
   frame.identity=++controlIdentity; frame.selection=selection.front();
   const auto identity=frame.identity;
   controls.push_back(std::move(frame)); nextDirectiveToken();
   // Native switch parsing permits intervening directives, but its first
   // ordinary clause must be a case or range at this actual control level.
   for (;;) {
      if (controls.size()<=count || controls[count].identity!=identity)
         sourceError(origin,"The switch changed before its first label.");
      if (controls[count].labelSeen) return;
      if (token.kind!=Token::Symbol || token.text!="#")
         sourceError(origin,"A switch must begin with a case or range label.");
      directive();
   }
}
void Parser::switchLabel(const QString &kind,const Token &origin)
{
   if (controls.empty() || controls.back().kind!=ControlKind::Switch)
      sourceError(origin,"#"+kind+" requires the current control to be a switch.");
   const size_t count=controls.size(); const auto owner=controls.back();
   next(); expect("("); const auto first=expression();
   if (first.size()!=1) fail("A switch label must be scalar.");
   double second=first.front();
   if (kind=="range") {
      expect(","); const auto bound=expression();
      if (bound.size()!=1) fail("A switch range bound must be scalar.");
      second=bound.front();
   }
   if (token.kind!=Token::Symbol || token.text!=")") fail("Expected ')' after a switch label.");
   validateControlContext(count,owner,origin);
   auto &frame=controls.back(); frame.labelSeen=true;
   const bool matched=kind=="case" ? std::abs(frame.selection-first.front())<PovEpsilon :
      frame.selection>=first.front() && frame.selection<=second;
   // A selected native switch falls through subsequent clauses. Their test
   // expressions are still parsed, but do not deactivate the selected chain.
   frame.taken=frame.taken || matched;
   if (frame.taken) nextDirectiveToken();
   else token=lexer.skipControl(frame.opening,controls.size(),SourceLexer::Skip::Labels);
}
void Parser::switchDefault(const Token &origin)
{
   if (!controls.back().labelSeen) sourceError(origin,"A switch needs a case or range before its default clause.");
   controls.back().elseSeen=true; controls.back().taken=true; nextDirectiveToken();
}
void Parser::directive()
{
   QScopedValueRollback<int> nested(depth,depth+1);
   if (depth>128) fail("Nesting exceeds the static model reader's limit.");
   const Token origin=token;
   // Do not call take/expect here: they prepare directives themselves.
   if (token.kind!=Token::Symbol || token.text!="#") fail("Expected a directive.");
   QString kind;
   {
      QScopedValueRollback<bool> raw(rawIdentifier,true);
      next();
      if (token.kind!=Token::Word) fail("Expected a directive name.");
      kind=token.text;
   }
   if (kind=="if" || kind=="ifdef" || kind=="ifndef" || kind=="elseif" || kind=="else" || kind=="end") {
      conditional(kind,origin); return;
   }
   if (kind=="for" || kind=="while") { loop(kind,origin); return; }
   if (kind=="switch") { switchBlock(origin); return; }
   if (kind=="case" || kind=="range") { switchLabel(kind,origin); return; }
   if (kind=="break") { breakControl(origin); return; }
   if (kind=="macro") { defineMacro(origin); return; }
   const bool messageDirective=kind=="error" || kind=="warning" || kind=="debug" || kind=="render" || kind=="statistics";
   if (kind!="version" && kind!="undef" && kind!="declare" && kind!="local" && !messageDirective)
      fail("Unsupported #"+kind+" directive; procedural generation is not imported.");
   {
      QScopedValueRollback<bool> raw(rawIdentifier,true);
      next();
   }
   if (messageDirective) {
      expandToken();
      const auto message=stringValue(true);
      const auto diagnostic=sourceLocation(origin.file,origin.line)+" #"+kind+": "+message;
      if (kind=="error") sourceError(origin,"#error: "+message);
      if (kind=="warning") qWarning().noquote()<<diagnostic;
      else qInfo().noquote()<<diagnostic;
      nextDirectiveToken(); return;
   }
   if (kind=="version") { expandArrayReference(); scalar(); if (token.kind==Token::Symbol && token.text==";") next(); return; }
   if (kind=="undef") {
      if (token.kind!=Token::Word) fail("Expected an identifier after #undef.");
      const auto name=token.text;
      if (lexer.nextIsSymbol("[")) {
         const auto slot=arrayReference(true);
         slot.array->elements[slot.index].cell->reset();
      } else if (const auto owner=symbolOwner(origin.scope,name)) owner->values.erase(name);
      // Commit before reading a following #include whose filename may use
      // this identifier. The directive's original scope survives EOF lookahead.
      next(); if (token.kind==Token::Symbol && token.text==";") next(); return;
   }
   if (kind!="declare" && kind!="local") fail("Unsupported #"+kind+" directive; procedural generation is not imported.");
   if (token.kind!=Token::Word) fail("Expected an identifier after #"+kind+".");
   const auto name=token.text;
   if (symbol<Macro>(token,name)) fail("A declaration cannot replace a macro without #undef.");
   auto destination=kind=="local" ? origin.scope : symbolOwner(origin.scope,name);
   if (!destination) destination=lexer.globals();
   std::optional<ArraySlot> slot;
   if (lexer.nextIsSymbol("[")) {
      if (kind=="local" && symbolOwner(token.scope,name)!=origin.scope)
         fail("#local cannot assign an element of an array from an outer scope.");
      slot=arrayReference(true);
   }
   next(); expect("=");
   bool leftEnd=false; auto parsed=declarationValue(leftEnd);
   if (slot) storeArrayElement(slot->array,slot->index,parsed,origin,control);
   else storeBinding(destination->values[name],parsed,origin,control);
   // Commit before reading a following include whose filename may use the
   // new binding or array element, including a final token at include EOF.
   if (leftEnd) next();
   if (token.kind==Token::Symbol && token.text==";") next();
}

SymbolValue Parser::declarationValue(bool &leftEnd)
{
   QScopedValueRollback<int> nested(depth,depth+1);
   if (depth>128) fail("Declared value nesting exceeds the model reader's limit.");
   prepareDirectives(); const auto type=token.text;
   SymbolValue parsed; leftEnd=false;
   if (startsString()) {
      parsed=stringValue(true); leftEnd=true;
   } else if (type=="array") {
      parsed=arrayDeclaration(); leftEnd=true;
   } else if (const auto *array=symbol<Array>(token,type)) {
      parsed=*array; leftEnd=true;
   } else if (type=="triangle" || type=="smooth_triangle" || type=="mesh" || type=="mesh2" || isCsgObject(type) || type=="object" || isFinitePrimitive(type) || symbol<Node>(token,type)) {
      parsed=object(true); leftEnd=true;
   } else if (type=="texture" || type=="pigment" || type=="finish") {
      parsed=MaterialSymbol{type,materialBlock(type,true)}; leftEnd=true;
   } else if (type=="transform") {
      parsed=transformBlock(true); leftEnd=true;
   } else if (const auto *material=symbol<MaterialSymbol>(token,type)) {
      parsed=*material; leftEnd=true;
   } else if (const auto *matrix=symbol<osg::Matrixd>(token,type)) {
      parsed=*matrix; leftEnd=true;
   } else if (type=="color" || type=="rgb" || type=="rgbf" || type=="rgbt" || type=="rgbft") {
      parsed=colorValue();
   } else parsed=value();
   return parsed;
}
void Parser::skipRenderBlock()
{
   next(); expect("{"); int nesting=1;
   while (nesting) {
      prepareDirectives();
      if (token.kind==Token::End) fail("Unterminated render-only block.");
      if (token.kind==Token::Symbol) {
         if (token.text=="{") ++nesting;
         if (token.text=="}") --nesting;
      }
      next();
   }
}
Node Parser::parse()
{
   auto result=std::make_shared<Model>();
   while (token.kind!=Token::End) {
      if (token.text=="#") directive();
      else if (token.kind==Token::Word && (token.text=="camera" || token.text=="light_source" || token.text=="background" || token.text=="global_settings")) skipRenderBlock();
      else if (!take(";")) result->children.push_back(object());
   }
   if (!controls.empty()) sourceError(controls.back().opening,"Unterminated control directive.");
   if (result->children.empty()) fail("No instantiated static model objects.");
   return result;
}
}
