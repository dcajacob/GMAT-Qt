#include <QDialog>
#include "PlotIcons.hpp"
#include <QLabel>
#include <QDialogButtonBox>
#include <QFormLayout>
#include <QGridLayout>
#include <QComboBox>
#include <QCheckBox>
#include <QSpinBox>
#include <QDoubleSpinBox>
#include <QPushButton>
#include <QStackedWidget>
#include <QTabWidget>
#include <QLineEdit>
#include <QColorDialog>
#include <functional>
#include "PlotWidget.hpp"
#include "PlotReplaySpeeds.hpp"
#include "PlotInterpolation.hpp"
#include "PlotEpochPlayback.hpp"
#include "PlotPresentation.hpp"
#include "GroundTrackLayout.hpp"
#include <QToolTip>
#include <QSignalBlocker>
#include "OrbitRenderer.hpp"
#include "OrbitLabels.hpp"
#include "OrbitSegmentLabels.hpp"
#include "OrbitCoordinateLabels.hpp"
#include "OrbitCamera.hpp"
#include "OrbitObjectAxes.hpp"
#include "OrbitObjectGuides.hpp"
#include "OrbitVelocity.hpp"
#include "OrbitVectors.hpp"
#include "OrbitSensorMasks.hpp"
#include "OrbitStars.hpp"
#include <QGuiApplication>
#include <QResizeEvent>
#include <QAction>
#include <QActionGroup>
#include <QMenu>
#include <QShortcut>
#include <QFileDialog>
#include <QLabel>
#include <QMouseEvent>
#include <QKeyEvent>
#include <QRubberBand>
#include <QPainter>
#include <QPainterPath>
#include <QSaveFile>
#include <QFileInfo>
#include <QTextStream>
#include <QLocale>
#include <QMessageBox>
#include <QSlider>
#include <QStyle>
#include <QTimer>
#include <QToolBar>
#include <QToolButton>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QWheelEvent>
#include <algorithm>
#include <cmath>


// Keep playback controls together at desktop widths, and wrap whole groups
// when a viewer is tiled. Font-based size hints also account for desktop scaling.
class PlotPlaybackPanel final : public QWidget
{
public:
   explicit PlotPlaybackPanel(QWidget *parent) : QWidget(parent), grid(new QGridLayout(this))
   {
      grid->setContentsMargins(4,2,4,2); grid->setHorizontalSpacing(4); grid->setVerticalSpacing(2);
      grid->setSizeConstraint(QLayout::SetNoConstraint);
      setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Fixed);
   }
   void configure(QToolBar *views,QWidget *buttons,QWidget *mode,QWidget *speed,
                  QWidget *rate,QWidget *timeline,QWidget *menu)
   {
      viewBar=views; groups={buttons,mode,speed,rate}; position=timeline; more=menu; arrange();
   }
   QSize minimumSizeHint() const override
   {
      return {std::max(200,position ? position->minimumSizeHint().width()+8 : 0),grid->minimumSize().height()};
   }
protected:
   void resizeEvent(QResizeEvent *event) override { QWidget::resizeEvent(event); arrange(); }
   bool event(QEvent *event) override
   {
      const bool result=QWidget::event(event);
      if (event->type()==QEvent::LayoutRequest) arrange();
      return result;
   }
private:
   QGridLayout *grid;
   QToolBar *viewBar=nullptr;
   QVector<QWidget *> groups;
   QWidget *position=nullptr,*more=nullptr;
   int rows=0,viewWidth=0;
   void arrange()
   {
      if (!viewBar || !more) return;
      const auto hint=[this](int index) {
         return !groups[index] || groups[index]->isHidden() ? 0 : groups[index]->sizeHint().width();
      };
      const int available=width()-8;
      const int minimumViews=std::min(viewBar->sizeHint().width(),viewBar->minimumSizeHint().width());
      const int playback=hint(0)+hint(1)+hint(2)+more->sizeHint().width()+20;
      if (position) {
         auto *label=position->findChild<QLabel *>("plotReplayPosition");
         auto *scope=position->findChild<QLabel *>("plotPlaybackScope");
         auto *slider=position->findChild<QSlider *>();
         if (label && slider) {
            const int labeledWidth=slider->minimumWidth()+std::max(label->minimumWidth(),label->sizeHint().width())+
               (scope ? scope->sizeHint().width()+8 : 0)+8;
            label->setVisible(available>=minimumViews+playback+hint(3)+labeledWidth+4);
         }
      }
      const int positionWidth=position ? position->minimumSizeHint().width() : 0;
      int wanted=1;
      if (position && available<minimumViews+playback+hint(3)+positionWidth+4)
         wanted=available>=minimumViews+playback && available>=positionWidth+hint(3)+4 ? 2 : 3;
      const int fixed=playback+(wanted==1 ? hint(3)+positionWidth+4 : 0);
      const int nextViewWidth=std::clamp(available-fixed,minimumViews,viewBar->sizeHint().width());
      if (wanted==rows && nextViewWidth==viewWidth) return;
      rows=wanted; viewWidth=nextViewWidth;
      viewBar->setMaximumWidth(viewWidth);
      while (auto *item=grid->takeAt(0)) delete item;
      for (int column=0;column<7;++column) grid->setColumnStretch(column,0);
      const auto add=[this](QWidget *widget,int row,int column,int span=1) {
         if (widget) grid->addWidget(widget,row,column,1,span);
      };
      add(viewBar,0,0);
      if (rows==1) {
         add(groups[0],0,1); add(position,0,2); add(groups[2],0,3);
         add(groups[1],0,4); add(groups[3],0,5); add(more,0,6);
         grid->setColumnStretch(2,1);
      } else if (rows==2) {
         add(groups[0],0,1); add(groups[2],0,3); add(groups[1],0,4); add(more,0,6);
         add(position,1,0,4); add(groups[3],1,4,3);
         grid->setColumnStretch(2,1);
      } else {
         add(more,0,6); add(groups[0],1,0,3); add(groups[2],1,3,2); add(groups[1],1,5,2);
         add(position,2,0,7); add(groups[3],3,0,7);
         grid->setColumnStretch(2,1);
      }
      setProperty("controlRows",rows);
      updateGeometry();
   }
};

