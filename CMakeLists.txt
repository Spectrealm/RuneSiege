# Box2D 3.1.1 requires CMake 3.22 or newer and builds C as well as C++.
cmake_minimum_required(VERSION 3.22)
project(RuneSiege LANGUAGES CXX)

option(RUNE_PACKAGE "Prepare the Windows x64 release package" OFF)
if(RUNE_PACKAGE)
    if(NOT WIN32 OR NOT MSVC_CXX_ARCHITECTURE_ID STREQUAL "x64")
        message(FATAL_ERROR "Package Rune Siege with the Visual Studio x64 toolchain.")
    endif()
    # Compile in the C++ runtime so players can run the game without Visual Studio.
    set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
endif()

# Build SFML from the Git submodule. Use static libraries so SFML is linked
# into the executable. Audio is needed for rune effects. The game runs offline.
set(BUILD_SHARED_LIBS OFF CACHE BOOL "")
set(SFML_BUILD_AUDIO ON CACHE BOOL "Build the audio module required by Rune Siege" FORCE)
set(SFML_BUILD_NETWORK OFF CACHE BOOL "")
add_subdirectory(lib/SFML)
add_subdirectory(lib/box2d)

# The reusable practical engine owns the loop, scene changes and rendering.
add_library(rune_engine STATIC
    engine/game_system.cpp
    engine/game_system.hpp
    engine/renderer.cpp
    engine/renderer.hpp
    engine/scene.hpp
)
# The game also uses C++17 because it links to this engine target.
target_compile_features(rune_engine PUBLIC cxx_std_17)
target_link_libraries(rune_engine PUBLIC sfml-graphics)

# Compile the game implementations separately. List headers so Visual Studio shows them.
add_executable(RuneSiege
    main.cpp
    game/Game1.cpp game/Game1.hpp
    game/Board.cpp game/Board.hpp
    game/Card.cpp game/Card.hpp
    game/game_parameters.hpp
    effects/GameAudio.cpp effects/GameAudio.hpp
    effects/Fire.cpp effects/Fire.hpp
    settings/PlayerSettings.cpp settings/PlayerSettings.hpp
    views/Sprite.cpp views/Sprite.hpp
    views/BoardScene.cpp
    views/DraftScene.cpp
    views/GameDraw.cpp
    views/scenes.cpp views/scenes.hpp
)
target_include_directories(RuneSiege PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(RuneSiege PRIVATE rune_engine sfml-audio box2d::box2d)

# SFML 2.6 opens asset paths as narrow strings. Use UTF-8 paths for this process.
if(MSVC)
    target_sources(RuneSiege PRIVATE cmake/RuneSiege.manifest)
endif()

# Even with static SFML on Windows x64, its audio module needs the OpenAL DLL.
if(WIN32)
    set(rune_openal "${CMAKE_CURRENT_SOURCE_DIR}/lib/SFML/extlibs/bin/x64/openal32.dll")
    add_custom_command(TARGET RuneSiege POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "${rune_openal}"
                "$<TARGET_FILE_DIR:RuneSiege>/openal32.dll"
        VERBATIM
    )
endif()

# Make Rune Siege the startup target for Visual Studio generators.
set_property(DIRECTORY PROPERTY VS_STARTUP_PROJECT RuneSiege)

# Keep the team's media folders beside the executable. Skip large files that are already up to date.
file(GLOB rune_art CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/Art/*.png")
file(GLOB rune_sounds CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/Sound/*.wav")
add_custom_target(RuneSiegeAssets
    COMMAND ${CMAKE_COMMAND} -E make_directory
            "$<TARGET_FILE_DIR:RuneSiege>/Art" "$<TARGET_FILE_DIR:RuneSiege>/Sound"
    COMMAND ${CMAKE_COMMAND} -E copy_if_different ${rune_art} "$<TARGET_FILE_DIR:RuneSiege>/Art"
    COMMAND ${CMAKE_COMMAND} -E copy_if_different ${rune_sounds} "$<TARGET_FILE_DIR:RuneSiege>/Sound"
    VERBATIM
)
# Run the copy as part of building RuneSiege, including builds that only change art.
add_dependencies(RuneSiege RuneSiegeAssets)

if(RUNE_PACKAGE)
    include(cmake/Package.cmake)
endif()
