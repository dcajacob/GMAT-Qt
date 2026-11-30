#include "ResourcePreview.hpp"
#include "ResourceProperties.hpp"
#include "TrackingConfigDialog.hpp"
#include "EpochIntervalDialog.hpp"
#include "ReportParameterDialog.hpp"
#include "GroundTrackDialog.hpp"
#include "OrbitViewDialog.hpp"
#include "ThrusterDialog.hpp"
#include "BurnDialog.hpp"
#include "OrbitPlot.hpp"
#include "GmatBase.hpp"
#include "BaseException.hpp"
#include "Moderator.hpp"
#include "FactoryManager.hpp"
#include "GmatType.hpp"
#include "FileUtil.hpp"
#include "FileManager.hpp"
#include "Rmatrix.hpp"
#include "CholeskyFactorization.hpp"
#include "Array.hpp"
#include "PropSetup.hpp"
#include "Propagator.hpp"
#include "Integrator.hpp"
#include "ODEModel.hpp"
#include "CelestialBody.hpp"
#include "CelestialBodyPanel.hpp"
#include "HarmonicGravity.hpp"
#include "PlanetographicRegion.hpp"
#include "BodyFixedPoint.hpp"
#include "AxisSystem.hpp"
#include "CoordinateSystem.hpp"
#include "CalculatedPoint.hpp"
#include "Barycenter.hpp"
#include "StateConversionUtil.hpp"
#include "TimeSystemConverter.hpp"
#include <memory>
#include <array>
#include "Rvector.hpp"
#include "Attitude.hpp"
#include "Spacecraft.hpp"
#include "SpacecraftOrbit.hpp"
#include <optional>
#include <QRegularExpression>
#include <QSet>
#include <QFileInfo>
#include <QDir>
#include <cmath>
#include <algorithm>
#include <limits>
#include <stdexcept>
#include "ResourcePropertiesInternal.hpp"

using namespace GmatQtResourceProperties;

namespace {
void validateOrbitCovariance(const Rmatrix &matrix)
{
   if (matrix.GetNumRows()!=6 || matrix.GetNumColumns()!=6) throw std::runtime_error("Orbit covariance must have six rows and six columns.");
   for (int r=0;r<6;++r) for (int c=0;c<6;++c) {
      if (!std::isfinite(matrix(r,c))) throw std::runtime_error("Every covariance cell must contain a finite number.");
      if (matrix(r,c)!=matrix(c,r)) throw std::runtime_error("Covariance must be symmetric. Match each pair of off-diagonal cells, or copy the upper triangle to the lower triangle.");
   }
   // Use the same existing factorization as the filter; never alter the
   // covariance or substitute a different estimation/propagation algorithm.
   Rmatrix factor(6,6); CholeskyFactorization cholesky; cholesky.Factor(matrix,factor);
   for (int r=0;r<6;++r) for (int c=r;c<6;++c)
      if (!std::isfinite(factor(r,c)) || (r==c && factor(r,c)<=0)) throw std::runtime_error("Covariance must have a finite positive-definite factorization.");
}
}

QSet<QString> applyRegionProperties(GmatBase &object,const QMap<QString,QString> &values)
{
   auto *region=dynamic_cast<PlanetographicRegion *>(&object);
   if (!region) return {};
   const QSet<QString> consumed{"@RegionSource","CentralBody","Latitude","Longitude","AreaFileName"};
   const auto body=values.value("CentralBody",QString::fromStdString(region->GetStringParameter("CentralBody")));
   if (body!="Earth") throw std::runtime_error("Planetographic region contact location currently supports Earth only.");
   const auto filename=values.value("AreaFileName",QString::fromStdString(region->GetStringParameter("AreaFileName"))).trimmed();
   const auto mode=values.value("@RegionSource",filename.isEmpty() ? "Vertices" : "File");
   if (mode!="Vertices" && mode!="File") throw std::runtime_error("Choose vertices or an area file for the region.");
   PlanetographicRegion replacement(region->GetName());
   // Copy only base settings/context: Region's existing indexed setters append
   // and its assignment does not clear the derived vertex cache. Reconstruct on
   // a fresh object rather than appending to an initialized polygon.
   static_cast<BodyFixedPoint &>(replacement)=static_cast<const BodyFixedPoint &>(*region);
   replacement.SetStringParameter("CentralBody",body.toStdString());
   replacement.SetSolarSystem(Moderator::Instance()->GetSolarSystemInUse());
   if (mode=="File") {
      if (filename.isEmpty()) throw std::runtime_error("Choose a readable region area file.");
      for (const auto &field:QStringList{"Latitude","Longitude"})
         if (values.contains(field) && !values.value(field).trimmed().isEmpty())
            throw std::runtime_error("Choose an area file or vertices; do not define both.");
      const auto resolved=QString::fromStdString(GmatFileUtil::FindFile(filename.toStdString()));
      if (!QFileInfo(resolved).isFile() || !QFileInfo(resolved).isReadable()) throw std::runtime_error("Choose a readable region area file.");
      replacement.SetStringParameter("AreaFileName",filename.toStdString());
   } else {
      if (!filename.isEmpty() && (values.contains("AreaFileName") || !values.contains("@RegionSource"))) throw std::runtime_error("Clear the area file before defining vertices.");
      const auto numbers=[&](const QString &field) {
         QString input;
         if (values.contains(field)) input=values.value(field).trimmed();
         else {
            const Rvector existing=region->GetRvectorParameter(field.toStdString()); QStringList cells;
            for (int i=0;i<existing.GetSize();++i) cells.append(QString::number(existing[i],'g',17));
            input=cells.join(' ');
         }
         if (input.startsWith('[') && input.endsWith(']')) input=input.mid(1,input.size()-2).trimmed();
         const auto cells=input.split(QRegularExpression("[\\s,]+"),Qt::SkipEmptyParts);
         if (cells.size()<3 || cells.size()>100000) throw std::runtime_error("Enter between 3 and 100000 paired region vertices.");
         QVector<double> result;
         for (const auto &cell:cells) {
            bool valid=false; const auto number=cell.toDouble(&valid);
            if (!valid || !std::isfinite(number)) throw std::runtime_error("Every vertex needs a finite latitude and longitude.");
            result.append(number);
         }
         return result;
      };
      const auto latitude=numbers("Latitude"),longitude=numbers("Longitude");
      if (latitude.size()!=longitude.size()) throw std::runtime_error("Each region latitude needs a paired longitude.");
      for (int i=0;i<latitude.size();++i) {
         replacement.SetRealParameter(replacement.GetParameterID("Latitude"),latitude[i],i);
         replacement.SetRealParameter(replacement.GetParameterID("Longitude"),longitude[i],i);
      }
   }
   // Invoke the existing polygon/file and body validation before any pending
   // owner is changed. No event search or numerical propagation occurs here.
   replacement.Initialize();
   // Frontend callers pass a detached Clone; its Region vertex cache is empty.
   *region=replacement;
   return consumed;
}