PlotWidget::PlotWidget(std::shared_ptr<PlotModel> model, QWidget *parent) : QWidget(parent), data(std::move(model))
{
   historyGeneration=data->historyGeneration;
   auto *layout = new QVBoxLayout(this); layout->setContentsMargins(0,0,0,0);
   layout->setSpacing(0);
   auto *transport=new PlotPlaybackPanel(this); transportControls=transport;
   transport->setObjectName(data->kind==PlotModel::Kind::XY ? "plotControlBar" : "plotPlaybackControls");
   auto *bar = new QToolBar(transport); plotToolbar=bar;
   bar->setObjectName("plotViewToolbar"); bar->setIconSize(QSize(20,20));
   bar->setToolButtonStyle(Qt::ToolButtonIconOnly);
   bar->setMovable(false); bar->setFloatable(false);
   bar->setSizePolicy(QSizePolicy::Preferred,QSizePolicy::Fixed);
   using GmatQtIcons::PlotIcon;
   const auto icon=[this](PlotIcon symbol) { return plotActionIcon(symbol,this); };
   restoreToolbar=new QToolButton(this); restoreToolbar->setObjectName("plotRestoreToolbar");
   restoreToolbar->setText("Show plot toolbar"); restoreToolbar->setAccessibleName("Show plot toolbar");
   restoreToolbar->setIcon(icon(PlotIcon::More));
   restoreToolbar->setToolTip("Show plot toolbar"); restoreToolbar->setToolButtonStyle(Qt::ToolButtonIconOnly);
   restoreToolbar->hide(); layout->addWidget(restoreToolbar,0,Qt::AlignLeft);
   connect(restoreToolbar,&QToolButton::clicked,this,[this] { setPlotToolbarVisible(true); if (toolbarVisibilityChanged) toolbarVisibilityChanged(true); });
   auto *toggleToolbar=new QAction("Show plot toolbar",this); toggleToolbar->setObjectName("plotToggleToolbar");
   toggleToolbar->setCheckable(true); toggleToolbar->setChecked(true);
   toggleToolbar->setShortcut(QKeySequence("Ctrl+Shift+T")); toggleToolbar->setShortcutContext(Qt::WidgetWithChildrenShortcut); addAction(toggleToolbar);
   connect(toggleToolbar,&QAction::triggered,this,[this] { const bool show=plotToolbar->isHidden(); setPlotToolbarVisible(show); if (toolbarVisibilityChanged) toolbarVisibilityChanged(show); });
   layout->addWidget(transport);
   drawing = new PlotCanvas(data,this);
   auto *fit = bar->addAction(icon(PlotIcon::Fit),"Fit");
   fit->setObjectName("plotFitAction"); fit->setToolTip("Fit the plot to the window");
   connect(fit,&QAction::triggered,drawing,&PlotCanvas::fit);
   if (data->kind==PlotModel::Kind::Orbit) {
      auto *cameraDialog=new QDialog(this); cameraDialog->setObjectName("orbitCameraDialog");
      cameraDialog->setWindowTitle(data->title+" — Camera");
      auto *cameraLayout=new QVBoxLayout(cameraDialog);
      auto *help=new QLabel("Changes preview immediately in this viewer. Keep projection writes the selected camera's projection and field of view to the script; save the script to retain them on disk.",cameraDialog);
      help->setWordWrap(true); cameraLayout->addWidget(help);
      auto *cameraForm=new QFormLayout; cameraLayout->addLayout(cameraForm);
      auto *cameraAction=bar->addAction(icon(PlotIcon::Camera),"Camera…"); cameraAction->setObjectName("orbitCameraAction");
      cameraAction->setToolTip("Camera settings");
      connect(cameraAction,&QAction::triggered,this,[cameraDialog] { cameraDialog->show(); cameraDialog->raise(); cameraDialog->activateWindow(); });
      auto *projection=new QComboBox(cameraDialog); projection->setObjectName("orbitProjection");
      projection->addItems({"Orthographic","Perspective"}); projection->setCurrentIndex(data->perspective ? 1 : 0);
      projection->setToolTip("Camera projection"); cameraForm->addRow("Projection",projection);
      auto *fov=new QDoubleSpinBox(cameraDialog); fov->setObjectName("orbitFieldOfView"); fov->setRange(1,150);
      fov->setSuffix("°"); fov->setValue(data->fieldOfView); fov->setEnabled(data->perspective);
      fov->setToolTip("Vertical field of view before wheel zoom"); cameraForm->addRow("Field of view",fov);
      connect(projection,&QComboBox::currentIndexChanged,this,[this,fov](int index) {
         data->perspective=index==1; fov->setEnabled(data->perspective);
         if (!data->cameraViews.isEmpty()) data->cameraViews[data->selectedCamera].perspective=data->perspective;
         drawing->refresh();
      });
      connect(fov,&QDoubleSpinBox::valueChanged,this,[this](double value) {
         data->fieldOfView=value;
         if (!data->cameraViews.isEmpty()) data->cameraViews[data->selectedCamera].fieldOfView=value;
         drawing->refresh();
      });
      if (!data->cameraViews.isEmpty()) {
         auto *views=new QComboBox(cameraDialog); views->setObjectName("orbitCameraView");
         views->setToolTip("Switch imported cameras without rerunning the mission; replay uses the selected camera's history");
         for (const auto &view:data->cameraViews) views->addItem(view.name);
         views->setCurrentIndex(data->selectedCamera); cameraForm->insertRow(0,"Camera",views);
         connect(views,&QComboBox::currentIndexChanged,this,[this,projection,fov](int index) {
            if (index<0 || index>=data->cameraViews.size()) return;
            data->selectedCamera=index;
            const auto &view=data->cameraViews[index]; data->perspective=view.perspective; data->fieldOfView=view.fieldOfView;
            const QSignalBlocker blockProjection(projection),blockFov(fov);
            projection->setCurrentIndex(data->perspective ? 1 : 0); fov->setValue(data->fieldOfView); fov->setEnabled(data->perspective);
            drawing->scriptView();
         });
      }
      saveProjection=new QAction("Keep projection",this); saveProjection->setObjectName("saveOrbitProjection");
      saveProjection->setEnabled(false);
      saveProjection->setToolTip("Write projection and field of view to the script as an undoable edit; save the script to keep them on disk");
      connect(saveProjection,&QAction::triggered,this,[this] {
         if (!projectionSaver) return;
         const auto error=projectionSaver(data->perspective,data->fieldOfView);
         if (!error.isEmpty()) QMessageBox::warning(this,"Could not keep projection",error);
      });
      auto *buttons=new QDialogButtonBox(QDialogButtonBox::Close,cameraDialog); cameraLayout->addWidget(buttons);
      auto *keep=buttons->addButton("Keep projection",QDialogButtonBox::ActionRole); keep->setObjectName("keepOrbitProjection");
      keep->setEnabled(saveProjection->isEnabled()); keep->setToolTip(saveProjection->toolTip());
      connect(saveProjection,&QAction::changed,keep,[this,keep] { keep->setEnabled(saveProjection->isEnabled()); });
      connect(keep,&QPushButton::clicked,saveProjection,&QAction::trigger);
      connect(buttons,&QDialogButtonBox::rejected,cameraDialog,&QDialog::reject);
      cameraDialog->resize(430,240);
      auto *displayDialog=new QDialog(this); displayDialog->setObjectName("orbitDisplayDialog");
      displayDialog->setWindowTitle(data->title+" — Display");
      auto *displayLayout=new QVBoxLayout(displayDialog);
      auto *displayHelp=new QLabel("Changes affect this viewer immediately. Use the plot resource editor to save display settings in the mission script.",displayDialog);
      displayHelp->setWordWrap(true); displayLayout->addWidget(displayHelp);
      auto *options=new QGridLayout; displayLayout->addLayout(options);
      struct DisplayOption { const char *label; const char *name; bool PlotModel::*value; };
      const DisplayOption displayOptions[]={
         {"Axes","axes",&PlotModel::axes},{"Grid","grid",&PlotModel::grid},
         {"Object labels","labels",&PlotModel::labels},{"Legend","legend",&PlotModel::legend},
         {"XY plane","xyPlane",&PlotModel::xyPlane},{"Ecliptic plane","eclipticPlane",&PlotModel::eclipticPlane},
         {"Wireframe bodies","wireframe",&PlotModel::wireframe},{"Origin–Sun line","sunLine",&PlotModel::sunLine},
         {"Stars","stars",&PlotModel::starsEnabled},{"Constellations","constellations",&PlotModel::constellationsEnabled}};
      QList<QPair<QCheckBox *,bool PlotModel::*>> displayControls;
      int optionIndex=0;
      for (const auto &option:displayOptions) {
         auto *control=new QCheckBox(option.label,displayDialog); control->setObjectName(QString("orbitDisplay_")+option.name);
         control->setChecked(data.get()->*option.value); options->addWidget(control,optionIndex/2,optionIndex%2); ++optionIndex;
         displayControls.append({control,option.value});
         connect(control,&QCheckBox::toggled,this,[this,member=option.value](bool checked) {
            data.get()->*member=checked;
            if (checked && (member==&PlotModel::starsEnabled || member==&PlotModel::constellationsEnabled) && skyRequested) skyRequested();
            drawing->refresh();
         });
      }
      auto *starDisplay=displayDialog->findChild<QCheckBox *>("orbitDisplay_stars");
      auto *constellationDisplay=displayDialog->findChild<QCheckBox *>("orbitDisplay_constellations");
      connect(starDisplay,&QCheckBox::toggled,constellationDisplay,&QCheckBox::setEnabled);
      constellationDisplay->setEnabled(starDisplay->isChecked());
      auto *displayClose=new QDialogButtonBox(QDialogButtonBox::Close,displayDialog); displayLayout->addWidget(displayClose);
      connect(displayClose,&QDialogButtonBox::rejected,displayDialog,&QDialog::reject);
      auto *displayAction=bar->addAction(icon(PlotIcon::Display),"Display…"); displayAction->setObjectName("orbitDisplayAction");
      displayAction->setToolTip("Display settings");
      connect(displayAction,&QAction::triggered,this,[this,displayDialog,displayControls,constellationDisplay] {
         for (const auto &control:displayControls) { const QSignalBlocker block(control.first); control.first->setChecked(data.get()->*control.second); }
         constellationDisplay->setEnabled(data->starsEnabled);
         displayDialog->show(); displayDialog->raise(); displayDialog->activateWindow();
      });
      displayDialog->resize(410,240);
      auto *scriptView=bar->addAction(icon(PlotIcon::ScriptView),"Script view"); scriptView->setObjectName("orbitScriptView");
      scriptView->setToolTip("Restore the scripted camera, tracking and scale");
      connect(scriptView,&QAction::triggered,drawing,&PlotCanvas::scriptView);
      auto *resetView=bar->addAction(icon(PlotIcon::ResetView),"Reset view"); resetView->setObjectName("orbitResetView");
      resetView->setToolTip("Reset the selected camera to its default pose (Space in the plot)");
      auto *resetShortcut=new QShortcut(QKeySequence(Qt::Key_Space),drawing); resetShortcut->setObjectName("orbitResetShortcut");
      resetShortcut->setContext(Qt::WidgetWithChildrenShortcut);
      connect(resetShortcut,&QShortcut::activated,resetView,&QAction::trigger);
      connect(resetView,&QAction::triggered,drawing,&PlotCanvas::resetView);
      auto *sunlight=bar->addAction(icon(PlotIcon::Sunlight),"Sunlight");
      sunlight->setObjectName("orbitSunlight"); sunlight->setCheckable(true); sunlight->setChecked(data->sunlight);
      sunlight->setToolTip("Use the mission's Sun position; turn off for lighting from the camera");
      connect(sunlight,&QAction::toggled,this,[this](bool checked) { data->sunlight=checked; drawing->refresh(); });
   }
   if (data->kind==PlotModel::Kind::GroundTrack) {
      auto *layers=new QMenu("Map overlays",bar); layers->setObjectName("groundMapOverlays");
      layers->setIcon(icon(PlotIcon::Layers));
      auto *layerAction=layers->menuAction(); layerAction->setObjectName("groundMapOverlaysAction");
      layerAction->setToolTip("Map overlays, with detail increasing as you zoom in");
      layerAction->setEnabled(data->groundBody=="Earth");
      for (const auto &item:QList<QPair<QString,bool GroundMapOverlayOptions::*>>{
              {"Country boundaries",&GroundMapOverlayOptions::countries},
              {"US counties",&GroundMapOverlayOptions::counties},
              {"Cities and towns",&GroundMapOverlayOptions::cities}}) {
         auto *action=layers->addAction(item.first); action->setCheckable(true);
         action->setChecked(data->mapOverlays.*item.second);
         action->setObjectName(item.second==&GroundMapOverlayOptions::countries ? "groundCountries" :
                               item.second==&GroundMapOverlayOptions::counties ? "groundCounties" : "groundCities");
         connect(action,&QAction::toggled,this,[this,field=item.second](bool checked) {
            data->mapOverlays.*field=checked; drawing->refresh();
         });
      }
      layers->addSeparator();
      auto *credits=layers->addAction("Map data…");
      connect(credits,&QAction::triggered,this,[this] {
         QMessageBox::information(this,"Map data",
            "Countries and 7,342 cities/towns: Natural Earth 5.1.1/5.1.2 (public domain).\n"
            "US county boundaries: US Census Bureau 2025, 1:5 million.\n\n"
            "County boundaries and smaller places appear as you zoom in. Labels adapt to available space.\n"
            "naturalearthdata.com · census.gov");
      });
      bar->addAction(layerAction);
      if (auto *button=qobject_cast<QToolButton *>(bar->widgetForAction(layerAction)))
         button->setPopupMode(QToolButton::InstantPopup);
   }
   if (data->kind==PlotModel::Kind::XY) {
      auto *style=bar->addAction(icon(PlotIcon::Style),"Style…"); style->setObjectName("plotStyleAction");
      style->setToolTip("Plot style");
      connect(style,&QAction::triggered,this,&PlotWidget::editPlotStyle);
      auto *exportAction=bar->addAction(icon(PlotIcon::ExportData),"Export data…"); exportAction->setObjectName("plotExportData");
      exportAction->setToolTip("Save all retained curves, including points outside the visible range");
      connect(exportAction,&QAction::triggered,this,[this] {
         const auto path=QFileDialog::getSaveFileName(this,"Export plot data",QFileInfo(data->title).fileName()+".txt","Text files (*.txt);;All files (*)");
         if (path.isEmpty()) return;
         const auto error=exportData(path); if (!error.isEmpty()) QMessageBox::warning(this,"Could not export plot data",error);
      });
   }
   auto *save = bar->addAction(icon(PlotIcon::SaveImage),"Save image…"); save->setObjectName("plotSaveImage");
   save->setToolTip("Save plot image");
   connect(save,&QAction::triggered,this,[this] {
      const auto path=QFileDialog::getSaveFileName(this,"Save plot image",data->title+".png","PNG image (*.png)");
      if (path.isEmpty()) return;
      const auto error=exportImage(path);
      if (!error.isEmpty()) QMessageBox::warning(this,"Could not save plot",error);
   });
   auto *contextMenu=new QMenu(this); contextMenu->setObjectName("plotContextMenu");
   contextMenu->addActions(bar->actions());
   auto *more=new QToolButton(transport); more->setObjectName("plotActionsButton");
   more->setIcon(icon(PlotIcon::More));
   more->setToolTip("Plot actions"); more->setAccessibleName("Plot actions");
   more->setPopupMode(QToolButton::InstantPopup); more->setMenu(contextMenu);
   QWidget *buttonGroup=nullptr,*positionRow=nullptr,*speedGroup=nullptr;
   QToolButton *modeButton=nullptr;
   timeline = new QSlider(Qt::Horizontal,this); timeline->setObjectName("plotTimeline"); timeline->setRange(0,1000); timeline->setValue(1000);
   timeline->hide();
   timer = new QTimer(this); timer->setObjectName("plotReplayTimer"); timer->setInterval(30);
   replayMode=new QComboBox(this); replayMode->setObjectName("plotReplayMode");
   replayMode->addItem("Propagation steps",static_cast<int>(PlotReplayMode::PropagationSteps));
   replayMode->addItem("Interpolated steps",static_cast<int>(PlotReplayMode::InterpolatedSteps));
   replayMode->setCurrentIndex(1);
   replayMode->setToolTip("Uniform simulation-time interpolation within connected Orbit/Ground Track history; XY uses recorded samples");
   replayMode->setAccessibleName("Playback mode");
   replayMode->hide();
   connect(replayMode,&QComboBox::currentIndexChanged,this,[this] {
      if (replayRequested) replayRequested();
      if (simulationClock && simulationRequested) simulationRequested(SimulationCommand::Mode,replayMode->currentData().toInt()); else updateReplayFrame();
   });
   if (data->kind != PlotModel::Kind::XY) {
      buttonGroup=new QWidget(transport);
      auto *buttons=new QHBoxLayout(buttonGroup); buttons->setContentsMargins(0,0,0,0); buttons->setSpacing(2);
      positionRow=new QWidget(transport);
      auto *position=new QHBoxLayout(positionRow); position->setContentsMargins(0,0,0,0); position->setSpacing(8);
      replayScope=new QLabel("This view",positionRow); replayScope->setObjectName("plotPlaybackScope");
      replayScope->setToolTip("These controls affect this view and release linked all-plot playback");
      position->addWidget(replayScope);
      auto addPlaybackAction=[&](QStyle::StandardPixmap icon,const QString &text,QHBoxLayout *row=nullptr) {
         auto *action=new QAction(standardActionIcon(icon,this),text,transport);
         auto *button=new QToolButton(transport); button->setDefaultAction(action);
         button->setToolButtonStyle(Qt::ToolButtonIconOnly); button->setSizePolicy(QSizePolicy::Fixed,QSizePolicy::Fixed);
         button->setAccessibleName(text);
         connect(action,&QAction::changed,button,[button,action] { button->setAccessibleName(action->text()); });
         (row ? row : buttons)->addWidget(button);
         return action;
      };
      auto *start=addPlaybackAction(QStyle::SP_MediaSkipBackward,"Start"); start->setObjectName("plotReplayStart");
      start->setToolTip("Pause and return to the start of retained history");
      replay=addPlaybackAction(QStyle::SP_MediaPlay,"Play"); replay->setObjectName("plotReplayPlay"); replay->setCheckable(true);
      replay->setToolTip("Play or pause recorded history; resumes from the current position");
      auto *latest=addPlaybackAction(QStyle::SP_MediaSkipForward,"Latest"); latest->setObjectName("plotReplayLatest");
      latest->setToolTip("Stop playback and follow the latest available data");
      connect(start,&QAction::triggered,this,[this] { if (replayRequested) replayRequested(); if (simulationClock && simulationRequested) { simulationRequested(SimulationCommand::Start,0); return; } replay->setChecked(false); timeline->setValue(0); });
      connect(latest,&QAction::triggered,this,[this] { if (replayRequested) replayRequested(); if (simulationClock && simulationRequested) { simulationRequested(SimulationCommand::Latest,0); return; } replay->setChecked(false); timeline->setValue(1000); });
      connect(replay,&QAction::triggered,this,[this] { if (replayRequested) replayRequested(); });
      connect(replay,&QAction::toggled,this,[this](bool checked) {
         replay->setText(checked ? "Pause" : "Play");
         replay->setIcon(standardActionIcon(checked ? QStyle::SP_MediaPause : QStyle::SP_MediaPlay,this));
         if (simulationClock && simulationRequested) { timer->stop(); simulationRequested(SimulationCommand::Play,checked); }
         else if (checked) { if (replayProgress>=1000) timeline->setValue(0); timer->start(); } else timer->stop();
      });
      timeline->setToolTip("Position within retained mission history"); timeline->setAccessibleName("Playback position");
      timeline->setMinimumWidth(100); timeline->setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Preferred);
      position->addWidget(timeline,1); timeline->show();
      replayPosition=new QLabel("Latest",transport); replayPosition->setObjectName("plotReplayPosition");
      replayPosition->setMinimumWidth(replayPosition->fontMetrics().horizontalAdvance("Latest")+8); position->addWidget(replayPosition);
      speedGroup=new QWidget(transport);
      auto *speedLayout=new QHBoxLayout(speedGroup); speedLayout->setContentsMargins(0,0,0,0); speedLayout->setSpacing(2);
      auto *speed=new QComboBox(transport); speed->setSizePolicy(QSizePolicy::Fixed,QSizePolicy::Fixed); playbackSpeed=speed; speed->setObjectName("plotReplaySpeed"); speed->setAccessibleName("Playback speed");
      speed->setToolTip("Animation speed: 1× sweeps recorded history in about 3 seconds; this is not a real-time multiplier");
      for (double rate:plotReplaySpeeds) speed->addItem(QString::number(rate)+QString::fromUtf8("×"),rate);
      speed->setCurrentIndex(speed->findData(1.));
      auto *slower=new QAction("Slower",transport); slower->setObjectName("plotReplaySlower");
      speedLayout->addWidget(speed);
      auto *faster=new QAction("Faster",transport); faster->setObjectName("plotReplayFaster");
      slower->setToolTip("Decrease playback speed"); faster->setToolTip("Increase playback speed");
      connect(slower,&QAction::triggered,this,[speed] { speed->setCurrentIndex(std::max(0,speed->currentIndex()-1)); });
      connect(faster,&QAction::triggered,this,[speed] { speed->setCurrentIndex(std::min(speed->count()-1,speed->currentIndex()+1)); });
      auto syncSpeed=[speed,slower,faster] {
         slower->setEnabled(speed->currentIndex()>0); faster->setEnabled(speed->currentIndex()+1<speed->count());
      };
      connect(speed,&QComboBox::currentIndexChanged,this,syncSpeed); syncSpeed();
      connect(speed,&QComboBox::currentIndexChanged,this,[this,speed] { if (simulationClock && simulationRequested) simulationRequested(SimulationCommand::Multiplier,speed->currentData().toDouble()); });
      contextMenu->addSeparator();
      auto *playbackMenu=contextMenu->addMenu("Playback"); playbackMenu->setObjectName("plotPlaybackMenu");
      playbackMenu->addAction(start); playbackMenu->addAction(replay); playbackMenu->addAction(latest);
      auto *modeMenu=playbackMenu->addMenu("Playback mode"); modeMenu->setObjectName("plotReplayModeMenu");
      auto *modes=new QActionGroup(modeMenu); modes->setExclusive(true);
      for (int index=0;index<replayMode->count();++index) {
         auto *action=modeMenu->addAction(replayMode->itemText(index));
         action->setCheckable(true); action->setChecked(index==replayMode->currentIndex()); modes->addAction(action);
         connect(action,&QAction::triggered,replayMode,[this,index] { replayMode->setCurrentIndex(index); });
      }
      modeButton=new QToolButton(transport); modeButton->setObjectName("plotReplayModeButton");
      modeButton->setIcon(icon(PlotIcon::ReplayMode));
      modeButton->setAccessibleName("Playback mode"); modeButton->setPopupMode(QToolButton::InstantPopup); modeButton->setMenu(modeMenu);
      connect(replayMode,&QComboBox::currentIndexChanged,this,&PlotWidget::updateReplayModeUi);
      connect(modeMenu,&QMenu::aboutToShow,this,&PlotWidget::updateReplayModeUi);
      updateReplayModeUi();
      auto *speedMenu=playbackMenu->addMenu("Playback speed"); auto *speeds=new QActionGroup(speedMenu); speeds->setExclusive(true);
      for (int index=0;index<speed->count();++index) {
         auto *action=speedMenu->addAction(speed->itemText(index)); action->setCheckable(true);
         action->setChecked(index==speed->currentIndex()); speeds->addAction(action);
         connect(action,&QAction::triggered,speed,[speed,index] { speed->setCurrentIndex(index); });
      }
      connect(speedMenu,&QMenu::aboutToShow,speedMenu,[speed,speeds] {
         const auto actions=speeds->actions();
         for (int index=0;index<actions.size();++index) actions[index]->setChecked(index==speed->currentIndex());
      });
      speedMenu->addSeparator(); speedMenu->addAction(slower); speedMenu->addAction(faster);
      simulationRateRow=new QWidget(transport); auto *rateLayout=new QHBoxLayout(simulationRateRow); rateLayout->setContentsMargins(0,0,0,0); rateLayout->setSpacing(6);
      auto *rateLabel=new QLabel("Simulation s/s",simulationRateRow); rateLayout->addWidget(rateLabel);
      simulationRate=new QLineEdit(simulationRateRow); simulationRate->setObjectName("plotSimulationRate");
      simulationRate->setFixedWidth(simulationRate->fontMetrics().horizontalAdvance("-123456.789")+20);
      simulationRate->setAccessibleName("Simulation seconds per wall second"); rateLabel->setBuddy(simulationRate);
      rateLayout->addWidget(simulationRate); simulationRateRow->hide();
      connect(simulationRate,&QLineEdit::editingFinished,this,[this] {
         bool ok=false; const double rate=simulationRate->text().toDouble(&ok);
         if (ok && std::isfinite(rate) && simulationRequested) simulationRequested(SimulationCommand::Rate,rate);
         else if (simulationClock) { simulationRate->setText(QString::number(simulationClock->rate,'g',17)); simulationRate->setToolTip("Enter a finite signed rate; zero holds the clock."); }
      });
      connect(timer,&QTimer::timeout,this,[this,speed] {
         replayProgress=std::min(1000.,replayProgress+10*speed->currentData().toDouble());
         { const QSignalBlocker block(timeline); timeline->setValue(qRound(replayProgress)); }
         updateReplayFrame();
         if (replayProgress>=1000) replay->setChecked(false);
      });
      connect(timeline,&QSlider::sliderPressed,this,[this] { if (replayRequested) replayRequested(); if (simulationClock && simulationRequested) simulationRequested(SimulationCommand::Play,0); else replay->setChecked(false); });

   }
   contextMenu->addSeparator(); contextMenu->addAction(toggleToolbar);
   const auto showContext=[contextMenu](QWidget *widget,const QPoint &position) { contextMenu->popup(widget->mapToGlobal(position)); };
   drawing->setContextMenuPolicy(Qt::CustomContextMenu);
   connect(drawing,&QWidget::customContextMenuRequested,this,[this,showContext](const QPoint &position) { showContext(drawing,position); });
   setContextMenuPolicy(Qt::CustomContextMenu);
   connect(this,&QWidget::customContextMenuRequested,this,[this,showContext](const QPoint &position) { showContext(this,position); });
   transport->configure(bar,buttonGroup,modeButton,speedGroup,simulationRateRow,positionRow,more);
   connect(timeline,&QSlider::valueChanged,this,[this] { replayProgress=timeline->value(); if (replayRequested) replayRequested(); if (simulationClock && simulationRequested) simulationRequested(SimulationCommand::Seek,timeline->value()/1000.); else updateReplayFrame(); });
   layout->addWidget(drawing,1);
}
void PlotWidget::setPlotToolbarVisible(bool visible)
{
   plotToolbar->setVisible(visible);
   if (transportControls) transportControls->setVisible(visible);
   restoreToolbar->setVisible(!visible);
   if (auto *action=findChild<QAction *>("plotToggleToolbar")) { const QSignalBlocker block(action); action->setChecked(visible); }
}
void PlotWidget::setSimulationClock(const std::optional<PlotSimulationClocks::State> &state,const QString &root)
{
   simulationClock=state;
   replayClockRoot=root;
   setReplayLinked(replayLinked);
   if (simulationRateRow) simulationRateRow->setVisible(state.has_value());
   if (!state) return;
   timer->stop();
   if (replay) {
      { const QSignalBlocker block(replay); replay->setChecked(state->playing); }
      replay->setText(state->playing ? "Pause" : "Play");
      replay->setIcon(standardActionIcon(state->playing ? QStyle::SP_MediaPause : QStyle::SP_MediaPlay,this));
   }
   if (playbackSpeed) { const QSignalBlocker block(playbackSpeed); playbackSpeed->setCurrentIndex(playbackSpeed->findData(state->multiplier)); playbackSpeed->setToolTip("Multiplier of the shared simulation clock rate");
      if (auto *slower=findChild<QAction *>("plotReplaySlower")) slower->setEnabled(playbackSpeed->currentIndex()>0);
      if (auto *faster=findChild<QAction *>("plotReplayFaster")) faster->setEnabled(playbackSpeed->currentIndex()+1<playbackSpeed->count()); }
   if (simulationRate && !simulationRate->hasFocus()) simulationRate->setText(QString::number(state->rate,'g',17));
   if (simulationRate) simulationRate->setToolTip("Shared clock: "+root+". Negative runs backward; zero holds. Editing resumes with multiplier 1×.");
   setSharedReplayMode(static_cast<PlotReplayMode>(state->mode));
   const QSignalBlocker block(timeline);
   replayProgress=state->hasRange && state->maximum>state->minimum ? 1000*(state->epoch-state->minimum)/(state->maximum-state->minimum) : 0;
   timeline->setValue(qRound(replayProgress));
   timeline->setToolTip("Absolute A1MJD interval of clock "+root);
   if (replayPosition) replayPosition->setText(state->hasRange ? QString::number(state->epoch,'f',6) : "No epoch");
   drawing->setSimulationEpoch(state->hasRange ? std::optional(state->epoch) : std::nullopt,static_cast<PlotReplayMode>(state->mode));
}
void PlotWidget::setSharedReplayMode(PlotReplayMode mode)
{
   const QSignalBlocker block(replayMode);
   replayMode->setCurrentIndex(replayMode->findData(static_cast<int>(mode)));
   updateReplayModeUi();
}
void PlotWidget::updateReplayModeUi()
{
   if (auto *button=findChild<QToolButton *>("plotReplayModeButton"))
      button->setToolTip(replayMode->currentText()+"\nChoose playback mode");
   if (auto *menu=findChild<QMenu *>("plotReplayModeMenu")) {
      const auto actions=menu->actions();
      for (int index=0;index<actions.size();++index) actions[index]->setChecked(index==replayMode->currentIndex());
   }
}
void PlotWidget::setSharedReplayPosition(double value)
{
   setReplayLinked(true);
   timer->stop();
   if (replay) {
      { const QSignalBlocker stop(replay); replay->setChecked(false); }
      replay->setText("Play"); replay->setIcon(standardActionIcon(QStyle::SP_MediaPlay,this));
   }
   drawing->setSimulationEpoch(std::nullopt,static_cast<PlotReplayMode>(replayMode->currentData().toInt()));
   const QSignalBlocker block(timeline);
   replayProgress=std::clamp(value,0.,1000.);
   timeline->setValue(qRound(replayProgress));
   updateReplayFrame();
}
void PlotWidget::setReplayLinked(bool linked)
{
   replayLinked=linked;
   if (!replayScope) return;
   replayScope->setText(linked ? "All plots" : simulationClock ? "Clock "+replayClockRoot : "This view");
   replayScope->setToolTip(linked ? "This view follows all-plot playback. Use its controls for independent playback."
      : simulationClock ? "These controls affect views linked to clock "+replayClockRoot
      : "These controls affect this view and release linked all-plot playback");
}
void PlotWidget::updateReplayFrame()
{
   if (simulationClock && data->simulationEpoch) { drawing->setSimulationEpoch(*data->simulationEpoch,static_cast<PlotReplayMode>(replayMode->currentData().toInt())); return; }
   const double value=replayProgress;
   if (replayPosition) replayPosition->setText(value==1000 ? "Latest" : QString::number(value/10.)+"%");
   if (value==1000) { drawing->setFrame(std::numeric_limits<quint64>::max()); return; }
   size_t pointCount=0;
   for (const auto &curve:data->curves) pointCount+=curve.points.size();
   if (replaySourceFrame!=data->frame || replaySourceGeneration!=data->historyGeneration || replayPointCount!=pointCount) {
      // Current solver mode discards trial samples but retains their callback
      // serials. Sweep actual retained frames, preserving their IDs so cameras
      // and vector histories still select the same publication as the curves.
      replayFrames.clear();
      for (const auto &curve:data->curves) for (const auto &point:curve.points) replayFrames.append(point.frame);
      std::sort(replayFrames.begin(),replayFrames.end());
      replayFrames.erase(std::unique(replayFrames.begin(),replayFrames.end()),replayFrames.end());
      replayTimes.clear(); replayTimes.resize(replayFrames.size());
      QVector<bool> connected(replayFrames.size(),false);
      for (const auto &curve:data->curves) for (const auto &point:curve.points) {
         const auto index=std::lower_bound(replayFrames.begin(),replayFrames.end(),point.frame)-replayFrames.begin();
         replayTimes[index].epoch=point.epoch;
         connected[index]=connected[index] || point.connect;
      }
      for (qsizetype i=1;i<replayTimes.size();++i) {
         const auto delta=replayTimes[i].epoch-replayTimes[i-1].epoch;
         replayTimes[i].time=replayTimes[i-1].time+(connected[i] && delta>0 ? delta : 0);
      }
      replaySourceFrame=data->frame; replaySourceGeneration=data->historyGeneration; replayPointCount=pointCount;
   }
   const bool interpolated=replayMode->currentData().toInt()==static_cast<int>(PlotReplayMode::InterpolatedSteps);
   if (interpolated && data->kind!=PlotModel::Kind::XY && !replayTimes.isEmpty() && replayTimes.back().time>0) {
      const double time=replayTimes.back().time*(value/1000.0);
      auto upper=std::upper_bound(replayTimes.cbegin(),replayTimes.cend(),time,[](double t,const ReplaySample &sample) { return t<sample.time; });
      const auto after=upper-replayTimes.cbegin();
      if (after<replayTimes.size()) {
         const auto before=after-1;
         const double fraction=(time-replayTimes[before].time)/(replayTimes[after].time-replayTimes[before].time);
         drawing->setReplayCursor({replayFrames[before],replayFrames[after],fraction,
            replayTimes[before].epoch+(replayTimes[after].epoch-replayTimes[before].epoch)*fraction});
         return;
      }
   }
   drawing->setFrame(replayFrames.isEmpty() ? data->frame : replayFrames[static_cast<qsizetype>((replayFrames.size()-1)*(value/1000.0))]);
}
void PlotWidget::restoreView(const PlotViewState &state)
{
   drawing->restoreView(state);
   if (auto *views=findChild<QComboBox *>("orbitCameraView")) { const QSignalBlocker block(views); views->setCurrentIndex(data->selectedCamera); }
   if (auto *projection=findChild<QComboBox *>("orbitProjection")) { const QSignalBlocker block(projection); projection->setCurrentIndex(data->perspective ? 1 : 0); }
   if (auto *fov=findChild<QDoubleSpinBox *>("orbitFieldOfView")) { const QSignalBlocker block(fov); fov->setValue(data->fieldOfView); fov->setEnabled(data->perspective); }
}

