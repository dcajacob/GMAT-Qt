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

namespace GmatQtResourceProperties {
bool externalForceSetting(GmatBase &object,const QString &name)
{
   return object.IsOfType("ExternalModel") && QStringList{"ScriptFileName","ExcludeOtherForces","DerivativesFunction"}.contains(name);
}

GmatBase *forcePropertyOwner(GmatBase &object,const QString &name,QString &leaf)
{
   if (!object.IsOfType("ODEModel")) return nullptr;
   for (int i=0;i<object.GetOwnedObjectCount();++i) {
      auto *force=object.GetOwnedObject(i);
      if (!force) continue;
      const auto prefix=QString::fromStdString(object.BuildPropertyName(force))+".";
      if (name.startsWith(prefix)) { leaf=name.mid(prefix.size()); return force; }
      // CreateForceBody changes the canonical body prefix while other fields
      // in the same pending transaction still use the original force name.
      const auto original=QString::fromStdString(force->GetName())+".";
      if (force->IsOfType("PolyhedronGravityModel") && name.startsWith(original)) { leaf=name.mid(original.size()); return force; }
   }
   return nullptr;
}
}
using namespace GmatQtResourceProperties;

QString regionResourceScript(GmatBase &object)
{
   auto result=QString::fromStdString(object.GetGeneratingString(Gmat::SCRIPTING));
   if (!object.IsOfType("PlanetographicRegion")) return result;
   const auto name=QString::fromStdString(object.GetName());
   // File-backed initialization fills the coordinate lists for computation.
   // Persist the chosen input mode, not those derived lists alongside the file.
   const QRegularExpression fields("^[ \\t]*(?:GMAT[ \\t]+)?"+QRegularExpression::escape(name)+
      "\\.(?:Latitude|Longitude|AreaFileName)[ \\t]*=[^\\r\\n]*;[^\\r\\n]*(?:\\r?\\n|$)",QRegularExpression::MultilineOption);
   result.remove(fields);
   if (!result.endsWith('\n')) result+='\n';
   auto file=QString::fromStdString(object.GetStringParameter("AreaFileName"));
   if (!file.isEmpty()) {
      file.replace("'","''"); result+="GMAT "+name+".AreaFileName = '"+file+"';\n";
   } else for (const auto &field:QStringList{"Latitude","Longitude"}) {
      const Rvector vector=object.GetRvectorParameter(field.toStdString()); QStringList cells;
      for (int i=0;i<vector.GetSize();++i) cells.append(QString::number(vector[i],'g',17));
      if (!cells.isEmpty()) result+="GMAT "+name+"."+field+" = ["+cells.join(' ')+"];\n";
   }
   return result;
}


QStringList pythonModuleNames()
{
   QStringList names;
   for (const auto &path:FileManager::Instance()->GetAllPythonModulePaths())
      for (const auto &file:QDir(QString::fromStdString(path)).entryInfoList({"*.py"},QDir::Files|QDir::Readable,QDir::Name)) {
         const auto module=file.completeBaseName(); if (!module.startsWith('_') && !names.contains(module)) names.append(module);
      }
   return names;
}
QString dimensionlessResourceUnit(GmatBase &object,const QString &name)
{
   const auto components=[&](const QStringList &prefixes) {
      for(const auto &prefix:prefixes)for(const auto &axis:QStringList{"X","Y","Z"})
         if(name==prefix+axis)return true;
      return false;
   };
   bool dimensionless=false;
   if(object.IsOfType(Gmat::HARDWARE))
      dimensionless=components({"Direction","SecondDirection"});
   if(object.IsOfType(Gmat::ATTITUDE))
      dimensionless=components({"NutationReferenceVector","BodySpinAxis","BodyAlignmentVector","BodyConstraintVector"});
   if(object.GetTypeName()=="LocalAlignedConstrained")
      dimensionless=components({"AlignmentVector","ConstraintVector","ConstraintReferenceVector"});
   if(object.IsOfType(Gmat::SPACECRAFT))
      dimensionless=QStringList{"ECC","EquinoctialH","EquinoctialK","EquinoctialP","EquinoctialQ",
         "ModEquinoctialF","ModEquinoctialG","ModEquinoctialH","ModEquinoctialK",
         "AltEquinoctialP","AltEquinoctialQ","BrouwerShortECC","BrouwerLongECC",
         "Cd","Cr","CdSigma","CrSigma","AtmosDensityScaleFactor","AtmosDensityScaleFactorSigma",
         "SPADDragScaleFactor","SPADDragScaleFactorSigma","SPADSRPScaleFactor","SPADSRPScaleFactorSigma","ModelScale"}.contains(name);
   if(object.IsOfType(Gmat::CELESTIAL_BODY))
      dimensionless=QStringList{"ECC","Flattening","3DModelScale"}.contains(name);
   if(object.IsOfType(Gmat::FIELD_OF_VIEW)&&name=="Alpha")dimensionless=true;
   if(object.IsOfType("OrbitView")&&name=="ViewScaleFactor")dimensionless=true;
   if(object.IsOfType("IntrusionLocator")&&name=="MinimumPhase")dimensionless=true;
   if(object.IsOfType("Thruster")&&name=="MixRatio")dimensionless=true;
   if(object.IsOfType("ThrustSegment"))
      dimensionless=QStringList{"ThrustScaleFactor","ThrustScaleFactorSigma","MassFlowScaleFactor","ThrustAngleConstraintVector"}.contains(name);
   if(object.IsOfType("BatchEstimator"))
      dimensionless=QStringList{"ILSEMultiplicativeConstant","OLSEMultiplicativeConstant","RelativeTol"}.contains(name);
   if(object.GetTypeName()=="BulirschStoer")
      dimensionless=QStringList{"MinimumReduction","MaximumReduction"}.contains(name);
   if(object.IsOfType("SeqEstimator"))
      dimensionless=QStringList{"MeasDeweightingCoefficient","ScaledResidualThreshold"}.contains(name);
   if(object.IsOfType("Smoother")&&name=="MeasDeweightingCoefficient")dimensionless=true;
   if(object.IsOfType("FirstOrderGaussMarkov"))
      dimensionless=QStringList{"SteadyStateValue","SteadyStateSigma"}.contains(name);
   return dimensionless?QString("dimensionless"):QString();
}

static QString countResourceUnit(GmatBase &object,const QString &name)
{
   if (object.IsOfType(Gmat::DATA_FILTER) && name=="RecordNumbers") return "record indices";
   if (object.IsOfType("Solver") && name=="MaximumIterations") return "iterations";
   if (object.IsOfType("BatchEstimator")) {
      if (name=="FreezeIteration") return "iteration number";
      if (name=="ILSEMaximumIterations" || name=="MaxConsecutiveDivergences") return "iterations";
   }
   if (object.IsOfType("Optimizer")) {
      if (name=="MaximumFunctionEvals") return "evaluations";
      if (name=="MaximumLineSearches") return "searches";
   }
   if (object.IsOfType("Propagator") && name=="MaxStepAttempts") return "attempts";
   if (object.IsOfType("EphemerisFile") && name=="InterpolationOrder") return "order";
   if (object.IsOfType("ContactLocator") && name=="ReportPrecision") return "digits";
   if (object.GetTypeName()=="MessageWindow" && name=="Precision") return "digits";
   if (object.IsOfType("ReportFile")) {
      if (name=="ColumnWidth") return "characters";
      if (name=="Precision") return "digits";
   }
   if (object.IsOfType("OrbitView") || object.IsOfType("GroundTrack") || object.IsOfType("GroundTrackPlot")) {
      if (name=="IntegrationStepsToSkip") return "steps";
      if (name=="DataCollectFrequency" || name=="UpdatePlotFrequency") return "samples";
      if (name=="MaxPlotPoints") return "points";
      if (name=="NumPointsToRedraw") return "segments";
      if (name=="StarCount") return "stars";
   }
   return {};
}

QString electricThrusterCoefficientUnit(const QString &name)
{
   static const QRegularExpression coefficient("^(ThrustCoeff|MassFlowCoeff)([1-5])$");
   const auto match=coefficient.match(name);
   if (!match.hasMatch()) return {};
   const int power=match.captured(2).toInt()-1;
   const QString base=match.captured(1)=="ThrustCoeff" ? "mN" : "mg/s";
   return base+(power==0 ? QString() : power==1 ? "/kW" : "/kW^"+QString::number(power));
}

QString epochInputUnit(const QString &format)
{
   if (format.endsWith("ModJulian")) return "days ("+format+")";
   if (format.endsWith("Gregorian")) return "calendar date ("+format+")";
   return {};
}

