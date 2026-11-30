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
bool setGmatScriptDirectory(const QString &directory)
{
   // FileManager stores this path verbatim and FindPath joins it directly to
   // relative asset names. Match the engine filename interpreter's trailing
   // separator even though QFileInfo::absolutePath() omits it.
   auto *manager=FileManager::Instance();
   auto path=QDir::toNativeSeparators(directory);
   const auto separator=QString::fromStdString(manager->GetPathSeparator());
   if (!path.endsWith(separator)) path+=separator;
   return manager->SetGmatWorkingDirectory(path.toStdString());
}
void keepWorkspaceWindowReachable(QMdiArea *workspace,QMdiSubWindow *child)
{
   if (child->isMinimized() || child->isMaximized()) return;
   // Embedded forms and restored MDI windows can acquire a larger minimum
   // after their initial placement. Settle only this window's layouts before
   // measuring it; do not move any other window or pump the global event loop.
   child->ensurePolished();
   if (auto *content=child->widget()) {
      content->ensurePolished();
      if (content->layout()) content->layout()->activate();
   }
   if (child->layout()) child->layout()->activate();
   const auto bounds=workspace->viewport()->rect();
   child->resize(child->size().expandedTo(child->minimumSizeHint()).boundedTo(bounds.size()));
   child->move(qBound(bounds.left(),child->x(),qMax(bounds.left(),bounds.right()-child->width()+1)),
               qBound(bounds.top(),child->y(),qMax(bounds.top(),bounds.bottom()-child->height()+1)));
}
void showNewWorkspaceWindow(QMdiArea *workspace,QMdiSubWindow *child)
{
   child->showMaximized();
   activateWorkspaceWindow(workspace,child);
}
QString omitUnsetHardwareFovs(QString script,GmatBase *replacement)
{
   // Imager's empty optional FOV is serialized as a diagnostic placeholder.
   // Reinterpreting that output would turn an unset reference into a missing
   // object error, including for antennas that do not use a field of view.
   for (const auto &name:Moderator::Instance()->GetListOfObjects(Gmat::HARDWARE)) {
      auto *object=Moderator::Instance()->GetConfiguredObject(name);
      if (replacement && replacement->GetName()==name) object=replacement;
      if (!object || !object->IsOfType("Imager") || !object->GetRefObjectName(Gmat::FIELD_OF_VIEW).empty()) continue;
      const auto key=QString::fromStdString(name)+".FieldOfView";
      script.remove(QRegularExpression("^[ \\t]*(?:GMAT[ \\t]+)?"+QRegularExpression::escape(key)+"[ \\t]*=[ \\t]*'?UndefinedFieldOfView'?[ \\t]*;",QRegularExpression::MultilineOption));
   }
   return script;
}
QString qtConfiguredScript()
{
   auto *moderator=Moderator::Instance();
   auto script=QString::fromStdString(moderator->GetScript(Gmat::SCRIPTING));
   auto *system=moderator->GetSolarSystemInUse();
   if (system && system->GetStringParameter("EphemerisSource")=="SPICE") {
      // Engine parameter order writes SPICE before a modified DEFilename.
      // That filename setter needs a selected DE source. Recreate the ordered
      // fallback pair so subsequent resource/mission edits can rebuild it.
      const auto settings=solarSystemSettings(*system);
      script=solarSystemScript(script,settings,settings.values,{});
   }
   return script;
}
}
using namespace GmatQtMainWindow;