QString orbitCovarianceError(const QString &value)
{
   try {
      const auto rows=value.trimmed().split(';');
      if (rows.size()!=6) return "Orbit covariance must have six rows and six columns.";
      Rmatrix matrix(6,6);
      for (int r=0;r<6;++r) {
         const auto cells=rows[r].trimmed().split(QRegularExpression("[\\s,]+"),Qt::SkipEmptyParts);
         if (cells.size()!=6) return "Orbit covariance must have six rows and six columns.";
         for (int c=0;c<6;++c) { bool valid=false; matrix(r,c)=cells[c].toDouble(&valid); if (!valid) return "Every covariance cell must contain a finite number."; }
      }
      validateOrbitCovariance(matrix); return {};
   } catch (BaseException &error) { return QString::fromStdString(error.GetFullMessage()); }
   catch (const std::exception &error) { return QString::fromUtf8(error.what()); }
}

void validateResourceProperties(GmatBase &object,bool replacingPolyhedron)
{
   auto *propagator=dynamic_cast<Propagator *>(&object);
   if (auto *setup=dynamic_cast<PropSetup *>(&object)) propagator=setup->GetPropagator();
   if (auto *integrator=dynamic_cast<Integrator *>(propagator)) {
      if (integrator->GetRealParameter("MinStep")>integrator->GetRealParameter("MaxStep"))
         throw std::runtime_error("Minimum step must not exceed maximum step.");
      if (integrator->IsOfType("PredictorCorrector")) {
         const auto lower=integrator->GetRealParameter("LowerError"),target=integrator->GetRealParameter("TargetError"),accuracy=integrator->GetRealParameter("Accuracy");
         if (!(lower>0 && lower<target && target<accuracy))
            throw std::runtime_error("Predictor-corrector settings require 0 < LowerError < TargetError < Accuracy.");
      }
   }
   if (object.IsOfType("ODEModel")) for (int i=0;i<object.GetOwnedObjectCount();++i) {
      auto *force=object.GetOwnedObject(i);
      if (force && force->IsOfType("GravityField") &&
          force->GetIntegerParameter("Order")>force->GetIntegerParameter("Degree"))
         throw std::runtime_error("Gravity field Order must not exceed Degree.");
      if (force && force->IsOfType("GravityField")) {
         const auto filename=force->GetStringParameter("PotentialFileFullPath");
         auto *body=dynamic_cast<CelestialBody *>(Moderator::Instance()->GetConfiguredObject(force->GetStringParameter("BodyName")));
         if (body && !filename.empty()) {
            // Read the selected file's limits, not the force's generic maximum.
            // Header-only inspection avoids initializing/mutating the pending
            // force or allocating its full coefficient arrays during Apply.
            HarmonicGravity potential(filename,force->GetStringParameter("TideFileFullPath"),
               body->GetEquatorialRadius(),body->GetGravitationalConstant(),body->GetName(),false);
            if (force->GetIntegerParameter("Degree")>potential.GetNN() ||
                force->GetIntegerParameter("Order")>potential.GetMM())
               throw std::runtime_error("Gravity field degree/order must not exceed the selected potential file limits ("+
                  std::to_string(potential.GetNN())+"/"+std::to_string(potential.GetMM())+").");
         }
      }
      if (force && !replacingPolyhedron && force->IsOfType("PolyhedronGravityModel")) {
         const auto body=force->GetStringParameter("CreateForceBody");
         auto *selected=Moderator::Instance()->GetConfiguredObject(body);
         if (!selected || !selected->IsOfType("CelestialBody")) throw std::runtime_error("Select an existing celestial body for polyhedron gravity.");
         force->Validate();
      }
   }
   validateBurnProperties(object);
   validateOrbitViewProperties(object);
   validateThrusterProperties(object);
   if (object.IsOfType("FileInterface") || object.IsOfType("ThrustHistoryFile")) {
      const bool history=object.IsOfType("ThrustHistoryFile");
      const auto filename=object.GetStringParameter(history ? "FileName" : "Filename");
      const QFileInfo file(QString::fromStdString(history ? GmatFileUtil::FindFile(filename) : filename));
      if (filename.empty() || !file.isFile() || !file.isReadable()) throw std::runtime_error("Choose an existing, readable input file.");
      return;
   }
   if (object.IsOfType("LibrationPoint")) {
      const auto primary=object.GetStringParameter("Primary"),secondary=object.GetStringParameter("Secondary");
      if (primary==secondary) throw std::runtime_error("Primary and secondary bodies must be different.");
      for (const auto &name:{primary,secondary}) {
         auto *point=Moderator::Instance()->GetConfiguredObject(name);
         const auto *barycenter=dynamic_cast<Barycenter *>(point);
         if (!point || (!point->IsOfType("CelestialBody") && !point->IsOfType("Barycenter")) || name=="SolarSystemBarycenter" || point->GetName()!=name ||
             (barycenter && barycenter->UsesSolarSystemEphemeris()))
            throw std::runtime_error("Select celestial bodies or barycenters other than SolarSystemBarycenter for the libration point.");
      }
      return;
   }
   if (object.GetTypeName()=="GroundTrackPlot" || object.GetTypeName()=="GroundTrack") { validateGroundTrackTexture(object); return; }
   if (object.GetTypeName()=="XYPlot") {
      const auto x=QString::fromStdString(object.GetStringParameter("XVariable"));
      if ((object.GetBooleanParameter("ShowPlot") && x.isEmpty()) || (!x.isEmpty() && !ReportParameterDialog::isPlottableReference(x)))
         throw std::runtime_error("Select a numeric X plot parameter or a valid array element.");
      return;
   }
   if (!object.IsOfType("CoordinateSystem")) return;
   auto *axes=object.GetOwnedObject(0);
   if (!axes) return;
   if (axes->GetTypeName()=="LocalAlignedConstrained") {
      if (axes->GetStringParameter("ReferenceObject")==object.GetStringParameter("Origin"))
         throw std::runtime_error("Alignment reference must differ from the coordinate-system origin");
      if (axes->GetStringParameter("ConstraintCoordinateSystem")==object.GetName())
         throw std::runtime_error("A coordinate system cannot constrain itself");
      auto vector=[&](const std::string &prefix) {
         std::array<double,3> value{};
         for (int i=0;i<3;++i) value[i]=axes->GetRealParameter(prefix+"XYZ"[i]);
         const double length=std::hypot(value[0],value[1],value[2]);
         if (!std::isfinite(length) || length<1e-9) throw std::runtime_error(prefix+" must be finite and nonzero");
         return value;
      };
      const auto alignment=vector("AlignmentVector"),constraint=vector("ConstraintVector");
      vector("ConstraintReferenceVector");
      const double cross=std::hypot(alignment[1]*constraint[2]-alignment[2]*constraint[1],
         alignment[2]*constraint[0]-alignment[0]*constraint[2],alignment[0]*constraint[1]-alignment[1]*constraint[0]);
      if (!std::isfinite(cross) || cross<1e-9) throw std::runtime_error("Alignment and constraint vectors must be nonparallel and large enough to define axes");
      return;
   }
   if (axes->GetTypeName()!="ObjectReferenced") return;
   const auto primary=axes->GetStringParameter("Primary"),secondary=axes->GetStringParameter("Secondary");
   if (primary.empty() || secondary.empty() || primary==secondary)
      throw std::runtime_error("ObjectReferenced axes need distinct primary and secondary objects");
   QSet<QString> directions; int count=0;
   for (const auto *name:{"XAxis","YAxis","ZAxis"}) {
      auto value=QString::fromStdString(axes->GetStringParameter(name));
      if (value.isEmpty()) continue;
      ++count; value.remove('-'); directions.insert(value);
   }
   if (count!=2 || directions.size()!=2)
      throw std::runtime_error("Select exactly two different R, V or N directions; leave the third axis blank");
}


