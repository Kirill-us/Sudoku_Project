#include "Generator.h"
#include "Solver.h"
#include <algorithm>
#include <array>
#include <stdexcept>

Generator::Generator() : rng_(std::random_device{}()) {
}

Board Generator::generateSolvedBoard() {
    Board::Grid grid{};

    if (!fillGrid(grid)) {
    throw std::runtime_error("Failed to generate Sudoku board");
}

    Board board;
    board.loadPuzzle(grid);

    return board;
}

bool Generator::fillGrid(Board::Grid& grid) {
    for (int row = 0; row < 9; ++row) {
        for (int col = 0; col < 9; ++col) {

            if (grid[row][col] != 0)
                continue;

            std::array<int, 9> numbers{
                1, 2, 3, 4, 5, 6, 7, 8, 9
            };

            std::shuffle(numbers.begin(), numbers.end(), rng_);

            for (int number : numbers) {
                if (isSafe(grid, row, col, number)) {
                    grid[row][col] = number;

                    if (fillGrid(grid)) 
                        return true;

                    grid[row][col] = 0;
                }
            }

            return false;
        }
    }

    return true;
}

bool Generator::isSafe(const Board::Grid& grid, int row, int col, int value) {
    for (int i = 0; i < 9; ++i) {
        if (grid[row][i] == value || grid[i][col] == value) 
            return false;
    }

    int boxRow = (row / 3) * 3;
    int boxCol = (col / 3) * 3;

    for (int r = boxRow; r < boxRow + 3; ++r) {
        for (int c = boxCol; c < boxCol + 3; ++c) {
            if (grid[r][c] == value)
                return false;
        }
    }

    return true;
}

int Generator::countEmptyCells(const Board& board) {
    int emptyCells = 0;

    for (int row = 0; row < 9; ++row) {
        for (int col = 0; col < 9; ++col) {
            if (board.getCell(row, col) == 0) {
                ++emptyCells;
            }
        }
    }

    return emptyCells;
}

GeneratedPuzzle Generator::generateGame(Difficulty difficulty) {
    // Создаём полное решение
    Board solution = generateSolvedBoard();

    // Копируем решение в обычный массив
    Board::Grid puzzle{};

    for (int row = 0; row < 9; ++row) {
        for (int col = 0; col < 9; ++col) {
            puzzle[row][col] = solution.getCell(row, col);
        }
    }

    int cellsToRemove = 0;

    switch (difficulty) {
        case Difficulty::Easy:
            cellsToRemove = 35;
            break;

        case Difficulty::Medium:
            cellsToRemove = 45;
            break;

        case Difficulty::Hard:
            cellsToRemove = 52;
            break;
    }

    std::array<int, 81> positions{};

    for (int i = 0; i < 81; ++i) {
        positions[i] = i;
    }

    std::shuffle(positions.begin(), positions.end(), rng_);

    Solver solver;
    int removed = 0;

    for (int i = 0; i < 81 && removed < cellsToRemove; ++i) {
        int position = positions[i];

        int row = position / 9;
        int col = position % 9;

        int oldValue = puzzle[row][col];
        puzzle[row][col] = 0;

        Board candidate;
        candidate.loadPuzzle(puzzle);

        if (solver.countSolutions(candidate) == 1) {
            ++removed;
        } else {
            puzzle[row][col] = oldValue;
        }
    }

    Board puzzleBoard;
    puzzleBoard.loadPuzzle(puzzle);

    return {puzzleBoard, solution};
}