#pragma once
#include <QString>
class GmatBase;

namespace GmatQtResourceProperties {
bool externalForceSetting(GmatBase &object, const QString &name);
GmatBase *forcePropertyOwner(GmatBase &object, const QString &name, QString &leaf);
}