QSet<QString> applyAttitudeProperties(GmatBase &spacecraft,const QMap<QString,QString> &values)
{
   QSet<QString> consumed;
   if (!spacecraft.IsOfType("Spacecraft")) return consumed;
   if (values.contains("Attitude")) {
      setResourceProperty(spacecraft,"Attitude",values.value("Attitude")); consumed.insert("Attitude");
   }
   auto *attitude=dynamic_cast<Attitude *>(spacecraft.GetOwnedObject(0));
   if (!attitude) return consumed;
   QSet<QString> names;
   for (int id=0;id<attitude->GetParameterCount();++id) {
      const auto name=QString::fromStdString(attitude->GetParameterText(id));
      if (name!="Epoch") names.insert(name);
   }
   // Selectors must precede dependent data. Submit state/rate as complete
   // vectors or matrices: scalar quaternion setters reject initialized clones.
   for (const auto &name:QStringList{"AttitudeDisplayStateType","AttitudeRateDisplayStateType","AttitudeCoordinateSystem","EulerAngleSequence"})
      if (values.contains(name)) { setResourceProperty(*attitude,name,values.value(name)); consumed.insert(name); }
   if (values.contains("AttitudeCoordinateSystem")) {
      const auto frameName=values.value("AttitudeCoordinateSystem").toStdString();
      auto *frame=Moderator::Instance()->GetConfiguredObject(frameName);
      if (!frame || !frame->IsOfType("CoordinateSystem")) throw std::runtime_error("Select an available attitude coordinate system.");
      attitude->SetRefObject(frame,Gmat::COORDINATE_SYSTEM,frameName);
   }
   auto number=[&](const QString &name) {
      if (!values.contains(name)) return attitude->GetRealParameter(name.toStdString());
      if (attitude->IsParameterReadOnly(name.toStdString())) throw std::runtime_error((name+" is unavailable for this attitude model or representation.").toStdString());
      bool ok=false; const double value=values.value(name).toDouble(&ok);
      if (!ok || !std::isfinite(value)) throw std::runtime_error((name+" must be a finite number.").toStdString());
      consumed.insert(name); return value;
   };
   auto vector=[&](const QString &property,const QStringList &components) {
      bool changed=false; for (const auto &name:components) changed=changed || values.contains(name);
      if (!changed) return;
      Rvector vector(components.size());
      for (int i=0;i<components.size();++i) vector[i]=number(components[i]);
      attitude->SetRvectorParameter(property.toStdString(),vector);
   };
   vector("Quaternion",{"Q1","Q2","Q3","Q4"});
   vector("EulerAngles",{"EulerAngle1","EulerAngle2","EulerAngle3"});
   vector("MRPs",{"MRP1","MRP2","MRP3"});
   QStringList matrixNames; for (int r=1;r<=3;++r) for (int c=1;c<=3;++c) matrixNames.append(QString("DCM%1%2").arg(r).arg(c));
   bool matrixChanged=false; for (const auto &name:matrixNames) matrixChanged=matrixChanged || values.contains(name);
   if (matrixChanged) {
      Rmatrix matrix(3,3); for (int i=0;i<9;++i) matrix(i/3,i%3)=number(matrixNames[i]);
      attitude->SetRmatrixParameter("DirectionCosineMatrix",matrix);
   }
   vector("AngularVelocity",{"AngularVelocityX","AngularVelocityY","AngularVelocityZ"});
   vector("EulerAngleRates",{"EulerAngleRate1","EulerAngleRate2","EulerAngleRate3"});
   for (auto it=values.cbegin();it!=values.cend();++it) if (names.contains(it.key()) && !consumed.contains(it.key())) {
      setResourceProperty(*attitude,it.key(),it.value()); consumed.insert(it.key());
   }
   if (!consumed.isEmpty() && !attitude->Validate()) throw std::runtime_error("The attitude rejected these settings.");
   return consumed;
}