MainWindow::MainWindow()
{
   debugger=new Debugger(this);
   debugger->resumeRequested=[this] { resumeMission(); };
   debugger->stopRequested=[this] { stopMission(); };
   debugger->helpRequested=[this] { contextHelp->show("Breakpoint"); };
   debugger->paused=[this](const QString &command) {
      paused=true; runAction->setText("&Resume mission"); runAction->setEnabled(true);
      pauseAction->setEnabled(false); stepAction->setEnabled(true);
      statusBar()->showMessage("Debug paused before "+command);
   };
   // Establish OpenGL composition before the top-level window is first shown.
   // Otherwise Qt replaces the native surface when the first OrbitView is
   // added during Run, which can disrupt Wayland input/focus on the old surface.
   // Keep this hidden child alive even when all plot windows have been closed.
   if (QGuiApplication::platformName()!="offscreen" && QGuiApplication::platformName()!="minimal") {
      auto *compositionAnchor=new QOpenGLWidget(this);
      compositionAnchor->setObjectName("compositionAnchor");
      compositionAnchor->resize(1,1);
      compositionAnchor->hide();
   }
   resize(1280, 850);
   workspace = new QMdiArea(this);
   workspace->setObjectName("workspace");
   workspace->setBackground(palette().mid());
   auto *workspacePanel=new QWidget(this);
   auto *workspaceLayout=new QVBoxLayout(workspacePanel);
   workspaceLayout->setContentsMargins(0,0,0,0);
   workspaceLayout->setSpacing(0);
   modelBuildStatus=new QWidget(workspacePanel);
   modelBuildStatus->setObjectName("modelBuildStatus");
   auto *modelStatusLayout=new QHBoxLayout(modelBuildStatus);
   modelStatusLayout->setContentsMargins(8,4,8,4);
   modelBuildMessage=new QLabel(modelBuildStatus);
   modelBuildMessage->setObjectName("modelBuildMessage");
   modelBuildMessage->setWordWrap(true);
   modelBuildButton=new QPushButton("Build script (F7)",modelBuildStatus);
   modelBuildButton->setObjectName("modelBuildButton");
   modelBuildButton->setToolTip("Build the active script to update Resources and Mission");
   connect(modelBuildButton,&QPushButton::clicked,this,[this] { buildScript(); });
   modelStatusLayout->addWidget(modelBuildMessage,1);
   modelStatusLayout->addWidget(modelBuildButton);
   workspaceLayout->addWidget(modelBuildStatus);
   modelBuildStatus->hide();
   auto *workspaceHeader=new QWidget(workspacePanel);
   auto *headerLayout=new QHBoxLayout(workspaceHeader);
   headerLayout->setContentsMargins(0,0,0,0);
   headerLayout->setSpacing(0);
   auto *windowTabs=new WorkspaceTabs(workspace,workspaceHeader);
   headerLayout->addWidget(windowTabs,1);
   headerLayout->addWidget(windowTabs->windowControls());
   workspaceLayout->addWidget(workspaceHeader);
   workspaceLayout->addWidget(workspace,1);
   setCentralWidget(workspacePanel);
   plots = std::make_unique<QtPlotReceiver>(workspace);
   solverListeners=std::make_unique<QtSolverListenerManager>(workspace);
   auto *navigation = new QDockWidget("Mission workspace", this);
   navigation->setObjectName("navigation");
   auto *tabs = new QTabWidget(navigation);
   auto makeTree = [tabs](const QString &name) {
      auto *tree = new NavigationTree(tabs);
      tree->setObjectName(name);
      tree->setHeaderHidden(true);
      tree->setMinimumWidth(230);
      tree->setAlternatingRowColors(false);
      tabs->addTab(tree, name);
      return tree;
   };
   resources = makeTree("Resources");
   mission = makeTree("Mission");
   output = makeTree("Output");
   missionNavigation=new MissionNavigation(mission,tabs,this);
   missionNavigation->commandTypes=[] { QStringList types; for (const auto &type:Moderator::Instance()->GetListOfFactoryItems(Gmat::COMMAND)) types.append(QString::fromStdString(type)); return types; };
   mission->setContextMenuPolicy(Qt::CustomContextMenu);
   connect(mission, &QTreeWidget::itemDoubleClicked, this, [this](QTreeWidgetItem *item, int) {
      if (item->data(0,Qt::UserRole).isValid()) openCommandEditor(item->data(0,Qt::UserRole).toInt(),MissionEdit::Replace);
   });
   connect(mission, &QTreeWidget::customContextMenuRequested, this, [this](const QPoint &position) {
      if (!ready || running) return;
      auto *item=mission->itemAt(position);
      const int index=item && item->data(0,Qt::UserRole).isValid() ? item->data(0,Qt::UserRole).toInt() : -1;
      QMenu menu(this);
      QAction *edit=nullptr,*rename=nullptr,*close=nullptr,*before=nullptr,*after=nullptr,*inside=nullptr,*remove=nullptr,*summary=nullptr,*breakpoint=nullptr;
      const bool synchronized=modelValid && editor->toPlainText()==builtScript;
      auto commandOwner=[&]() -> QMdiSubWindow * {
         for (auto *child:workspace->subWindowList())
            if (child->property("commandEditingExisting").toBool() && child->property("commandIndex").toInt()==index &&
                child->property("sourceScript").toString()==missionState.sourceScript) return child;
         return nullptr;
      };
      const int branchEnd=missionBranchEnd(missionState,index);
      if (index>=0 && index<missionState.nodes.size()) {
         edit=menu.addAction("Edit command…"); edit->setEnabled(synchronized && missionState.nodes[index].editable);
         rename=menu.addAction("Rename command…"); rename->setObjectName("missionRenameCommand");
         rename->setEnabled(synchronized && missionState.nodes[index].editable && missionCommandLabel(missionState.nodes[index].statement).editable());
         close=menu.addAction("Close command"); close->setObjectName("missionCloseCommand");
         before=menu.addAction("Insert before…"); before->setEnabled(synchronized && missionState.nodes[index].type!="BeginMissionSequence");
         after=menu.addAction("Insert after…"); after->setEnabled(synchronized);
         if (branchEnd>=0) {
            inside=menu.addAction("Append inside branch…"); inside->setObjectName("appendInsideMissionBranch");
            inside->setEnabled(synchronized);
            inside->setToolTip("Add a command at the end of this branch (before Else for If/Else)");
         }
         remove=menu.addAction("Delete command"); remove->setEnabled(synchronized && missionState.nodes[index].editable);
         summary=menu.addAction("Command summary…"); summary->setObjectName("missionCommandSummary");
         breakpoint=menu.addAction("Breakpoint before command"); breakpoint->setObjectName("missionBreakpoint");
         breakpoint->setCheckable(true); breakpoint->setChecked(breakpoints.contains(index)); breakpoint->setEnabled(!running && modelValid && editor->toPlainText()==builtScript && missionState.nodes[index].type!="BeginMissionSequence");
         menu.addSeparator();
      }
      auto *collapse=menu.addAction("Collapse all"); collapse->setObjectName("missionCollapseAll");
      auto *expand=menu.addAction("Expand all"); expand->setObjectName("missionExpandAll");
      auto *detail=menu.addAction("Show detail"); detail->setObjectName("missionShowDetail");
      detail->setCheckable(true); detail->setChecked(missionNavigation->isDetailed());
      auto *sequenceView=menu.addAction("Show mission sequence…"); sequenceView->setObjectName("missionShowSequence");
      auto *scriptView=menu.addAction("Show script…"); scriptView->setObjectName("missionShowScript"); scriptView->setEnabled(!builtScript.isEmpty());
      auto *run=menu.addAction("Run"); run->setObjectName("missionRun");
      menu.addSeparator();
      auto *missionSummary=menu.addAction("Mission summary…");
      auto *append=menu.addAction("Append command…"); append->setEnabled(synchronized);
      auto *chosen=menu.exec(mission->viewport()->mapToGlobal(position));
      if (!chosen) return;
      if (chosen==collapse) missionNavigation->setExpansion(0);
      else if (chosen==expand) missionNavigation->setExpansion(-1);
      else if (chosen==detail) missionNavigation->setDetailed(detail->isChecked());
      else if (chosen==scriptView) {
         InspectionDialog dialog("Applied mission script",builtScript,
            "Applied mission script. Pending text in the script editor is excluded.",this,plots->protectedPaths);
         dialog.exec();
      } else if (chosen==sequenceView) {
         QString text="Mission Sequence\n";
         std::function<void(int,int)> appendNode=[&](int node,int depth) {
            text+=QString(depth*2,' ')+missionState.nodes[node].label+'\n';
            for (const auto child:missionState.nodes[node].children) appendNode(child,depth+1);
         };
         for (const auto node:missionState.roots) appendNode(node,1);
         InspectionDialog dialog("Mission sequence",text,"Names and hierarchy of the applied mission commands.",this,plots->protectedPaths);
         dialog.exec();
      } else if (chosen==run) runMission();
      else if (close && chosen==close) { if (auto *owner=commandOwner()) owner->close(); }
      else if (chosen==missionSummary) showSummary();
      else if (summary && chosen==summary) showSummary(index);
      else if (breakpoint && chosen==breakpoint) setBreakpoint(index,breakpoint->isChecked());
      else if (chosen==append) openCommandEditor(-1,MissionEdit::Append);
      else if (inside && chosen==inside) {
         // NASA's MissionTree::Append places an If/Else append before its
         // own Else, preserving the true branch. Other branches append
         // before their closing command. Descendant Else nodes belong to
         // their own If and must not change the selected branch's target.
         int appendTarget=branchEnd;
         for (int node=index+1;node<branchEnd;++node)
            if (missionState.nodes[node].type=="Else" && missionState.nodes[node].parent==index) {
               appendTarget=node; break;
            }
         openCommandEditor(appendTarget,MissionEdit::InsertBefore);
      }
      else if (chosen==edit) openCommandEditor(index,MissionEdit::Replace);
      else if (rename && chosen==rename) showRenameCommand(index);
      else if (chosen==before) openCommandEditor(index,MissionEdit::InsertBefore);
      else if (chosen==after) openCommandEditor(index,MissionEdit::InsertAfter);
      else if (chosen==remove) {
         const auto snapshot=missionState;
         if (QMessageBox::question(this,"Delete command","Delete this command and any commands inside its branch?",
             QMessageBox::Yes|QMessageBox::Cancel,QMessageBox::Cancel)==QMessageBox::Yes) {
            const auto error=applyMissionChange(snapshot,index,MissionEdit::Remove,{});
            if (!error.isEmpty()) statusBar()->showMessage(error);
         }
      }
   });
   plots->changed = [this] { refreshOutput(); if (plotPlayback) plotPlayback->syncFromReceiver(); };
   plots->replayChanged = [this] { if (plotPlayback) plotPlayback->syncFromReceiver(); };
   plots->saveProjection=[this](const QString &name,bool perspective,double fov) { return savePlotProjection(name,perspective,fov); };
   plots->protectedPaths=[this] {
      QStringList paths{scriptPath,startupFile};
      for (const auto &document:scriptDocuments) paths.append(document->path);
      paths.append(reportFiles.values());
      for (auto it=ephemerisFiles.cbegin();it!=ephemerisFiles.cend();++it) paths.append(it.value().first);
      return paths;
   };
   connect(output, &QTreeWidget::itemDoubleClicked, this, [this](QTreeWidgetItem *item, int) {
      const auto name = item->data(0, Qt::UserRole).toString();
      const auto type=item->data(0,Qt::UserRole+1).toString(),format=item->data(0,Qt::UserRole+2).toString();
      if (type=="ephemeris" && format!="CCSDS-OEM" && format!="STK-TimePosVel") {
         if (running) { statusBar()->showMessage("Wait until the mission stops before opening its ephemeris file"); return; }
         const QFileInfo file(name); if (!file.isFile()) { statusBar()->showMessage("Ephemeris file is not available: "+name); return; }
         auto *viewer=new QWidget; viewer->setObjectName("ephemerisFileDetails"); auto *layout=new QVBoxLayout(viewer);
         auto *details=new QLabel(QString("Binary ephemeris file\nFormat: %1\nPath: %2\nSize: %3 bytes").arg(format,name).arg(file.size()),viewer); details->setObjectName("ephemerisFileInfo"); details->setWordWrap(true); details->setTextInteractionFlags(Qt::TextSelectableByMouse); layout->addWidget(details);
         auto *folder=new QPushButton("Open folder",viewer); folder->setObjectName("ephemerisOpenFolder"); layout->addWidget(folder); connect(folder,&QPushButton::clicked,viewer,[file] { QDesktopServices::openUrl(QUrl::fromLocalFile(file.absolutePath())); });
         auto *copy=new QPushButton("Copy path",viewer); copy->setObjectName("ephemerisCopyPath"); layout->addWidget(copy); connect(copy,&QPushButton::clicked,viewer,[name] { QApplication::clipboard()->setText(name); }); layout->addStretch();
         auto *child=workspace->addSubWindow(viewer); child->setAttribute(Qt::WA_DeleteOnClose); child->setWindowTitle(item->text(0)+" — "+format); child->resize(650,250); showNewWorkspaceWindow(workspace,child); workspace->setActiveSubWindow(child); child->raise(); viewer->setFocus();
      } else if (type=="report" || type=="ephemeris") {
         if (running) { statusBar()->showMessage("Wait until the mission stops before opening its report"); return; }
         if (dynamic_cast<EventLocator *>(Moderator::Instance()->GetConfiguredObject(item->text(0).toStdString()))) {
            bool written=false;
            if (modelValid && summaryAvailable && editor->toPlainText()==builtScript) {
               try { if (auto *locator=dynamic_cast<EventLocator *>(Moderator::Instance()->GetInternalObject(item->text(0).toStdString()))) written=locator->FileWasWritten(); }
               catch (BaseException &) { } // Initialization may fail before a running locator exists.
            }
            if (!written) {
               // An older file may exist even though this build/run has not
               // located events. Match wx's FileWasWritten guard before I/O.
               auto *viewer=new QPlainTextEdit;
               viewer->setObjectName("report:"+item->text(0)); viewer->setReadOnly(true);
               viewer->setFont(QFontDatabase::systemFont(QFontDatabase::FixedFont));
               viewer->setLineWrapMode(QPlainTextEdit::NoWrap);
               viewer->setPlainText("No event report was written for the current mission.\n\nEnable WriteReport and run the mission with the locator enabled.\nIn Manual mode, include FindEvents, then reopen this report.");
               viewer->setToolTip(name);
               auto *child=workspace->addSubWindow(viewer); child->setAttribute(Qt::WA_DeleteOnClose);
               child->setWindowTitle(item->text(0)+" — "+name); child->resize(750,500); showNewWorkspaceWindow(workspace,child); workspace->setActiveSubWindow(child); child->raise(); viewer->setFocus(); return;
            }
         }
         QFile file(name);
         if (!file.open(QIODevice::ReadOnly)) { statusBar()->showMessage("Report is not available: " + file.errorString()); return; }
         auto *viewer = new ReportViewer(name,item->text(0),nullptr,[this,name] { showFileComparison(name); });
         auto *child = workspace->addSubWindow(viewer);
         child->setAttribute(Qt::WA_DeleteOnClose);
         child->setWindowTitle(item->text(0) + " — " + name);
         viewer->setToolTip(name);
         child->resize(750,500); showNewWorkspaceWindow(workspace,child); workspace->setActiveSubWindow(child); child->raise(); viewer->setFocus();
      } else if (!name.isEmpty()) plots->show(name);
   });
   navigation->setWidget(tabs);
   addDockWidget(Qt::LeftDockWidgetArea, navigation);
   auto *console = new QDockWidget("Message Window", this);
   console->setObjectName("messages");
   messages = new QPlainTextEdit(console);
   messages->setReadOnly(true);
   messages->setMaximumBlockCount(10000);
   messages->setObjectName("messageWindow");
   messages->setFont(QFontDatabase::systemFont(QFontDatabase::FixedFont));
   console->setWidget(messages);
   addDockWidget(Qt::BottomDockWidgetArea, console);
   resizeDocks({navigation}, {270}, Qt::Horizontal);
   resizeDocks({console}, {160}, Qt::Vertical);
   activeDocument=createScriptDocument({},{}); editor=activeDocument->editor;
   editor->setObjectName("scriptEditor"); activeDocument->window->showMaximized();
   connect(workspace,&QMdiArea::subWindowActivated,this,[this](QMdiSubWindow *) { updateScriptDocuments(); });
   auto *file = menuBar()->addMenu("&File");
   auto *edit = menuBar()->addMenu("&Edit");
   auto *view = menuBar()->addMenu("&View");
   auto *showScript=view->addAction("Active script"); showScript->setObjectName("showActiveScript");
   connect(showScript,&QAction::triggered,this,[this] { if (activeDocument->window->isMinimized() || !activeDocument->window->isVisible()) activeDocument->window->showNormal(); workspace->setActiveSubWindow(activeDocument->window); editor->setFocus(); });
   auto *run = menuBar()->addMenu("&Mission");
   auto *windows = menuBar()->addMenu("&Window");
   auto *help = menuBar()->addMenu("&Help"); help->setObjectName("helpMenu");
   contextHelp=new HelpController(this);
   auto *contents=help->addAction("GMAT &Help"); contents->setObjectName("helpContentsAction");
   connect(contents,&QAction::triggered,this,[this] { contextHelp->show("index"); });
   auto *usingGmat=help->addAction("Using GMAT"); usingGmat->setObjectName("helpUsingGmat");
   connect(usingGmat,&QAction::triggered,this,[this] { contextHelp->show("UsingGmat"); });
   auto *tutorials=help->addAction("Tutorials"); tutorials->setObjectName("helpTutorials");
   connect(tutorials,&QAction::triggered,this,[this] { contextHelp->show("Tutorials"); });
   help->addSeparator();
   auto *toolbar = addToolBar("Standard");
   toolbar->setObjectName("standardToolbar");
   auto add = [this, toolbar](QMenu *menu, const QString &label, QStyle::StandardPixmap icon, const QKeySequence &key, auto callback) {
      auto *action = menu->addAction(standardActionIcon(icon,this), label);
      action->setShortcut(key);
      connect(action, &QAction::triggered, this, callback);
      toolbar->addAction(action);
      editingActions.append(action);
      return action;
   };
   auto *defaultMission=add(file, "&New mission", QStyle::SP_FileIcon, QKeySequence::New, [this] { if (confirmDiscard()) newMission(); });
   defaultMission->setObjectName("loadDefaultMission"); defaultMission->setToolTip("Load the default mission");
   add(file, "&Open script…", QStyle::SP_DialogOpenButton, QKeySequence::Open, [this] {
      const auto path = QFileDialog::getOpenFileName(this, "Open GMAT script", scriptPath, "GMAT scripts (*.script);;All files (*)");
      if (!path.isEmpty()) openMissionFile(path);
   })->setObjectName("openMissionScript");
   auto *openAnother=file->addAction("Open another script window…"); openAnother->setObjectName("openScriptDocument"); openAnother->setShortcut(QKeySequence("Ctrl+Shift+O")); editingActions.append(openAnother);
   connect(openAnother,&QAction::triggered,this,[this] { const auto path=QFileDialog::getOpenFileName(this,"Open another GMAT script",scriptPath,"GMAT scripts (*.script);;All files (*)"); if (!path.isEmpty()) openScriptDocument(path); });
   auto *newScript=file->addAction("New script window"); newScript->setObjectName("newScriptDocument"); newScript->setShortcut(QKeySequence("Ctrl+Shift+N")); editingActions.append(newScript);
   connect(newScript,&QAction::triggered,this,[this] { if (!running) { auto document=createScriptDocument({},{}); document->window->show(); workspace->setActiveSubWindow(document->window); document->editor->setFocus(); updateScriptDocuments(); } });
   auto *reload=file->addAction("Reload selected script…"); reload->setObjectName("reloadScriptDocument"); editingActions.append(reload); connect(reload,&QAction::triggered,this,&MainWindow::reloadScriptDocument);
   auto *closeScript=file->addAction("Close selected script"); closeScript->setObjectName("closeScriptDocument"); closeScript->setShortcut(QKeySequence("Ctrl+W")); editingActions.append(closeScript); connect(closeScript,&QAction::triggered,this,[this] { const auto document=selectedScriptDocument(); if (document && document->window) document->window->close(); });
   recentMenu=file->addMenu("Recent missions"); recentMenu->setObjectName("recentMissionsMenu"); connect(recentMenu,&QMenu::aboutToShow,this,&MainWindow::refreshRecentMenu); refreshRecentMenu();
   add(file, "&Save", QStyle::SP_DialogSaveButton, QKeySequence::Save, [this] { saveScript(); })->setObjectName("saveScript");
   auto *saveAs = file->addAction("Save &As…"); saveAs->setObjectName("saveScriptAs");
   saveAs->setShortcut(QKeySequence::SaveAs);
   editingActions.append(saveAs);
   connect(saveAs, &QAction::triggered, this, [this] { saveScript(true); });
   auto *outputPath=file->addAction("Set output directory…"); outputPath->setObjectName("setOutputPath");
   editingActions.append(outputPath);
   connect(outputPath,&QAction::triggered,this,[this] { openPathSettings(true); });
   file->addSeparator();
   auto *compareFiles=file->addAction("Compare files…"); compareFiles->setObjectName("compareFiles");
   editingActions.append(compareFiles);
   connect(compareFiles,&QAction::triggered,this,[this] { showFileComparison(); });
   file->addSeparator();
   connect(file->addAction("E&xit"), &QAction::triggered, this, &QWidget::close);
   connect(qApp,&QApplication::focusChanged,this,[this](QWidget *,QWidget *focused) {
      // Menus temporarily take focus; keep the editor they were opened from.
      if (!focused || qobject_cast<QMenu *>(focused) || focused==menuBar()) return;
      // QWidget::isAncestorOf stops at an owned dialog's window boundary.
      // Follow ownership so its fields retain their local editing history.
      bool owned=false;
      for (auto *parent=focused;parent;parent=parent->parentWidget())
         if (parent==this) { owned=true; break; }
      editContextTarget=owned ? focused : nullptr;
      if (owned && (qobject_cast<QPlainTextEdit *>(focused) ||
          qobject_cast<QTextEdit *>(focused) || qobject_cast<QLineEdit *>(focused))) textEditTarget=focused;
      else textEditTarget.clear();
   });
   const auto copyResourceSelection=[this] {
      const auto *item=resources->currentItem();
      if (!item || item->data(0,Qt::UserRole).toString().isEmpty()) return;
      const auto name=item->text(0);
      auto *selected=Moderator::Instance()->GetConfiguredObject(name.toStdString());
      ResourceClonePolicy policy=ResourceClonePolicy::Native;
      if (selected && selected->IsOfType("PropSetup")) policy=ResourceClonePolicy::IncludePropagators;
      else if (auto *frame=dynamic_cast<CoordinateSystem *>(selected);frame && frame->IsBuiltIn())
         policy=ResourceClonePolicy::IncludeBuiltInFrames;
      else if (auto *point=dynamic_cast<CalculatedPoint *>(selected);point && point->IsBuiltIn())
         policy=ResourceClonePolicy::IncludeBuiltInPoints;
      else if (auto *body=dynamic_cast<CelestialBody *>(selected);body && !body->IsUserDefined())
         policy=ResourceClonePolicy::IncludeDefaultBodies;
      showCloneResource(name,policy);
   };
   auto editAction = [edit, this, copyResourceSelection](const QString &label, const QKeySequence &key, const char *slot) {
      auto *action = edit->addAction(label); action->setShortcut(key);
      action->setObjectName(QString("edit_")+slot);
      connect(action, &QAction::triggered, this, [this,slot,copyResourceSelection] {
         auto *modal=QApplication::activeModalWidget();
         if (editContextTarget && (!modal || modal==editContextTarget || modal->isAncestorOf(editContextTarget)) &&
             MatrixTableWidget::editFocusedWidget(editContextTarget,slot)) return;
         if (textEditTarget) {
            // A field keeps its own history, including fields in modal editors.
            // Never reuse a target behind an active modal dialog.
            // Calling an editing slot directly can bypass the widget's key
            // event read-only guard. Copy and selection remain available.
            bool writable=true;
            if (auto *line=qobject_cast<QLineEdit *>(textEditTarget.data())) writable=!line->isReadOnly();
            else if (auto *plain=qobject_cast<QPlainTextEdit *>(textEditTarget.data())) writable=!plain->isReadOnly();
            else if (auto *rich=qobject_cast<QTextEdit *>(textEditTarget.data())) writable=!rich->isReadOnly();
            const bool changesText=qstrcmp(slot,"copy") && qstrcmp(slot,"selectAll");
            if (textEditTarget->isEnabled() && (!changesText || writable) &&
                (!modal || modal==textEditTarget || modal->isAncestorOf(textEditTarget)))
               QMetaObject::invokeMethod(textEditTarget,slot,Qt::DirectConnection);
            return;
         }
         if (!modal && !qstrcmp(slot,"copy") && editContextTarget &&
             (editContextTarget==resources || resources->isAncestorOf(editContextTarget))) {
            copyResourceSelection();
            return;
         }
         // GUI Apply records one script edit even when a tree, plot or button
         // has focus. Preserve selected inactive documents; clipboard actions
         // and modal controls must never fall back to the mission source.
         if (modal || (qstrcmp(slot,"undo") && qstrcmp(slot,"redo"))) return;
         const auto document=selectedScriptDocument();
         if (document && document->editor && document->editor->isEnabled() && !document->editor->isReadOnly())
            QMetaObject::invokeMethod(document->editor,slot,Qt::DirectConnection);
      });
      editingActions.append(action);
   };
   editAction("&Undo", QKeySequence::Undo, "undo");
   editAction("&Redo", QKeySequence::Redo, "redo");
   edit->addSeparator();
   editAction("Cu&t", QKeySequence::Cut, "cut");
   editAction("&Copy", QKeySequence::Copy, "copy");
   editAction("&Paste", QKeySequence::Paste, "paste");
   editAction("Select &All", QKeySequence::SelectAll, "selectAll");
   edit->addSeparator();
   auto selectedEditor=[this]() -> ScriptEditor * {
      if (QApplication::activeModalWidget()) return nullptr;
      auto *child=workspace->activeSubWindow();
      return child ? dynamic_cast<ScriptEditor *>(child->widget()) : nullptr;
   };
   QList<QAction *> blockActions;
   auto blockAction=[&](const QString &label,const char *name,const QString &key,auto operation) {
      auto *action=edit->addAction(label); action->setObjectName(name); action->setShortcut(QKeySequence(key));
      connect(action,&QAction::triggered,this,[selectedEditor,operation] {
         if (auto *source=selectedEditor()) if (!source->isReadOnly()) (source->*operation)();
      });
      blockActions.append(action); editingActions.append(action);
   };
   blockAction("Comment", "scriptComment", "Ctrl+R", &ScriptEditor::commentSelection);
   blockAction("Uncomment", "scriptUncomment", "Ctrl+T", &ScriptEditor::uncommentSelection);
   blockAction("Indent more", "scriptIndent", "Ctrl+I", &ScriptEditor::indentSelection);
   blockAction("Indent less", "scriptUnindent", "Ctrl+Shift+I", &ScriptEditor::unindentSelection);
   auto *lineNumbers=edit->addAction("Show line numbers"); lineNumbers->setObjectName("scriptLineNumbers");
   lineNumbers->setCheckable(true); lineNumbers->setChecked(true); editingActions.append(lineNumbers);
   connect(lineNumbers,&QAction::triggered,this,[selectedEditor](bool visible) {
      if (auto *source=selectedEditor()) source->setLineNumbersVisible(visible);
   });
   const auto updateBlockActions=[this,selectedEditor,blockActions,lineNumbers] {
      auto *source=selectedEditor();
      for (auto *action:blockActions) action->setEnabled(source && !source->isReadOnly() && !running);
      lineNumbers->setEnabled(source && !running);
      if (source) lineNumbers->setChecked(source->lineNumbersVisible());
   };
   connect(workspace,&QMdiArea::subWindowActivated,this,[updateBlockActions](QMdiSubWindow *) { updateBlockActions(); });
   connect(qApp,&QApplication::focusChanged,this,[updateBlockActions](QWidget *,QWidget *) { updateBlockActions(); });
   connect(edit,&QMenu::aboutToShow,this,updateBlockActions);
   updateBlockActions();
   edit->addSeparator();
   auto searchAction=[&](const QString &label,const QString &name,QKeySequence key,auto callback) {
      auto *action=edit->addAction(label); action->setObjectName(name); action->setShortcut(key);
      connect(action,&QAction::triggered,this,[this,callback] {
         if (QApplication::activeModalWidget()) return;
         if (auto *child=workspace->activeSubWindow()) {
            auto *report=dynamic_cast<ReportViewer *>(child->widget());
            // Comparison results embed the same read-only report viewer.
            if (!report) for (auto *widget:child->widget()->findChildren<QWidget *>())
               if ((report=dynamic_cast<ReportViewer *>(widget))) break;
            if (report) { callback(report->searchDialog()); return; }
         }
         const auto document=selectedScriptDocument(); if (!document || !document->window) return;
         if (document->window->isMinimized() || !document->window->isVisible()) document->window->showNormal();
         workspace->setActiveSubWindow(document->window); callback(document->search);
      });
   };
   searchAction("&Find…","scriptFind",QKeySequence::Find,[](FindReplaceDialog *search) { search->openSearch(); });
   searchAction("&Replace…","scriptReplace",QKeySequence::Replace,[](FindReplaceDialog *search) { search->openSearch(); });
   searchAction("Find next","scriptFindNext",QKeySequence::FindNext,[](FindReplaceDialog *search) { search->findNext(); });
   searchAction("Find previous","scriptFindPrevious",QKeySequence::FindPrevious,[](FindReplaceDialog *search) { search->findNext(true); });
   auto *goToLine=edit->addAction("Go to line…"); goToLine->setObjectName("scriptGoToLine"); goToLine->setShortcut(QKeySequence("Ctrl+L"));
   connect(goToLine,&QAction::triggered,this,[this] {
      if (QApplication::activeModalWidget()) return;
      const auto document=selectedScriptDocument(); if (!document || !document->window) return;
      if (document->window->isMinimized() || !document->window->isVisible()) document->window->showNormal();
      workspace->setActiveSubWindow(document->window);
      auto *editor=document->editor.data(); bool accepted=false;
      const int line=QInputDialog::getInt(this,"Go to line","Line number",editor->textCursor().blockNumber()+1,
         1,editor->document()->blockCount(),1,&accepted);
      if (accepted) {
         editor->setTextCursor(QTextCursor(editor->document()->findBlockByNumber(line-1)));
         editor->centerCursor(); editor->setFocus();
      }
   });

   edit->addSeparator();
   auto *paths=edit->addAction("Set paths…"); paths->setObjectName("setPaths"); editingActions.append(paths);
   connect(paths,&QAction::triggered,this,&MainWindow::showPathSettings);
   auto *create=edit->addAction("New &resource…");
   create->setObjectName("createResource"); editingActions.append(create);
   connect(create,&QAction::triggered,this,[this] { showCreateResource(); });
   auto *satellite=edit->addAction("Import satellite…"); satellite->setObjectName("importSatelliteCatalog"); editingActions.append(satellite);
   connect(satellite,&QAction::triggered,this,&MainWindow::showImportSatellite);
   auto *spaceTrackAccount=edit->addAction("Space-Track account…");spaceTrackAccount->setObjectName("spaceTrackAccount");
   connect(spaceTrackAccount,&QAction::triggered,this,[this] {
      SpaceTrackAccountDialog dialog(SpaceTrackAccount::instance(),this);dialog.exec();
   });
   auto *clone=new QAction("Clone resource…",this); clone->setObjectName("cloneResource");
   clone->setShortcut(QKeySequence("Ctrl+Shift+C")); clone->setShortcutContext(Qt::WidgetWithChildrenShortcut);
   resources->addAction(clone); editingActions.append(clone);
   connect(clone,&QAction::triggered,this,[this] {
      const auto *item=resources->currentItem();
      showCloneResource(item && !item->data(0,Qt::UserRole).toString().isEmpty() ? item->text(0) : QString());
   });
   auto *rename=edit->addAction("Rename resource…"); rename->setObjectName("renameResource");
   rename->setShortcut(QKeySequence("F2")); rename->setShortcutContext(Qt::WidgetWithChildrenShortcut);
   resources->addAction(rename); editingActions.append(rename);
   connect(rename,&QAction::triggered,this,[this] {
      const auto *item=resources->currentItem();
      showRenameResource(item && !item->data(0,Qt::UserRole).toString().isEmpty() ? item->text(0) : QString());
   });
   auto *convert=edit->addAction("Convert OpenFrames views for Qt");
   convert->setObjectName("convertOpenFramesViews"); editingActions.append(convert);
   connect(convert,&QAction::triggered,this,[this] { convertOpenFramesScript(); });
   resources->setContextMenuPolicy(Qt::CustomContextMenu);
   connect(resources,&QTreeWidget::customContextMenuRequested,this,[this,create](const QPoint &position) {
      auto *item=resources->itemAt(position);
      if (item && item->data(0,Qt::UserRole+2).toString()=="matlab-interface") {
         bool open=false,close=false,configure=false;
         {
            QMenu menu(this);menu.setObjectName("resourceContextMenu");
            auto *start=menu.addAction("Open");start->setObjectName("openMatlabInterface");start->setEnabled(ready && !running);
            auto *stop=menu.addAction("Close");stop->setObjectName("closeMatlabInterface");stop->setEnabled(ready && !running);
            menu.addSeparator();
            auto *mode=menu.addAction("Engine mode…");mode->setObjectName("configureMatlabMode");mode->setEnabled(ready && !running);
            const auto *chosen=menu.exec(resources->viewport()->mapToGlobal(position));
            open=chosen==start;close=chosen==stop;configure=chosen==mode;
         }
         if (open || close) setMatlabConnection(open);
         else if (configure) showMatlabMode();
         return;
      }
      const QString name=item && !item->data(0,Qt::UserRole).toString().isEmpty() ? item->text(0) : QString();
      const QString snapshot=builtScript;
      auto *selected=name.isEmpty() ? nullptr : Moderator::Instance()->GetConfiguredObject(name.toStdString());
      auto *body=dynamic_cast<CelestialBody *>(selected);
      enum class Operation { None,Create,ImportSatellite,Open,Close,Clone,ClonePropagator,CopyFrame,CopyPoint,CopyBody,Rename,Delete }; Operation operation=Operation::None; QString type;
      {
         QMenu menu(this); menu.setObjectName("resourceContextMenu");
         QAction *open=nullptr,*close=nullptr;
         if (!name.isEmpty()) {
            open=menu.addAction("Open"); open->setObjectName("openResource");
            open->setEnabled(ready && !running && modelValid && editor->toPlainText()==builtScript);
            close=menu.addAction("Close"); close->setObjectName("closeResource");
            bool opened=false;
            for (auto *child:workspace->subWindowList()) if (child->property("resourceName").toString()==name) opened=true;
            close->setEnabled(opened); menu.addSeparator();
         }
         auto *category=item;
         while (category && !category->data(0,Qt::UserRole+1).isValid()) category=category->parent();
         QAction *import=nullptr;
         if (category && category->data(0,Qt::UserRole+1).toUInt()==Gmat::SPACECRAFT) {
            import=menu.addAction("Import from catalog or file…");
            import->setObjectName("importSatelliteFromSpacecraft");
            import->setEnabled(ready && !running && modelValid && editor->toPlainText()==builtScript);
         }
         if (category) {
            const auto group=category->data(0,Qt::UserRole+1).toUInt();
            QStringList types;
            if (body) {
               const auto bodyType=body->GetTypeName();
               if (bodyType=="Star") types={"Planet","Comet","Asteroid"};
               else if (bodyType=="Planet" || bodyType=="Moon") types={"Moon"};
               else if (bodyType=="Comet") types={"Comet"};
               else if (bodyType=="Asteroid") types={"Asteroid"};
            }
            else if (group==Gmat::PARAMETER) types={"Variable","Array","String"};
            else if (group==Gmat::GROUND_STATION) types={"GroundStation"};
            else for (const auto &type:Moderator::Instance()->GetListOfViewableItems(group)) types.append(QString::fromStdString(type));
            // Smoother is registered in its own factory but displayed with solvers.
            if (group==Gmat::SOLVER) types.append("Smoother");
            const auto available=creatableResourceTypes();
            types.removeDuplicates(); types.sort();
            for (const auto &type:types) if (available.contains(type)) {
               auto *add=menu.addAction("Add "+type+"…"); add->setObjectName("addResource_"+type); add->setData(type);
               add->setEnabled(create->isEnabled());
            }
            if (menu.actions().isEmpty()) { auto *unavailable=menu.addAction("No resource types available"); unavailable->setEnabled(false); }
         } else {
            auto *generic=menu.addAction(create->text()); generic->setObjectName("createResource"); generic->setEnabled(create->isEnabled());
         }
         menu.addSeparator();
         auto *clone=menu.addAction("Clone resource…"); clone->setObjectName("cloneResource");
         clone->setEnabled(ready && !running && modelValid && editor->toPlainText()==builtScript && resourceCanBeCloned(selected));
         QAction *clonePropagator=nullptr;
         if (selected && selected->IsOfType("PropSetup")) {
            clonePropagator=menu.addAction("Clone propagator…"); clonePropagator->setObjectName("clonePropagator");
            clonePropagator->setEnabled(ready && !running && modelValid && editor->toPlainText()==builtScript && resourceCanBeCloned(selected,ResourceClonePolicy::IncludePropagators));
         }
         QAction *copyFrame=nullptr;
         if (auto *frame=dynamic_cast<CoordinateSystem *>(selected);frame && frame->IsBuiltIn()) {
            copyFrame=menu.addAction("Copy coordinate system…"); copyFrame->setObjectName("copyCoordinateSystem");
            copyFrame->setEnabled(ready && !running && modelValid && editor->toPlainText()==builtScript && resourceCanBeCloned(selected,ResourceClonePolicy::IncludeBuiltInFrames));
         }
         QAction *copyPoint=nullptr;
         if (auto *point=dynamic_cast<CalculatedPoint *>(selected);point && point->IsBuiltIn()) {
            copyPoint=menu.addAction("Copy calculated point…"); copyPoint->setObjectName("copyCalculatedPoint");
            copyPoint->setEnabled(ready && !running && modelValid && editor->toPlainText()==builtScript && resourceCanBeCloned(selected,ResourceClonePolicy::IncludeBuiltInPoints));
         }
         QAction *copyBody=nullptr;
         if (body && !body->IsUserDefined()) {
            copyBody=menu.addAction("Copy celestial body…"); copyBody->setObjectName("copyCelestialBody");
            copyBody->setEnabled(ready && !running && modelValid && editor->toPlainText()==builtScript && resourceCanBeCloned(selected,ResourceClonePolicy::IncludeDefaultBodies));
         }
         auto *rename=menu.addAction("Rename resource…"); rename->setObjectName("renameResource");
         rename->setEnabled(ready && !running && modelValid && editor->toPlainText()==builtScript && resourceCanBeRenamed(selected));
         QAction *remove=nullptr;
         auto *coordinate=dynamic_cast<CoordinateSystem *>(selected);
         if ((!body || body->IsUserDefined()) && (!coordinate || !coordinate->IsBuiltIn())) {
            remove=menu.addAction("Delete resource…");
            remove->setEnabled(ready && !running && modelValid && selected && !selected->IsOfType("SolarSystem"));
         }
         const auto *chosen=menu.exec(resources->viewport()->mapToGlobal(position));
         if (chosen && chosen==open) operation=Operation::Open;
         else if (chosen && chosen==close) operation=Operation::Close;
         else if (import && chosen==import) operation=Operation::ImportSatellite;
         else if (chosen && (chosen->objectName().startsWith("addResource_") || chosen->objectName()=="createResource")) { operation=Operation::Create; type=chosen->data().toString(); }
         else if (chosen==clone) operation=Operation::Clone;
         else if (clonePropagator && chosen==clonePropagator) operation=Operation::ClonePropagator;
         else if (copyFrame && chosen==copyFrame) operation=Operation::CopyFrame;
         else if (copyPoint && chosen==copyPoint) operation=Operation::CopyPoint;
         else if (copyBody && chosen==copyBody) operation=Operation::CopyBody;
         else if (chosen==rename) operation=Operation::Rename;
         else if (chosen && chosen==remove) operation=Operation::Delete;
      } // Destroy the popup before opening another modal surface; retain values only.
      if (operation==Operation::Create) showCreateResource(type,body ? name : QString());
      else if (operation==Operation::ImportSatellite) showImportSatellite();
      else if (operation==Operation::Open) {
         const auto found=resources->findItems(name,Qt::MatchExactly|Qt::MatchRecursive);
         if (found.size()==1) { resources->setCurrentItem(found.first()); resources->itemDoubleClicked(found.first(),0); }
      } else if (operation==Operation::Close) {
         for (auto *child:workspace->subWindowList()) if (child->property("resourceName").toString()==name) child->close();
      }
      else if (operation==Operation::Clone) showCloneResource(name);
      else if (operation==Operation::ClonePropagator) showCloneResource(name,ResourceClonePolicy::IncludePropagators);
      else if (operation==Operation::CopyFrame) showCloneResource(name,ResourceClonePolicy::IncludeBuiltInFrames);
      else if (operation==Operation::CopyPoint) showCloneResource(name,ResourceClonePolicy::IncludeBuiltInPoints);
      else if (operation==Operation::CopyBody) showCloneResource(name,ResourceClonePolicy::IncludeDefaultBodies);
      else if (operation==Operation::Rename) showRenameResource(name);
      else if (operation==Operation::Delete &&
          QMessageBox::question(this,"Delete resource","Delete "+name+" from this mission?",
             QMessageBox::Yes|QMessageBox::Cancel,QMessageBox::Cancel)==QMessageBox::Yes) {
         const auto error=body ? deleteUserDefinedBody(name,snapshot) : deleteResource(name,snapshot);
         if (!error.isEmpty()) QMessageBox::warning(this,"Cannot delete resource",error);
      }
   });
   view->addAction(navigation->toggleViewAction());
   view->addAction(console->toggleViewAction());
   view->addAction(missionNavigation->detachAction());
   toolbar->addSeparator();
   add(run, "&Build script", QStyle::SP_BrowserReload, QKeySequence("F7"), [this] { buildScript(); });
   runAction = add(run, "&Run mission", QStyle::SP_MediaPlay, QKeySequence("F5"), [this] {
      if (paused) resumeMission(); else runMission();
   });
   runAction->setObjectName("runMission");
   editingActions.removeOne(runAction);
   pauseAction = add(run, "&Pause", QStyle::SP_MediaPause, QKeySequence("F6"), [this] { pauseMission(); });
   pauseAction->setObjectName("pauseMission");
   editingActions.removeOne(pauseAction);
   stopAction = add(run, "&Stop", QStyle::SP_MediaStop, QKeySequence("Shift+F5"), [this] { stopMission(); });
   stopAction->setObjectName("stopMission");
   editingActions.removeOne(stopAction);
   auto *debug=add(run,"Debug mission…",QStyle::SP_MediaPlay,QKeySequence("Ctrl+F5"),[this] { debugMission(); }); debug->setObjectName("debugMission");
   // A bug pictogram distinguishes Debug from Run even without a theme icon.
   QPixmap bug(32,32); bug.fill(Qt::transparent);
   {
      QPainter painter(&bug); painter.setRenderHint(QPainter::Antialiasing);
      painter.setPen(QPen(palette().buttonText().color(),2.5,Qt::SolidLine,Qt::RoundCap));
      for (int y:{14,20,26}) { painter.drawLine(5,y-2,11,y); painter.drawLine(21,y,27,y-2); }
      painter.drawLine(12,7,9,3); painter.drawLine(20,7,23,3);
      painter.setBrush(palette().buttonText()); painter.drawEllipse(QRectF(12,5,8,8));
      painter.setBrush(QColor(230,150,40)); painter.drawEllipse(QRectF(10,10,12,19));
      painter.drawLine(16,12,16,27);
   }
   debug->setIcon(QIcon(bug));
   toolbar->addSeparator();
   plotPlayback=new PlotPlaybackControls(*plots,toolbar);
   toolbar->addWidget(plotPlayback);
   stepAction=run->addAction("Step command"); stepAction->setObjectName("stepMission"); stepAction->setShortcut(QKeySequence("F10")); stepAction->setShortcutContext(Qt::ApplicationShortcut);
   connect(stepAction,&QAction::triggered,this,[this] { stepMission(); });
   auto *clearBreakpoints=run->addAction("Clear breakpoints"); clearBreakpoints->setObjectName("clearBreakpoints"); editingActions.append(clearBreakpoints);
   connect(clearBreakpoints,&QAction::triggered,this,[this] { breakpoints.clear(); refreshBreakpoints(); });
   run->addSeparator();
   auto *folder=run->addAction("Run scripts from folder…"); folder->setObjectName("runScriptFolder"); editingActions.append(folder);
   connect(folder,&QAction::triggered,this,[this] {
      FolderRunDialog dialog(QString::fromStdString(FileManager::Instance()->GetFullPathname("OUTPUT_PATH")),
         [this](const FolderRunOptions &options,QtPlotReceiver &views,const std::atomic_bool &cancel,const auto &progress) { return runFolderScripts(options,views,cancel,progress); },
         [this] { stopMission(); },this); dialog.exec();
   });
   auto *activate=run->addAction("Make selected script active"); activate->setObjectName("activateScriptDocument"); activate->setShortcut(QKeySequence("Ctrl+Alt+F7")); editingActions.append(activate);
   connect(activate,&QAction::triggered,this,[this] { activateScriptDocument(selectedScriptDocument()); });
   auto *saveBuild=run->addAction("Save and build script"); saveBuild->setObjectName("saveBuildScript");
   saveBuild->setShortcut(QKeySequence("Ctrl+Shift+F7")); editingActions.append(saveBuild);
   connect(saveBuild,&QAction::triggered,this,[this] { saveAndBuildScript(false); });
   auto *saveRun=run->addAction("Save, build and run mission"); saveRun->setObjectName("saveRunMission");
   saveRun->setShortcut(QKeySequence("Ctrl+Shift+F5")); editingActions.append(saveRun);
   connect(saveRun,&QAction::triggered,this,[this] { saveAndBuildScript(true); });
   auto *summary=run->addAction("Mission summary…"); summary->setObjectName("missionSummary"); editingActions.append(summary);
   connect(summary,&QAction::triggered,this,[this] { showSummary(); });
   setRunning(false);
   windows->setObjectName("windowMenu");
   connect(windows,&QMenu::aboutToShow,this,[this,windows] {
      windows->clear();
      auto action=[windows](const QString &label,const QString &name) {
         auto *result=windows->addAction(label); result->setObjectName(name); return result;
      };
      connect(action("Close current window","closeCurrentWindow"),&QAction::triggered,workspace,&QMdiArea::closeActiveSubWindow);
      connect(action("Close all windows","closeAllWindows"),&QAction::triggered,workspace,&QMdiArea::closeAllSubWindows);
      windows->addSeparator();
      connect(action("&Tile","tileWindows"),&QAction::triggered,this,[this] { tileWorkspaceWindows(workspace); });
      connect(action("Tile vertically","tileWindowsVertically"),&QAction::triggered,this,[this] { tileWorkspaceWindows(workspace); });
      connect(action("Tile horizontally","tileWindowsHorizontally"),&QAction::triggered,this,[this] { tileWorkspaceWindows(workspace,1); });
      connect(action("Maximum tile columns…","maximumTileColumns"),&QAction::triggered,this,[this] {
         bool accepted=false;
         const int columns=QInputDialog::getInt(this,"Window tiling","Maximum side-by-side windows",
            workspaceColumnLimit(),1,std::numeric_limits<int>::max(),1,&accepted);
         if (accepted) {
            QSettings().setValue("Workspace/maximumColumns",columns);
            tileWorkspaceWindows(workspace);
         }
      });
      connect(action("&Cascade","cascadeWindows"),&QAction::triggered,workspace,&QMdiArea::cascadeSubWindows);
      connect(action("&Next window","nextWindow"),&QAction::triggered,workspace,&QMdiArea::activateNextSubWindow);
      connect(action("&Previous window","previousWindow"),&QAction::triggered,workspace,&QMdiArea::activatePreviousSubWindow);
      windows->addSeparator();
      for (auto *child:workspace->subWindowList()) {
         if (!child->isVisible()) continue;
         auto *action=windows->addAction(child->windowTitle().replace("&","&&"));
         action->setObjectName("windowEntry"); action->setCheckable(true);
         action->setChecked(child==workspace->activeSubWindow());
         action->setData(child->windowTitle());
         const QPointer<QMdiSubWindow> guarded=child;
         connect(action,&QAction::triggered,this,[this,guarded] {
            if (!guarded) return;
            if (guarded->property("configurationPanel").toBool()) keepWorkspaceWindowReachable(workspace,guarded);
            activateWorkspaceWindow(workspace,guarded);
         });
      }
   });
   auto *welcomeAction=help->addAction("Welcome…"); welcomeAction->setObjectName("showWelcome"); editingActions.append(welcomeAction); connect(welcomeAction,&QAction::triggered,this,[this] { showWelcome(); });
   auto *about=help->addAction("&About GMAT"); about->setObjectName("aboutGMAT");
   connect(about, &QAction::triggered, this, [this] {
      AboutDialog dialog(QString::fromStdString(FileManager::Instance()->GetRootPath()),this); dialog.exec();
   });
   auto *wiki=help->addAction("GMAT project wiki"); wiki->setObjectName("gmatWikiHelp");
   connect(wiki,&QAction::triggered,this,[] { QDesktopServices::openUrl(QUrl("https://gmat.atlassian.net/wiki/spaces/GW/overview")); });
   auto *forum=help->addAction("GMAT community forum"); forum->setObjectName("gmatForumHelp");
   connect(forum,&QAction::triggered,this,[] { QDesktopServices::openUrl(QUrl("https://github.com/nasa/GMAT/discussions")); });
   auto *project=help->addAction("GMAT project website"); project->setObjectName("gmatProjectHelp");
   connect(project,&QAction::triggered,this,[] { QDesktopServices::openUrl(QUrl("https://sourceforge.net/projects/gmat/")); });
   auto *issue=help->addAction("Report An Issue"); issue->setObjectName("gmatIssueHelp");
   connect(issue,&QAction::triggered,this,[] { QDesktopServices::openUrl(QUrl("https://gmat.atlassian.net/browse/GMT/issues/?filter=allissues")); });
   auto *feedback=help->addAction("Provide Feedback"); feedback->setObjectName("gmatFeedbackHelp");
   connect(feedback,&QAction::triggered,this,[] { QDesktopServices::openUrl(QUrl("mailto:gmat-developers@lists.sourceforge.net?subject=GMAT%20Feedback")); });
   // Keep document/help actions available in an optional toolbar row.
   addToolBarBreak();
   auto *documents=addToolBar("Documents and help"); documents->setObjectName("documentToolbar");
   documents->hide();
   auto expose=[this,documents](QAction *action,const QString &icon,QStyle::StandardPixmap fallback) {
      action->setIcon(QIcon::fromTheme(icon,style()->standardIcon(fallback))); documents->addAction(action);
   };
   expose(newScript,"document-new",QStyle::SP_FileIcon);
   documents->addSeparator();
   expose(findChild<QAction *>("edit_cut"),"edit-cut",QStyle::SP_TrashIcon);
   expose(findChild<QAction *>("edit_copy"),"edit-copy",QStyle::SP_FileIcon);
   expose(findChild<QAction *>("edit_paste"),"edit-paste",QStyle::SP_DialogOpenButton);
   documents->addSeparator();
   auto *closeCurrent=documents->addAction(standardActionIcon(QStyle::SP_TitleBarCloseButton,this),"Close current window"); closeCurrent->setObjectName("toolbarCloseCurrent");
   connect(closeCurrent,&QAction::triggered,workspace,&QMdiArea::closeActiveSubWindow);
   auto *closeAll=documents->addAction(style()->standardIcon(QStyle::SP_DialogCloseButton),"Close all windows"); closeAll->setObjectName("toolbarCloseAll");
   connect(closeAll,&QAction::triggered,workspace,&QMdiArea::closeAllSubWindows);
   editingActions.append(closeCurrent); editingActions.append(closeAll);
   documents->addSeparator();
   expose(about,"help-about",QStyle::SP_MessageBoxInformation);
   expose(wiki,"help-browser",QStyle::SP_DialogHelpButton);
   auto *capabilities=help->addAction("Available engine types…");
   capabilities->setObjectName("engineCapabilities");
   connect(capabilities,&QAction::triggered,this,[this] {
      QDialog dialog(this); dialog.setWindowTitle("Available engine types");
      auto *layout=new QVBoxLayout(&dialog);
      auto *description=new QLabel("These types are registered by this runtime and its loaded plugins. They are available to scripts; some properties still require the script editor. OpenFrames viewer definitions can be converted from the Edit menu. wx-only plugin panels are not loaded by Qt.",&dialog);
      description->setWordWrap(true); layout->addWidget(description);
      auto *types=new QPlainTextEdit(availableEngineTypes().join('\n'),&dialog); types->setReadOnly(true); layout->addWidget(types);
      auto *buttons=new QDialogButtonBox(QDialogButtonBox::Close,&dialog); layout->addWidget(buttons);
      connect(buttons,&QDialogButtonBox::rejected,&dialog,&QDialog::reject);
      dialog.resize(650,550); dialog.exec();
   });
   connect(resources, &QTreeWidget::itemDoubleClicked, this, [this](QTreeWidgetItem *item, int) {
      if (!ready || running) return;
      if (item->data(0,Qt::UserRole+2).toString()=="matlab-interface") { setMatlabConnection(true);return; }
      if (item->data(0, Qt::UserRole).toString().isEmpty()) return;
      auto *object = Moderator::Instance()->GetConfiguredObject(item->text(0).toStdString());
      if (!object) return;
      if (!modelValid || editor->toPlainText() != builtScript) {
         statusBar()->showMessage("Build the edited script before opening a resource panel");
         return;
      }
      const QString name = item->text(0);
      const QString snapshot = builtScript;
      for (auto *child:workspace->subWindowList()) {
         if (child->property("resourceName").toString()!=name) continue;
         auto *panel=dynamic_cast<EditablePanel *>(child->widget());
         if (!panel) continue;
         if (child->property("sourceScript").toString()==snapshot || panel->hasUnappliedInput()) {
            if (child->isMinimized()) child->showNormal();
            workspace->setActiveSubWindow(child);
            keepWorkspaceWindowReachable(workspace,child);
            child->raise(); panel->setFocus();
            if (child->property("sourceScript").toString()!=snapshot)
               statusBar()->showMessage("This panel has changes from an older mission. Close and discard them before reopening.");
            return;
         }
         child->close();
      }
      auto *panel=makeResourcePanel(*object,snapshot);
      auto *child = new EditorSubWindow;
      child->setWidget(panel);
      workspace->addSubWindow(child);
      child->setAttribute(Qt::WA_DeleteOnClose);
      child->setProperty("configurationPanel", true);
      child->setProperty("resourceName",name);
      child->setProperty("sourceScript",snapshot);
      child->setWindowTitle(name); child->resize(680,(object->GetTypeName()=="Variable" || object->GetTypeName()=="String") ? 240 : 540); showNewWorkspaceWindow(workspace,child);
      workspace->setActiveSubWindow(child);
      child->raise(); panel->setFocus();
   });
   QSettings settings;
   restoreGeometry(settings.value("geometry").toByteArray());
   restoreState(settings.value("windowState").toByteArray());
   missionNavigation->restorePlacement();
   updateTitle();
}

