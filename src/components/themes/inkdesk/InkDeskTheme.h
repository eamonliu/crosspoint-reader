#pragma once

#include "components/themes/BaseTheme.h"
#include "components/themes/inkdesk/InkDeskChrome.h"

namespace InkDeskMetrics {
constexpr ThemeMetrics values = {.batteryWidth = 26,
                                 .batteryHeight = 14,
                                 .topPadding = 0,
                                 .batteryBarHeight = inkdesk::kMenuBarHeight,
                                 .headerHeight = inkdesk::kPanelHeaderTotalHeight,
                                 .verticalSpacing = 6,
                                 .previewPadding = 12,
                                 .previewHeightPercent = 30,
                                 .contentSidePadding = 24,
                                 .listRowHeight = 46,
                                 .listWithSubtitleRowHeight = 64,
                                 .listRowGap = 0,
                                 .listRowRadius = 0,
                                 .listInset = 18,
                                 .listSidePadding = 14,
                                 .listSelectionStyle = 0,  // Classic Mac solid invert fill
                                 .listScrollWidth = 6,
                                 .listScrollSide = 0,
                                 .listTitleBold = false,
                                 .headerSidePadding = 18,
                                 .headerUnderlineSize = 2,
                                 .headerTitleAlign = 1,  // centered
                                 .headerBatterySide = 0,
                                 .headerClockCentered = false,
                                 .menuRowHeight = 48,
                                 .menuSpacing = 8,
                                 .tabSpacing = 8,
                                 .tabBarHeight = 46,
                                 .scrollBarWidth = 6,
                                 .scrollBarRightOffset = 4,
                                 .homeTopPadding = inkdesk::kMenuBarHeight,
                                 .homeCoverHeight = 148,
                                 .homeCoverTileHeight = 440,
                                 .homeRecentBooksCount = 1,
                                 .homeContinueReadingInMenu = false,
                                 .homeMenuTopOffset = 14,
                                 // Reserves the Classic Mac window bottom border + shadow + stippled margin
                                 // (drawButtonHints() stays hidden; this keeps lists inside the window frame).
                                 .buttonHintsHeight = inkdesk::kDeskInsetBottom + inkdesk::kWindowBorder + 4,
                                 .sideButtonHintsWidth = 0,
                                 .progressBarHeight = 16,
                                 .progressBarMarginTop = 2,
                                 .statusBarHorizontalMargin = 14,
                                 .statusBarVerticalMargin = 18,
                                 .keyboardKeyHeight = 52,
                                 .keyboardKeySpacing = 2,
                                 .keyboardCenteredText = true,
                                 .keyboardVerticalOffset = -10,
                                 .keyboardTextFieldWidthPercent = 82,
                                 .keyboardWidthPercent = 90,
                                 .popupTopOffsetRatio = 0.36f,
                                 .popupMarginX = 24,
                                 .popupMarginY = 18,
                                 .popupFrameThickness = 2,
                                 .popupCornerRadius = 0,
                                 .popupTextBold = true,
                                 .popupTextInverted = true,
                                 .popupTextBaselineOffsetY = -1,
                                 .popupProgressBarHeight = 14,
                                 .popupProgressDrawOutline = true,
                                 .popupProgressClampPercent = true,
                                 .popupProgressFillInverted = true,
                                 .popupProgressOutlineInverted = true,
                                 .optionPopupItemSpacing = 4,
                                 .optionPopupInnerPadding = 14,
                                 .optionPopupSelectionVPadding = 6,
                                 .optionPopupDialogSideMargin = 28,
                                 .textFieldHorizontalPadding = 8,
                                 .textFieldNormalThickness = 2,
                                 .textFieldCursorThickness = 3,
                                 .textFieldLineEndOffset = 0,
                                 .controlRadius = 0,
                                 .sheetRadius = 0,
                                 .capsuleRadius = 0};
}  // namespace InkDeskMetrics

// Retro Apple Macintosh System 1-6 UI theme ("InkDesk").
class InkDeskTheme final : public BaseTheme {
 public:
  void drawHeader(const GfxRenderer& renderer, Rect rect, const char* title, const char* subtitle = nullptr,
                  bool backButton = true) const override;
  void drawSubHeader(const GfxRenderer& renderer, Rect rect, const char* label,
                     const char* rightLabel = nullptr) const override;
  Rect drawPopup(const GfxRenderer& renderer, const char* message) const override;
  void fillPopupProgress(const GfxRenderer& renderer, const Rect& layout, int progress) const override;
  void drawButtonHints(GfxRenderer& renderer, const char* btn1, const char* btn2, const char* btn3,
                       const char* btn4) const override {}
  bool showsFileIcons() const override { return true; }
  bool isInkDesk() const override { return true; }
};