void PlotWidget::refresh()
{
   if (auto *layers=findChild<QAction *>("groundMapOverlaysAction")) layers->setEnabled(data->groundBody=="Earth");
   if (historyGeneration!=data->historyGeneration) {
      historyGeneration=data->historyGeneration;
      timer->stop();
      if (replay) replay->setChecked(false);
      const QSignalBlocker block(timeline);
      timeline->setValue(1000); replayProgress=1000;
   }
   // The retained interval moves as MaxPlotPoints evicts old samples. Resolve
   // the slider against that interval on every update, not only mouse movement.
   updateReplayFrame();
   // Opt-in, read-only observation of this completed render-update request.
   // It neither schedules refreshes nor changes data collection or replay.
   // Dynamic properties avoid a new member, signal, or public widget API.
   if (property("gmatObserveRefresh").toBool()) {
      setProperty("gmatLastRefreshFrame",QVariant::fromValue<qulonglong>(data->frame));
      setProperty("gmatRefreshSerial",property("gmatRefreshSerial").toULongLong()+1);
   }
}

void PlotWidget::editPlotStyle()
{
   QDialog dialog(this); dialog.setObjectName("plotStyleDialog"); dialog.setWindowTitle("XY plot style");
   auto *layout=new QVBoxLayout(&dialog);
   auto *tabs=new QTabWidget(&dialog); tabs->setObjectName("plotStyleTabs"); layout->addWidget(tabs);
   auto *general=new QWidget(tabs); auto *generalLayout=new QVBoxLayout(general); tabs->addTab(general,"Plot");
   auto *labels=new QFormLayout; generalLayout->addLayout(labels);
   auto label=[&](const QString &name,const QString &id,const QString &value) { auto *field=new QLineEdit(value,general); field->setObjectName(id); labels->addRow(name,field); return field; };
   auto *title=label("Title","plotTitle",data->title),*xLabel=label("X axis label","plotXLabel",data->xLabel),*yLabel=label("Y axis label","plotYLabel",data->yLabel);
   auto *grid=new QCheckBox("Show grid",&dialog),*legend=new QCheckBox("Show legend",&dialog);
   grid->setObjectName("plotGrid"); legend->setObjectName("plotLegend");
   grid->setChecked(data->grid); legend->setChecked(data->legend);
   generalLayout->addWidget(grid); generalLayout->addWidget(legend); generalLayout->addStretch();
   layout->addWidget(new QLabel("Changes apply to this plot until the mission is rebuilt.",&dialog));
   struct AxisControls { QCheckBox *minimumEnabled,*maximumEnabled; QLineEdit *minimum,*maximum; QSpinBox *ticks,*precision; };
   QVector<AxisControls> axes;
   for (int index=0;index<2;++index) {
      const auto &axis=index==0 ? data->xAxis : data->yAxis; const QString id=index==0 ? "plotXAxis" : "plotYAxis";
      auto *page=new QWidget(tabs); auto *form=new QFormLayout(page); tabs->addTab(page,index==0 ? "X axis" : "Y axis");
      auto limit=[&](const QString &name,const std::optional<double> &value,double fallback) {
         const QString unit=index==0 ? "X-axis data units" : "Y-axis data units";
         auto *enabled=new QCheckBox(name+" ("+unit+")",page); enabled->setObjectName(id+name+"Enabled"); enabled->setChecked(value.has_value());
         auto *field=new QLineEdit(QString::number(value.value_or(fallback),'g',17),page); field->setObjectName(id+name); field->setEnabled(enabled->isChecked()); form->addRow(enabled,field);
         connect(enabled,&QCheckBox::toggled,field,&QLineEdit::setEnabled); return qMakePair(enabled,field);
      };
      const auto minimum=limit("Minimum",axis.minimum,0),maximum=limit("Maximum",axis.maximum,10);
      auto spin=[&](const QString &name,int value,int low,int high) { auto *field=new QSpinBox(page); field->setObjectName(id+name); field->setRange(low,high); field->setValue(value); form->addRow(name,field); return field; };
      axes.append({minimum.first,maximum.first,minimum.second,maximum.second,spin("Ticks",axis.ticks,1,index==0 ? 20 : 25),spin("Precision",axis.precision,2,16)});
   }
   auto *curves=new QWidget(tabs); auto *curveLayout=new QVBoxLayout(curves); tabs->addTab(curves,"Curves");
   auto *selector=new QComboBox(curves); selector->setObjectName("styleCurve"); curveLayout->addWidget(selector);
   auto *pages=new QStackedWidget(curves); curveLayout->addWidget(pages);
   QVector<std::function<void()>> apply;
   for (auto it=data->curves.cbegin();it!=data->curves.cend();++it) {
      const auto key=it.key(); const auto &curve=it.value();
      selector->addItem(curve.name);
      auto *page=new QWidget(pages); page->setObjectName("curveStyle_"+QString::number(key));
      auto *form=new QFormLayout(page); pages->addWidget(page);
      auto check=[&](const QString &name,bool value) {
         auto *box=new QCheckBox(page); box->setObjectName(name); box->setChecked(value); form->addRow(name,box); return box;
      };
      auto *visible=check("Visible",curve.visible),*lines=check("Lines",curve.lines),*markers=check("Markers",curve.markers),*errors=check("Error bars",curve.errorBars);
      auto spin=[&](const QString &name,int value,int maximum) {
         auto *box=new QSpinBox(page); box->setObjectName(name); box->setRange(1,maximum); box->setValue(value);
         box->setToolTip("Qt logical pixels on the display; independent of the plotted data units.");
         form->addRow(name+" (pixels)",box); return box;
      };
      auto *width=spin("Line width",curve.width,20),*size=spin("Marker size",curve.markerSize,30);
      auto *style=new QComboBox(page); style->setObjectName("Line style");
      const QStringList styles={"Solid","Dotted","Long dash","Short dash","Dash-dot","None"};
      const int codes[]={100,101,102,103,104,106};
      for (int i=0;i<styles.size();++i) style->addItem(styles[i],codes[i]);
      if (style->findData(curve.lineStyle)<0) style->addItem("Current style",curve.lineStyle);
      style->setCurrentIndex(style->findData(curve.lineStyle)); form->addRow("Line style",style);
      auto *marker=new QComboBox(page); marker->setObjectName("Marker shape");
      marker->addItems({"Cross","Circle","Plus","Star","Square","Diamond","Crossed square","Triangle up","Triangle down","Circled plus"});
      marker->setCurrentIndex(curve.markerType); form->addRow("Marker shape",marker);
      auto *color=new QPushButton(curve.color.name(),page); color->setObjectName("Curve color"); color->setProperty("selectedColor",curve.color); form->addRow("Color",color);
      connect(color,&QPushButton::clicked,&dialog,[&dialog,color] {
         const auto chosen=QColorDialog::getColor(color->property("selectedColor").value<QColor>(),&dialog,"Curve color");
         if (chosen.isValid()) { color->setProperty("selectedColor",chosen); color->setText(chosen.name()); }
      });
      apply.append([=] {
         auto found=data->curves.find(key); if (found==data->curves.end()) return;
         auto &curve=found.value(); const auto chosen=color->property("selectedColor").value<QColor>();
         for (auto &point:curve.points) {
            if (chosen!=curve.color) point.color=chosen;
            if (marker->currentIndex()!=curve.markerType) point.marker=marker->currentIndex();
         }
         curve.color=chosen; curve.markerType=marker->currentIndex(); curve.visible=visible->isChecked();
         curve.lines=lines->isChecked(); curve.markers=markers->isChecked(); curve.errorBars=errors->isChecked();
         curve.width=width->value(); curve.markerSize=size->value(); curve.lineStyle=style->currentData().toInt();
      });
   }
   connect(selector,&QComboBox::currentIndexChanged,pages,&QStackedWidget::setCurrentIndex);
   auto *buttons=new QDialogButtonBox(QDialogButtonBox::Ok|QDialogButtonBox::Cancel,&dialog); layout->addWidget(buttons);
   auto *status=new QLabel(&dialog); status->setObjectName("plotAxisStatus"); status->setWordWrap(true); layout->insertWidget(layout->count()-1,status);
   auto validate=[axes,status,buttons] {
      QString error;
      for (const auto &axis:axes) {
         bool minOk=true,maxOk=true; const double minimum=axis.minimum->text().toDouble(&minOk),maximum=axis.maximum->text().toDouble(&maxOk);
         auto valid=[](double value,bool ok) { return ok && std::isfinite(value) && std::abs(value)<=1e100; };
         if ((axis.minimumEnabled->isChecked() && !valid(minimum,minOk)) || (axis.maximumEnabled->isChecked() && !valid(maximum,maxOk))) error="Enter a finite axis limit between -1e100 and 1e100.";
         else if (axis.minimumEnabled->isChecked() && axis.maximumEnabled->isChecked() && minimum>=maximum) error="Each axis minimum must be less than its maximum.";
      }
      status->setText(error); buttons->button(QDialogButtonBox::Ok)->setEnabled(error.isEmpty());
   };
   for (const auto &axis:axes) {
      connect(axis.minimum,&QLineEdit::textChanged,&dialog,[validate] { validate(); }); connect(axis.maximum,&QLineEdit::textChanged,&dialog,[validate] { validate(); });
      connect(axis.minimumEnabled,&QCheckBox::toggled,&dialog,[validate] { validate(); }); connect(axis.maximumEnabled,&QCheckBox::toggled,&dialog,[validate] { validate(); });
   }
   validate();
   connect(buttons,&QDialogButtonBox::accepted,&dialog,&QDialog::accept);
   connect(buttons,&QDialogButtonBox::rejected,&dialog,&QDialog::reject);
   if (dialog.exec()!=QDialog::Accepted) return;
   if (!buttons->button(QDialogButtonBox::Ok)->isEnabled()) return;
   bool changedLimits=false;
   for (int index=0;index<axes.size();++index) {
      const auto &controls=axes[index]; auto &axis=index==0 ? data->xAxis : data->yAxis;
      const auto minimum=controls.minimumEnabled->isChecked() ? std::optional<double>(controls.minimum->text().toDouble()) : std::nullopt;
      const auto maximum=controls.maximumEnabled->isChecked() ? std::optional<double>(controls.maximum->text().toDouble()) : std::nullopt;
      changedLimits|=minimum!=axis.minimum || maximum!=axis.maximum; axis.minimum=minimum; axis.maximum=maximum; axis.ticks=controls.ticks->value(); axis.precision=controls.precision->value();
   }
   data->title=title->text(); data->xLabel=xLabel->text(); data->yLabel=yLabel->text();
   data->grid=grid->isChecked(); data->legend=legend->isChecked();
   for (const auto &change:apply) change();
   if (changedLimits) drawing->fit(); else drawing->refresh();
}

