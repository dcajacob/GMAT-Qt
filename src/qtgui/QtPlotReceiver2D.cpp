#include "ResourcePreview.hpp"
#include "QtPlotReceiver.hpp"
#include "CameraAlignment.hpp"
#include "SegmentArc.hpp"
#include <sstream>
#include <iomanip>
#include <locale>
#include "TableColumns.hpp"
#include "PlotWidget.hpp"
#include "WorkspaceLayout.hpp"
#include "PlotEpochPlayback.hpp"
#include <QTimer>
#include "BodyFixedPoint.hpp"
#include "CelestialBody.hpp"
#include "Spacecraft.hpp"
#include "Hardware.hpp"
#include "FieldOfView.hpp"
#include "ConicalFOV.hpp"
#include "RectangularFOV.hpp"
#include "CustomFOV.hpp"
#include <osg/Matrixd>
#include "SolarSystem.hpp"
#include "FileManager.hpp"
#include "CoordinateConverter.hpp"
#include "PlotOriginScope.hpp"
#include "Moderator.hpp"
#include "MessageInterface.hpp"
#include "GmatDefaults.hpp"
#include "GmatCommand.hpp"
#include "PlotInterface.hpp"
#include <QMdiArea>
#include <QMdiSubWindow>
#include <QTableWidget>
#include <QHeaderView>
#include <QFileInfo>
#include <QDir>
#include <algorithm>
#include <cmath>


namespace {
QString text(const std::string &value) { return QString::fromStdString(value); }
QColor rgb(UnsignedInt color) { return QColor::fromRgb(static_cast<QRgb>(color & 0xffffff)); }
constexpr double degrees = 57.2957795130823208768;
}