QString resourceEpochFormatField(GmatBase &object,const QString &name)
{
   if (auto *setup=dynamic_cast<PropSetup *>(&object))
      if (auto *propagator=setup->GetPropagator()) return resourceEpochFormatField(*propagator,name);
   if (object.IsOfType("Spacecraft") && name=="Epoch") return "DateFormat";
   if (object.IsOfType("SeqEstimator") && name=="WarmStartEpoch") return "WarmStartEpochFormat";
   if (object.IsOfType("EventLocator") && (name=="InitialEpoch" || name=="FinalEpoch")) return "InputEpochFormat";
   if ((hasEpochInterval(object) || object.IsOfType("EphemerisFile")) &&
       (name=="InitialEpoch" || name=="FinalEpoch")) return "EpochFormat";
   if (object.IsOfType("PowerSystem") && name=="InitialEpoch") return "EpochFormat";
   if (object.IsOfType("Transmitter") && name=="ReferenceEpoch") return "EpochFormat";
   if (object.IsOfType("EphemerisPropagator") && name=="StartEpoch") return "EpochFormat";
   return {};
}

QVector<ResourceProperty> resourceProperties(GmatBase &object)
{
   QVector<ResourceProperty> fields;
   if (auto *body=dynamic_cast<CelestialBody *>(&object)) {
      // Use the same editable fields and value representation as the body
      // commit route. In particular, kernel lists contain one path per line.
      for (const auto &source:celestialBodyFields(*body)) {
         if (source.readOnly) continue;
         ResourceProperty field;
         field.name=source.name; field.value=source.value; field.help=source.label;
         field.unit=dimensionlessResourceUnit(object,field.name);
         field.choices=source.choices;
         field.color=source.type==Gmat::COLOR_TYPE;
         field.fileList=source.files; field.list=source.files;
         field.filename=source.filename || source.files;
         field.fileInput=field.filename;
         if (source.name=="RotationDataSource") {
            field.choices={QString::fromStdString(Gmat::ROTATION_DATA_SOURCE_STRINGS[body->GetDefaultRotationSource()]),"SPICE"};
            field.choices.removeDuplicates();
         }
         fields.append(field);
      }
      return fields;
   }
   std::optional<Rvector6> orbit;
   QVector<Integer> parameterIds;
   for (Integer id = 0; id < object.GetParameterCount(); ++id) parameterIds.append(id);
   // fmincon exposes its named options as aliases outside parameterCount.
   // Use the plugin's own option list and metadata for the ordinary editor.
   if (object.GetTypeName()=="FminconOptimizer")
      for (const auto &name:object.GetStringArrayParameter("Options")) {
         const auto id=object.GetParameterID(name);
         if (!parameterIds.contains(id)) parameterIds.append(id);
      }
   for (const Integer id:parameterIds) {
      try {
         // Subscriber visibility separates editable output settings from the
         // window layout/state metadata that is still valid in saved scripts.
         if (object.IsOfType(Gmat::SUBSCRIBER) && !object.IsParameterVisible(id)) continue;
         // Array values are marked read-only for ordinary property syntax;
         // their specialized editor writes the array's indexed initial values.
         const bool arrayValues=object.GetTypeName()=="Array" && object.GetParameterText(id)=="RmatValue";
         // GroundTrack hides a default texture from serialization; wx still
         // permits replacing it through its dedicated texture-map control.
         const bool groundTexture=object.GetTypeName()=="GroundTrack" && object.GetParameterText(id)=="TextureMap";
         const auto fieldName=QString::fromStdString(object.GetParameterText(id));
         if (auto *point=dynamic_cast<CalculatedPoint *>(&object); point && point->IsBuiltIn() && fieldName!="OrbitColor" && fieldName!="TargetColor") continue;
         const bool thrusterSetting=(object.IsOfType("Thruster") && QStringList{"Origin","Axes","MixRatio"}.contains(fieldName)) ||
            (object.IsOfType("ImpulsiveBurn") && QStringList{"Origin","Axes"}.contains(fieldName));
         const bool ephemerisSetting=object.IsOfType("EphemerisFile") && QStringList{"DistanceUnit","IncludeEventBoundaries","OutputTimeSystem"}.contains(fieldName);
         // This input becomes writable for serialization only once populated.
         // The GUI must offer the first selection as well as later replacement.
         const bool ephemerisInput=object.IsOfType("Spacecraft") && fieldName=="EphemerisName";
         bool orbitElementId=false;
         if (object.IsOfType("Spacecraft")) for (int i=1;i<=6;++i) orbitElementId=orbitElementId || id==object.GetParameterID("Element"+std::to_string(i));
         if (object.IsParameterReadOnly(id) && !arrayValues && !orbitElementId && !groundTexture && !thrusterSetting && !ephemerisSetting && !ephemerisInput && !externalForceSetting(object,fieldName)) continue;
         ResourceProperty field;
         field.name = QString::fromStdString(object.GetParameterText(id));
         if (object.IsOfType("Spacecraft") && field.name=="StateType") continue; // Deprecated input-state alias; DisplayStateType is the GUI choice.
         field.unit = QString::fromStdString(object.GetParameterUnit(id));
         if(field.unit.isEmpty())field.unit=dimensionlessResourceUnit(object,field.name);
         if(field.unit.isEmpty())field.unit=countResourceUnit(object,field.name);
         if (field.unit.isEmpty()) {
            const auto format=resourceEpochFormatField(object,field.name);
            if (!format.isEmpty()) field.unit=epochInputUnit(QString::fromStdString(object.GetStringParameter(format.toStdString())));
         }
         if (field.unit.isEmpty() && object.IsOfType("Transponder") && field.name=="TurnAroundRatio") field.unit="dimensionless";
         if (field.unit.isEmpty() && object.IsOfType("EphemerisFile") && field.name=="StepSize") field.unit="s";
         if (field.unit.isEmpty() && object.GetTypeName()=="FminconOptimizer") {
            const QMap<QString,QString> units={{"DiffMaxChange","scaled-variable units"},{"DiffMinChange","scaled-variable units"},
               {"MaxFunEvals","evaluations"},{"TolX","dimensionless or scaled-variable units"},
               {"TolFun","dimensionless or objective/gradient units"},{"TolCon","constraint units"}};
            field.unit=units.value(field.name);
            if (!field.unit.isEmpty()) field.help="MATLAB receives the Vary-scaled variables. Relative stopping tests are dimensionless; absolute tests retain the variable, objective, gradient or constraint units of the selected criterion. TolFun is the legacy function/optimality tolerance.";
         }
         if (field.unit.isEmpty() && object.GetTypeName()=="Array" && field.name=="RmatValue") {
            field.unit="user-defined per element";
            field.help="Each element uses the units of its intended calculation. An array has no single automatic physical unit, and values are not converted.";
         }
         if (field.unit.isEmpty()) {
            if ((object.IsOfType("Spacecraft") || object.IsOfType(Gmat::CELESTIAL_BODY)) &&
                QStringList{"NAIFId","NAIFIdReferenceFrame"}.contains(field.name)) field.unit="identifier";
            if (object.IsOfType("TrackingFileSet") && field.name=="SimTDRSSmarId") field.unit="identifier";
            if (object.IsOfType("TrackingFileSet") && field.name=="SimTDRSTrackerType") field.unit="type code";
         }
         if (field.unit.isEmpty() && object.IsOfType("BatchEstimator") &&
             QStringList{"AbsoluteTol","OLSEAdditiveConstant","OLSEInitialRMSSigma"}.contains(field.name)) {
            field.unit="weighted-residual units";
            field.help="Dimensionless with nonzero covariance weighting; observation-value units when zero covariance uses a unit weight.";
         }
         if (field.unit.isEmpty() && (object.IsOfType("SeqEstimator") || object.IsOfType("Smoother")) && field.name=="MeasDeweightingSigmaThreshold")
            field.unit="km";
         if (field.unit.isEmpty() && object.IsOfType("Propagator")) {
            if (QStringList{"InitialStepSize","MinStep","MaxStep","StepSize"}.contains(field.name)) field.unit="s";
            else if (QStringList{"Accuracy","LowerError","TargetError"}.contains(field.name)) {
               field.unit="error-metric units";
               field.help="Dimensionless for normalized error branches; propagated-component units for absolute-error fallbacks. The selected error control determines the scale.";
            }
         }
         if (field.unit.isEmpty() && (object.IsOfType("Yukon") || object.IsOfType("VF13ad"))) {
            if (field.name=="FeasibilityTolerance") {
               field.unit="constraint units";
               field.help="Constraint-residual numerical units. Use consistent scaling for unlike constraints; no automatic physical-unit conversion is applied.";
            } else if (object.IsOfType("Yukon")) {
               if (field.name=="FunctionTolerance") {
                  field.unit="dimensionless or objective units";
                  field.help="Relative objective change when the absolute previous cost exceeds 1e-7; absolute objective change otherwise.";
               } else if (field.name=="OptimalityTolerance") {
                  field.unit="Lagrangian-gradient units";
                  field.help="Gradient components use the objective and solver-variable numerical scales. Normalize them consistently.";
               } else if (field.name=="MaximumElasticWeight") field.unit="objective / residual units";
            } else if (field.name=="Tolerance") field.unit="objective units";
         }
         if (field.unit.isEmpty() && object.IsOfType("AcceptFilter") && field.name=="ThinningFrequency")
            field.unit=object.GetStringParameter("ThinMode")=="Time" ? "s" : "records";
         if (field.unit.isEmpty() && object.IsOfType("EventLocator") && field.name=="RootTolerance")
            field.unit="s";
         if (field.unit.isEmpty() && object.GetTypeName()=="TextEphemFile" && field.name=="Interval")
            field.unit="s";
         // Physical inputs whose native classes omit display-unit metadata.
         // Keep native units authoritative and scope each fallback by type.
         static const QMap<QString,QString> physicalUnits={
            {"Spacecraft.DryMass","kg"},
            {"ContactLocator.StepSize","s"},{"ContactLocator.IntervalStepSize","s"},
            {"EclipseLocator.StepSize","s"},{"IntrusionLocator.StepSize","s"},
            {"ExtendedKalmanFilter.DelayRectifyTimeSpan","s"},{"ExtendedKalmanFilter.PredictTimeSpan","s"},
            {"Smoother.DelayRectifyTimeSpan","s"},{"Smoother.PredictTimeSpan","s"},
            {"ProcessNoiseModel.UpdateTimeStep","s"},{"Simulator.MeasurementTimeStep","s"},
            {"Transponder.HardwareDelay","s"},{"TrackingFileSet.TimeGapForPassBreak","s"},
            {"TrackingFileSet.MaxCentralAngleOfRayPath","deg"},
            {"ConicalFOV.FieldOfViewAngle","deg"},{"RectangularFOV.AngleHeight","deg"},{"RectangularFOV.AngleWidth","deg"},
            {"GroundStation.Humidity","percent"},{"GroundStation.Pressure","hPa"},{"GroundStation.Temperature","K"}};
         if (field.unit.isEmpty()) field.unit=physicalUnits.value(QString::fromStdString(object.GetTypeName())+"."+field.name);
         // Native hardware metadata omits the documented metre offsets.
         if (field.unit.isEmpty() && object.IsOfType(Gmat::HARDWARE) &&
             QStringList{"HWOriginInBCSX","HWOriginInBCSY","HWOriginInBCSZ"}.contains(field.name))
            field.unit="m";
         if (field.unit.isEmpty() && object.IsOfType("Spacecraft") &&
             QStringList{"ModelOffsetX","ModelOffsetY","ModelOffsetZ"}.contains(field.name))
            field.unit="model units";
         if (field.unit.isEmpty() && object.IsOfType(Gmat::ATTITUDE)) {
            static const QRegularExpression component("^(Q[1-4]|MRP[1-3]|DCM[1-3][1-3])$");
            if (component.match(field.name).hasMatch() ||
                QStringList{"Quaternion","MRPs","DirectionCosineMatrix","OffsetQuaternion"}.contains(field.name))
               field.unit="dimensionless";
         }
         if (field.unit.isEmpty() && object.IsOfType("Thruster") &&
             QStringList{"DutyCycle","ThrustScaleFactor","ThrustDirection1",
                "ThrustDirection2","ThrustDirection3","FixedEfficiency"}.contains(field.name))
            field.unit="dimensionless";
         if (field.unit.isEmpty() && object.IsOfType("ChemicalThruster")) {
            static const QRegularExpression coefficient("^([CK])(1[0-6]|[1-9])$");
            const auto match=coefficient.match(field.name);
            if (match.hasMatch()) {
               const auto &units=object.GetStringArrayParameter(match.captured(1)=="C" ? "C_UNITS" : "K_UNITS");
               const int index=match.captured(2).toInt()-1;
               if (index<int(units.size())) field.unit=QString::fromStdString(units[index]);
            }
         }
         if (field.unit.isEmpty() && object.IsOfType("ElectricThruster"))
            field.unit=electricThrusterCoefficientUnit(field.name);
         if (field.unit.isEmpty() && object.IsOfType("Transmitter") &&
             QStringList{"FrequencyBias","FrequencyBiasSigma"}.contains(field.name))
            field.unit="MHz, MHz/s, MHz/s^2, ...";
         if (field.unit.isEmpty() && object.IsOfType("ThrustSegment") &&
             QStringList{"ThrustAngle1","ThrustAngle2","ThrustAngle1Sigma","ThrustAngle2Sigma"}.contains(field.name))
            field.unit="deg, deg/s, deg/s^2, ...";
         if (object.IsOfType("ErrorModel") && field.name=="NoiseSigma") field.unit=QString::fromStdString(object.GetParameterUnit(object.GetParameterID("Bias")));
         if (object.IsOfType(Gmat::AXIS_SYSTEM) && field.name=="Epoch") field.unit="A1ModJulian";
         switch (object.GetParameterType(id)) {
         case Gmat::RVECTOR_TYPE: {
            field.resizableVector=isResizableResourceVector(object,field.name);
            const auto &vector=object.GetRvectorParameter(id);
            field.rows=1; field.columns=vector.GetSize();
            QStringList values;
            for (int i=0;i<field.columns;++i) values.append(QString::number(vector[i],'g',17));
            field.value=values.join(" "); break;
         }
         case Gmat::RMATRIX_TYPE: {
            const auto &matrix=object.GetRmatrixParameter(id);
            field.rows=matrix.GetNumRows(); field.columns=matrix.GetNumColumns();
            QStringList rows;
            for (int r=0;r<field.rows;++r) {
               QStringList values;
               for (int c=0;c<field.columns;++c) values.append(QString::number(matrix(r,c),'g',17));
               rows.append(values.join(" "));
            }
            field.value=rows.join("; "); break;
         }
         case Gmat::REAL_TYPE: {
            bool orbitElement=false;
            if (auto *spacecraft=dynamic_cast<Spacecraft *>(&object)) for (int element=1;element<=6;++element) {
               if (id!=spacecraft->GetParameterID("Element"+std::to_string(element))) continue;
               // Read the complete displayed state. Individual anomaly getters
               // are not a substitute for the converted state's sixth element.
               if (!orbit) orbit=spacecraft->GetState(spacecraft->GetStringParameter("DisplayStateType"));
               field.name=spacecraftOrbitElementNames(object)[element-1];
               field.unit=QString::fromStdString(spacecraft->GetStringParameter("Element"+std::to_string(element)+"Units"));
               if(field.unit.isEmpty())field.unit=dimensionlessResourceUnit(object,field.name);
               field.value=QString::number((*orbit)[element-1],'g',17); orbitElement=true; break;
            }
            if (!orbitElement) field.value=QString::number(object.GetRealParameter(id),'g',17);
            break;
         }
         case Gmat::INTEGER_TYPE: field.value = QString::number(object.GetIntegerParameter(id)); break;
         case Gmat::UNSIGNED_INT_TYPE: field.value = QString::number(object.GetUnsignedIntParameter(id)); break;
         case Gmat::BOOLEANARRAY_TYPE: {
            if (!object.IsOfType("OrbitView") || field.name!="DrawObject") continue;
            QStringList values;
            for (const auto &name:object.GetStringArrayParameter("Add")) values.append(static_cast<OrbitPlot &>(object).GetShowObject(name) ? "true" : "false");
            field.value=values.join(" "); break;
         }
         case Gmat::BOOLEAN_TYPE:
            field.choices = {"true", "false"}; field.value = object.GetBooleanParameter(id) ? "true" : "false"; break;
         case Gmat::ON_OFF_TYPE:
            field.choices = {"On", "Off"}; field.value = QString::fromStdString(object.GetOnOffParameter(id)); break;
         case Gmat::ENUMERATION_TYPE:
            for (const auto &choice : object.GetPropertyEnumStrings(id)) field.choices.append(QString::fromStdString(choice));
            field.value=QString::fromStdString(object.GetStringParameter(id)); break;
         case Gmat::COLOR_TYPE: field.color=true; [[fallthrough]];
         case Gmat::STRING_TYPE:
         case Gmat::FILENAME_TYPE:
         case Gmat::OBJECT_TYPE:
            field.value = QString::fromStdString(object.IsOfType("Imager") && field.name=="FieldOfView" ? object.GetRefObjectName(Gmat::FIELD_OF_VIEW) : object.GetStringParameter(id));
            break;
         case Gmat::STRINGARRAY_TYPE:
         case Gmat::OBJECTARRAY_TYPE:
            if ((object.IsOfType("Simulator") || object.IsOfType("Estimator")) && field.name=="Propagator") {
               if (object.IsOfType("Estimator")) { const auto names=object.GetStringArrayParameter(id); field.value=names.empty() ? QString() : QString::fromStdString(names.front()); }
               else field.value=QString::fromStdString(object.GetStringParameter(id));
               break;
            }
            if (!isResourceList(object, field.name)) continue;
            for (const auto &entry : object.GetStringArrayParameter(id)) field.choices.append(QString::fromStdString(entry));
            field.fileList=isResourceFileList(object,field.name);
            field.value = field.choices.join(field.fileList ? "\n" : ", ");
            field.choices.clear(); field.list = true; break;
         default: continue;
         }
         const bool atmosphereFile=object.IsOfType("DragForce") && QStringList{"CSSISpaceWeatherFile","SchattenFile","InputFile"}.contains(field.name);
         field.filename=field.fileList || object.GetParameterType(id)==Gmat::FILENAME_TYPE || atmosphereFile || ephemerisInput;
         if (field.filename) {
            const auto type=object.GetTypeName();
            field.fileOutput=object.IsOfType("ReportFile") || object.IsOfType("EphemerisFile") || object.IsOfType("EventLocator") ||
               (object.IsOfType("TrackingFileSet") && field.name=="FileName") ||
               (object.IsOfType("Solver") && field.name=="ReportFile") ||
               (object.IsOfType("Estimator") && (field.name=="MatlabFile" || field.name=="DataFile"));
            field.fileInput=atmosphereFile || object.IsOfType("GroundStation") || object.IsOfType("Function") || object.IsOfType("Spacecraft") ||
               type=="GroundTrack" || type=="GroundTrackPlot" || type=="FileInterface" || type=="ThrustHistoryFile" ||
               type=="CustomFOV" || type=="Code500" || type=="CCSDS-OEM" || type=="STK";
            if (object.IsOfType("TrackingFileSet") && field.name=="RampTable") field.fileInput=true;
         }
         if (object.IsOfType("Spacecraft") && field.name=="OrbitParameterAccess")
            field.help="Native keeps RMAG and SemilatusRectum writable. Worksheet makes these two calculation parameters read-only for this spacecraft. Select before the mission sequence; reads and other parameter access rules are unchanged.";
         if (object.GetTypeName()=="BulirschStoer" && field.name=="MinimumTolerance") {
            field.unit="error-metric units";
            field.help="Optional tolerance floor from 0 to 1, in the same normalized or absolute error units as Accuracy. Zero disables it. Effective tolerance is the larger of Accuracy and MinimumTolerance; Accuracy retains the requested value.";
         }
         if (object.IsOfType("PolyhedronGravityModel")) {
            if (field.name=="ShapeFileName") {
               field.filename=true; field.fileInput=true;
               field.help="Closed triangle mesh with outward face winding. Vertex coordinates are in kilometres.";
            }
            if (field.name=="BodyDensity") field.unit="kg/m^3";
            if (field.name=="CreateForceBody")
               for (const auto &body:Moderator::Instance()->GetListOfObjects(Gmat::CELESTIAL_BODY)) field.references.append(QString::fromStdString(body));
         }
         if (object.IsOfType("ExternalModel") && field.name=="ScriptFileName") {
            // This engine field is typed as a filename but Python imports its
            // value as a module name. A file chooser would store an invalid
            // absolute path and lose portability when saving the mission.
            field.filename=false; field.fileInput=false;
            field.help="Python module name without .py, found in the configured Python search paths. Imported code is cached; restart GMAT after changing the Python module.";
            field.references=pythonModuleNames();
         }
         if (object.IsOfType("ODEModel") && field.name=="ErrorControl")
            field.choices={"RSSState","LargestState","None","LargestStep","RSSStep"};
         if (object.IsOfType("SeqEstimator")) {
            if (field.name=="InputWarmStartFile" || field.name=="OutputWarmStartFile") {
               field.filename=true; field.fileInput=field.name=="InputWarmStartFile"; field.fileOutput=!field.fileInput;
               field.help=field.fileInput ? "Filter state and covariance CSV. Leave empty for a cold start." : "Filter state and covariance CSV. Leave empty to disable warm-start output.";
            }
            if (field.name=="WarmStartEpochFormat") for (const auto &format:TimeSystemConverter::Instance()->GetValidTimeRepresentations()) field.choices.append(QString::fromStdString(format));
            if (field.name=="WarmStartEpoch") {
               field.references={"FirstMeasurement","LastWarmStartRecord"};
               field.help="Enter a date in WarmStartEpochFormat, or select a boundary. FirstMeasurement requires an earlier seed record; LastWarmStartRecord requires later observations. Changing format converts an explicit date.";
            }
         }
         const bool processType=object.IsOfType("ProcessNoiseModel") && field.name=="Type";
         const bool parameterModel=object.IsOfType("EstimatedParameter") && field.name=="Model";
         if (processType || parameterModel) {
            for (const auto &type:Moderator::Instance()->GetListOfFactoryItems(GmatType::GetTypeId(processType ? "ProcessNoise" : "EstimatedParameterModel"))) field.choices.append(QString::fromStdString(type));
            field.help="Changing model installs its default settings. Apply, then reopen the resource to edit the new model's parameters.";
         }
         if (object.IsOfType("Smoother") && field.name=="Filter") {
            field.references.clear();
            for (const auto &name:Moderator::Instance()->GetListOfObjects(Gmat::SOLVER)) {
               auto *filter=Moderator::Instance()->GetConfiguredObject(name);
               if (filter && filter->IsOfType("SeqEstimator")) field.references.append(QString::fromStdString(name));
            }
         }
         if (object.GetParameterType(id)==Gmat::OBJECT_TYPE || object.GetParameterType(id)==Gmat::OBJECTARRAY_TYPE) {
            try {
               auto type=object.IsOfType("Formation") && field.name=="Add" ? Gmat::SPACECRAFT : object.GetPropertyObjectType(id);
               if (object.IsOfType(Gmat::AXIS_SYSTEM)) {
                  if (field.name=="Primary" || field.name=="Secondary" || field.name=="ReferenceObject") type=Gmat::SPACE_POINT;
                  if (field.name=="ConstraintCoordinateSystem") type=Gmat::COORDINATE_SYSTEM;
               }
               if (type!=Gmat::UNKNOWN_OBJECT) for (const auto &name:Moderator::Instance()->GetListOfObjects(type))
                  field.references.append(QString::fromStdString(name));
               field.references.removeDuplicates(); field.references.sort();
            } catch (BaseException &) {} // Keep editable text for plugin-defined reference types.
         }
         if (object.IsOfType("PropSetup")) {
            if (field.name=="Type") {
               field.references.clear();
               for (const auto &type:Moderator::Instance()->GetListOfFactoryItems(Gmat::PROPAGATOR)) field.choices.append(QString::fromStdString(type));
            }
            if (field.name=="FM") {
               field.references.clear();
               for (const auto &name:Moderator::Instance()->GetListOfObjects(Gmat::ODE_MODEL)) field.references.append(QString::fromStdString(name));
               field.references.removeDuplicates(); field.references.sort();
            }
         }
         if (object.IsOfType("Thruster") || object.IsOfType("ImpulsiveBurn")) {
            if (field.name=="CoordinateSystem") {
               field.references.clear(); field.references.append("Local");
               for (const auto &name:Moderator::Instance()->GetListOfObjects(Gmat::COORDINATE_SYSTEM)) field.references.append(QString::fromStdString(name));
            }
            if (field.name=="Origin") {
               field.references.clear();
               for (const auto &name:Moderator::Instance()->GetListOfObjects(Gmat::CELESTIAL_BODY)) field.references.append(QString::fromStdString(name));
               field.references.removeDuplicates(); field.references.sort();
            }
            if (field.name=="Tank") {
               field.references.clear();
               for (const auto &name:Moderator::Instance()->GetListOfObjects(Gmat::FUEL_TANK)) {
                  auto *tank=Moderator::Instance()->GetConfiguredObject(name);
                  if (tank && (object.IsOfType("ImpulsiveBurn") || tank->IsOfType(object.IsOfType("ElectricThruster") ? "ElectricTank" : "ChemicalTank"))) field.references.append(QString::fromStdString(name));
               }
            }
         }
         if (object.IsOfType("OrbitView")) {
            const bool camera=QStringList{"ViewPointReference","ViewPointVector","ViewDirection"}.contains(field.name);
            const bool frame=field.name=="CoordinateSystem" || field.name=="ViewUpCoordinateSystem";
            if (camera || frame) {
               field.references.clear();
               for (const auto &name:Moderator::Instance()->GetListOfObjects(camera ? Gmat::SPACE_POINT : Gmat::COORDINATE_SYSTEM)) field.references.append(QString::fromStdString(name));
            }
            if (field.name=="ViewUpAxis" && field.choices.isEmpty()) field.choices={"X","Y","Z","-X","-Y","-Z"};
         }
         if (object.IsOfType("Spacecraft") && field.name=="DisplayStateType") {
            auto *frame=dynamic_cast<CoordinateSystem *>(Moderator::Instance()->GetConfiguredObject(object.GetStringParameter("CoordinateSystem")));
            auto *origin=frame ? Moderator::Instance()->GetConfiguredObject(frame->GetStringParameter("Origin")) : nullptr;
            const auto *types=StateConversionUtil::GetStateTypeList();
            for (int i=0;i<StateConversionUtil::GetTypeCount();++i) {
               if (StateConversionUtil::RequiresCelestialBodyOrigin(types[i]) && (!origin || !origin->IsOfType(Gmat::CELESTIAL_BODY))) continue;
               if (StateConversionUtil::RequiresFixedCoordinateSystem(types[i]) && (!frame || !frame->AreAxesOfType("BodyFixedAxes"))) continue;
               if ((types[i]=="BrouwerMeanShort" || types[i]=="BrouwerMeanLong") &&
                   (!origin || origin->GetName()!="Earth")) continue;
               field.choices.append(QString::fromStdString(types[i]));
            }
         }
         if (object.IsOfType("SolarPowerSystem") && field.name=="ShadowModel") field.choices={"None","DualCone"};
         if (object.IsOfType("LibrationPoint")) {
            if (field.name=="Point") field.choices={"L1","L2","L3","L4","L5"};
            if (field.name=="Primary" || field.name=="Secondary") {
               field.references.clear();
               for (const auto &name:Moderator::Instance()->GetListOfObjects(Gmat::SPACE_POINT)) {
                  auto *point=Moderator::Instance()->GetConfiguredObject(name);
                  const auto *barycenter=dynamic_cast<Barycenter *>(point);
                  if (point && (point->IsOfType("CelestialBody") || point->IsOfType("Barycenter")) && name!="SolarSystemBarycenter" &&
                      (!barycenter || !barycenter->UsesSolarSystemEphemeris())) field.references.append(QString::fromStdString(name));
               }
               field.references.removeDuplicates(); field.references.sort();
            }
         }
         if (object.IsOfType("Barycenter") && field.name=="BodyNames") {
            field.references.clear();
            for (const auto &name:Moderator::Instance()->GetListOfObjects(Gmat::CELESTIAL_BODY)) field.references.append(QString::fromStdString(name));
            field.references.sort();
         }
         if (object.IsOfType("ErrorModel")) {
            if (field.name=="Type") field.choices=trackingMeasurementTypes();
            if (field.name=="SolveFors") field.references={"Bias","PassBiases"};
         }
         if (object.GetTypeName()=="Receiver" && field.name=="ErrorModels") {
            field.references.clear();
            for (const auto &name:Moderator::Instance()->GetListOfObjects(Gmat::ERROR_MODEL)) field.references.append(QString::fromStdString(name));
         }
         if (object.GetTypeName()=="Transmitter" && field.name=="SolveFors") field.references={"FrequencyBias"};
         if (object.IsOfType("FirstOrderGaussMarkov") && field.name=="SolveFor") field.choices={"Cd","AtmosDensityScaleFactor"};
         if (object.IsOfType("ThrustHistoryFile") && field.name=="AddThrustSegment") {
            field.references.clear();
            for (const auto &name:Moderator::Instance()->GetListOfObjects(Gmat::INTERFACE)) {
               auto *segment=Moderator::Instance()->GetConfiguredObject(name);
               if (segment && segment->IsOfType("ThrustSegment")) field.references.append(QString::fromStdString(name));
            }
         }
         if (object.IsOfType("ThrustSegment")) {
            if (field.name=="MassSource") {
               field.references.clear(); for (const auto &name:Moderator::Instance()->GetListOfObjects(Gmat::FUEL_TANK)) field.references.append(QString::fromStdString(name));
            }
            if (field.name=="SolveFors") field.references={"ThrustScaleFactor","ThrustAngle1","ThrustAngle2"};
         }
         if (hasEpochInterval(object) && field.name=="EpochFormat") {
            field.choices.clear(); for (const auto &format:TimeSystemConverter::Instance()->GetValidTimeRepresentations()) field.choices.append(QString::fromStdString(format));
         }
         if (object.IsOfType("EphemerisPropagator")) {
            if (field.name=="EpochFormat") { field.choices.clear(); for (const auto &format:TimeSystemConverter::Instance()->GetValidTimeRepresentations()) field.choices.append(QString::fromStdString(format)); }
            if (field.name=="StartEpoch") { field.choices={"FromSpacecraft","EphemStart"}; field.help="Explicit epoch in EpochFormat, spacecraft epoch, or first ephemeris epoch. Changing format converts an explicit date."; }
         }
         if ((object.IsOfType("TrackingFileSet") || object.IsOfType("Estimator")) && field.name=="DataFilters") {
            field.references.clear(); for (const auto &name:Moderator::Instance()->GetListOfObjects(Gmat::DATA_FILTER)) field.references.append(QString::fromStdString(name));
         }
         if (object.IsOfType(Gmat::DATA_FILTER)) {
            if (field.name=="ThinMode") field.choices={"Frequency","Time"};
            if (field.name=="DataTypes") { field.references=trackingMeasurementTypes(); field.references.prepend("All"); }
            if (field.name=="ObservedObjects" || field.name=="Trackers") {
               field.references={"All"};
               for (const auto &name:Moderator::Instance()->GetListOfObjects(Gmat::SPACE_POINT)) {
                  auto *participant=Moderator::Instance()->GetConfiguredObject(name);
                  if (participant && (participant->IsOfType("Spacecraft") || (field.name=="Trackers" && participant->IsOfType("GroundStation")))) field.references.append(QString::fromStdString(name));
               }
            }
         }
         if (object.IsOfType("Imager") && field.name=="FieldOfView") {
            field.references.clear();
            for (const auto &name:Moderator::Instance()->GetListOfObjects(Gmat::FIELD_OF_VIEW)) field.references.append(QString::fromStdString(name));
         }
         if (object.IsOfType("GroundStation") && (field.name=="ErrorModels" || field.name=="AddHardware")) {
            field.references.clear();
            for (const auto &name:Moderator::Instance()->GetListOfObjects(field.name=="ErrorModels" ? Gmat::ERROR_MODEL : Gmat::HARDWARE)) field.references.append(QString::fromStdString(name));
         }
         if (object.IsOfType("Spacecraft") && (field.name=="SolveFors" || field.name=="ProcessNoiseModel")) {
            if (field.name=="SolveFors") field.references={"CartesianState","KeplerianState","Cd","Cr","SPADDragScaleFactor","SPADSRPScaleFactor","AtmosDensityScaleFactor"};
            else field.references={""};
            for (const auto &name:Moderator::Instance()->GetListOfObjects(Gmat::UNKNOWN_OBJECT)) {
               auto *candidate=Moderator::Instance()->GetConfiguredObject(name);
               if (candidate && candidate->IsOfType(field.name=="SolveFors" ? "EstimatedParameter" : "ProcessNoiseModel")) field.references.append(QString::fromStdString(name));
            }
         }
         if ((object.IsOfType("Simulator") && field.name=="AddData") || (object.IsOfType("Estimator") && field.name=="Measurements")) {
            field.references.clear();
            for (const auto &name:Moderator::Instance()->GetListOfObjects(Gmat::MEASUREMENT_MODEL)) {
               auto *measurement=Moderator::Instance()->GetConfiguredObject(name);
               if (measurement && measurement->IsOfType("TrackingFileSet")) field.references.append(QString::fromStdString(name));
            }
         }
         if (object.IsOfType("DragForce")) {
            if (field.name=="HistoricWeatherSource") field.choices={"ConstantFluxAndGeoMag","CSSISpaceWeatherFile"};
            if (field.name=="PredictedWeatherSource") field.choices={"ConstantFluxAndGeoMag","CSSISpaceWeatherFile","SchattenFile"};
            if (field.name=="SchattenErrorModel") field.choices={"Nominal","PlusTwoSigma","MinusTwoSigma"};
            if (field.name=="SchattenTimingModel") field.choices={"NominalCycle","EarlyCycle","LateCycle"};
            if (field.name=="DragModel") field.choices={"Spherical","SPADFile"};
         }
         if (object.IsOfType("EventLocator")) {
            if (field.name=="InputEpochFormat") for (const auto &format:TimeSystemConverter::Instance()->GetValidTimeRepresentations()) field.choices.append(QString::fromStdString(format));
            if (field.name=="Spacecraft" || field.name=="Target") {
               field.references.clear();
               for (const auto &name:Moderator::Instance()->GetListOfObjects(Gmat::SPACECRAFT)) field.references.append(QString::fromStdString(name));
               if (field.name=="Target") for (const auto &name:Moderator::Instance()->GetListOfObjects(Gmat::REGION)) field.references.append(QString::fromStdString(name));
            }
            if (field.name=="AdditionalTargets") {
               field.references.clear();
               for (const auto &name:Moderator::Instance()->GetListOfObjects(Gmat::SPACECRAFT)) field.references.append(QString::fromStdString(name));
               field.references.removeAll(QString::fromStdString(object.GetStringParameter("Target")));
            }
            if (field.name=="Observers") {
               field.references.clear();
               auto *target=Moderator::Instance()->GetConfiguredObject(object.GetStringParameter("Target"));
               const bool regionTarget=target && target->IsOfType(Gmat::REGION);
               for (const auto &name:Moderator::Instance()->GetListOfObjects(Gmat::SPACE_POINT)) {
                  auto *observer=Moderator::Instance()->GetConfiguredObject(name);
                  if (observer && (regionTarget ? observer->IsOfType("Spacecraft") : (observer->IsOfType("GroundStation") || observer->IsOfType("Spacecraft")))) field.references.append(QString::fromStdString(name));
               }
               field.references.removeAll(QString::fromStdString(object.GetStringParameter("Target")));
            }
            if (field.name=="EclipseTypes" || field.name=="EventTypes") for (const auto &choice:object.GetPropertyEnumStrings(id)) field.references.append(QString::fromStdString(choice));
            if (field.name=="Sensors") {
               field.references.clear();
               for (const auto &name:Moderator::Instance()->GetListOfObjects(Gmat::HARDWARE)) {
                  auto *sensor=Moderator::Instance()->GetConfiguredObject(name);
                  if (sensor && sensor->IsOfType("Imager")) field.references.append(QString::fromStdString(name));
               }
            }
            if (field.name=="IntrudingBodies") field.references.removeAll(QString::fromStdString(object.GetStringParameter("Spacecraft")));
            if (field.name=="ReportCoordinates") for (const auto &choice:object.GetPropertyEnumStrings(id)) field.choices.append(QString::fromStdString(choice));
            if (field.name=="SpiceGridFrameFile") { field.filename=true; field.fileInput=true; field.fileOutput=false; }
            if (field.name=="ReportTimeFormat") field.choices={"UTCGregorian","UTCMJD","ISOYD"};
            if (field.name=="ReportFormat") field.choices={"Legacy","AzimuthElevationRangeReport","AzimuthElevationRangeRangeRateReport","ContactRangeReport","SiteViewMaxElevationRangeReport","SiteViewMaxElevationReport"};
         }
         // DifferentialCorrector marks these as enums but supplies no choice
         // metadata. Match its setters and the wx DC setup panel.
         if (object.IsOfType("DifferentialCorrector") && field.name=="Algorithm")
            field.choices={"NewtonRaphson","Broyden","ModifiedBroyden"};
         if (object.IsOfType("DifferentialCorrector") && field.name=="DerivativeMethod")
            field.choices={"CentralDifference","ForwardDifference","BackwardDifference"};
         if (object.IsOfType("SolarPowerSystem") && field.name=="ShadowBodies") {
            field.references.clear();
            for (const auto &name:Moderator::Instance()->GetListOfObjects(Gmat::CELESTIAL_BODY)) if (name!="Sun") field.references.append(QString::fromStdString(name));
            field.hiddenReferences={"Sun"};
         }
         if (object.IsOfType("ODEModel") && (field.name=="PrimaryBodies" || field.name=="PointMasses")) {
            field.references.clear();
            for (const auto &name:Moderator::Instance()->GetListOfObjects(Gmat::CELESTIAL_BODY)) field.references.append(QString::fromStdString(name));
         }
         if (object.IsOfType("CoordinateSystem") && field.name=="Axes")
            for (const auto &type:Moderator::Instance()->GetListOfFactoryItems(Gmat::AXIS_SYSTEM)) field.choices.append(QString::fromStdString(type));
         if (object.GetTypeName()=="ObjectReferenced" && (field.name=="XAxis" || field.name=="YAxis" || field.name=="ZAxis"))
            field.choices={"","R","-R","V","-V","N","-N"};
         fields.append(field);
      } catch (BaseException &) {
         // Some plugin and computed properties have no scalar editor.
      }
   }
   if (auto *setup=dynamic_cast<PropSetup *>(&object)) if (auto *propagator=setup->GetPropagator()) {
      for (const auto &field:resourceProperties(*propagator)) {
         const bool duplicate=std::any_of(fields.cbegin(),fields.cend(),[&](const ResourceProperty &other) { return other.name==field.name; });
         if (!duplicate) fields.append(field);
      }
   }
   if (object.IsOfType("CoordinateSystem")) if (auto *axes=object.GetOwnedObject(0)) {
      for (const auto &field:resourceProperties(*axes)) {
         const bool duplicate=std::any_of(fields.cbegin(),fields.cend(),[&](const ResourceProperty &other) { return other.name==field.name; });
         if (!duplicate) fields.append(field);
      }
   }
   if (object.IsOfType("ProcessNoiseModel") || object.IsOfType("EstimatedParameter")) if (auto *model=object.GetOwnedObject(0)) {
      for (auto field:resourceProperties(*model)) {
         if (field.name=="CoordinateSystem") {
            field.references.clear(); for (const auto &name:Moderator::Instance()->GetListOfObjects(Gmat::COORDINATE_SYSTEM)) field.references.append(QString::fromStdString(name));
         }
         if (object.IsOfType("ProcessNoiseModel") && field.name=="AccelNoiseSigma") field.unit="km/s^(3/2)";
         if (object.IsOfType("EstimatedParameter") && field.name=="HalfLife") field.unit="s";
         const bool duplicate=std::any_of(fields.cbegin(),fields.cend(),[&](const ResourceProperty &other) { return other.name==field.name; });
         if (!duplicate) fields.append(field);
      }
   }
   if (object.IsOfType("Spacecraft")) {
      // Attitude parameters are delegated by name at IDs above the spacecraft
      // parameter table. Enumerate the owned model rather than guessing IDs.
      if (auto *attitude=object.GetOwnedObject(0)) {
         for (const auto &field:resourceProperties(*attitude)) {
            const bool duplicate=std::any_of(fields.cbegin(),fields.cend(),[&](const ResourceProperty &other) { return other.name==field.name; });
            if (!duplicate && !object.IsParameterReadOnly(object.GetParameterID(field.name.toStdString()))) fields.append(field);
         }
      }
   }
   if (object.IsOfType("ODEModel")) {
      // Engine-owned force components have their own parameter tables and
      // canonical prefixes (for example GravityField.Earth.Degree).
      for (int i=0;i<object.GetOwnedObjectCount();++i) {
         auto *force=object.GetOwnedObject(i); if (!force) continue;
         const auto prefix=QString::fromStdString(object.BuildPropertyName(force));
         if (prefix.isEmpty() || prefix=="UnknownForce") continue;
         for (auto field:resourceProperties(*force)) {
            if (field.list) continue;
            field.name=prefix+"."+field.name;
            // The native owned-force metadata omits these units. Keep the
            // GUI labels consistent with the ForceModel reference guide.
            if (field.name=="SRP.Flux") field.unit="W/m^2";
            if (field.name=="SRP.Nominal_Sun") field.unit="km";
            if (field.name=="Drag.F107" || field.name=="Drag.F107A") field.unit="10^-22 W/m^2/Hz";
            const bool duplicate=std::any_of(fields.cbegin(),fields.cend(),[&](const ResourceProperty &other) { return other.name==field.name; });
            if (!duplicate) fields.append(field);
         }
      }
   }
   return fields;
}

