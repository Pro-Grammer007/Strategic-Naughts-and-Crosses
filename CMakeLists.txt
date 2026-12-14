cmake_minimum_required(VERSION 3.16)
project(UltimateTTT LANGUAGES CXX)

# The console code uses <windows.h> and <conio.h>.
if(NOT WIN32)
    message(FATAL_ERROR "UltimateTTT currently targets Windows only.")
endif()

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Single-config generators (Ninja, MinGW Makefiles): default to an optimised build.
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release)
endif()

add_executable(game
    src/Game.cpp
    src/Board_TicTacToe.cpp
)

target_include_directories(game PRIVATE src)

target_compile_options(game PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall -Wextra>
    $<$<CXX_COMPILER_ID:MSVC>:/W4>
)

# Later, when networking is added (Winsock):
# target_link_libraries(game PRIVATE ws2_32)