bool QtPlotReceiver::CreateXyPlotWindow(const std::string &name,const std::string &oldName,Real x,Real y,Real w,Real h,bool maximized,const std::string &title,const std::string &xlabel,const std::string &ylabel,bool grid,bool)
{
   if (oldName!=name && !oldName.empty()) remove(oldName);
   auto &entry=create(name,PlotModel::Kind::XY,x,y,w,h,maximized);
   entry.data->title=title.empty() ? entry.logicalName : text(title); entry.data->xLabel=text(xlabel); entry.data->yLabel=text(ylabel); entry.data->grid=grid; return true;
}
bool QtPlotReceiver::DeleteXyPlot(const std::string &name) { return remove(name); }
bool QtPlotReceiver::AddXyPlotCurve(const std::string &name,int index,const std::string &title,UnsignedInt color)
{
   auto *entry=find(name); if (!entry || index<0) return false;
   const bool added=!entry->data->curves.contains(index);
   auto &curve=entry->data->curves[index]; curve.name=text(title); curve.color=rgb(color); curve.markerType=index%10;
   if (added) {
      const int styles[]={100,103,101,104,102};
      curve.lineStyle=styles[index%5];
   }
   return true;
}
bool QtPlotReceiver::DeleteAllXyPlotCurves(const std::string &name,const std::string &) { if (auto *entry=find(name)) { entry->data->curves.clear(); return true; } return false; }
bool QtPlotReceiver::DeleteXyPlotCurve(const std::string &name,int index) { if (auto *entry=find(name)) return entry->data->curves.remove(index)>0; return false; }
void QtPlotReceiver::ClearXyPlotData(const std::string &name) { if (auto *entry=find(name)) { entry->data->clear(); entry->solverBreaks.clear(); entry->solverScope.clear(); refresh(*entry,true); } }
void QtPlotReceiver::XyPlotPenUp(const std::string &name) { if (auto *entry=find(name)) { entry->data->penDown=false; entry->data->breakLines(); } }
void QtPlotReceiver::XyPlotPenDown(const std::string &name) { if (auto *entry=find(name)) entry->data->penDown=true; }
void QtPlotReceiver::XyPlotDarken(const std::string &name,Integer factor,Integer index,Integer curve)
{
   curves(name,curve,[&](PlotCurve &c) { for (size_t i=0;i<c.points.size();++i) if (index<0 || static_cast<Integer>(i)>=index) c.points[i].color=c.points[i].color.darker(std::max(100,static_cast<int>(factor))); });
}
void QtPlotReceiver::XyPlotLighten(const std::string &name,Integer factor,Integer index,Integer curve)
{
   curves(name,curve,[&](PlotCurve &c) { for (size_t i=0;i<c.points.size();++i) if (index<0 || static_cast<Integer>(i)>=index) c.points[i].color=c.points[i].color.lighter(std::max(100,static_cast<int>(factor))); });
}
void QtPlotReceiver::XyPlotMarkPoint(const std::string &name,Integer index,Integer curve) {
   curves(name,curve,[&](PlotCurve &c) {
      const auto position=index<0 ? static_cast<Integer>(c.points.size())-1 : index;
      if (position>=0 && position<static_cast<Integer>(c.points.size())) c.points[position].highlighted=true;
   });
}
void QtPlotReceiver::XyPlotMarkBreak(const std::string &name,Integer index,Integer curve)
{
   auto *entry=find(name); if (!entry) return;
   curves(name,curve,[&](PlotCurve &c) {
      const size_t position=index<0 ? c.points.size() : std::min(c.points.size(),static_cast<size_t>(index));
      const auto frame=position<c.points.size() ? c.points[position].frame : c.points.empty() ? 0 : c.points.back().frame+1;
      if (!entry->solverScope.isEmpty()) entry->solverBreaks[entry->solverScope][c.name]=frame;
      if (!c.breaks.contains(frame)) c.breaks.append(frame);
      c.breakNext=true;
   });
}
void QtPlotReceiver::XyPlotClearFromBreak(const std::string &name,Integer which,Integer end,Integer curve)
{
   auto *entry=find(name); if (!entry) return;
   curves(name,curve,[&](PlotCurve &c) {
      if (c.breaks.isEmpty()) return;
      int index=which<0 ? c.breaks.size()-1 : static_cast<int>(which);
      if (which<0 && !entry->solverScope.isEmpty()) {
         const auto anchors=entry->solverBreaks.value(entry->solverScope);
         if (!anchors.contains(c.name)) return;
         const auto anchor=anchors.value(c.name);
         index=c.breaks.indexOf(anchor);
         if (index<0) {
            // Retention may prune an older parent anchor while preserving the
            // inner one. Its stored frame still identifies all trial samples.
            index=0; while (index<c.breaks.size() && c.breaks[index]<anchor) ++index;
            c.breaks.insert(index,anchor);
         }
      }
      if (index<0 || index>=c.breaks.size()) return;
      const auto frame=c.breaks[index];
      const auto last=end>=0 && end<c.breaks.size() ? c.breaks[end] : std::numeric_limits<quint64>::max();
      if (last<frame) return;
      c.points.erase(std::remove_if(c.points.begin(),c.points.end(),[&](const PlotPoint &point) { return point.frame>=frame && point.frame<last; }),c.points.end());
      for (auto &point:c.points) if (point.frame>=last) { point.connect=false; break; }
      if (end<0) c.breaks.resize(index+1); // Retain the anchor for the next solver iteration.
      else if (end>index) c.breaks.remove(index+1,end-index);
      c.breakNext=true;
   });
}
void QtPlotReceiver::XyPlotChangeColor(const std::string &name,Integer index,UnsignedInt color,Integer curve)
{
   curves(name,curve,[&](PlotCurve &c) { c.color=rgb(color); if (index>=0) for (size_t i=index;i<c.points.size();++i) c.points[i].color=c.color; });
}
void QtPlotReceiver::XyPlotChangeMarker(const std::string &name,Integer index,Integer marker,int curve) {
   curves(name,curve,[&](PlotCurve &c) {
      const int type=marker<0 ? c.markerType : marker%10;
      for (size_t i=std::max<Integer>(0,index);i<c.points.size();++i) c.points[i].marker=type;
      c.markerType=type;
   });
}
void QtPlotReceiver::XyPlotChangeWidth(const std::string &name,Integer,Integer width,int curve) { curves(name,curve,[&](PlotCurve &c) { c.width=std::clamp(static_cast<int>(width),1,20); }); }
void QtPlotReceiver::XyPlotChangeStyle(const std::string &name,Integer,Integer style,int curve) { curves(name,curve,[&](PlotCurve &c) { if (style>=0) c.lineStyle=style; }); }
void QtPlotReceiver::XyPlotRescale(const std::string &name) { if (auto *entry=find(name)) if (entry->widget) entry->widget->canvas()->fit(); }
void QtPlotReceiver::XyPlotCurveSettings(const std::string &name,bool lines,Integer width,Integer style,bool markers,Integer size,Integer marker,bool hiLo,Integer curve)
{
   curves(name,curve,[&](PlotCurve &c) {
      c.lines=lines; c.width=std::clamp(static_cast<int>(width),1,20);
      // Native XYPlot initializes all newly added curves with style 100.
      // Retain their distinct defaults during that initialization. Per-curve
      // settings and subsequent changes still select the requested style.
      if (style>=0 && !(curve<0 && style==100 && c.points.empty())) c.lineStyle=style;
      c.markers=markers; c.markerSize=std::clamp(static_cast<int>(size),1,30); c.errorBars=hiLo;
      if (marker>=0) c.markerType=marker%10;
      for (auto &point:c.points) point.marker=c.markerType;
   });
}
void QtPlotReceiver::SetXyPlotTitle(const std::string &name,const std::string &title) { if (auto *entry=find(name)) entry->data->title=text(title); }
void QtPlotReceiver::ShowXyPlotLegend(const std::string &name) { if (auto *entry=find(name)) entry->data->legend=true; }
bool QtPlotReceiver::RefreshXyPlot(const std::string &name) { return RefreshGlPlot(name); }
bool QtPlotReceiver::UpdateXyPlot(const std::string &name,const std::string &,const Real &x,const Rvector &ys,const std::string &title,const std::string &xlabel,const std::string &ylabel,bool update,bool grid)
{
   auto *entry=find(name); if (!entry) return false;
   if (!title.empty()) entry->data->title=text(title);
   if (!xlabel.empty()) entry->data->xLabel=text(xlabel);
   if (!ylabel.empty()) entry->data->yLabel=text(ylabel);
   entry->data->grid=grid; ++entry->data->frame;
   for (Integer i=0;i<ys.GetSize();++i) entry->data->append(i,x,ys[i]);
   if (update) refresh(*entry,true); return true;
}
bool QtPlotReceiver::UpdateXyPlotData(const std::string &name,const Real &x,const Rvector &ys,const Rvector *highs,const Rvector *lows)
{
   auto *entry=find(name); if (!entry) return false;
   ++entry->data->frame;
   for (Integer i=0;i<ys.GetSize();++i) entry->data->append(i,x,ys[i],0,0,true,false,
         highs && i<highs->GetSize() ? (*highs)[i] : 0,lows && i<lows->GetSize() ? (*lows)[i] : 0);
   refresh(*entry); return true;
}
bool QtPlotReceiver::UpdateXyPlotCurve(const std::string &name,const Integer curve,const Real x,const Real y,const Real high,const Real low)
{
   auto *entry=find(name); if (!entry || curve<0) return false;
   ++entry->data->frame; entry->data->append(curve,x,y,0,0,true,false,high,low); refresh(*entry); return true;
}
bool QtPlotReceiver::DeactivateXyPlot(const std::string &name)
{
   if (auto *entry=find(name)) { entry->xyRedrawSuspended=true; return true; }
   return false;
}
bool QtPlotReceiver::ActivateXyPlot(const std::string &name)
{
   if (auto *entry=find(name)) { entry->xyRedrawSuspended=false; refresh(*entry,true); return true; }
   return false;
}
bool QtPlotReceiver::TakeXYAction(const std::string &name,const std::string &action)
{
   if (action.compare(0,12,"SolverScope=")==0) { if (auto *entry=find(name)) { entry->solverScope=text(action.substr(12)); return true; } return false; }
   if (action=="AlwaysRedraw") { SetGlUpdateFrequency(name,1); return find(name)!=nullptr; }
   if (action=="RunModeRedraw") return find(name)!=nullptr;
   if (action=="Clear") { ClearXyPlotData(name); return find(name)!=nullptr; }
   return TakeGlAction(name,action);
}

