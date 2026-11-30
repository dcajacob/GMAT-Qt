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

using namespace GmatQtMainWindow;

namespace {
int nearestSolverBranch(const MissionSnapshot &snapshot,int parent)
{
   for (int at=parent;at>=0;at=snapshot.nodes[at].parent)
      if (snapshot.nodes[at].type=="Target" || snapshot.nodes[at].type=="Optimize") return at;
   return -1;
}
QString validateSolverPlacement(const MissionSnapshot &snapshot)
{
   QMap<int,bool> optimizerGoalSeen;
   QMap<int,int> objectives;
   for (const auto &node:snapshot.nodes) {
      if (node.type!="Vary" && node.type!="Achieve" && node.type!="Minimize" && node.type!="NonlinearConstraint") continue;
      const int parent=nearestSolverBranch(snapshot,node.parent);
      const auto type=parent>=0 ? snapshot.nodes[parent].type : QString();
      if ((node.type=="Vary" && type!="Target" && type!="Optimize") ||
          (node.type=="Achieve" && type!="Target") ||
          ((node.type=="Minimize" || node.type=="NonlinearConstraint") && type!="Optimize"))
         return node.type+" is not allowed in this context. Vary requires Target or Optimize; Achieve requires Target; Minimize and NonlinearConstraint require Optimize.";
      if (type=="Optimize") {
         if (node.type=="Vary" && optimizerGoalSeen.value(parent))
            return "Vary commands must precede Minimize and NonlinearConstraint commands in an Optimize sequence.";
         if (node.type=="Minimize" || node.type=="NonlinearConstraint") optimizerGoalSeen[parent]=true;
         if (node.type=="Minimize" && ++objectives[parent]>1)
            return "An Optimize sequence permits at most one Minimize command.";
      }
   }
   return {};
}
// wx assigns display names while populating the mission tree. Qt keeps its
// snapshots independent of engine objects; give summaries those names only
// while reading them, then restore every original name.
class SummaryNames
{
public:
   explicit SummaryNames(GmatCommand *first) {
      try { collect(first,nullptr,0); }
      catch (...) { restore(); throw; }
   }
   ~SummaryNames() { restore(); }
private:
   std::vector<std::pair<GmatCommand *,std::string>> originals;
   std::set<GmatCommand *> visited;
   QMap<QString,int> counts;
   void restore() { for (const auto &entry:originals) entry.first->SetSummaryName(entry.second); }
   void collect(GmatCommand *command,GmatCommand *stop,int depth)
   {
      if (depth>100) throw std::runtime_error("Mission nesting is too deep to summarize");
      for (;command && command!=stop;command=command->GetNextWhileExecuting()) {
         if (!visited.insert(command).second) return;
         originals.emplace_back(command,command->GetSummaryName());
         auto name=command->GetName();
         if (name.empty()) {
            const auto type=QString::fromStdString(command->GetTypeName());
            name=(type+QString::number(++counts[type])).toStdString();
         }
         command->SetSummaryName(name);
         for (int branch=0;auto *child=command->GetChildCommand(branch);++branch) collect(child,command,depth+1);
      }
   }
};
}

