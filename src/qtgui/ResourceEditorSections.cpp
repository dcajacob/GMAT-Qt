#include "ResourcePreview.hpp"
#include "ResourceEditor.hpp"
#include "ResourceForm.hpp"
#include <QScrollArea>
#include <QHBoxLayout>
#include "InspectionDialog.hpp"
#include "TrackingConfigDialog.hpp"
#include "EpochIntervalDialog.hpp"
#include "FunctionFileDialog.hpp"
#include "BallisticsMassDialog.hpp"
#include "VisualModelDialog.hpp"
#include "AttitudeDialog.hpp"
#include "Moderator.hpp"
#include "AxisSystem.hpp"
#include "TimeSystemConverter.hpp"
#include "BaseException.hpp"
#include <array>
#include <memory>
#include <stdexcept>
#include "ResourceProperties.hpp"
#include "SpacecraftOrbit.hpp"
#include "SatelliteElementsPanel.hpp"
#include "VectorLineEdit.hpp"
#include "MatrixTableWidget.hpp"
#include "AtmosphereDialog.hpp"
#include "GravityDialog.hpp"
#include "ExternalForceDialog.hpp"
#include "PolyhedronDialog.hpp"
#include <QJsonDocument>
#include <QJsonObject>
#include "GroundStationDialog.hpp"
#include "EventLocatorDialog.hpp"
#include "XYPlotDialog.hpp"
#include "GroundTrackDialog.hpp"
#include "OrbitViewDialog.hpp"
#include "OrbitObjectDrawingDialog.hpp"
#include "OrbitSensorMaskDialog.hpp"
#include "OrbitStarOptionsDialog.hpp"
#include "OrbitPlaybackOptionsDialog.hpp"
#include "ThrusterDialog.hpp"
#include "BurnDialog.hpp"
#include "EphemerisDialog.hpp"
#include "DynamicDataDialog.hpp"
#include "EphemerisFile.hpp"
#include "Spacecraft.hpp"
#include "CalculatedPoint.hpp"
#include "PropSetup.hpp"
#include "Propagator.hpp"
#include "PropagatorSettings.hpp"
#include "ReportParameterDialog.hpp"
#include "RgbColor.hpp"
#include <QColorDialog>
#include <QPixmap>
#include "ScriptCompatibility.hpp"
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include "TableColumns.hpp"
#include <QTimer>
#include <QSignalBlocker>
#include "GmatBase.hpp"
#include "BaseException.hpp"
#include <QComboBox>
#include <QDialogButtonBox>
#include <QHeaderView>
#include <QStyledItemDelegate>
#include <QLocale>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QTableWidget>
#include <QVBoxLayout>
#include <QCloseEvent>
#include <QMessageBox>
#include <QTabBar>
#include <QTabWidget>
#include <QSet>
#include <QDialog>
#include <QSpinBox>
#include <QDoubleSpinBox>
#include <QAbstractSlider>
#include <QDateTimeEdit>
#include <QPlainTextEdit>
#include <QTextEdit>
#include <QInputDialog>
#include <QFileDialog>
#include <QFileInfo>
#include <QListWidget>
#include <QFormLayout>
#include <QRegularExpression>
#include <cmath>
#include <algorithm>


QString ResourceEditor::comboValue(const QComboBox *combo)
{
   if (!combo->property("resourceValueData").toBool()) return combo->currentText();
   const int index=combo->findText(combo->currentText());
   return index>=0 ? combo->itemData(index).toString() : combo->currentText();
}

void ResourceEditor::buildScalarEditor(GmatBase &object, Apply apply, QVBoxLayout *layout, bool applyUnchanged, bool creation)
{
   const bool numeric=object.GetTypeName()=="Variable";
   originalScalarValue=numeric ? QString::number(object.GetRealParameter("Value"),'g',17) : QString::fromStdString(object.GetStringParameter("Expression"));
   auto *form=new QFormLayout; auto *value=new QLineEdit(originalScalarValue,this); value->setObjectName("parameterValue");
   value->setPlaceholderText(numeric ? "Finite number" : "Literal text (no enclosing quotes)");
   form->addRow(numeric ? "Initial value (user-defined units)" : "Initial value",value); layout->addLayout(form);
   scalarValue=[value] { return value->text(); };
   status=new QLabel(numeric ? "Mission assignments can change this value during execution. Edit expressions in the mission sequence." : "Enter literal text without enclosing quotes. Mission assignments stay unchanged.",this);
   status->setObjectName("resourceStatus");
   status->setWordWrap(true); layout->addWidget(status); layout->addStretch();
   auto *buttons=new QDialogButtonBox(QDialogButtonBox::Apply|QDialogButtonBox::Close,this); layout->addWidget(buttons);
   buttons->setObjectName("resourceButtons"); applyButton=buttons->button(QDialogButtonBox::Apply);
   const auto scriptPreview=QString::fromStdString(object.GetGeneratingString(Gmat::SHOW_SCRIPT));
   auto *preview=new QPushButton("Show script…",this); preview->setObjectName("showScript"); buttons->addButton(preview,QDialogButtonBox::ActionRole);
   connect(preview,&QPushButton::clicked,this,[this,scriptPreview] { InspectionDialog dialog("Parameter script",scriptPreview,"Applied initializer. Pending edits are not included.",this); dialog.exec(); });
   connect(buttons->button(QDialogButtonBox::Apply),&QPushButton::clicked,this,[this,apply] {
      if (!hasChanges() && !applyButton->property("createResource").toBool()) { applyDirty=false; updateApplyState(); reportStatus("No changes to apply."); return; }
      const auto error=apply({{"Value",scalarValue()}});
      if (error.isEmpty()) { applied=true; appliedSuccessfully(); } else reportStatus(error);
   });
   connect(buttons->button(QDialogButtonBox::Close),&QPushButton::clicked,this,[this] { parentWidget()->close(); });
   applyButton->setProperty("createResource",creation);
   trackApplyState(creation || applyUnchanged);
   return;
}

