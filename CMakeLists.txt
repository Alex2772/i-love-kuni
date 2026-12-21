# Standard routine
cmake_minimum_required(VERSION 3.16)

# no VERSION: AUI puts CMAKE_PROJECT_VERSION into the compile flags of every module. The game's version (git tags) is
# only <Version.h>, generated at build time below (cmake/GitVersion.cmake)
project(i_love_kuni)

option(BUILD_SHARED_LIBS "Build shared libs" OFF)
option(AUIB_FORCE_PRECOMPILED "AUI.Boot: force precompiled dependencies" OFF)
option(AUIB_NO_PRECOMPILED "AUI.Boot: disable precompiled dependencies" OFF)

set(AUI_VERSION 153642ec888e16f7654ba19c9dce2daaaa17aff2)

# Use AUI.Boot
include(aui.boot.cmake)

# import AUI (curl is required by dev_extras)
#
# Third-party C code (libwebp of AUI.Image first of all) is built with optimization in a Debug build too: nothing in it
# is stepped through, and at -O0 the webp decoder takes 2-4 times longer per picture (54-140 ms instead of 20-35),
# a pause before every page that is not prefetched yet (kn/ui/GameView.cpp, showPage). AUI.Boot forwards CMAKE_C_FLAGS
# to the configure of every dependency it builds, and the aui subproject inherits the variable for its own C files. The
# game's code is C++: CMAKE_CXX_FLAGS is not touched. A dependency's build specifier does not include the flags, so a
# prefix built before this line is reused as it is (~/.aui/prefix/webp/<hash>, "Debug" in its BUILD_SPECIFIER): move
# such a prefix away to have the dependency built again.
set(_kn_c_flags "${CMAKE_C_FLAGS}")
if (CMAKE_BUILD_TYPE STREQUAL "Debug")
    set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -O2")
endif ()
auib_import(aui https://github.com/aui-framework/aui
        COMPONENTS core views json image audio curl crypt network dev_extras
        VERSION ${AUI_VERSION})
set(CMAKE_C_FLAGS "${_kn_c_flags}")
unset(_kn_c_flags)

# Art, music and fonts are plain files in data/ (big, edited often: not embedded as assets).
# Dev builds read them straight from the source tree.
set(KN_SOURCE_DATA_DIR "${CMAKE_CURRENT_SOURCE_DIR}/data")

# vendor/ — third-party code kept in the repository (magic_enum, obfuscate)
add_subdirectory(vendor)
# engine/ — the visual novel engine (window, GameView, Director, saves) and its tests
add_subdirectory(engine)
# story/ — the game itself: scenes as C++20 coroutines, event types, images, sandboxes
add_subdirectory(story)

# AUI is built as a subproject (AUI.Boot), and every AUI module's aui_enable_tests() appends its own tests to the one
# `Tests` target: ~1050 framework tests (sockets, TLS, curl, threads...), a third of the suite's time and most of its
# size. Only the game's tests stay. AUI_NO_TESTS does not help: it predates aui_enable_tests appending to `Tests`.
# AUI's generated main() goes too: story/tests/infra/TestMain.cpp has one that spreads the suite over processes.
if (TARGET Tests)
    get_target_property(_kn_tests_srcs Tests SOURCES)
    list(FILTER _kn_tests_srcs EXCLUDE REGEX "/aui\\.[^/]+/tests/")
    list(FILTER _kn_tests_srcs EXCLUDE REGEX "/test_main_Tests\\.cpp$")
    set_property(TARGET Tests PROPERTY SOURCES ${_kn_tests_srcs})
endif()

aui_executable(${PROJECT_NAME})
aui_link(${PROJECT_NAME} PRIVATE kn_story kn_engine)

