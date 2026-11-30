// SPDX-License-Identifier: Apache-2.0
#include "PovModel.hpp"
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QStringConverter>
#include <QScopedValueRollback>
#include <QDebug>
#include <QThread>
#include <osg/BlendFunc>
#include <osg/Depth>
#include <osg/Geode>
#include <osg/Geometry>
#include <osg/Material>
#include <osg/MatrixTransform>
#include <osg/Program>
#include <osg/Shader>
#include <osg/ValueObject>
#include <algorithm>
#include <array>
#include <cmath>
#include <limits>
#include <functional>
#include <iomanip>
#include <iterator>
#include <locale>
#include <sstream>
#include <variant>
#include <map>
#include <memory>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

#include "PovModelInternal.hpp"

using namespace GmatQtPov;

namespace {
using MaterialKey=std::array<float,8>;
MaterialKey materialKey(const Material &material)
{
   const auto color=material.color.value_or(osg::Vec4(0.75f,0.75f,0.75f,1));
   MaterialKey result={color.r(),color.g(),color.b(),color.a(),material.ambient.value_or(0.2f),
                       material.diffuse.value_or(0.8f),material.specular.value_or(0.1f),material.power.value_or(32.0f)};
   for (size_t i=0;i<result.size();++i) result[i]=std::clamp(result[i],0.0f,i==7?128.0f:1.0f);
   return result;
}
osg::Vec3 normal(const osg::Vec3d &value,const QString &file,int line)
{
   const double length=std::hypot(value.x(),value.y(),value.z());
   if (!std::isfinite(length) || length==0)
      throw std::runtime_error((sourceLocation(file,line)+": Degenerate triangle or zero/nonfinite normal.").toStdString());
   return {float(value.x()/length),float(value.y()/length),float(value.z()/length)};
}
#include "PovSolidGeometry.inc"
struct Batch {
   osg::ref_ptr<osg::Vec3Array> vertices=new osg::Vec3Array;
   osg::ref_ptr<osg::Vec3Array> normals=new osg::Vec3Array;
};
struct CornerBatch:Batch {
   osg::ref_ptr<osg::Vec2Array> weights=new osg::Vec2Array;
   std::array<osg::ref_ptr<osg::Vec4Array>,6> materials;
   CornerBatch() { for (auto &array:materials) array=new osg::Vec4Array; }
};
osg::ref_ptr<osg::Geometry> geometryFor(const Batch &batch)
{
   if (batch.vertices->size()>size_t(std::numeric_limits<GLsizei>::max()))
      throw std::runtime_error("POV mesh exceeds the graphics vertex-count limit.");
   osg::ref_ptr<osg::Geometry> geometry=new osg::Geometry;
   geometry->setVertexArray(batch.vertices);
   geometry->setNormalArray(batch.normals,osg::Array::BIND_PER_VERTEX);
   geometry->addPrimitiveSet(new osg::DrawArrays(GL_TRIANGLES,0,static_cast<GLsizei>(batch.vertices->size())));
   geometry->setUseDisplayList(false); geometry->setUseVertexBufferObjects(true);
   return geometry;
}
void materialState(osg::StateSet &state,bool transparent)
{
   state.setMode(GL_CULL_FACE,osg::StateAttribute::OFF);
   if (transparent) {
      state.setAttributeAndModes(new osg::BlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA));
      state.setMode(GL_BLEND,osg::StateAttribute::ON); state.setRenderingHint(osg::StateSet::TRANSPARENT_BIN);
      state.setAttributeAndModes(new osg::Depth(osg::Depth::LESS,0,1,false));
   }
}
osg::ref_ptr<osg::Program> cornerMaterialProgram()
{
   // Evaluate all three solid finishes at the same fragment before blending.
   // Interpolating pigment and finish separately would introduce cross terms.
   // Eight vec4 varyings fit the GLSL 1.20 minimum; weights share spare lanes.
   const char *vertex=R"glsl(#version 120
varying vec4 color0, finish0, color1, finish1, color2, finish2;
varying vec4 normalWeight, eyeWeight;
void main()
{
   gl_Position=gl_ModelViewProjectionMatrix*gl_Vertex;
   normalWeight=vec4(gl_NormalMatrix*gl_Normal,gl_MultiTexCoord0.x);
   eyeWeight=vec4((gl_ModelViewMatrix*gl_Vertex).xyz,gl_MultiTexCoord0.y);
   color0=gl_MultiTexCoord1; finish0=gl_MultiTexCoord2;
   color1=gl_MultiTexCoord3; finish1=gl_MultiTexCoord4;
   color2=gl_MultiTexCoord5; finish2=gl_MultiTexCoord6;
}
)glsl";
   const char *fragment=R"glsl(#version 120
