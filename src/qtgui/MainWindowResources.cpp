#include "ResourcePreview.hpp"
#include "ReportViewer.hpp"
#include "ComparisonPanel.hpp"
#include "MainWindow.hpp"
#include "SatelliteImportDialog.hpp"
#include "SpaceTrackAccount.hpp"
#include "SpaceTrackAccountDialog.hpp"
#include "ScriptInterpreter.hpp"
#include <QCryptographicHash>
#include <QStandardPaths>
#include "McpBridge.hpp"
#include "FunctionValidation.hpp"
#include "PlotPlaybackControls.hpp"
#include <QPainter>
#include "MissionNavigation.hpp"
#include "WelcomeDialog.hpp"
#include <QScopedValueRollback>
#include <QSignalBlocker>
#include "InspectionDialog.hpp"
#include "FunctionFileDialog.hpp"
#include "AboutDialog.hpp"
#include "HelpDialog.hpp"
#include "FolderRunDialog.hpp"
#include "GmatGlobal.hpp"
#include "Interface.hpp"
#include "UserParameter.hpp"
#include "SolarSystemPanel.hpp"
#include "SolarSystem.hpp"
#include "CelestialBodyPanel.hpp"
#include "CelestialBody.hpp"
#include "PathSettingsDialog.hpp"
#include "WorkspaceTabs.hpp"
#include "NavigationTree.hpp"
#include "MatrixTableWidget.hpp"
#include "WorkspaceLayout.hpp"
#include "GmatCommand.hpp"
#include "CommandUtil.hpp"
#include "PropagationGroupsDialog.hpp"
#include "PropSetup.hpp"
#include "Propagator.hpp"
#include "CoordinateSystem.hpp"
#include "AxisSystem.hpp"
#include "ObjectScriptExportScope.hpp"
#include "SpacePoint.hpp"
#include "TrackingConfigDialog.hpp"
#include "EpochIntervalDialog.hpp"
#include "QtMessageReceiver.hpp"
#include "QtInterpreter.hpp"
#include "ResourceEditor.hpp"
#include "ResourceDraft.hpp"
#include "ResourceRename.hpp"
#include "ResourceProperties.hpp"
#include "ScriptStringLiteral.hpp"
#include "CustomFovProperties.hpp"
#include "QtScriptInterpreter.hpp"
#include "SpacecraftOrbit.hpp"
#include "StandardIcons.hpp"
#include "Spacecraft.hpp"
#include "StateConversionUtil.hpp"
#include "AtmosphereDialog.hpp"
#include "GroundStationDialog.hpp"
#include "OrbitViewDialog.hpp"
#include "ThrusterDialog.hpp"
#include "BurnDialog.hpp"
#include "EphemerisDialog.hpp"
#include "DynamicDataDialog.hpp"
#include "CalculatedPoint.hpp"
#include "Barycenter.hpp"
#include "EphemerisFile.hpp"
#include "ReportFile.hpp"
#include "SubscriberException.hpp"
#include "EventLocatorDialog.hpp"
#include "EventLocator.hpp"
#include "CommandEditor.hpp"
#include "MissionModel.hpp"
#include "ScriptStatements.hpp"
#include "SolverBranchCommand.hpp"
#include "Vary.hpp"
#include "Solver.hpp"
#include <cmath>
#include "Debugger.hpp"
#include "ExternalForceDialog.hpp"
#include "PolyhedronDialog.hpp"
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonParseError>
#include <QTreeWidgetItemIterator>
#include "StartupCompatibility.hpp"
#include "ScriptCompatibility.hpp"
#include "ScriptEditor.hpp"
#include "ScriptDocument.hpp"
#include "FindReplaceDialog.hpp"
#include <QDialog>
#include <QDir>
#include <QVBoxLayout>
#include <QDialogButtonBox>
#include <QComboBox>
#include <QStandardItemModel>
#include <QFormLayout>
#include <QLabel>
#include <QCheckBox>
#include <QLineEdit>
#include <QSpinBox>
#include <QPushButton>
#include <QRegularExpression>
#include "QtPlotReceiver.hpp"
#include "QtSolverListener.hpp"
#include "ListenerManagerInterface.hpp"
#include "PlotInterface.hpp"
#include "Moderator.hpp"
#include "MessageInterface.hpp"
#include "BaseException.hpp"
#include "FileManager.hpp"
#include "GmatType.hpp"
#include <vector>
#include <algorithm>
#include <limits>
#include <QAction>
#include <QApplication>
#include <QClipboard>
#include <QDesktopServices>
#include <QUrl>
#include <QCloseEvent>
#include <QDockWidget>
#include <QFile>
#include <QFileDialog>
#include <QFileInfo>
#include <QFontDatabase>
#include <QMdiArea>
#include <QLayout>
#include <QTimer>
#include <QMdiSubWindow>
#include <QOpenGLWidget>
#include <QMenuBar>
#include <QMessageBox>
#include <QInputDialog>
#include <QPlainTextEdit>
#include <QSaveFile>
#include <QStringDecoder>
#include <QSettings>
#include <QStatusBar>
#include <QTabWidget>
#include <QTabBar>
#include <QTableWidget>
#include <QScrollBar>
#include <QTextDocument>
#include <QTextBlock>
#include <QTextEdit>
#include <QToolBar>
#include <QTreeWidget>
#include <QKeyEvent>
#include <QStyle>
#include <sstream>
#include <set>
#include <stdexcept>

#include "MainWindowInternal.hpp"

namespace GmatQtMainWindow {
QStringList creatableResourceTypes()
{
   QStringList result;
   for (const auto category : {Gmat::SPACECRAFT,Gmat::FORMATION,Gmat::SPACE_POINT,Gmat::REGION,Gmat::HARDWARE,Gmat::BURN,Gmat::PROP_SETUP,
         Gmat::ODE_MODEL,Gmat::COORDINATE_SYSTEM,Gmat::SOLVER,Gmat::SUBSCRIBER,Gmat::FUNCTION,Gmat::EVENT_LOCATOR,
         Gmat::CALCULATED_POINT,Gmat::CELESTIAL_BODY,Gmat::MEASUREMENT_MODEL,Gmat::ERROR_MODEL,Gmat::INTERFACE,Gmat::DATA_FILTER,Gmat::FIELD_OF_VIEW})
      for (const auto &type : Moderator::Instance()->GetListOfViewableItems(category))
         result.append(QString::fromStdString(type));
   for (const auto *name:{"Smoother","ProcessNoiseModel","EstimatedParameter"}) {
      const auto category=GmatType::GetTypeId(name);
      if (category==Gmat::UNKNOWN_OBJECT) continue;
      for (const auto &type:Moderator::Instance()->GetListOfViewableItems(category)) result.append(QString::fromStdString(type));
   }
   result.append({"Variable","String","Array"});
   // Stars are available through script creation and the celestial-body copy
   // command. Keep the established New-resource menu's body-type list.
   result.removeAll("Star");
   result.removeDuplicates(); result.sort(); return result;
}
bool resourceCanBeCloned(GmatBase *object,MainWindow::ResourceClonePolicy policy)
{
   if (!object || object->IsOfType("SolarSystem")) return false;
   if (object->IsOfType("PropSetup") && policy!=MainWindow::ResourceClonePolicy::IncludePropagators) return false;
   // The Resource Tree guide excludes default bodies, not user-defined ones.
   if (auto *body=dynamic_cast<CelestialBody *>(object)) {
      if (body->GetBodyType()==Gmat::SPECIAL_CELESTIAL_POINT) return false;
      if (!body->IsUserDefined() && policy!=MainWindow::ResourceClonePolicy::IncludeDefaultBodies) return false;
   }
   if (auto *frame=dynamic_cast<CoordinateSystem *>(object);frame && frame->IsBuiltIn() && policy!=MainWindow::ResourceClonePolicy::IncludeBuiltInFrames) return false;
   // The guide's Clone exclusions do not exclude the built-in SSB. Its
   // detached copy now has a serializable native ephemeris descriptor.
   if (auto *point=dynamic_cast<CalculatedPoint *>(object);point && point->IsBuiltIn() && !dynamic_cast<Barycenter *>(point)) return false;
   return true;
}
}
using namespace GmatQtMainWindow;

