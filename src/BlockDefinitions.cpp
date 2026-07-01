#include "BlockDefinitions.h"

namespace QtStudy {

QColor colorForBlock(const QString &type)
{
    if (type == "move") {
        return QColor("#4f8cff");
    }
    if (type == "wait") {
        return QColor("#ffb84f");
    }
    if (type == "print") {
        return QColor("#50b878");
    }
    return QColor("#c77dff");
}

QString titleForBlock(const QString &type)
{
    if (type == "move") {
        return "Move Action";
    }
    if (type == "wait") {
        return "Wait Action";
    }
    if (type == "print") {
        return "Print Action";
    }
    return "Loop x3";
}

} // namespace QtStudy