bool isResizableResourceVector(GmatBase &object,const QString &name)
{
   return object.IsOfType("ThrustSegment") && QStringList{"ThrustAngle1","ThrustAngle2","ThrustAngle1Sigma","ThrustAngle2Sigma"}.contains(name);
}
bool isResourceFileList(GmatBase &object,const QString &name)
{
   return (object.IsOfType("Spacecraft") && (name=="OrbitSpiceKernelName" || name=="AttitudeSpiceKernelName" ||
      name=="SCClockSpiceKernelName" || name=="FrameSpiceKernelName")) ||
      (object.IsOfType("TrackingFileSet") && (name=="FileName" || name=="RampTable")) ||
      (object.IsOfType(Gmat::DATA_FILTER) && name=="FileNames");
}

bool isResourceList(GmatBase &object, const QString &name)
{
   if (auto *setup=dynamic_cast<PropSetup *>(&object)) if (auto *propagator=setup->GetPropagator()) {
      try { if (propagator->GetParameterID(name.toStdString())>=0) return isResourceList(*propagator,name); }
      catch (BaseException &) {} // Parent-only fields such as FM and Type.
   }
   if (object.IsOfType("CoordinateSystem") && name!="Axes") if (auto *axes=object.GetOwnedObject(0)) {
      try { if (axes->GetParameterID(name.toStdString())>=0) return isResourceList(*axes,name); }
      catch (BaseException &) {}
   }
   // These lists use canonical {...} syntax. Other compound lists can carry
   // additional positional settings and need their own replacement handling.
   QString leaf;
   if (forcePropertyOwner(object,name,leaf)) return false;
   const auto id=object.GetParameterID(name.toStdString());
   const auto type=QString::fromStdString(object.GetTypeName());
   if (auto *point=dynamic_cast<CalculatedPoint *>(&object)) if (name=="BodyNames" && point->IsBuiltIn()) return false;
   if (object.IsOfType("Barycenter") && name=="BodyNames" && object.IsParameterReadOnly(id)) return false;
   const bool supported=isResourceFileList(object,name) || (name=="Add" && (type=="OrbitView" || type=="GroundTrack" || type=="GroundTrackPlot" || type=="ReportFile" || type=="Formation")) ||
      (type=="Barycenter" && name=="BodyNames") ||
      (object.IsOfType("GroundStation") && (name=="ErrorModels" || name=="AddHardware")) ||
      (type=="Receiver" && name=="ErrorModels") ||
      ((object.IsOfType("Spacecraft") || object.IsOfType("ErrorModel") || type=="Transmitter") && name=="SolveFors") ||
      (object.IsOfType("Simulator") && name=="AddData") ||
      (object.IsOfType("Estimator") && name=="Measurements") ||
      (object.IsOfType("ThrustHistoryFile") && name=="AddThrustSegment") ||
      (object.IsOfType("ThrustSegment") && (name=="MassSource" || name=="SolveFors")) ||
      ((object.IsOfType("TrackingFileSet") || object.IsOfType("Estimator")) && name=="DataFilters") ||
      (object.IsOfType(Gmat::DATA_FILTER) && QStringList{"FileNames","ObservedObjects","Trackers","DataTypes","RecordNumbers"}.contains(name)) ||
      (name=="YVariables" && type=="XYPlot") ||
      (object.IsOfType("Spacecraft") && (name=="Tanks" || name=="Thrusters" || name=="AddHardware" || name=="AddPlates")) ||
      ((object.IsOfType("Thruster") || object.IsOfType("ImpulsiveBurn")) && name=="Tank") ||
      (type=="FiniteBurn" && name=="Thrusters") ||
      (type=="SolarPowerSystem" && name=="ShadowBodies") ||
      ((type=="ForceModel" || type=="ODEModel") && (name=="PrimaryBodies" || name=="PointMasses")) ||
      (object.IsOfType("EventLocator") && (name=="OccultingBodies" || name=="Observers" || name=="AdditionalTargets" || name=="EclipseTypes" || name=="EventTypes" || name=="IntrudingBodies" || name=="Sensors"));
   const auto parameterType=object.GetParameterType(id);
   return supported && (parameterType==Gmat::OBJECTARRAY_TYPE || parameterType==Gmat::STRINGARRAY_TYPE) && !object.IsParameterReadOnly(id);
}