void MainWindow::openCommandEditor(int index,MissionEdit operation)
{
   if (running || !modelValid || editor->toPlainText()!=builtScript) {
      statusBar()->showMessage("Build the current script before editing mission commands"); return;
   }
   if (operation!=MissionEdit::Append && (index<0 || index>=missionState.nodes.size())) return;
   if (operation==MissionEdit::Replace && !missionState.nodes[index].editable) return;
   if (operation==MissionEdit::Replace) for (auto *child:workspace->subWindowList()) {
      if (!child->property("commandEditingExisting").toBool() || child->property("commandIndex").toInt()!=index ||
          child->property("sourceScript").toString()!=missionState.sourceScript) continue;
      if (child->isMinimized()) child->showNormal();
      workspace->setActiveSubWindow(child); child->raise(); keepWorkspaceWindowReachable(workspace,child);
      if (auto *source=child->findChild<QPlainTextEdit *>("commandSource")) source->setFocus();
      else child->widget()->setFocus();
      return;
   }
   auto *panel=makeCommandPanel(index,operation);
   auto *child=new EditorSubWindow;
   child->setWidget(panel); workspace->addSubWindow(child);
   child->setAttribute(Qt::WA_DeleteOnClose); child->setProperty("configurationPanel",true);
   child->setProperty("commandIndex",index);
   child->setProperty("commandEditingExisting",operation==MissionEdit::Replace);
   child->setProperty("sourceScript",missionState.sourceScript);
   child->setWindowTitle(operation==MissionEdit::Replace ? missionState.nodes[index].label : "Insert mission command");
   child->resize(700,500); showNewWorkspaceWindow(workspace,child);
   workspace->setActiveSubWindow(child); child->raise();
   if (auto *source=panel->findChild<QPlainTextEdit *>("commandSource")) source->setFocus();
   else panel->setFocus();
}
void MainWindow::showRenameCommand(int index)
{
   if (running || !modelValid || editor->toPlainText()!=builtScript || index<0 || index>=missionState.nodes.size()) {
      statusBar()->showMessage("Build the current script before renaming a command"); return;
   }
   const auto snapshot=missionState;
   const auto label=missionCommandLabel(snapshot.nodes[index].statement);
   if (!snapshot.nodes[index].editable || !label.editable()) return;
   for (auto *child:workspace->subWindowList()) if (auto *panel=dynamic_cast<EditablePanel *>(child->widget());panel && panel->hasUnappliedInput()) {
      statusBar()->showMessage("Apply or discard the open panel changes before renaming a command"); return;
   }
   QDialog dialog(this); dialog.setObjectName("renameCommandDialog"); dialog.setWindowTitle("Rename command");
   auto *layout=new QVBoxLayout(&dialog); auto *form=new QFormLayout; layout->addLayout(form);
   auto *name=new QLineEdit(label.name,&dialog); name->setObjectName("commandRenameName"); form->addRow("Name",name);
   auto *status=new QLabel("Command names may contain spaces and need not be unique. Single quotes are not allowed.",&dialog);
   status->setObjectName("commandRenameStatus"); status->setWordWrap(true); layout->addWidget(status);
   auto *buttons=new QDialogButtonBox(QDialogButtonBox::Ok|QDialogButtonBox::Cancel,&dialog); layout->addWidget(buttons);
   connect(buttons,&QDialogButtonBox::rejected,&dialog,&QDialog::reject);
   connect(buttons,&QDialogButtonBox::accepted,&dialog,[&] {
      try {
         const auto replacement=setMissionCommandLabel(snapshot.nodes[index].statement,name->text());
         if (replacement!=snapshot.nodes[index].statement) {
            const auto error=applyMissionChange(snapshot,index,MissionEdit::Replace,replacement);
            if (!error.isEmpty()) { status->setText(error); return; }
         }
         dialog.accept();
      } catch (const std::exception &error) { status->setText(QString::fromUtf8(error.what())); }
   });
   name->selectAll(); name->setFocus(); dialog.resize(520,180); dialog.exec();
}