namespace {
QString userParameterValueError(const QString &name,const QString &type,const QString &value)
{
   auto *parameter=Moderator::Instance()->GetConfiguredObject(name.toStdString());
   if (!parameter || parameter->GetTypeName()!=type.toStdString()) return "The parameter was not created with the requested type.";
   const bool matches=type=="Variable" ? parameter->GetRealParameter("Value")==userParameterLiteral(type,value).toDouble() :
      parameter->GetStringParameter("Expression")==value.toStdString() && parameter->GetStringParameter("Value")==value.toStdString();
   return matches ? QString() : "GMAT could not preserve this initializer exactly. Edit its script settings or choose a representable value.";
}
QString orderPropagatorType(const QString &source,const QString &name,const QString &firstMissionStatement)
{
   // A changed Type recreates the owned propagator. Place only that selector
   // before existing numeric settings so interpretation cannot discard them.
   const auto parsed=scriptStatements(source);
   const QRegularExpression boundary("^\\s*BeginMissionSequence\\b");
   const bool explicitMission=std::any_of(parsed.cbegin(),parsed.cend(),[&](const auto &statement) { return boundary.match(statement.code).hasMatch(); });
   auto normalize=[](QString code) { code=code.trimmed(); code.remove(QRegularExpression("^GMAT\\s+")); code.remove(QRegularExpression("\\s+")); if (code.endsWith(';')) code.chop(1); return code; };
   QString firstCommand;
   if (!firstMissionStatement.isEmpty()) { const auto commands=scriptStatements(firstMissionStatement); if (!commands.isEmpty()) firstCommand=normalize(commands.first().code); }
   const QRegularExpression property("^\\s*(?:GMAT\\s+)?"+QRegularExpression::escape(name)+"\\.([A-Za-z][A-Za-z0-9_.]*)\\s*=");
   qsizetype firstSetting=-1,typeStart=-1,typeEnd=-1; int types=0;
   for (const auto &statement:parsed) {
      if (boundary.match(statement.code).hasMatch() || (!explicitMission && !firstCommand.isEmpty() && normalize(statement.code)==firstCommand)) break;
      const auto match=property.match(statement.code); if (!match.hasMatch()) continue;
      qsizetype first=0,last=statement.code.size()-1;
      while (first<=last && statement.code[first].isSpace()) ++first;
      while (last>=first && statement.code[last].isSpace()) --last;
      if (first>last) continue;
      const auto start=statement.positions[first],end=statement.positions[last]+1;
      if (firstSetting<0) firstSetting=start;
      if (match.captured(1)=="Type") {
         ++types; typeStart=start; typeEnd=end;
         for (auto i=first+1;i<=last;++i) if (statement.positions[i]!=statement.positions[i-1]+1) throw std::runtime_error("Cannot safely order the changed propagator type.");
      }
   }
   if (types!=1 || firstSetting<0) throw std::runtime_error("Cannot locate the changed propagator type safely.");
   if (typeStart<=firstSetting) return source;
   const auto lineStart=typeStart ? source.lastIndexOf('\n',typeStart-1)+1 : 0;
   auto lineEnd=source.indexOf('\n',typeEnd); if (lineEnd<0) lineEnd=source.size();
   if (!source.mid(lineStart,typeStart-lineStart).trimmed().isEmpty() || !source.mid(typeEnd,lineEnd-typeEnd).trimmed().isEmpty())
      throw std::runtime_error("Cannot safely move the changed propagator type with adjacent source.");
   const auto insertionLine=firstSetting ? source.lastIndexOf('\n',firstSetting-1)+1 : 0;
   const auto insertion=source.mid(insertionLine,firstSetting-insertionLine).trimmed().isEmpty() ? insertionLine : firstSetting;
   auto selector=source.mid(lineStart,lineEnd-lineStart); if (!selector.endsWith('\n')) selector+='\n';
   if (insertion>0 && source[insertion-1]!='\n') selector.prepend('\n');
   auto result=source; result.remove(lineStart,lineEnd-lineStart+(lineEnd<source.size() ? 1 : 0)); result.insert(insertion,selector); return result;
}
bool resourceNameMatchesFolder(QTreeWidget *tree,const QString &name)
{
   for (const auto *item:tree->findItems(name,Qt::MatchExactly|Qt::MatchRecursive))
      if (item->data(0,Qt::UserRole+1).isValid() && item->data(0,Qt::UserRole).toString().isEmpty()) return true;
   return false;
}
QtResourcePreview resourceCloneDraft(GmatBase &object,const QString &name,MainWindow::ResourceClonePolicy policy)
{
   QtResourcePreview draft(object.Clone());
   if (!draft) throw std::runtime_error("The resource could not be copied.");
   if (auto *body=dynamic_cast<CelestialBody *>(draft.get());body && !body->IsUserDefined() &&
       policy==MainWindow::ResourceClonePolicy::IncludeDefaultBodies) body->MakeDefaultBodyCopy();
   draft->SetName(name.toStdString(),name.toStdString());
   if (policy==MainWindow::ResourceClonePolicy::IncludeBuiltInFrames)
      if (auto *frame=dynamic_cast<CoordinateSystem *>(draft.get())) {
         // Only the detached value becomes editable. Its axes are native deep
         // copies; keep their diagnostic owner name tied to this new resource.
         frame->SetIsBuiltIn(false);
         frame->SetModifyFlag(true);
         if (auto *axes=frame->GetAxisSystem()) { axes->SetIsBuiltIn(false); axes->SetCoordinateSystemName(name.toStdString()); }
      }
   if (auto *point=dynamic_cast<Barycenter *>(draft.get());point &&
       (point->IsBuiltIn() || policy==MainWindow::ResourceClonePolicy::IncludeBuiltInPoints)) point->MakeUserDefinedCopy();
   return draft;
}
bool formationAllowsSharedMembers(GmatBase &object)
{
   for (Integer id=0;id<object.GetParameterCount();++id)
      if (object.GetParameterText(id)=="AllowSharedMembers") return object.GetBooleanParameter(id);
   return false;
}
QMap<QString,QString> cloneConfigurationDefaults(GmatBase &object)
{
   QMap<QString,QString> values;
   for (const auto &field:resourceProperties(object)) {
      if (field.name=="OrbitColor" || field.name=="TargetColor") values.insert(field.name,field.value);
      else if (!field.list && !field.value.isEmpty() &&
            (field.fileOutput || (object.IsOfType("Function") && field.name=="FunctionPath")))
         values.insert(field.name,QString::fromStdString(GmatScriptString::Quote(field.value.toStdString())));
   }
   if (auto *setup=dynamic_cast<PropSetup *>(&object);setup && setup->GetPropagator() && setup->GetPropagator()->UsesODEModel()) {
      // FinalPass can supply a shared implicit model that has no authored FM
      // assignment. Preserve that effective reference on the new setup.
      const auto name=setup->GetStringParameter("FM");
      auto *model=Moderator::Instance()->GetConfiguredObject(name);
      if (!model || !model->IsOfType(Gmat::ODE_MODEL))
         throw std::runtime_error("Build a configured force-model reference before cloning this propagator.");
      values.insert("FM",QString::fromStdString(name));
   }
   return values;
}
QString nativeResourceCopySnapshot(GmatBase &object)
{
   struct RestorePrecision {
      GmatGlobal *global;
      Integer previous;
      ~RestorePrecision() { global->SetDataPrecision(previous); }
   } restore{GmatGlobal::Instance(),GmatGlobal::Instance()->GetDataPrecision()};
   restore.global->SetDataPrecision(std::max(restore.previous,
      static_cast<Integer>(std::numeric_limits<Real>::max_digits10)));
   ObjectScriptExportScope snapshot;
   return QString::fromStdString(object.GetGeneratingString(Gmat::OBJECT_EXPORT));
}
class CloneIncludeExpansionRequired : public std::runtime_error
{
public:
   explicit CloneIncludeExpansionRequired(const char *message):std::runtime_error(message){}
};
QString normalizedCloneStatement(QString code)
{
   code=code.trimmed(); if (code.endsWith(';')) code.chop(1);
   code.remove(QRegularExpression("^GMAT\\s+"));
   QString result; bool quoted=false;
   for (auto ch:code) { if (ch=='\'') quoted=!quoted; if (quoted || !ch.isSpace()) result+=ch; }
   return result;
}
QString commentCloneIncludes(QString text)
{
   const QRegularExpression include("^\\s*#Include\\b");
   const auto statements=scriptStatements(text);
   for (auto i=statements.crbegin();i!=statements.crend();++i) {
      if (!include.match(i->code).hasMatch()) continue;
      qsizetype first=0; while (first<i->code.size() && i->code[first].isSpace()) ++first;
      if (first<i->code.size()) text.insert(i->positions[first],"% ");
   }
   return text;
}
QString copiedCloneIncludeSource(const QString &source,const QtScriptSource &captured)
{
   // Copy the exact successful Build inputs, never a later on-disk revision.
   // Keep root text outside include lines; nested include directives become
   // comments because their captured bodies follow in the same logical order.
   const QRegularExpression include("^\\s*#Include\\b");
   struct Group { QString code,root,text; };
   QVector<Group> groups; int active=-1;
   for (const auto &block:captured.blocks) {
      const auto text=captured.text.mid(block.begin,block.end-block.begin);
      if (!block.included) {
         active=-1;
         const auto statements=scriptStatements(text);
         if (statements.size()==1 && include.match(statements.first().code).hasMatch()) {
            groups.append({normalizedCloneStatement(statements.first().code),block.rootBlock,{}});
            active=groups.size()-1;
         }
      } else if (active>=0 && block.rootBlock==groups[active].root) {
         groups[active].text+=commentCloneIncludes(text);
      } else {
         throw std::runtime_error("The included source capture is incomplete. Build again before copying included statements.");
      }
   }
   struct Replacement { qsizetype begin,end; QString text; };
   QVector<Replacement> replacements; int next=0;
   for (const auto &statement:scriptStatements(source)) {
      if (!include.match(statement.code).hasMatch()) continue;
      if (next>=groups.size() || normalizedCloneStatement(statement.code)!=groups[next].code)
         throw std::runtime_error("Cannot safely match this include to its Build input. Keep the include or edit the defining script.");
      qsizetype first=0,last=statement.code.size()-1;
      while (first<=last && statement.code[first].isSpace()) ++first;
      while (last>=first && statement.code[last].isSpace()) --last;
      if (first>last) throw std::runtime_error("The include has no source statement.");
      const auto begin=statement.positions[first];
      auto lineEnd=source.indexOf('\n',statement.positions[last]+1); if (lineEnd<0) lineEnd=source.size();
      const auto end=lineEnd+(lineEnd<source.size()?1:0);
      if (!replacements.isEmpty() && replacements.last().end>begin)
         throw std::runtime_error("Put each include on its own line before copying included statements.");
      replacements.append({begin,end,"% "+source.mid(begin,lineEnd-begin)+'\n'+groups[next].text});
      ++next;
   }
   if (next!=groups.size())
      throw std::runtime_error("Cannot locate the included Build statements safely.");
   auto result=source;
   for (auto i=replacements.crbegin();i!=replacements.crend();++i) result.replace(i->begin,i->end-i->begin,i->text);
   for (const auto &statement:scriptStatements(result))
      if (include.match(statement.code).hasMatch())
         throw std::runtime_error("A runtime include cannot be copied as configuration. Keep it in the defining script.");
   return result;
}
QString rebindArrayCloneSelfReferences(const QString &source,const QString &original,const QString &name)
{
   QString result; result.reserve(source.size());
   bool quoted=false,comment=false;
   for (qsizetype i=0;i<source.size();) {
      const auto character=source[i];
      if (comment) {
         result+=character; ++i;
         if (character=='\n') comment=false;
      } else if (character=='\'') {
         quoted=!quoted; result+=character; ++i;
      } else if (!quoted && character=='%') {
         comment=true; result+=character; ++i;
      } else if (!quoted && (character.isLetterOrNumber() || character=='_')) {
         auto end=i+1;
         while (end<source.size() && (source[end].isLetterOrNumber() || source[end]=='_')) ++end;
         auto previous=i;
         while (previous>0 && source[previous-1].isSpace()) --previous;
         const auto token=source.mid(i,end-i);
         // Only an object root is self-owned. A terminal property with the
         // same spelling (Anchor.X), other identifiers, and literal text stay.
         result+=(token==original && !(previous>0 && source[previous-1]=='.')) ? name : token;
         i=end;
      } else {
         result+=character; ++i;
      }
   }
   return result;
}
QString cloneResourceSource(const QString &source,GmatBase &object,const QString &name,const QString &firstMissionStatement,const QMap<QString,QString> &copyDefaults,MainWindow::ResourceClonePolicy policy,bool copyIncludes=false)
{
   if (copyIncludes) {
      const auto captured=qtCapturedScriptSource(source);
      if (!captured) throw std::runtime_error("Build the current script successfully before copying included statements.");
      return cloneResourceSource(copiedCloneIncludeSource(source,*captured),object,name,firstMissionStatement,copyDefaults,policy);
   }
   const auto original=QString::fromStdString(object.GetName());
   const auto *body=dynamic_cast<CelestialBody *>(&object);
   // Physical-model copies need their native provider descriptor. Ordinary
   // user bodies retain authored settings and valid factory-unset values.
   const bool bodyCopy=body && body->UsesDefaultBodyModel();
   struct BodyDefault { Integer id; QString statement; };
   QVector<BodyDefault> bodyDefaults;
   QSet<Integer> authoredBodyFields;
   QString bodyDeclaration;
   if (bodyCopy) {
      auto value=resourceCloneDraft(object,original,policy);
      const auto snapshot=nativeResourceCopySnapshot(*value);
      const QRegularExpression created("^\\s*Create\\s+([A-Za-z][A-Za-z0-9_]*)\\s+"+QRegularExpression::escape(original)+"\\s*;?\\s*$");
      const QRegularExpression configured("^\\s*(?:GMAT\\s+)?("+QRegularExpression::escape(original)+")\\.([A-Za-z0-9_]+)\\s*=");
      for (const auto &statement:scriptStatements(snapshot)) {
         const auto creation=created.match(statement.code);
         if (creation.hasMatch()) { bodyDeclaration="Create "+creation.captured(1)+' '+name+";\n"; continue; }
         const auto property=configured.match(statement.code);
         if (!property.hasMatch()) continue;
         const Integer id=value->GetParameterID(property.captured(2).toStdString());
         auto code=statement.code;
         code.replace(property.capturedStart(1),original.size(),name);
         code=code.trimmed(); if (!code.endsWith(';')) code+=';';
         bodyDefaults.append({id,code+'\n'});
      }
      if (bodyDeclaration.isEmpty()) throw std::runtime_error("The body copy has no native declaration.");
   }
   QString implicitConfiguration;
   const bool implicitFrame=dynamic_cast<CoordinateSystem *>(&object) &&
      static_cast<CoordinateSystem &>(object).IsBuiltIn() && policy==MainWindow::ResourceClonePolicy::IncludeBuiltInFrames;
   const bool implicitPoint=dynamic_cast<Barycenter *>(&object) &&
      static_cast<Barycenter &>(object).IsBuiltIn();
   if (implicitFrame || implicitPoint) {
      auto value=resourceCloneDraft(object,original,policy);
      implicitConfiguration=nativeResourceCopySnapshot(*value);
      if (!implicitConfiguration.endsWith('\n')) implicitConfiguration+='\n';
   }
   // Authored resources retain explicit configuration. Regenerating their
   // whole source would lose expressions, spelling and comments.
   const QRegularExpression create("^\\s*Create\\s+([A-Za-z][A-Za-z0-9_]*)\\s+([^;]+?);?\\s*$",QRegularExpression::DotMatchesEverythingOption);
   const QRegularExpression definition("\\b("+QRegularExpression::escape(original)+"(?:\\s*\\[\\s*[1-9][0-9]*\\s*,\\s*[1-9][0-9]*\\s*\\])?)(?![A-Za-z0-9_])");
   const QRegularExpression assignment("^\\s*(?:GMAT\\s+)?("+QRegularExpression::escape(original)+")(?:\\.[A-Za-z0-9_.]+(?:\\([^;=]*\\))?|\\([^;=]*\\))?\\s*=");
   const auto normalize=[](QString code) {
      code=code.trimmed(); if (code.endsWith(';')) code.chop(1); code.remove(QRegularExpression("^GMAT\\s+"));
      QString result; bool quoted=false; for (auto ch:code) { if (ch=='\'') quoted=!quoted; if (quoted || !ch.isSpace()) result+=ch; } return result;
   };
   QString firstCommand;
   if (!firstMissionStatement.isEmpty()) { const auto commands=scriptStatements(firstMissionStatement); if (!commands.isEmpty()) firstCommand=normalize(commands.first().code); }
   const auto mainStatements=scriptStatements(source);
   const QRegularExpression include("^\\s*#Include\\b");
   const bool hasIncludes=std::any_of(mainStatements.cbegin(),mainStatements.cend(),[&](const auto &statement) { return include.match(statement.code).hasMatch(); });
   const auto captured=hasIncludes ? qtCapturedScriptSource(source) : std::nullopt;
   if (hasIncludes && !captured) throw std::runtime_error("Build the current script successfully before cloning resources from includes.");
   // Use exactly the logical input consumed by Build. Re-reading include files
   // here could copy different settings from the configured source object.
   // Built-in resources have no authored Create statement. Seed their detached
   // native configuration for extraction, then retain any authored overrides.
   const auto configurationSource=implicitConfiguration+(captured ? captured->text : source);
   const auto statements=scriptStatements(configurationSource);
   const QRegularExpression explicitBoundary("^\\s*BeginMissionSequence\\b");
   const bool explicitMission=std::any_of(statements.cbegin(),statements.cend(),[&](const auto &statement) { return explicitBoundary.match(statement.code).hasMatch(); });
   QString declaration,settings,boundaryCode; QSet<QString> explicitDefaults; qsizetype boundary=configurationSource.size(); bool located=firstCommand.isEmpty();
   for (const auto &statement:statements) {
      qsizetype first=0,last=statement.code.size()-1;
      while (first<=last && statement.code[first].isSpace()) ++first;
      while (last>=first && statement.code[last].isSpace()) --last;
      if (first>last) continue;
      if (explicitBoundary.match(statement.code).hasMatch() || (!explicitMission && !firstCommand.isEmpty() && normalize(statement.code)==firstCommand)) {
         boundary=statement.positions[first]; boundaryCode=normalize(statement.code); located=true; break;
      }
      const auto declared=create.match(statement.code);
      if (declared.hasMatch()) {
         const auto member=definition.match(declared.captured(2)); if (!member.hasMatch()) continue;
         if (!declaration.isEmpty()) throw std::runtime_error("Multiple declarations for the resource to clone.");
         declaration="Create "+declared.captured(1)+' '+name+member.captured(1).mid(original.size())+";\n";
         continue;
      }
      const auto configured=assignment.match(statement.code); if (!configured.hasMatch()) continue;
      const auto assignedProperty=QRegularExpression("^\\s*(?:GMAT\\s+)?"+QRegularExpression::escape(original)+
         "\\.([A-Za-z0-9_]+)(?=\\s*(?:\\(|\\.|=))").match(statement.code);
      Integer assignedId=-1;
      if (assignedProperty.hasMatch()) try { assignedId=object.GetParameterID(assignedProperty.captured(1).toStdString()); }
      catch (BaseException &) {} // A nested/specialized field keeps its source spelling below.
      if (bodyCopy && assignedId>=0) {
         const auto type=object.GetParameterType(assignedId);
         // Keep one effective list value: replaying additive/indexed kernel
         // assignments over a snapshot can change its contents or ordering.
         // PhysicalBody is the immutable constructor descriptor and is emitted
         // first from the native snapshot, ahead of Earth/Luna-only settings.
         if (object.GetParameterText(assignedId)=="PhysicalBody" ||
             type==Gmat::STRINGARRAY_TYPE || type==Gmat::OBJECTARRAY_TYPE ||
             object.IsParameterReadOnly(assignedId)) continue;
         authoredBodyFields.insert(assignedId);
      }
      for (auto it=copyDefaults.cbegin();it!=copyDefaults.cend();++it) {
         bool authored=QRegularExpression("^\\s*(?:GMAT\\s+)?"+QRegularExpression::escape(original)+"\\."+
            QRegularExpression::escape(it.key())+"\\s*=").match(statement.code).hasMatch();
         if (!authored && assignedId>=0) try { authored=assignedId==object.GetParameterID(it.key().toStdString()); }
         catch (BaseException &) {}
         if (authored) explicitDefaults.insert(it.key());
      }
      auto start=statement.positions[first],end=statement.positions[last]+1;
      const auto lineStart=start ? configurationSource.lastIndexOf('\n',start-1)+1 : 0;
      if (configurationSource.mid(lineStart,start-lineStart).trimmed().isEmpty()) start=lineStart;
      auto lineEnd=configurationSource.indexOf('\n',end); if (lineEnd<0) lineEnd=configurationSource.size();
      const auto tail=configurationSource.mid(end,lineEnd-end).trimmed();
      if (tail.isEmpty() || tail.startsWith('%')) end=lineEnd+(lineEnd<configurationSource.size() ? 1 : 0);
      auto copied=configurationSource.mid(start,end-start);
      // Like wx Clone, keep references to other resources, including references
      // in array expressions and quoted filenames. Change only assignment owner.
      const auto position=statement.positions[configured.capturedStart(1)]-start;
      copied.replace(position,original.size(),name);
      if (!copied.endsWith('\n')) copied+='\n';
      settings+=copied;
   }
   if (declaration.isEmpty() && bodyCopy) declaration=bodyDeclaration;
   if (declaration.isEmpty()) throw std::runtime_error("Cannot locate this resource's declaration safely. Clone it in the script that defines it.");
   if (!located) throw std::runtime_error("Cannot locate the mission boundary safely. Add BeginMissionSequence before cloning this resource.");
   if (captured || !implicitConfiguration.isEmpty()) {
      if (boundary==configurationSource.size()) boundary=source.size();
      else {
         const auto containingBlock=[&](qsizetype position) -> const QtScriptSourceBlock * {
            if (!captured) return nullptr;
            position-=implicitConfiguration.size();
            for (const auto &block:captured->blocks) if (position>=block.begin && position<block.end) return &block;
            return nullptr;
         };
         const auto *owner=containingBlock(boundary);
         if (captured && !owner) throw std::runtime_error("Cannot locate the built mission boundary. Build again before cloning this resource.");
         QString anchor=boundaryCode;
         if (owner && owner->included) {
            int roots=0;
            for (const auto &statement:scriptStatements(owner->rootBlock)) if (include.match(statement.code).hasMatch()) { anchor=normalize(statement.code); ++roots; }
            if (roots!=1) throw std::runtime_error("Cannot locate the main script's mission include safely.");
            // A mission-only include is a safe insertion point. If the same
            // include also configures resources, moving copied expressions in
            // front of that configuration would change dependency ordering.
            for (const auto &statement:statements) {
               qsizetype first=0; while (first<statement.code.size() && statement.code[first].isSpace()) ++first;
               if (first==statement.code.size()) continue;
               const auto position=statement.positions[first]; if (position>=boundary) break;
               const auto *block=containingBlock(position);
               if (block && block->included && block->rootBlock==owner->rootBlock && !include.match(statement.code).hasMatch())
                  throw CloneIncludeExpansionRequired("This include configures resources before starting the mission. Put the mission boundary in the main script before cloning, so expressions keep their dependency order.");
            }
         }
         int matches=0;
         for (const auto &statement:mainStatements) if (normalize(statement.code)==anchor) {
            qsizetype first=0; while (first<statement.code.size() && statement.code[first].isSpace()) ++first;
            if (first<statement.code.size()) { boundary=statement.positions[first]; ++matches; }
         }
         if (matches!=1) throw std::runtime_error("Cannot locate a unique mission insertion point in the main script.");
      }
      if (declaration.startsWith("Create Array ") && arrayExpressions(configurationSource,original)!="[]" && arrayExpressions(source,original)=="[]")
         throw CloneIncludeExpansionRequired("This array has a mission initializer in an included file. Clone it in the defining script to keep its expression order.");
   }
   // Palette, default filenames/function paths and implicit FM references can
   // depend on creation context. Freeze only their un-authored effective values;
   // preserve explicit aliases/expressions and unrelated source spelling.
   if (bodyCopy) {
      QString defaults;
      for (const auto &field:bodyDefaults)
         if (!authoredBodyFields.contains(field.id)) defaults+=field.statement;
      settings=defaults+settings;
   } else for (auto it=copyDefaults.cbegin();it!=copyDefaults.cend();++it)
      if (!explicitDefaults.contains(it.key())) settings+=name+"."+it.key()+" = "+it.value()+";\n";
   auto block=declaration+settings;
   const auto cameras=qtCameraSettings(source);
   if (cameras.contains(original)) block+=qtCameraDirective(name,cameras.value(original));
   if (boundary>0 && source[boundary-1]!='\n') block.prepend('\n');
   auto result=source; result.insert(boundary,block);
   if (declaration.startsWith("Create Array ") && arrayExpressions(source,original)!="[]") {
      // The GUI's bounded array initializer is kept after BeginMissionSequence.
      // Copy it after the original block, retaining expression/dependency order;
      // other mission assignments to the original array are never duplicated.
      const auto marker="^[ \\t]*% GMAT-Qt-Array-Expressions "+QRegularExpression::escape(original);
      const auto begin=QRegularExpression(marker+" begin[ \\t]*(?:\\n|$)",QRegularExpression::MultilineOption).match(result);
      const auto end=QRegularExpression(marker+" end[ \\t]*(?:\\n|$)",QRegularExpression::MultilineOption).match(result);
      auto copied=result.mid(begin.capturedStart(),end.capturedEnd()-begin.capturedStart());
      copied.replace("% GMAT-Qt-Array-Expressions "+original+" begin","% GMAT-Qt-Array-Expressions "+name+" begin");
      copied.replace("% GMAT-Qt-Array-Expressions "+original+" end","% GMAT-Qt-Array-Expressions "+name+" end");
      copied.replace(QRegularExpression("^([ \\t]*(?:GMAT[ \\t]+)?)"+QRegularExpression::escape(original)+"(?=\\()",QRegularExpression::MultilineOption),"\\1"+name);
      // These statements initialize the copied array. Rebase its internal
      // self-references as well; references to other resources remain shared.
      copied=rebindArrayCloneSelfReferences(copied,original,name);
      if (!copied.endsWith('\n')) copied+='\n';
      result.insert(end.capturedEnd(),copied);
   }
   return result;
}
}

