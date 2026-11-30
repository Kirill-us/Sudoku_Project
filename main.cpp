
#include <iostream>
#include "Backend/Sudoku.h"

int main() {
    Sudoku game;

    // Начинаем новую лёгкую игру
   game.newGame(Difficulty::Easy);

bool allGivenCorrect = true;

for (int row = 0; row < 9; ++row) {
    for (int col = 0; col < 9; ++col) {
        int value = game.getCell(row, col);

        if (value != 0 && !game.isCorrectMove(row, col, value)) {
            allGivenCorrect = false;
        }
    }
}

std::cout << "All given cells correct: "
          << (allGivenCorrect ? "YES" : "NO")
          << '\n';
}