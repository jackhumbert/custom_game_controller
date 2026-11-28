cmake_minimum_required(VERSION 3.24)

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/deps/cyberpunk_cmake")
list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/deps/red4ext.sdk/cmake")

include(ConfigureVersionFromGit)
configure_version_from_git()

project(custom_game_controller VERSION ${GIT_VERSION_MAJOR}.${GIT_VERSION_MINOR}.${GIT_VERSION_PATCH} LANGUAGES NONE)

include(CyberpunkMod)

configure_mod(
  NAME "Custom Game Controller"
  SLUG ${PROJECT_NAME}
  PREFIX CGC
  AUTHOR "Jack Humbert"
  URL "https://github.com/jackhumbert/custom_game_controller"
  LICENSE "Licensed under the MIT license. See the license.md in the root project for details."
)

set(LOAD_ARCHIVES_FROM_RED4EXT ON)
set(LOAD_REDSCRIPT_FROM_RED4EXT ON)

find_program(REDSCRIPT_CLI_EXE NAMES redscript-cli.exe PATHS "${MOD_TOOLS_DIR}" CACHE)
find_program(CYBERPUNK_2077_EXE NAMES Cyberpunk2077.exe PATHS "${CYBERPUNK_2077_GAME_DIR}/bin/x64" CACHE DOC "Cyberpunk2077.exe Executable File")

find_package(RedLib)
find_package(Detours)
find_package(Spdlog)
find_package(ArchiveXL)

configure_red4ext(src/red4ext)

target_link_libraries(${MOD_SLUG}.dll
  PUBLIC
    Detours
    spdlog
    ArchiveXL
    RedLib
    windowsapp # C++/WinRT (Windows.Gaming.Input)
)

# The archive (the joystick button and axis icons) is not in git: it is packed from src/wolvenkit/source at build time
# (tools/packaging/pack_archive.py) with a WolvenKit CLI, which needs nothing of the game's. It is written to
# src/wolvenkit/packed (gitignored). Packed when a CLI is given (WOLVENKIT_CLI), or with CGC_PACK_ARCHIVE (on in CI),
# for which the script downloads the CLI. Otherwise an archive already there is shipped; with none the build warns.
set(CGC_WOLVENKIT_CLI "$ENV{WOLVENKIT_CLI}" CACHE FILEPATH "WolvenKit.CLI.exe to pack the archive with")
option(CGC_PACK_ARCHIVE "Pack the archive at build time, downloading the WolvenKit CLI when none is given" ${CMAKE_CI_BUILD})
set(_ARCHIVE "${CMAKE_CURRENT_SOURCE_DIR}/src/wolvenkit/packed/archive/pc/mod/custom_game_controller.archive")
if(CGC_WOLVENKIT_CLI OR CGC_PACK_ARCHIVE)
  find_package(Python3 REQUIRED COMPONENTS Interpreter)
  file(GLOB_RECURSE _ARCHIVE_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/wolvenkit/source/archive/*")
  set(_PACK_ARGS --out "${_ARCHIVE}")
  if(CGC_WOLVENKIT_CLI)
    list(APPEND _PACK_ARGS --cli "${CGC_WOLVENKIT_CLI}")
  endif()
  add_custom_command(
    OUTPUT "${_ARCHIVE}"
    DEPENDS ${_ARCHIVE_SOURCES} "${CMAKE_CURRENT_SOURCE_DIR}/tools/packaging/pack_archive.py"
    COMMAND ${Python3_EXECUTABLE} "${CMAKE_CURRENT_SOURCE_DIR}/tools/packaging/pack_archive.py" ${_PACK_ARGS}
    COMMENT "Packing custom_game_controller.archive"
    VERBATIM)
  configure_archives("${_ARCHIVE}")
elseif(EXISTS "${_ARCHIVE}")
  message(STATUS "Archive: the one already in src/wolvenkit/packed (no WolvenKit CLI to repack it)")
  configure_archives("${_ARCHIVE}")
else()
  message(WARNING "No archive: set WOLVENKIT_CLI, or CGC_PACK_ARCHIVE=ON to download the CLI, to pack one")
endif()

# Unit tests for the parts of the plugin that need no game (tests/): ctest --test-dir build, or run
# build/custom_game_controller_tests.exe. They include only engine-free headers from src/red4ext.
option(CGC_TESTS "Build the unit tests" ON)
if(CGC_TESTS)
  enable_language(CXX)
  enable_testing()
  add_executable(custom_game_controller_tests
    tests/main.cpp
    tests/axis_tests.cpp
    tests/key_range_tests.cpp
  )
  target_include_directories(custom_game_controller_tests PRIVATE src/red4ext)
  target_compile_features(custom_game_controller_tests PRIVATE cxx_std_20)
  add_test(NAME custom_game_controller_tests COMMAND custom_game_controller_tests)
endif()

configure_redscript(src/redscript)

configure_folder_file(readme.md)
configure_folder_file(license.md)
configure_folder_file(third_party_notices.md)

configure_release(${MOD_SLUG}_${MOD_VERSION_STR}.zip)
configure_install()