void ResourceEditor::addCoordinateAxesButton(GmatBase &object, QVBoxLayout *layout)
{
if (object.IsOfType("CoordinateSystem") && object.GetOwnedObject(0)) {
   auto initial=qtResourcePreviewShared(object.GetOwnedObject(0)->Clone());
   QMap<QString,QString> initialValues;
   for (const auto &field:resourceProperties(*initial)) initialValues[field.name]=field.value;
   initialValues["Axes"]=QString::fromStdString(initial->GetTypeName());
   coordinateAxisInitial=initialValues;
   auto *axesButton=new QPushButton("Axes…",this); axesButton->setObjectName("editCoordinateAxes");
   layout->addWidget(axesButton);
   connect(axesButton,&QPushButton::clicked,this,[this,initial,initialValues] {
      QMap<QString,QString> pending;
      for (int row=0;row<table->rowCount();++row) {
         if (table->item(row,0)->data(Qt::UserRole+4).toBool()) continue;
         const auto *choice=qobject_cast<QComboBox *>(table->cellWidget(row,1));
         pending[table->item(row,0)->text()]=choice ? comboValue(choice) : table->item(row,1)->text();
      }
      for (auto it=coordinateAxisEdits.cbegin();it!=coordinateAxisEdits.cend();++it)
         if (!pending.contains(it.key())) pending[it.key()]=it.value();
      QDialog dialog(this); dialog.setObjectName("coordinateAxesDialog"); dialog.setWindowTitle("Coordinate system axes");
      auto *layout=new QVBoxLayout(&dialog);
      auto *type=new QComboBox(&dialog); type->setObjectName("coordinateAxisType");
      for (const auto &name:Moderator::Instance()->GetListOfFactoryItems(Gmat::AXIS_SYSTEM)) type->addItem(QString::fromStdString(name));
      type->setCurrentText(pending.value("Axes",initialValues.value("Axes"))); layout->addWidget(type);
      auto *help=new QLabel("Choose an axis type and set its dependent properties. Changing type resets pending axis edits. OK keeps these settings pending until the parent Create or Apply.",&dialog);
      help->setWordWrap(true); layout->addWidget(help);
      ResourceEditor *panel=nullptr;
      auto rebuild=[&] {
         if (panel) { delete panel; panel=nullptr; }
         try {
            const auto selected=type->currentText();
            QtResourcePreview axes(selected==initialValues.value("Axes") ? initial->Clone() :
               Moderator::Instance()->CreateAxisSystem(selected.toStdString(),"",0));
            if (!axes) { help->setText("The engine could not create these axes."); return; }
            if (selected==pending.value("Axes")) for (const auto &field:resourceProperties(*axes))
               if (pending.contains(field.name)) setResourceProperty(*axes,field.name,pending.value(field.name));
            QMap<QString,QString> values;
            for (const auto &field:resourceProperties(*axes)) values[field.name]=field.value;
            panel=new ResourceEditor(*axes,[&,selected,values](const QMap<QString,QString> &changes) {
               auto candidate=values;
               for (auto it=changes.cbegin();it!=changes.cend();++it) candidate[it.key()]=it.value();
               candidate["Axes"]=selected;
               // Validate the edited field types on a detached axis before
               // changing the parent's draft. Complete coordinate/reference
               // checks still belong to the parent's Create or Apply.
               try {
                  QtResourcePreview checked(Moderator::Instance()->CreateAxisSystem(selected.toStdString(),"",0));
                  if (!checked) return QString("The engine could not validate these axes.");
                  for (auto it=changes.cbegin();it!=changes.cend();++it)
                     setResourceProperty(*checked,it.key(),it.value());
               } catch (BaseException &error) { return QString::fromStdString(error.GetFullMessage()); }
               catch (const std::exception &error) { return QString::fromUtf8(error.what()); }
               // Update fields already present in the parent and retain new
               // dependent fields locally. No parent callback runs here.
               for (int row=0;row<table->rowCount();++row) {
                  const auto name=table->item(row,0)->text(); if (!candidate.contains(name)) continue;
                  if (auto *choice=qobject_cast<QComboBox *>(table->cellWidget(row,1))) choice->setCurrentText(candidate.value(name));
                  else table->item(row,1)->setText(candidate.value(name));
               }
               coordinateAxisEdits.clear();
               for (auto it=candidate.cbegin();it!=candidate.cend();++it)
                  if (selected!=initialValues.value("Axes") || !initialValues.contains(it.key()) || it.value()!=initialValues.value(it.key()))
                     coordinateAxisEdits[it.key()]=it.value();
               refreshCoordinateAxisFields(selected);
               return QString();
            },&dialog,{},true);
            auto *buttons=panel->findChild<QDialogButtonBox *>("resourceButtons");
            buttons->button(QDialogButtonBox::Apply)->setText("OK"); buttons->button(QDialogButtonBox::Close)->setText("Cancel");
            panel->onApplied=[&dialog] { dialog.accept(); };
            layout->addWidget(panel);
         } catch (BaseException &error) { help->setText(QString::fromStdString(error.GetFullMessage())); }
         catch (const std::exception &error) { help->setText(QString::fromUtf8(error.what())); }
      };
      connect(type,&QComboBox::currentTextChanged,&dialog,[&] { rebuild(); }); rebuild();
      dialog.resize(700,600); dialog.exec();
   });
}
}