# Hot code reload (Debug, Linux): the game watches the object files of the story, and a scene's .o rebuilt (CLion:
# Ctrl+F9, or `cmake --build build -t i_love_kuni`) is linked into the running game, which replays the page it is on
# (src/main.cpp, AHotCodeReload::patchEnd). Not aui_enable_hotswap(kn_story): that would watch from bin/Tests as well.
if (CMAKE_BUILD_TYPE STREQUAL "Debug" AND AUI_PLATFORM_LINUX)
    file(GENERATE OUTPUT ${CMAKE_CURRENT_BINARY_DIR}/generated/HotReload.cpp
         CONTENT "#include <AUI/Remote/AHotCodeReload.h>\n#include \"kn/edit/SourceEdit.h\"\nstatic const bool kn_hot_reload = [] {\n    constexpr auto objects = \"$<FILTER:$<TARGET_OBJECTS:kn_story>,INCLUDE,\\.o$>\";\n    AHotCodeReload::inst().addFiles(objects);\n    kn::edit::SourceGuard::registerObjects(\"$<TARGET_PROPERTY:kn_story,SOURCE_DIR>\", objects);   // --edit: a source is as new as its object file\n    kn::edit::registerStoryBuild({ .cmake = \"${CMAKE_COMMAND}\", .buildDir = \"${CMAKE_BINARY_DIR}\", .target = \"kn_story\" });   // --edit: F9\n    return true;\n}();\n")
    target_sources(${PROJECT_NAME} PRIVATE ${CMAKE_CURRENT_BINARY_DIR}/generated/HotReload.cpp)
    target_compile_definitions(${PROJECT_NAME} PRIVATE KN_HOT_RELOAD=1)
endif ()

# <Version.h> and BuildTime.cpp: regenerated on every build, since a commit doesn't reconfigure; each is rewritten only
# when it changed (the version: a commit; the build time: a minute), so a repeated build recompiles nothing
set(_kn_generated ${CMAKE_CURRENT_BINARY_DIR}/generated)
set(_kn_version_cmd ${CMAKE_COMMAND} -DKN_SOURCE_DIR=${CMAKE_CURRENT_SOURCE_DIR} -DKN_OUTPUT=${_kn_generated}
                    -P ${CMAKE_CURRENT_SOURCE_DIR}/cmake/GitVersion.cmake)
execute_process(COMMAND ${_kn_version_cmd})   # exists right after configure, for the IDE
add_custom_target(kn_version COMMAND ${_kn_version_cmd}
                  BYPRODUCTS ${_kn_generated}/Version.h ${_kn_generated}/BuildTime.cpp VERBATIM)
add_dependencies(${PROJECT_NAME} kn_version)
target_sources(${PROJECT_NAME} PRIVATE ${_kn_generated}/BuildTime.cpp)
target_include_directories(${PROJECT_NAME} PRIVATE ${_kn_generated})

# Compile assets
aui_compile_assets(${PROJECT_NAME})

