#include "InkDeskTheme.h"

#include <GfxRenderer.h>

#include <algorithm>
#include <cstring>

#include "components/UITheme.h"
#include "fontIds.h"

void InkDeskTheme::drawHeader(const GfxRenderer& renderer, const Rect rect, const char* title, const char* subtitle,
                              const bool backButton) const {
  (void)rect;
  (void)subtitle;
  (void)backButton;
  inkdesk::drawPanelWindowBackdrop(renderer, title ? title : "InkDesk", "InkDesk");
}

void InkDeskTheme::drawSubHeader(const GfxRenderer& renderer, const Rect rect, const char* label,
                                 const char* rightLabel) const {
  const int inset = InkDeskMetrics::values.listInset;
  const int x = rect.x + inset;
  const int w = std::max(0, rect.width - inset * 2);
  renderer.fillRect(x, rect.y, w, rect.height, false);
  const int lineH = renderer.getLineHeight(UI_10_FONT_ID);
  const int textY = rect.y + std::max(0, (rect.height - lineH) / 2);

  int rightW = 0;
  if (rightLabel && rightLabel[0] != '\0') {
    const auto truncRight = renderer.truncatedText(SMALL_FONT_ID, rightLabel, w / 2, EpdFontFamily::REGULAR);
    rightW = renderer.getTextWidth(SMALL_FONT_ID, truncRight.c_str());
    const int smallH = renderer.getLineHeight(SMALL_FONT_ID);
    const int smallY = rect.y + std::max(0, (rect.height - smallH) / 2);
    renderer.drawText(SMALL_FONT_ID, x + w - 12 - rightW, smallY, truncRight.c_str(), true);
  }
  if (label && label[0] != '\0') {
    const int availW = std::max(40, w - 24 - rightW - (rightW > 0 ? 10 : 0));
    const auto truncLabel = renderer.truncatedText(UI_10_FONT_ID, label, availW, EpdFontFamily::BOLD);
    renderer.drawText(UI_10_FONT_ID, x + 12, textY, truncLabel.c_str(), true, EpdFontFamily::BOLD);
  }
  renderer.fillRect(x, rect.y + rect.height - 2, w, 2, true);
}

Rect InkDeskTheme::drawPopup(const GfxRenderer& renderer, const char* message) const {
  const int screenW = renderer.getScreenWidth();
  const int screenH = renderer.getScreenHeight();
  const int maxTextW = screenW - 96;
  const std::string displayMsg =
      renderer.truncatedText(UI_10_FONT_ID, message ? message : "", maxTextW, EpdFontFamily::BOLD);
  const int textW = renderer.getTextWidth(UI_10_FONT_ID, displayMsg.c_str(), EpdFontFamily::BOLD);
  const int textH = renderer.getLineHeight(UI_10_FONT_ID);

  const int w = std::max(240, std::min(screenW - 48, textW + 56));
  const int h = inkdesk::kWindowTitleHeight + textH + 54;
  const int x = (screenW - w) / 2;
  const int y = (screenH - h) / 2;
  const Rect dialogRect{x, y, w, h};

  inkdesk::drawModalFrame(renderer, dialogRect, "InkDesk", false);

  const int contentTop = y + inkdesk::kWindowTitleHeight + 2;
  const int textX = x + (w - textW) / 2;
  const int textY = contentTop + 14;
  renderer.drawText(UI_10_FONT_ID, textX, textY, displayMsg.c_str(), true, EpdFontFamily::BOLD);
  renderer.displayBuffer();
  return dialogRect;
}

void InkDeskTheme::fillPopupProgress(const GfxRenderer& renderer, const Rect& layout, const int progress) const {
  const int barX = layout.x + 22;
  const int barW = std::max(20, layout.width - 44);
  const int barH = 14;
  const int barY = layout.y + layout.height - barH - 14;
  inkdesk::drawProgressMeter(renderer, Rect{barX, barY, barW, barH}, std::clamp(progress, 0, 100));
  renderer.displayWindow(barX, barY, barW, barH);
}
