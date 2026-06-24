#pragma once
// Theme.h -- Central color/style constants for AssetCore.
//
// RULE: Widgets that should follow the global dark/light theme
// must NOT hardcode hex colors or call setPalette(). Instead:
//   1. setObjectName("SomeName") on the widget
//   2. Define "#SomeName { ... }" in BOTH dark.qss and light.qss
//
// This header exists only for the rare cases where a C++ value
// is genuinely needed (e.g. QColor for QPainter/QtCharts, which
// cannot be styled via QSS). Those colors are theme-INDEPENDENT
// brand colors (the green accent) that look correct in both
// themes, by design -- never use this for backgrounds/text that
// must flip between light and dark.
#include <QColor>

namespace Theme {
    // Brand accent -- intentionally same in both themes
    inline const QColor Accent       = QColor(0x9F, 0xE8, 0x70);
    inline const QColor AccentHover  = QColor(0xC6, 0xF5, 0x9A);
    inline const QColor Warning      = QColor(0xE8, 0xC8, 0x70);
    inline const QColor Danger       = QColor(0xE8, 0x70, 0x70);
    inline const QColor Info         = QColor(0x70, 0xB8, 0xE8);

    // Object names -- used by setObjectName() + matching QSS selectors.
    // Add new ones here AND in both dark.qss/light.qss when needed.
    namespace ObjectNames {
        inline const char* PageRoot      = "PageRoot";
        inline const char* CardSurface   = "CardSurface";
        inline const char* ChartCard     = "ChartCard";
        inline const char* DonutCard     = "DonutCard";
        inline const char* RecentCard    = "RecentCard";
        inline const char* PageTitle     = "PageTitle";
        inline const char* SectionTitle  = "SectionTitle";
        inline const char* MutedLabel    = "MutedLabel";
        inline const char* PrimaryButton = "PrimaryButton";
        inline const char* GhostButton   = "GhostButton";
        inline const char* DangerButton  = "DangerButton";
        inline const char* ThemeTile     = "ThemeTile";
    }
}
