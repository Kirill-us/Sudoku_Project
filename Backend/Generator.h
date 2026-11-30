#ifndef GENERATOR_H
#define GENERATOR_H

#include "Board.h"
#include <random>


enum class Difficulty {
    Easy,
    Medium,
    Hard
};

struct GeneratedPuzzle {
    Board puzzle;
    Board solution;
};

class Generator {
public:
    Generator();

    Board generateSolvedBoard();

    int countEmptyCells(const Board& board);

    GeneratedPuzzle generateGame(Difficulty difficulty);
private:
    std::mt19937 rng_;

    bool fillGrid(Board::Grid& grid);
    bool isSafe(const Board::Grid& grid, int row, int col, int value);
};

#endif