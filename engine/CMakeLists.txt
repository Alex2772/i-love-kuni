# Visual novel engine. Story-agnostic: the game passes its entry scene via kn::GameConfig.
aui_module(kn_engine)

aui_link(kn_engine PUBLIC aui::core aui::views aui::json aui::image aui::audio)
# kn/Resources.cpp inflates the entries of the packs (AUI imports zlib-ng, its compat API)
aui_link(kn_engine PRIVATE ZLIB::ZLIB)

if (CMAKE_BUILD_TYPE STREQUAL "Debug")
    # remote debugging for aui-remote; never ship aui::dev_extras
    aui_link(kn_engine PUBLIC aui::dev_extras)
endif ()

if (CMAKE_BUILD_TYPE STREQUAL "Debug" AND NOT MSVC)
    # the race's sound is made sample by sample on the audio thread: unoptimised it costs several times what it does
    # in a release, and a debug build has to be playable
    set_source_files_properties(src/kn/ui/RaceSound.cpp PROPERTIES COMPILE_OPTIONS "-O2")
endif ()

if (KN_SOURCE_DATA_DIR)
    target_compile_definitions(kn_engine PRIVATE KN_SOURCE_DATA_DIR="${KN_SOURCE_DATA_DIR}")
endif ()

aui_enable_tests(kn_engine)