CommandEditor *MainWindow::makeCommandPanel(int index,MissionEdit operation)
{
   const auto snapshot=missionState;
   QString statement=operation==MissionEdit::Replace ? snapshot.nodes[index].statement : QString();
   const auto spacecraft=Moderator::Instance()->GetListOfObjects(Gmat::SPACECRAFT);
   const auto propagators=Moderator::Instance()->GetListOfObjects(Gmat::PROP_SETUP);
   const auto burns=Moderator::Instance()->GetListOfObjects(Gmat::IMPULSIVE_BURN);
   auto first=[](const StringArray &names,const char *fallback) { return QString::fromStdString(names.empty() ? fallback : names.front()); };
   const auto sat=first(spacecraft,"SpacecraftName"),prop=first(propagators,"PropagatorName"),burn=first(burns,"BurnName");
   auto firstType=[&](UnsignedInt category,const char *type,const char *fallback) {
      for (const auto &name:Moderator::Instance()->GetListOfObjects(category)) {
         auto *object=Moderator::Instance()->GetConfiguredObject(name);
         if (object && object->IsOfType(type) && !(QString::fromLatin1(type)=="Estimator" && object->IsOfType("Smoother"))) return QString::fromStdString(name);
      }
      return QString::fromLatin1(fallback);
   };
   const auto solver=firstType(Gmat::SOLVER,"DifferentialCorrector","SolverName");
   const auto optimizer=firstType(Gmat::SOLVER,"Optimizer","OptimizerName");
   const auto finite=firstType(Gmat::BURN,"FiniteBurn","DefaultFB");
   const auto finiteSat=first(spacecraft,"DefaultSC");
   QMap<QString,QString> pendingFiniteResources;
   if (operation!=MissionEdit::Replace) {
      // Opening/cancelling an insertion must not create engine objects.
      // Apply commits only the missing defaults actually referenced by a
      // finite-burn command, in the same source/history transaction.
      if (finite=="DefaultFB" && !Moderator::Instance()->GetConfiguredObject("DefaultFB")) pendingFiniteResources.insert("DefaultFB","FiniteBurn");
      if (spacecraft.empty() && !Moderator::Instance()->GetConfiguredObject("DefaultSC")) pendingFiniteResources.insert("DefaultSC","Spacecraft");
   }
   const auto report=firstType(Gmat::SUBSCRIBER,"ReportFile","ReportName");
   QMap<QString,QString> templates={
      {"Propagate",QString("Propagate %1(%2) {%2.ElapsedSecs = 600};").arg(prop,sat)},
      {"Maneuver",QString("Maneuver %1(%2);").arg(burn,sat)},
      {"BeginFiniteBurn",QString("BeginFiniteBurn %1(%2);").arg(finite,finiteSat)},
      {"EndFiniteBurn",QString("EndFiniteBurn %1(%2);").arg(finite,finiteSat)},
      {"Report",QString("Report %1 %2.ElapsedSecs %2.X %2.Y %2.Z;").arg(report,sat)},
      {"Assignment","VariableName = 1;"},
      {"If","If VariableName > 0;\n   % Insert commands here.\nElse;\n   % Insert alternate commands here.\nEndIf;"},
      {"While","While VariableName < 10;\n   % Insert commands here.\nEndWhile;"},
      {"For","For VariableName = 1:1:10;\n   % Insert commands here.\nEndFor;"},
      {"Target",QString("Target %1 {SolveMode = Solve, ExitMode = DiscardAndContinue, ShowProgressWindow = true};\n   % Add Vary, mission commands, and Achieve here.\nEndTarget;").arg(solver)},
      {"Vary",QString("Vary %1(%2.Element1 = 0.1, {Perturbation = 0.0001, Lower = -10, Upper = 10, MaxStep = 0.2});").arg(solver,burn)},
      {"Achieve",QString("Achieve %1(%2.Earth.RMAG = 8000, {Tolerance = 0.1});").arg(solver,sat)},
      {"Optimize",QString("Optimize %1 {SolveMode = Solve, ExitMode = DiscardAndContinue, ShowProgressWindow = true};\n   % Add Vary, mission commands, constraints and Minimize here.\nEndOptimize;").arg(optimizer)},
      {"Minimize",QString("Minimize %1(ObjectiveVariable);").arg(optimizer)},
      {"NonlinearConstraint",QString("NonlinearConstraint %1(ConstraintVariable <= 1);").arg(optimizer)},
      {"FindEvents",QString("FindEvents %1 {Append = false};").arg(firstType(Gmat::EVENT_LOCATOR,"EventLocator","LocatorName"))},
      {"Call function",QString("[OutputVariable] = %1(InputVariable);").arg(firstType(Gmat::FUNCTION,"GmatFunction","FunctionName"))},
      {"Stop","Stop;"}, {"Script event","BeginScript;\n   % Insert commands here.\nEndScript;"}};
   if (operation!=MissionEdit::Replace && operation!=MissionEdit::Append && index>=0 &&
       index<snapshot.nodes.size() && snapshot.nodes[index].type=="BeginFiniteBurn") {
      // Native MissionTree passes the selected command to CreateDefaultCommand.
      // EndFiniteBurn inherits that Begin's references,including at branch
      // depth. Read the configured command without creating a temporary
      // default command or changing any resource while this is only a draft.
      QVector<GmatCommand *> commands;
      snapshotMission(Moderator::Instance()->GetFirstCommand(),snapshot.canonicalScript,snapshot.sourceScript,&commands);
      if (index<commands.size() && commands[index]->IsOfType("BeginFiniteBurn")) {
         const auto selectedBurn=QString::fromStdString(commands[index]->GetRefObjectName(Gmat::FINITE_BURN));
         QStringList selectedSpacecraft;
         for (const auto &name:commands[index]->GetRefObjectNameArray(Gmat::SPACECRAFT)) selectedSpacecraft.append(QString::fromStdString(name));
         if (!selectedBurn.isEmpty() && !selectedSpacecraft.isEmpty())
            templates["EndFiniteBurn"]=QString("EndFiniteBurn %1(%2);").arg(selectedBurn,selectedSpacecraft.join(", "));
      }
   }
   if (availableEngineTypes().contains("CallBuiltinGmatFunction")) templates.insert("Call built-in function",QString("[OutputVariable] = GetLastState(%1);").arg(sat));
   if (availableEngineTypes().contains("UpdateDynamicData")) templates.insert("UpdateDynamicData",QString("UpdateDynamicData %1;").arg(firstType(Gmat::SUBSCRIBER,"DynamicDataDisplay","DisplayName")));
   if (availableEngineTypes().contains("CallPythonFunction")) templates.insert("Call Python function","[OutputVariable] = Python.ModuleName.FunctionName(InputVariable);");
   if (availableEngineTypes().contains("CallMatlabFunction")) templates.insert("Call MATLAB function",QString("[OutputVariable] = %1(InputVariable);").arg(firstType(Gmat::FUNCTION,"MatlabFunction","MatlabFunctionName")));
   if (availableEngineTypes().contains("Toggle")) templates.insert("Toggle",QString("Toggle %1 On;").arg(first(Moderator::Instance()->GetListOfObjects(Gmat::SUBSCRIBER),"SubscriberName")));
   for (const auto &command:{QString("PenUp"),QString("PenDown"),QString("ClearPlot"),QString("MarkPoint")}) if (availableEngineTypes().contains(command)) {
      auto plot=firstType(Gmat::SUBSCRIBER,"XYPlot","PlotName");
      if (plot=="PlotName" && (command=="PenUp" || command=="PenDown")) {
         plot=firstType(Gmat::SUBSCRIBER,"OrbitView","PlotName");
         if (plot=="PlotName") plot=firstType(Gmat::SUBSCRIBER,"GroundTrack","PlotName");
      }
      templates.insert(command,QString("%1 %2;").arg(command,plot));
   }
   if (availableEngineTypes().contains("Write")) templates.insert("Write",QString("Write %1.ElapsedSecs;").arg(sat));
   if (availableEngineTypes().contains("Save")) templates.insert("Save",QString("Save %1;").arg(sat));
   if (availableEngineTypes().contains("Global")) templates.insert("Global",QString("Global %1;").arg(sat));
   if (availableEngineTypes().contains("CommandEcho")) templates.insert("CommandEcho","CommandEcho On;");
   if (availableEngineTypes().contains("Set")) templates.insert("Set (file import)",QString("Set %1 %2;").arg(sat,firstType(Gmat::INTERFACE,"DataInterface","FileInterfaceName")));
   if (availableEngineTypes().contains("RunSimulator")) templates.insert("RunSimulator",QString("RunSimulator %1;").arg(firstType(Gmat::SOLVER,"Simulator","SimulatorName")));
   if (availableEngineTypes().contains("RunEstimator")) templates.insert("RunEstimator",QString("RunEstimator %1;").arg(firstType(Gmat::SOLVER,"Estimator","EstimatorName")));
   if (availableEngineTypes().contains("RunSmoother")) templates.insert("RunSmoother",QString("RunSmoother %1;").arg(firstType(Gmat::SOLVER,"Smoother","SmootherName")));
   for (const auto &command:{QString("BeginFileThrust"),QString("EndFileThrust")}) if (availableEngineTypes().contains(command))
      templates.insert(command,QString("%1 %2(%3);").arg(command,firstType(Gmat::INTERFACE,"ThrustHistoryFile","ThrustHistoryName"),sat));
   // Native Mission Tree submenus expose solver leaves only within the
   // corresponding sequence. Insert-after a branch is its sibling context;
   // append-inside reaches this function as insert-before its own terminator.
   int insertionParent=operation==MissionEdit::Append ? -1 : snapshot.nodes[index].parent;
   if (operation==MissionEdit::InsertAfter && insertionParent>=0 &&
       missionBranchEnd(snapshot,insertionParent)==index)
      insertionParent=snapshot.nodes[insertionParent].parent;
   const int enclosing=nearestSolverBranch(snapshot,insertionParent);
   const auto enclosingType=enclosing>=0 ? snapshot.nodes[enclosing].type : QString();
   if (enclosingType!="Target" && enclosingType!="Optimize") {
      for (const auto *type:{"Vary","Achieve","Minimize","NonlinearConstraint"}) templates.remove(type);
   } else {
      if (enclosingType=="Target") { templates.remove("Minimize"); templates.remove("NonlinearConstraint"); }
      else {
         templates.remove("Achieve");
         for (int at=0;at<snapshot.nodes.size();++at)
            if (snapshot.nodes[at].type=="Minimize" &&
                !(operation==MissionEdit::Replace && at==index) &&
                nearestSolverBranch(snapshot,snapshot.nodes[at].parent)==enclosing) templates.remove("Minimize");
      }
      // The first configured solver may belong to another sequence/backend.
      // Read the enclosing source header instead of binding a leaf to it.
      const auto match=QRegularExpression(R"((?m)^\s*(?:GMAT\s+)?(?:'[^'\n]*'\s+)?(?:Target|Optimize)\s+(?:'[^'\n]*'\s+)?([A-Za-z][A-Za-z0-9_]*))").match(snapshot.nodes[enclosing].statement);
      if (match.hasMatch()) {
         for (const auto *type:{"Vary","Achieve","Minimize","NonlinearConstraint"}) if (templates.contains(type))
            templates[type].replace(QRegularExpression("^"+QString(type)+"\\s+[A-Za-z][A-Za-z0-9_]*"),QString(type)+" "+match.captured(1));
      }
   }
   QStringList propagationChoices,spacecraftChoices,formationChoices;
   for (const auto &value:propagators) propagationChoices.append(QString::fromStdString(value));
   for (const auto &value:spacecraft) spacecraftChoices.append(QString::fromStdString(value));
   for (const auto &value:Moderator::Instance()->GetListOfObjects(Gmat::FORMATION)) formationChoices.append(QString::fromStdString(value));
   auto *panel=new CommandEditor(statement,operation!=MissionEdit::Replace,templates,
      [this,snapshot,index,operation,pendingFiniteResources](const QString &replacement) {
         return applyMissionChange(snapshot,index,operation,replacement,pendingFiniteResources);
      },propagationChoices,spacecraftChoices,nullptr,formationChoices,
      operation==MissionEdit::Replace ? std::function<void()>([this,index,generation=modelGeneration] {
         if (generation!=modelGeneration) { statusBar()->showMessage("The mission changed. Reopen this command panel to inspect its summary."); return; }
         showSummary(index);
      }) : std::function<void()>(),
      operation==MissionEdit::Replace && (snapshot.nodes[index].type=="Target" || snapshot.nodes[index].type=="Optimize") ?
         std::function<QString()>([this,snapshot,index] { return applySolverCorrections(snapshot,index); }) : std::function<QString()>(),configuredPropagationError,pendingFiniteResources);
   contextHelp->attach(panel,panel->property("helpTopic").toString());
   if (auto *buttons=panel->findChild<QDialogButtonBox *>()) panel->addOkCancelActions(*buttons);
   panel->onApplied=[this,panel,snapshot,index,operation] {
      auto *child=qobject_cast<QMdiSubWindow *>(panel->parentWidget());
      if (!child) return;
      // Insertion becomes an editor for its first accepted command. Following
      // Apply updates that command instead of repeating the insertion.
      int accepted=index;
      if (operation==MissionEdit::Append) accepted=snapshot.nodes.size();
      else if (operation==MissionEdit::InsertAfter) {
         accepted=index+1;
         for (;accepted<snapshot.nodes.size();++accepted) {
            int parent=snapshot.nodes[accepted].parent;
            while (parent>=0 && parent!=index) parent=snapshot.nodes[parent].parent;
            if (parent!=index) break;
         }
      }
      if (accepted<0 || accepted>=missionState.nodes.size() || !missionState.nodes[accepted].editable) {
         statusBar()->showMessage("Command applied; reopen its mission entry to continue editing"); return;
      }
      CommandEditor *replacement;
      try { replacement=makeCommandPanel(accepted,MissionEdit::Replace); }
      catch (BaseException &error) { messages->appendPlainText(QString::fromStdString(error.GetFullMessage())); return; }
      catch (const std::exception &error) { messages->appendPlainText(QString::fromUtf8(error.what())); return; }
      const auto *focus=QApplication::focusWidget(); const auto name=focus && panel->isAncestorOf(focus) ? focus->objectName() : QString();
      child->setWidget(replacement); child->setProperty("commandIndex",accepted); child->setProperty("sourceScript",missionState.sourceScript);
      child->setProperty("commandEditingExisting",true);
      child->setWindowTitle(missionState.nodes[accepted].label); panel->hide(); panel->deleteLater(); replacement->show();
      if (auto *target=replacement->findChild<QWidget *>(name);!name.isEmpty() && target) target->setFocus();
      refreshAppliedResourcePanels();
   };
   return panel;
}
QString MainWindow::applyMissionChange(const MissionSnapshot &snapshot,int index,MissionEdit operation,
                                     const QString &replacement,const QMap<QString,QString> &pendingFiniteResources)
{
   if (running) return "Stop the mission before editing commands.";
   if (!modelValid || snapshot.sourceScript!=builtScript || editor->toPlainText()!=builtScript)
      return "The mission has changed. Build the current script and reopen this panel.";
   try {
      QString declarations;
      if (operation!=MissionEdit::Replace && !pendingFiniteResources.isEmpty()) {
         const auto statements=scriptStatements(replacement);
         static const QRegularExpression finite(R"(^\s*(?:BeginFiniteBurn|EndFiniteBurn)\s+(?:'[^'\n]*'\s+)?([A-Za-z][A-Za-z0-9_]*)\s*\(\s*([A-Za-z][A-Za-z0-9_]*(?:\s*,\s*[A-Za-z][A-Za-z0-9_]*)*)\s*\)\s*;?\s*$)");
         const auto match=statements.size()==1 ? finite.match(statements.first().code) : QRegularExpressionMatch();
         if (match.hasMatch()) {
            auto satellites=match.captured(2).split(','); for (auto &name:satellites) name=name.trimmed();
            for (auto i=pendingFiniteResources.cbegin();i!=pendingFiniteResources.cend();++i) {
               const bool required=(i.value()=="FiniteBurn" && i.key()=="DefaultFB" && match.captured(1)==i.key()) ||
                  (i.value()=="Spacecraft" && i.key()=="DefaultSC" && satellites.contains(i.key()));
               if (!required) continue;
               if (Moderator::Instance()->GetConfiguredObject(i.key().toStdString())) return "A default resource name is already in use. Reopen this command panel.";
               declarations+="Create "+i.value()+" "+i.key()+";\n";
            }
         }
      }
      const auto candidate=declarations+editMission(snapshot,index,operation,replacement);
      return applyModelScript(candidate,[candidate] {
         // Source text remains editable, so enforce the same structural rules
         // after interpretation and before committing its source/history.
         return validateSolverPlacement(snapshotMission(Moderator::Instance()->GetFirstCommand(),
            omitUnsetHardwareFovs(qtConfiguredScript()),candidate,nullptr,true));
      });
   }
   catch (BaseException &error) { return QString::fromStdString(error.GetFullMessage()); }
   catch (const std::exception &error) { return QString::fromUtf8(error.what()); }
}

