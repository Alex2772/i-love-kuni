# Obfuscate (https://github.com/adamyaxley/Obfuscate, commit 5390a35, public domain / Unlicense, LICENSE next to the
# header): string literals XOR-ed at compile time, so `strings` on the binary does not show them (the server and the key
# of the play statistics, kn/StatsNet.cpp). Single header: #include <obfuscate.h>
add_library(obfuscate INTERFACE)
add_library(obfuscate::obfuscate ALIAS obfuscate)
target_include_directories(obfuscate SYSTEM INTERFACE ${CMAKE_CURRENT_SOURCE_DIR})
