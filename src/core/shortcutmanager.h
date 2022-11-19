#ifndef DVIEWSHORTCUTMANAGER_H
#define DVIEWSHORTCUTMANAGER_H

#include <QList>
#include <QKeySequence>
#include "shortcuts.h"

namespace dview {

class ShortcutManager {
public:
    ShortcutManager();

    static QList<QKeySequence> getShortcuts(const QString &key);
};

}
#endif 
