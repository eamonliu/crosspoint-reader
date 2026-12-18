#include "BootActivity.h"

#include <BoardConfig.h>
#include <GfxRenderer.h>
#include <I18n.h>

#include "components/themes/inkdesk/InkDeskChrome.h"
#include "fontIds.h"
#include "images/Logo120.h"

void BootActivity::onEnter() {
  Activity::onEnter();

  const auto pageWidth = renderer.getScreenWidth();
  const auto pageHeight = renderer.getScreenHeight();

  renderer.clearScreen();
#if FREEINK_DEVICE_PAPERDIY || FREEINK_DEVICE_X4PRO || FREEINK_DEVICE_X4CLASSIC || FREEINK_DEVICE_X4 || \
    FREEINK_DEVICE_X3
  // Classic Macintosh "Welcome to InkDesk" boot splash on stippled desktop.
  inkdesk::fillStipple(renderer, Rect{0, 0, pageWidth, pageHeight});
  const int winW = 340;
  const int winH = 228;
  const int winX = (pageWidth - winW) / 2;
  const int winY = (pageHeight - winH) / 2;
  inkdesk::drawModalFrame(renderer, Rect{winX, winY, winW, winH}, "InkDesk", false);

  const int contentTop = winY + inkdesk::kWindowTitleHeight + 2;
  inkdesk::drawMaskedIcon(renderer, inkdesk_art::kIconMac, (pageWidth - 64) / 2, contentTop + 20, 2, false);
  renderer.drawCenteredText(UI_12_FONT_ID, contentTop + 98, "Welcome to InkDesk", true);
  renderer.drawCenteredText(SMALL_FONT_ID, contentTop + 138, "Starting system...");
#else
  renderer.drawImage(Logo120, (pageWidth - 120) / 2, (pageHeight - 120) / 2, 120, 120);
  renderer.drawCenteredText(UI_10_FONT_ID, pageHeight / 2 + 70, tr(STR_CROSSPOINT), true, EpdFontFamily::BOLD);
  renderer.drawCenteredText(SMALL_FONT_ID, pageHeight / 2 + 95, tr(STR_BOOTING));
  renderer.drawCenteredText(SMALL_FONT_ID, pageHeight - 30, CROSSPOINT_VERSION);
#endif
  renderer.displayBuffer();
}