QString MainWindow::applySolverCorrections(const MissionSnapshot &snapshot,int index)
{
   if (running) return "Stop the mission before applying solver corrections.";
   if (!modelValid || snapshot.sourceScript!=builtScript || editor->toPlainText()!=builtScript)
      return "The mission has changed. Build the current script and reopen this panel.";
   if (!summaryAvailable) return "Run the current mission before applying solver corrections. Rebuilding invalidates previous results.";
   for (auto *child:workspace->subWindowList())
      if (auto *panel=dynamic_cast<EditablePanel *>(child->widget());panel && panel->hasUnappliedInput())
         return "Apply or discard pending panel changes before applying solver corrections.";
   bool mutated=false;
   try {
      if (index<0 || index>=runCommands.size() || index>=snapshot.nodes.size() || runCorrectionState.sourceScript!=builtScript)
         return "This solver command no longer exists. Reopen its panel.";
      auto *branch=dynamic_cast<SolverBranchCommand *>(runCommands[index]);
      if (!branch || (snapshot.nodes[index].type!="Target" && snapshot.nodes[index].type!="Optimize"))
         return "Corrections require a Target or Optimize command.";
      auto *solver=dynamic_cast<Solver *>(branch->GetClone(0));
      if (!solver) return "Run this solver block before applying corrections.";
      const auto status=solver->GetIntegerParameter(solver->GetParameterID("IntegerSolverStatus"));
      if (status==Gmat::CREATED || status==Gmat::COPIED || status==Gmat::INITIALIZED)
         return "Run this solver block before applying corrections.";
      struct Correction { Vary *vary; qsizetype start,length; QString initial; };
      QVector<Correction> corrections;
      QStringList references;
      const int branchIndex=runCorrectionCommands.indexOf(branch);
      if (branchIndex<0) return "The solver's source mapping is unavailable. Rebuild and rerun the mission.";
      static const QRegularExpression guess(R"(^\s*(?:GMAT\s+)?Vary\s+(?:'[^'\n]*'\s+)?[A-Za-z][A-Za-z0-9_]*\s*\([\s\S]*?=\s*([+-]?(?:\d+(?:\.\d*)?|\.\d+)(?:[eE][+-]?\d+)?)\s*(?=,|\)))");
      for (int i=0;i<runCorrectionState.nodes.size();++i) {
         const auto &node=runCorrectionState.nodes[i];
         if (node.parent!=branchIndex || node.type!="Vary") continue;
         if (i>=runCorrectionCommands.size() || !node.editable) return "Cannot safely locate a Vary command in the source. Rebuild and reopen this panel.";
         auto *vary=dynamic_cast<Vary *>(runCorrectionCommands[i]); if (!vary) return "The Vary commands changed. Reopen this panel.";
         const auto initial=QString::fromStdString(vary->GetStringParameter("InitialValue"));
         bool numeric=false; const auto value=initial.toDouble(&numeric);
         if (!numeric || !std::isfinite(value)) {
            references.append(QString::fromStdString(vary->GetStringParameter("Variable"))+" = "+initial);
            continue; // Engine reference guesses remain source expressions.
         }
         const auto statements=scriptStatements(builtScript.mid(node.start,node.end-node.start));
         if (statements.size()!=1) return "Cannot safely locate this Vary initial guess in the source.";
         const auto &statement=statements.first(); const auto match=guess.match(statement.code);
         if (!match.hasMatch() || match.captured(1).toDouble()!=value) return "The Vary initial guess no longer matches the source. Rebuild and reopen this panel.";
         const auto positions=statement.positions.mid(match.capturedStart(1),match.capturedLength(1));
         if (positions.isEmpty() || positions.last()-positions.first()+1!=positions.size())
            return "Cannot safely replace a continued Vary initial guess. Edit this guess in the script.";
         corrections.append({vary,node.start+positions.first(),positions.size(),initial});
      }
      QString candidate=builtScript;
      for (auto it=corrections.crbegin();it!=corrections.crend();++it) {
         mutated=true; it->vary->SetInitialValue(solver);
         const auto value=QString::fromStdString(it->vary->GetStringParameter("InitialValue"));
         bool numeric=false; const auto number=value.toDouble(&numeric);
         if (!numeric || !std::isfinite(number)) throw std::runtime_error("The solver returned an invalid initial guess. No source changes were applied.");
         if (number!=it->initial.toDouble()) candidate.replace(it->start,it->length,value);
      }
      if (candidate==builtScript) return "No numeric Vary initial guesses changed. Reference guesses are retained.";
      if (!references.isEmpty()) messages->appendPlainText("Apply Corrections retained reference guesses: "+references.join(", "));
      const auto error=applyModelScript(candidate); mutated=false;
      if (!error.isEmpty()) return error;
      // The owning solver panel refreshes through onApplied. Refresh clean
      // companions with their new source snapshots, retaining their MDI windows.
      for (auto *child:workspace->subWindowList()) {
         if (!child->property("commandIndex").isValid()) continue;
         const int other=child->property("commandIndex").toInt();
         auto *old=dynamic_cast<CommandEditor *>(child->widget());
         if (!old || other==index || other<0 || other>=missionState.nodes.size() || !missionState.nodes[other].editable) continue;
         CommandEditor *fresh=nullptr;
         try { fresh=makeCommandPanel(other,MissionEdit::Replace); }
         catch (BaseException &error) { messages->appendPlainText(QString::fromStdString(error.GetFullMessage())); continue; }
         catch (const std::exception &error) { messages->appendPlainText(QString::fromUtf8(error.what())); continue; }
         child->setWidget(fresh); child->setProperty("sourceScript",builtScript); child->setWindowTitle(missionState.nodes[other].label);
         old->hide(); old->deleteLater(); fresh->show();
      }
      return {};
   } catch (BaseException &error) {
      if (mutated) { summaryAvailable=false; restoreBuiltModel(); }
      return QString::fromStdString(error.GetFullMessage());
   } catch (const std::exception &error) {
      if (mutated) { summaryAvailable=false; restoreBuiltModel(); }
      return QString::fromUtf8(error.what());
   }
}