void ResourceEditor::addSpecializedTopControls(GmatBase &object, QVBoxLayout *layout, const QString &script, bool thruster, bool impulsive)
{
if (thruster || impulsive || object.IsOfType("EphemerisFile")) {
   auto initial=qtResourcePreviewShared(object.Clone());
   const bool ephemeris=object.IsOfType("EphemerisFile");
   auto *setup=new QPushButton(ephemeris ? "Ephemeris output…" : impulsive ? "Impulsive burn setup…" : "Thruster setup…",this); setup->setObjectName(ephemeris ? "editEphemeris" : impulsive ? "editBurn" : "editThruster"); layout->addWidget(setup);
   connect(setup,&QPushButton::clicked,this,[this,initial,impulsive,ephemeris] {
      QMap<QString,QString> pending;
      for (int row=0;row<table->rowCount();++row) {
         const auto *combo=qobject_cast<QComboBox *>(table->cellWidget(row,1));
         pending.insert(table->item(row,0)->text(),combo ? comboValue(combo) : table->item(row,1)->text());
      }
      QMap<QString,QString> values;
      if (ephemeris) { EphemerisDialog dialog(*initial,pending,this); if (dialog.exec()!=QDialog::Accepted) return; values=dialog.settings(); }
      else if (impulsive) { BurnDialog dialog(*initial,pending,this); if (dialog.exec()!=QDialog::Accepted) return; values=dialog.settings(); }
      else { ThrusterDialog dialog(*initial,pending,this); if (dialog.exec()!=QDialog::Accepted) return; values=dialog.settings(); }
      table->setProperty("ephemerisGroupedUpdate",ephemeris);
      for (int row=0;row<table->rowCount();++row) {
         const auto name=table->item(row,0)->text(); if (!values.contains(name)) continue;
         if (auto *combo=qobject_cast<QComboBox *>(table->cellWidget(row,1))) combo->setCurrentText(values.value(name)); else table->item(row,1)->setText(values.value(name));
      }
      table->setProperty("ephemerisGroupedUpdate",false);
   });
}
if (auto *point=dynamic_cast<CalculatedPoint *>(&object); point && point->IsBuiltIn()) {
   auto *note=new QLabel("This is a built-in calculated point. Its body membership is fixed; its orbit and target colors can be changed.",this);
   note->setObjectName("builtInPointInfo"); note->setWordWrap(true); layout->addWidget(note);
}
if (object.IsOfType("DynamicDataDisplay")) {
   auto initial=qtResourcePreviewShared(object.Clone()); auto *setup=new QPushButton("Dynamic data setup…",this); setup->setObjectName("editDynamicData"); layout->addWidget(setup);
   connect(setup,&QPushButton::clicked,this,[this,initial] {
      QMap<QString,QString> pending;
      if (!pendingDynamicData.isEmpty()) pending.insert("@DynamicData",pendingDynamicData);
      for (int row=0;row<table->rowCount();++row) { const auto name=table->item(row,0)->text(); if (name=="WarnColor" || name=="CritColor") pending.insert(name,table->item(row,1)->text()); }
      DynamicDataDialog dialog(*initial,pending,this); if (dialog.exec()!=QDialog::Accepted) return; const auto values=dialog.settings(); pendingDynamicData=values.value("@DynamicData");
      for (int row=0;row<table->rowCount();++row) { const auto name=table->item(row,0)->text(); if (values.contains(name)) table->item(row,1)->setText(values.value(name)); }
   });
}
if (object.IsOfType("TrackingFileSet")) {
   auto initial=qtResourcePreviewShared(object.Clone());
   auto *setup=new QPushButton("Tracking configurations…",this); setup->setObjectName("editTrackingConfigs"); layout->addWidget(setup);
   connect(setup,&QPushButton::clicked,this,[this,initial] {
      try { TrackingConfigDialog dialog(*initial,pendingTrackingConfigs,this); if (dialog.exec()==QDialog::Accepted) pendingTrackingConfigs=dialog.settings(); }
      catch (BaseException &failure) { reportStatus(QString::fromStdString(failure.GetFullMessage())); }
      catch (const std::exception &failure) { reportStatus(QString::fromUtf8(failure.what())); }
   });
}
if (object.IsOfType("ChemicalThruster") || object.IsOfType("ElectricThruster")) {
   const bool electric=object.IsOfType("ElectricThruster");
   QStringList names[2],units[2];
   for (int family=0;family<2;++family) {
      const auto values=object.GetStringArrayParameter(electric ? (family ? "MF_UNITS" : "T_UNITS") : (family ? "K_UNITS" : "C_UNITS"));
      const QString prefix=electric ? (family ? "MassFlowCoeff" : "ThrustCoeff") : (family ? "K" : "C");
      for (size_t i=0;i<values.size();++i) {
         const auto name=prefix+QString::number(i+1);
         const auto displayUnit=electric ? electricThrusterCoefficientUnit(name) : QString();
         names[family].append(name);
         units[family].append(displayUnit.isEmpty() ? QString::fromStdString(values[i]) : displayUnit);
      }
   }
   auto *button=new QPushButton("Coefficients…",this); button->setObjectName("thrusterCoefficients"); layout->addWidget(button);
   connect(button,&QPushButton::clicked,this,[this,electric,names,units] {
      QDialog dialog(this); dialog.setObjectName("thrusterCoefficientDialog"); dialog.setWindowTitle("Thruster coefficients");
      auto *layout=new QVBoxLayout(&dialog);
      auto *help=new QLabel("Edit the coefficient sets below. OK keeps changes pending until you Apply the thruster properties.",&dialog);
      help->setWordWrap(true); layout->addWidget(help);
      auto *tabs=new QTabWidget(&dialog); layout->addWidget(tabs);
      QTableWidget *grids[2];
      QList<QTableWidgetItem *> targets[2];
      for (int family=0;family<2;++family) {
         auto *grid=new QTableWidget(names[family].size(),3,tabs); grids[family]=grid;
         grid->setObjectName(family ? "thrusterSecondaryCoefficients" : "thrusterThrustCoefficients");
         grid->setHorizontalHeaderLabels({"Coefficient","Value","Unit"}); grid->verticalHeader()->hide();
         for (int row=0;row<names[family].size();++row) {
            QTableWidgetItem *target=nullptr;
            for (int r=0;r<table->rowCount();++r) if (table->item(r,0)->text()==names[family][row]) { target=table->item(r,1); break; }
            targets[family].append(target);
            grid->setItem(row,0,new QTableWidgetItem(names[family][row]));
            grid->setItem(row,1,new QTableWidgetItem(target ? target->text() : QString()));
            grid->setItem(row,2,new QTableWidgetItem(units[family][row]));
            for (int column:{0,2}) grid->item(row,column)->setFlags(grid->item(row,column)->flags() & ~Qt::ItemIsEditable);
         }
         configureTableColumns(grid,{18,24,16}); fitTableColumns(grid);
         tabs->addTab(grid,family ? (electric ? "Mass Flow Coefficients" : "Impulse Coefficients") : "Thrust Coefficients");
      }
      auto *error=new QLabel(&dialog); error->setObjectName("thrusterCoefficientError"); error->setWordWrap(true); layout->addWidget(error);
      auto *buttons=new QDialogButtonBox(QDialogButtonBox::Ok|QDialogButtonBox::Cancel,&dialog); layout->addWidget(buttons);
      connect(buttons,&QDialogButtonBox::rejected,&dialog,&QDialog::reject);
      connect(buttons,&QDialogButtonBox::accepted,&dialog,[&] {
         for (int family=0;family<2;++family) for (int row=0;row<grids[family]->rowCount();++row) {
            bool valid=false; const double value=grids[family]->item(row,1)->text().trimmed().toDouble(&valid);
            if (!targets[family][row] || !valid || !std::isfinite(value)) {
               error->setText(names[family][row]+" must be a finite number."); tabs->setCurrentIndex(family);
               grids[family]->setCurrentCell(row,1); return;
            }
         }
         dialog.accept();
      });
      dialog.resize(680,530);
      if (dialog.exec()!=QDialog::Accepted) return;
      for (int family=0;family<2;++family) for (int row=0;row<grids[family]->rowCount();++row)
         if (targets[family][row]) targets[family][row]->setText(grids[family]->item(row,1)->text().trimmed());
   });
}
if (thruster) {
   QStringList available;
   for (const auto &field:resourceProperties(object)) if (field.name=="Tank") available=field.references;
   auto *button=new QPushButton("Tanks and mixtures…",this); button->setObjectName("thrusterTankMixtures"); layout->addWidget(button);
   connect(button,&QPushButton::clicked,this,[this,available] {
      QTableWidgetItem *tanks=nullptr,*ratios=nullptr;
      for (int row=0;row<table->rowCount();++row) {
         if (table->item(row,0)->text()=="Tank") tanks=table->item(row,1);
         if (table->item(row,0)->text()=="MixRatio") ratios=table->item(row,1);
      }
      if (!tanks || !ratios) return;
      QDialog dialog(this); dialog.setObjectName("tankMixtureDialog"); dialog.setWindowTitle("Tanks and mixture ratios");
      auto *layout=new QVBoxLayout(&dialog);
      auto *help=new QLabel("Each ratio belongs to the tank on the same row. Ratios must be positive; they need not sum to one. OK keeps changes pending until Apply.",&dialog);
      help->setWordWrap(true); layout->addWidget(help);
      auto *grid=new QTableWidget(0,2,&dialog); grid->setObjectName("tankMixtureTable"); grid->setHorizontalHeaderLabels({"Tank","Mixture ratio"});
      grid->setSelectionBehavior(QAbstractItemView::SelectRows); grid->setSelectionMode(QAbstractItemView::SingleSelection);
      grid->verticalHeader()->hide(); configureTableColumns(grid,{24,20}); layout->addWidget(grid);
      auto append=[&](const QString &name,const QString &ratio) {
         const int row=grid->rowCount(); grid->insertRow(row); auto *item=new QTableWidgetItem(name);
         item->setFlags(item->flags() & ~Qt::ItemIsEditable); grid->setItem(row,0,item); grid->setItem(row,1,new QTableWidgetItem(ratio)); grid->selectRow(row);
      };
      const auto selected=splitResourceReferences(tanks->text());
      const auto values=ratios->text().split(QRegularExpression("[\\s,]+"),Qt::SkipEmptyParts);
      for (int i=0;i<selected.size();++i) append(selected[i],i<values.size() ? values[i] : "1");
      fitTableColumns(grid);
      auto *controls=new QHBoxLayout; layout->addLayout(controls);
      auto *choices=new QComboBox(&dialog); choices->setObjectName("tankMixtureAvailable"); choices->addItems(available); controls->addWidget(choices,1);
      auto addButton=[&](const QString &text,const QString &name) { auto *control=new QPushButton(text,&dialog); control->setObjectName(name); controls->addWidget(control); return control; };
      auto *add=addButton("Add","tankMixtureAdd"),*remove=addButton("Remove","tankMixtureRemove");
      auto *up=addButton("Up","tankMixtureUp"),*down=addButton("Down","tankMixtureDown");
      auto refresh=[&] {
         bool exists=false;
         for (int row=0;row<grid->rowCount();++row) exists=exists || grid->item(row,0)->text()==choices->currentText();
         add->setEnabled(choices->count()>0 && !exists); remove->setEnabled(grid->currentRow()>=0);
         up->setEnabled(grid->currentRow()>0); down->setEnabled(grid->currentRow()>=0 && grid->currentRow()+1<grid->rowCount());
      };
      connect(add,&QPushButton::clicked,&dialog,[&] { append(choices->currentText(),"1"); refresh(); });
      connect(remove,&QPushButton::clicked,&dialog,[&] { grid->removeRow(grid->currentRow()); refresh(); });
      auto move=[&](int delta) {
         const int row=grid->currentRow(),target=row+delta;
         if (row<0 || target<0 || target>=grid->rowCount()) return;
         const QSignalBlocker block(grid);
         for (int col=0;col<2;++col) { auto *first=grid->takeItem(row,col),*second=grid->takeItem(target,col); grid->setItem(row,col,second); grid->setItem(target,col,first); }
         grid->selectRow(target); refresh();
      };
      connect(up,&QPushButton::clicked,&dialog,[&] { move(-1); }); connect(down,&QPushButton::clicked,&dialog,[&] { move(1); });
      connect(choices,&QComboBox::currentTextChanged,&dialog,[&] { refresh(); });
      connect(grid,&QTableWidget::itemSelectionChanged,&dialog,[&] { refresh(); }); refresh();
      auto *error=new QLabel(&dialog); error->setObjectName("tankMixtureError"); error->setWordWrap(true); layout->addWidget(error);
      auto *buttons=new QDialogButtonBox(QDialogButtonBox::Ok|QDialogButtonBox::Cancel,&dialog); layout->addWidget(buttons);
      connect(buttons,&QDialogButtonBox::rejected,&dialog,&QDialog::reject);
      connect(buttons,&QDialogButtonBox::accepted,&dialog,[&] {
         for (int row=0;row<grid->rowCount();++row) {
            bool valid=false; const double value=grid->item(row,1)->text().toDouble(&valid);
            if (!valid || !std::isfinite(value) || value<=0) { error->setText("Enter a finite ratio greater than zero for "+grid->item(row,0)->text()+"."); grid->setCurrentCell(row,1); return; }
         }
         dialog.accept();
      });
      dialog.resize(620,420); if (dialog.exec()!=QDialog::Accepted) return;
      QStringList names,mixes;
      for (int row=0;row<grid->rowCount();++row) { names.append(grid->item(row,0)->text()); mixes.append(grid->item(row,1)->text().trimmed()); }
      tanks->setText(names.join(", ")); ratios->setText(mixes.join(" ")); ratios->setData(Qt::UserRole+1,mixes.size()); pairedTankEdits=true;
   });
}
if (object.IsOfType("GmatFunction")) {
   auto *edit=new QPushButton("Edit function file…",this); edit->setObjectName("editFunctionFile"); layout->addWidget(edit);
   auto *create=new QPushButton("New function file…",this); create->setObjectName("newFunctionFile"); layout->addWidget(create);
   const auto functionName=QString::fromStdString(object.GetName());
   connect(create,&QPushButton::clicked,this,[this,functionName] {
      QString path;
      {
         QFileDialog chooser(this,"New GMAT function file",functionName+".gmf","GMAT functions (*.gmf);;All files (*)");
         chooser.setObjectName("newFunctionFileDialog"); chooser.setAcceptMode(QFileDialog::AcceptSave); chooser.setDefaultSuffix("gmf");
         if (chooser.exec()!=QDialog::Accepted || chooser.selectedFiles().isEmpty()) return;
         path=chooser.selectedFiles().first();
      } // Stop filesystem/MIME work before entering the nested editor.
      if (QFileInfo::exists(path)) { reportStatus("That file already exists. Use Edit function file or choose a new name."); return; }
      QString source;
      try { source=functionFileTemplate(path); } catch (const std::exception &error) { reportStatus(QString::fromUtf8(error.what())); return; }
      FunctionFileDialog dialog(path,this,source);
      if (dialog.exec()!=QDialog::Accepted) return;
      for (int row=0;row<table->rowCount();++row) if (table->item(row,0)->text()=="FunctionPath") table->item(row,1)->setText(dialog.savedPath());
      reportStatus("Function file created. Apply to use its path in the mission.");
   });
   connect(edit,&QPushButton::clicked,this,[this] {
      QString path;
      for (int row=0;row<table->rowCount();++row) if (table->item(row,0)->text()=="FunctionPath") path=table->item(row,1)->text();
      if (path.trimmed().isEmpty()) { reportStatus("Choose a function file first."); return; }
      FunctionFileDialog dialog(path,this);
      if (dialog.exec()==QDialog::Accepted && dialog.savedPath()!=QFileInfo(path).absoluteFilePath()) {
         for (int row=0;row<table->rowCount();++row) if (table->item(row,0)->text()=="FunctionPath") table->item(row,1)->setText(dialog.savedPath());
         reportStatus("Function saved to a new file. Apply to use its new path in the mission.");
      }
   });
}
if (object.IsOfType("Array")) {
   auto *button=new QPushButton("Expressions…",this); button->setObjectName("arrayExpressions"); layout->addWidget(button);
   const auto name=QString::fromStdString(object.GetName());
   const int rows=object.GetIntegerParameter("NumRows"),columns=object.GetIntegerParameter("NumCols");
   try { originalExpressions=expressions=arrayExpressions(script,name); setArrayExpressions(script,name,expressions,rows,columns); }
   catch (const std::exception &error) { button->setEnabled(false); button->setToolTip(QString::fromUtf8(error.what())); }
   connect(button,&QPushButton::clicked,this,[this,rows,columns] {
      int pendingRows=rows,pendingColumns=columns;
      for (int row=0;row<table->rowCount();++row) if (table->item(row,0)->text()=="RmatValue") {
         const auto lines=table->item(row,1)->text().split(';');
         pendingRows=lines.size(); pendingColumns=0;
         for (const auto &line:lines) pendingColumns=std::max(pendingColumns,static_cast<int>(line.trimmed().split(QRegularExpression("[\\s,]+"),Qt::SkipEmptyParts).size()));
      }
      int gridRows=pendingRows,gridColumns=pendingColumns;
      for (const auto &value:QJsonDocument::fromJson(expressions.toUtf8()).array()) {
         const auto cell=value.toObject();
         gridRows=std::max(gridRows,cell["row"].toInt()); gridColumns=std::max(gridColumns,cell["column"].toInt());
      }
      QDialog dialog(this); dialog.setObjectName("arrayExpressionDialog"); dialog.setWindowTitle("Array expressions");
      auto *layout=new QVBoxLayout(&dialog);
      auto *help=new QLabel("Nonempty cells run at mission start, in row order, before existing commands. Blank cells keep their numeric initial values. Apply validates formulas without running them. Numeric values and formulas are applied together. Units are user-defined per element; no automatic unit conversion is performed.",&dialog);
      help->setWordWrap(true); layout->addWidget(help);
      auto *grid=new QTableWidget(gridRows,gridColumns,&dialog); grid->setObjectName("arrayExpressionGrid");
      for (int r=0;r<gridRows;++r) for (int c=0;c<gridColumns;++c) {
         auto *item=new QTableWidgetItem; grid->setItem(r,c,item);
         if (r>=pendingRows || c>=pendingColumns) { item->setBackground(QColor(255,235,190)); item->setToolTip("Outside the pending array dimensions. Clear this formula or cancel and enlarge the numeric grid."); }
      }
      for (const auto &value:QJsonDocument::fromJson(expressions.toUtf8()).array()) {
         const auto cell=value.toObject(); const int r=cell["row"].toInt()-1,c=cell["column"].toInt()-1;
         if (r>=0 && r<gridRows && c>=0 && c<gridColumns) grid->item(r,c)->setText(cell["expression"].toString());
      }
      configureTableColumns(grid); fitTableColumns(grid); layout->addWidget(grid);
      auto *buttons=new QDialogButtonBox(QDialogButtonBox::Ok|QDialogButtonBox::Cancel,&dialog); layout->addWidget(buttons);
      auto *error=new QLabel(&dialog); error->setWordWrap(true); layout->addWidget(error);
      const auto validate=[=] {
         bool valid=pendingRows>0 && pendingColumns>0;
         for (int r=0;r<gridRows;++r) for (int c=0;c<gridColumns;++c)
            if ((r>=pendingRows || c>=pendingColumns) && !grid->item(r,c)->text().trimmed().isEmpty()) valid=false;
         buttons->button(QDialogButtonBox::Ok)->setEnabled(valid);
         error->setText(valid ? "" : "Clear formulas in highlighted cells, or cancel and enlarge the numeric grid.");
      };
      connect(grid,&QTableWidget::itemChanged,&dialog,[=] { validate(); }); validate();
      connect(buttons,&QDialogButtonBox::rejected,&dialog,&QDialog::reject);
      connect(buttons,&QDialogButtonBox::accepted,&dialog,&QDialog::accept);
      dialog.resize(650,350);
      if (dialog.exec()!=QDialog::Accepted) return;
      QJsonArray cells;
      for (int r=0;r<gridRows;++r) for (int c=0;c<gridColumns;++c) {
         const auto text=grid->item(r,c)->text().trimmed();
         if (!text.isEmpty()) cells.append(QJsonObject{{"row",r+1},{"column",c+1},{"expression",text}});
      }
      expressions=QString::fromUtf8(QJsonDocument(cells).toJson(QJsonDocument::Compact));
   });
}
}

