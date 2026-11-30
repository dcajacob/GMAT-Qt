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

void MainWindow::showMatlabMode()
{
   if (!ready || running) return;
   auto *interface=Moderator::Instance()->GetMatlabInterface();
   if (!GmatGlobal::Instance()->IsMatlabAvailable() || !interface) {
      statusBar()->showMessage("MATLAB interface is unavailable");return;
   }
   try {
      const auto id=interface->GetParameterID("MatlabMode");
      QDialog dialog(this);dialog.setObjectName("matlabModeDialog");dialog.setWindowTitle("MATLAB engine mode");
      auto *layout=new QVBoxLayout(&dialog);
      auto *mode=new QComboBox(&dialog);mode->setObjectName("matlabMode");
#ifdef Q_OS_WIN
      mode->addItem("Shared session",GmatGlobal::SHARED);
      mode->addItem("Private session",GmatGlobal::SINGLE_USE);
#else
      mode->addItem("Session for this GMAT process",GmatGlobal::SHARED);
      mode->addItem("Windows private-session mode",GmatGlobal::SINGLE_USE);
#endif
#ifndef Q_OS_WIN
      if (auto *model=qobject_cast<QStandardItemModel *>(mode->model())) model->item(1)->setEnabled(false);
#endif
      mode->setCurrentIndex(mode->findData(interface->GetIntegerParameter(id)));
      auto *form=new QFormLayout;form->addRow("Engine mode",mode);layout->addLayout(form);
#ifdef Q_OS_WIN
      const QString sessionDescription="Shared sessions can serve multiple GMAT processes. "
         "Private sessions belong to this GMAT process. Close MATLAB before changing mode.";
#else
      const QString sessionDescription="MATLAB starts a session for this GMAT process. "
         "The C Engine cannot attach to an existing session on this platform. Close MATLAB before changing mode.";
#endif
      auto *description=new QLabel(sessionDescription,&dialog);
      description->setWordWrap(true);layout->addWidget(description);
      auto *status=new QLabel(&dialog);status->setObjectName("matlabModeStatus");status->setWordWrap(true);layout->addWidget(status);
      auto *buttons=new QDialogButtonBox(QDialogButtonBox::Ok|QDialogButtonBox::Cancel,&dialog);layout->addWidget(buttons);
      connect(buttons,&QDialogButtonBox::rejected,&dialog,&QDialog::reject);
      connect(buttons,&QDialogButtonBox::accepted,&dialog,[&] {
         if (mode->currentIndex()<0) {status->setText("Select an engine mode.");return;}
         const auto selected=mode->currentData().toInt();
#ifndef Q_OS_WIN
         if (selected==GmatGlobal::SINGLE_USE) {status->setText("Single use requires the Windows MATLAB Engine API.");return;}
#endif
         try {
            // Use the interface's native setter so its live-engine ownership
            // guard is also applied to changes made through this dialog.
            interface->SetIntegerParameter(id,selected);
            GmatGlobal::Instance()->SetMatlabMode(selected);
            dialog.accept();
         } catch (BaseException &error) {status->setText(QString::fromStdString(error.GetFullMessage()));}
         catch (const std::exception &error) {status->setText(QString::fromUtf8(error.what()));}
      });
      if (dialog.exec()==QDialog::Accepted) statusBar()->showMessage("MATLAB engine mode updated");
   } catch (BaseException &error) {messages->appendPlainText(QString::fromStdString(error.GetFullMessage()));}
   catch (const std::exception &error) {messages->appendPlainText(QString::fromUtf8(error.what()));}
}

