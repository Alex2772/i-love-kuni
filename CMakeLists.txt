# Standard routine
cmake_minimum_required(VERSION 3.16)

# no VERSION: AUI puts CMAKE_PROJECT_VERSION into the compile flags of every module. The game's version (git tags) is
# only <Version.h>, generated at build time below (cmake/GitVersion.cmake)
project(i_love_kuni)

option(BUILD_SHARED_LIBS "Build shared libs" OFF)
option(AUIB_FORCE_PRECOMPILED "AUI.Boot: force precompiled dependencies" OFF)
option(AUIB_NO_PRECOMPILED "AUI.Boot: disable precompiled dependencies" OFF)

set(AUI_VERSION 59b40ed4a92357abe8a88b0a10727bd33c75d879)

# Use AUI.Boot
include(aui.boot.cmake)

# import AUI (curl is required by dev_extras)
auib_import(aui https://github.com/aui-framework/aui
        COMPONENTS core views json image audio curl crypt network dev_extras
        VERSION ${AUI_VERSION})

# Art, music and fonts are plain files in data/ (big, edited often: not embedded as assets).
# Dev builds read them straight from the source tree.
set(KN_SOURCE_DATA_DIR "${CMAKE_CURRENT_SOURCE_DIR}/data")

# engine/ — the visual novel engine (window, GameView, Director, saves) and its tests
add_subdirectory(engine)
# story/ — the game itself: scenes as C++20 coroutines, event types, images, sandboxes
add_subdirectory(story)

# AUI is built as a subproject (AUI.Boot), and every AUI module's aui_enable_tests() appends its own tests to the one
# `Tests` target: ~1050 framework tests (sockets, TLS, curl, threads...), a third of the suite's time and most of its
# size. Only the game's tests stay. AUI_NO_TESTS does not help: it predates aui_enable_tests appending to `Tests`.
# AUI's generated main() goes too: story/tests/TestMain.cpp has one that spreads the suite over processes.
if (TARGET Tests)
    get_target_property(_kn_tests_srcs Tests SOURCES)
    list(FILTER _kn_tests_srcs EXCLUDE REGEX "/aui\\.[^/]+/tests/")
    list(FILTER _kn_tests_srcs EXCLUDE REGEX "/test_main_Tests\\.cpp$")
    set_property(TARGET Tests PROPERTY SOURCES ${_kn_tests_srcs})
endif()

aui_executable(${PROJECT_NAME})
aui_link(${PROJECT_NAME} PRIVATE kn_story kn_engine)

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

# The game's files as packs next to the executable or the web page (kn/Resources.h, cmake/Pack.cmake): bin/data.zip of
# data/ and bin/extras.zip of extras/, if there is one (not in the repository: the art that goes to itch.io only). A
# native Debug build reads the folders themselves and builds the packs on request only (`cmake --build build -t kn_packs`).
block()
    set(_kn_packs)
    set(_kn_stamps)
    foreach (_kn_pack data extras)
        set(_kn_src ${CMAKE_CURRENT_SOURCE_DIR}/${_kn_pack})
        if (NOT IS_DIRECTORY ${_kn_src})
            continue()
        endif ()
        # the same files as the pack takes (cmake/PackSkip.cmake): a Krita autosave appearing must not rebuild it
        include(${CMAKE_CURRENT_SOURCE_DIR}/cmake/PackSkip.cmake)
        file(GLOB_RECURSE _kn_files CONFIGURE_DEPENDS RELATIVE ${_kn_src} ${_kn_src}/*)
        list(FILTER _kn_files EXCLUDE REGEX "${KN_PACK_SKIP}")
        list(TRANSFORM _kn_files PREPEND ${_kn_src}/)
        set(_kn_zip ${CMAKE_BINARY_DIR}/bin/${_kn_pack}.zip)
        # the stamp is the output: Pack.cmake leaves an unchanged archive as it was, its date too (web/pre.js asks for
        # it with If-Modified-Since: a new date is a download of the whole pack by every player)
        set(_kn_stamp ${CMAKE_BINARY_DIR}/${_kn_pack}.zip.stamp)
        add_custom_command(OUTPUT ${_kn_stamp}
                BYPRODUCTS ${_kn_zip}
                COMMAND ${CMAKE_COMMAND} -DSRC=${_kn_src} -DOUT=${_kn_zip} -P ${CMAKE_CURRENT_SOURCE_DIR}/cmake/Pack.cmake
                COMMAND ${CMAKE_COMMAND} -E touch ${_kn_stamp}
                WORKING_DIRECTORY ${_kn_src}
                DEPENDS ${_kn_files} ${CMAKE_CURRENT_SOURCE_DIR}/cmake/Pack.cmake ${CMAKE_CURRENT_SOURCE_DIR}/cmake/PackSkip.cmake
                COMMENT "Pack ${_kn_pack}.zip"
                VERBATIM)
        list(APPEND _kn_packs ${_kn_zip})
        list(APPEND _kn_stamps ${_kn_stamp})
    endforeach ()
    if (CMAKE_BUILD_TYPE STREQUAL "Debug" AND NOT AUI_PLATFORM_EMSCRIPTEN)
        add_custom_target(kn_packs DEPENDS ${_kn_stamps})
    else ()
        add_custom_target(kn_packs ALL DEPENDS ${_kn_stamps})
        add_dependencies(${PROJECT_NAME} kn_packs)
        if (NOT AUI_PLATFORM_EMSCRIPTEN)
            install(FILES ${_kn_packs} DESTINATION ".")   # next to the executable (aui_app installs it to ".")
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
    # Web build (see docs/WEB.md): bin/index.html + i_love_kuni.{js,wasm,data} + the packs (data.zip, extras.zip), which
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
    configure_file(${_kn_web}/index.html.in ${CMAKE_BINARY_DIR}/bin/index.html @ONLY)
    configure_file(${CMAKE_CURRENT_SOURCE_DIR}/assets/img/icon.svg ${CMAKE_BINARY_DIR}/bin/icon.svg COPYONLY)
    # the Now Playing card and the home screen icon: a square crop of data/img/ui/kuni_cover.webp
    configure_file(${_kn_web}/cover.jpg ${CMAKE_BINARY_DIR}/bin/cover.jpg COPYONLY)
endif ()
