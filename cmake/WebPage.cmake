# The page of the web build: web/index.html.in into bin/index.html, after the packs are made (CMakeLists.txt). It
# gets the packs of data/ with their sizes (KN_WEB_PACKS: 'data-img_ch1': 13250852, ...): the loading screen's bar
# counts the whole download from the start, not pack by pack as the server answers (web/pre.js).
#   cmake -DIN=<index.html.in> -DOUT=<index.html> -DBIN=<bin> -DPACKS=<a,b,...> -DPROJECT_NAME=... -DKN_WEB_BUILD_ID=...
#         -P WebPage.cmake

string(REPLACE "," ";" _packs "${PACKS}")
set(KN_WEB_PACKS "")
foreach (_p ${_packs})
    file(SIZE "${BIN}/${_p}.zip" _size)
    string(APPEND KN_WEB_PACKS "'${_p}': ${_size}, ")
endforeach ()
# rewritten only if it differs
configure_file("${IN}" "${OUT}" @ONLY)