QString MainWindow::applyResourceChanges(const QString &name,
      const QMap<QString, QString> &requested, const QString &expectedScript)
{
   QMap<QString,QString> changes=requested;
   if (running) return "Stop the mission before editing resources.";
   if (!modelValid || expectedScript != builtScript || editor->toPlainText() != builtScript)
      return "The mission has changed. Build the current script and reopen this panel.";
   if (changes.isEmpty()) return {};
   auto *moderator = Moderator::Instance();
   auto *object = moderator->GetConfiguredObject(name.toStdString());
   if (!object) return "This resource no longer exists. Reopen the panel.";
   return applyResourceSettings(*object,changes,expectedScript);
}
QString MainWindow::applyResourceSettings(GmatBase &resource,const QMap<QString,QString> &requested,const QString &expectedScript)
{
   auto *object=&resource;
   const auto name=QString::fromStdString(resource.GetName());
   QMap<QString,QString> changes=requested;
   if (changes.isEmpty()) return applyModelScript(expectedScript);
   const QStringList objectDrawingKeys={"@QtObjectModelFiles","@QtPlayback","@QtStars","@QtSensorMasks","@QtAxesLabels","@QtFrameLabel","@QtObjectLabels","@QtObjectTrajectories","@QtObjectCenters","@QtObjectEndpoints","@QtObjectMarkerSizes","@QtObjectLineWidths","@QtObjectFontSizes","@QtObjectFontPositions","@QtObjectAxes","@QtObjectGrids","@QtObjectXYPlanes","@QtObjectVelocities","@QtObjectSegmentLabels"};
   const bool objectDrawing=std::any_of(objectDrawingKeys.cbegin(),objectDrawingKeys.cend(),[&](const auto &key) { return changes.contains(key); });
   if (objectDrawing && !object->IsOfType("OrbitView")) return "Object drawing settings belong to an OrbitView.";
   if (changes.contains("@QtStars")) try {
      // The selected Star options snapshot wins when paired with its ordinary
      // count control, which shares the same pending count in ResourceEditor.
      const auto stars=qtStars(changes.value("@QtStars"));
      if (stars) changes["StarCount"]=QString::number(stars->customCount);
   } catch (const std::exception &error) { return QString::fromUtf8(error.what()); }
   if (changes.contains("@QtSolverLastN") && !object->IsOfType("OrbitView")) return "LastN solver retention belongs to an OrbitView.";
   const bool solverDrawing=object->IsOfType("OrbitView") && (changes.contains("SolverIterations") || changes.contains("@QtSolverLastN"));
   std::optional<int> solverLastN;
   if (solverDrawing) try {
      const auto mode=changes.value("SolverIterations");
      const auto count=orbitSolverLastN(changes.value("@QtSolverLastN","1"));
      if (mode=="LastN" || (!changes.contains("SolverIterations") && !changes.value("@QtSolverLastN").trimmed().isEmpty())) {
         solverLastN=count;
         if (!solverLastN) return "Enter a LastN count, or choose All, Current or None.";
         changes["SolverIterations"]="All";
      }
      changes.remove("@QtSolverLastN");
   } catch (const std::exception &error) { return QString::fromUtf8(error.what()); }
   QMap<QString,QString> external;
   for (auto it=changes.cbegin();it!=changes.cend();++it) if (it.key().startsWith("@ExternalForce.")) external[it.key()]=it.value();
   bool structuralExternal=false;
   if (!external.isEmpty()) {
      if (!object->IsOfType("ODEModel")) return "External forces belong to a force model.";
      const auto error=validateExternalForceSettings(external); if (!error.isEmpty()) return error;
      const auto original=externalForceSettings(*object);
      structuralExternal=original.value("@ExternalForce.Enabled")!=external.value("@ExternalForce.Enabled");
      if (!structuralExternal && external.value("@ExternalForce.Enabled")=="true") {
         // Existing contributors use the ordinary source-preserving field
         // patcher, retaining implicit settings and declaration ordering.
         const QMap<QString,QString> fields={{"@ExternalForce.Module","External.ScriptFileName"},{"@ExternalForce.Function","External.DerivativesFunction"},{"@ExternalForce.ExcludeOtherForces","External.ExcludeOtherForces"}};
         for (auto it=fields.cbegin();it!=fields.cend();++it) if (original.value(it.key())!=external.value(it.key())) changes[it.value()]=external.value(it.key());
         for (auto it=external.cbegin();it!=external.cend();++it) changes.remove(it.key());
      }
   }
   QMap<QString,QString> polyhedronMoves;
   if (object->IsOfType("ODEModel") && !changes.contains("@PolyhedronForces")) {
      const auto original=polyhedronSettings(*object); auto pending=original; QStringList consumed;
      for (int index=0;index<original.size();++index) {
         auto row=original[index].toObject(); const auto body=row.value("body").toString(); const auto prefix="PolyhedronGravityModel."+body+'.';
         if (changes.contains(prefix+"CreateForceBody") && changes.value(prefix+"CreateForceBody").trimmed()!=body) {
            polyhedronMoves[body]=changes.value(prefix+"CreateForceBody").trimmed();
            row["body"]=polyhedronMoves.value(body); consumed.append(prefix+"CreateForceBody");
         }
         for (const auto &field:QStringList{"ShapeFileName","BodyDensity"}) if (changes.contains(prefix+field)) {
            row[field=="ShapeFileName" ? "shape" : "density"]=changes.value(prefix+field); consumed.append(prefix+field);
         }
         pending[index]=row;
      }
      if (!polyhedronMoves.isEmpty()) {
         changes["@PolyhedronForces"]=QString::fromUtf8(QJsonDocument(pending).toJson(QJsonDocument::Compact));
         for (const auto &field:consumed) changes.remove(field);
      }
   }
   const bool replacePolyhedron=changes.contains("@PolyhedronForces"); QJsonArray polyhedron;
   if (replacePolyhedron) {
      if (!object->IsOfType("ODEModel")) return "Polyhedron contributors belong to a force model.";
      QJsonParseError parse; const auto value=QJsonDocument::fromJson(changes.value("@PolyhedronForces").toUtf8(),&parse);
      if (parse.error!=QJsonParseError::NoError || !value.isArray()) return "Invalid polyhedron contributor settings.";
      polyhedron=value.array(); const auto error=validatePolyhedronSettings(polyhedron); if (!error.isEmpty()) return error;
      QStringList originalBodies; for (const auto &entry:polyhedronSettings(*object)) originalBodies.append(entry.toObject().value("body").toString());
      for (const auto &entry:polyhedron) {
         const auto row=entry.toObject(); const auto origin=row.value("previousBody").toString();
         if (origin.isEmpty()) continue;
         if (!originalBodies.removeOne(origin)) return "The original polyhedron contributor is unavailable. Reopen the panel.";
         polyhedronMoves[origin]=row.value("body").toString();
      }
   }
   if (changes.isEmpty() && !solverDrawing) return external.isEmpty() ? QString() : externalForceSettingsError(*object,external);
   const bool shadows=object->IsOfType("SolarPowerSystem") && changes.size()==1 && changes.contains("ShadowBodies");
   if (shadows) {
      try {
         // Keep implicit defaults and unrelated configuration unchanged.
         // Whole-mission serialization can apply a previously implicit power
         // epoch and change its decay calculation during a body-list edit.
         QMap<QString,QStringList> expected;
         for (auto it=changes.cbegin();it!=changes.cend();++it) expected[it.key()]=splitResourceReferences(it.value());
         QString block;
         const QStringList fields={"ShadowBodies"};
         for (const auto &field:fields) {
            if (!changes.contains(field)) continue;
            block+=replaceResourceList(*object,"GMAT "+name+"."+field+" = {};\n",field,changes.value(field));
         }
         QString firstCommand;
         for (const auto &node:missionState.nodes) if (node.type!="BeginMissionSequence") { firstCommand=node.statement; break; }
         return applyModelScript(setConfigurationBlock(expectedScript,name,changes.keys(),block,firstCommand),[name,expected] {
            auto *updated=Moderator::Instance()->GetConfiguredObject(name.toStdString());
            if (!updated) return QString("The resource was not retained.");
            for (auto it=expected.cbegin();it!=expected.cend();++it) { QStringList actual; for (const auto &body:updated->GetStringArrayParameter(it.key().toStdString())) actual.append(QString::fromStdString(body)); if (actual!=it.value()) return QString("The selected bodies were not retained. The previous configuration was restored."); }
            return QString();
         });
      } catch (BaseException &error) { return QString::fromStdString(error.GetFullMessage()); }
      catch (const std::exception &error) { return QString::fromUtf8(error.what()); }
   }
   if (auto *body=dynamic_cast<CelestialBody *>(object)) {
      try {
         QString firstCommand;
         for (const auto &node:missionState.nodes) if (node.type!="BeginMissionSequence") { firstCommand=node.statement; break; }
         return applyModelScript(celestialBodyScript(*body,expectedScript,changes,firstCommand),[name,changes] {
            auto *updated=dynamic_cast<CelestialBody *>(Moderator::Instance()->GetConfiguredObject(name.toStdString()));
            return updated ? celestialBodySettingsError(*updated,changes) : QString("This body was not retained. The previous configuration was restored.");
         });
      } catch (BaseException &error) { return QString::fromStdString(error.GetFullMessage()); }
      catch (const std::exception &error) { return QString::fromUtf8(error.what()); }
   }
   if (auto *system=dynamic_cast<SolarSystem *>(object)) {
      try {
         QString firstCommand;
         for (const auto &node:missionState.nodes) if (node.type!="BeginMissionSequence") { firstCommand=node.statement; break; }
         const auto values=solarSystemSettings(*system);
         auto pending=values.values;
         for (auto it=changes.cbegin();it!=changes.cend();++it) {
            if (!pending.contains(it.key())) return "This solar-system setting is not editable here.";
            pending[it.key()]=it.value();
         }
         const auto selected=pending.value("EphemerisSource");
         if (changes.contains("EphemerisSource") && !changes.contains("DEFilename") && values.deFiles.contains(selected)) {
            pending["DEFilename"]=values.deFiles.value(selected); pending["@DEFileSource"]=selected;
         }
         return applyModelScript(solarSystemScript(expectedScript,values,pending,firstCommand),[pending] {
            return solarSystemSettingsError(*Moderator::Instance()->GetSolarSystemInUse(),pending);
         });
      } catch (BaseException &error) { return QString::fromStdString(error.GetFullMessage()); }
      catch (const std::exception &error) { return QString::fromUtf8(error.what()); }
   }
   if (object->GetTypeName()=="Variable" || object->GetTypeName()=="String") {
      if (changes.size()!=1 || !changes.contains("Value")) return "Edit the parameter's initial value.";
      try {
         QString firstCommand;
         for (const auto &node:missionState.nodes) if (node.type!="BeginMissionSequence") { firstCommand=node.statement; break; }
         return applyModelScript(setUserParameterValue(expectedScript,name,QString::fromStdString(object->GetTypeName()),changes.value("Value"),firstCommand),[name,type=QString::fromStdString(object->GetTypeName()),value=changes.value("Value")] { return userParameterValueError(name,type,value); });
      }
      catch (const std::exception &error) { return QString::fromUtf8(error.what()); }
   }
   auto *calculatedPoint=dynamic_cast<CalculatedPoint *>(object);
   const bool builtInPoint=calculatedPoint && calculatedPoint->IsBuiltIn();
   if (builtInPoint) for (auto it=changes.cbegin();it!=changes.cend();++it)
      if (it.key()!="OrbitColor" && it.key()!="TargetColor") return "Only orbit and target colors can be changed on this built-in calculated point.";
   if (changes.contains("@DynamicData") && !object->IsOfType("DynamicDataDisplay")) return "Grid settings require a dynamic data display.";
   if (changes.contains("@TrackingConfigs") && !object->IsOfType("TrackingFileSet")) return "Tracking configurations require a TrackingFileSet.";
   if (changes.contains("@ArrayExpressions") && !object->IsOfType("Array")) return "Cell expressions require an Array.";
   if (changes.contains("@ArrayExpressions") && changes.size()==1) {
      try {
         return applyModelScript(setArrayExpressions(expectedScript,name,changes["@ArrayExpressions"],
            object->GetIntegerParameter("NumRows"),object->GetIntegerParameter("NumCols")));
      } catch (const std::exception &error) { return QString::fromUtf8(error.what()); }
   }
   QString candidate;
   try {
      setScriptDirectory();
      QtResourcePreview proposed(object->Clone());
      if (!proposed) return "This resource cannot be edited.";
      if (changes.contains("@DynamicData")) applyDynamicDataSettings(*proposed,changes.value("@DynamicData"));
      const bool pairedMixture=object->IsOfType("Thruster") && changes.contains("Tank") && changes.contains("MixRatio");
      const QString mixture=changes.value("MixRatio");
      const auto propChanges=applyPropSetupProperties(*proposed,changes);
      const auto orbitChanges=applySpacecraftOrbitProperties(*proposed,changes);
      const auto attitudeChanges=applyAttitudeProperties(*proposed,changes);
      const auto gravityChanges=applyGravityBodyProperties(*proposed,changes);
      const auto tankChanges=applyChemicalTankProperties(*proposed,changes);
      const auto regionChanges=applyRegionProperties(*proposed,changes);
      const auto customFovChanges=applyCustomFovProperties(*proposed,changes,customFovCoordinates(*object,expectedScript));
      const auto atmosphereChanges=applyAtmosphereProperties(*proposed,changes);
      const auto stationChanges=applyGroundStationLocation(*proposed,changes);
      const auto eventChanges=applyEventLocatorProperties(*proposed,changes,!Moderator::Instance()->GetConfiguredObject(name.toStdString()));
      const auto viewChanges=applyOrbitViewProperties(*proposed,changes);
      const auto burnChanges=applyBurnProperties(*proposed,changes);
      const auto ephemerisChanges=applyEphemerisProperties(*proposed,changes);
      const auto intervalChanges=applyEpochIntervalProperties(*proposed,changes);
      const auto warmChanges=applyWarmStartProperties(*proposed,changes);
      // A source switch can make BodyNames writable or inactive. Apply that
      // descriptor before the alphabetically earlier body-list field.
      const bool barycenterSource=proposed->IsOfType("Barycenter") && changes.contains("EphemerisSource");
      if (barycenterSource) setResourceProperty(*proposed,"EphemerisSource",changes.value("EphemerisSource"));
      const QString modelField=proposed->IsOfType("ProcessNoiseModel") ? "Type" : proposed->IsOfType("EstimatedParameter") ? "Model" : QString();
      if (!modelField.isEmpty() && changes.contains(modelField)) setResourceProperty(*proposed,modelField,changes.value(modelField));
      for (auto it = changes.cbegin(); it != changes.cend(); ++it) {
         if (barycenterSource && it.key()=="EphemerisSource") continue;
         if (propChanges.contains(it.key()) || orbitChanges.contains(it.key()) || attitudeChanges.contains(it.key()) || gravityChanges.contains(it.key()) || tankChanges.contains(it.key()) || regionChanges.contains(it.key()) || customFovChanges.contains(it.key()) || atmosphereChanges.contains(it.key()) || stationChanges.contains(it.key()) || eventChanges.contains(it.key()) || viewChanges.contains(it.key()) || burnChanges.contains(it.key()) || ephemerisChanges.contains(it.key()) || objectDrawingKeys.contains(it.key()) || it.key()=="@ArrayExpressions" || it.key()=="@DynamicData" || it.key()=="@TrackingConfigs" || it.key().startsWith("@ExternalForce.") || it.key()=="@PolyhedronForces" || (pairedMixture && it.key()=="MixRatio")) continue;
         if (intervalChanges.contains(it.key()) || warmChanges.contains(it.key()) || it.key()==modelField || isResourceList(*proposed,it.key())) continue;
         // A disabled, newly created XY plot may not have an X parameter yet.
         // Its primary form submits unchanged fields alongside display edits;
         // do not ask the reference setter to clear an already-unset name.
         // Clearing an existing X reference or enabling an incomplete plot
         // still goes through the normal validation.
         if (proposed->IsOfType("XYPlot") && it.key()=="XVariable" && it.value().trimmed().isEmpty() &&
             object->GetStringParameter("XVariable").empty() && !proposed->GetBooleanParameter("ShowPlot")) continue;
         try { setResourceProperty(*proposed, it.key(), it.value()); }
         catch (BaseException &error) { return it.key() + ": " + QString::fromStdString(error.GetFullMessage()); }
         catch (const std::exception &error) { return it.key() + ": " + QString::fromUtf8(error.what()); }
      }
      validateResourceProperties(*proposed,replacePolyhedron);
      if (proposed->IsOfType("ODEModel") && (changes.contains("PrimaryBodies") || changes.contains("PointMasses"))) {
         const auto effective=[&](const QString &field) {
            if (changes.contains(field)) return splitResourceReferences(changes.value(field));
            QStringList names; for (const auto &name:proposed->GetStringArrayParameter(field.toStdString())) names.append(QString::fromStdString(name)); return names;
         };
         const auto primary=effective("PrimaryBodies"),points=effective("PointMasses");
         for (const auto &body:primary) if (points.contains(body)) return "A body cannot be both primary gravity and point mass. Adjust both lists before Apply.";
      }
      if (proposed->GetTypeName()=="XYPlot" && proposed->GetBooleanParameter("ShowPlot")) {
         const bool emptyY=changes.contains("YVariables") ? splitResourceReferences(changes.value("YVariables")).isEmpty() : proposed->GetStringArrayParameter("YVariables").empty();
         if (emptyY) return "Select at least one Y parameter, or turn off Show plot.";
      }
      if ((proposed->GetTypeName()=="GroundTrackPlot" || proposed->GetTypeName()=="GroundTrack") && proposed->GetBooleanParameter("ShowPlot")) {
         const bool empty=changes.contains("Add") ? splitResourceReferences(changes.value("Add")).isEmpty() : proposed->GetStringArrayParameter("Add").empty();
         if (empty) return "Select an object, or turn off Show plot.";
      }
      if (!proposed->Validate()) return "The resource rejected these settings.";
      candidate = expectedScript;
      if (builtInPoint) {
         // Default built-in points are cloaked and have no block to replace.
         // Write only their supported appearance settings; never create or
         // change their fixed body definition.
         QString block,firstCommand;
         for (const auto &node:missionState.nodes) if (node.type!="BeginMissionSequence") { firstCommand=node.statement; break; }
         for (auto it=changes.cbegin();it!=changes.cend();++it) {
            const QString key=name+"."+it.key();
            const QString assignment="GMAT "+key+" = "+QString::fromStdString(proposed->GetStringParameter(it.key().toStdString()))+";";
            block+=assignment+'\n';
         }
         return applyModelScript(setConfigurationBlock(expectedScript,name,changes.keys(),block,firstCommand));
      }
      auto serialize=[](GmatBase &resource) {
         // Display precision can round a legal real value onto an excluded
         // endpoint. GUI commits must round-trip the native double instead.
         // Restore the process setting on every return and exception path.
         struct RestorePrecision {
            GmatGlobal *global;
            Integer previous;
            ~RestorePrecision() { global->SetDataPrecision(previous); }
         } restore{GmatGlobal::Instance(),GmatGlobal::Instance()->GetDataPrecision()};
         restore.global->SetDataPrecision(std::max(restore.previous,
            static_cast<Integer>(std::numeric_limits<Real>::max_digits10)));
         if (resource.IsOfType("PlanetographicRegion")) return regionResourceScript(resource);
         if (!resource.IsOfType(Gmat::PROP_SETUP)) return QString::fromStdString(resource.GetGeneratingString(Gmat::SCRIPTING));
         // The full script writes force models in their own section. Match that
         // convention without changing the configured object's output flags.
         QtResourcePreview copy(resource.Clone());
         copy->TakeAction("ExcludeODEModel");
         return QString::fromStdString(copy->GetGeneratingString(Gmat::SCRIPTING));
      };
      const auto snapshot=[&](GmatBase &resource) { return resource.IsOfType("Spacecraft") ? spacecraftOrbitScript(resource) : resource.IsOfType("OrbitView") ? orbitViewScript(resource) : (resource.IsOfType("ImpulsiveBurn") || resource.IsOfType("FiniteBurn")) ? burnResourceScript(resource) : serialize(resource); };
      auto oldBlock = omitUnsetHardwareFovs(snapshot(*object),object);
      if (auto *spacecraft=dynamic_cast<Spacecraft *>(object); spacecraft && !orbitChanges.isEmpty()) {
         // Orbit commits serialize a lossless Cartesian tuple. The previous
         // Cartesian snapshot omits input aliases such as SMA/INC/MA, even
         // when those assignments are still in the user's source. Include
         // their actual statements in the patch's old-key inventory so the
         // commit retires them instead of mixing two input representations.
         QSet<QString> aliases{"MA","EA","HA","Element1","Element2","Element3","Element4","Element5","Element6"};
         const auto *types=StateConversionUtil::GetStateTypeList();
         for (int i=0;i<StateConversionUtil::GetTypeCount();++i)
            for (const auto &label:spacecraft->GetStateElementLabels(types[i])) aliases.insert(QString::fromStdString(label));
         for (const auto &label:QStringList{"X","Y","Z","VX","VY","VZ"}) aliases.remove(label);
         const QRegularExpression assignment("^\\s*(?:GMAT\\s+)?"+QRegularExpression::escape(name)+"\\.([A-Za-z0-9_]+)\\s*=");
         bool replacedInputs=false;
         for (const auto &statement:scriptStatements(expectedScript)) {
            if (QRegularExpression("^\\s*BeginMissionSequence\\b").match(statement.code).hasMatch()) break;
            const auto match=assignment.match(statement.code);
            if (match.hasMatch() && aliases.contains(match.captured(1))) {
               oldBlock+='\n'+statement.code;
               if (!statement.code.trimmed().endsWith(';')) oldBlock+=';';
               replacedInputs=true;
            }
         }
         if (replacedInputs) {
            // A selector-only edit can leave every physical component equal.
            // Replacing its input aliases still requires all six Cartesian
            // assignments, including unchanged and zero components.
            oldBlock.remove(QRegularExpression("^[ \\t]*(?:GMAT[ \\t]+)?"+QRegularExpression::escape(name)+
               "\\.(?:X|Y|Z|VX|VY|VZ)[ \\t]*=[^;\\n]*;[^\\n]*(?:\\n|$)",QRegularExpression::MultilineOption));
         }
      }
      auto newBlock = snapshot(*proposed);
      if (!customFovChanges.isEmpty()) newBlock=customFovResourceScript(*proposed,customFovEditedCoordinates(changes,customFovCoordinates(*object,expectedScript)));
      for (auto it=changes.cbegin();it!=changes.cend();++it)
         if (!objectDrawingKeys.contains(it.key()) && it.key()!="@ArrayExpressions" && it.key()!="@DynamicData" && it.key()!="@TrackingConfigs" && !it.key().startsWith("@ExternalForce.") && it.key()!="@PolyhedronForces" && !orbitChanges.contains(it.key()) && !regionChanges.contains(it.key()) && !customFovChanges.contains(it.key()) && !atmosphereChanges.contains(it.key()) && !eventChanges.contains(it.key()) && !viewChanges.contains(it.key()) && !burnChanges.contains(it.key()) && isResourceList(*proposed,it.key())) newBlock=replaceResourceList(*proposed,newBlock,it.key(),it.value(),pairedMixture && it.key()=="Tank" ? &mixture : nullptr);
      if (changes.contains("@TrackingConfigs")) newBlock=replaceTrackingConfigurations(*proposed,newBlock,changes.value("@TrackingConfigs"));
      // Keep a user's finite scalar spelling when it denotes exactly the
      // accepted native double. Full-precision serialization still protects
      // values near excluded endpoints; this only replaces an equivalent RHS.
      // Unchanged fields must not become explicit configuration defaults.
      static const QRegularExpression realLiteral(R"(\A[+-]?(?:[0-9]+(?:\.[0-9]*)?|\.[0-9]+)(?:[eE][+-]?[0-9]+)?\z)");
      for (auto it=changes.cbegin();it!=changes.cend();++it) {
         const auto literal=it.value().trimmed();
         if (!realLiteral.match(literal).hasMatch()) continue;
         bool valid=false; const auto value=literal.toDouble(&valid);
         if (!valid || !std::isfinite(value)) continue;
         try {
            const auto label=it.key().toStdString();
            const auto oldId=object->GetParameterID(label),newId=proposed->GetParameterID(label);
            if (object->GetParameterType(oldId)!=Gmat::REAL_TYPE || proposed->GetParameterType(newId)!=Gmat::REAL_TYPE ||
                proposed->GetRealParameter(newId)!=value || object->GetRealParameter(oldId)==value) continue;
         } catch (BaseException &) { continue; } // Composite/plugin metadata need not be scalar parameters.
         const QRegularExpression assignment("(?m)^[ \\t]*(?:GMAT[ \\t]+)?"+QRegularExpression::escape(name+"."+it.key())+"[ \\t]*=[ \\t]*([^;\\n]+);[ \\t]*$");
         auto matches=assignment.globalMatch(newBlock); if (!matches.hasNext()) continue;
         const auto match=matches.next(); if (matches.hasNext()) continue;
         const auto serialized=match.captured(1).trimmed();
         if (!realLiteral.match(serialized).hasMatch()) continue;
         bool serializedValid=false; const auto serializedValue=serialized.toDouble(&serializedValid);
         if (serializedValid && serializedValue==value) newBlock.replace(match.capturedStart(1),match.capturedLength(1),literal);
      }
      if (changes.contains("FieldOfView") && object->IsOfType("Imager")) {
         // Imager's getter can still read the clone's old FOV pointer after
         // its string setter changes the reference name. Serialize the pending
         // reference explicitly; the interpreter resolves it on rebuild.
         const auto key=name+".FieldOfView";
         newBlock.remove(QRegularExpression("^[ \\t]*(?:GMAT[ \\t]+)?"+QRegularExpression::escape(key)+"[ \\t]*=[^;\\n]*;",QRegularExpression::MultilineOption));
         const auto value=changes.value("FieldOfView").trimmed();
         if (!value.isEmpty()) newBlock+="\nGMAT "+key+" = "+value+";\n";
      }
      if (changes.contains("Propagator") && (object->IsOfType("Simulator") || object->IsOfType("Estimator"))) {
         // These setters replace the first propagator name without removing
         // its spacecraft map. The serializer then omits that map because it
         // iterates only the new name list. Retain every original explicit
         // mapping; the newly serialized scalar assignment sets the default.
         const QRegularExpression mapping("^[ \\t]*(?:GMAT[ \\t]+)?"+QRegularExpression::escape(name+".Propagator")+"[ \\t]*=[ \\t]*\\{[^;\\n]*\\}[ \\t]*;[^\\n]*(?:\\n|$)",QRegularExpression::MultilineOption);
         QString originalMappings;
         auto matches=mapping.globalMatch(oldBlock);
         while (matches.hasNext()) { const auto line=matches.next().captured(); originalMappings+=line; if (!line.endsWith('\n')) originalMappings+='\n'; }
         newBlock.remove(mapping);
         if (!newBlock.endsWith('\n')) newBlock+='\n';
         newBlock+=originalMappings;
      }
      QString firstCommand;
      for (const auto &node:missionState.nodes) if (node.type!="BeginMissionSequence") { firstCommand=node.statement; break; }
      candidate=patchResourceConfiguration(expectedScript,name,oldBlock,omitUnsetHardwareFovs(newBlock,proposed.get()),firstCommand,object->IsOfType("ODEModel"));
      if (object->IsOfType("PropSetup") && changes.contains("Type") && object->GetStringParameter("Type")!=changes.value("Type").trimmed().toStdString()) candidate=orderPropagatorType(candidate,name,firstCommand);
      if (object->IsOfType("Array") && (changes.contains("@ArrayExpressions") || changes.contains("RmatValue")))
         candidate=setArrayExpressions(candidate,name,changes.value("@ArrayExpressions",arrayExpressions(expectedScript,name)),
            proposed->GetIntegerParameter("NumRows"),proposed->GetIntegerParameter("NumCols"));
      // Explicit camera controls take precedence over imported primary-camera
      // behavior. Named secondary views remain independent.
      const QStringList cameraFields={"ViewPointReference","ViewPointVector","ViewScaleFactor","ViewDirection","ViewUpAxis","ViewUpCoordinateSystem"};
      const bool cameraEdited=std::any_of(cameraFields.cbegin(),cameraFields.cend(),[&](const QString &field) { return changes.contains(field); });
      if (object->IsOfType("OrbitView") && cameraEdited) {
         const auto settings=qtCameraSettings(expectedScript);
         if (settings.contains(name)) {
            auto setting=settings.value(name);
            setting.segmentFrame.clear(); setting.reset.reset();
            if (!setting.automaticTrajectory.isEmpty() || !setting.automaticBody.isEmpty()) {
               if (!setting.automaticBody.isEmpty()) setting.bodyRelative=false;
               setting.automaticTrajectory.clear(); setting.automaticBody.clear(); setting.centerOffset.reset(); setting.lookAtRotation=false;
            }
            if (changes.contains("ViewUpAxis") || changes.contains("ViewUpCoordinateSystem")) setting.up.reset();
            if (changes.contains("ViewDirection")) { setting.centerOffset.reset(); setting.lookAtRotation=false; }
            candidate=setQtCameraSetting(candidate,name,setting);
         }
      }
      if (solverDrawing) {
         const auto settings=qtCameraSettings(candidate);
         if (solverLastN || settings.contains(name)) {
            auto setting=settings.value(name); setting.solverLastN=solverLastN;
            candidate=setQtCameraSetting(candidate,name,setting);
         }
      }
      if (object->IsOfType("OrbitView") && changes.contains("StarCount") && !changes.contains("@QtStars")) {
         const auto settings=qtCameraSettings(candidate);
         if (settings.contains(name) && settings.value(name).stars) {
            auto setting=settings.value(name); setting.stars->customCount=proposed->GetIntegerParameter("StarCount");
            candidate=setQtCameraSetting(candidate,name,setting);
         }
      }
      if (objectDrawing) {
         auto setting=qtCameraSettings(candidate).value(name);
         if (changes.contains("@QtPlayback")) setting.playback=qtPlayback(changes.value("@QtPlayback"));
         if (changes.contains("@QtStars")) setting.stars=qtStars(changes.value("@QtStars"));
         if (changes.contains("@QtSensorMasks")) setting.sensorMasks=qtSensorMasks(changes.value("@QtSensorMasks"));
         if (changes.contains("@QtAxesLabels")) setting.axesLabels=qtDrawingFlag(changes.value("@QtAxesLabels"));
         if (changes.contains("@QtFrameLabel")) setting.frameLabel=qtDrawingFlag(changes.value("@QtFrameLabel"));
         if (changes.contains("@QtObjectModelFiles")) setting.objectModelFiles=qtObjectModelFiles(changes.value("@QtObjectModelFiles"));
         if (changes.contains("@QtObjectLabels")) setting.objectLabels=qtObjectFlags(changes.value("@QtObjectLabels"));
         if (changes.contains("@QtObjectTrajectories")) setting.objectTrajectories=qtObjectFlags(changes.value("@QtObjectTrajectories"));
         if (changes.contains("@QtObjectCenters")) setting.objectCenters=qtObjectFlags(changes.value("@QtObjectCenters"));
         if (changes.contains("@QtObjectEndpoints")) setting.objectEndpoints=qtObjectFlags(changes.value("@QtObjectEndpoints"));
         if (changes.contains("@QtObjectAxes")) setting.objectAxes=qtObjectFlags(changes.value("@QtObjectAxes"));
         if (changes.contains("@QtObjectGrids")) setting.objectGrids=qtObjectFlags(changes.value("@QtObjectGrids"));
         if (changes.contains("@QtObjectXYPlanes")) setting.objectXYPlanes=qtObjectFlags(changes.value("@QtObjectXYPlanes"));
         if (changes.contains("@QtObjectSegmentLabels")) setting.objectSegmentLabels=qtObjectFlags(changes.value("@QtObjectSegmentLabels"));
         if (changes.contains("@QtObjectVelocities")) setting.objectVelocities=qtObjectFlags(changes.value("@QtObjectVelocities"));
         if (changes.contains("@QtObjectMarkerSizes")) setting.objectMarkerSizes=qtObjectSizes(changes.value("@QtObjectMarkerSizes"));
         if (changes.contains("@QtObjectLineWidths")) setting.objectLineWidths=qtObjectWidths(changes.value("@QtObjectLineWidths"));
         if (changes.contains("@QtObjectFontSizes")) setting.objectFontSizes=qtObjectFontSizes(changes.value("@QtObjectFontSizes"));
         if (changes.contains("@QtObjectFontPositions")) setting.objectFontPositions=qtObjectFontPositions(changes.value("@QtObjectFontPositions"));
         candidate=setQtCameraSetting(candidate,name,setting);
      }
      if (object->IsOfType("OrbitView") && changes.contains("Add")) {
         const auto settings=qtCameraSettings(candidate);
         if (settings.contains(name)) {
            auto setting=settings.value(name); const auto &objects=proposed->GetStringArrayParameter("Add");
            auto prune=[&](auto &flags) {
               for (auto it=flags.begin();it!=flags.end();) {
                  if (std::find(objects.begin(),objects.end(),it.key().toStdString())==objects.end()) it=flags.erase(it); else ++it;
               }
            };
            prune(setting.objectModelFiles); prune(setting.objectLabels); prune(setting.objectTrajectories); prune(setting.objectCenters); prune(setting.objectEndpoints); prune(setting.objectMarkerSizes); prune(setting.objectLineWidths); prune(setting.objectFontSizes); prune(setting.objectFontPositions); prune(setting.objectAxes); prune(setting.objectGrids); prune(setting.objectXYPlanes); prune(setting.objectVelocities); prune(setting.objectSegmentLabels);
            candidate=setQtCameraSetting(candidate,name,setting);
         }
      }
   } catch (BaseException &error) { return QString::fromStdString(error.GetFullMessage()); }
   catch (const std::exception &error) { return QString::fromUtf8(error.what()); }
   const auto gravityCheck=[name,changes] {
      if (changes.contains("Type") || changes.contains("FM")) {
         auto *resource=Moderator::Instance()->GetConfiguredObject(name.toStdString());
         if (resource && resource->IsOfType("PropSetup")) for (const auto &field:QStringList{"Type","FM"}) if (changes.contains(field))
            if (QString::fromStdString(resource->GetStringParameter(field.toStdString()))!=changes.value(field).trimmed()) return QString("The selected propagator type or force model was not retained. The previous configuration was restored.");
      }
      if (!changes.contains("PrimaryBodies") && !changes.contains("PointMasses")) return QString();
      auto *model=Moderator::Instance()->GetConfiguredObject(name.toStdString()); if (!model) return QString("The force model was not retained.");
      for (const auto &field:QStringList{"PrimaryBodies","PointMasses"}) if (changes.contains(field)) {
         QStringList actual; for (const auto &body:model->GetStringArrayParameter(field.toStdString())) actual.append(QString::fromStdString(body));
         auto wanted=splitResourceReferences(changes.value(field)); actual.sort(); wanted.sort();
         if (actual!=wanted) return QString("The selected gravity bodies were not retained. The previous configuration was restored.");
      }
      return QString();
   };
   if (!external.isEmpty() || replacePolyhedron) {
      try {
         QString firstCommand; for (const auto &node:missionState.nodes) if (node.type!="BeginMissionSequence") { firstCommand=node.statement; break; }
         if (structuralExternal) candidate=externalForceScript(candidate,name,external,firstCommand);
         if (replacePolyhedron) candidate=polyhedronScript(candidate,*object,polyhedron,firstCommand,polyhedronMoves);
      } catch (BaseException &error) { return QString::fromStdString(error.GetFullMessage()); }
      catch (const std::exception &error) { return QString::fromUtf8(error.what()); }
      return applyModelScript(candidate,[name,external,replacePolyhedron,polyhedron,gravityCheck] {
         const auto gravityError=gravityCheck(); if (!gravityError.isEmpty()) return gravityError;
         auto *model=Moderator::Instance()->GetConfiguredObject(name.toStdString()); if (!model) return QString("The force model was not retained.");
         if (!external.isEmpty()) { const auto error=externalForceSettingsError(*model,external); if (!error.isEmpty()) return error; }
         return replacePolyhedron ? polyhedronSettingsError(*model,polyhedron) : QString();
      });
   }
   return applyModelScript(candidate,gravityCheck);
}

