#pragma once

#include <QColor>
#include <QString>
#include <QtGlobal>

namespace QtStudy {

inline constexpr auto BlockMimeType = "application/x-qt-study-block";
inline constexpr qreal ActionBlockWidth = 160;
inline constexpr qreal ActionBlockHeight = 56;
inline constexpr qreal LoopBlockWidth = 230;
inline constexpr qreal LoopMinHeight = 170;
inline constexpr qreal LoopHeaderHeight = 48;
inline constexpr qreal LoopBottomPadding = 16;
inline constexpr qreal SlotGap = 10;
inline constexpr qreal SlotTopPadding = 10;
inline constexpr qreal SnapDistance = 42;
inline constexpr qreal MainStackX = 28;
inline constexpr qreal MainStackTop = 24;
inline constexpr qreal MainStackGap = 14;
inline constexpr qreal MinSceneWidth = 640;
inline constexpr qreal MinSceneHeight = 420;
inline constexpr qreal SceneMargin = 96;

QColor colorForBlock(const QString &type);
QString titleForBlock(const QString &type);

} // namespace QtStudy
