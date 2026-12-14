// Game.cpp : main program. Handles input and turns.
// Board_TicTacToe.* handles the 9x9 grid and all drawing.
//
// Controls: arrow keys = move, Enter = place mark, R = restart, ESC = quit
//
// For now there are NO Ultimate Tic Tac Toe rules: no forced small board,
// no small-board wins, no overall winner. Turns simply alternate X, O, X, O...

#include <string>
#include <conio.h>
#include "Board_TicTacToe.h"

class Game {
public:
    void run() {
        startNewGame();

        while (true) {
            const int key = _getch();               // blocks: 0% CPU while idle

            if (key == 27) break;                   // ESC

            bool redraw = false;

            if (key == 0 || key == 224) {           // extended key: arrows etc.
                Board::Direction dir;
                if (toDirection(_getch(), dir))
                    redraw = board_.move(dir);
            } else if (key == 13) {                 // Enter
                handleEnter();
                redraw = true;
            } else if (key == 'r' || key == 'R') {
                startNewGame();
                continue;                           // startNewGame already draws
            }

            if (redraw) board_.draw();
        }
    }

private:
    using Mark = Board::Mark;

    // --- Turn handling -----------------------------------------------------

    void handleEnter() {
        if (!board_.place(turn_)) {
            board_.setStatus("That cell is taken - pick another one.");
            return;
        }
        toggleTurn();
        showTurn();
    }

    void toggleTurn() {
        turn_ = (turn_ == Mark::X) ? Mark::O : Mark::X;
    }

    void startNewGame() {
        board_.reset();
        turn_ = Mark::X;                            // X always starts
        showTurn();
        board_.draw();
    }

    void showTurn() {
        board_.setStatus(std::string("Player ") + symbol(turn_) +
                         "'s turn  (arrows: move, Enter: place, R: restart, ESC: quit)");
    }

    // --- Helpers -----------------------------------------------------------

    static char symbol(Mark m) { return static_cast<char>(m); }

    static bool toDirection(int code, Board::Direction& out) {
        switch (code) {
            case 72: out = Board::Direction::Up;    return true;
            case 80: out = Board::Direction::Down;  return true;
            case 75: out = Board::Direction::Left;  return true;
            case 77: out = Board::Direction::Right; return true;
            default: return false;
        }
    }

    Board board_;
    Mark  turn_ = Mark::X;
};

int main() {
    Game game;
    game.run();
    return 0;                                       // ~Board restores the console
}
