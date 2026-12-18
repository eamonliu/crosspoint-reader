#include "InkDeskHomeUi.h"

#include <Bitmap.h>
#include <HalStorage.h>

#include <algorithm>
#include <cstdio>
#include <string>

#include "components/UITheme.h"
#include "components/themes/BaseTheme.h"
#include "components/themes/inkdesk/InkDeskChrome.h"
#include "fontIds.h"

namespace inkdesk {

namespace {

void drawCoverSlot(const GfxRenderer& renderer, const Rect slot, const RecentBook& book) {
  // Classic Mac 2px border + 3px solid black drop shadow.
  renderer.fillRect(slot.x + 3, slot.y + slot.height, slot.width, 3, true);
  renderer.fillRect(slot.x + slot.width, slot.y + 3, 3, slot.height, true);
  renderer.fillRect(slot.x, slot.y, slot.width, slot.height, false);
  renderer.drawRect(slot.x, slot.y, slot.width, slot.height, 2, true);

  const Rect inner{slot.x + 2, slot.y + 2, slot.width - 4, slot.height - 4};
  bool drewThumb = false;
  if (!book.coverBmpPath.empty()) {
    const std::string thumbPath = UITheme::getCoverThumbPath(book.coverBmpPath, 148);
    HalFile file;
    if (Storage.openFileForRead("HOME", thumbPath, file)) {
      Bitmap bitmap(file);
      if (bitmap.parseHeaders() == BmpReaderError::Ok) {
        drewThumb = BaseTheme::drawCoverThumbFill(renderer, bitmap, inner);
      }
      file.close();
    }
  }
  if (!drewThumb) {
    // Draw crisp 2x InkDesk procedural 1-bit pixel-art cover clipped cleanly inside inner rect.
    const auto savedClip = renderer.getClipRect();
    renderer.setClipRect(inner.x, inner.y, inner.width, inner.height);
    const int artW = inkdesk_art::kCoverArtWidth * 2;
    const int artH = inkdesk_art::kCoverArtHeight * 2;
    const int artX = inner.x + (inner.width - artW) / 2;
    const int artY = inner.y + (inner.height - artH) / 2;
    drawBitmap1Bit(renderer, fallbackCoverFor(book.path.c_str()), inkdesk_art::kCoverArtWidth,
                   inkdesk_art::kCoverArtHeight, artX, artY, 2, false);
    renderer.setClipRect(savedClip[0], savedClip[1], savedClip[2], savedClip[3]);
  }
}

void drawContinueReadingWindow(const GfxRenderer& renderer, const Rect winRect,
                               const std::vector<RecentBook>& recentBooks, const int continueProgress,
                               const bool selected) {
  drawWindowFrame(renderer, winRect, "Continue Reading", selected, true, true);

  const int bodyTop = winRect.y + kWindowTitleHeight + kWindowBorder;
  const int bodyH = winRect.height - kWindowTitleHeight - kWindowBorder * 2;

  if (recentBooks.empty()) {
    // Clean Macintosh empty state when no book has been opened yet.
    const int iconX = winRect.x + 28;
    const int iconY = bodyTop + (bodyH - 64) / 2;
    drawMaskedIcon(renderer, inkdesk_art::kIconBook, iconX, iconY, 2, false);

    const int textX = iconX + 82;
    const int textW = winRect.x + winRect.width - textX - 20;
    const int titleH = renderer.getLineHeight(UI_12_FONT_ID);
    const int subH = renderer.getLineHeight(UI_10_FONT_ID);
    const int startY = bodyTop + (bodyH - (titleH + subH + 8)) / 2;
    const std::string heading = renderer.truncatedText(UI_12_FONT_ID, "No Book Open", textW);
    const std::string hint = renderer.truncatedText(UI_10_FONT_ID, "Open Library or Files", textW);
    renderer.drawText(UI_12_FONT_ID, textX, startY, heading.c_str(), true);
    renderer.drawText(UI_10_FONT_ID, textX, startY + titleH + 8, hint.c_str(), true);
    return;
  }

  const RecentBook& book = recentBooks.front();
  const int coverW = 96;
  const int coverH = 128;
  const Rect coverSlot{winRect.x + 18, bodyTop + (bodyH - coverH) / 2, coverW, coverH};
  drawCoverSlot(renderer, coverSlot, book);

  const int metaX = coverSlot.x + coverSlot.width + 20;
  const int metaW = winRect.x + winRect.width - metaX - 18;

  // Book title (up to 2 lines in Chicago 12).
  const auto titleLines = renderer.wrappedText(UI_12_FONT_ID, book.title.c_str(), metaW, 2);
  const int titleLineH = renderer.getLineHeight(UI_12_FONT_ID);
  int curY = coverSlot.y + 4;
  for (const auto& line : titleLines) {
    renderer.drawText(UI_12_FONT_ID, metaX, curY, line.c_str(), true);
    curY += titleLineH;
  }

  // Author line in crisp Apple Geneva.
  if (!book.author.empty()) {
    curY += 4;
    const std::string authorStr = renderer.truncatedText(UI_10_FONT_ID, book.author.c_str(), metaW);
    renderer.drawText(UI_10_FONT_ID, metaX, curY, authorStr.c_str(), true);
  }

  // Thick-bordered Classic Mac progress meter + Monaco percentage at bottom of card.
  const int pct = continueProgress >= 0 ? std::clamp(continueProgress, 0, 100) : 0;
  char pctBuf[8];
  snprintf(pctBuf, sizeof(pctBuf), "%d%%", pct);
  const int pctW = renderer.getTextWidth(SMALL_FONT_ID, pctBuf);
  const int pctH = renderer.getLineHeight(SMALL_FONT_ID);
  const int meterH = 16;
  const int meterY = coverSlot.y + coverSlot.height - meterH - 4;
  const int meterW = std::max(60, metaW - pctW - 12);
  drawProgressMeter(renderer, Rect{metaX, meterY, meterW, meterH}, pct);
  renderer.drawText(SMALL_FONT_ID, metaX + meterW + 10, meterY + (meterH - pctH) / 2 + 1, pctBuf, true);
}

void drawFinderIconGrid(const GfxRenderer& renderer, const Rect gridRect,
                        const DesktopAppEntry (&apps)[kDesktopAppCount], const int selectorIndex) {
  constexpr int cols = 3;
  constexpr int rows = 2;
  const int colW = gridRect.width / cols;
  const int rowH = gridRect.height / rows;
  const int labelH = renderer.getLineHeight(UI_10_FONT_ID);

  for (int i = 0; i < kDesktopAppCount; ++i) {
    const int col = i % cols;
    const int row = i / cols;
    const int cellX = gridRect.x + col * colW;
    const int cellY = gridRect.y + row * rowH;
    const int centerX = cellX + colW / 2;

    const bool selected = (selectorIndex == i + 1);
    const int iconSize = inkdesk_art::kIconSize * 2;  // 64x64 crisp 2x pixel icon
    const int totalContentH = iconSize + 10 + labelH + 6;
    const int iconY = cellY + std::max(4, (rowH - totalContentH) / 2);
    const int iconX = centerX - iconSize / 2;

    drawMaskedIcon(renderer, *apps[i].icon, iconX, iconY, 2, false);

    // Classic Mac Finder label pill: white paper cutout when normal, solid black invert when selected.
    const EpdFontFamily::Style style = selected ? EpdFontFamily::BOLD : EpdFontFamily::REGULAR;
    const std::string label = renderer.truncatedText(UI_10_FONT_ID, apps[i].label, colW - 14, style);
    const int textW = renderer.getTextWidth(UI_10_FONT_ID, label.c_str(), style);
    const int pillPadX = 8;
    const int pillPadY = 3;
    const int pillW = textW + pillPadX * 2;
    const int pillH = labelH + pillPadY * 2;
    const int pillX = centerX - pillW / 2;
    const int pillY = iconY + iconSize + 8;

    renderer.fillRect(pillX, pillY, pillW, pillH, selected);
    renderer.drawText(UI_10_FONT_ID, centerX - textW / 2, pillY + pillPadY, label.c_str(), !selected, style);
  }
}

}  // namespace

Rect renderDesktopCatTail(const GfxRenderer& renderer, const int tailFrame) {
  const int screenW = renderer.getScreenWidth();
  const int sceneW = inkdesk_art::kSceneWidth * 2;
  const int sceneX = (screenW - sceneW) / 2;
  const int sceneY = kMenuBarHeight;
  const int dstX = sceneX + inkdesk_art::kTailPatchX * 2;
  const int dstY = sceneY + inkdesk_art::kTailPatchY * 2;
  const int dstW = inkdesk_art::kTailPatchWidth * 2;
  const int dstH = inkdesk_art::kTailPatchHeight * 2;
  const int idx = ((tailFrame % inkdesk_art::kTailFrameCount) + inkdesk_art::kTailFrameCount) %
                  inkdesk_art::kTailFrameCount;
  drawBitmap1Bit(renderer, inkdesk_art::kTailFrames[idx], inkdesk_art::kTailPatchWidth, inkdesk_art::kTailPatchHeight,
                 dstX, dstY, 2, false);
  return Rect{dstX, dstY, dstW, dstH};
}

void renderDesktopHome(const GfxRenderer& renderer, const std::vector<RecentBook>& recentBooks,
                       const int continueProgress, const int selectorIndex,
                       const DesktopAppEntry (&apps)[kDesktopAppCount], const int tailFrame) {
  const int screenW = renderer.getScreenWidth();
  const int screenH = renderer.getScreenHeight();

  // 1. Classic Macintosh Top Menu Bar (40px).
  drawMenuBar(renderer, "Desktop");

  // 2. Full-width 1-bit Classic Mac Desk Illustration (240x116 scaled 2x -> 480x232).
  const int sceneW = inkdesk_art::kSceneWidth * 2;
  const int sceneH = inkdesk_art::kSceneHeight * 2;
  const int sceneX = (screenW - sceneW) / 2;
  const int sceneY = kMenuBarHeight;
  renderer.fillRect(0, sceneY, screenW, sceneH, false);
  drawBitmap1Bit(renderer, inkdesk_art::kSceneDesk, inkdesk_art::kSceneWidth, inkdesk_art::kSceneHeight, sceneX, sceneY,
                 2, false);
  if (tailFrame != 0) {
    renderDesktopCatTail(renderer, tailFrame);
  }
  // Crisp 2px bottom border under the desk scene.
  const int deskTop = sceneY + sceneH + 2;
  renderer.fillRect(0, sceneY + sceneH, screenW, 2, true);

  // 3. Classic Macintosh Stippled Desktop below the illustration.
  fillStipple(renderer, Rect{0, deskTop, screenW, screenH - deskTop});

  // 4. "Continue Reading" Classic Mac Window.
  const int winX = 18;
  const int winY = deskTop + 14;
  const int winW = screenW - winX * 2 - kWindowShadow;
  const int winH = 192;
  drawContinueReadingWindow(renderer, Rect{winX, winY, winW, winH}, recentBooks, continueProgress, selectorIndex == 0);

  // 5. 3x2 Classic Macintosh Finder Desktop Icon Grid.
  const int gridTop = winY + winH + kWindowShadow + 14;
  const int gridBottom = screenH - 12;
  drawFinderIconGrid(renderer, Rect{14, gridTop, screenW - 28, std::max(160, gridBottom - gridTop)}, apps,
                     selectorIndex);
}

int hitTestDesktopHome(const GfxRenderer& renderer, const int tapX, const int tapY) {
  const int screenW = renderer.getScreenWidth();
  const int screenH = renderer.getScreenHeight();

  const int sceneH = inkdesk_art::kSceneHeight * 2;
  const int deskTop = kMenuBarHeight + sceneH + 2;

  const int winX = 18;
  const int winY = deskTop + 14;
  const int winW = screenW - winX * 2 - kWindowShadow;
  const int winH = 192;
  if (tapX >= winX && tapX < winX + winW && tapY >= winY && tapY < winY + winH) {
    return 0;
  }

  const int gridX = 14;
  const int gridW = screenW - 28;
  const int gridTop = winY + winH + kWindowShadow + 14;
  const int gridH = std::max(160, (screenH - 12) - gridTop);
  if (tapX >= gridX && tapX < gridX + gridW && tapY >= gridTop && tapY < gridTop + gridH) {
    constexpr int cols = 3;
    constexpr int rows = 2;
    const int colW = gridW / cols;
    const int rowH = gridH / rows;
    if (colW > 0 && rowH > 0) {
      const int col = std::clamp((tapX - gridX) / colW, 0, cols - 1);
      const int row = std::clamp((tapY - gridTop) / rowH, 0, rows - 1);
      return 1 + row * cols + col;
    }
  }
  return -1;
}

}  // namespace inkdesk