QSet<QString> applyPropSetupProperties(GmatBase &object,const QMap<QString,QString> &values)
{
   QSet<QString> consumed;
   auto *setup=dynamic_cast<PropSetup *>(&object); if (!setup) return consumed;
   if (values.contains("Type")) {
      const auto selected=values.value("Type").trimmed().toStdString();
      const auto &types=Moderator::Instance()->GetListOfFactoryItems(Gmat::PROPAGATOR);
      if (std::find(types.begin(),types.end(),selected)==types.end()) throw std::runtime_error("Select a registered propagator type.");
      auto *previous=setup->GetPropagator();
      if (!previous || previous->GetTypeName()!=selected) {
         QtResourcePreview replacement(FactoryManager::Instance()->CreatePropagator(selected,selected));
         auto *propagator=dynamic_cast<Propagator *>(replacement.get());
         if (!propagator) throw std::runtime_error("The selected propagator could not be prepared.");
         // Preserve compatible existing numeric/boolean controls. Install the
         // selected owned object before applying dependent pending settings;
         // PropSetup's string setter only stores a name and does not replace it.
         if (previous) for (const auto &field:resourceProperties(*previous)) {
            int oldId=-1,newId=-1;
            try { oldId=previous->GetParameterID(field.name.toStdString()); newId=propagator->GetParameterID(field.name.toStdString()); }
            catch (BaseException &) { continue; }
            const auto type=previous->GetParameterType(oldId);
            if (propagator->IsParameterReadOnly(newId) || type!=propagator->GetParameterType(newId) ||
                (type!=Gmat::REAL_TYPE && type!=Gmat::INTEGER_TYPE && type!=Gmat::UNSIGNED_INT_TYPE && type!=Gmat::BOOLEAN_TYPE)) continue;
            setResourceProperty(*propagator,field.name,field.value);
         }
         setup->SetPropagator(propagator,true); // Same owned-clone API used by wx.
      }
      consumed.insert("Type");
   }
   if (values.contains("FM")) {
      if (!setup->GetPropagator() || !setup->GetPropagator()->UsesODEModel()) throw std::runtime_error("The selected propagator does not use a force model.");
      auto *model=dynamic_cast<ODEModel *>(Moderator::Instance()->GetConfiguredObject(values.value("FM").trimmed().toStdString()));
      if (!model) throw std::runtime_error("Select an existing force model.");
      // SetODEModel clones the actual selected model. A string-only name would
      // be lost when the pending setup is cloned again for serialization.
      setup->SetODEModel(model); consumed.insert("FM");
   }
   if (auto *propagator=setup->GetPropagator();propagator && propagator->GetTypeName()=="SPK" && values.contains("CentralBody")) {
      const auto name=values.value("CentralBody").trimmed();
      auto *body=Moderator::Instance()->GetConfiguredObject(name.toStdString());
      if (!body || !body->IsOfType("CelestialBody"))
         throw std::runtime_error("Select an existing celestial body for the SPK propagation origin.");
      propagator->SetStringParameter("CentralBody",name.toStdString());
      consumed.insert("CentralBody");
   }
   // Validate paired bounds as one proposed edit. MaxStep's engine setter checks
   // against the current minimum, so alphabetical application can reject a
   // valid downward change of both bounds. This is only the preview object.
   if (dynamic_cast<Integrator *>(setup->GetPropagator()) && values.contains("MinStep") && values.contains("MaxStep")) {
      auto *integrator=setup->GetPropagator();
      setResourceProperty(*integrator,"MinStep","0");
      setResourceProperty(*integrator,"MaxStep",values.value("MaxStep"));
      setResourceProperty(*integrator,"MinStep",values.value("MinStep"));
      consumed.insert("MinStep"); consumed.insert("MaxStep");
   }
   if (auto *propagator=setup->GetPropagator();propagator && propagator->IsOfType("EphemerisPropagator") && (values.contains("EpochFormat") || values.contains("StartEpoch"))) {
      const auto from=QString::fromStdString(propagator->GetStringParameter("EpochFormat"));
      const auto to=values.value("EpochFormat",from);
      // An explicit pair is already in the new format. A format-only edit
      // preserves the old physical instant, matching the GUI selector.
      const auto epoch=values.contains("StartEpoch") ? convertEphemerisEpoch(values.value("StartEpoch"),to,to) : convertEphemerisEpoch(QString::fromStdString(propagator->GetStringParameter("StartEpoch")),from,to);
      propagator->SetStringParameter("EpochFormat",to.toStdString());
      propagator->SetStringParameter("StartEpoch",epoch.toStdString());
      if (values.contains("EpochFormat")) consumed.insert("EpochFormat");
      if (values.contains("StartEpoch")) consumed.insert("StartEpoch");
   }
   return consumed;
}