EditablePanel *MainWindow::makeResourcePanel(GmatBase &object,const QString &snapshot)
{
   const auto name=QString::fromStdString(object.GetName());
   const auto apply=[this,name,snapshot](const QMap<QString,QString> &changes) {
      return applyResourceChanges(name,changes,snapshot);
   };
   EditablePanel *panel;
   if (auto *system=dynamic_cast<SolarSystem *>(&object)) panel=new SolarSystemPanel(*system,apply);
   else if (auto *body=dynamic_cast<CelestialBody *>(&object)) panel=new CelestialBodyPanel(*body,apply);
   else panel=new ResourceEditor(object,apply,nullptr,snapshot);
   if (auto *buttons=panel->findChild<QDialogButtonBox *>()) {
      if (auto *button=buttons->button(QDialogButtonBox::Apply)) button->setObjectName("applyPanel");
      if (auto *button=buttons->button(QDialogButtonBox::Close)) button->setObjectName("closePanel");
      panel->addOkCancelActions(*buttons);
   }
   panel->onApplied=[this] { refreshAppliedResourcePanels(); };
   contextHelp->attach(panel,object.IsOfType("CelestialBody") ? "CelestialBody" : QString::fromStdString(object.GetTypeName()));
   return panel;
}

void MainWindow::refreshAppliedResourcePanels()
{
   for (auto *child:workspace->subWindowList()) {
      const auto name=child->property("resourceName").toString();
      auto *old=dynamic_cast<EditablePanel *>(child->widget());
      if (name.isEmpty() || !old || old->hasUnappliedInput() || child->property("sourceScript").toString()==builtScript) continue;
      auto *object=Moderator::Instance()->GetConfiguredObject(name.toStdString());
      if (!object) continue;
      EditablePanel *replacement;
      try { replacement=makeResourcePanel(*object,builtScript); }
      catch (BaseException &error) {
         messages->appendPlainText(QString::fromStdString(error.GetFullMessage()));
         statusBar()->showMessage("Changes applied; close and reopen "+name+" to refresh its controls"); continue;
      } catch (const std::exception &error) {
         messages->appendPlainText(QString::fromUtf8(error.what()));
         statusBar()->showMessage("Changes applied; close and reopen "+name+" to refresh its controls"); continue;
      }
      // Preserve the visible page, search, adjusted columns and table position.
      for (auto *tabs:old->findChildren<QTabWidget *>()) if (!tabs->objectName().isEmpty())
         if (auto *fresh=replacement->findChild<QTabWidget *>(tabs->objectName())) fresh->setCurrentIndex(tabs->currentIndex());
      for (auto *tabs:old->findChildren<QTabBar *>()) if (!tabs->objectName().isEmpty())
         if (auto *fresh=replacement->findChild<QTabBar *>(tabs->objectName())) fresh->setCurrentIndex(tabs->currentIndex());
      if (auto *filter=old->findChild<QLineEdit *>("propertyFilter"))
         if (auto *fresh=replacement->findChild<QLineEdit *>("propertyFilter")) fresh->setText(filter->text());
      for (auto *table:old->findChildren<QTableWidget *>()) if (!table->objectName().isEmpty())
         if (auto *fresh=replacement->findChild<QTableWidget *>(table->objectName())) {
            for (int c=0;c<qMin(table->columnCount(),fresh->columnCount());++c) fresh->setColumnWidth(c,table->columnWidth(c));
            if (table->currentRow()>=0 && table->currentRow()<fresh->rowCount()) fresh->setCurrentCell(table->currentRow(),qMax(0,table->currentColumn()));
            fresh->verticalScrollBar()->setValue(table->verticalScrollBar()->value());
         }
      const auto *focus=QApplication::focusWidget();
      const bool focused=focus && (focus==old || old->isAncestorOf(focus));
      const auto focusName=focused ? focus->objectName() : QString();
      child->setWidget(replacement); child->setProperty("sourceScript",builtScript);
      old->hide(); old->deleteLater(); replacement->show();
      if (focused) {
         auto *target=focusName.isEmpty() ? nullptr : replacement->findChild<QWidget *>(focusName);
         (target ? target : replacement)->setFocus();
      }
   }
}