QStringList splitResourceReferences(const QString &value)
{
   QStringList entries;
   int start=0,depth=0;
   for (int i=0;i<value.size();++i) {
      if (value[i]=='(') ++depth;
      else if (value[i]==')') --depth;
      else if (depth==0 && (value[i]==',' || value[i]=='\n')) {
         entries.append(value.mid(start,i-start).trimmed()); start=i+1;
      }
   }
   if (!value.trimmed().isEmpty()) entries.append(value.mid(start).trimmed());
   return entries;
}

QString replaceResourceList(GmatBase &object, const QString &block, const QString &name, const QString &value, const QString *mixture)
{
   const auto id=object.GetParameterID(name.toStdString());
   if (!isResourceList(object,name) || object.IsParameterReadOnly(id)) throw std::runtime_error("This list cannot be edited here");
   // Candidate interpretation resolves resource references and validates kernel
   // files. File lists use newlines so commas within paths remain intact.
   static const QRegularExpression reference("^[A-Za-z_][A-Za-z0-9_]*(?:\\.[A-Za-z_][A-Za-z0-9_]*)*$");
   static const QRegularExpression arrayElement("^[A-Za-z_][A-Za-z0-9_]*\\(\\s*[1-9][0-9]*\\s*,\\s*[1-9][0-9]*\\s*\\)$");
   const bool reportParameters=(object.GetTypeName()=="ReportFile" && name=="Add") || (object.GetTypeName()=="XYPlot" && name=="YVariables");
   const bool files=isResourceFileList(object,name);
   QSet<QString> receiverMeasurementTypes;
   QStringList entries;
   if (!value.trimmed().isEmpty()) {
      for (const auto &part : (files ? value.split('\n',Qt::SkipEmptyParts) : splitResourceReferences(value))) {
         const auto entry=part.trimmed();
         if (files && (entry.contains('\'') || entry.contains('\r') || entry.contains(';'))) throw std::runtime_error("File paths cannot contain quotes, semicolons or line breaks");
         const bool record=object.IsOfType(Gmat::DATA_FILTER) && name=="RecordNumbers";
         if (record) {
            if (!QRegularExpression("^(?:All|[1-9][0-9]*(?:-[1-9][0-9]*)?)$").match(entry).hasMatch()) throw std::runtime_error("Enter All, positive record numbers or ascending ranges such as 1-20.");
            if (entry.contains('-') && entry.section('-',0,0).toLongLong()>entry.section('-',1,1).toLongLong()) throw std::runtime_error("Record ranges must be ascending.");
         }
         if (!files && !record && !reference.match(entry).hasMatch() && !(reportParameters && arrayElement.match(entry).hasMatch())) throw std::runtime_error("Enter comma-separated resource or parameter names");
         if (object.IsOfType(Gmat::DATA_FILTER) && (name=="DataTypes" || name=="ObservedObjects" || name=="Trackers")) {
            const auto fields=resourceProperties(object); const auto field=std::find_if(fields.cbegin(),fields.cend(),[&](const auto &field) { return field.name==name; });
            if (field==fields.cend() || (!field->references.contains(entry) && !(name=="ObservedObjects" && entry.contains('.')))) throw std::runtime_error(("Select an available "+name+" entry.").toStdString());
         }
         if (object.GetTypeName()=="XYPlot" && name=="YVariables" && !ReportParameterDialog::isPlottableReference(entry))
            throw std::runtime_error(("Select a numeric plot parameter or a valid array element: "+entry).toStdString());
         if (name=="Add" && object.IsOfType("Formation")) {
            auto *member=Moderator::Instance()->GetConfiguredObject(entry.toStdString());
            if (!member || !member->IsOfType(Gmat::SPACECRAFT)) throw std::runtime_error("Formation members must be existing spacecraft");
         }
         if (name=="Add" && (object.GetTypeName()=="OrbitView" || object.GetTypeName()=="GroundTrack" || object.GetTypeName()=="GroundTrackPlot")) {
            auto *target=Moderator::Instance()->GetConfiguredObject(entry.toStdString());
            if (!target || !target->IsOfType(Gmat::SPACE_POINT))
               throw std::runtime_error(("Unknown space point: "+entry).toStdString());
            if (target->GetName()!=entry.toStdString())
               throw std::runtime_error("Use the resource name "+target->GetName()+" instead of "+entry.toStdString());
         }
         if (object.IsOfType("Thruster") && name=="Tank") {
            auto *tank=Moderator::Instance()->GetConfiguredObject(entry.toStdString());
            if (!tank || !tank->IsOfType(object.IsOfType("ElectricThruster") ? "ElectricTank" : "ChemicalTank")) throw std::runtime_error("Select a tank matching the thruster type.");
         }
         if (object.IsOfType("FiniteBurn") && name=="Thrusters") {
            auto *thruster=Moderator::Instance()->GetConfiguredObject(entry.toStdString());
            if (!thruster || !thruster->IsOfType(Gmat::THRUSTER)) throw std::runtime_error("Select an available thruster.");
            if (!entries.isEmpty()) {
               auto *first=Moderator::Instance()->GetConfiguredObject(entries.first().toStdString());
               if (first->IsOfType("ElectricThruster")!=thruster->IsOfType("ElectricThruster"))
                  throw std::runtime_error("Select either chemical or electric thrusters for a finite burn; the types cannot be mixed.");
            }
         }
         if (object.IsOfType("SolarPowerSystem") && name=="ShadowBodies") {
            if (entry=="Sun") throw std::runtime_error("The Sun cannot shadow itself. Select other celestial bodies.");
            const auto &bodies=Moderator::Instance()->GetListOfObjects(Gmat::CELESTIAL_BODY);
            if (std::find(bodies.begin(),bodies.end(),entry.toStdString())==bodies.end()) throw std::runtime_error("Select an existing celestial body for solar shadows");
         }
         if (object.IsOfType("Barycenter") && name=="BodyNames") {
            auto *body=Moderator::Instance()->GetConfiguredObject(entry.toStdString());
            if (!body || !body->IsOfType("CelestialBody") || body->GetName()!=entry.toStdString()) throw std::runtime_error("Select existing celestial bodies for the barycenter.");
         }
         const QString expectedType=((object.IsOfType("GroundStation") || object.GetTypeName()=="Receiver") && name=="ErrorModels") ? "ErrorModel" :
            (object.IsOfType("ThrustHistoryFile") && name=="AddThrustSegment") ? "ThrustSegment" :
            (object.IsOfType("ThrustSegment") && name=="MassSource") ? "FuelTank" :
            (object.IsOfType("GroundStation") && name=="AddHardware") ? "Hardware" :
            ((object.IsOfType("Simulator") && name=="AddData") || (object.IsOfType("Estimator") && name=="Measurements")) ? "TrackingFileSet" :
            ((object.IsOfType("TrackingFileSet") || object.IsOfType("Estimator")) && name=="DataFilters") ? "DataFilter" : QString();
         if (!expectedType.isEmpty()) {
            auto *referenceObject=Moderator::Instance()->GetConfiguredObject(entry.toStdString());
            if (!referenceObject || !referenceObject->IsOfType(expectedType.toStdString())) throw std::runtime_error(("Select existing "+expectedType+" resources for "+name+".").toStdString());
            if (object.GetTypeName()=="Receiver" && name=="ErrorModels" && !entries.contains(entry)) {
               const auto measurement=QString::fromStdString(referenceObject->GetStringParameter("Type"));
               if (receiverMeasurementTypes.contains(measurement)) throw std::runtime_error("Select only one receiver error model per measurement type.");
               receiverMeasurementTypes.insert(measurement);
            }
         }
         if (object.IsOfType("ThrustSegment") && name=="SolveFors" && !QStringList{"ThrustScaleFactor","ThrustAngle1","ThrustAngle2"}.contains(entry))
            throw std::runtime_error("Select a thrust scale factor or thrust angle solve-for.");
         if (object.GetTypeName()=="Transmitter" && name=="SolveFors" && entry!="FrequencyBias")
            throw std::runtime_error("Select FrequencyBias as the transmitter solve-for, or clear the list.");
         if (entries.contains(entry)) throw std::runtime_error("Each list entry must be unique");
         entries.append(entry);
      }
   }
   if (object.GetTypeName()=="XYPlot" && name=="YVariables" && entries.isEmpty() && object.GetBooleanParameter("ShowPlot"))
      throw std::runtime_error("Select at least one Y parameter, or turn off Show plot.");
   if (object.IsOfType("Barycenter") && name=="BodyNames" && entries.isEmpty()) throw std::runtime_error("Select at least one celestial body for the barycenter.");
   const QString key=QString::fromStdString(object.GetName())+"."+name;
   const QRegularExpression assignment("^[ \\t]*(?:GMAT[ \\t]+)?"+QRegularExpression::escape(key)+
      "[ \\t]*=[ \\t]*\\{[^;]*?\\}[ \\t]*;",QRegularExpression::MultilineOption);
   if (name=="Tank" && object.IsOfType("Thruster") && entries.isEmpty()) {
      if (mixture && !mixture->trimmed().isEmpty()) throw std::runtime_error("Enter one mixture ratio for each selected tank");
      // ClearTanks leaves both arrays empty. The interpreter cannot read an
      // explicit empty MixRatio vector, so serialize their default by omission.
      QString result=block;
      result.remove(assignment);
      const QString ratioKey=QString::fromStdString(object.GetName())+".MixRatio";
      result.remove(QRegularExpression("^[ \\t]*(?:GMAT[ \\t]+)?"+QRegularExpression::escape(ratioKey)+
         "[ \\t]*=[ \\t]*\\[[^;]*?\\][ \\t]*;",QRegularExpression::MultilineOption));
      return result;
   }
   auto matches=assignment.globalMatch(block);
   QStringList serialized=entries;
   if (object.GetParameterType(id)==Gmat::STRINGARRAY_TYPE)
      for (auto &entry:serialized) entry="'"+entry+"'";
   const QString replacement="GMAT "+key+" = {"+serialized.join(", ")+"};";
   QString result=block;
   // Empty spacecraft hardware lists are defaults, omitted by the engine's
   // serializer. Explicit {} is interpreted as a hardware name in these fields.
   const bool omitEmpty=object.GetTypeName()=="ReportFile" || object.GetTypeName()=="XYPlot" || (object.GetTypeName()=="Receiver" && name=="ErrorModels") || (object.IsOfType("GroundStation") && (name=="AddHardware" || name=="ErrorModels")) || (object.IsOfType("FiniteBurn") && name=="Thrusters") || (object.IsOfType("Spacecraft") &&
      QSet<QString>{"Tanks","Thrusters","AddHardware","AddPlates"}.contains(name));
   if (!matches.hasNext()) {
      if (entries.isEmpty() && omitEmpty) return result;
      if (object.GetStringArrayParameter(id).empty())
         result+=(block.endsWith('\n') ? "" : "\n")+replacement+"\n";
      else throw std::runtime_error("Cannot locate the list safely in this resource's script");
   } else {
      const auto match=matches.next();
      if (matches.hasNext()) throw std::runtime_error("Multiple list assignments require the script editor");
      if (entries.isEmpty() && omitEmpty) {
         result.remove(match.capturedStart(),match.capturedLength());
         return result;
      }
      result.replace(match.capturedStart(),match.capturedLength(),replacement);
   }
   if (name=="Tank" && object.IsOfType("Thruster")) {
      // Mixture ratios belong to tanks, not list positions. New tanks start
      // with equal weighting and can be adjusted in the numeric cell editor.
      const auto oldNames=object.GetStringArrayParameter(id);
      const auto &ratios=object.GetRvectorParameter("MixRatio");
      QStringList values;
      for (const auto &entry:entries) {
         const auto found=std::find(oldNames.begin(),oldNames.end(),entry.toStdString());
         const auto position=std::distance(oldNames.begin(),found);
         values.append(QString::number(position<ratios.GetSize() ? ratios[position] : 1.0,'g',17));
      }
      // An explicit ratio edit belongs to the new ordered tank list. Otherwise
      // preserve existing associations by tank name as above.
      if (mixture) {
         values=mixture->trimmed().split(QRegularExpression("[\\s,]+"),Qt::SkipEmptyParts);
         if (values.size()!=entries.size()) throw std::runtime_error("Enter one mixture ratio for each selected tank");
         for (auto &value:values) {
            bool valid=false; const double number=value.toDouble(&valid);
            if (!valid || !std::isfinite(number) || number<=0) throw std::runtime_error("Mixture ratios must be finite numbers greater than zero");
            value=QString::number(number,'g',17);
         }
      }
      const QString ratioKey=QString::fromStdString(object.GetName())+".MixRatio";
      const QRegularExpression ratioAssignment("^[ \\t]*(?:GMAT[ \\t]+)?"+QRegularExpression::escape(ratioKey)+
         "[ \\t]*=[ \\t]*\\[[^;]*?\\][ \\t]*;",QRegularExpression::MultilineOption);
      const QString ratioValue="GMAT "+ratioKey+" = ["+values.join(" ")+"];";
      const auto ratio=ratioAssignment.match(result);
      if (ratio.hasMatch()) result.replace(ratio.capturedStart(),ratio.capturedLength(),ratioValue);
      else if (!entries.isEmpty()) result+=(result.endsWith('\n') ? "" : "\n")+ratioValue+"\n";
   }
   if (name=="Add" && (object.GetTypeName()=="OrbitView" || object.GetTypeName()=="GroundTrackPlot") && !object.IsParameterReadOnly(object.GetParameterID("DrawObject"))) {
      // DrawObject is positional in scripts. Preserve visibility by name when
      // entries move or disappear, and show newly added objects.
      const auto oldNames=object.GetStringArrayParameter(id);
      const auto flags=object.GetBooleanArrayParameter("DrawObject");
      QStringList visibility;
      for (const auto &entry:entries) {
         const auto found=std::find(oldNames.begin(),oldNames.end(),entry.toStdString());
         const auto position=static_cast<size_t>(std::distance(oldNames.begin(),found));
         visibility.append(position<flags.size() && !flags[position] ? "false" : "true");
      }
      const QString drawKey=QString::fromStdString(object.GetName())+".DrawObject";
      const QRegularExpression drawAssignment("^[ \\t]*(?:GMAT[ \\t]+)?"+QRegularExpression::escape(drawKey)+
         "[ \\t]*=[ \\t]*\\[[^;]*?\\][ \\t]*;",QRegularExpression::MultilineOption);
      const QString drawValue="GMAT "+drawKey+" = ["+visibility.join(" ")+"];";
      const auto draw=drawAssignment.match(result);
      if (draw.hasMatch()) result.replace(draw.capturedStart(),draw.capturedLength(),drawValue);
      else result+=(result.endsWith('\n') ? "" : "\n")+drawValue+"\n";
   }
   return result;
}


QStringList dataInterfaceFields(GmatBase &object)
{
   if (!object.IsOfType("DataInterface")) throw std::runtime_error("Select a data-interface resource.");
   // FileInterface creates its reader during initialization. Inspect a clone
   // so browsing its metadata does not alter the configured resource or read
   // data into a mission target.
   QtResourcePreview copy(object.Clone());
   if (!copy) throw std::runtime_error("Cannot inspect this data interface.");
   validateResourceProperties(*copy);
   if (!copy->Initialize()) throw std::runtime_error("The data interface could not initialize its field list.");
   QStringList fields;
   const bool tvhf=copy->IsOfType("FileInterface") && copy->GetStringParameter("Format")=="TVHF_ASCII";
   for (const auto &field:copy->GetStringArrayParameter("SupportedFields")) {
      // TVHF also advertises vector components and frame/body metadata. Set
      // imports the whole CartesianState; selecting an individual component
      // does not assign it, while selecting frame/body metadata throws.
      if (!tvhf || field=="Epoch" || field=="CartesianState" || field=="Cr") fields.append(QString::fromStdString(field));
   }
   return fields;
}