QString MainWindow::createResource(const QString &type,const QString &name,const QString &expectedScript,int rows,int columns,const std::optional<QString> &initialValue,const QString &functionPath,const QString &spacecraft,const QMap<QString,QString> &settings,ResourceCreationPolicy policy)
{
   return createResourceUnderBody(type,name,expectedScript,rows,columns,initialValue,functionPath,spacecraft,settings,policy,{});
}

QString MainWindow::importSatellite(const SatelliteImportData &data,const QString &name,const QString &expectedScript,const QString &storageDirectory,std::optional<int> propagationCommand,const QString &statePropagator)
{
   if (!ready || running || !modelValid || expectedScript!=builtScript || editor->toPlainText()!=builtScript)
      return "Build the current script before importing a satellite.";
   for (auto *child:workspace->subWindowList())
      if (auto *panel=dynamic_cast<EditablePanel *>(child->widget()); panel && panel->hasUnappliedInput())
         return "Apply or discard open panel changes before importing a satellite.";
   if (Moderator::Instance()->GetConfiguredObject(name.toStdString()) ||
       (!data.propagatorType.isEmpty() && Moderator::Instance()->GetConfiguredObject((name+"Prop").toStdString())))
      return "Choose a spacecraft name with an unused matching propagator name.";
   QString path=data.sourceFile;
   bool created=false;
   try {
      if (!data.state && data.elements.isEmpty() && (!QFileInfo(path).isFile() || !QFileInfo(path).isReadable()))
         return "Select a readable orbital-data file.";
      if (!data.elements.isEmpty()) {
         if (data.extension!="tle" && data.extension!="omm") return "Select TLE or OMM orbital elements.";
         const auto directory=storageDirectory.isEmpty()
            ? (scriptPath.isEmpty() ? QStandardPaths::writableLocation(QStandardPaths::AppDataLocation) : QFileInfo(scriptPath).absolutePath())+"/satellite-data"
            : storageDirectory;
         const auto digest=QString::fromLatin1(QCryptographicHash::hash(data.elements,QCryptographicHash::Sha256).toHex());
         path=QDir(directory).absoluteFilePath(digest+'.'+data.extension);
         satelliteImportScript(data,name,path);
         if (!QDir().mkpath(directory)) return "The orbital-data directory could not be created.";
         QFile existing(path);
         if (existing.exists()) {
            if (!existing.open(QIODevice::ReadOnly) || existing.readAll()!=data.elements) return "The saved orbital-data file has different contents.";
         } else {
            QFile output(path);
            if (!output.open(QIODevice::WriteOnly|QIODevice::NewOnly)) return "The orbital-data file could not be created.";
            created=true;
            if (output.write(data.elements)!=data.elements.size() || !output.flush()) {
               output.close(); QFile::remove(path); return "The orbital-data file could not be saved completely.";
            }
         }
      }
      const auto fragment=satelliteImportScript(data,name,path);
      auto candidate=builtScript;
      QString propagation;
      if (propagationCommand) {
         const auto propagator=data.propagatorType.isEmpty() ? statePropagator : name+"Prop";
         if (data.propagatorType.isEmpty()) {
            auto *setup=dynamic_cast<PropSetup *>(Moderator::Instance()->GetConfiguredObject(propagator.toStdString()));
            if (!setup || !setup->GetPropagator() || !setup->GetPropagator()->UsesODEModel())
               throw std::runtime_error("Select a numerical propagator for the imported state vector.");
         }
         if (*propagationCommand==-1) {
            propagation="Propagate "+propagator+"("+name+");";
            candidate=editMission(missionState,-1,MissionEdit::Append,propagation);
         } else {
            if (*propagationCommand<0 || *propagationCommand>=missionState.nodes.size())
               throw std::runtime_error("Select a current Propagate command.");
            const auto &node=missionState.nodes[*propagationCommand];
            if (node.type!="Propagate" || !node.editable || node.start<0 || node.end>candidate.size())
               throw std::runtime_error("Select an editable Propagate command in this script.");
            propagation=PropagationGroupsDialog::appendGroup(candidate.mid(node.start,node.end-node.start),propagator,name);
            candidate.replace(node.start,node.end-node.start,propagation);
         }
      }
      const auto error=applyModelScript(fragment+candidate,[propagation] {
         if (propagation.isEmpty()) return QString();
         const auto statements=scriptStatements(propagation);
         return configuredPropagationError(statements.first().code);
      });
      if (!error.isEmpty() && created) QFile::remove(path);
      return error;
   } catch (const std::exception &error) {
      if (created) QFile::remove(path);
      return QString::fromUtf8(error.what());
   }
}