bool QtPlotReceiver::CreateGroundTrackWindow(const std::string &name,const std::string &oldName,const std::string &title,Real x,Real y,Real w,Real h,bool maximized)
{
   if (oldName!=name && !oldName.empty()) remove(oldName);
   auto &entry=create(name,PlotModel::Kind::GroundTrack,x,y,w,h,maximized);
   if (auto *configured=Moderator::Instance()->GetConfiguredObject(name)) {
      if (configured->IsOfType("GroundTrack") || configured->IsOfType("GroundTrackPlot")) {
         entry.data->groundBody=text(configured->GetStringParameter("CentralBody"));
         SetMaxGlDataPoints(name,configured->GetIntegerParameter("MaxPlotPoints"));
         entry.data->redrawPoints=std::max(0,static_cast<int>(configured->GetIntegerParameter("NumPointsToRedraw")));
         entry.data->defaultLineWidth=std::clamp(static_cast<int>(configured->GetIntegerParameter("LineWidth")),1,20);
         entry.data->footprints=configured->GetStringParameter("ShowFootPrints")=="All";
      }
   }
   entry.data->title=title.empty() ? entry.logicalName : text(title); entry.data->xLabel="Longitude (deg)"; entry.data->yLabel="Latitude (deg)"; return true;
}
void QtPlotReceiver::SetGroundTrackOption(const std::string &name,const std::string &option,const std::string &value)
{
   if (auto *entry=find(name)) {
      if (option=="TextureMap") {
         QString path=text(value);
         if (auto *configured=Moderator::Instance()->GetConfiguredObject(name)) {
            if (configured->IsOfType("GroundTrack") || configured->IsOfType("GroundTrackPlot")) {
               std::string file,resolved;
               if (FileManager::Instance()->GetTextureMapFile(value,configured->GetStringParameter("CentralBody"),name,file,resolved,false)) path=text(resolved);
            }
         }
         entry->data->map=QImage(path);
         if (!value.empty() && entry->data->map.isNull()) MessageInterface::ShowMessage("Qt GroundTrack '%s': could not load map '%s'; using coordinate grid.\n",name.c_str(),value.c_str());
      } else if (option=="ShowFootPrints") entry->data->footprints=value=="All";
      else if (option=="LineWidth" || option=="MaxPlotPoints" || option=="NumPointsToRedraw") {
         bool ok=false; const auto count=text(value).toInt(&ok);
         if (!ok || count<0 || (option=="LineWidth" && count<1)) { warn(name,option); return; }
         if (option=="LineWidth") {
            entry->data->defaultLineWidth=std::clamp(count,1,20);
            for (auto &curve:entry->data->curves) curve.width=entry->data->defaultLineWidth;
         } else if (option=="MaxPlotPoints") SetMaxGlDataPoints(name,count);
         else entry->data->redrawPoints=count;
      } else warn(name,option);
   }
}
bool QtPlotReceiver::UpdateGroundTrackData(const std::string &name,const double epoch,const double *points,const int count)
{
   auto *entry=find(name); if (!entry || count<0 || (count>0 && !points)) return false;
   auto &data=*entry->data; ++data.frame;
   const auto mask=std::move(entry->dataAvailability);
   entry->dataAvailability.reset();
   bool matches=mask && mask->epoch==epoch && mask->objects.size()==count && count<=data.curves.size();
   for (int i=0;matches && i<count;++i) matches=mask->objects.contains(data.curves[i].name);
   if (data.frame>1 && epoch<data.lastEpoch && !(matches && mask->committedSteps)) data.breakLines();
   for (int i=0;i<count;++i) {
      if (matches && mask->skipped.contains(data.curves[i].name)) continue;
      if (matches && mask->arcStarts.contains(data.curves[i].name)) data.curves[i].breakNext=true;
      data.append(i,points[2*i],points[2*i+1],0,epoch,true,entry->solverData);
   }
   refresh(*entry); return true;
}
bool QtPlotReceiver::TakeGroundTrackAction(const std::string &name,const std::string &action)
{
   auto *entry=find(name); if (!entry) return false;
   const auto command=text(action).section('=',0,0), argument=text(action).section('=',1);
   if (action.compare(0,21,"PlotStepAvailability:")==0) return TakeGlAction(name,action);
   auto applyColors=[&]() {
      for (auto &curve:entry->data->curves) {
         QColor orbit=entry->orbitColors.value(curve.name,curve.color);
         QColor target=entry->targetColors.value(curve.name,curve.color);
         if (!entry->orbitColors.contains(curve.name) || !entry->targetColors.contains(curve.name))
            if (auto *point=Moderator::Instance()->GetSpacePoint(curve.name.toStdString())) {
               if (!entry->orbitColors.contains(curve.name)) orbit=rgb(point->GetCurrentOrbitColor());
               if (!entry->targetColors.contains(curve.name)) target=rgb(point->GetCurrentTargetColor());
            }
         curve.color=entry->solverData ? target : entry->segmentColors.value(curve.name,orbit);
      }
   };
   if (command=="ClearStepAvailability") { entry->dataAvailability.reset(); return true; }
   if (command=="SolverScope") entry->solverScope=argument;
   else if (command=="SolverData") {
      entry->solverData=argument=="On";
      applyColors();
   } else if (command=="SpacecraftColors") {
      const auto fields=argument.split('|'); if (fields.size()%3!=0) return false;
      QMap<QString,QColor> orbit,target;
      for (int i=0;i<fields.size();i+=3) {
         bool orbitOk=false,targetOk=false; const auto orbitValue=fields[i+1].toUInt(&orbitOk),targetValue=fields[i+2].toUInt(&targetOk);
         if (fields[i].isEmpty() || orbit.contains(fields[i]) || !orbitOk || !targetOk) return false;
         orbit[fields[i]]=rgb(orbitValue); target[fields[i]]=rgb(targetValue);
      }
      entry->orbitColors=orbit; entry->targetColors=target;
      applyColors();
   } else if (command=="SegmentColor") {
      const auto fields=argument.split('|'); if (fields.size()<2 || (fields[0]!="On" && fields[0]!="Off")) return false;
      bool ok=false; const auto value=fields[1].toUInt(&ok); if (!ok) return false;
      for (int i=2;i<fields.size();++i) {
         if (fields[0]=="On") entry->segmentColors[fields[i]]=rgb(value);
         else entry->segmentColors.remove(fields[i]);
      }
      applyColors();
   } else if (command=="MarkBreak") XyPlotMarkBreak(name);
   else if (command=="ClearFromBreak") {
      bool ok=false; const auto index=argument.toInt(&ok);
      if (!ok) return false;
      XyPlotClearFromBreak(name,index); refresh(*entry,true);
   } else if (command=="Satellites") {
      const auto names=argument.split('|',Qt::SkipEmptyParts);
      for (int i=0;i<names.size();++i) {
         auto &curve=entry->data->curves[i]; curve.name=names[i];
         curve.width=entry->data->defaultLineWidth;
         if (auto *object=Moderator::Instance()->GetSpacePoint(names[i].toStdString())) curve.color=rgb(object->GetCurrentOrbitColor());
      }
      applyColors();
   } else if (command=="SatColors") {
      // Satellites resolves GMAT's RGB colors directly, including named colors.
   } else if (command=="StationData") {
      std::istringstream input(argument.toStdString()); input.imbue(std::locale::classic());
      std::string label; double longitude=0,latitude=0; unsigned long long color=0;
      if (!(input>>std::quoted(label)>>longitude>>latitude>>color) || label.empty() ||
          !std::isfinite(longitude) || !std::isfinite(latitude) || longitude<-180 || longitude>180 ||
          latitude<-90 || latitude>90 || color>std::numeric_limits<UnsignedInt>::max()) return false;
      input>>std::ws; if (!input.eof()) return false;
      const auto stationName=text(label);
      auto found=std::find_if(entry->data->stations.begin(),entry->data->stations.end(),
         [&](const PlotStation &station) {return station.name==stationName;});
      const PlotStation station{stationName,longitude,latitude,rgb(static_cast<UnsignedInt>(color))};
      if (found==entry->data->stations.end()) entry->data->stations.append(station); else *found=station;
   } else if (command=="AddStation") {
      auto *point=dynamic_cast<BodyFixedPoint *>(Moderator::Instance()->GetSpacePoint(argument.toStdString()));
      if (!point) { MessageInterface::ShowMessage("Qt GroundTrack '%s': missing or invalid station '%s'.\n",name.c_str(),argument.toStdString().c_str()); return false; }
      const auto location=point->GetSphericalLocation(21545.0);
      double longitude=std::remainder(location[1]*degrees,360.0);
      entry->data->stations.append({argument,longitude,location[0]*degrees,rgb(point->GetCurrentOrbitColor())});
   } else if (command=="PlotUpdateFrequency") {
      bool ok=false; int value=argument.toInt(&ok); if (!ok || value<1) return false; entry->data->updateFrequency=value;
   } else if (command=="UseGrid") entry->data->grid=argument=="True";
   else if (command=="LatitudeLineCount" || command=="LongitudeLineCount") {
      bool ok=false; int value=argument.toInt(&ok); if (!ok || value<1 || value>1000) return false;
      if (command=="LatitudeLineCount") entry->data->latitudeLines=value; else entry->data->longitudeLines=value;
   } else if (command=="Reinitialize" || command=="ClearData" || command=="Reset") {
      entry->dataAvailability.reset();
      entry->data->clear(); entry->data->stations.clear(); entry->solverBreaks.clear(); entry->solverScope.clear();
      if (command=="Reinitialize") { entry->data->curves.clear(); entry->segmentColors.clear(); entry->orbitColors.clear(); entry->targetColors.clear(); }
   } else if (command=="RefreshPreservingCadence") {
      // An explicit integration-step consumer can end a propagation block
      // between scheduled redraws. Display that block without consuming or
      // restarting the every-N-collected-points redraw interval.
      const int pending=entry->data->pendingUpdates;
      refresh(*entry,true);
      entry->data->pendingUpdates=pending;
   } else if (command=="Refresh" || command=="RunComplete") {
      if (command=="RunComplete") entry->data->endOfRun=true;
      refresh(*entry,true);
   }
   else return TakeGlAction(name,action);
   return true;
}
bool QtPlotReceiver::CreateDynamicDataDisplay(const std::string &name,const std::string &oldName,const std::string &title,Real x,Real y,Real w,Real h)
{
   if (oldName!=name && !oldName.empty()) remove(oldName);
   auto &entry=create(name,PlotModel::Kind::Table,x,y,w,h,false);
   if (!title.empty()) entry.window->setWindowTitle(text(title)); return true;
}
bool QtPlotReceiver::SetDynamicDataTableSize(const std::string &name,Integer rows,Integer columns)
{
   auto *entry=find(name); if (!entry || !entry->table || rows<0 || columns<0 || rows>10000 || columns>1000) return false;
   entry->table->setRowCount(rows); entry->table->setColumnCount(columns); entry->cells.resize(rows);
   for (auto &row:entry->cells) row.resize(columns); return true;
}
bool QtPlotReceiver::UpdateDynamicDataDisplay(const std::string &name,std::vector<std::vector<DDD>> rows)
{
   auto *entry=find(name); if (!entry) return false;
   int columns=0; for (const auto &row:rows) columns=std::max(columns,static_cast<int>(row.size()));
   entry->cells.resize(rows.size());
   if (entry->table) { entry->table->setRowCount(rows.size()); entry->table->setColumnCount(columns); entry->table->clearContents(); }
   for (int r=0;r<static_cast<int>(rows.size());++r) {
      entry->cells[r].clear(); entry->cells[r].resize(columns);
      for (int c=0;c<static_cast<int>(rows[r].size());++c) {
         const auto &cell=rows[r][c]; const QString value=text(cell.paramName.empty() ? cell.paramValue : cell.paramName+" = "+cell.paramValue);
         entry->cells[r][c]={value,rgb(cell.paramTextColor),rgb(cell.paramBackgroundColor)};
         if (entry->table) {
            auto *item=new QTableWidgetItem(value); item->setForeground(rgb(cell.paramTextColor)); item->setBackground(rgb(cell.paramBackgroundColor)); entry->table->setItem(r,c,item);
         }
      }
   }
   if (entry->table) fitTableColumns(entry->table); return true;
}
bool QtPlotReceiver::DeleteDynamicData(const std::string &name,const std::string &) { return remove(name); }
bool QtPlotReceiver::SetDynamicDataTextColor(const std::string &name,std::vector<std::vector<DDD>> rows)
{
   auto *entry=find(name); if (!entry) return false;
   for (int r=0;r<static_cast<int>(rows.size());++r) for (int c=0;c<static_cast<int>(rows[r].size());++c)
      if (r<entry->cells.size() && c<entry->cells[r].size()) {
         entry->cells[r][c].foreground=rgb(rows[r][c].paramTextColor);
         if (entry->table) if (auto *item=entry->table->item(r,c)) item->setForeground(rgb(rows[r][c].paramTextColor));
      }
   return true;
}
