#pragma once
#include "MainWindow.hpp"
#include <QString>
#include <QStringList>

class QMdiArea;
class QMdiSubWindow;
class GmatBase;

namespace GmatQtMainWindow {
bool setGmatScriptDirectory(const QString &directory);
void keepWorkspaceWindowReachable(QMdiArea *workspace, QMdiSubWindow *child);
void showNewWorkspaceWindow(QMdiArea *workspace, QMdiSubWindow *child);
QString omitUnsetHardwareFovs(QString script, GmatBase *replacement = nullptr);
QString qtConfiguredScript();
QStringList creatableResourceTypes();
bool resourceCanBeCloned(GmatBase *object, MainWindow::ResourceClonePolicy policy = MainWindow::ResourceClonePolicy::Native);
}