varying vec4 color0, finish0, color1, finish1, color2, finish2;
varying vec4 normalWeight, eyeWeight;
vec3 unitVector(vec3 v)
{
   float lengthSquared=dot(v,v);
   return lengthSquared>0.0 ? v*inversesqrt(lengthSquared) : vec3(0.0);
}
vec4 shade(vec4 color,vec4 finish,float diffuse,float halfDot)
{
   float highlight=0.0;
   if (diffuse>0.0)
      highlight=finish.w==0.0 ? 1.0 : pow(halfDot,finish.w);
   vec3 ambient=gl_LightModel.ambient.rgb+gl_LightSource[0].ambient.rgb;
   vec3 lit=color.rgb*(finish.x*ambient+finish.y*diffuse*gl_LightSource[0].diffuse.rgb);
   lit+=finish.z*highlight*gl_LightSource[0].specular.rgb;
   return vec4(lit,color.a);
}
void main()
{
   vec3 n=unitVector(normalWeight.xyz);
   vec3 light=unitVector(gl_LightSource[0].position.xyz-eyeWeight.xyz*gl_LightSource[0].position.w);
   vec3 view=unitVector(-eyeWeight.xyz);
   float diffuse=max(dot(n,light),0.0);
   float halfDot=max(dot(n,unitVector(light+view)),0.0);
   float a=normalWeight.w, b=eyeWeight.w;
   gl_FragColor=a*shade(color0,finish0,diffuse,halfDot)
               +b*shade(color1,finish1,diffuse,halfDot)
               +(1.0-a-b)*shade(color2,finish2,diffuse,halfDot);
}
)glsl";
   osg::ref_ptr<osg::Program> program=new osg::Program;
   program->addShader(new osg::Shader(osg::Shader::VERTEX,vertex));
   program->addShader(new osg::Shader(osg::Shader::FRAGMENT,fragment));
   return program;
}
class Builder {
public:
   explicit Builder(ImportControl &control) : control(control) {}
   bool emptySolidGeometry() const { return sawSolid && !hasSurfaces; }
   osg::ref_ptr<osg::Node> build(const Node &model,const Material &inherited={},const Material *rootOverride=nullptr) {
      control.check();
      QScopedValueRollback<int> nested(depth,depth+1);
      if (depth>128) throw std::runtime_error("POV instance hierarchy exceeds the static mesh reader's nesting limit.");
      const Material &rootMaterial=rootOverride ? *rootOverride : model->material;
      Material material=inherited; material.overlay(rootMaterial);
      const auto key=materialKey(material);
      auto &known=cache[model.get()];
      if (known.count(key)) return known.at(key);
      osg::ref_ptr<osg::MatrixTransform> result=new osg::MatrixTransform;
      result->setMatrix(model->matrix);
      const bool solidGeometry=model->inverse || model->kind==Model::Kind::Intersection ||
            model->kind==Model::Kind::Difference || model->kind==Model::Kind::Merge || model->kind==Model::Kind::Empty;
      if (model->instance && !solidGeometry) {
         // Object modifiers edit the copied object's root texture. A union's
         // children still retain their explicit local textures. Keep the mesh
         // prototype shared instead of copying every face for each instance.
         result->addChild(build(model->children.at(0),inherited,&rootMaterial));
         known[key]=result; return result;
      }
      std::map<MaterialKey,Batch> batches;
      std::map<bool,CornerBatch> cornerBatches;
      const auto solidFaces=solidGeometry ? PovSolid::Builder(control).faces(model,inherited,rootOverride) : std::vector<Triangle>{};
      sawSolid|=solidGeometry;
      hasSurfaces|=!(solidGeometry ? solidFaces : model->faces).empty();
      for (const auto &face:solidGeometry ? solidFaces : model->faces) {
         control.check();
         Material surface=material; surface.overlay(face.material);
         std::array<MaterialKey,3> values;
         for (int corner=0;corner<3;++corner) {
            Material cornerSurface=surface;
            if (face.cornerMaterials) cornerSurface.overlay((*face.cornerMaterials)[corner]);
            values[corner]=materialKey(cornerSurface);
         }
         const bool mixed=values[0]!=values[1] || values[0]!=values[2];
         CornerBatch *corners=nullptr;
         if (mixed) {
            const bool transparent=std::any_of(values.begin(),values.end(),[](const MaterialKey &v) { return v[3]<1.0f; });
            corners=&cornerBatches[transparent];
         }
         auto &batch=corners ? static_cast<Batch&>(*corners) : batches[values[0]];
         const auto faceNormal=normal((face.vertices[1]-face.vertices[0])^(face.vertices[2]-face.vertices[0]),face.file,face.line);
         // The outer Y/Z exchange changes handedness. Reverse triangle winding
         // while retaining the authored normals, then apply that exchange once.
         for (const int index:{0,2,1}) {
            const auto &v=face.vertices[index];
            const osg::Vec3 point(float(v.x()),float(v.y()),float(v.z()));
            if (!std::isfinite(point.x()) || !std::isfinite(point.y()) || !std::isfinite(point.z()))
               throw std::runtime_error((sourceLocation(face.file,face.line)+": Vertex exceeds display precision.").toStdString());
            batch.vertices->push_back(point);
            batch.normals->push_back(face.smooth ? normal(face.normals[index],face.file,face.line) : faceNormal);
            if (corners) {
               const auto weights=face.materialWeights ? (*face.materialWeights)[index] :
                     osg::Vec3d(index==0 ? 1.0 : 0.0,index==1 ? 1.0 : 0.0,index==2 ? 1.0 : 0.0);
               corners->weights->push_back(osg::Vec2(float(weights.x()),float(weights.y())));
               for (int corner=0;corner<3;++corner) {
                  const auto &v=values[corner];
                  corners->materials[2*corner]->push_back(osg::Vec4(v[0],v[1],v[2],v[3]));
                  corners->materials[2*corner+1]->push_back(osg::Vec4(v[4],v[5],v[6],v[7]));
               }
            }
         }
      }
      osg::ref_ptr<osg::Geode> geode=new osg::Geode;
      for (const auto &[values,batch]:batches) {
         control.check();
         auto geometry=geometryFor(batch);
         osg::ref_ptr<osg::Material> finish=new osg::Material;
         finish->setColorMode(osg::Material::OFF);
         finish->setAmbient(osg::Material::FRONT_AND_BACK,{values[0]*values[4],values[1]*values[4],values[2]*values[4],values[3]});
         finish->setDiffuse(osg::Material::FRONT_AND_BACK,{values[0]*values[5],values[1]*values[5],values[2]*values[5],values[3]});
         finish->setSpecular(osg::Material::FRONT_AND_BACK,{values[6],values[6],values[6],values[3]});
         finish->setShininess(osg::Material::FRONT_AND_BACK,values[7]);
         auto *state=geometry->getOrCreateStateSet(); state->setAttributeAndModes(finish,osg::StateAttribute::ON);
         materialState(*state,values[3]<1.0f);
         geode->addDrawable(geometry);
      }
      for (const auto &[transparent,batch]:cornerBatches) {
         control.check();
         auto geometry=geometryFor(batch);
         geometry->setTexCoordArray(0,batch.weights);
         for (unsigned i=0;i<batch.materials.size();++i) geometry->setTexCoordArray(i+1,batch.materials[i]);
         if (!interpolationProgram) interpolationProgram=cornerMaterialProgram();
         auto *state=geometry->getOrCreateStateSet();
         state->setAttributeAndModes(interpolationProgram,osg::StateAttribute::ON);
         materialState(*state,transparent);
         geode->addDrawable(geometry);
      }
      if (geode->getNumDrawables()) result->addChild(geode);
      if (!solidGeometry)
         for (const auto &child:model->children) result->addChild(build(child,material));
      known[key]=result;
      return result;
   }
private:
   ImportControl &control;
   int depth=0;
   bool sawSolid=false,hasSurfaces=false;
   osg::ref_ptr<osg::Program> interpolationProgram;
   std::map<const Model*,std::map<MaterialKey,osg::ref_ptr<osg::Node>>> cache;
};
}

osg::ref_ptr<osg::Node> readPovModel(const QString &path,QString *error)
{
   return readPovModel(path,QStringList{},error);
}

osg::ref_ptr<osg::Node> readPovModel(const QString &path,const QStringList &includePaths,QString *error)
{
   return readPovModel(path,includePaths,error,PovModelCancel{});
}

osg::ref_ptr<osg::Node> readPovModel(const QString &path,const QStringList &includePaths,QString *error,const PovModelCancel &cancel)
{
   if (error) error->clear();
   try {
      ImportControl control(cancel); control.check();
      Parser parser(path,includePaths,control); Builder builder(control);
      osg::ref_ptr<osg::MatrixTransform> axes=new osg::MatrixTransform;
      // Match the legacy GMAT POV model convention: POV Y-up becomes GMAT Z-up.
      axes->setMatrix(osg::Matrixd(1,0,0,0, 0,0,1,0, 0,1,0,0, 0,0,0,1));
      axes->addChild(builder.build(parser.parse()));
      if (builder.emptySolidGeometry()) axes->setUserValue("gmat.pov.emptyGeometry",true);
      control.check();
      return axes;
   } catch (const std::exception &failure) {
      if (error) *error=QString::fromUtf8(failure.what());
      return {};
   }
}
