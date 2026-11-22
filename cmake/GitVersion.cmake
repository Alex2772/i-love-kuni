# The version of the game comes from git tags (`0.2.0` or `v0.2.0`), the nearest one reachable from HEAD:
#
#   on the tag             0.2.0
#   5 commits after it     0.2.1-dev.5+gabc1234        (semver: 0.2.0 < 0.2.1-dev.5 < 0.2.1-dev.6 < 0.2.1)
#   uncommitted changes    0.2.1-dev.5+gabc1234.dirty  (0.2.0+dirty on the tag itself)
#
# Not in project(VERSION): only the generated <Version.h> (one TU), so a commit recompiles nothing else. The build time
# is in BuildTime.cpp of its own: it changes every minute, and then only that small file recompiles.
#
#   cmake -DKN_SOURCE_DIR=... -DKN_OUTPUT=<dir> -P GitVersion.cmake
#                                               writes <dir>/Version.h and <dir>/BuildTime.cpp (each only when it
#                                               changed, so a build of the same commit within a minute recompiles nothing)
#   cmake -DKN_SOURCE_DIR=... -P GitVersion.cmake   prints the full version (CI: the release name)

function(kn_git_version prefix)
    if (NOT KN_SOURCE_DIR)
        set(KN_SOURCE_DIR ${CMAKE_CURRENT_SOURCE_DIR})
    endif ()
    execute_process(
            COMMAND git describe --tags --long --dirty
                    --match "[0-9]*.[0-9]*.[0-9]*" --match "v[0-9]*.[0-9]*.[0-9]*"
            WORKING_DIRECTORY ${KN_SOURCE_DIR}
            OUTPUT_VARIABLE _describe
            OUTPUT_STRIP_TRAILING_WHITESPACE
            ERROR_QUIET
            RESULT_VARIABLE _result)

    # 0.2.0-5-gabc1234[-dirty]
    if (NOT _result EQUAL 0 OR
        NOT _describe MATCHES "^v?([0-9]+)\\.([0-9]+)\\.([0-9]+)-([0-9]+)-g([0-9a-f]+)(-dirty)?$")
        # no tags (a shallow CI checkout, a source tarball): still a valid version, the lowest one
        message(WARNING "GitVersion: no version tag reachable from HEAD (git describe: '${_describe}'), using 0.0.0. "
                        "In CI, check out with fetch-depth: 0.")
        set(${prefix}_FULL "0.0.0+unknown" PARENT_SCOPE)
        return()
    endif ()
    set(_major ${CMAKE_MATCH_1})
    set(_minor ${CMAKE_MATCH_2})
    set(_patch ${CMAKE_MATCH_3})
    set(_count ${CMAKE_MATCH_4})
    set(_hash ${CMAKE_MATCH_5})
    set(_dirty ${CMAKE_MATCH_6})

    if (_count EQUAL 0)
        set(_full "${_major}.${_minor}.${_patch}")
        if (_dirty)
            string(APPEND _full "+dirty")
        endif ()
    else ()
        math(EXPR _next_patch "${_patch} + 1")
        set(_full "${_major}.${_minor}.${_next_patch}-dev.${_count}+g${_hash}")
        if (_dirty)
            string(APPEND _full ".dirty")
        endif ()
    endif ()

    set(${prefix}_FULL ${_full} PARENT_SCOPE)
endfunction()

if (CMAKE_SCRIPT_MODE_FILE STREQUAL CMAKE_CURRENT_LIST_FILE)
    kn_git_version(KN_VERSION)
    if (NOT KN_OUTPUT)
        message("${KN_VERSION_FULL}")
        return()
    endif ()
    configure_file(${CMAKE_CURRENT_LIST_DIR}/Version.h.in ${KN_OUTPUT}/Version.h @ONLY)
    string(TIMESTAMP KN_BUILD_TIME "%Y-%m-%d %H:%M UTC" UTC)
    configure_file(${CMAKE_CURRENT_LIST_DIR}/BuildTime.cpp.in ${KN_OUTPUT}/BuildTime.cpp @ONLY)
endif ()
