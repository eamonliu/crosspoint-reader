#include "InkDeskChrome.h"

#include <HalClock.h>
#include <HalGPIO.h>
#include <HalPowerManager.h>

#include <algorithm>
#include <cstdio>

#include "CrossPointSettings.h"
#include "fontIds.h"

namespace inkdesk {

void drawBitmap1Bit(const GfxRenderer& renderer, const uint8_t* data, const int srcW, const int srcH, const int dstX,
                    const int dstY, const int scale, const bool invert) {
  if (!data || srcW <= 0 || srcH <= 0 || scale <= 0) return;
  const int rowBytes = (srcW + 7) >> 3;
  for (int y = 0; y < srcH; ++y) {
    const uint8_t* row = data + y * rowBytes;
    const int py = dstY + y * scale;
    for (int x = 0; x < srcW; ++x) {
      const bool ink = ((row[x >> 3] >> (7 - (x & 7))) & 1) != 0;
      const bool black = invert ? !ink : ink;
      if (scale == 1) {
        renderer.drawPixel(dstX + x, py, black);
      } else {
        renderer.fillRect(dstX + x * scale, py, scale, scale, black);
      }
    }
  }
}

void drawMaskedIcon(const GfxRenderer& renderer, const inkdesk_art::MaskedIcon& icon, const int dstX, const int dstY,
                    const int scale, const bool invert) {
  if (!icon.ink || !icon.mask || scale <= 0) return;
  constexpr int kSize = inkdesk_art::kIconSize;
  constexpr int kRowBytes = kSize / 8;
  for (int y = 0; y < kSize; ++y) {
    const uint8_t* inkRow = icon.ink + y * kRowBytes;
    const uint8_t* maskRow = icon.mask + y * kRowBytes;
    const int py = dstY + y * scale;
    for (int x = 0; x < kSize; ++x) {
      const uint8_t bit = static_cast<uint8_t>(0x80 >> (x & 7));
      if ((maskRow[x >> 3] & bit) == 0) continue;
      const bool ink = (inkRow[x >> 3] & bit) != 0;
      const bool black = invert ? !ink : ink;
      if (scale == 1) {
        renderer.drawPixel(dstX + x, py, black);
      } else {
        renderer.fillRect(dstX + x * scale, py, scale, scale, black);
      }
    }
  }
}

void fillStipple(const GfxRenderer& renderer, const Rect rect) {
  if (rect.width <= 0 || rect.height <= 0) return;
  renderer.fillRect(rect.x, rect.y, rect.width, rect.height, false);
  const int xEnd = rect.x + rect.width;
  const int yEnd = rect.y + rect.height;
  for (int y = rect.y; y < yEnd; y += 2) {
    const int xStart = rect.x + (((y & 2) - (rect.x & 3)) & 3);
    for (int x = xStart; x < xEnd; x += 4) {
      renderer.drawPixel(x, y, true);
    }
  }
}

void drawDottedHLine(const GfxRenderer& renderer, const int x, const int y, const int width, const bool black) {
  if (width <= 0) return;
  for (int dx = 0; dx < width; dx += 4) {
    const int seg = std::min(2, width - dx);
    renderer.fillRect(x + dx, y, seg, 1, black);
  }
}

namespace {
void drawPixelBattery(const GfxRenderer& renderer, const int x, const int y, const int percent, const bool charging) {
  // Crisp 26x14 retro pixel battery icon matching InkDesk prototype.
  constexpr int bodyW = 23;
  constexpr int bodyH = 14;
  renderer.fillRect(x, y, bodyW, bodyH, false);
  renderer.drawRect(x, y, bodyW, bodyH, 2, true);
  // Positive terminal nub on right.
  renderer.fillRect(x + bodyW, y + 4, 3, 6, true);
  // Fill bars inside (inner area: x+3..x+19, y+3..y+10 -> 17x8).
  const int clamped = std::clamp(percent, 0, 100);
  const int fillW = (17 * clamped + 50) / 100;
  if (fillW > 0) {
    renderer.fillRect(x + 3, y + 3, fillW, 8, true);
  }
  if (charging) {
    // Small white notch / bolt marker inside battery when charging.
    renderer.fillRect(x + 10, y + 5, 3, 4, false);
    renderer.drawPixel(x + 11, y + 6, true);
  }
}
}  // namespace

void drawMenuBar(const GfxRenderer& renderer, const char* leftTitle) {
  const int screenW = renderer.getScreenWidth();
  renderer.fillRect(0, 0, screenW, kMenuBarHeight, false);
  // Crisp 2px classic Mac menu bar separator.
  renderer.fillRect(0, kMenuBarHeight - 2, screenW, 2, true);

  // Left: Happy Mac icon (32x32 centered vertically) + Title in Chicago bold.
  constexpr int leftPad = 12;
  drawMaskedIcon(renderer, inkdesk_art::kIconMac, leftPad, (kMenuBarHeight - 2 - inkdesk_art::kIconSize) / 2, 1, false);
  if (leftTitle && leftTitle[0] != '\0') {
    const int titleH = renderer.getLineHeight(UI_10_FONT_ID);
    const int titleY = (kMenuBarHeight - 2 - titleH) / 2 + 1;
    renderer.drawText(UI_10_FONT_ID, leftPad + inkdesk_art::kIconSize + 8, titleY, leftTitle, true,
                      EpdFontFamily::BOLD);
  }

  // Right cluster: [Clock]  [XX%] [Battery]
  constexpr int rightPad = 14;
  int cursorRight = screenW - rightPad;

  // Battery glyph (26x14).
  const int battPct = static_cast<int>(std::min<uint16_t>(100, powerManager.getBatteryPercentage()));
  const bool charging = gpio.isUsbConnected();
  cursorRight -= 26;
  drawPixelBattery(renderer, cursorRight, (kMenuBarHeight - 2 - 14) / 2, battPct, charging);

  const int smallH = renderer.getLineHeight(SMALL_FONT_ID);
  const int smallY = (kMenuBarHeight - 2 - smallH) / 2 + 1;

  if (SETTINGS.hideBatteryPercentage != CrossPointSettings::HIDE_BATTERY_PERCENTAGE::HIDE_ALWAYS) {
    char pctBuf[8];
    snprintf(pctBuf, sizeof(pctBuf), "%d%%", battPct);
    const int pctW = renderer.getTextWidth(SMALL_FONT_ID, pctBuf);
    cursorRight -= (pctW + 6);
    renderer.drawText(SMALL_FONT_ID, cursorRight, smallY, pctBuf, true);
  }

  // Real RTC clock (HH:MM) in crisp Monaco monospace.
  char clockBuf[12];
  if (SETTINGS.clockShowInHeader && halClock.isAvailable() &&
      halClock.formatTime(clockBuf, sizeof(clockBuf), SETTINGS.clockFormat == 1)) {
    const int clockW = renderer.getTextWidth(SMALL_FONT_ID, clockBuf);
    cursorRight -= (clockW + 14);
    renderer.drawText(SMALL_FONT_ID, cursorRight, smallY, clockBuf, true);
  }
}

void drawWindowFrame(const GfxRenderer& renderer, const Rect rect, const char* title, const bool selectedTitle,
                     const bool showControls, const bool drawShadow) {
  if (rect.width <= 0 || rect.height <= 0) return;

  // Hard offset black drop shadow (Classic Mac System 1-6).
  if (drawShadow) {
    renderer.fillRect(rect.x + kWindowShadow, rect.y + rect.height, rect.width, kWindowShadow, true);
    renderer.fillRect(rect.x + rect.width, rect.y + kWindowShadow, kWindowShadow, rect.height, true);
  }

  // White interior + 2px black border.
  renderer.fillRect(rect.x, rect.y, rect.width, rect.height, false);
  renderer.drawRect(rect.x, rect.y, rect.width, rect.height, kWindowBorder, true);

  if (!title) return;

  // Title bar area: [rect.y + 2 .. rect.y + kWindowTitleHeight]
  const int titleBottomY = rect.y + kWindowTitleHeight;
  renderer.fillRect(rect.x, titleBottomY, rect.width, kWindowBorder, true);

  // Classic Macintosh 6-stripe horizontal pinstripes across the title bar.
  const int stripeLeft = rect.x + 8;
  const int stripeRight = rect.x + rect.width - 8;
  const int stripeW = stripeRight - stripeLeft;
  if (stripeW > 0) {
    const int firstStripeY = rect.y + 7;
    for (int i = 0; i < 6; ++i) {
      renderer.fillRect(stripeLeft, firstStripeY + i * 4, stripeW, 2, true);
    }
  }

  // Left Close Box (square) and Right Zoom Box (square with inner top-left corner).
  constexpr int boxSize = 18;
  const int boxY = rect.y + (kWindowTitleHeight - boxSize) / 2 + 1;
  if (showControls) {
    const int closeX = rect.x + 12;
    renderer.fillRect(closeX - 3, rect.y + 4, boxSize + 6, kWindowTitleHeight - 6, false);
    renderer.drawRect(closeX, boxY, boxSize, boxSize, 2, true);

    const int zoomX = rect.x + rect.width - 12 - boxSize;
    renderer.fillRect(zoomX - 3, rect.y + 4, boxSize + 6, kWindowTitleHeight - 6, false);
    renderer.drawRect(zoomX, boxY, boxSize, boxSize, 2, true);
    // Inner top-left zoom corner box.
    renderer.fillRect(zoomX + 2, boxY + 9, 9, 2, true);
    renderer.fillRect(zoomX + 9, boxY + 2, 2, 9, true);
  }

  // Centered title text with white cutout (or inverted solid black highlight when selected).
  const int maxTitleW = rect.width - (showControls ? 88 : 32);
  const std::string displayTitle =
      renderer.truncatedText(UI_10_FONT_ID, title, std::max(40, maxTitleW), EpdFontFamily::BOLD);
  const int textW = renderer.getTextWidth(UI_10_FONT_ID, displayTitle.c_str(), EpdFontFamily::BOLD);
  const int textH = renderer.getLineHeight(UI_10_FONT_ID);
  const int pillPadX = 10;
  const int pillW = textW + pillPadX * 2;
  const int pillX = rect.x + (rect.width - pillW) / 2;
  const int pillY = rect.y + 4;
  const int pillH = kWindowTitleHeight - 6;

  renderer.fillRect(pillX, pillY, pillW, pillH, selectedTitle);
  const int textX = rect.x + (rect.width - textW) / 2;
  const int textY = rect.y + (kWindowTitleHeight - textH) / 2 + 2;
  renderer.drawText(UI_10_FONT_ID, textX, textY, displayTitle.c_str(), !selectedTitle, EpdFontFamily::BOLD);
}

void drawProgressMeter(const GfxRenderer& renderer, const Rect rect, const int percent) {
  if (rect.width <= 6 || rect.height <= 6) return;
  renderer.fillRect(rect.x, rect.y, rect.width, rect.height, false);
  renderer.drawRect(rect.x, rect.y, rect.width, rect.height, 2, true);
  const int innerW = rect.width - 8;
  const int innerH = rect.height - 8;
  const int clamped = std::clamp(percent, 0, 100);
  const int fillW = (innerW * clamped + 50) / 100;
  if (fillW > 0 && innerH > 0) {
    renderer.fillRect(rect.x + 4, rect.y + 4, fillW, innerH, true);
  }
}

Rect drawPanelWindowBackdrop(const GfxRenderer& renderer, const char* title, const char* menuBarTitle) {
  const int screenW = renderer.getScreenWidth();
  const int screenH = renderer.getScreenHeight();

  drawMenuBar(renderer, menuBarTitle);
  fillStipple(renderer, Rect{0, kMenuBarHeight, screenW, screenH - kMenuBarHeight});

  const Rect winRect{kDeskInsetX, kMenuBarHeight + kDeskInsetTop, screenW - kDeskInsetX * 2 - kWindowShadow,
                     screenH - kMenuBarHeight - kDeskInsetTop - kDeskInsetBottom};
  drawWindowFrame(renderer, winRect, title ? title : "InkDesk", false, true, true);

  return Rect{winRect.x + kWindowBorder, winRect.y + kWindowTitleHeight + kWindowBorder,
              winRect.width - kWindowBorder * 2, winRect.height - kWindowTitleHeight - kWindowBorder * 2};
}

void drawModalFrame(const GfxRenderer& renderer, const Rect dialogRect, const char* title, const bool dimBackground) {
  if (dimBackground) {
    // Classic Mac stippled backdrop veil without wiping pixels underneath completely,
    // or crisp light stipple over screen.
    const int screenW = renderer.getScreenWidth();
    const int screenH = renderer.getScreenHeight();
    for (int y = 0; y < screenH; y += 2) {
      const int xStart = (y & 2);
      for (int x = xStart; x < screenW; x += 4) {
        renderer.drawPixel(x, y, true);
      }
    }
  }

  // Outer double-border Classic Mac dialog ring: 2px black + 3px white + 2px black + hard drop shadow.
  const Rect outer{dialogRect.x - 5, dialogRect.y - 5, dialogRect.width + 10, dialogRect.height + 10};
  renderer.fillRect(outer.x + 5, outer.y + outer.height, outer.width, 5, true);
  renderer.fillRect(outer.x + outer.width, outer.y + 5, 5, outer.height, true);
  renderer.fillRect(outer.x, outer.y, outer.width, outer.height, false);
  renderer.drawRect(outer.x, outer.y, outer.width, outer.height, 2, true);

  drawWindowFrame(renderer, dialogRect, title, false, false, false);
}

const uint8_t* fallbackCoverFor(const char* key) {
  uint32_t h = 2166136261u;
  if (key) {
    for (const unsigned char* p = reinterpret_cast<const unsigned char*>(key); *p; ++p) {
      h ^= *p;
      h *= 16777619u;
    }
  }
  return inkdesk_art::kCoverArts[h % inkdesk_art::kCoverArtCount];
}

}  // namespace inkdesk