bool MainWindow::showImportSatellite()
{
   if (!ready || running || !modelValid || editor->toPlainText()!=builtScript) {
      statusBar()->showMessage("Build the current script before importing a satellite"); return false;
   }
   const auto snapshot=builtScript;
   QStringList frames,bodies,numericalPropagators;
   for (const auto &name:Moderator::Instance()->GetListOfObjects(Gmat::COORDINATE_SYSTEM)) frames.append(QString::fromStdString(name));
   for (const auto &name:Moderator::Instance()->GetListOfObjects(Gmat::CELESTIAL_BODY)) bodies.append(QString::fromStdString(name));
   for (const auto &name:Moderator::Instance()->GetListOfObjects(Gmat::PROP_SETUP)) {
      auto *setup=dynamic_cast<PropSetup *>(Moderator::Instance()->GetConfiguredObject(name));
      if (setup && setup->GetPropagator() && setup->GetPropagator()->UsesODEModel()) numericalPropagators.append(QString::fromStdString(name));
   }
   QMap<int,QString> commands;
   for (int i=0;i<missionState.nodes.size();++i) {
      const auto &node=missionState.nodes[i];
      const auto statements=scriptStatements(node.statement);
      if (node.type=="Propagate" && node.editable && statements.size()==1 && PropagationGroupsDialog::supports(statements.first().code))
         commands.insert(i,node.statement.simplified());
   }
   SatelliteImportDialog dialog(frames,bodies,[this,snapshot,&dialog](const SatelliteImportData &data,const QString &name) {
      return importSatellite(data,name,snapshot,{},dialog.propagationCommand(),dialog.statePropagator());
   },this);
   const int selected=mission->currentItem() ? mission->currentItem()->data(0,Qt::UserRole).toInt() : -1;
   dialog.configurePropagation(commands,numericalPropagators,selected);
   dialog.setWindowFlag(Qt::WindowMaximizeButtonHint,true);
   dialog.setWindowState(Qt::WindowMaximized);
   if (dialog.exec()!=QDialog::Accepted) return false;
   const auto imported=resources->findItems(dialog.spacecraftName(),Qt::MatchExactly|Qt::MatchRecursive);
   if (imported.size()==1) {
      resources->setCurrentItem(imported.first()); resources->scrollToItem(imported.first());
   }
   return true;
}