# The game's files as packs next to the executable or the web page (kn/Resources.h, cmake/Pack.cmake): data/ cut into
# bin/data-<group>.zip (_kn_data_group: an update downloads the changed packs only, not all 200 MB) and bin/extras.zip
# of extras/, if there is one (not in the repository: the art that goes to itch.io only). bin/packs.txt names them all
# (deploy.sh), the web page gets their sizes (cmake/WebPage.cmake). A native Debug build reads the folders themselves
# and builds the packs on request only (`cmake --build build -t kn_packs`).
set(KN_DATA_PACKS "")
set(KN_PACK_STAMPS "")
block(PROPAGATE KN_DATA_PACKS KN_PACK_STAMPS)
    include(${CMAKE_CURRENT_SOURCE_DIR}/cmake/PackSkip.cmake)
    # The pack of a file of data/ (REL, relative to it): a folder of img/ each (img_ch1: a chapter's art changes
    # together), a track of music/ each (music_menu), the rest by its top folder (sound, fonts, lang)
    function(_kn_data_group REL OUT)
        string(REPLACE "/" ";" _parts "${REL}")
        list(LENGTH _parts _n)
        list(GET _parts 0 _group)
        if (_n EQUAL 1)
            set(_group "root")
        elseif (_group STREQUAL "img" AND _n GREATER 2)
            list(GET _parts 1 _sub)
            string(APPEND _group "_${_sub}")
        elseif (_group STREQUAL "music")
            get_filename_component(_stem "${REL}" NAME_WE)
            string(APPEND _group "_${_stem}")
        endif ()
        string(MAKE_C_IDENTIFIER "${_group}" _group)
        set(${OUT} "${_group}" PARENT_SCOPE)
    endfunction()

    set(_kn_zips)
    foreach (_kn_dir data extras)
        set(_kn_src ${CMAKE_CURRENT_SOURCE_DIR}/${_kn_dir})
        if (NOT IS_DIRECTORY ${_kn_src})
            continue()
        endif ()
        # without the author's work files (cmake/PackSkip.cmake): a Krita autosave appearing must not rebuild a pack
        file(GLOB_RECURSE _kn_rel CONFIGURE_DEPENDS RELATIVE ${_kn_src} ${_kn_src}/*)
        list(FILTER _kn_rel EXCLUDE REGEX "${KN_PACK_SKIP}")
        list(SORT _kn_rel)
        set(_kn_names)
        foreach (_kn_f ${_kn_rel})
            set(_kn_name extras)
            if (_kn_dir STREQUAL "data")
                _kn_data_group("${_kn_f}" _kn_g)
                set(_kn_name data-${_kn_g})
            endif ()
            list(APPEND _kn_names ${_kn_name})
            list(APPEND _kn_files_${_kn_name} ${_kn_f})
        endforeach ()
        list(REMOVE_DUPLICATES _kn_names)
        foreach (_kn_name ${_kn_names})
            # the pack's paths, rewritten only when they change (a dependency of the pack)
            set(_kn_list ${CMAKE_BINARY_DIR}/packs/${_kn_name}.txt)
            list(JOIN _kn_files_${_kn_name} "\n" _kn_text)
            file(CONFIGURE OUTPUT ${_kn_list} CONTENT "${_kn_text}\n" @ONLY)
            set(_kn_deps ${_kn_files_${_kn_name}})
            list(TRANSFORM _kn_deps PREPEND ${_kn_src}/)
            set(_kn_zip ${CMAKE_BINARY_DIR}/bin/${_kn_name}.zip)
            # the stamp is the output: Pack.cmake leaves an unchanged archive as it was, its date too (web/pre.js asks
            # for it with If-Modified-Since: a new date is a download of the whole pack by every player)
            set(_kn_stamp ${CMAKE_BINARY_DIR}/${_kn_name}.zip.stamp)
            add_custom_command(OUTPUT ${_kn_stamp}
                    BYPRODUCTS ${_kn_zip}
                    COMMAND ${CMAKE_COMMAND} -DSRC=${_kn_src} -DOUT=${_kn_zip} -DLIST=${_kn_list}
                            -P ${CMAKE_CURRENT_SOURCE_DIR}/cmake/Pack.cmake
                    COMMAND ${CMAKE_COMMAND} -E touch ${_kn_stamp}
                    WORKING_DIRECTORY ${_kn_src}
                    DEPENDS ${_kn_deps} ${_kn_list} ${CMAKE_CURRENT_SOURCE_DIR}/cmake/Pack.cmake
                    COMMENT "Pack ${_kn_name}.zip"
                    VERBATIM)
            list(APPEND _kn_zips ${_kn_zip})
            list(APPEND KN_PACK_STAMPS ${_kn_stamp})
            if (_kn_dir STREQUAL "data")
                list(APPEND KN_DATA_PACKS ${_kn_name})
            endif ()
        endforeach ()
    endforeach ()
    set(_kn_text ${_kn_zips})
    list(TRANSFORM _kn_text REPLACE ".*/" "")
    list(JOIN _kn_text "\n" _kn_text)
    file(CONFIGURE OUTPUT ${CMAKE_BINARY_DIR}/bin/packs.txt CONTENT "${_kn_text}\n" @ONLY)
    if (CMAKE_BUILD_TYPE STREQUAL "Debug" AND NOT AUI_PLATFORM_EMSCRIPTEN)
        add_custom_target(kn_packs DEPENDS ${KN_PACK_STAMPS})
    else ()
        add_custom_target(kn_packs ALL DEPENDS ${KN_PACK_STAMPS})
        add_dependencies(${PROJECT_NAME} kn_packs)
        if (NOT AUI_PLATFORM_EMSCRIPTEN)
            install(FILES ${_kn_zips} DESTINATION ".")   # next to the executable (aui_app installs it to ".")
        endif ()
    endif ()
endblock()

# Setup icon, display name, etc
aui_app(TARGET ${PROJECT_NAME}
        NAME "I love Kuni"
        VENDOR "Alex2772"
        ID "com.alex2772.ilovekuni"
        ICON "assets/img/icon.svg"
)

if (AUI_PLATFORM_EMSCRIPTEN)
    # Web build (see docs/WEB.md): bin/index.html + i_love_kuni.{js,wasm,data} + the packs (data-*.zip, extras.zip), which
    # the page keeps in the browser's Cache Storage (web/pre.js); saves go to IndexedDB (web/pre.js too).
    set(_kn_web ${CMAKE_CURRENT_SOURCE_DIR}/web)
    # AUI's sockets and UI-test helpers don't compile under emscripten (no <sys/time.h> timeval, no gtest) and the game
    # links neither, nor the modules built on the sockets: keep them out of `cmake --build build-web`
    foreach (_kn_aui_target aui.network aui.uitests aui.curl aui.updater aui.dev_extras)
        if (TARGET ${_kn_aui_target})
            set_target_properties(${_kn_aui_target} PROPERTIES EXCLUDE_FROM_ALL TRUE)
        endif ()
    endforeach ()
    target_link_options(${PROJECT_NAME} PRIVATE
            # the fallback fonts (Noto: «», ■, ♥, emoji); the game's own files are in the packs
            "--preload-file=${_kn_web}/fonts@/usr/share/fonts"
            "--use-preload-cache"
            "--pre-js=${_kn_web}/pre.js"
            # bin/i_love_kuni.js.symbols: wasm-function[N] of a browser's stack trace -> its name (not deployed)
            "--emit-symbol-map"
            -sINITIAL_MEMORY=256MB
    )
    set_property(TARGET ${PROJECT_NAME} APPEND PROPERTY LINK_DEPENDS ${_kn_web}/pre.js)
    # index.html asks for i_love_kuni.{js,wasm,data}?v=<this stamp>: the browser's HTTP cache can't mix files of two
    # deploys (a stale .data under a fresh .js got into EM_PRELOAD_CACHE under the new UUID and stayed there). Every
    # configure (deploy.sh runs one) gives a new stamp.
    string(TIMESTAMP KN_WEB_BUILD_ID "%Y%m%d%H%M%S" UTC)
    # after the packs: it has their sizes (cmake/WebPage.cmake)
    list(JOIN KN_DATA_PACKS "," _kn_web_packs)
    add_custom_command(OUTPUT ${CMAKE_BINARY_DIR}/web_page.stamp
            BYPRODUCTS ${CMAKE_BINARY_DIR}/bin/index.html
            COMMAND ${CMAKE_COMMAND} -DIN=${_kn_web}/index.html.in -DOUT=${CMAKE_BINARY_DIR}/bin/index.html
                    -DBIN=${CMAKE_BINARY_DIR}/bin -DPACKS=${_kn_web_packs} -DPROJECT_NAME=${PROJECT_NAME}
                    -DKN_WEB_BUILD_ID=${KN_WEB_BUILD_ID} -P ${CMAKE_CURRENT_SOURCE_DIR}/cmake/WebPage.cmake
            COMMAND ${CMAKE_COMMAND} -E touch ${CMAKE_BINARY_DIR}/web_page.stamp
            DEPENDS ${KN_PACK_STAMPS} ${_kn_web}/index.html.in ${CMAKE_CURRENT_SOURCE_DIR}/cmake/WebPage.cmake
                    ${CMAKE_BINARY_DIR}/CMakeCache.txt
            COMMENT "Page index.html"
            VERBATIM)
    add_custom_target(kn_web_page ALL DEPENDS ${CMAKE_BINARY_DIR}/web_page.stamp)
    add_dependencies(${PROJECT_NAME} kn_web_page)
    configure_file(${CMAKE_CURRENT_SOURCE_DIR}/assets/img/icon.svg ${CMAKE_BINARY_DIR}/bin/icon.svg COPYONLY)
    # the Now Playing card and the home screen icon: a square crop of data/img/ui/kuni_cover.webp
    configure_file(${_kn_web}/cover.jpg ${CMAKE_BINARY_DIR}/bin/cover.jpg COPYONLY)
endif ()