void PlotWidget::setProjectionSaver(std::function<QString(bool,double)> callback)
{
   projectionSaver=std::move(callback);
   if (saveProjection) saveProjection->setEnabled(bool(projectionSaver));
}

void PlotWidget::setProtectedPaths(std::function<QStringList()> callback) { protectedPaths=std::move(callback); }
QString PlotWidget::exportData(const QString &path) const
{
   if (data->kind!=PlotModel::Kind::XY) return "Only XY plots have this data export format.";
   const auto error=exportPathError(path); if (!error.isEmpty()) return error;
   QSaveFile file(path);
   if (!file.open(QIODevice::WriteOnly)) return "Cannot export plot data: "+file.errorString();
   QTextStream output(&file); output.setLocale(QLocale::c()); output.setRealNumberPrecision(17);
   // Retain wx's title/axis headers and per-curve X,Y sections. Full stored
   // double precision is independent of the viewer's tick-label precision.
   output<<data->title<<'\n'<<data->xLabel<<"   "<<data->yLabel<<'\n';
   for (const auto &curve:data->curves) {
      output<<curve.name<<'\n';
      for (const auto &point:curve.points) output<<point.x<<", "<<point.y<<'\n';
      output<<'\n';
   }
   output.flush();
   if (output.status()!=QTextStream::Ok) { file.cancelWriting(); return "Cannot export plot data: "+file.errorString(); }
   if (!file.commit()) return "Cannot export plot data: "+file.errorString();
   return {};
}
QString PlotWidget::exportPathError(const QString &path) const
{
   if (path.isEmpty()) return "Choose a file for the plot export.";
   const QFileInfo destination(path);
   if (protectedPaths) for (const auto &name:protectedPaths()) {
      if (name.isEmpty()) continue;
      const QFileInfo input(name);
      if (destination.absoluteFilePath()==input.absoluteFilePath() || (!destination.canonicalFilePath().isEmpty() && destination.canonicalFilePath()==input.canonicalFilePath()))
         return "Choose a different file; plot export cannot overwrite an open mission, startup file or mission output.";
   }
   return {};
}
QString PlotWidget::exportImage(const QString &path)
{
   const auto error=exportPathError(path); if (!error.isEmpty()) return error;
   const auto image=drawing->captureImage();
   if (image.isNull()) return "The plot image is not ready. Let any model loading finish and try again.";
   QSaveFile file(path);
   if (!file.open(QIODevice::WriteOnly)) return "Cannot save plot image: "+file.errorString();
   if (!image.save(&file,"PNG")) { file.cancelWriting(); return "Cannot save plot image: "+file.errorString(); }
   if (!file.commit()) return "Cannot save plot image: "+file.errorString();
   return {};
}