bool MainWindow::setMatlabConnection(bool open)
{
   if (!ready || running) return false;
   auto *moderator=Moderator::Instance();auto *interface=moderator->GetMatlabInterface();
   if (!GmatGlobal::Instance()->IsMatlabAvailable() || !interface) {
      statusBar()->showMessage("MATLAB interface is unavailable");return false;
   }
   // Engine startup/close services Qt events through the library worker. Use
   // the existing execution guard to prevent editing or engine reentry there.
   setRunning(true);pauseAction->setEnabled(false);stopAction->setEnabled(false);
   bool success=false;
   try {
      if (open) success=moderator->OpenMatlabEngine();
      else {
         // Like the existing native GUI, Close is also a no-op when inactive.
         // The Moderator return value cannot distinguish that from an error;
         // preserve its diagnostics and report the request, not a state query.
         moderator->CloseMatlabEngine();success=true;
      }
   } catch (BaseException &error) { messages->appendPlainText(QString::fromStdString(error.GetFullMessage())); }
   catch (const std::exception &error) { messages->appendPlainText(QString::fromUtf8(error.what())); }
   catch (...) { messages->appendPlainText("Unexpected MATLAB interface error"); }
   setRunning(false);
   const auto status=success ? (open ? "MATLAB Engine connected" : "MATLAB Engine close requested") :
      (open ? "Unable to open MATLAB Engine; see Message Window" : "Unable to close MATLAB Engine; see Message Window");
   statusBar()->showMessage(status);
   if (!success) messages->appendPlainText(status);
   return success;
}