void MainWindow::showFileComparison(const QString &baseline)
{
   if (running) { statusBar()->showMessage("Wait until the mission stops before comparing its output files"); return; }
   auto *panel=new ComparisonPanel(baseline);
   auto *child=workspace->addSubWindow(panel); child->setAttribute(Qt::WA_DeleteOnClose);
   child->setWindowTitle("Compare files");
   child->resize(qBound(600,workspace->width(),980),qBound(480,workspace->height(),780)); showNewWorkspaceWindow(workspace,child);
}
MainWindow::~MainWindow()
{
   disconnect(workspace,nullptr,this,nullptr);
   disconnect(qApp,nullptr,this,nullptr);
   for (const auto &document:scriptDocuments) if (document->editor) disconnect(document->editor->document(),nullptr,this,nullptr);
   for (const auto &document:scriptDocuments) if (auto *window=dynamic_cast<ScriptSubWindow *>(document->window.data())) window->mayClose={};
   plots->changed = {};
   plots->replayChanged = {};
   plotPlayback->stop();
   // Resource forms own clones whose virtual destructors live in plugins.
   // Destroy them while those DLLs are still loaded, before Finalize unloads
   // plugins. QObject's normal child teardown happens after this destructor.
   plots->clear();
   for (auto *child:workspace->subWindowList()) delete child;
   Moderator::SetUiInterpreter(nullptr);
   if (ready) Moderator::Instance()->Finalize();
   ListenerManagerInterface::SetListenerManager(nullptr);
   PlotInterface::SetPlotReceiver(nullptr);
   MessageInterface::SetMessageReceiver(nullptr);
}
bool MainWindow::initialize(const QString &startup)
{
   const auto compatibilityError=qtStartupCompatibilityError(startup);
   if (!compatibilityError.isEmpty()) {
      messages->appendPlainText(compatibilityError);
      statusBar()->showMessage("Runtime initialization failed");
      return false;
   }
   receiver = std::make_unique<QtMessageReceiver>();
   receiver->SetMessageCallback(this, [this](const QString &text) {
      messages->moveCursor(QTextCursor::End); messages->insertPlainText(text);
      if (folderMessages) *folderMessages+=text;
   });
   MessageInterface::SetMessageReceiver(receiver.get());
   PlotInterface::SetPlotReceiver(plots.get());
   ListenerManagerInterface::SetListenerManager(solverListeners.get());
   try {
      startupDirectory = QFileInfo(startup).absolutePath();
      startupFile = QFileInfo(startup).absoluteFilePath();
      // FileManager's default executable name is GMAT.exe. Supply the Qt
      // runtime explicitly so Linux paths do not depend on the working directory.
      QString runtimeName="GmatQt";
#ifdef Q_OS_WIN
      runtimeName+=".exe";
#endif
      QString runtime=QDir(QCoreApplication::applicationDirPath()).filePath(runtimeName);
      if (!QFileInfo::exists(runtime)) runtime=QDir::current().filePath(runtimeName);
      if (!QFileInfo::exists(runtime)) runtime=QCoreApplication::applicationFilePath();
      FileManager::Instance()->SetBinDirectory(QFileInfo(runtime).fileName().toStdString(),runtime.toStdString());
      ready = Moderator::Instance()->Initialize(startup.toStdString(), true);
      if (ready) {
         QStringList keywords;
         for (const auto &word:Moderator::Instance()->GetListOfAllFactoryItems()) keywords.append(QString::fromStdString(word));
         static_cast<ScriptEditor *>(editor)->setKeywords(keywords);
         interpreter = std::make_unique<QtInterpreter>();
         Moderator::SetUiInterpreter(interpreter.get());
         newMission();
      }
   } catch (BaseException &error) { messages->appendPlainText(QString::fromStdString(error.GetFullMessage())); }
   statusBar()->showMessage(ready ? "Ready" : "Runtime initialization failed");
   return ready;
}
void MainWindow::newMission()
{
   if (!ready || running) return;
   ++modelGeneration; summaryAvailable=false;
   scriptPath.clear();
   setScriptDirectory();
   plots->cameraSettings.clear();
   plots->clear(true);
   Moderator::Instance()->LoadDefaultMission();
   editor->setPlainText(qtConfiguredScript());
   builtScript = editor->toPlainText(); modelValid = true;
   scriptPath.clear(); activeDocument->path.clear(); activeDocument->savedText=editor->toPlainText(); editor->document()->setModified(false); refreshTrees(); updateTitle();
   activeDocument->window->show(); workspace->setActiveSubWindow(activeDocument->window); editor->setFocus();
}
bool MainWindow::loadScript(const QString &path)
{
   if (running) return false;
   for (auto *child : workspace->subWindowList()) {
      auto *panel = dynamic_cast<EditablePanel *>(child->widget());
      if (panel && panel->hasUnappliedInput()) return false;
   }
   const auto identity=scriptDocumentIdentity(path);
   for (const auto &document:scriptDocuments) if (document!=activeDocument && !document->path.isEmpty() && scriptDocumentIdentity(document->path)==identity) return activateScriptDocument(document);
   QString text; if (!readScriptDocumentFile(this,path,text)) return false;
   ++modelGeneration; summaryAvailable=false;
   plots->clear(true);
   editor->setPlainText(text);
   scriptPath = QFileInfo(path).absoluteFilePath(); activeDocument->path=scriptPath; activeDocument->savedText=text; editor->document()->setModified(false); updateTitle(); rememberMissionFile(scriptPath); refreshRecentMenu(); activeDocument->window->show(); workspace->setActiveSubWindow(activeDocument->window); editor->setFocus(); return true;
}
bool MainWindow::saveScript(bool saveAs)
{
   return saveScriptDocument(selectedScriptDocument(),saveAs);
}
void MainWindow::saveAndBuildScript(bool run)
{
   if (!ready || running) return;
   const auto document=selectedScriptDocument(); if (!document) return;
   if (document->editor->toPlainText().trimmed().isEmpty()) {
      statusBar()->showMessage("Enter a mission script before saving and building"); return;
   }
   if (!saveScriptDocument(document)) return;
   const bool switching=document!=activeDocument;
   if (switching && !activateScriptDocument(document)) return;
   if (run) runMission(); else if (!switching) buildScript();
}
bool MainWindow::saveScriptTo(const QString &path)
{
   return saveScriptDocumentTo(activeDocument,path);
}
bool MainWindow::confirmDiscard()
{
   for (auto *child : workspace->subWindowList()) {
      auto *panel = dynamic_cast<EditablePanel *>(child->widget());
      if (panel && panel->hasUnappliedInput()) {
         if (QMessageBox::question(this, "Unapplied panel changes",
             "Panels contain unapplied changes. Discard them and continue?",
             QMessageBox::Discard | QMessageBox::Cancel, QMessageBox::Cancel) != QMessageBox::Discard)
            return false;
         break;
      }
   }
   if (editor->document()->isModified()) {
      const auto answer = QMessageBox::question(this, "Unsaved script", "Save your changes before continuing?", QMessageBox::Save | QMessageBox::Discard | QMessageBox::Cancel);
      if (answer != QMessageBox::Discard && !(answer == QMessageBox::Save && saveScriptDocument(activeDocument))) return false;
   }
   for (auto *child : workspace->subWindowList()) {
      if (auto *panel = dynamic_cast<EditablePanel *>(child->widget())) {
         panel->discardChanges();
         child->close();
      }
   }
   return true;
}
void MainWindow::refreshRecentMenu()
{
   recentMenu->clear();
   for (const auto &path:recentMissionFiles()) {
      auto *action=recentMenu->addAction(QFileInfo(path).fileName().replace("&","&&")); action->setToolTip(path); action->setData(path); action->setObjectName("recentMission");
      connect(action,&QAction::triggered,this,[this,path] { openMissionFile(path); });
   }
   if (recentMenu->actions().isEmpty()) { auto *empty=recentMenu->addAction("No recent missions"); empty->setEnabled(false); }
   else { recentMenu->addSeparator(); connect(recentMenu->addAction("Clear recent list"),&QAction::triggered,this,[this] { QSettings().remove("RecentFiles"); refreshRecentMenu(); }); }
   if (welcome) welcome->refreshRecent();
}
bool MainWindow::openMissionFile(const QString &path)
{
   if (!ready || running || !confirmDiscard()) return false;
   const bool opened=loadScript(path) && buildScript();
   if (opened && welcome) welcome->close();
   return opened;
}
void MainWindow::showWelcome(bool startup)
{
   if (!ready || running || (startup && !QSettings().value("Welcome/showOnStartup",true).toBool())) return;
   if (!welcome) welcome=new WelcomeDialog(QString::fromStdString(FileManager::Instance()->GetRootPath()),
      [this](const QString &path) { return openMissionFile(path); },
      [this] { if (!ready || running || !confirmDiscard()) return false; newMission(); return true; },
      [this](const QString &topic) { contextHelp->show(topic); },this);
   welcome->refreshRecent(); welcome->show(); welcome->raise(); welcome->activateWindow();
}
QStringList MainWindow::availableEngineTypes() const
{
   QStringList result;
   if (ready) for (const auto &name:Moderator::Instance()->GetListOfAllFactoryItems()) result.append(QString::fromStdString(name));
   result.removeDuplicates(); result.sort(); return result;
}
bool MainWindow::convertOpenFramesScript()
{
   if (!ready || running) return false;
   for (auto *child:workspace->subWindowList())
      if (auto *panel=dynamic_cast<EditablePanel *>(child->widget());panel && panel->hasUnappliedInput()) {
         statusBar()->showMessage("Apply or discard the open panel changes before converting views"); return false;
      }
   const auto converted=convertOpenFramesViews(editor->toPlainText());
   if (!converted.error.isEmpty()) { messages->appendPlainText(converted.error); return false; }
   if (converted.script==editor->toPlainText()) { statusBar()->showMessage("No OpenFrames viewer definitions to convert"); return true; }
   const auto error=applyModelScript(converted.script);
   if (!error.isEmpty()) { messages->appendPlainText("View conversion rejected: "+error); return false; }
   messages->appendPlainText(QString("Converted %1 OpenFrames viewer(s) for Qt. Review the visual differences listed in the script before saving.").arg(converted.plots));
   for (const auto &note:converted.notes) messages->appendPlainText(note);
   statusBar()->showMessage("Views converted — review the script; Undo restores the original");
   return true;
}
bool MainWindow::buildScript()
{
   if (!ready || running) return false;
   for (auto *child : workspace->subWindowList()) {
      auto *panel = dynamic_cast<EditablePanel *>(child->widget());
      if (panel && panel->hasUnappliedInput()) {
         statusBar()->showMessage("Apply or discard the open panel changes before building or running");
         return false;
      }
   }
   // File > Open and command-line loading both build through here, as does Run.
   // Offer conversion before the engine rejects unavailable OpenFrames types.
   const auto conversion=convertOpenFramesViews(editor->toPlainText());
   if (!conversion.error.isEmpty()) {
      QMessageBox::warning(this,"OpenFrames views need manual conversion",
         "This script uses OpenFrames features that cannot be converted automatically.\n\n"+conversion.error);
      statusBar()->showMessage("Build stopped — OpenFrames views need manual conversion");
      return false;
   }
   if (conversion.script!=editor->toPlainText()) {
      QMessageBox prompt(QMessageBox::Question,"Convert OpenFrames views?",
         "This script uses OpenFrames views, which are unavailable in the Qt interface. "
         "Convert them to Qt views and continue?\n\n"
         "Mission calculations will be preserved. Some visual settings differ. "
         "Changes stay unsaved, and Undo restores the original script.",
         QMessageBox::Yes|QMessageBox::No,this);
      prompt.setObjectName("openFramesConversionPrompt");
      prompt.button(QMessageBox::Yes)->setText("Convert views");
      prompt.button(QMessageBox::No)->setText("Keep original");
      prompt.setDefaultButton(QMessageBox::Yes);
      prompt.setEscapeButton(QMessageBox::No);
      if (!conversion.notes.isEmpty()) prompt.setDetailedText(conversion.notes.join("\n"));
      if (prompt.exec()!=QMessageBox::Yes) {
         statusBar()->showMessage("Build canceled — original OpenFrames script kept");
         return false;
      }
      if (!convertOpenFramesScript()) {
         QMessageBox::warning(this,"Conversion could not be completed",
            "The converted script could not be built. The original script is unchanged. See the Message Window for details.");
         return false;
      }
      return true; // Conversion already validated and rebuilt the mission.
   }
   ++modelGeneration; summaryAvailable=false;
   bool success = false;
   bool functionValidationFailed = false;
   plots->clear();
   try {
      setScriptDirectory();
      const auto cameras=qtCameraSettings(editor->toPlainText());
      std::istringstream stream(editor->toPlainText().toStdString());
      success = qtInterpretScript(stream);
      if (success) { QtPlotReceiver::validateCameraReferences(cameras); plots->cameraSettings=cameras; }
   } catch (BaseException &error) { messages->appendPlainText(QString::fromStdString(error.GetFullMessage())); }
   catch (const QtFunctionValidationError &error) {
      // Main parsing succeeded. Keep configured resources editable so a bad
      // external function can be corrected, while Build/Run still fail.
      success=true; functionValidationFailed=true;
      messages->appendPlainText(QString::fromUtf8(error.what()));
   }
   catch (const std::exception &error) { success=false; messages->appendPlainText(QString::fromUtf8(error.what())); }
   catch (...) { messages->appendPlainText("Unexpected error while building the script."); }
   modelValid = success;
   if (success) builtScript = editor->toPlainText();
   const bool accepted=success && !functionValidationFailed;
   refreshTrees();
   // A changed built source must also refresh clean editors after Undo/Redo.
   // Identical-source runs retain their existing panel identity and run guard.
   if (success) refreshAppliedResourcePanels();
   statusBar()->showMessage(accepted ? "Build succeeded" : "Build failed — see Message Window"); return accepted;
}
void MainWindow::refreshTrees()
{
   QStringList resourceSelection;
   for (auto *item=resources->currentItem();item;item=item->parent()) resourceSelection.prepend(item->text(0));
   updateModelStatus();
   // A failed parse may leave partial native objects. Keep the GUI at its
   // documented empty base state until a corrected script builds successfully.
   for (auto *action:editingActions)
      if (action->objectName()=="createResource" || action->objectName()=="importSatelliteCatalog") action->setEnabled(ready && !running && modelValid);
   if (breakpointSource!=builtScript) { breakpoints.clear(); breakpointSource=builtScript; }
   resources->clear(); mission->clear(); output->clear();
   reportFiles.clear();
   ephemerisFiles.clear();
   auto *root = new QTreeWidgetItem(resources, {"Resources"});
   auto *solarSystem=new QTreeWidgetItem(root,{"SolarSystem"});
   solarSystem->setData(0,Qt::UserRole,"SolarSystem");
   solarSystem->setToolTip(0,"Planetary ephemeris source, files and update settings");
   std::vector<std::pair<const char *, UnsignedInt>> groups = {
      {"Spacecraft", Gmat::SPACECRAFT}, {"Hardware", Gmat::HARDWARE},
      {"Formations", Gmat::FORMATION}, {"Ground Stations", Gmat::GROUND_STATION},
      {"Regions", Gmat::REGION},
      {"Propagators", Gmat::PROP_SETUP}, {"Burns", Gmat::BURN},
      {"Force Models", Gmat::ODE_MODEL},
      {"Coordinate Systems", Gmat::COORDINATE_SYSTEM}, {"Solvers", Gmat::SOLVER},
      {"Output", Gmat::SUBSCRIBER}, {"Variables, Arrays, Strings", Gmat::PARAMETER},
      {"Functions", Gmat::FUNCTION}, {"Event Locators",Gmat::EVENT_LOCATOR},
      {"Calculated Points",Gmat::CALCULATED_POINT}, {"Celestial Bodies",Gmat::CELESTIAL_BODY},
      {"Measurement Models",Gmat::MEASUREMENT_MODEL}, {"Error Models",Gmat::ERROR_MODEL},
      {"Interfaces",Gmat::INTERFACE}, {"Data Filters",Gmat::DATA_FILTER}, {"Fields of View",Gmat::FIELD_OF_VIEW}};
   for (const auto &entry:{std::pair{"Process Noise Models","ProcessNoiseModel"},std::pair{"Estimated Parameters","EstimatedParameter"}}) {
      const auto type=GmatType::GetTypeId(entry.second);
      if (type!=Gmat::UNKNOWN_OBJECT && !Moderator::Instance()->GetListOfFactoryItems(type).empty()) groups.push_back({entry.first,type});
   }
   for (const auto &group : groups) {
      auto *category = new QTreeWidgetItem(root, {group.first});
      category->setData(0,Qt::UserRole+1,group.second);
      if (group.second==Gmat::INTERFACE && GmatGlobal::Instance()->IsMatlabAvailable() && Moderator::Instance()->GetMatlabInterface()) {
         auto *matlab=new QTreeWidgetItem(category,{"Matlab"});
         matlab->setData(0,Qt::UserRole+2,"matlab-interface");
         matlab->setToolTip(0,"Open or close the MATLAB Engine connection");
      }
      if (!modelValid) continue;
      for (const auto &name : Moderator::Instance()->GetListOfObjects(group.second)) {
         if (group.second == Gmat::SUBSCRIBER) {
            auto *object = Moderator::Instance()->GetConfiguredObject(name);
            if (object && object->IsOfType(Gmat::REPORT_FILE))
               reportFiles.insert(QString::fromStdString(name), QString::fromStdString(object->GetStringParameter("FullPathFileName")));
            if (auto *ephemeris=dynamic_cast<EphemerisFile *>(object)) {
               const auto format=ephemeris->GetStringParameter("FileFormat");
               const auto resolved=ephemeris->GetStringParameter("FullPathFileName");
               // Engine writing retains custom extensions except for SPK.
               const auto path=format!="SPK" && !QFileInfo(QString::fromStdString(resolved)).suffix().isEmpty() ? resolved : ephemeris->GetProperFileName(resolved,format,false);
               ephemerisFiles.insert(QString::fromStdString(name),{QString::fromStdString(path),QString::fromStdString(format)});
            }
         }
         if (group.second==Gmat::EVENT_LOCATOR || group.second==Gmat::SOLVER) {
            auto *object=Moderator::Instance()->GetConfiguredObject(name);
            try {
               const auto filename=QString::fromStdString(object->GetStringParameter(group.second==Gmat::SOLVER ? "ReportFile" : "Filename"));
               if (!filename.isEmpty()) reportFiles.insert(QString::fromStdString(name),QFileInfo(filename).isAbsolute() ? filename :
                  QDir(QString::fromStdString(FileManager::Instance()->GetFullPathname("OUTPUT_PATH"))).filePath(filename));
            } catch (BaseException &) {} // Plugins need not provide a report file.
         }
         if (group.second == Gmat::PARAMETER) {
            auto *parameter = dynamic_cast<Parameter *>(Moderator::Instance()->GetConfiguredObject(name));
            if (!parameter || parameter->GetKey() == GmatParam::SYSTEM_PARAM) continue;
         }
         auto *item = new QTreeWidgetItem(category, {QString::fromStdString(name)});
         item->setData(0, Qt::UserRole, QString::fromStdString(name));
      }
      if (group.second==Gmat::CELESTIAL_BODY) {
         QMap<QString,QTreeWidgetItem *> items;
         for (int i=0;i<category->childCount();++i) items.insert(category->child(i)->text(0),category->child(i));
         for (auto it=items.cbegin();it!=items.cend();++it) {
            auto *body=Moderator::Instance()->GetSolarSystemInUse()->GetBody(it.key().toStdString());
            const auto center=QString::fromStdString(body->GetCentralBody());
            // Native resource-tree creation places Sun-centered bodies beside
            // Sun; other bodies appear beneath their configured central body.
            if (body->IsOfType("Star") || center=="Sun" || !items.contains(center)) continue;
            QSet<QString> ancestors{it.key()};QString next=center;bool cycle=false;
            while (items.contains(next)) {
               auto *ancestor=Moderator::Instance()->GetSolarSystemInUse()->GetBody(next.toStdString());
               // Sun's native CentralBody is an ephemeris reference (Earth),
               // not its resource-tree parent. Stars terminate GUI ancestry.
               if (ancestor->IsOfType("Star")) break;
               if (ancestors.contains(next)) { cycle=true;break; }
               ancestors.insert(next);
               next=QString::fromStdString(ancestor->GetCentralBody());
            }
            // Keep malformed cyclic imported graphs flat rather than creating
            // an invalid Qt ownership cycle. This does not validate the graph.
            if (!cycle) {
               auto *child=it.value();auto *previous=child->parent();
               items.value(center)->addChild(previous->takeChild(previous->indexOfChild(child)));
            }
         }
      }
   }
   root->setExpanded(true); resources->expandToDepth(1);
   auto *selectedResource=root;
   for (int depth=1;depth<resourceSelection.size();++depth) {
      QTreeWidgetItem *match=nullptr;
      for (int i=0;i<selectedResource->childCount();++i)
         if (selectedResource->child(i)->text(0)==resourceSelection[depth]) { match=selectedResource->child(i); break; }
      if (!match) break;
      selectedResource=match;
   }
   if (!resourceSelection.isEmpty()) resources->setCurrentItem(selectedResource);
   auto *sequence = new QTreeWidgetItem(mission, {"Mission Sequence"});
   missionState = {};
   if (modelValid) {
      try {
         missionState = snapshotMission(Moderator::Instance()->GetFirstCommand(),
            omitUnsetHardwareFovs(qtConfiguredScript()), builtScript);
         std::function<void(int,QTreeWidgetItem *)> addNode = [&](int index, QTreeWidgetItem *parent) {
            const auto &node = missionState.nodes[index];
            auto *item = new QTreeWidgetItem(parent, {node.label});
            item->setData(0, Qt::UserRole, index);
            item->setData(0, Qt::UserRole+1, node.type);
            item->setData(0, Qt::UserRole+3, node.label);
            const auto statements=scriptStatements(node.statement);
            item->setData(0, Qt::UserRole+4,statements.isEmpty() ? node.label : statements.first().code.trimmed().replace('\n',' '));
            item->setToolTip(0, node.statement);
            for (const auto child : node.children) addNode(child,item);
         };
         for (const auto index : missionState.roots) addNode(index,sequence);
         refreshBreakpoints();
      } catch (BaseException &error) { messages->appendPlainText(QString::fromStdString(error.GetFullMessage())); }
      catch (const std::exception &error) { messages->appendPlainText(QString::fromUtf8(error.what())); }
   }
   missionNavigation->refresh();
   refreshOutput();
}
void MainWindow::refreshOutput()
{
   output->clear();
   auto *reports = new QTreeWidgetItem(output, {"Reports"});
   for (auto it = reportFiles.cbegin(); it != reportFiles.cend(); ++it) {
      auto *item = new QTreeWidgetItem(reports, {it.key()});
      item->setData(0, Qt::UserRole, it.value());
      item->setData(0, Qt::UserRole+1, "report");
   }
   reports->setExpanded(true);
   auto *ephemerides=new QTreeWidgetItem(output,{"Ephemeris files"});
   for (auto it=ephemerisFiles.cbegin();it!=ephemerisFiles.cend();++it) {
      auto *item=new QTreeWidgetItem(ephemerides,{it.key()}); item->setData(0,Qt::UserRole,it.value().first); item->setData(0,Qt::UserRole+1,"ephemeris"); item->setData(0,Qt::UserRole+2,it.value().second); item->setToolTip(0,it.value().first);
   }
   ephemerides->setExpanded(true);
   auto *folder = new QTreeWidgetItem(output, {"Plots"});
   for (const auto &name : plots->backendNames()) {
      auto *item = new QTreeWidgetItem(folder, {plots->displayName(name)});
      item->setData(0, Qt::UserRole, name);
   }
   folder->setExpanded(true);
}
void MainWindow::updateTitle()
{
   setWindowTitle(QString("%1%2 — GMAT Qt 6").arg(scriptPath.isEmpty() ? "Untitled" : QFileInfo(scriptPath).fileName(), editor->document()->isModified() ? " *" : ""));
   updateModelStatus();
}
void MainWindow::updateModelStatus()
{
   if (!modelBuildStatus || !editor) return;
   const bool current=modelValid && editor->toPlainText()==builtScript;
   modelBuildStatus->setVisible(ready && !current);
   modelBuildButton->setEnabled(ready && !running);
   modelBuildMessage->setText(modelValid
      ? "Resources and Mission show the last build. Build this script to update them."
      : "Build this script to populate Resources and Mission.");
   updateScriptDocuments();
}
void MainWindow::closeEvent(QCloseEvent *event)
{
   if (running) {
      stopMission();
      statusBar()->showMessage("Stopping mission — close again after execution ends");
      event->ignore();
      return;
   }
   if (!confirmDiscard()) { event->ignore(); return; }
   for (const auto &document:scriptDocuments) if (document!=activeDocument && !confirmScriptClose(document,false)) { event->ignore(); return; }
   QSettings settings; settings.setValue("geometry", saveGeometry()); settings.setValue("windowState", saveState());
   event->accept();
}

