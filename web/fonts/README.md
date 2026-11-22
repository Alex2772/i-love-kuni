Fallback fonts of the web build: the browser gives no system fonts, and the bubble font has no «», ■, ♥, →, №, ₽ or
emoji. CMakeLists.txt preloads this directory to /usr/share/fonts, where AUI looks for fallback fonts on emscripten
(tried in the file name order). On desktop the system fonts are used instead.

Noto Sans, Noto Sans Symbols, Noto Sans Symbols 2, Noto Emoji (monochrome) — © Google, SIL Open Font License 1.1
(OFL.txt).
