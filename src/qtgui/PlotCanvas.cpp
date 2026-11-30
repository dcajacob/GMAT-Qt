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


namespace {
void drawMarker(QPainter &painter,QPointF p,int type,double size,const QColor &color,bool highlight)
{
   painter.save();
   // Keep a one-pixel stroke visible when a logical pixel is smaller than a
   // physical display pixel. Normal and high-DPI marker widths are unchanged.
   QPen pen(color,1);
   const auto ratio=painter.device()->devicePixelRatioF();
   if (ratio>0 && ratio<1) pen.setWidthF(1/ratio);
   painter.setPen(pen); painter.setBrush(Qt::NoBrush);
   const double r=size/2;
   auto cross=[&] { painter.drawLine(p+QPointF(-r,-r),p+QPointF(r,r)); painter.drawLine(p+QPointF(-r,r),p+QPointF(r,-r)); };
   auto plus=[&] { painter.drawLine(p+QPointF(-r,0),p+QPointF(r,0)); painter.drawLine(p+QPointF(0,-r),p+QPointF(0,r)); };
   switch (type) {
   case 0: cross(); break;
   case 1: painter.drawEllipse(p,r,r); break;
   case 2: plus(); break;
   case 3: cross(); plus(); break;
   case 4: painter.drawRect(QRectF(p-QPointF(r,r),QSizeF(size,size))); break;
   case 5: painter.drawPolygon(QPolygonF({p+QPointF(0,-r),p+QPointF(r,0),p+QPointF(0,r),p+QPointF(-r,0)})); break;
   case 6: cross(); painter.drawRect(QRectF(p-QPointF(r,r),QSizeF(size,size))); break;
   case 7: case 8: {
      const double sign=type==7 ? 1 : -1;
      painter.drawPolygon(QPolygonF({p+QPointF(0,-r*sign),p+QPointF(r,r*sign),p+QPointF(-r,r*sign)})); break;
   }
   case 9: painter.drawEllipse(p,r,r); plus(); break;
   }
   if (highlight) painter.drawEllipse(p,r+3,r+3);
   painter.restore();
}
QPen curvePen(const PlotCurve &curve,const QColor &color)
{
   QPen pen(color,curve.width,curve.style);
   switch (curve.lineStyle) {
   case 101: pen.setStyle(Qt::DotLine); break;
   case 102: pen.setDashPattern({8,4}); break;
   case 103: pen.setDashPattern({4,2}); break;
   case 104: pen.setStyle(Qt::DashDotLine); break;
   case 106: pen.setStyle(Qt::NoPen); break;
   default: break;
   }
   return pen;
}
}

