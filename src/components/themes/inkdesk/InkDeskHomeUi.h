#pragma once

#include <GfxRenderer.h>

#include <vector>

#include "RecentBooksStore.h"
#include "components/themes/BaseTheme.h"
#include "components/themes/inkdesk/InkDeskArt.h"

namespace inkdesk {

struct DesktopAppEntry {
  const char* label;
  const inkdesk_art::MaskedIcon* icon;
};

constexpr int kDesktopAppCount = 6;
constexpr int kDesktopTotalItems = 1 + kDesktopAppCount;  // 0 = Continue Reading, 1..6 = 3x2 Finder grid

// Render the complete InkDesk Retro Macintosh Desktop Home screen (480x800 portrait):
// Menu bar + 2x pixel-art desk scene + stippled desktop + Continue Reading window + 3x2 Finder grid.
void renderDesktopHome(const GfxRenderer& renderer, const std::vector<RecentBook>& recentBooks, int continueProgress,
                       int selectorIndex, const DesktopAppEntry (&apps)[kDesktopAppCount], int tailFrame = 0);

// Blit only the 2x cat-tail patch (88x62) into the framebuffer and return its screen rect
// for hardware partial-window refresh via renderer.displayWindow().
Rect renderDesktopCatTail(const GfxRenderer& renderer, int tailFrame);

// Hit-test a logical screen tap against the InkDesk desktop slots:
// returns 0 for the Continue Reading window, 1..6 for the 3x2 Finder icon grid, or -1 if none.
int hitTestDesktopHome(const GfxRenderer& renderer, int tapX, int tapY);

}  // namespace inkdesk