QString MainWindow::createResourceUnderBody(const QString &type,const QString &name,const QString &expectedScript,int rows,int columns,const std::optional<QString> &initialValue,const QString &functionPath,const QString &spacecraft,const QMap<QString,QString> &settings,ResourceCreationPolicy policy,const QString &centralBody)
{
   if (!ready || running || !modelValid || expectedScript!=builtScript || editor->toPlainText()!=builtScript)
      return "Build the current script before creating a resource.";
   for (auto *child:workspace->subWindowList())
      if (auto *panel=dynamic_cast<EditablePanel *>(child->widget());panel && panel->hasUnappliedInput())
         return "Apply or discard the open panel changes before creating a resource.";
   static const QRegularExpression identifier("^[A-Za-z][A-Za-z0-9_]*$");
   if (!identifier.match(name).hasMatch()) return "Use a name starting with a letter, followed by letters, digits or underscores.";
   if (resourceNameMatchesFolder(resources,name)) return "Choose a name that is not a Resource Tree folder name.";
   if (!creatableResourceTypes().contains(type)) return "Select an available resource type.";
   if (Moderator::Instance()->GetConfiguredObject(name.toStdString())) return "That resource name is already in use.";
   const auto commands=Moderator::Instance()->GetListOfFactoryItems(Gmat::COMMAND);
   if (std::find(commands.begin(),commands.end(),name.toStdString())!=commands.end() || name=="GMAT" || name=="function") return "Choose a name that is not a mission command or reserved keyword.";
   if (type=="Array" && (rows<1 || columns<1 || rows>1000 || columns>1000))
      return "Choose array dimensions from 1 to 1000.";
   const auto dimensions=type=="Array" ? QString("[%1,%2]").arg(rows).arg(columns) : QString();
   QString initializer,forceModelDeclaration;
   auto changes=settings;
   if (type=="OrbitView") {
      const auto camera=defaultOrbitViewCameraSettings();
      changes=camera;
      changes.insert(settings);
      for (auto it=camera.cbegin();it!=camera.cend();++it)
         initializer+="GMAT "+name+"."+it.key()+" = "+changes.value(it.key())+";\n";
   }
   if (!centralBody.isEmpty()) {
      auto *parent=Moderator::Instance()->GetConfiguredObject(centralBody.toStdString());
      if (!QStringList{"Planet","Moon","Comet","Asteroid"}.contains(type) || !parent ||
          !parent->IsOfType("CelestialBody") || !identifier.match(centralBody).hasMatch() || centralBody==name)
         return "Select an existing central body for this new celestial body.";
      initializer="GMAT "+name+".CentralBody = "+centralBody+";\n";
   }
   // Untouched creation forms omit original values. Region has no valid empty
   // geometry; retain its input mode so the pending helper validates it before
   // the generic empty-change fast paths can register a blank resource.
   if (type=="PlanetographicRegion" && changes.isEmpty()) changes.insert("@RegionSource","Vertices");
   if (type=="CustomFOV" && !changes.contains("@CustomFovSource"))
      changes.insert("@CustomFovSource",changes.value("FOVFileName").trimmed().isEmpty() ? "Vertices" : "File");
   if (type=="PropSetup") {
      try {
         const auto selectedType=settings.value("Type","RungeKutta89");
         const auto selectedModel=settings.value("FM").trimmed();
         const bool unregisteredImplicit=(selectedModel=="InternalODEModel" || selectedModel=="InternalForceModel") &&
            !Moderator::Instance()->GetConfiguredObject(selectedModel.toStdString());
         if (propagatorUsesForceModel(selectedType) && (selectedModel.isEmpty() || unregisteredImplicit)) {
            const auto forceModel=defaultPropagatorForceModelName(name);
            // Only newly created GUI propagators get a local default model.
            // Imported implicit models and explicit existing selections retain
            // their original sharing and source semantics.
            forceModelDeclaration="Create ForceModel "+forceModel+";\n";
            initializer="GMAT "+name+".FM = "+forceModel+";\n";
            changes.remove("FM"); // The source transaction creates this model.
         }
      } catch (BaseException &error) { return QString::fromStdString(error.GetFullMessage()); }
      catch (const std::exception &error) { return QString::fromUtf8(error.what()); }
   }
   if (type=="EphemerisFile") {
      auto selected=settings.value("Spacecraft",spacecraft);
      if (selected.isEmpty()) {
         const auto configured=Moderator::Instance()->GetListOfObjects(Gmat::SPACECRAFT);
         if (configured.empty()) return "Create a Spacecraft before adding an EphemerisFile.";
         selected=QString::fromStdString(configured.front());
      }
      auto *object=Moderator::Instance()->GetConfiguredObject(selected.toStdString());
      if (!object || !object->IsOfType(Gmat::SPACECRAFT)) return "Select a configured Spacecraft for the EphemerisFile.";
      initializer="GMAT "+name+".Spacecraft = "+selected+";\n";
   }
   const auto locatorTypes=Moderator::Instance()->GetListOfFactoryItems(Gmat::EVENT_LOCATOR);
   if (std::find(locatorTypes.begin(),locatorTypes.end(),type.toStdString())!=locatorTypes.end()) {
      try {
         const auto draft=resourceDraft(type,name);
         const bool contact=draft->IsOfType("ContactLocator");
         const QString field=contact ? "Target" : "Spacecraft";
         const auto selected=settings.value(field,QString::fromStdString(draft->GetStringParameter(field.toStdString()))).trimmed();
         // Interactive New supports constructing a mission incrementally.
         // An absent default may remain unset, but an explicit cleared or
         // invalid selection must still be rejected atomically.
         const bool incomplete=policy==ResourceCreationPolicy::AllowIncomplete && selected.isEmpty() && !settings.contains(field);
         if (!incomplete) {
            if (selected.isEmpty()) return contact ? "Create a Spacecraft or select a configured PlanetographicRegion before adding a ContactLocator." : "Create a Spacecraft before adding an event locator.";
            auto *target=Moderator::Instance()->GetConfiguredObject(selected.toStdString());
            if (!target || (!target->IsOfType(Gmat::SPACECRAFT) && !(contact && target->IsOfType(Gmat::REGION))))
               return contact ? "Select a configured Spacecraft or PlanetographicRegion for the ContactLocator." : "Select a configured Spacecraft for the event locator.";
            // Persist a displayed default so Save/reopen retains it.
            initializer="GMAT "+name+"."+field+" = "+selected+";\n";
         }
      } catch (BaseException &error) { return QString::fromStdString(error.GetFullMessage()); }
      catch (const std::exception &error) { return QString::fromUtf8(error.what()); }
   }
   if (type=="GmatFunction") {
      if (functionPath.trimmed().isEmpty()) return "Choose a function file, or use New file to create one before adding this function.";
      const QFileInfo file(functionPath);
      if (!file.isFile() || !file.isReadable()) return "Choose a readable GMAT function file.";
      auto path=file.absoluteFilePath(); path.replace("'","''");
      initializer="GMAT "+name+".FunctionPath = '"+path+"';\n";
   }
   if (initialValue) {
      try { initializer="GMAT "+name+" = "+userParameterLiteral(type,*initialValue)+";\n"; }
      catch (const std::exception &error) { return QString::fromUtf8(error.what()); }
   }
   const auto source=forceModelDeclaration+"Create "+type+" "+name+dimensions+";\n"+initializer+builtScript;
   if ((!changes.isEmpty() || type=="PlanetographicRegion") && type!="Variable" && type!="String" && type!="GmatFunction") {
      try {
         auto draft=resourceDraft(type,name);
         if (!centralBody.isEmpty()) {
            auto *body=dynamic_cast<CelestialBody *>(draft.get());
            if (!body) throw std::runtime_error("Choose a celestial-body type for this parent.");
            body->SetCentralBody(centralBody.toStdString());
            body->SetRefObject(Moderator::Instance()->GetConfiguredObject(centralBody.toStdString()),Gmat::CELESTIAL_BODY,centralBody.toStdString());
         }
         return applyResourceSettings(*draft,changes,source);
      }
      catch (BaseException &error) { return QString::fromStdString(error.GetFullMessage()); }
      catch (const std::exception &error) { return QString::fromUtf8(error.what()); }
   }
   return applyModelScript(source,initialValue ? std::function<QString()>([name,type,value=*initialValue] { return userParameterValueError(name,type,value); }) : std::function<QString()>());
}

QString MainWindow::cloneResource(const QString &original,const QString &requestedName,const QString &expectedScript,const QMap<QString,QString> &settings)
{
   return cloneResource(original,requestedName,expectedScript,settings,ResourceClonePolicy::Native);
}

QString MainWindow::cloneResource(const QString &original,const QString &requestedName,const QString &expectedScript,const QMap<QString,QString> &settings,ResourceClonePolicy policy)
{
   return cloneResource(original,requestedName,expectedScript,settings,policy,ResourceCloneSourcePolicy::PreserveIncludes);
}

QString MainWindow::cloneResource(const QString &original,const QString &requestedName,const QString &expectedScript,const QMap<QString,QString> &settings,ResourceClonePolicy policy,ResourceCloneSourcePolicy sourcePolicy)
{
   if (!ready || running || !modelValid || expectedScript!=builtScript || editor->toPlainText()!=builtScript)
      return "Build the current script before cloning a resource.";
   for (auto *child:workspace->subWindowList())
      if (auto *panel=dynamic_cast<EditablePanel *>(child->widget());panel && panel->hasUnappliedInput())
         return "Apply or discard the open panel changes before cloning a resource.";
   auto *moderator=Moderator::Instance(); auto *object=moderator->GetConfiguredObject(original.toStdString());
   if (!object) return "Select a configured resource to clone.";
   if (!resourceCanBeCloned(object,policy)) return "Built-in resources, default celestial bodies and propagators cannot be cloned from this panel.";
   const auto name=requestedName.trimmed().isEmpty() ? QString::fromStdString(moderator->GetNewName(original.toStdString(),2)) : requestedName.trimmed();
   if (!QRegularExpression("^[A-Za-z][A-Za-z0-9_]*$").match(name).hasMatch()) return "Use a name starting with a letter, followed by letters, digits or underscores.";
   if (resourceNameMatchesFolder(resources,name)) return "Choose a name that is not a Resource Tree folder name.";
   if (moderator->GetConfiguredObject(name.toStdString())) return "That resource name is already in use.";
   const auto commands=moderator->GetListOfFactoryItems(Gmat::COMMAND);
   if (name=="GMAT" || name=="function" || std::find(commands.begin(),commands.end(),name.toStdString())!=commands.end()) return "Choose a name that is not a mission command or reserved keyword.";
   try {
      if (object->IsOfType("Formation")) {
         bool shared=formationAllowsSharedMembers(*object);
         if (settings.contains("AllowSharedMembers")) {
            const auto value=settings.value("AllowSharedMembers").trimmed().toLower();
            if (value!="true" && value!="false") return "AllowSharedMembers must be true or false.";
            shared=value=="true";
         }
         QStringList members;
         if (settings.contains("Add")) members=splitResourceReferences(settings.value("Add"));
         else for (const auto &member:object->GetStringArrayParameter("Add")) members.append(QString::fromStdString(member));
         // Match native pairwise consent while the copy is still a draft.
         for (const auto &existingName:moderator->GetListOfObjects(Gmat::FORMATION)) {
            auto *existing=moderator->GetConfiguredObject(existingName); if (!existing) continue;
            if (shared && formationAllowsSharedMembers(*existing)) continue;
            const auto &used=existing->GetStringArrayParameter("Add");
            for (const auto &member:members) if (std::find(used.begin(),used.end(),member.toStdString())!=used.end())
               return "Member "+member+" already belongs to formation "+QString::fromStdString(existingName)+". Choose disjoint members, or enable AllowSharedMembers on both formations.";
         }
      }
      QString firstCommand; for (const auto &node:missionState.nodes) if (node.type!="BeginMissionSequence") { firstCommand=node.statement; break; }
      const auto candidate=cloneResourceSource(expectedScript,*object,name,firstCommand,cloneConfigurationDefaults(*object),policy,sourcePolicy==ResourceCloneSourcePolicy::CopyIncludedStatements);
      auto draft=resourceCloneDraft(*object,name,policy);
      auto changes=settings;
      // Scalar forms submit Value even unchanged. Keep the original initializer's
      // source spelling when cloning without an edit, just like ordinary fields.
      if (changes.contains("Value") && (object->GetTypeName()=="Variable" || object->GetTypeName()=="String")) {
         const auto value=object->GetTypeName()=="Variable" ? QString::number(object->GetRealParameter("Value"),'g',17) : QString::fromStdString(object->GetStringParameter("Expression"));
         if (changes.value("Value")==value) changes.remove("Value");
      }
      return changes.isEmpty() ? applyModelScript(candidate) : applyResourceSettings(*draft,changes,candidate);
   } catch (BaseException &error) { return QString::fromStdString(error.GetFullMessage()); }
   catch (const std::exception &error) { return QString::fromUtf8(error.what()); }
}