QSet<QString> applyChemicalTankProperties(GmatBase &object,const QMap<QString,QString> &values)
{
   QSet<QString> consumed;
   if (!object.IsOfType("ChemicalTank")) return consumed;
   const QStringList coupled={"AllowNegativeFuelMass","FuelMass","Volume","FuelDensity","Pressure","PressureModel"};
   for (const auto &name:coupled) if (values.contains(name)) consumed.insert(name);
   if (consumed.isEmpty()) return consumed;
   const auto finalMode=values.value("PressureModel",QString::fromStdString(object.GetStringParameter("PressureModel")));
   // The engine's enum setter only throws on its first invalid value. Reject an
   // invalid pending selection consistently before changing this preview.
   if (finalMode!="PressureRegulated" && finalMode!="BlowDown") throw std::runtime_error("Select PressureRegulated or BlowDown.");
   const auto finalNumber=[&](const QString &name) {
      return values.value(name,QString::number(object.GetRealParameter(name.toStdString()),'g',17));
   };
   const auto mass=finalNumber("FuelMass"),volume=finalNumber("Volume"),density=finalNumber("FuelDensity"),pressure=finalNumber("Pressure");
   const auto allowNegative=values.value("AllowNegativeFuelMass",object.GetBooleanParameter("AllowNegativeFuelMass") ? "true" : "false");
   // FuelMass initializes an invalidated tank before assigning its new value.
   // Set it while the clone's previous geometry is still valid. Temporarily
   // regulated pressure prevents a BlowDown depletion update from replacing
   // the pressure the user intended for this new configuration.
   setResourceProperty(object,"PressureModel","PressureRegulated");
   setResourceProperty(object,"AllowNegativeFuelMass",allowNegative);
   setResourceProperty(object,"FuelMass",mass);
   setResourceProperty(object,"Volume",volume);
   setResourceProperty(object,"FuelDensity",density);
   setResourceProperty(object,"Pressure",pressure);
   setResourceProperty(object,"PressureModel",finalMode);
   if (!object.Validate() || !object.Initialize()) throw std::runtime_error("The chemical tank rejected these settings.");
   return consumed;
}