void MainWindow::setScriptDirectory()
{
   // Stream interpretation does not set the script folder as the engine's
   // filename overload does. Keep input/include lookup tied to this document
   // without changing the process directory used for startup data assets.
   const auto bridgeDirectory=mcpBridge ? mcpBridge->projectDirectory() : QString();
   const auto directory = !bridgeDirectory.isEmpty() ? bridgeDirectory : scriptPath.isEmpty() ? startupDirectory : QFileInfo(scriptPath).absolutePath();
   if (!setGmatScriptDirectory(directory))
      throw std::runtime_error("The script directory is unavailable: " + directory.toStdString());
}

bool MainWindow::restoreBuiltModel()
{
   ++modelGeneration; summaryAvailable=false;
   plots->clear(); modelValid=false;
   try {
      setScriptDirectory();
      std::istringstream previous(builtScript.toStdString());
      modelValid=qtInterpretScript(previous);
   } catch (...) { }
   refreshTrees(); return modelValid;
}

QString MainWindow::applyModelScript(const QString &requested,const std::function<QString()> &validate,const QString &removedCamera)
{
   QString candidate;
   QMap<QString,QtCameraSetting> cameras;
   QMap<QString,QMap<QString,Integer>> spacecraftIds;
   const QStringList idFields={"NAIFId","NAIFIdReferenceFrame"};
   try {
      candidate=retainQtCameraSettings(editor->toPlainText(),requested,removedCamera);
      cameras=qtCameraSettings(candidate);
      // Reinterpretation allocates fresh automatic spacecraft IDs. An edit
      // to another resource must retain the configured spacecraft identity;
      // explicit assignments in the accepted source still take precedence.
      for (const auto &name:Moderator::Instance()->GetListOfObjects(Gmat::SPACECRAFT)) {
         auto *spacecraft=Moderator::Instance()->GetConfiguredObject(name);
         if (!spacecraft) continue;
         auto &ids=spacecraftIds[QString::fromStdString(name)];
         for (const auto &field:idFields) ids[field]=spacecraft->GetIntegerParameter(field.toStdString());
      }
   } catch (BaseException &error) { return QString::fromStdString(error.GetFullMessage()); }
   catch (const std::exception &error) { return QString::fromUtf8(error.what()); }
   auto retainImplicitIds=[&](const QString &source) {
      QMap<QString,QSet<QString>> explicitIds;
      static const QRegularExpression assignment(R"(^\s*(?:GMAT\s+)?([A-Za-z][A-Za-z0-9_]*)\.(NAIFId|NAIFIdReferenceFrame)\s*=)");
      for (const auto &statement:scriptStatements(source)) {
         const auto match=assignment.match(statement.code);
         if (match.hasMatch()) explicitIds[match.captured(1)].insert(match.captured(2));
      }
      for (auto i=spacecraftIds.cbegin();i!=spacecraftIds.cend();++i) {
         auto *spacecraft=Moderator::Instance()->GetConfiguredObject(i.key().toStdString());
         if (!spacecraft || !spacecraft->IsOfType("Spacecraft")) continue;
         for (auto field=i.value().cbegin();field!=i.value().cend();++field)
            if (!explicitIds.value(i.key()).contains(field.key()))
               spacecraft->SetIntegerParameter(field.key().toStdString(),field.value());
      }
   };
   QString error;
   ++modelGeneration; summaryAvailable=false;
   plots->clear();
   try {
      setScriptDirectory();
      std::istringstream stream(candidate.toStdString());
      if (!qtInterpretScript(stream)) {
         QStringList details;
         for (const auto &message:Moderator::GetScriptInterpreter()->GetErrorList()) details.append(QString::fromStdString(message));
         error=details.isEmpty() ? "The mission rejected these changes. See Message Window." : details.join('\n');
      }
      else { retainImplicitIds(candidate); QtPlotReceiver::validateCameraReferences(cameras); if (validate) error=validate(); }
   } catch (BaseException &exception) { error = QString::fromStdString(exception.GetFullMessage()); }
   catch (const std::exception &exception) { error = QString::fromUtf8(exception.what()); }
   if (!error.isEmpty()) {
      // Interpretation reconstructs the model. Restore the entire prior model,
      // not just the last field, without touching the editor or its undo stack.
      restoreBuiltModel();
      if (modelValid) {
         try {
            retainImplicitIds(builtScript);
            // The tree snapshot was rebuilt before implicit IDs were restored.
            // Keep its canonical resource text consistent with the live model
            // so the next edit cannot reintroduce temporary spacecraft IDs.
            missionState.canonicalScript=omitUnsetHardwareFovs(qtConfiguredScript());
         }
         catch (...) { modelValid=false; }
      }
      if (!modelValid) error += " Restoration failed; rebuild the script before continuing.";
      return error;
   }
   auto cursor = editor->textCursor();
   cursor.beginEditBlock();
   cursor.select(QTextCursor::Document);
   cursor.insertText(candidate);
   cursor.endEditBlock();
   builtScript = candidate;
   plots->cameraSettings=cameras;
   modelValid = true;
   refreshTrees();
   statusBar()->showMessage("Mission updated — save the script to keep changes");
   return {};
}

