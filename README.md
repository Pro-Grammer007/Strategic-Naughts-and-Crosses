# Strategic Naughts and Crosses

Console-based Ultimate Tic Tac Toe for Windows (C++17).

## Layout

```
src/
  Board_TicTacToe.h/.cpp   9x9 grid, selection cursor, console drawing
  Game.cpp                 main(): input loop and turns
CMakeLists.txt             CMake build
Makefile                   GNU Make build
```

## Build

**Make** (MinGW-w64):

```
mingw32-make
mingw32-make run
mingw32-make clean
```

**CMake**:

```
cmake -S . -B build -G "MinGW Makefiles"
cmake --build build
build\game.exe
```

## Controls

Arrow keys move, Enter places a mark, R restarts, ESC quits.