void MainWindow::setRunning(bool value)
{
   running = value;
   if (welcome) welcome->setEnabled(!value);
   recentMenu->setEnabled(!value);
   for (auto *action : editingActions) action->setEnabled(!value);
   for (const auto &document:scriptDocuments) { document->editor->setReadOnly(value); if (document->search) document->search->setEnabled(!value); }
   for (auto *child : workspace->subWindowList())
      if (child->property("configurationPanel").toBool()) child->widget()->setEnabled(!value);
   resources->setEnabled(!value);
   mission->setEnabled(!value);
   runAction->setEnabled(!value);
   runAction->setText("&Run mission");
   pauseAction->setEnabled(value);
   stopAction->setEnabled(value);
   stepAction->setEnabled(false);
   updateModelStatus();
}
MainWindow::RunResult MainWindow::runMission()
{
   return executeMission(false);
}
MainWindow::RunResult MainWindow::debugMission()
{
   return executeMission(true);
}
bool MainWindow::setBreakpoint(int index,bool enabled)
{
   if (running || !modelValid || editor->toPlainText()!=builtScript || index<0 || index>=missionState.nodes.size() || missionState.nodes[index].type=="BeginMissionSequence") return false;
   if (enabled) breakpoints.insert(index); else breakpoints.remove(index);
   breakpointSource=builtScript; refreshBreakpoints(); return true;
}
void MainWindow::refreshBreakpoints()
{
   for (QTreeWidgetItemIterator it(mission);*it;++it) {
      const auto index=(*it)->data(0,Qt::UserRole);
      if (!index.isValid() || index.toInt()<0 || index.toInt()>=missionState.nodes.size()) continue;
      const bool selected=breakpoints.contains(index.toInt()); (*it)->setData(0,Qt::UserRole+2,selected);
   }
   missionNavigation->refreshLabels();
}
void MainWindow::stepMission()
{
   if (running && paused && debugger->isWaiting()) debugger->step();
}
MainWindow::RunResult MainWindow::executeMission(bool debug)
{
   if (running) return RunResult::Busy;
   if (!buildScript()) {
      statusBar()->showMessage("Mission failed — Build failed; see Message Window");
      return RunResult::Failed;
   }
   debug=debug || !breakpoints.isEmpty();
   if (mcpBridge) try { mcpBridge->missionStarted(); } catch (std::exception &error) { messages->appendPlainText(QString::fromUtf8(error.what())); return RunResult::Failed; }
   solverListeners->missionStarted();
   paused = false;
   stopRequested = false;
   setRunning(true);
   statusBar()->showMessage("Running mission…");
   RunResult result = RunResult::Failed;
   struct ExecutionContext final : CommandExecutionObserver {
      Debugger *delegate;
      QString lastType;
      explicit ExecutionContext(Debugger *value) : delegate(value) {}
      void BeforeExecution(GmatCommand *command) override {
         lastType=QString::fromStdString(command->GetTypeName());
         if (delegate) delegate->BeforeExecution(command);
      }
   } context(debug ? debugger : nullptr);
   struct ObserverScope {
      CommandExecutionObserver *previous;
      explicit ObserverScope(CommandExecutionObserver *observer) : previous(GmatCommand::SetExecutionObserver(observer)) {}
      ~ObserverScope() { GmatCommand::SetExecutionObserver(previous); }
   } observer(&context);
   try {
      // Capture before execution: GetNext on a stopped/incomplete solver can
      // return itself or throw for ExitMode=Stop. Post-run corrections must
      // not traverse that execution state to find source-owned Vary commands.
      snapshotMission(Moderator::Instance()->GetFirstCommand(),missionState.canonicalScript,builtScript,&runCommands);
      runCorrectionState=snapshotMission(Moderator::Instance()->GetFirstCommand(),missionState.canonicalScript,builtScript,&runCorrectionCommands,true);
      if (debug) {
         debugger->begin(runCommands,breakpoints);
      }
      const auto status = Moderator::Instance()->RunMission();
      if (status == 1) result = RunResult::Completed;
      else if (status == -4) result = RunResult::Stopped;
   } catch (BaseException &error) {
      messages->appendPlainText(QString::fromStdString(error.GetFullMessage()));
   } catch (const std::exception &error) {
      messages->appendPlainText(QString::fromUtf8(error.what()));
   } catch (...) {
      messages->appendPlainText("Unexpected error during mission execution.");
   }
   if (result==RunResult::Failed && !context.lastType.isEmpty())
      messages->appendPlainText("Mission failed. Last command reached: "+context.lastType+".");
   plots->missionFinished();
   debugger->finish(); paused = false;
   summaryAvailable=true; lastRunResult=result;
   // The running ReportFile can select a different filename in the MCS.
   // Match the native report viewer's running-object lookup while preserving
   // the configured resource and source for subsequent builds.
   bool reportPathChanged=false;
   for (auto it=reportFiles.begin();it!=reportFiles.end();++it) {
      auto *configured=Moderator::Instance()->GetConfiguredObject(it.key().toStdString());
      if (!configured || !configured->IsOfType(Gmat::REPORT_FILE)) continue;
      try {
         auto *runtime=Moderator::Instance()->GetInternalObject(it.key().toStdString());
         if (!runtime || !runtime->IsOfType(Gmat::REPORT_FILE)) continue;
         const auto path=QString::fromStdString(runtime->GetStringParameter("FullPathFileName"));
         if (!path.isEmpty() && path!=it.value()) { it.value()=path; reportPathChanged=true; }
      } catch (BaseException &) { } // Initialization can fail before a runtime report exists.
   }
   if (reportPathChanged) refreshOutput();
   setRunning(false);
   solverListeners->missionFinished(result==RunResult::Stopped,result==RunResult::Failed);
   if (mcpBridge) try { mcpBridge->missionFinished(result==RunResult::Completed ? 1 : result==RunResult::Stopped ? -4 : -9); } catch (std::exception &error) { messages->appendPlainText(QString::fromUtf8(error.what())); }
   statusBar()->showMessage(result == RunResult::Completed ? "Mission completed" :
      result == RunResult::Stopped ? "Mission stopped" : "Mission failed — see Message Window");
   return result;
}
FolderRunResult MainWindow::runFolderScripts(const FolderRunOptions &options,QtPlotReceiver &batchPlots,
   const std::atomic_bool &cancel,const std::function<void(int,int,const FolderRunItem &)> &progress)
{
   FolderRunResult result;
   if (!ready || running) { result.error="Finish the current mission before running a folder."; return result; }
   for (auto *child:workspace->subWindowList()) if (auto *panel=dynamic_cast<EditablePanel *>(child->widget());panel && panel->hasUnappliedInput()) {
      result.error="Apply or discard pending panel changes before running a folder."; return result;
   }
   result.error=validateFolderRun(options); if (!result.error.isEmpty()) return result;
   auto *fm=FileManager::Instance(); auto *global=GmatGlobal::Instance();
   const auto originalOutput=fm->GetFullPathname("OUTPUT_PATH"),originalEphem=fm->GetFullPathname("VEHICLE_EPHEM_PATH"),originalWorking=fm->GetGmatWorkingDirectory();
   const auto originalLog=receiver->GetLogFileName(); const bool originalLogging=receiver->GetLogEnable(),originalBatch=global->IsBatchMode(),originalValid=modelValid;
   // Clean panels can hold references to engine objects replaced by a folder
   // build. Pending panels were protected above; reopen clean ones afterward.
   for (auto *child:workspace->subWindowList()) if (auto *panel=dynamic_cast<EditablePanel *>(child->widget())) { panel->discardChanges(); child->close(); }
   ++modelGeneration; summaryAvailable=false; paused=false; stopRequested=false; setRunning(true); global->SetBatchMode(true);
   PlotInterface::SetPlotReceiver(&batchPlots);
   QtSolverListenerManager batchListeners(batchPlots.workspaceArea());
   ListenerManagerInterface::SetListenerManager(&batchListeners);
   QString previous;
   QString buildFailureCategory,buildFailureDetails;
   bool built=false;
   try {
      QStringList baselines;
      if (options.compare) {
         // A later script or a mission-time rename can select any existing reference.
         const QDir referenceDirectory(options.baselineDirectory);
         for (const auto &file : referenceDirectory.entryInfoList(QDir::Files | QDir::Hidden))
            baselines.append(file.absoluteFilePath());
      }
      const auto rememberBaseline=[&](const QString &path) {
         const auto baseline=folderRunBaseline(options,path);
         if (!baselines.contains(baseline)) baselines.append(baseline);
      };
      result=runScriptFolder(options,[&](const QString &path,const QString &assetBase,int repeat,const QString &output) {
         QApplication::processEvents();
         FolderRunItem item; QString diagnostics; QScopedValueRollback<QString *> capture(folderMessages,&diagnostics); bool solverRun=false;
         if (cancel) { item.category="Interrupted"; return item; }
         QScopedValueRollback<ReportFile::OutputPathCheck> restoreCheck(ReportFile::OutputPathValidator());
         QScopedValueRollback<EphemerisFile::OutputPathCheck> restoreEphemerisCheck(EphemerisFile::OutputPathValidator());
         const auto protectBaseline = [&](const QString &path) {
            for (const auto &baseline : baselines)
               if (sameFolderRunFile(path, baseline))
                  throw SubscriberException("Output would overwrite comparison baseline: " + baseline.toStdString());
         };
         EphemerisFile::OutputPathValidator() = [&](const std::string &destination) {
            const auto path = QString::fromStdString(destination);
            if (options.compare) protectBaseline(path);
            if (!item.ephemerisPaths.contains(path)) item.ephemerisPaths.append(path);
         };
         if (options.compare) {
            ReportFile::OutputPathValidator()=[&](const std::string &destination) {
               const QString path=QString::fromStdString(destination);
               if (!item.reservedReportPaths.contains(path)) item.reservedReportPaths.append(path);
               rememberBaseline(path);
               protectBaseline(path);
            };
         }
         try {
            fm->SetAbsPathname("OUTPUT_PATH",(output+"/").toStdString()); fm->SetAbsPathname("VEHICLE_EPHEM_PATH",(output+"/").toStdString());
            receiver->SetLogPath(output.toStdString(),true); receiver->SetLogEnable(true);
            if (repeat==1 || previous!=path) {
               previous=path; built=false; buildFailureCategory.clear(); buildFailureDetails.clear(); batchPlots.clear(true);
               if (!setGmatScriptDirectory(assetBase)) throw std::runtime_error("The source script folder is unavailable.");
               QFile file(path);
               if (!file.open(QIODevice::ReadOnly)) { item.category=buildFailureCategory="Read error"; item.details=buildFailureDetails=file.errorString(); return item; }
               const auto bytes=file.readAll(); QStringDecoder decoder(QStringDecoder::Utf8,QStringConverter::Flag::Stateless); QString source=decoder(bytes);
               if (file.error()!=QFileDevice::NoError || decoder.hasError()) { item.category=buildFailureCategory="Read error"; item.details=buildFailureDetails="Script is unreadable or is not UTF-8."; return item; }
               const auto converted=convertOpenFramesViews(source);
               if (!converted.error.isEmpty()) { item.category=buildFailureCategory="Build error"; item.details=buildFailureDetails=converted.error; return item; }
               if (converted.plots) {
                  QMessageBox prompt(QMessageBox::Question,"OpenFrames folder views",
                     "Convert this mission's OpenFrames views for the Qt viewer? The source file and saved copy are retained.",
                     QMessageBox::Yes|QMessageBox::No,QApplication::activeModalWidget());
                  prompt.setObjectName("openFramesFolderConversionPrompt"); prompt.button(QMessageBox::Yes)->setText("Convert views"); prompt.button(QMessageBox::No)->setText("Skip script"); prompt.setDefaultButton(QMessageBox::Yes); prompt.setDetailedText(converted.notes.join('\n'));
                  if (prompt.exec()!=QMessageBox::Yes) { item.category=buildFailureCategory="Conversion skipped"; item.details=buildFailureDetails="Original OpenFrames script preserved."; return item; }
                  source=converted.script; item.details=converted.notes.join('\n')+"\n";
               }
               const auto cameras=qtCameraSettings(source); std::istringstream stream(source.toStdString()); built=qtInterpretScript(stream);
               if (built) { QtPlotReceiver::validateCameraReferences(cameras); batchPlots.cameraSettings=cameras; }
            }
            if (!built) { item.category=buildFailureCategory.isEmpty() ? "Build error" : buildFailureCategory; item.details=buildFailureDetails; }
            else {
               // Subscribers cache the resolved filename when configured.
               // Repeats reuse objects, so re-resolve the same output setting
               // against this repeat's directory before cloning the sandbox.
               for (const auto &name:Moderator::Instance()->GetListOfObjects(Gmat::SUBSCRIBER)) {
                  auto *object=Moderator::Instance()->GetConfiguredObject(name);
                  if (object && (object->IsOfType("ReportFile") || object->IsOfType("EphemerisFile")))
                     object->SetStringParameter("Filename",object->GetStringParameter("Filename"));
                  if (!object || !object->IsOfType("ReportFile")) continue;
                  const QString path=QString::fromStdString(object->GetStringParameter("FullPathFileName"));
                  item.reports.insert(QString::fromStdString(name),path);
                  if (options.compare) rememberBaseline(path);
               }
               if (options.compare) {
                  try {
                     for (const auto &path : item.ephemerisPaths) protectBaseline(path);
                     for (const auto &path : item.reports)
                        ReportFile::OutputPathValidator()(path.toStdString());
                  } catch (SubscriberException &error) {
                     item.category="Output error"; item.details=QString::fromStdString(error.GetFullMessage());
                     return item;
                  }
               }
               batchListeners.missionStarted(); solverRun=true;
               item.engineStatus=Moderator::Instance()->RunMission();
               switch(item.engineStatus) {
               case 1: item.category="Completed"; break;
               case -2: item.category="Initialization error"; break;
               case -3: item.category="Unknown initialization error"; break;
               case -4: item.category="Interrupted"; break;
               case -5: item.category="Runtime error"; break;
               default: item.category="Unknown runtime error"; break;
               }
               if (item.engineStatus==1) {
                  for (auto it=item.reports.begin();it!=item.reports.end();++it) {
                     auto *runtime=Moderator::Instance()->GetInternalObject(it.key().toStdString());
                     if (runtime && runtime->IsOfType(Gmat::REPORT_FILE))
                        it.value()=QString::fromStdString(runtime->GetStringParameter("FullPathFileName"));
                  }
               }

            }
         } catch (BaseException &error) { item.category=built ? "Runtime error" : "Build error"; item.details=QString::fromStdString(error.GetFullMessage()); }
         catch (const std::exception &error) { item.category="Unknown error"; item.details=QString::fromUtf8(error.what()); }
         catch (...) { item.category="Unknown error"; item.details="An unexpected exception interrupted this script."; }
         if (solverRun) {
            batchPlots.missionFinished();
            batchListeners.missionFinished(item.category=="Interrupted",item.category!="Completed");
         }
         QApplication::processEvents(); item.details+=diagnostics;
         if (!built) { buildFailureCategory=item.category; buildFailureDetails=item.details; }
         return item;
      },cancel,progress);
   } catch (BaseException &error) { result.error=QString::fromStdString(error.GetFullMessage()); }
   catch (const std::exception &error) { result.error=QString::fromUtf8(error.what()); }
   catch (...) { result.error="An unexpected exception interrupted the folder run."; }
   // Restore paths even when a build, initialization, run or comparison fails.
   // Suppress subscriber callbacks while replacing the batch engine model so
   // neither the ordinary viewer histories nor the final batch scenes vanish.
   PlotInterface::SetPlotReceiver(nullptr);
   ListenerManagerInterface::SetListenerManager(solverListeners.get());
   const auto restore=[&](const char *name,const std::function<void()> &action) {
      try { action(); }
      catch (BaseException &error) { result.error+="\n"+QString(name)+": "+QString::fromStdString(error.GetFullMessage()); }
      catch (const std::exception &error) { result.error+="\n"+QString(name)+": "+QString::fromUtf8(error.what()); }
      catch (...) { result.error+="\n"+QString(name)+": unexpected restoration error."; }
   };
   restore("Output restore",[&] { fm->SetAbsPathname("OUTPUT_PATH",originalOutput); });
   restore("Ephemeris restore",[&] { fm->SetAbsPathname("VEHICLE_EPHEM_PATH",originalEphem); });
   restore("Script-folder restore",[&] { if (!fm->SetGmatWorkingDirectory(originalWorking)) throw std::runtime_error("The original script folder is unavailable."); });
   restore("Log restore",[&] { receiver->RestoreLog(originalLog,originalLogging); }); global->SetBatchMode(originalBatch);
   try {
      std::istringstream stream(builtScript.toStdString()); const bool restored=qtInterpretScript(stream);
      modelValid=restored && originalValid;
      if (!restored) result.error+="\nThe original engine configuration could not be restored. Rebuild the open mission before running it.";
   } catch (BaseException &error) { modelValid=false; result.error+="\nRestore failed: "+QString::fromStdString(error.GetFullMessage()); }
   catch (const std::exception &error) { modelValid=false; result.error+="\nRestore failed: "+QString::fromUtf8(error.what()); }
   catch (...) { modelValid=false; result.error+="\nRestore failed unexpectedly. Rebuild the open mission before running it."; }
   PlotInterface::SetPlotReceiver(plots.get()); paused=false; stopRequested=false; setRunning(false); refreshTrees();
   return result;
}
void MainWindow::pauseMission()
{
   if (!running || paused || stopRequested) return;
   if (debugger->isActive()) { debugger->requestPause(); pauseAction->setEnabled(false); statusBar()->showMessage("Pausing at the next command…"); return; }
   Moderator::Instance()->ChangeRunState("Pause");
   paused = true;
   runAction->setText("&Resume mission");
   runAction->setEnabled(true);
   pauseAction->setEnabled(false);
   statusBar()->showMessage("Mission paused");
}
void MainWindow::resumeMission()
{
   if (!running || !paused || stopRequested) return;
   if (debugger->isWaiting()) debugger->resume(); else Moderator::Instance()->ChangeRunState("Resume");
   paused = false;
   runAction->setText("&Run mission");
   runAction->setEnabled(false);
   pauseAction->setEnabled(true);
   stepAction->setEnabled(false);
   statusBar()->showMessage("Running mission…");
}
void MainWindow::stopMission()
{
   if (!running || stopRequested) return;
   stopRequested = true;
   Moderator::Instance()->ChangeRunState("Stop");
   if (debugger->isActive()) debugger->stop();
   runAction->setEnabled(false);
   pauseAction->setEnabled(false);
   stopAction->setEnabled(false);
   stepAction->setEnabled(false);
   statusBar()->showMessage("Stopping mission…");
}

