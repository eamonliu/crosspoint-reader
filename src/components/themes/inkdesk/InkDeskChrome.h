#pragma once

#include <GfxRenderer.h>

#include "components/themes/BaseTheme.h"
#include "components/themes/inkdesk/InkDeskArt.h"

namespace inkdesk {

// Classic Macintosh System 1-6 layout metrics for 480x800 portrait e-paper.
constexpr int kMenuBarHeight = 40;
constexpr int kDeskInsetX = 12;
constexpr int kDeskInsetTop = 12;
constexpr int kDeskInsetBottom = 18;
constexpr int kWindowTitleHeight = 36;
constexpr int kWindowBorder = 2;
constexpr int kWindowShadow = 4;
// Total vertical offset from top of screen to the inside top of a panel window:
// Menu bar (40) + desk top gap (12) + title bar (36) + border (2) = 90 px.
constexpr int kPanelHeaderTotalHeight = kMenuBarHeight + kDeskInsetTop + kWindowTitleHeight + kWindowBorder;

// Draw a 1-bit MSB-first packed bitmap (1 = black ink, 0 = white paper) at integer scale (1 or 2).
void drawBitmap1Bit(const GfxRenderer& renderer, const uint8_t* data, int srcW, int srcH, int dstX, int dstY,
                    int scale = 1, bool invert = false);

// Draw a 32x32 Macintosh ICN# icon+mask at integer scale (1 = 32x32, 2 = 64x64).
// Masked pixels paint opaque paper/ink so icons sit cleanly over the stippled desktop.
void drawMaskedIcon(const GfxRenderer& renderer, const inkdesk_art::MaskedIcon& icon, int dstX, int dstY, int scale = 1,
                    bool invert = false);

// Classic 4x4 Macintosh desktop stipple pattern (12.5% diagonal dots, airy on e-paper).
void fillStipple(const GfxRenderer& renderer, Rect rect);

// Dotted horizontal separator line (2px ink, 2px paper).
void drawDottedHLine(const GfxRenderer& renderer, int x, int y, int width, bool black = true);

// Classic Macintosh 40px top menu bar:
// [HappyMac] leftTitle                     [HH:MM] [86% Battery]
void drawMenuBar(const GfxRenderer& renderer, const char* leftTitle);

// Classic Macintosh System 1-6 window frame:
// 4px hard black drop shadow, 2px solid border, white interior, 36px pinstriped title bar
// with left close box and right zoom box, and centered title cutout (inverted when selectedTitle).
void drawWindowFrame(const GfxRenderer& renderer, Rect rect, const char* title, bool selectedTitle = false,
                     bool showControls = true, bool drawShadow = true);

// Classic Macintosh thick-bordered progress meter (2px border, 2px white gutter, solid black fill).
void drawProgressMeter(const GfxRenderer& renderer, Rect rect, int percent);

// Full-screen Classic Mac windowed panel backdrop for sub-activities:
// Menu bar + stippled desktop + framed window with striped title bar.
// Returns the inner content rectangle inside the window borders below the title bar.
Rect drawPanelWindowBackdrop(const GfxRenderer& renderer, const char* title, const char* menuBarTitle = "InkDesk");

// Classic Mac double-bordered modal dialog frame (used by popups and OptionPopup).
void drawModalFrame(const GfxRenderer& renderer, Rect dialogRect, const char* title = nullptr,
                    bool dimBackground = true);

// Deterministic fallback 1-bit cover art index for a book title/path.
const uint8_t* fallbackCoverFor(const char* key);

}  // namespace inkdesk
