/// global static color theme constants

#ifndef COLOR_H
#define COLOR_H

#include <QColor>

namespace Color {

inline constexpr Qt::GlobalColor Wire = Qt::darkBlue;   ///< schematic wires
inline constexpr Qt::GlobalColor Pin = Qt::darkBlue;    ///< component pins
inline constexpr Qt::GlobalColor Comp = Qt::darkGreen;  ///< component body

}  // namespace Color

#endif  // COLOR_H