void MainWindow::showCloneResource(const QString &original,ResourceClonePolicy policy)
{
   if (!ready || running || !modelValid || editor->toPlainText()!=builtScript) { statusBar()->showMessage("Build the current script before cloning a resource"); return; }
   auto *object=Moderator::Instance()->GetConfiguredObject(original.toStdString());
   if (!resourceCanBeCloned(object,policy)) { statusBar()->showMessage("Select a resource that can be cloned"); return; }
   for (auto *child:workspace->subWindowList()) if (auto *panel=dynamic_cast<EditablePanel *>(child->widget());panel && panel->hasUnappliedInput()) {
      statusBar()->showMessage("Apply or discard the open panel changes before cloning a resource"); return;
   }
   const auto snapshot=builtScript;
   try {
      const auto suggested=QString::fromStdString(Moderator::Instance()->GetNewName(original.toStdString(),2));
      QString firstCommand; for (const auto &node:missionState.nodes) if (node.type!="BeginMissionSequence") { firstCommand=node.statement; break; }
      QString preview; bool needsSourceCopy=false;
      try { preview=cloneResourceSource(snapshot,*object,suggested,firstCommand,cloneConfigurationDefaults(*object),policy); }
      catch (const CloneIncludeExpansionRequired &) {
         preview=cloneResourceSource(snapshot,*object,suggested,firstCommand,cloneConfigurationDefaults(*object),policy,true);
         needsSourceCopy=true;
      }
      auto draft=resourceCloneDraft(*object,suggested,policy);
      const bool bodyCopy=dynamic_cast<CelestialBody *>(object)!=nullptr;
      QDialog dialog(this); dialog.setObjectName("cloneResourceDialog"); dialog.setWindowTitle((bodyCopy ? "Copy " : "Clone ")+original);
      const auto helpTopic=QString::fromStdString(object->GetTypeName()); dialog.setProperty("helpTopic",helpTopic);
      auto *layout=new QVBoxLayout(&dialog); auto *form=new QFormLayout; layout->addLayout(form);
      form->addRow("Source",new QLabel(original+" — "+QString::fromStdString(object->GetTypeName()),&dialog));
      if (auto *body=dynamic_cast<CelestialBody *>(draft.get());body && body->UsesDefaultBodyModel())
         form->addRow("Physical model",new QLabel(QString::fromStdString(body->GetPhysicalBodyName()),&dialog));
      auto *name=new QLineEdit(&dialog); name->setObjectName("resourceName"); name->setPlaceholderText(suggested);
      name->setToolTip("Leave blank to use the suggested available name."); form->addRow("Name (optional)",name);
      QCheckBox *copyIncludes=nullptr;
      if (needsSourceCopy) {
         copyIncludes=new QCheckBox("Copy included statements into this script",&dialog);
         copyIncludes->setObjectName("cloneCopyIncludes"); layout->addWidget(copyIncludes);
         auto *notice=new QLabel("This clone needs the included statements from the last successful Build in their existing order. The files stay unchanged. This script will use the copied statements, so later edits to those files will no longer update it. Undo restores the include lines.",&dialog);
         notice->setObjectName("cloneIncludeNotice"); notice->setWordWrap(true); layout->addWidget(notice);
      }
      auto *status=new QLabel(bodyCopy ? "Configure the copy here. Copy commits its name and settings together." : "Configure the copy here. Clone commits its name and settings together.",&dialog); status->setObjectName("resourceCloneStatus"); status->setWordWrap(true);
      auto *panel=new ResourceEditor(*draft,[&](const QMap<QString,QString> &changes) {
         if (copyIncludes && !copyIncludes->isChecked()) return QString("Choose whether to copy the included statements before cloning.");
         if (name->text().trimmed().isEmpty()) name->setText(QString::fromStdString(Moderator::Instance()->GetNewName(original.toStdString(),2)));
         return cloneResource(original,name->text().trimmed(),snapshot,changes,policy,copyIncludes?ResourceCloneSourcePolicy::CopyIncludedStatements:ResourceCloneSourcePolicy::PreserveIncludes);
      },&dialog,preview,true,true);
      panel->onStatus=[status](const QString &message) { status->setText(message); };
      panel->onApplied=[&] { dialog.accept(); };
      panel->findChild<QDialogButtonBox *>("resourceButtons")->hide();
      if (auto *message=panel->findChild<QLabel *>("resourceStatus")) message->hide();
      contextHelp->attach(panel,QString::fromStdString(object->GetTypeName()));
      layout->addWidget(panel,1); layout->addWidget(status);
      auto *buttons=new QDialogButtonBox(QDialogButtonBox::Ok|QDialogButtonBox::Cancel|QDialogButtonBox::Help,&dialog); buttons->setObjectName("resourceCloneButtons"); buttons->button(QDialogButtonBox::Ok)->setText(bodyCopy ? "Copy" : "Clone"); layout->addWidget(buttons);
      if (copyIncludes) {
         buttons->button(QDialogButtonBox::Ok)->setEnabled(false);
         connect(copyIncludes,&QCheckBox::toggled,buttons->button(QDialogButtonBox::Ok),&QPushButton::setEnabled);
      }
      auto *help=buttons->button(QDialogButtonBox::Help); help->setObjectName("resourceCloneHelp"); help->setToolTip("Help for this resource (F1)");
      connect(buttons,&QDialogButtonBox::helpRequested,&dialog,[this,helpTopic] { contextHelp->show(helpTopic); });
      connect(buttons,&QDialogButtonBox::accepted,panel,&ResourceEditor::requestApply);
      connect(buttons,&QDialogButtonBox::rejected,&dialog,&QDialog::reject);
      dialog.resize(850,(object->GetTypeName()=="Variable" || object->GetTypeName()=="String") ? 330 : 740); name->setFocus();
      if (dialog.exec()==QDialog::Accepted) {
         refreshAppliedResourcePanels();
         auto *navigation=findChild<QDockWidget *>("navigation"); navigation->show(); navigation->findChild<QTabWidget *>()->setCurrentWidget(resources);
         const auto items=resources->findItems(name->text().trimmed(),Qt::MatchExactly|Qt::MatchRecursive);
         if (items.size()==1) { resources->setCurrentItem(items.first()); resources->scrollToItem(items.first()); resources->itemDoubleClicked(items.first(),0); }
      }
   } catch (BaseException &error) { statusBar()->showMessage(QString::fromStdString(error.GetFullMessage())); }
   catch (const std::exception &error) { statusBar()->showMessage(QString::fromUtf8(error.what())); }
}

QString MainWindow::renameResource(const QString &original,const QString &requestedName,const QString &expectedScript)
{
   if (!ready || running || !modelValid || expectedScript!=builtScript || editor->toPlainText()!=builtScript)
      return "Build the current script before renaming a resource.";
   for (auto *child:workspace->subWindowList())
      if (auto *panel=dynamic_cast<EditablePanel *>(child->widget());panel && panel->hasUnappliedInput())
         return "Apply or discard the open panel changes before renaming a resource.";
   auto *moderator=Moderator::Instance(); auto *object=moderator->GetConfiguredObject(original.toStdString());
   if (!resourceCanBeRenamed(object)) return "Select a configured resource; built-in resources and default celestial bodies cannot be renamed.";
   const auto name=requestedName.trimmed();
   if (!QRegularExpression("^[A-Za-z][A-Za-z0-9_]*$").match(name).hasMatch()) return "Use a name starting with a letter, followed by letters, digits or underscores.";
   if (name==original) return {};
   if (resourceNameMatchesFolder(resources,name)) return "Choose a name that is not a Resource Tree folder name.";
   if (moderator->GetConfiguredObject(name.toStdString())) return "That resource name is already in use.";
   const auto commands=moderator->GetListOfFactoryItems(Gmat::COMMAND);
   if (name=="GMAT" || name=="function" || std::find(commands.begin(),commands.end(),name.toStdString())!=commands.end()) return "Choose a name that is not a mission command or reserved keyword.";
   try {
      QString relatedOld,relatedNew;
      if (object->IsOfType("PropSetup") && object->GetStringParameter("FM")==original.toStdString()+"_ForceModel" &&
          moderator->GetConfiguredObject((original+"_ForceModel").toStdString()) && !moderator->GetConfiguredObject((name+"_ForceModel").toStdString())) {
         relatedOld=original+"_ForceModel"; relatedNew=name+"_ForceModel";
      }
      const auto candidate=renameResourceSource(expectedScript,*object,name);
      const auto error=applyModelScript(candidate,[original,name] {
         auto *engine=Moderator::Instance();
         return engine->GetConfiguredObject(original.toStdString()) || !engine->GetConfiguredObject(name.toStdString()) ? QString("Rename did not replace the configured resource; the original mission was restored.") : QString();
      },original);
      if (!error.isEmpty()) return error;
      for (auto *child:workspace->subWindowList()) {
         const auto previous=child->property("resourceName").toString();
         const auto current=previous==original ? name : (!relatedOld.isEmpty() && previous==relatedOld ? relatedNew : previous);
         if (current!=previous) { child->setProperty("resourceName",current); child->setWindowTitle(current); }
      }
      refreshAppliedResourcePanels();
      statusBar()->showMessage("Resource renamed — Undo restores the original name; save to keep changes"); return {};
   } catch (BaseException &error) { return QString::fromStdString(error.GetFullMessage()); }
   catch (const std::exception &error) { return QString::fromUtf8(error.what()); }
}
void MainWindow::showRenameResource(const QString &original)
{
   if (!ready || running || !modelValid || editor->toPlainText()!=builtScript) { statusBar()->showMessage("Build the current script before renaming a resource"); return; }
   if (!resourceCanBeRenamed(Moderator::Instance()->GetConfiguredObject(original.toStdString()))) { statusBar()->showMessage("Select a resource that can be renamed"); return; }
   for (auto *child:workspace->subWindowList()) if (auto *panel=dynamic_cast<EditablePanel *>(child->widget());panel && panel->hasUnappliedInput()) {
      statusBar()->showMessage("Apply or discard the open panel changes before renaming a resource"); return;
   }
   const auto snapshot=builtScript;
   QDialog dialog(this); dialog.setObjectName("renameResourceDialog"); dialog.setWindowTitle("Rename "+original);
   auto *layout=new QVBoxLayout(&dialog); auto *form=new QFormLayout; layout->addLayout(form);
   auto *name=new QLineEdit(original,&dialog); name->setObjectName("resourceName"); form->addRow("New name",name);
   auto *status=new QLabel("Rename updates this mission’s resource and command references together.",&dialog); status->setObjectName("resourceRenameStatus"); status->setWordWrap(true); layout->addWidget(status);
   auto *buttons=new QDialogButtonBox(QDialogButtonBox::Ok|QDialogButtonBox::Cancel,&dialog); buttons->setObjectName("resourceRenameButtons"); buttons->button(QDialogButtonBox::Ok)->setText("Rename"); layout->addWidget(buttons);
   connect(buttons,&QDialogButtonBox::rejected,&dialog,&QDialog::reject);
   connect(buttons,&QDialogButtonBox::accepted,&dialog,[&] { const auto error=renameResource(original,name->text(),snapshot); if (error.isEmpty()) dialog.accept(); else status->setText(error); });
   name->selectAll(); name->setFocus(); dialog.resize(520,180);
   if (dialog.exec()==QDialog::Accepted) {
      const auto items=resources->findItems(name->text().trimmed(),Qt::MatchExactly|Qt::MatchRecursive);
      if (items.size()==1) { resources->setCurrentItem(items.first()); resources->scrollToItem(items.first()); }
   }
}

void MainWindow::showPathSettings()
{
   openPathSettings(false);
}

void MainWindow::openPathSettings(bool outputTab)
{
   if (!ready || running) { statusBar()->showMessage("Stop the mission before changing paths"); return; }
   for (auto *child:workspace->subWindowList()) if (auto *panel=dynamic_cast<EditablePanel *>(child->widget()))
      if (panel->hasUnappliedInput()) { statusBar()->showMessage("Apply or discard panel changes before changing paths"); return; }
   try {
      PathSettingsDialog dialog(capturePathSettings(startupFile),*receiver,[this](const PathSettings &settings) {
         if (running) return QString("Stop the mission before changing paths.");
         const auto error=applyPathSettings(settings,*receiver); if (!error.isEmpty()) return error;
         startupFile=settings.startupFile;
         ++modelGeneration; summaryAvailable=false; modelValid=false;
         for (auto *child:workspace->subWindowList()) if (dynamic_cast<EditablePanel *>(child->widget())) child->close();
         plots->clear(true); resources->clear(); mission->clear(); missionState={};
         reportFiles.clear(); ephemerisFiles.clear(); refreshOutput();
         updateModelStatus();
         statusBar()->showMessage("Paths changed — rebuild the mission");
         return QString();
      },scriptPath,this);
      if (outputTab) {
         auto *tabs=dialog.findChild<QTabWidget *>("pathTabs");
         tabs->setCurrentWidget(dialog.findChild<QWidget *>("pathOutputTab"));
      }
      dialog.exec();
   } catch (BaseException &error) { messages->appendPlainText(QString::fromStdString(error.GetFullMessage())); }
   catch (const std::exception &error) { messages->appendPlainText(QString::fromUtf8(error.what())); }
}

