# app -- command-line executable luckytetherconnectsuite-cli
#
# The CMake target name is luckytetherconnectsuite, and the **output file name** is luckytetherconnectsuite-cli (the same as
# Contents/MacOS/luckytetherconnectsuite-cli in the App bundle and the link under /usr/local/bin).
add_executable(luckytetherconnectsuite main.cc)
set_target_properties(luckytetherconnectsuite PROPERTIES OUTPUT_NAME luckytetherconnectsuite-cli)

# tk_core links all the other modules PUBLICly.
target_link_libraries(luckytetherconnectsuite PRIVATE luckytetherconnectsuite_base tk_version tk_core)

install(TARGETS luckytetherconnectsuite RUNTIME DESTINATION bin)
