# A pack of the game's files (kn/Resources.h): the files of SRC that LIST names (one path relative to SRC per line,
# CMakeLists.txt makes it without the author's work files, cmake/PackSkip.cmake), by those paths, into the ZIP OUT.
#   cmake -DSRC=<folder> -DOUT=<file.zip> -DLIST=<file> -P Pack.cmake   (run in SRC)

file(STRINGS "${LIST}" _files)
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