QStringList MainWindow::summaryFrames() const
{
   QStringList frames;
   if (!ready || !modelValid) return frames;
   for (const auto &name:Moderator::Instance()->GetListOfObjects(Gmat::COORDINATE_SYSTEM)) {
      auto *coordinate=dynamic_cast<CoordinateSystem *>(Moderator::Instance()->GetConfiguredObject(name));
      if (!coordinate) continue;
      auto *origin=coordinate->GetOrigin();
      GmatBase *configuredOrigin=origin;
      if (!configuredOrigin) configuredOrigin=Moderator::Instance()->GetConfiguredObject(coordinate->GetStringParameter("Origin"));
      if (!configuredOrigin || !configuredOrigin->IsOfType("SpacePoint") || configuredOrigin->IsOfType("Spacecraft") || coordinate->UsesSpacecraft()) continue;
      // Configured axes can lack initialized reference pointers. Check names as
      // well so a spacecraft-dependent frame cannot use cached states at a
      // different epoch to construct a misleading summary.
      bool usesSpacecraft=false;
      auto *axes=coordinate->GetOwnedObject(0);
      if (axes) for (const auto *property:{"Primary","Secondary","ReferenceObject"}) {
         try {
            auto *reference=Moderator::Instance()->GetConfiguredObject(axes->GetStringParameter(property));
            usesSpacecraft=usesSpacecraft || (reference && reference->IsOfType("Spacecraft"));
         } catch (BaseException &) { }
      }
      if (!usesSpacecraft) frames.append(QString::fromStdString(name));
   }
   frames.removeDuplicates(); frames.sort(); return frames;
}
QString MainWindow::summaryText(int index,const QString &frame,bool physicsOnly,bool includeA1)
{
   if (!ready || running || !modelValid || !summaryAvailable || editor->toPlainText()!=builtScript)
      throw std::runtime_error("Run the current mission before inspecting its summary. Rebuilding or editing invalidates the previous results.");
   if (!summaryFrames().contains(frame)) throw std::runtime_error("Choose a coordinate system with a non-spacecraft origin and no spacecraft-dependent axes.");
   // Solver execution can change generating strings (for example a Vary's
   // corrected initial guess). Match the selected node to its pre-run command
   // identity rather than locating those changed strings in the built script.
   if (index<-1 || index>=runCommands.size()) throw std::runtime_error("This command no longer exists. Reopen its panel.");
   auto *command=index<0 ? Moderator::Instance()->GetFirstCommand() : runCommands[index];
   if (!command) throw std::runtime_error("The mission has no commands to summarize.");
   SummaryNames names(Moderator::Instance()->GetFirstCommand());
   const auto name=command->GetSummaryName();
   if (command->IsOfType("BeginScript")) {
      auto *end=GmatCommandUtil::GetMatchingEnd(command);
      if (!end) throw std::runtime_error("This script event has no matching EndScript.");
      command=end;
   }
   const auto previousName=command->GetSummaryName();
   struct RestoreName {
      GmatCommand *command; std::string name;
      ~RestoreName() { command->SetSummaryName(name); }
   } restore{command,previousName};
   if (index>=0) command->SetSummaryName(name);
   command->SetupSummary(frame.toStdString(),index<0,physicsOnly && index<0);
   if (includeA1) return QString::fromStdString(command->GetSummaryWithA1Epochs(index<0));
   return QString::fromStdString(command->GetStringParameter(index<0 ? "MissionSummary" : "Summary"));
}
void MainWindow::showSummary(int index)
{
   // Validate before constructing a dialog, including when invoked from an
   // editor whose original command was removed by a rebuild.
   try { summaryText(index,"EarthMJ2000Eq"); }
   catch (BaseException &error) { statusBar()->showMessage(QString::fromStdString(error.GetFullMessage())); return; }
   catch (const std::exception &error) { statusBar()->showMessage(QString::fromUtf8(error.what())); return; }
   const auto generation=modelGeneration;
   const auto originalPath=scriptPath;
   const auto context=lastRunResult==RunResult::Completed ? "Results from the completed run. States are captured at each command." :
      lastRunResult==RunResult::Stopped ? "Partial results from the stopped run. Unexecuted commands have no summary data." :
      "Partial results from the failed run. Unexecuted commands have no summary data. See the Message Window for the failure.";
   SummaryDialog dialog(index<0 ? "Mission summary" : "Command summary — "+missionState.nodes[index].label,
      summaryFrames(),index<0,[this,index,generation](const QString &frame,bool physics,bool includeA1) {
         if (generation!=modelGeneration) throw std::runtime_error("The mission changed. Close this summary and run the current mission.");
         return summaryText(index,frame,physics,includeA1);
      },context,this,[this,originalPath] { return QStringList{scriptPath,originalPath}; });
   dialog.exec();
}