PlotCanvas::PlotCanvas(std::shared_ptr<PlotModel> model, QWidget *parent) : QWidget(parent), data(std::move(model))
{
   setMinimumSize(200, 140);
   setMouseTracking(true);
   const bool regionZoom=data->kind==PlotModel::Kind::XY || data->kind==PlotModel::Kind::GroundTrack;
   if (regionZoom || data->kind==PlotModel::Kind::Orbit) setFocusPolicy(Qt::StrongFocus);
   if (regionZoom) {
      selectionBand=new QRubberBand(QRubberBand::Rectangle,this);
      selectionBand->setObjectName(data->kind==PlotModel::Kind::XY ? "xyZoomSelection" : "groundZoomSelection");
   }
   standardTooltip=regionZoom ?
      "Drag: zoom to region · Shift-drag: pan · Wheel: zoom · Escape: cancel selection · Double-click: fit" :
      "Wheel: zoom · Drag: rotate orbit or pan chart · Shift-drag: pan orbit · Double-click: fit";
   setToolTip(standardTooltip);
   if (data->kind==PlotModel::Kind::Orbit && QGuiApplication::platformName()!="offscreen" && QGuiApplication::platformName()!="minimal")
      renderer=new OrbitRenderer(data,this);
   if (data->userView) restoreView(*data->userView);
   else if (data->scriptedCamera) scriptView();
}
void PlotCanvas::refresh()
{
   cancelSelection(); xyTransformValid=false;
   if (data->kind==PlotModel::Kind::Orbit) data->userView=PlotViewState{zoom,yaw,pitch,pan,data->fitCamera,data->perspective,data->fieldOfView,
      data->cameraViews.isEmpty() ? QString() : data->cameraViews[data->selectedCamera].name,data->resetCamera,orbitRotation};
   QStringList details{data->title};
   if (!data->xLabel.isEmpty()) details << "X: "+data->xLabel;
   if (!data->yLabel.isEmpty()) details << "Y: "+data->yLabel;
   if (data->legend) for (const auto &curve:data->curves) if (curve.visible && (data->kind!=PlotModel::Kind::Orbit || curve.drawsContent())) details << curve.name;
   details << (selectionBand ?
      "Drag: zoom to region · Shift-drag: pan · Wheel: zoom · Escape: cancel selection · Double-click: fit" :
      "Wheel: zoom · Drag: rotate orbit or pan chart · Shift-drag: pan orbit · Double-click: fit");
   standardTooltip=details.join('\n').toHtmlEscaped().replace("\n","<br>");
   groundTransformValid=false;
   if (data->kind==PlotModel::Kind::GroundTrack && !groundCoordinates.isEmpty())
      setAccessibleDescription(plotUtcCaption(*data,visibleFrame)+"\n"+groundCoordinates);
   else clearGroundReadout();
   if (renderer) renderer->setView(zoom,yaw,pitch,pan,visibleFrame,orbitRotation); else update();
}
QImage PlotCanvas::captureImage() { return renderer ? renderer->captureImage() : grab().toImage(); }
void PlotCanvas::resizeEvent(QResizeEvent *event) { cancelSelection(); xyTransformValid=false; groundTransformValid=false; clearGroundReadout(); QWidget::resizeEvent(event); if (renderer) renderer->setGeometry(rect()); }
void PlotCanvas::fit() { selectionView.reset(); zoom = 1; pan = {}; data->fitCamera=true; refresh(); }
void PlotCanvas::scriptView() {
   if (!data->scriptedCamera) return;
   zoom=1; pan={}; yaw=0; pitch=0; orbitRotation.reset(); data->fitCamera=false; data->resetCamera=false; refresh();
}
void PlotCanvas::resetView()
{
   orbitRotation.reset();
   if (!data->scriptedCamera) { yaw=.55; pitch=.45; fit(); return; }
   const bool named=data->selectedCamera>0 && data->selectedCamera<data->cameraViews.size();
   data->resetCamera=named ? data->cameraViews[data->selectedCamera].reset.has_value() : data->resetView.has_value();
   zoom=1; pan={}; yaw=0; pitch=0; data->fitCamera=false; refresh();
}
void PlotCanvas::restoreView(const PlotViewState &state)
{
   // Copy because refresh replaces data->userView, which can own the argument.
   const auto saved=state;
   zoom=saved.zoom; yaw=saved.yaw; pitch=saved.pitch; pan=saved.pan; orbitRotation=saved.orbitRotation; data->fitCamera=saved.fit; data->resetCamera=saved.reset;
   for (int i=0;i<data->cameraViews.size();++i) if (data->cameraViews[i].name==saved.camera) { data->selectedCamera=i; break; }
   data->perspective=saved.perspective; data->fieldOfView=saved.fieldOfView;
   if (!data->cameraViews.isEmpty()) { data->cameraViews[data->selectedCamera].perspective=saved.perspective; data->cameraViews[data->selectedCamera].fieldOfView=saved.fieldOfView; }
   refresh();
}
void PlotCanvas::setFrame(quint64 value) { plotSetSimulationEpoch(*data,std::nullopt,PlotReplayMode::PropagationSteps); plotSetReplayCursor(*data,{}); visibleFrame = value; refresh(); }
void PlotCanvas::setSimulationEpoch(std::optional<double> epoch,PlotReplayMode mode)
{
   plotSetSimulationEpoch(*data,epoch,mode);
   visibleFrame=std::numeric_limits<quint64>::max();
   refresh();
}
void PlotCanvas::setReplayCursor(const PlotReplayCursor &cursor) {
   plotSetSimulationEpoch(*data,std::nullopt,PlotReplayMode::InterpolatedSteps); plotSetReplayCursor(*data,cursor); visibleFrame=cursor.before; refresh();
}
void PlotCanvas::zoomBy(double steps) { zoom = std::clamp(zoom * std::pow(1.15, steps), 0.02, 200.0); refresh(); }
void PlotCanvas::setViewAngles(double azimuth, double elevation) { yaw = azimuth; pitch = elevation; orbitRotation.reset(); refresh(); }
void PlotCanvas::cancelSelection()
{
   selectionStart.reset();
   if (selectionBand) selectionBand->hide();
}
bool PlotCanvas::event(QEvent *event)
{
   if (event->type()==QEvent::Hide || event->type()==QEvent::WindowDeactivate || event->type()==QEvent::UngrabMouse) cancelSelection();
   return QWidget::event(event);
}
void PlotCanvas::keyPressEvent(QKeyEvent *event)
{
   if (event->key()==Qt::Key_Escape && selectionStart) { cancelSelection(); event->accept(); return; }
   QWidget::keyPressEvent(event);
}
void PlotCanvas::mousePressEvent(QMouseEvent *event)
{
   cancelSelection(); lastMouse=event->position();
   if (selectionBand || data->kind==PlotModel::Kind::Orbit) setFocus(Qt::MouseFocusReason);
   if (selectionBand && event->button()==Qt::LeftButton && !(event->modifiers() & Qt::ShiftModifier)) {
      // Use the mapping actually painted, including local ranges, wheel zoom,
      // pan, dynamic label gutters and logical pixels at the current DPR.
      repaint();
      const bool ground=data->kind==PlotModel::Kind::GroundTrack;
      const auto &transform=ground ? groundToCanvas : xyToCanvas;
      const auto viewport=ground ? groundViewport.intersected(transform.mapRect(QRectF(-180,-90,360,180))) : xyViewport;
      bool invertible=false; const auto inverse=transform.inverted(&invertible);
      if ((ground ? groundTransformValid : xyTransformValid) && invertible && viewport.contains(lastMouse)) {
         if (ground) clearGroundReadout();
         selectionStart=lastMouse; selectionViewport=viewport; selectionToData=inverse;
         selectionBand->setGeometry(QRect(lastMouse.toPoint(),QSize())); selectionBand->show();
      }
      event->accept(); return;
   }
}
void PlotCanvas::mouseMoveEvent(QMouseEvent *event)
{
   if (selectionStart) {
      if (!(event->buttons() & Qt::LeftButton)) { cancelSelection(); return; }
      const QPointF end(std::clamp(event->position().x(),selectionViewport.left(),selectionViewport.right()),
         std::clamp(event->position().y(),selectionViewport.top(),selectionViewport.bottom()));
      selectionBand->setGeometry(QRectF(*selectionStart,end).normalized().toAlignedRect());
      event->accept(); return;
   }
   const auto delta = event->position() - lastMouse; lastMouse = event->position();
   if (!(event->buttons() & Qt::LeftButton)) {
      if (data->kind==PlotModel::Kind::GroundTrack) groundReadout(event->position(),event->globalPosition().toPoint());
      return;
   }
   if (selectionBand && !(event->modifiers() & Qt::ShiftModifier)) return;
   if (data->kind == PlotModel::Kind::Orbit && !(event->modifiers() & Qt::ShiftModifier)) {
      const auto base=orbitCamera(*data,visibleFrame,0,0,1);
      const auto current=orbitCamera(*data,visibleFrame,yaw,pitch,1,1,nullptr,nullptr,
         orbitRotation ? &*orbitRotation : nullptr);
      const osg::Quat horizontal(-delta.x()*0.008,current.up);
      auto right=horizontal*current.right;
      auto up=horizontal*current.up;
      auto outward=horizontal*current.outward;
      const osg::Quat vertical(-delta.y()*0.008,right);
      up=vertical*up; outward=vertical*outward;
      outward.normalize(); right=up^outward; right.normalize(); up=outward^right;
      orbitRotation=std::array<double,9>{right*base.right,right*base.up,right*base.outward,
         up*base.right,up*base.up,up*base.outward,
         outward*base.right,outward*base.up,outward*base.outward};
      yaw = std::remainder(yaw + delta.x() * 0.008, 6.283185307179586);
      pitch = std::remainder(pitch + delta.y() * 0.008, 6.283185307179586);
   } else pan += delta;
   refresh();
}
void PlotCanvas::clearGroundReadout()
{
   if (!groundCoordinates.isEmpty() && QToolTip::text()==groundCoordinates) QToolTip::hideText();
   groundCoordinates.clear();
   setToolTip(standardTooltip);
   setAccessibleDescription(plotUtcCaption(*data,visibleFrame));
}
void PlotCanvas::groundReadout(const QPointF &position,const QPoint &globalPosition)
{
   bool invertible=false;
   const auto inverse=groundToCanvas.inverted(&invertible);
   const auto coordinates=inverse.map(position);
   if (!groundTransformValid || !invertible || !groundViewport.contains(position) ||
       !std::isfinite(coordinates.x()) || !std::isfinite(coordinates.y()) ||
       coordinates.x() < -180 || coordinates.x() > 180 || coordinates.y() < -90 || coordinates.y() > 90) {
      clearGroundReadout(); return;
   }
   const auto text=QString("Longitude: %1 deg · Latitude: %2 deg")
      .arg(coordinates.x(),0,'f',6).arg(coordinates.y(),0,'f',6);
   groundCoordinates=text;
   setToolTip(text); setAccessibleDescription(plotUtcCaption(*data,visibleFrame)+"\n"+text);
   QToolTip::showText(globalPosition,text,this);
}
void PlotCanvas::mouseReleaseEvent(QMouseEvent *event)
{
   if (selectionStart && event->button()==Qt::LeftButton) {
      const auto region=QRectF(*selectionStart,event->position()).normalized().intersected(selectionViewport);
      const auto selected=selectionToData.mapRect(region).normalized(); cancelSelection();
      // Clicks and near-horizontal/vertical drags must not create unstable
      // ranges. A reversed drag uses the same normalized data rectangle.
      if (region.width()>6 && region.height()>6 && selected.width()>0 && selected.height()>0 &&
          std::isfinite(selected.left()) && std::isfinite(selected.right()) &&
          std::isfinite(selected.top()) && std::isfinite(selected.bottom())) {
         selectionView=selected; zoom=1; pan={}; refresh();
      }
      event->accept(); return;
   }
   if (data->kind==PlotModel::Kind::GroundTrack) {
      lastMouse=event->position();
      repaint(); groundReadout(event->position(),event->globalPosition().toPoint());
   } else QWidget::mouseReleaseEvent(event);
}
void PlotCanvas::leaveEvent(QEvent *event) { clearGroundReadout(); QWidget::leaveEvent(event); }
void PlotCanvas::mouseDoubleClickEvent(QMouseEvent *) { fit(); }
void PlotCanvas::wheelEvent(QWheelEvent *event) { zoomBy(event->angleDelta().y() / 120.0); event->accept(); }
void PlotCanvas::paintEvent(QPaintEvent *)
{
   if (renderer) return;
   groundTransformValid=false;
   xyTransformValid=false;
   QPainter painter(this);
   painter.setRenderHint(QPainter::Antialiasing);
   const bool orbit = data->kind == PlotModel::Kind::Orbit;
   const bool ground = data->kind == PlotModel::Kind::GroundTrack;
   const QColor background = !orbit || data->printBackground ? QColor(Qt::white) : data->starOptions ? QColor(Qt::black) : QColor(12,18,30);
   const QColor foreground = orbit && !data->printBackground ? QColor(226, 235, 248) : QColor(25, 35, 45);
   painter.fillRect(rect(), background);
   painter.setPen(foreground);
   const auto metrics=painter.fontMetrics();
   const bool compactGround=ground && height()<16*metrics.height();
   if (!compactGround)
      painter.drawText(QRectF(10,4,width()-20,22),Qt::AlignCenter,metrics.elidedText(data->title,Qt::ElideRight,width()-20));
   // Wrap legend entries before reserving chart space. Keep enough height for
   // the plot itself; the tooltip retains full labels when space is exhausted.
   QList<const PlotCurve *> legendCurves;
   const int legendSampleWidth=data->kind==PlotModel::Kind::XY ? 30 : 15;
   int preferredWidth=1;
   if (data->legend) for (const auto &curve:data->curves) if (curve.visible && (!orbit || curve.drawsContent())) {
      legendCurves << &curve;
      preferredWidth=std::max(preferredWidth,metrics.horizontalAdvance(curve.name)+legendSampleWidth+19);
   }
   const int legendWidth=width()-24, lineHeight=compactGround ? metrics.height() : std::max(20,metrics.height()+4);
   const int columns=std::max(1,legendWidth/preferredWidth);
   const int maxRows=std::max(1,std::min(4,(height()-130)/lineHeight));
   const int rows=std::min(maxRows,(static_cast<int>(legendCurves.size())+columns-1)/columns);
   const int legendTop=compactGround ? 0 : 28;
   const int top=(compactGround ? 0 : 32)+rows*lineHeight;
   const int epochRow=ground ? metrics.height()+(compactGround ? 0 : 2) : orbit ? 22 : 0;
   QRectF area(orbit ? 35 : 74,top,width()-(orbit ? 70 : 100),height()-top-56-epochRow);
   const int groundTitleSpace=compactGround ? 0 : metrics.height()+4;
   if (ground) {
      // The visible latitude ticks reserve their measured width below.
      const int left=12+groundTitleSpace;
      const int bottom=metrics.height()+(compactGround ? 4 : 6)+groundTitleSpace+epochRow;
      area=QRectF(left,top,width()-left-12,height()-top-bottom);
   }
   if (area.width() <= 0 || area.height() <= 0) return;
   double xmin = ground ? -180 : std::numeric_limits<double>::infinity();
   double xmax = ground ? 180 : -std::numeric_limits<double>::infinity();
   double ymin = ground ? -90 : std::numeric_limits<double>::infinity();
   double ymax = ground ? 90 : -std::numeric_limits<double>::infinity();
   double extent = 1;
   OrbitSceneBounds bounds;
   for (const auto &curve:data->curves) if (curve.drawsContent())
      for (const auto &point:curve.points) {
         const double guideRadius=orbitObjectGuideRadius(curve)*(curve.objectXYPlane ? 15 : curve.objectGrid ? 1 : 0);
         const double radius=std::max(curve.showObject ? curve.radius : 0,guideRadius);
         extent=std::max(extent,std::hypot(point.x,point.y,point.z)+radius);
         bounds.include(point.x,point.y,point.z,radius);
         if (orbit && curve.objectVelocity) if (const auto velocity=orbitVelocitySegment(point)) {
            extent=std::max(extent,velocity->end.length());
            bounds.include(velocity->end.x(),velocity->end.y(),velocity->end.z(),0);
         }
      }
   if (orbit) for (const auto &vector:data->vectors) for (const auto &sample:vector.samples)
      if (const auto arrow=orbitVectorArrow(*data,vector,sample)) for (const auto &point:{arrow->start,arrow->end}) {
         extent=std::max(extent,point.length()); bounds.include(point.x(),point.y(),point.z(),0);
      }
   if (orbit) for (const auto &mask:data->sensorMasks) if (const auto geometry=orbitSensorMaskGeometry(*data,mask,PlotPoint{})) {
      double radius=std::max(geometry->origin.length(),geometry->end.length());
      for (const auto &point:geometry->boundary) radius=std::max(radius,point.length());
      for (const auto &source:data->curves) if (source.name==mask.source) for (const auto &pose:source.points) {
         extent=std::max(extent,std::hypot(pose.x,pose.y,pose.z)+radius); bounds.include(pose.x,pose.y,pose.z,radius);
      }
   }
   const auto camera=orbitCamera(*data,visibleFrame,yaw,pitch,extent,area.width()/area.height(),&bounds,nullptr,
      orbitRotation ? &*orbitRotation : nullptr);
   auto perspectiveScale=[&](const PlotPoint &point) {
      const auto relative=osg::Vec3d(point.x,point.y,point.z)-camera.target;
      const double depth=camera.distance-relative*camera.outward;
      return data->perspective ? (depth>1e-6 ? camera.distance/depth : 0.0) : 1.0;
   };
   auto project = [&](const PlotPoint &point) {
      if (!orbit) return QPointF(point.x, point.y);
      osg::Vec3d relative=osg::Vec3d(point.x,point.y,point.z)-camera.target;
      if (data->perspective) {
         const double hh=camera.distance*std::tan(std::clamp(data->fieldOfView,1.0,150.0)*3.14159265358979323846/360)/zoom;
         relative+=camera.right*(pan.x()*2*hh/area.height())-camera.up*(pan.y()*2*hh/area.height());
      }
      return QPointF(relative*camera.right,relative*camera.up)*perspectiveScale(point);
   };
   if (!ground) for (const auto &curve : data->curves) {
      if (!curve.visible) continue;
      for (const auto &point : curve.points) {
         // Stable fit across replay: frame selection does not change bounds.
         const auto p = project(point);
         xmin = std::min(xmin, p.x()-curve.radius); xmax = std::max(xmax, p.x()+curve.radius);
         ymin = std::min(ymin, p.y()-curve.radius-point.low); ymax = std::max(ymax, p.y()+curve.radius+point.high);
         extent = std::max(extent, std::hypot(std::hypot(point.x, point.y), point.z)+curve.radius);
      }
   }
   const bool xyHasData=!orbit && !ground && std::isfinite(xmin) && std::isfinite(xmax) && std::isfinite(ymin) && std::isfinite(ymax);
   if (ground && selectionView) {
      xmin=selectionView->left(); xmax=selectionView->right();
      ymin=selectionView->top(); ymax=selectionView->bottom();
   }
   if (orbit) {
      const auto extent=data->perspective ? camera.distance*std::tan(std::clamp(data->fieldOfView,1.0,150.0)*3.14159265358979323846/360) : camera.extent;
      xmin = -extent; xmax = extent; ymin = xmin; ymax = xmax;
      const double aspect = area.width()/area.height();
      if (data->perspective || aspect > 1) { xmin *= aspect; xmax *= aspect; } else { ymin /= aspect; ymax /= aspect; }
   } else if (!ground) {
      if (!std::isfinite(xmin)) { xmin=0; xmax=1; ymin=0; ymax=1; }
      const double dx = xmax == xmin ? std::max(1.0, std::abs(xmin)*0.05) : (xmax-xmin)*0.05;
      const double dy = ymax == ymin ? std::max(1.0, std::abs(ymin)*0.05) : (ymax-ymin)*0.08;
      xmin -= dx; xmax += dx; ymin -= dy; ymax += dy;
      auto limits=[](const PlotAxisOptions &axis,double &minimum,double &maximum) {
         if (axis.minimum) minimum=*axis.minimum;
         if (axis.maximum) maximum=*axis.maximum;
         // A fixed edge may lie beyond all current data. Keep the other,
         // automatic edge valid as new points arrive, without moving the fix.
         if (minimum>=maximum) {
            if (axis.minimum && !axis.maximum) maximum=minimum+std::max(1.,std::abs(minimum)*0.05);
            else if (axis.maximum && !axis.minimum) minimum=maximum-std::max(1.,std::abs(maximum)*0.05);
         }
      };
      limits(data->xAxis,xmin,xmax); limits(data->yAxis,ymin,ymax);
      if (selectionView) {
         xmin=selectionView->left(); xmax=selectionView->right();
         ymin=selectionView->top(); ymax=selectionView->bottom();
      }
      int yWidth=0,xWidth=0;
      for (int i=0;i<=data->yAxis.ticks;++i) yWidth=std::max(yWidth,metrics.horizontalAdvance(QString::number(ymin+(ymax-ymin)*i/data->yAxis.ticks,'g',data->yAxis.precision)));
      for (int i=0;i<=data->xAxis.ticks;++i) xWidth=std::max(xWidth,metrics.horizontalAdvance(QString::number(xmin+(xmax-xmin)*i/data->xAxis.ticks,'g',data->xAxis.precision)));
      // Reserve space for the requested precision instead of clipping long
      // numeric labels into the old fixed-width axis gutters.
      area.setLeft(std::max(area.left(),std::min(width()/2.,double(yWidth+33))));
      area.setRight(width()-std::max(26.,std::min(width()/4.,xWidth/2.+6)));
   }
   const double cx = (xmin+xmax)/2, cy = (ymin+ymax)/2;
   const double dx = (xmax-xmin)/zoom, dy = (ymax-ymin)/zoom;
   const QPointF offset=orbit && data->perspective ? QPointF() : pan;
   if (ground) {
      const double low=cy-dy/2+offset.y()*dy/area.height();
      int labelWidth=0;
      for (const auto &tick:groundTrackAxisTicks(low,low+dy,6))
         labelWidth=std::max(labelWidth,metrics.horizontalAdvance(tick.text));
      const int gutterLeft=compactGround ? 4 : metrics.height()+8;
      area.setLeft(std::max(area.left(),std::min(width()*.45,double(gutterLeft+8+labelWidth))));
   }
   xmin = cx-dx/2 - offset.x()*dx/area.width(); xmax = xmin+dx;
   ymin = cy-dy/2 + offset.y()*dy/area.height(); ymax = ymin+dy;
   auto screen = [&](const QPointF &p) { return QPointF(area.left()+(p.x()-xmin)/(xmax-xmin)*area.width(), area.bottom()-(p.y()-ymin)/(ymax-ymin)*area.height()); };
   if (!orbit && !ground && xyHasData && xmax>xmin && ymax>ymin) {
      const double sx=area.width()/(xmax-xmin),sy=area.height()/(ymax-ymin);
      xyToCanvas=QTransform(sx,0,0,-sy,area.left()-xmin*sx,area.bottom()+ymin*sy);
      xyViewport=area; xyTransformValid=true;
   }
   if (ground) {
      const double sx=area.width()/(xmax-xmin),sy=area.height()/(ymax-ymin);
      const QTransform transform(sx,0,0,-sy,area.left()-xmin*sx,area.bottom()+ymin*sy);
      const bool changed=transform!=groundToCanvas;
      groundViewport=area; groundToCanvas=transform;
      groundTransformValid=true;
      if (changed && !groundCoordinates.isEmpty()) QTimer::singleShot(0,this,[this] {
         if (!groundCoordinates.isEmpty()) groundReadout(lastMouse,mapToGlobal(lastMouse.toPoint()));
      });
   }
   painter.save(); painter.setClipRect(area);
   if (orbit && data->starsEnabled) {
      const auto rotation=orbitSkyFrame(*data,visibleFrame);
      const double tangent=data->perspective ? std::tan(std::clamp(data->fieldOfView,1.,150.)*3.14159265358979323846/360)/zoom : .4663076581549986;
      painter.save(); painter.setPen(Qt::NoPen);
      for (const auto &star:orbitSkyStars(*data)) if (const auto point=orbitSkyProjection(orbitSkyDirection(star.direction,rotation),camera,tangent,area.width()/area.height())) {
         const QPointF center(area.center().x()+point->x()*area.width()/2,area.center().y()-point->y()*area.height()/2);
         const double radius=star.pixels/2;
         if (data->starOptions) {
            painter.setCompositionMode(QPainter::CompositionMode_Plus);
            QRadialGradient gradient(center,radius); auto transparent=star.color; transparent.setAlpha(0);
            gradient.setColorAt(0,star.color); gradient.setColorAt(.5,star.color); gradient.setColorAt(1,transparent);
            painter.setBrush(gradient); painter.drawEllipse(center,radius,radius);
         } else { painter.setBrush(star.color); painter.drawRect(QRectF(center-QPointF(radius,radius),QSizeF(star.pixels,star.pixels))); }
      }
      painter.restore();
   }
   if (ground && !data->map.isNull()) {
      const QPointF a = screen({-180,90}), b = screen({180,-90});
      painter.drawImage(QRectF(a,b), data->map);
   }
   if (!orbit) {
      // Keep boundary data visible: the native plotter paints axes before data.
      // Draw the complete frame without the data clip, then restore that clip
      // for curves/markers. A later frame pass would erase valid edge markers.
      painter.save(); painter.setClipping(false);
      painter.setPen(foreground); painter.setBrush(Qt::NoBrush);
      painter.drawRect(area); painter.restore();
   }
   if (data->grid && !orbit) {
      painter.setPen(QPen(ground ? QColor(255,255,255,100) : orbit ? QColor(90,110,140,75) : QColor(215,222,231), 1));
      const int nx = ground ? data->longitudeLines : orbit ? 5 : data->xAxis.ticks, ny = ground ? data->latitudeLines : orbit ? 5 : data->yAxis.ticks;
      for (int i=0;i<=nx;++i) {
         const double x = ground ? -180.0+360.0*i/nx : xmin+(xmax-xmin)*i/nx;
         painter.drawLine(screen({x,ymin}), screen({x,ymax}));
      }
      for (int i=0;i<=ny;++i) {
         const double y = ground ? -90.0+180.0*i/ny : ymin+(ymax-ymin)*i/ny;
         painter.drawLine(screen({xmin,y}), screen({xmax,y}));
      }
   }
   if (ground && data->groundBody=="Earth")
      drawGroundMapOverlays(painter,data->mapOverlays,groundToCanvas,area);
   if (orbit && data->axes) {
      const QColor colors[] = {QColor(235,90,80),QColor(100,215,135),QColor(105,150,255)};
      for (int i=0;i<3;++i) {
         PlotPoint p; if (i==0) p.x=extent; if (i==1) p.y=extent; if (i==2) p.z=extent;
         const auto end=screen(project(p)); painter.setPen(colors[i]); painter.drawLine(screen(project(PlotPoint{})),end);
      }
   }
   if (orbit) {
      // Paint from far to near so foreground trajectory segments remain visible
      // over the central body, while the far side is occluded by its disk.
      struct Primitive { double depth; const PlotCurve *curve; const PlotPoint *a; const PlotPoint *b; int marker=0; bool guide=false; const PlotPoint *c=nullptr; double guideWidth=1; };
      QVector<Primitive> objects;
      std::deque<PlotPoint> clippedPoints;
      std::deque<PlotCurve> vectorCurves;
      auto depth=[&](const PlotPoint &p) { return osg::Vec3d(p.x,p.y,p.z)*camera.outward; };
      for (const auto &curve:data->curves) {
         if (!curve.visible) continue;
         const PlotPoint *previous=nullptr,*last=nullptr;
         const auto first=data->firstVisibleFrame(curve,visibleFrame);
         for (const auto &point:plotDisplayedPoints(curve,visibleFrame)) {
            if (point.frame>visibleFrame || point.frame<first) continue;
            if (curve.lines && previous && point.connect) {
               const PlotPoint *a=previous,*b=&point;
               if (data->perspective) {
                  const double nearDistance=std::max(1e-6,std::min(extent*.01,camera.distance*.001));
                  const double da=camera.distance-(osg::Vec3d(a->x,a->y,a->z)-camera.target)*camera.outward-nearDistance;
                  const double db=camera.distance-(osg::Vec3d(b->x,b->y,b->z)-camera.target)*camera.outward-nearDistance;
                  if (da<0 && db<0) a=nullptr;
                  else if (da<0 || db<0) {
                     const double t=da/(da-db); PlotPoint clipped=*a;
                     clipped.x=a->x+(b->x-a->x)*t; clipped.y=a->y+(b->y-a->y)*t; clipped.z=a->z+(b->z-a->z)*t;
                     auto blend=[t](double x,double y) { return x+(y-x)*t; };
                     clipped.color=QColor::fromRgbF(blend(a->color.redF(),b->color.redF()),blend(a->color.greenF(),b->color.greenF()),blend(a->color.blueF(),b->color.blueF()),blend(a->color.alphaF(),b->color.alphaF()));
                     clippedPoints.push_back(clipped); if (da<0) a=&clippedPoints.back(); else b=&clippedPoints.back();
                  }
               }
               if (a) objects.append({(depth(*a)+depth(*b))/2,&curve,a,b});
            }
            if (curve.objectVelocity) if (const auto velocity=orbitVelocitySegment(point)) {
               auto from=velocity->start,to=velocity->end; bool visible=true;
               if (data->perspective) {
                  const double nearDistance=1e-6;
                  const double da=camera.distance-(from-camera.target)*camera.outward-nearDistance;
                  const double db=camera.distance-(to-camera.target)*camera.outward-nearDistance;
                  if (da<0 && db<0) visible=false;
                  else if (da<0 || db<0) { const auto clipped=from+(to-from)*(da/(da-db)); if (da<0) from=clipped; else to=clipped; }
               }
               if (visible) {
                  PlotPoint a=point,b=point; a.x=from.x(); a.y=from.y(); a.z=from.z(); b.x=to.x(); b.y=to.y(); b.z=to.z();
                  clippedPoints.push_back(a); const auto *start=&clippedPoints.back(); clippedPoints.push_back(b); const auto *end=&clippedPoints.back();
                  objects.append({(depth(a)+depth(b))/2,&curve,start,end,0,true});
               }
            }
            previous=&point; last=&point;
         }
         if (last && curve.objectAxes) {
            const auto axes=orbitObjectAxes(*last,orbitObjectAxisRadius(curve));
            auto line=[&](const osg::Vec3d &from,const osg::Vec3d &to) {
               PlotPoint a=*last,b=*last; a.x=from.x(); a.y=from.y(); a.z=from.z(); b.x=to.x(); b.y=to.y(); b.z=to.z();
               if (data->perspective) {
                  const double nearDistance=1e-6;
                  const double da=camera.distance-(from-camera.target)*camera.outward-nearDistance;
                  const double db=camera.distance-(to-camera.target)*camera.outward-nearDistance;
                  if (da<0 && db<0) return;
                  if (da<0 || db<0) { const auto clipped=from+(to-from)*(da/(da-db)); auto &point=da<0 ? a : b; point.x=clipped.x(); point.y=clipped.y(); point.z=clipped.z(); }
               }
               clippedPoints.push_back(a); const auto *start=&clippedPoints.back(); clippedPoints.push_back(b); const auto *end=&clippedPoints.back();
               objects.append({(depth(a)+depth(b))/2,&curve,start,end,0,true});
            };
            for (const auto &axis:axes) { line(axis.start,axis.end); for (const auto &wing:axis.arrow) line(axis.end,wing); }
         }
         const bool celestialGrid=data->grid && curve.showObject && curve.radius>0;
         if (last && (curve.objectGrid || curve.objectXYPlane || celestialGrid)) {
            const auto geometry=orbitObjectGuides(curve,*last,orbitObjectGuideRadius(curve),celestialGrid);
            auto point=[&](const osg::Vec3d &position,QColor color) -> const PlotPoint * {
               PlotPoint p; p.x=position.x(); p.y=position.y(); p.z=position.z(); p.color=color; clippedPoints.push_back(p); return &clippedPoints.back();
            };
            auto eyeDepth=[&](const osg::Vec3d &p) { return camera.distance-(p-camera.target)*camera.outward-1e-6; };
            for (const auto &edge:geometry.lines) {
               auto a=edge.start,b=edge.end;
               if (data->perspective) {
                  const double da=eyeDepth(a),db=eyeDepth(b); if (da<0 && db<0) continue;
                  if (da<0 || db<0) { const auto clip=a+(b-a)*(da/(da-db)); if (da<0) a=clip; else b=clip; }
               }
               const auto *pa=point(a,edge.color),*pb=point(b,edge.color);
               objects.append({(depth(*pa)+depth(*pb))/2,&curve,pa,pb,0,true,nullptr,edge.width});
            }
            for (const auto &triangle:geometry.triangles) {
               std::vector<osg::Vec3d> polygon(triangle.points.begin(),triangle.points.end());
               if (data->perspective) {
                  std::vector<osg::Vec3d> clipped; auto previous=polygon.back(); auto da=eyeDepth(previous);
                  for (const auto &current:polygon) {
                     const auto db=eyeDepth(current);
                     if ((da>=0)!=(db>=0)) clipped.push_back(previous+(current-previous)*(da/(da-db)));
                     if (db>=0) clipped.push_back(current); previous=current; da=db;
                  }
                  polygon=std::move(clipped);
               }
               for (size_t i=1;i+1<polygon.size();++i) {
                  const auto *a=point(polygon[0],triangle.color),*b=point(polygon[i],triangle.color),*c=point(polygon[i+1],triangle.color);
                  objects.append({(depth(*a)+depth(*b)+depth(*c))/3,&curve,a,b,0,true,c});
               }
            }
         }
         if (last && curve.showObject && perspectiveScale(*last)>0) objects.append({depth(*last),&curve,last,nullptr});
         for (const auto &marker:data->orbitMarkers(curve,visibleFrame)) {
            const auto &point=*marker.point;
            if (perspectiveScale(point)<=0) continue;
            // The fallback's bodies are spheres. Hide glyphs behind their near
            // surface, including an object's center inside its own shown body.
            const osg::Vec3d position(point.x,point.y,point.z);
            const auto eye=camera.target+camera.outward*camera.distance;
            const auto direction=data->perspective ? position-eye : -camera.outward;
            const auto origin=data->perspective ? eye : position+camera.outward*camera.distance;
            const double reach=data->perspective ? 1.0 : camera.distance;
            bool occluded=false;
            for (const auto &body:data->curves) if (body.visible && body.showObject && body.radius>0) {
               const PlotPoint *center=orbitObjectPose(body,visibleFrame);
               if (!center) continue;
               const auto delta=origin-osg::Vec3d(center->x,center->y,center->z);
               const double a=direction*direction,b=delta*direction,c=delta*delta-body.radius*body.radius;
               const double discriminant=b*b-a*c;
               if (a>0 && discriminant>=0) { const double nearDistance=(-b-std::sqrt(discriminant))/a; if (nearDistance>=0 && nearDistance<reach-1e-9) { occluded=true; break; } }
            }
            if (!occluded) objects.append({depth(point),&curve,&point,nullptr,marker.endpoint ? 2 : 1});
         }
      }
      for (const auto &vector:data->vectors) if (const auto arrow=orbitVectorArrow(*data,vector,visibleFrame)) {
         vectorCurves.emplace_back(); auto &curve=vectorCurves.back(); curve.color=vector.color;
         auto line=[&](const osg::Vec3d &from,const osg::Vec3d &to) {
            PlotPoint a,b; a.color=b.color=vector.color;
            a.x=from.x(); a.y=from.y(); a.z=from.z(); b.x=to.x(); b.y=to.y(); b.z=to.z();
            if (data->perspective) {
               const double nearDistance=1e-6;
               const double da=camera.distance-(from-camera.target)*camera.outward-nearDistance;
               const double db=camera.distance-(to-camera.target)*camera.outward-nearDistance;
               if (da<0 && db<0) return;
               if (da<0 || db<0) { const auto clipped=from+(to-from)*(da/(da-db)); auto &point=da<0 ? a : b; point.x=clipped.x(); point.y=clipped.y(); point.z=clipped.z(); }
            }
            clippedPoints.push_back(a); const auto *start=&clippedPoints.back(); clippedPoints.push_back(b); const auto *end=&clippedPoints.back();
            objects.append({(depth(a)+depth(b))/2,&curve,start,end,0,true});
         };
         line(arrow->start,arrow->end); for (const auto &wing:arrow->arrow) line(arrow->end,wing);
      }
      for (const auto &mask:data->sensorMasks) if (const auto geometry=orbitSensorMaskGeometry(*data,mask,visibleFrame)) {
         vectorCurves.emplace_back(); auto &curve=vectorCurves.back();
         auto point=[&](const osg::Vec3d &position,QColor color) -> const PlotPoint * {
            PlotPoint p; p.x=position.x(); p.y=position.y(); p.z=position.z(); p.color=color; clippedPoints.push_back(p); return &clippedPoints.back();
         };
         auto eyeDepth=[&](const osg::Vec3d &p) { return camera.distance-(p-camera.target)*camera.outward-1e-6; };
         auto line=[&](osg::Vec3d a,osg::Vec3d b) {
            if (data->perspective) {
               const double da=eyeDepth(a),db=eyeDepth(b); if (da<0 && db<0) return;
               if (da<0 || db<0) { const auto clip=a+(b-a)*(da/(da-db)); if (da<0) a=clip; else b=clip; }
            }
            const auto *pa=point(a,Qt::white),*pb=point(b,Qt::white);
            objects.append({(depth(*pa)+depth(*pb))/2,&curve,pa,pb,0,true});
         };
         for (int i=0;i<geometry->boundary.size();++i) {
            const auto &a=geometry->boundary[i],&b=geometry->boundary[(i+1)%geometry->boundary.size()];
            std::vector<osg::Vec3d> polygon={geometry->origin,a,b};
            if (data->perspective) {
               std::vector<osg::Vec3d> clipped; auto previous=polygon.back(); auto da=eyeDepth(previous);
               for (const auto &current:polygon) {
                  const auto db=eyeDepth(current);
                  if ((da>=0)!=(db>=0)) clipped.push_back(previous+(current-previous)*(da/(da-db)));
                  if (db>=0) clipped.push_back(current); previous=current; da=db;
               }
               polygon=std::move(clipped);
            }
            for (size_t j=1;j+1<polygon.size();++j) {
               const auto *pa=point(polygon[0],mask.color),*pb=point(polygon[j],mask.color),*pc=point(polygon[j+1],mask.color);
               objects.append({(depth(*pa)+depth(*pb)+depth(*pc))/3,&curve,pa,pb,0,true,pc});
            }
            line(a,b); if (mask.drawEdges) line(geometry->origin,a);
         }
      }
      std::stable_sort(objects.begin(),objects.end(),[](const Primitive &a,const Primitive &b) { return a.depth<b.depth; });
      for (const auto &object:objects) {
         const auto &curve=*object.curve;
         painter.setPen(QPen(object.a->color,object.guide ? object.guideWidth : curve.orbitLineWidth(),object.guide ? Qt::SolidLine : curve.style));
         const auto pixel=screen(project(*object.a));
         if (object.c) {
            painter.setPen(Qt::NoPen); painter.setBrush(object.a->color);
            painter.drawPolygon(QPolygonF{pixel,screen(project(*object.b)),screen(project(*object.c))});
         } else if (object.marker) {
            const double size=curve.orbitMarkerSize;
            if (object.marker==1) {
               painter.setPen(QPen(object.a->color,size*.1)); painter.setBrush(Qt::NoBrush); painter.drawEllipse(pixel,size*.45,size*.45);
            } else {
               QPainterPath rose;
               for (int i=0;i<=180;++i) { const double angle=i*3.14159265358979323846/90,r=size*.5*std::abs(std::sin(2*angle)); const auto edge=pixel+QPointF(r*std::cos(angle),r*std::sin(angle)); if (i==0) rose.moveTo(edge); else rose.lineTo(edge); }
               rose.closeSubpath(); painter.setPen(Qt::NoPen); painter.setBrush(object.a->color); painter.drawPath(rose);
            }
         } else if (object.b) painter.drawLine(pixel,screen(project(*object.b)));
         else if (curve.radius>0) {
            const double radius=curve.radius/(xmax-xmin)*area.width()*perspectiveScale(*object.a);
            QRadialGradient gradient(pixel-QPointF(radius*.3,radius*.3),radius*1.4);
            gradient.setColorAt(0,curve.color.lighter(145)); gradient.setColorAt(1,curve.color.darker(240));
            painter.setPen(curve.color); painter.setBrush(data->wireframe || curve.wireframeObject ? QBrush(Qt::NoBrush) : QBrush(gradient)); painter.drawEllipse(pixel,radius,radius);
         } else { painter.setBrush(object.a->color); painter.drawEllipse(pixel,3.5,3.5); }
      }
      painter.setPen(foreground);
      for (const auto &label:orbitCoordinateLabels(*data,extent))
         if (perspectiveScale(label.pose)>0) painter.drawText(screen(project(label.pose))+QPointF(4,-4),label.text);
      if (data->labels) for (const auto &vector:data->vectors) if (!vector.label.isEmpty())
         if (const auto arrow=orbitVectorArrow(*data,vector,visibleFrame)) {
            PlotPoint point; point.x=arrow->end.x(); point.y=arrow->end.y(); point.z=arrow->end.z();
            if (perspectiveScale(point)>0) { painter.setPen(data->printBackground ? foreground : vector.color); painter.drawText(screen(project(point))+QPointF(4,-4),vector.label); }
         }
      painter.setPen(data->printBackground ? foreground : QColor(Qt::white));
      for (const auto &mask:data->sensorMasks) if (!mask.label.isEmpty())
         if (const auto geometry=orbitSensorMaskGeometry(*data,mask,visibleFrame)) {
            PlotPoint point; point.x=geometry->end.x(); point.y=geometry->end.y(); point.z=geometry->end.z();
            if (perspectiveScale(point)>0) painter.drawText(screen(project(point))+QPointF(4,-4),mask.label);
         }
      if (data->labels) for (const auto &curve:data->curves) if (curve.visible && curve.objectAxes) {
         const auto *pose=orbitObjectPose(curve,visibleFrame); if (!pose) continue;
         const auto axes=orbitObjectAxes(*pose,orbitObjectAxisRadius(curve)); painter.setPen(data->printBackground ? foreground : pose->color);
         for (int axis=0;axis<3;++axis) { PlotPoint p=*pose; p.x=axes[axis].end.x(); p.y=axes[axis].end.y(); p.z=axes[axis].end.z(); if (perspectiveScale(p)>0) painter.drawText(screen(project(p))+QPointF(4,-4),QString(QChar('X'+axis))); }
      }
      if (data->labels) for (const auto &curve:data->curves) {
         auto label=[&](const PlotPoint &pose,const QString &text) {
            if (perspectiveScale(pose)>0) { painter.setPen(foreground); drawOrbitLabel(painter,screen(project(pose)),curve,text); }
         };
         if (curve.drawsLabel()) if (const auto *pose=orbitObjectPose(curve,visibleFrame)) label(*pose,curve.name);
         for (const auto &segment:orbitSegmentLabels(*data,curve,visibleFrame)) label(segment.pose,segment.name);
      }
   }
   if (!orbit) for (const auto &curve : data->curves) {
      if (!curve.visible) continue;
      const PlotPoint *previous=nullptr, *last=nullptr;
      const auto first=data->firstVisibleFrame(curve,visibleFrame);
      for (const auto &point : plotDisplayedPoints(curve,visibleFrame)) {
         if (point.frame > visibleFrame || point.frame<first) continue;
         const QPointF position=project(point), pixel=screen(position);
         painter.setPen(curvePen(curve,point.color));
         if (ground && data->footprints) {
            // Match wx's legacy five-degree reference circles; these are not
            // computed sensor coverage or horizon visibility footprints.
            const auto footprint=PlotModel::groundFootprint(position);
            for (int i=1;i<footprint.size();++i)
               for (const auto &segment:PlotModel::groundSegments(footprint[i-1],footprint[i]))
                  painter.drawLine(screen(segment.first),screen(segment.second));
         }
         if (curve.lines && previous && point.connect) {
            if (ground) for (const auto &segment : PlotModel::groundSegments(project(*previous),position)) painter.drawLine(screen(segment.first),screen(segment.second));
            else painter.drawLine(screen(project(*previous)),pixel);
         }
         if (!orbit && !ground && curve.errorBars && (point.high != 0 || point.low != 0)) {
            const auto high=screen({point.x, point.y+point.high}), low=screen({point.x,point.y-point.low});
            painter.drawLine(high,low); painter.drawLine(high-QPointF(3,0),high+QPointF(3,0)); painter.drawLine(low-QPointF(3,0),low+QPointF(3,0));
         }
         if (curve.markers || point.highlighted) drawMarker(painter,pixel,point.marker<0 ? curve.markerType : point.marker,
            curve.markerSize,point.color,point.highlighted);
         previous=&point; last=&point;
      }
      if (last && curve.showObject && (orbit || ground)) {
         const QPointF pixel=screen(project(*last));
         painter.setPen(last->color); painter.setBrush(last->color); painter.drawEllipse(pixel,3.5,3.5);
         if (data->labels) { painter.setPen(orbit ? foreground : last->color); painter.drawText(pixel+QPointF(7,-7),curve.name); }
      }
   }
   for (const auto &station : data->stations) {
      const auto p=screen({station.longitude,station.latitude}); painter.setPen(station.color); painter.setBrush(station.color);
      painter.drawRect(QRectF(p-QPointF(3,3),QSizeF(6,6))); if (data->labels) painter.drawText(p+QPointF(6,-6),station.name);
   }
   painter.restore(); painter.setPen(foreground);
   if (ground) {
      for (const auto &label:groundTrackAxisLabels(area,xmin,xmax,metrics,Qt::Horizontal,0))
         painter.drawText(label.bounds,Qt::AlignCenter,label.text);
      const int gutterLeft=compactGround ? 4 : metrics.height()+8;
      for (const auto &label:groundTrackAxisLabels(area,ymin,ymax,metrics,Qt::Vertical,gutterLeft))
         painter.drawText(label.bounds,Qt::AlignRight|Qt::AlignVCenter,label.text);
      if (!compactGround) {
         painter.drawText(QRectF(area.left(),height()-epochRow-metrics.height()-4,area.width(),metrics.height()),
            Qt::AlignCenter,metrics.elidedText(data->xLabel,Qt::ElideMiddle,static_cast<int>(area.width())));
         painter.save(); painter.translate(2,area.center().y()); painter.rotate(-90);
         painter.drawText(QRectF(-area.height()/2,0,area.height(),metrics.height()),Qt::AlignCenter,
            metrics.elidedText(data->yLabel,Qt::ElideRight,static_cast<int>(area.height())));
         painter.restore();
      }
   } else if (!orbit) {
      const int nx=data->xAxis.ticks,ny=data->yAxis.ticks;
      for (int i=0;i<=nx;++i) {
         const double x=xmin+(xmax-xmin)*i/nx,xp=area.left()+area.width()*i/nx;
         const auto label=QString::number(x,'g',data->xAxis.precision); const int labelWidth=std::max(76,metrics.horizontalAdvance(label)+8);
         painter.drawText(QRectF(xp-labelWidth/2.,area.bottom()+4,labelWidth,20),Qt::AlignCenter,label);
      }
      for (int i=0;i<=ny;++i) {
         const double y=ymin+(ymax-ymin)*i/ny,yp=area.bottom()-area.height()*i/ny;
         painter.drawText(QRectF(24,yp-10,area.left()-31,20),Qt::AlignRight|Qt::AlignVCenter,QString::number(y,'g',data->yAxis.precision));
      }
      painter.drawText(QRectF(area.left(),height()-28-epochRow,area.width(),22),Qt::AlignCenter,metrics.elidedText(data->xLabel,Qt::ElideMiddle,static_cast<int>(area.width())));
      painter.save(); painter.translate(1,area.center().y()); painter.rotate(-90); painter.drawText(QRectF(-area.height()/2,0,area.height(),20),Qt::AlignCenter,painter.fontMetrics().elidedText(data->yLabel,Qt::ElideRight,static_cast<int>(area.height()))); painter.restore();
   } else painter.drawText(QRectF(10,height()-28-epochRow,width()-20,22),Qt::AlignCenter,data->coordinates + " · km");
   if (epochRow) {
      const auto caption=plotUtcCaption(*data,visibleFrame);
      setAccessibleDescription(caption+(groundCoordinates.isEmpty() ? QString() : "\n"+groundCoordinates));
      if (ground) {
         const QRectF captionArea(8,height()-epochRow,width()-16,metrics.height());
         painter.drawText(captionArea,Qt::AlignCenter,metrics.elidedText(caption,Qt::ElideRight,static_cast<int>(captionArea.width())));
      } else painter.drawText(QRectF(10,height()-28,width()-20,22),Qt::AlignCenter,caption);
   }
   const int cells=rows*columns, cellWidth=legendWidth/columns;
   for (int i=0;i<std::min(cells,static_cast<int>(legendCurves.size()));++i) {
      const int x=12+(i%columns)*cellWidth, y=legendTop+(i/columns)*lineHeight;
      const bool overflow=i==cells-1 && legendCurves.size()>cells;
      if (overflow) {
         painter.setPen(foreground);
         painter.drawText(QRect(x,y,cellWidth,lineHeight),Qt::AlignVCenter,
            metrics.elidedText(QString("+ %1 more (hover for names)").arg(legendCurves.size()-i),Qt::ElideRight,cellWidth));
      } else {
         const auto &curve=*legendCurves[i];
         painter.setPen(data->kind==PlotModel::Kind::XY ? curvePen(curve,curve.color) : QPen(curve.color,2));
         painter.drawLine(x,y+lineHeight/2,x+legendSampleWidth,y+lineHeight/2);
         painter.setPen(foreground);
         painter.drawText(QRect(x+legendSampleWidth+5,y,cellWidth-legendSampleWidth-13,lineHeight),Qt::AlignVCenter,
            metrics.elidedText(curve.name,Qt::ElideMiddle,cellWidth-legendSampleWidth-13));
      }
   }
}
