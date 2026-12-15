// Board_TicTacToe.cpp : implementation of Board (see Board_TicTacToe.h)

#include "Board_TicTacToe.h"

#include <cstdio>

Board::Board() : hOut_(GetStdHandle(STD_OUTPUT_HANDLE)) {
    cells_.fill(Mark::None);
    frame_.reserve(1024);

    // Remember the user's cursor settings, then hide the cursor.
    GetConsoleCursorInfo(hOut_, &savedCursorInfo_);
    CONSOLE_CURSOR_INFO hidden = savedCursorInfo_;
    hidden.bVisible = FALSE;
    SetConsoleCursorInfo(hOut_, &hidden);

    clearScreen();
}

Board::~Board() {
    SetConsoleCursorInfo(hOut_, &savedCursorInfo_);
    setConsoleCursor(0, static_cast<SHORT>(kHeight + 1));   // shell prompt goes below
}

bool Board::move(Direction dir) {
    int row = selectedRow();
    int col = selectedCol();

    switch (dir) {
        case Direction::Up:    if (row > 0)         --row; else return false; break;
        case Direction::Down:  if (row < kSize - 1) ++row; else return false; break;
        case Direction::Left:  if (col > 0)         --col; else return false; break;
        case Direction::Right: if (col < kSize - 1) ++col; else return false; break;
    }
    pos_ = index(row, col);
    return true;
}

bool Board::place(Mark mark) {
    if (mark == Mark::None || cells_[pos_] != Mark::None) return false;
    cells_[pos_] = mark;
    return true;
}

bool Board::full() const {
    for (Mark m : cells_) if (m == Mark::None) return false;
    return true;
}

void Board::reset() {
    cells_.fill(Mark::None);
    pos_ = 0;
}

void Board::draw() {
    buildFrame();
    setConsoleCursor(0, 0);
    fwrite(frame_.data(), 1, frame_.size(), stdout);   // single write per frame
    fflush(stdout);
}

void Board::buildFrame() {
    frame_.clear();

    for (int row = 0; row < kSize; ++row) {
        for (int col = 0; col < kSize; ++col) {
            const int  idx = index(row, col);
            const bool sel = (idx == pos_);
            const char ch  = (cells_[idx] == Mark::None) ? '.' : static_cast<char>(cells_[idx]);

            frame_ += sel ? '[' : ' ';
            frame_ += ch;
            frame_ += sel ? ']' : ' ';

            if (col % kBox == kBox - 1 && col < kSize - 1) frame_ += "| ";
        }
        frame_ += '\n';

        if (row % kBox == kBox - 1 && row < kSize - 1)
            frame_ += "---------+----------+----------\n";
    }

    frame_ += '\n';
    frame_ += status_;
    if (status_.size() < kStatusWidth)
        frame_.append(kStatusWidth - status_.size(), ' ');
    frame_ += '\n';
}

void Board::setConsoleCursor(SHORT x, SHORT y) const {
    SetConsoleCursorPosition(hOut_, {x, y});
}

// Clears the console without spawning a process (replaces system("cls")).
void Board::clearScreen() const {
    CONSOLE_SCREEN_BUFFER_INFO info;
    if (!GetConsoleScreenBufferInfo(hOut_, &info)) return;

    const DWORD cellCount = static_cast<DWORD>(info.dwSize.X) * info.dwSize.Y;
    DWORD written;
    FillConsoleOutputCharacterA(hOut_, ' ', cellCount, {0, 0}, &written);
    FillConsoleOutputAttribute(hOut_, info.wAttributes, cellCount, {0, 0}, &written);
    setConsoleCursor(0, 0);
}