QString MainWindow::savePlotProjection(const QString &name,bool perspective,double fov)
{
   if (!ready || running) return "Stop the mission before saving projection settings.";
   if (!modelValid || editor->toPlainText()!=builtScript) return "Build the current script before saving projection settings.";
   for (auto *child:workspace->subWindowList())
      if (auto *panel=dynamic_cast<EditablePanel *>(child->widget());panel && panel->hasUnappliedInput())
         return "Apply or discard panel changes before saving projection settings.";
   auto *object=Moderator::Instance()->GetConfiguredObject(name.toStdString());
   if (!object || !object->IsOfType("OrbitView")) return "This OrbitView no longer exists in the current mission.";
   QString candidate;
   QtCameraSetting setting;
   try {
      setting=qtCameraSettings(builtScript).value(name);
      const auto model=plots->model(name);
      if (model && model->selectedCamera>0 && model->selectedCamera<=setting.views.size()) {
         auto &view=setting.views[model->selectedCamera-1]; view.perspective=perspective; view.fieldOfView=fov;
      } else { setting.perspective=perspective; setting.fieldOfView=fov; }
      candidate=setQtCameraSetting(builtScript,name,setting);
   }
   catch (const std::exception &error) { return QString::fromUtf8(error.what()); }
   if (candidate==builtScript) return {};
   // This changes a validated comment only. Do not rebuild/delete the viewer
   // from within its own action callback or reconstruct scientific objects.
   auto cursor=editor->textCursor(); cursor.beginEditBlock(); cursor.select(QTextCursor::Document);
   cursor.insertText(candidate); cursor.endEditBlock();
   builtScript=candidate; plots->cameraSettings[name]=setting;
   refreshTrees();
   statusBar()->showMessage("Projection added to script — save to keep it; Undo restores the previous settings");
   return {};
}