void ResourceEditor::addSpecializedPostTableControls(GmatBase &object, QVBoxLayout *layout)
{
if (object.IsOfType("ErrorModel")) {
   auto initial=qtResourcePreviewShared(object.Clone()); QComboBox *type=nullptr;
   for (int row=0;row<table->rowCount();++row) if (table->item(row,0)->text()=="Type") type=qobject_cast<QComboBox *>(table->cellWidget(row,1));
   if (type) connect(type,&QComboBox::currentTextChanged,this,[this,initial](const QString &selected) {
      try {
         QtResourcePreview copy(initial->Clone()); copy->SetStringParameter("Type",selected.toStdString()); const auto unit=QString::fromStdString(copy->GetParameterUnit(copy->GetParameterID("Bias")));
         for (int row=0;row<table->rowCount();++row) if (QStringList{"NoiseSigma","Bias","BiasSigma","PassBiases"}.contains(table->item(row,0)->text())) table->item(row,2)->setText(unit);
      } catch (BaseException &failure) { reportStatus(QString::fromStdString(failure.GetFullMessage())); }
   });
}
if (object.IsOfType("AcceptFilter")) {
   auto initial=qtResourcePreviewShared(object.Clone()); QComboBox *mode=nullptr;
   for (int row=0;row<table->rowCount();++row) if (table->item(row,0)->text()=="ThinMode") mode=qobject_cast<QComboBox *>(table->cellWidget(row,1));
   if (mode) connect(mode,&QComboBox::currentTextChanged,this,[this,initial](const QString &selected) {
      try {
         QtResourcePreview copy(initial->Clone()); copy->SetStringParameter("ThinMode",selected.toStdString());
         for (const auto &field:resourceProperties(*copy)) if (field.name=="ThinningFrequency")
            for (int row=0;row<table->rowCount();++row) if (table->item(row,0)->text()==field.name) table->item(row,2)->setText(field.unit);
      } catch (BaseException &failure) { reportStatus(QString::fromStdString(failure.GetFullMessage())); }
   });
}
if (object.IsOfType("EventLocator")) {
   auto *button=new QPushButton("Event locator…",this); button->setObjectName("editEventLocator"); layout->addWidget(button);
   const auto name=object.GetName();
   connect(button,&QPushButton::clicked,this,[this,name,button] {
      try {
         auto *configured=Moderator::Instance()->GetConfiguredObject(name); if (!configured) throw std::runtime_error("This locator is no longer available.");
         auto pending=eventEdits;
         if (pending.isEmpty()) for (int row=0;row<table->rowCount();++row) { const auto field=table->item(row,0)->text(); const auto *combo=qobject_cast<QComboBox *>(table->cellWidget(row,1)); const auto value=combo ? comboValue(combo) : table->item(row,1)->text(); if (value!=original.value(field)) pending.insert(field,value); }
         EventLocatorDialog dialog(*configured,pending,this); if (dialog.exec()!=QDialog::Accepted) return;
         eventEdits=dialog.values();
         for (int row=0;row<table->rowCount();++row) {
            const auto field=table->item(row,0)->text(); if (!eventEdits.contains(field)) continue;
            if (auto *combo=qobject_cast<QComboBox *>(table->cellWidget(row,1))) combo->setCurrentText(eventEdits.value(field)); else table->item(row,1)->setText(eventEdits.value(field));
            for (int column=1;column<table->columnCount();++column) { if (auto *widget=table->cellWidget(row,column)) widget->setEnabled(false); if (auto *item=table->item(row,column)) item->setFlags(item->flags() & ~Qt::ItemIsEditable); }
         }
         button->setText("Event locator… (pending)"); reportStatus("Locator settings are pending. Review them with Event locator…, then Apply.");
      } catch (BaseException &failure) { reportStatus(QString::fromStdString(failure.GetFullMessage())); }
      catch (const std::exception &failure) { reportStatus(QString::fromUtf8(failure.what())); }
   });
}
if (object.IsOfType("GroundStation")) {
   auto *button=new QPushButton("Ground station…",this); button->setObjectName("editGroundStation"); layout->addWidget(button);
   const auto name=object.GetName();
   const QSet<QString> names={"Id","CentralBody","StateType","HorizonReference","Location1","Location2","Location3","MinimumElevationAngle","OrbitColor","TargetColor","HorizonMaskFileName"};
   connect(button,&QPushButton::clicked,this,[this,name,button,names] {
      try {
         auto *configured=Moderator::Instance()->GetConfiguredObject(name);
         if (!configured) throw std::runtime_error("This station is no longer available.");
         auto pending=stationEdits;
         if (pending.isEmpty()) for (int row=0;row<table->rowCount();++row) {
            const auto field=table->item(row,0)->text(); if (!names.contains(field)) continue;
            const auto *combo=qobject_cast<QComboBox *>(table->cellWidget(row,1));
            const auto value=combo ? comboValue(combo) : table->item(row,1)->text();
            if (value!=original.value(field)) pending.insert(field,value);
         }
         GroundStationDialog dialog(*configured,pending,this); if (dialog.exec()!=QDialog::Accepted) return;
         stationEdits=dialog.values();
         for (int row=0;row<table->rowCount();++row) {
            const auto field=table->item(row,0)->text(); if (!names.contains(field)) continue;
            const auto value=stationEdits.value(field);
            if (auto *combo=qobject_cast<QComboBox *>(table->cellWidget(row,1))) { if (combo->findText(value)<0) combo->addItem(value); combo->setCurrentText(value); }
            else if (auto *item=table->item(row,1)) item->setText(value);
            for (int column=1;column<table->columnCount();++column) {
               if (auto *widget=table->cellWidget(row,column)) widget->setEnabled(false);
               if (auto *item=table->item(row,column)) item->setFlags(item->flags() & ~Qt::ItemIsEditable);
            }
         }
         button->setText("Ground station… (pending)"); reportStatus("Station settings are pending. Use Ground station… to review them, then Apply.");
      } catch (BaseException &failure) { reportStatus(QString::fromStdString(failure.GetFullMessage())); }
      catch (const std::exception &failure) { reportStatus(QString::fromUtf8(failure.what())); }
   });
}
}