QSet<QString> applyGravityBodyProperties(GmatBase &object,const QMap<QString,QString> &values)
{
   QSet<QString> consumed; auto *model=dynamic_cast<ODEModel *>(&object); if (!model) return consumed;
   QMap<QString,QStringList> selected;
   for (const auto &field:QStringList{"PrimaryBodies","PointMasses"}) {
      if (values.contains(field)) { consumed.insert(field); selected[field]=splitResourceReferences(values.value(field)); }
      else for (const auto &body:model->GetStringArrayParameter(field.toStdString())) selected[field].append(QString::fromStdString(body));
   }
   if (consumed.isEmpty()) return consumed;
   for (const auto &body:selected.value("PrimaryBodies")) if (selected.value("PointMasses").contains(body)) throw std::runtime_error("A body cannot be both primary gravity and point mass. Adjust both lists before Apply.");
   for (const auto &field:consumed) for (const auto &body:selected.value(field)) {
      auto *configured=Moderator::Instance()->GetConfiguredObject(body.toStdString());
      if (!configured || !configured->IsOfType("CelestialBody")) throw std::runtime_error("Select existing celestial bodies for gravity.");
   }
   // The implicit Earth gravity field is an ordinary retained contributor.
   // ClearDefaultForce would delete it even when only PointMasses changes,
   // losing its settings and any gravity edits in the same transaction.
   // Remove obsolete contributors before adding replacements, including a
   // primary/point-mass exchange. Retained bodies keep their owned settings.
   for (int i=model->GetNumForces()-1;i>=0;--i) {
      auto *force=model->GetForce(i); const QString field=force->IsOfType("GravityField") ? "PrimaryBodies" : force->IsOfType("PointMassForce") ? "PointMasses" : QString();
      if (consumed.contains(field) && !selected.value(field).contains(QString::fromStdString(force->GetBodyName()))) model->DeleteForce(force);
   }
   const QMap<QString,QString> defaults={{"Earth","JGM2"},{"Luna","LP165P"},{"Venus","MGNP180U"},{"Mars","MARS50C"}};
   for (const auto &field:QStringList{"PrimaryBodies","PointMasses"}) if (consumed.contains(field)) for (const auto &body:selected.value(field)) {
      const auto type=field=="PrimaryBodies" ? "GravityField" : "PointMassForce";
      bool exists=false; for (int i=0;i<model->GetNumForces();++i) if (model->GetForce(i)->IsOfType(type) && model->GetForce(i)->GetBodyName()==body.toStdString()) { exists=true; break; }
      if (exists) continue;
      std::unique_ptr<PhysicalModel> force(FactoryManager::Instance()->CreatePhysicalModel(type,std::string(type)+"."+body.toStdString()));
      if (!force) throw std::runtime_error("The selected gravity force could not be created.");
      force->SetAllowODEDelete(true); force->SetStringParameter("BodyName",body.toStdString());
      // Resolve named defaults through the startup mapping, as the interpreter
      // does. Treating a model alias as a filename loses case-sensitive names
      // such as MARS50C_FILE -> Mars50c.cof and configured custom locations.
      if (field=="PrimaryBodies" && defaults.contains(body)) {
         const auto potential=Moderator::Instance()->GetPotentialFileName(defaults.value(body).toStdString());
         // HarmonicField recognizes the interpreter's default-file indicator.
         force->SetStringParameter("PotentialFile","DFLT__"+potential);
      }
      model->AddForce(force.get()); force.release();
   }
   return consumed;
}