void MainWindow::showCreateResource(const QString &initialType,const QString &centralBody)
{
   if (!ready || running || !modelValid || editor->toPlainText()!=builtScript) {
      statusBar()->showMessage("Build the current script before creating a resource"); return;
   }
   const QString snapshot=builtScript;
   QDialog dialog(this); dialog.setWindowTitle(initialType.isEmpty() ? "New resource" : "New "+initialType); dialog.setObjectName("newResourceDialog");
   auto *outer=new QVBoxLayout(&dialog); auto *layout=new QFormLayout; outer->addLayout(layout);
   auto *type=new QComboBox(&dialog); type->setObjectName("resourceType");
   const auto available=creatableResourceTypes();
   if (!initialType.isEmpty() && !available.contains(initialType)) { statusBar()->showMessage("This resource type is no longer available"); return; }
   type->addItems(initialType.isEmpty() ? available : QStringList{initialType}); type->setCurrentText(initialType.isEmpty() ? "Spacecraft" : initialType);
   type->setEnabled(initialType.isEmpty());
   dialog.setProperty("helpTopic",type->currentText());
   connect(type,&QComboBox::currentTextChanged,&dialog,[&dialog](const QString &topic) { dialog.setProperty("helpTopic",topic); });
   auto *name=new QLineEdit(&dialog); name->setObjectName("resourceName");
   const auto suggestName=[type,name] {
      name->setPlaceholderText(QString::fromStdString(Moderator::Instance()->GetNewName(type->currentText().toStdString(),1)));
   };
   const auto resolveName=[type,name] {
      if (name->text().trimmed().isEmpty())
         name->setText(QString::fromStdString(Moderator::Instance()->GetNewName(type->currentText().toStdString(),1)));
      return name->text().trimmed();
   };
   name->setToolTip("Leave blank to use the suggested available name.");
   connect(type,&QComboBox::currentTextChanged,&dialog,suggestName); suggestName();
   auto *status=new QLabel("Name and configure the resource here. Create commits all settings together.",&dialog); status->setObjectName("resourceCreationStatus"); status->setWordWrap(true);
   layout->addRow("Type",type); layout->addRow("Name (optional)",name);
   auto *rows=new QSpinBox(&dialog); rows->setObjectName("arrayRows"); rows->setRange(1,1000);
   auto *columns=new QSpinBox(&dialog); columns->setObjectName("arrayColumns"); columns->setRange(1,1000);
   layout->addRow("Rows",rows); layout->addRow("Columns",columns);
   auto *functionFiles=new QWidget(&dialog); auto *functionRow=new QHBoxLayout(functionFiles); functionRow->setContentsMargins(0,0,0,0);
   auto *functionPath=new QLineEdit(functionFiles); functionPath->setObjectName("resourceFunctionPath"); functionRow->addWidget(functionPath,1);
   auto *browseFunction=new QPushButton("Browse…",functionFiles); browseFunction->setObjectName("resourceFunctionBrowse"); functionRow->addWidget(browseFunction);
   auto *newFunction=new QPushButton("New file…",functionFiles); newFunction->setObjectName("resourceFunctionNew"); functionRow->addWidget(newFunction); layout->addRow("Function file",functionFiles);
   auto *functionNote=new QLabel("Cancel keeps any function file you already saved.",&dialog); functionNote->setWordWrap(true); layout->addRow(functionNote);
   connect(browseFunction,&QPushButton::clicked,&dialog,[&] {
      const auto path=QFileDialog::getOpenFileName(&dialog,"Choose GMAT function",functionPath->text(),"GMAT functions (*.gmf);;All files (*)");
      if (!path.isEmpty()) functionPath->setText(path);
   });
   connect(newFunction,&QPushButton::clicked,&dialog,[&] {
      const auto functionName=resolveName();
      if (!QRegularExpression("^[A-Za-z][A-Za-z0-9_]*$").match(functionName).hasMatch()) { status->setText("Enter a valid function name before creating its file."); name->setFocus(); return; }
      QString path;
      {
         QFileDialog chooser(&dialog,"New GMAT function file",functionName+".gmf","GMAT functions (*.gmf);;All files (*)");
         chooser.setObjectName("newFunctionFileDialog"); chooser.setAcceptMode(QFileDialog::AcceptSave); chooser.setDefaultSuffix("gmf");
         if (chooser.exec()!=QDialog::Accepted || chooser.selectedFiles().isEmpty()) return;
         path=chooser.selectedFiles().first();
      } // Stop the chooser's filesystem/MIME work before editing the function.
      if (QFileInfo::exists(path)) { status->setText("That file already exists. Use Browse or choose a new name."); return; }
      QString source;
      try { source=functionFileTemplate(path); } catch (const std::exception &error) { status->setText(QString::fromUtf8(error.what())); return; }
      FunctionFileDialog function(path,&dialog,source);
      if (function.exec()==QDialog::Accepted) functionPath->setText(function.savedPath());
   });
   auto *host=new QWidget(&dialog); auto *hostLayout=new QVBoxLayout(host); hostLayout->setContentsMargins(0,0,0,0); outer->addWidget(host,1);
   auto panels=std::make_shared<QMap<QString,ResourceEditor *>>();
   auto drafts=std::make_shared<QMap<QString,std::shared_ptr<GmatBase>>>();
   auto active=std::make_shared<ResourceEditor *>(nullptr);
   const auto buildForm=[&,panels,drafts,active] {
      if (*active) (*active)->hide(); *active=nullptr;
      const auto selected=type->currentText();
      if (selected=="GmatFunction") return;
      if (!panels->contains(selected)) try {
         const auto draftName=name->text().trimmed().isEmpty() ? QString::fromStdString(Moderator::Instance()->GetNewName(selected.toStdString(),1)) : name->text().trimmed();
         auto draft=qtResourcePreviewShared(resourceDraft(selected,draftName)); (*drafts)[selected]=draft;
         if (!centralBody.isEmpty()) {
            auto *body=dynamic_cast<CelestialBody *>(draft.get());
            if (!body) throw std::runtime_error("Choose a celestial-body type for this parent.");
            body->SetCentralBody(centralBody.toStdString());
            body->SetRefObject(Moderator::Instance()->GetConfiguredObject(centralBody.toStdString()),Gmat::CELESTIAL_BODY,centralBody.toStdString());
         }
         auto *panel=new ResourceEditor(*draft,[&,selected](const QMap<QString,QString> &settings) {
            const auto error=createResourceUnderBody(selected,resolveName(),snapshot,rows->value(),columns->value(),
               (selected=="Variable" || selected=="String") ? std::optional<QString>(settings.value("Value")) : std::nullopt,{},settings.value("Spacecraft"),settings,ResourceCreationPolicy::AllowIncomplete,centralBody);
            return error;
         },host,{},false,true);
         if (!centralBody.isEmpty()) if (auto *table=panel->findChild<QTableWidget *>("resourceProperties"))
            for (int row=0;row<table->rowCount();++row) if (table->item(row,0)->text()=="CentralBody")
               table->item(row,1)->setFlags(table->item(row,1)->flags() & ~Qt::ItemIsEditable);
         panel->setProperty("helpTopic",selected);
         if (draft->IsOfType("EventLocator")) {
            const auto field=draft->IsOfType("ContactLocator") ? "Target" : "Spacecraft";
            if (draft->GetStringParameter(field).empty()) {
               auto *note=new QLabel("Choose a target before running event searches. You can create the locator now and configure its target later.",panel);
               note->setWordWrap(true); panel->layout()->addWidget(note);
            }
         }
         if (selected=="EphemerisFile" || selected=="ReportFile") {
            auto *filename=panel->findChild<QLineEdit *>(selected=="EphemerisFile" ? "ephemeris_Filename" : "resource_Filename");
            if (filename) {
               auto previous=std::make_shared<QString>(draftName);
               connect(name,&QLineEdit::textChanged,panel,[name,filename,selected,previous] {
                  const auto next=name->text().trimmed().isEmpty() ? QString::fromStdString(Moderator::Instance()->GetNewName(selected.toStdString(),1)) : name->text().trimmed();
                  if (filename->text().startsWith(*previous+".")) filename->setText(next+filename->text().mid(previous->size()));
                  *previous=next;
               });
            }
         }
         if (selected=="Array") {
            panel->onArrayDimensions=[rows,columns](int rowCount,int columnCount) {
               const QSignalBlocker rowBlock(rows),columnBlock(columns);
               rows->setValue(rowCount); columns->setValue(columnCount);
            };
            panel->resizeArray(rows->value(),columns->value());
         }
         panel->onStatus=[status](const QString &message) {
            QStringList lines;
            for (const auto &line:message.split('\n',Qt::SkipEmptyParts)) if (!lines.contains(line.trimmed())) lines.append(line.trimmed());
            status->setText(lines.join(' ')); status->setToolTip(message);
         };
         if (auto *message=panel->findChild<QLabel *>("resourceStatus")) message->hide();
         panel->onApplied=[&] { dialog.accept(); };
         panel->findChild<QDialogButtonBox *>("resourceButtons")->hide();
         (*panels)[selected]=panel; hostLayout->addWidget(panel);
      } catch (BaseException &error) { status->setText(QString::fromStdString(error.GetFullMessage())); return; }
      catch (const std::exception &error) { status->setText(QString::fromUtf8(error.what())); return; }
      *active=panels->value(selected); (*active)->show();
   };
   const auto dimensions=[=] {
      const bool array=type->currentText()=="Array";
      layout->setRowVisible(rows,array); layout->setRowVisible(columns,array);
      const bool function=type->currentText()=="GmatFunction";
      layout->setRowVisible(functionFiles,function); layout->setRowVisible(functionNote,function);
   };
   connect(type,&QComboBox::currentTextChanged,&dialog,dimensions);
   connect(type,&QComboBox::currentTextChanged,&dialog,[&] { buildForm(); }); dimensions(); buildForm();
   const auto resizeArray=[active,type,rows,columns] { if (*active && type->currentText()=="Array") (*active)->resizeArray(rows->value(),columns->value()); };
   connect(rows,&QSpinBox::valueChanged,&dialog,resizeArray); connect(columns,&QSpinBox::valueChanged,&dialog,resizeArray);
   outer->addWidget(status);
   auto *buttons=new QDialogButtonBox(QDialogButtonBox::Ok|QDialogButtonBox::Cancel|QDialogButtonBox::Help,&dialog);
   auto *import=buttons->addButton("Import from catalog or file…",QDialogButtonBox::ActionRole);
   import->setObjectName("newSpacecraftImport");
   import->setVisible(type->currentText()=="Spacecraft");
   connect(type,&QComboBox::currentTextChanged,import,[import](const QString &value) { import->setVisible(value=="Spacecraft"); });
   connect(import,&QPushButton::clicked,&dialog,[&] {
      if (showImportSatellite()) dialog.reject();
   });
   auto *help=buttons->button(QDialogButtonBox::Help); help->setObjectName("resourceCreationHelp"); help->setToolTip("Help for the selected resource (F1)");
   connect(buttons,&QDialogButtonBox::helpRequested,&dialog,[this,type] { contextHelp->show(type->currentText()); });
   buttons->setObjectName("resourceCreationButtons"); buttons->button(QDialogButtonBox::Ok)->setText("Create"); outer->addWidget(buttons);
   connect(buttons,&QDialogButtonBox::rejected,&dialog,&QDialog::reject);
   connect(buttons,&QDialogButtonBox::accepted,&dialog,[&] {
      if (type->currentText()=="GmatFunction") {
         const auto error=createResource(type->currentText(),resolveName(),snapshot,1,1,std::nullopt,functionPath->text());
         if (error.isEmpty()) dialog.accept(); else status->setText(error);
      } else if (*active) (*active)->requestApply();
   });
   dialog.resize(850,740); name->setFocus();
   dialog.setWindowFlag(Qt::WindowMaximizeButtonHint,true);
   dialog.setWindowState(Qt::WindowMaximized);
   if (dialog.exec()==QDialog::Accepted) {
      auto *navigation=findChild<QDockWidget *>("navigation");
      navigation->show(); navigation->findChild<QTabWidget *>()->setCurrentWidget(resources);
      const auto items=resources->findItems(name->text().trimmed(),Qt::MatchExactly|Qt::MatchRecursive);
      if (items.size()==1) { resources->setCurrentItem(items.first()); resources->scrollToItem(items.first()); resources->itemDoubleClicked(items.first(),0); }
   }
}

QString MainWindow::deleteUserDefinedBody(const QString &name,const QString &expectedScript)
{
   if (!ready || running || !modelValid || expectedScript!=builtScript || editor->toPlainText()!=builtScript)
      return "Build the current script before deleting a body.";
   for (auto *child:workspace->subWindowList())
      if (auto *panel=dynamic_cast<EditablePanel *>(child->widget());panel && panel->hasUnappliedInput())
         return "Apply or discard the open panel changes before deleting a body.";
   auto *moderator=Moderator::Instance(); auto *system=moderator->GetSolarSystemInUse();
   auto *body=system ? system->GetBody(name.toStdString()) : nullptr;
   if (!body || !body->IsUserDefined()) return "Default celestial bodies and non-body resources cannot be deleted by this operation.";
   try {
      validateResourceExternalReferences(expectedScript,name);
      const auto used=[](const std::string &owner) { return "This body is used by another resource or mission command: "+QString::fromStdString(owner)+"."; };
      const auto bodies=system->GetBodiesInUse();
      for (const auto &other:bodies) {
         auto *dependent=system->GetBody(other);
         if (dependent && dependent!=body && dependent->GetCentralBody()==name.toStdString()) return used(other);
      }
      // Keep the native ConfigManager/command checks, supplemented by typed
      // names for quoted body references that its script-text scan omits.
      auto *configuration=ConfigManager::Instance();
      if (auto *dependent=configuration->GetFirstItemUsing(Gmat::CELESTIAL_BODY,name.toStdString(),false)) return used(dependent->GetName());
      const auto configured=configuration->GetListOfAllItems();
      for (const auto &other:configured) {
         auto *dependent=configuration->GetItem(other); if (!dependent) continue;
         for (auto type:{Gmat::CELESTIAL_BODY,Gmat::SPACE_POINT}) {
            try { const auto names=dependent->GetRefObjectNameArray(type); if (std::find(names.begin(),names.end(),name.toStdString())!=names.end()) return used(other); } catch (BaseException &) { }
            try { if (dependent->GetRefObjectName(type)==name.toStdString()) return used(other); } catch (BaseException &) { }
         }
      }
      std::string commandName; GmatCommand *command=nullptr;
      if (GmatCommandUtil::FindObject(moderator->GetFirstCommand(),Gmat::CELESTIAL_BODY,name.toStdString(),commandName,&command,true)) return used(commandName);
      QString firstCommand;
      for (const auto &node:missionState.nodes) if (node.type!="BeginMissionSequence") { firstCommand=node.statement; break; }
      const auto candidate=removeQtCameraSetting(removeResourceConfiguration(expectedScript,name,firstCommand),name);
      // Never erase/delete a live SolarSystem pointer. Reinterpret the edited
      // source transactionally,using the existing reconstruction and rollback.
      const auto error=applyModelScript(candidate,[name] {
         auto *system=Moderator::Instance()->GetSolarSystemInUse();
         return system && !system->GetBody(name.toStdString()) ? QString() : QString("The body was retained;the prior mission was restored.");
      },name);
      if (!error.isEmpty()) return error;
      for (auto *child:workspace->subWindowList()) if (child->property("resourceName").toString()==name) child->close();
      refreshAppliedResourcePanels();
      statusBar()->showMessage("Body deleted — Undo restores it;save to keep changes"); return {};
   } catch (BaseException &error) { return QString::fromStdString(error.GetFullMessage()); }
   catch (const std::exception &error) { return QString::fromUtf8(error.what()); }
}

QString MainWindow::deleteResource(const QString &name,const QString &expectedScript)
{
   if (!ready || running || !modelValid || expectedScript!=builtScript || editor->toPlainText()!=builtScript)
      return "Build the current script before deleting a resource.";
   for (auto *child:workspace->subWindowList()) {
      auto *panel=dynamic_cast<EditablePanel *>(child->widget());
      if (child->property("resourceName").toString()==name && panel && panel->hasUnappliedInput())
         return "Apply or discard this resource's panel changes before deleting it.";
   }
   auto *moderator=Moderator::Instance();
   auto *object=moderator->GetConfiguredObject(name.toStdString());
   if (!object) return "This resource no longer exists.";
   // SolarSystem owns bodies rather than ConfigManager. Its GUI Delete action
   // uses deleteUserDefinedBody;never send a body through generic removal.
   if (object->IsOfType("CelestialBody") || object->IsOfType("SolarSystem"))
      return "Celestial bodies and the SolarSystem cannot be deleted by the generic resource operation.";
   if (auto *coordinate=dynamic_cast<CoordinateSystem *>(object); coordinate && coordinate->IsBuiltIn())
      return "Built-in coordinate systems cannot be deleted.";
   QString candidate;
   try {
      const auto canonical=qtConfiguredScript();
      const QRegularExpression declaration("^[ \\t]*Create[ \\t]+[A-Za-z0-9_]+[ \\t]+[^;\\n]*\\b"+
         QRegularExpression::escape(name)+"\\b[^;\\n]*;",QRegularExpression::MultilineOption);
      if (!QRegularExpression("^[A-Za-z][A-Za-z0-9_]*$").match(name).hasMatch() || !declaration.match(canonical).hasMatch())
         return "Built-in resources and generated parameters cannot be deleted here.";
      QString firstCommand;
      for (const auto &node:missionState.nodes) if (node.type!="BeginMissionSequence") { firstCommand=node.statement; break; }
      candidate=removeQtCameraSetting(removeResourceConfiguration(expectedScript,name,firstCommand),name);
      if (!moderator->RemoveObject(object->GetType(),name.toStdString(),true))
         return "This resource is used by another resource or mission command. See Message Window for details.";
   } catch (BaseException &error) {
      const auto detail=QString::fromStdString(error.GetFullMessage());
      return restoreBuiltModel() ? detail : detail+" Restoration failed; rebuild the script.";
   } catch (const std::exception &error) {
      const auto detail=QString::fromUtf8(error.what());
      return restoreBuiltModel() ? detail : detail+" Restoration failed; rebuild the script.";
   }
   const auto error=applyModelScript(candidate,{},name);
   if (error.isEmpty()) {
      for (auto *child:workspace->subWindowList()) if (child->property("resourceName").toString()==name) child->close();
      statusBar()->showMessage("Resource deleted — Undo restores it; save to keep changes");
   }
   return error;
}

