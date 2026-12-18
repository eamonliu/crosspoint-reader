# InkDesk Classic Macintosh UI Fonts

Authentic retro Apple Macintosh System 1-7 style TrueType fonts converted to 1-bit `EpdFontData` headers for the Waveshare ESP32-S3 ePaper 3.97 InkDesk UI:

- `ChicagoFLF.ttf` (Public Domain recreation of Susan Kare's Apple Chicago by Robin Casady):
  - `inkdesk_chicago_12.h` (11pt @ 150 DPI, `advanceY=29`) -> `UI_12_FONT_ID` (Menu bar, Window titles, Book titles, Dialog headings)
  - `inkdesk_chicago_10_bold.h` (9pt @ 150 DPI, `advanceY=24`) -> `UI_10_FONT_ID` bold
- `FindersKeepers.ttf` -> `GenevaNorm.ttf` (pixel-exact 2x Apple Geneva, normalized `unitsPerEm=600, lineGap=0`):
  - `inkdesk_geneva_10.h` (9pt @ 150 DPI, `advanceY=25`) -> `UI_10_FONT_ID` regular (List items, Finder desktop icon labels, menus)
- `monaco.ttf` -> `MonacoNorm.ttf` (pixel-exact 2x Apple Monaco, normalized `unitsPerEm=533`):
  - `inkdesk_monaco_8.h` (8pt @ 150 DPI, `advanceY=20`) -> `SMALL_FONT_ID` (Menu bar clock, battery %, progress %, file paths, subtitles)

All headers include `NotoSans-SemiBold.ttf` as fallback for extended Latin / symbols in book titles and filenames.