void setResourceProperty(GmatBase &object, const QString &name, const QString &value)
{
   if (object.IsOfType("ODEModel") && name=="CentralBody") {
      // ODEModel stores the name without resolving its type until Initialize.
      // Reject a bad GUI draft before changing source, history or live objects.
      auto *body=Moderator::Instance()->GetConfiguredObject(value.trimmed().toStdString());
      if (!body || !body->IsOfType("CelestialBody"))
         throw std::runtime_error("Select an existing celestial body for the force model central body.");
      object.SetStringParameter("CentralBody",body->GetName());
      return;
   }
   if (auto *model=dynamic_cast<ODEModel *>(&object);model && (name=="SRP" || name=="RelativisticCorrection")) {
      if (value!="On" && value!="Off") throw std::runtime_error("Select On or Off.");
      const auto type=name=="SRP" ? "SolarRadiationPressure" : "RelativisticCorrection";
      PhysicalModel *current=nullptr;
      for (int i=0;i<model->GetNumForces();++i) if (model->GetForce(i)->IsOfType(type)) { current=model->GetForce(i); break; }
      // ODEModel's generic On/Off setter is intentionally a no-op; the script
      // interpreter creates the owned physical model. Match that ownership on
      // the pending clone instead of reporting a successful unchanged edit.
      if (value=="Off") { if (current) model->DeleteForce(current); return; }
      if (current) return;
      const auto body=model->GetStringParameter("CentralBody");
      std::unique_ptr<PhysicalModel> force(FactoryManager::Instance()->CreatePhysicalModel(type,name.toStdString()+"."+body));
      if (!force) throw std::runtime_error("The selected force could not be created.");
      force->SetAllowODEDelete(true); force->SetStringParameter("BodyName",body);
      model->AddForce(force.get()); force.release(); return;
   }
   if (object.IsOfType("Smoother") && name=="Filter") {
      auto *filter=Moderator::Instance()->GetConfiguredObject(value.trimmed().toStdString());
      if (!filter || !filter->IsOfType("SeqEstimator")) throw std::runtime_error("Select an existing sequential estimator for this smoother.");
      object.SetStringParameter("Filter",filter->GetName()); return;
   }
   const bool processType=object.IsOfType("ProcessNoiseModel") && name=="Type";
   const bool parameterModel=object.IsOfType("EstimatedParameter") && name=="Model";
   if (processType || parameterModel) {
      const auto type=GmatType::GetTypeId(processType ? "ProcessNoise" : "EstimatedParameterModel");
      const auto &choices=Moderator::Instance()->GetListOfFactoryItems(type);
      if (std::find(choices.begin(),choices.end(),value.toStdString())==choices.end()) throw std::runtime_error("Select a registered estimation model.");
      auto *old=object.GetOwnedObject(0);
      if (old && object.GetStringParameter(name.toStdString())==value.toStdString()) return;
      // The wrapper clones its model. Factory creation avoids installing a
      // temporary owned model in the mission's configured-object map.
      QtResourcePreview model(FactoryManager::Instance()->CreateObject(type,value.toStdString(),""));
      if (!model) throw std::runtime_error("Cannot create the selected estimation model.");
      if (processType && old) model->SetStringParameter("CoordinateSystem",old->GetStringParameter("CoordinateSystem"));
      if (!object.SetRefObject(model.get(),type,"")) throw std::runtime_error("Cannot replace the estimation model.");
      return;
   }
   if (object.IsOfType("ProcessNoiseModel") || object.IsOfType("EstimatedParameter")) if (auto *model=object.GetOwnedObject(0)) {
      int id=-1; try { id=model->GetParameterID(name.toStdString()); } catch (BaseException &) {}
      if (id>=0 && !model->IsParameterReadOnly(id)) { setResourceProperty(*model,name,value); return; }
   }
   if (object.IsOfType("Imager") && name=="FieldOfView") {
      const auto selected=value.trimmed().toStdString();
      auto *fov=selected.empty() ? nullptr : Moderator::Instance()->GetConfiguredObject(selected);
      if (!selected.empty() && (!fov || !fov->IsOfType(Gmat::FIELD_OF_VIEW) || fov->GetName()!=selected)) throw std::runtime_error("Select an existing field of view, or leave it empty.");
      object.SetStringParameter("FieldOfView",selected); return;
   }
   if ((object.IsOfType("Simulator") || object.IsOfType("Estimator")) && name=="Propagator") {
      auto *propagator=Moderator::Instance()->GetConfiguredObject(value.trimmed().toStdString());
      if (!propagator || !propagator->IsOfType(Gmat::PROP_SETUP)) throw std::runtime_error("Select an existing default propagator.");
      object.SetStringParameter("Propagator",value.trimmed().toStdString()); return;
   }
   if (object.IsOfType("CoordinateSystem")) {
      // Even owned-axis edits must respect built-in coordinate-system protection.
      object.SetStringParameter("Axes",object.GetStringParameter("Axes"));
      if (name=="Axes") {
         if (object.GetStringParameter("Axes")==value.toStdString()) return;
         const auto &types=Moderator::Instance()->GetListOfFactoryItems(Gmat::AXIS_SYSTEM);
         if (std::find(types.begin(),types.end(),value.toStdString())==types.end()) throw std::runtime_error("Select a registered axis type");
         std::unique_ptr<AxisSystem> axes(Moderator::Instance()->CreateAxisSystem(value.toStdString(),"",0));
         if (!axes || !object.SetRefObject(axes.get(),Gmat::AXIS_SYSTEM,"")) throw std::runtime_error("Cannot replace axes");
         return;
      }
      if (auto *axes=object.GetOwnedObject(0)) {
         int id=-1; try { id=axes->GetParameterID(name.toStdString()); } catch (BaseException &) {}
         if (id>=0 && !axes->IsParameterReadOnly(id)) { setResourceProperty(*axes,name,value); return; }
      }
   }
   if (object.IsOfType("PropSetup") && (name=="Type" || name=="FM")) {
      applyPropSetupProperties(object,{{name,value}}); return;
   }
   if (auto *setup=dynamic_cast<PropSetup *>(&object)) if (auto *propagator=setup->GetPropagator()) {
      int parameter=-1;
      try { parameter=propagator->GetParameterID(name.toStdString()); } catch (BaseException &) {}
      if (parameter>=0 && !propagator->IsParameterReadOnly(parameter)) { setResourceProperty(*propagator,name,value); return; }
   }
   QString leaf;
   if (auto *force=forcePropertyOwner(object,name,leaf)) { setResourceProperty(*force,leaf,value); return; }
   if (object.GetTypeName()=="ReportFile" && name=="Delimiter" &&
       (value.size()!=1 || value=="'" || value[0].unicode()>126 || (value[0].unicode()<32 && value!="\t")))
      throw std::runtime_error("Choose one delimiter character (space, tab or printable ASCII other than a quote)");
   auto id = object.GetParameterID(name.toStdString());
   // Spacecraft element names also have alias IDs outside the ordinary property
   // range. Use the writable displayed-element ID for validation and assignment.
   if (object.IsOfType("Spacecraft")) for (int element=1;element<=6;++element) {
      const auto elementId=object.GetParameterID("Element"+std::to_string(element));
      if (QString::fromStdString(object.GetParameterText(elementId))==name) { id=elementId; break; }
   }
   const bool arrayValues=object.GetTypeName()=="Array" && name=="RmatValue";
   const bool groundTexture=object.GetTypeName()=="GroundTrack" && name=="TextureMap";
   const bool ephemerisInput=object.IsOfType("Spacecraft") && name=="EphemerisName";
   if (object.IsParameterReadOnly(id) && !arrayValues && !groundTexture && !ephemerisInput && !externalForceSetting(object,name)) throw std::runtime_error("Property is read-only");
   bool valid = false;
   switch (object.GetParameterType(id)) {
   case Gmat::RVECTOR_TYPE:
   case Gmat::RMATRIX_TYPE: {
      const bool vector=object.GetParameterType(id)==Gmat::RVECTOR_TYPE;
      int rows=vector ? 1 : object.GetRmatrixParameter(id).GetNumRows();
      int columns=vector ? object.GetRvectorParameter(id).GetSize() : object.GetRmatrixParameter(id).GetNumColumns();
      const auto inputRows=value.trimmed().split(';');
      if (isResizableResourceVector(object,name)) {
         columns=inputRows.first().trimmed().split(QRegularExpression("[\\s,]+"),Qt::SkipEmptyParts).size();
         if (columns<1 || columns>100000) throw std::runtime_error("Coefficient vectors need between 1 and 100000 finite values.");
      }
      if (arrayValues) {
         rows=inputRows.size();
         columns=inputRows.first().trimmed().split(QRegularExpression("[\\s,]+"),Qt::SkipEmptyParts).size();
         if (rows<1 || columns<1 || rows>1000 || columns>1000 || rows*columns>1000000)
            throw std::runtime_error("Array dimensions must be positive and contain at most 1000000 cells");
      }
      if (inputRows.size()!=rows) throw std::runtime_error("Keep the existing number of rows; separate rows with semicolons");
      Rmatrix matrix(rows,columns);
      for (int r=0;r<rows;++r) {
         const auto cells=inputRows[r].trimmed().split(QRegularExpression("[\\s,]+"),Qt::SkipEmptyParts);
         if (cells.size()!=columns) throw std::runtime_error("Keep the existing number of columns");
         for (int c=0;c<columns;++c) {
            const double number=cells[c].toDouble(&valid);
            if (!valid || !std::isfinite(number)) throw std::runtime_error("Every cell must contain a finite number");
            matrix(r,c)=number;
         }
      }
      if (vector) {
         Rvector values(columns);
         for (int c=0;c<columns;++c) values[c]=matrix(0,c);
         object.SetRvectorParameter(id,values);
      } else {
         if (object.IsOfType("Spacecraft") && name=="OrbitErrorCovariance") validateOrbitCovariance(matrix);
         if (arrayValues) static_cast<Array &>(object).SetSize(rows,columns);
         object.SetRmatrixParameter(id,matrix);
      }
      break;
   }
   case Gmat::REAL_TYPE: {
      const double number = value.toDouble(&valid);
      if (!valid || !std::isfinite(number)) throw std::runtime_error("Enter a finite number");
      object.SetRealParameter(id, number); break;
   }
   case Gmat::INTEGER_TYPE: {
      const auto number = value.toLongLong(&valid);
      if (!valid || number < std::numeric_limits<Integer>::min() || number > std::numeric_limits<Integer>::max())
         throw std::runtime_error("Enter an integer in range");
      object.SetIntegerParameter(id, static_cast<Integer>(number)); break;
   }
   case Gmat::UNSIGNED_INT_TYPE: {
      const auto number = value.toULongLong(&valid);
      if (!valid || value.trimmed().startsWith('-') || number > std::numeric_limits<UnsignedInt>::max())
         throw std::runtime_error("Enter a non-negative integer in range");
      object.SetUnsignedIntParameter(id, static_cast<UnsignedInt>(number)); break;
   }
   case Gmat::BOOLEAN_TYPE:
      if (value != "true" && value != "false") throw std::runtime_error("Select true or false");
      object.SetBooleanParameter(id, value == "true"); break;
   case Gmat::ON_OFF_TYPE:
      if (value != "On" && value != "Off") throw std::runtime_error("Select On or Off");
      if (!object.SetOnOffParameter(id, value.toStdString())) throw std::runtime_error("Property rejected value");
      break;
   case Gmat::COLOR_TYPE:
   case Gmat::STRING_TYPE:
   case Gmat::FILENAME_TYPE:
   case Gmat::OBJECT_TYPE:
   case Gmat::ENUMERATION_TYPE:
      if (object.GetTypeName()=="FminconOptimizer") {
         const auto &options=object.GetStringArrayParameter("Options");
         if (std::find(options.begin(),options.end(),name.toStdString())!=options.end()) {
            bool valid=false;
            if (name=="MaxFunEvals") {
               const auto count=value.toLongLong(&valid);
               if (!valid || count<=0 || count>std::numeric_limits<Integer>::max())
                  throw std::runtime_error("Enter a positive integer for the maximum function evaluations.");
            } else {
               const auto number=value.toDouble(&valid);
               if (!valid || !std::isfinite(number) || number<=0)
                  throw std::runtime_error("Enter a finite positive number for this fmincon option.");
            }
         }
      }
      if (!object.SetStringParameter(id, value.toStdString())) throw std::runtime_error("Property rejected value");
      break;
   default: throw std::runtime_error("This property requires a specialized editor");
   }
}
