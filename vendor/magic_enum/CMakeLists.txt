# magic_enum 0.9.5 (https://github.com/Neargye/magic_enum, MIT, LICENSE next to the header): names of enum values at
# compile time, single header: #include <magic_enum.hpp>
add_library(magic_enum INTERFACE)
add_library(magic_enum::magic_enum ALIAS magic_enum)
target_include_directories(magic_enum SYSTEM INTERFACE ${CMAKE_CURRENT_SOURCE_DIR})
