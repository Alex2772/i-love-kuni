# A pack of the game's files (kn/Resources.h): every file of SRC, by its path in SRC, into the ZIP OUT.
#   cmake -DSRC=<folder> -DOUT=<file.zip> -P Pack.cmake   (run in SRC)
# The author's work files are left out (cmake/PackSkip.cmake).

include(${CMAKE_CURRENT_LIST_DIR}/PackSkip.cmake)
file(GLOB_RECURSE _files RELATIVE "${SRC}" "${SRC}/*")
list(FILTER _files EXCLUDE REGEX "${KN_PACK_SKIP}")
list(SORT _files)
# Files the same as last time (paths and contents, OUT.files): the archive stays as it is, its date too: the web build
# asks for it with If-Modified-Since, a new date is a download of the whole pack by every player. The archive itself
# can't be compared: libarchive puts the files' atime into the entries.
set(_list "")
foreach (_f ${_files})
    file(MD5 "${SRC}/${_f}" _hash)
    string(APPEND _list "${_hash} ${_f}\n")
endforeach ()
if (EXISTS "${OUT}" AND EXISTS "${OUT}.files")
    file(READ "${OUT}.files" _old)
    if (_old STREQUAL _list)
        return()
    endif ()
endif ()

# stored, not deflated: webp, ogg and otf do not shrink, and an entry is then its file as is: the web build hands a
# slice of the archive to the browser's image decoder (web/pre.js)
file(REMOVE "${OUT}.tmp")
file(ARCHIVE_CREATE OUTPUT "${OUT}.tmp" PATHS ${_files} FORMAT zip COMPRESSION None MTIME "2000-01-01")
file(RENAME "${OUT}.tmp" "${OUT}")
file(WRITE "${OUT}.files" "${_list}")
