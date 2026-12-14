// Board_TicTacToe.h
//
// Board for Ultimate Tic Tac Toe: a 9x9 grid made of nine 3x3 boxes.
// It owns the grid, the selection cursor and ALL console rendering.
// It knows nothing about turns, forced boards or winning.

#pragma once

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif

#include <array>
#include <cstddef>
#include <string>
#include <windows.h>

class Board {
public:
    static constexpr int kSize  = 9;              // 9x9 cells
    static constexpr int kBox   = 3;              // each small board is 3x3
    static constexpr int kCells = kSize * kSize;  // 81

    enum class Mark : char { None = ' ', X = 'X', O = 'O' };
    enum class Direction { Up, Down, Left, Right };

    Board();
    ~Board();

    // The destructor restores console state, so copying would restore it twice.
    Board(const Board&)            = delete;
    Board& operator=(const Board&) = delete;

    // --- Selection ---------------------------------------------------------
    bool move(Direction dir);                       // true if the selection moved

    int selectedRow()   const { return pos_ / kSize; }    // 0..8
    int selectedCol()   const { return pos_ % kSize; }    // 0..8
    int selectedIndex() const { return pos_; }            // 0..80

    // --- Cells -------------------------------------------------------------
    bool place(Mark mark);                          // false if occupied / None
    Mark at(int index) const        { return cells_[index]; }
    Mark at(int row, int col) const { return cells_[index(row, col)]; }
    bool full() const;
    void reset();                                   // empty grid, selection to top-left

    // --- Geometry helpers (for the Ultimate rules) -------------------------
    static int index(int row, int col)      { return row * kSize + col; }
    static int boxOf(int row, int col)      { return (row / kBox) * kBox + (col / kBox); }
    static int cellInBox(int row, int col)  { return (row % kBox) * kBox + (col % kBox); }

    // --- Status line & rendering -------------------------------------------
    void setStatus(const std::string& text) { status_ = text; }
    void draw();                                    // redraws everything in one write

private:
    // 9 cell rows + 2 separator rows + blank line + status line
    static constexpr int kHeight = kSize + (kSize / kBox - 1) + 2;
    static constexpr std::size_t kStatusWidth = 70;   // pad so short text erases long text

    void buildFrame();
    void setConsoleCursor(SHORT x, SHORT y) const;
    void clearScreen() const;

    std::array<Mark, kCells> cells_;     // flat, row-major: index = row * 9 + col
    int pos_ = 0;                        // selected cell, 0..80

    HANDLE              hOut_;
    CONSOLE_CURSOR_INFO savedCursorInfo_{};
    std::string         frame_;          // reused every draw
    std::string         status_;
};
