#include "Generator.h"
#include "Solver.h"
#include "Rules.h"
#include <numeric>
namespace {
constexpr int EasyEmptyCells = 35;
constexpr int MediumEmptyCells = 45;
constexpr int HardEmptyCells = 52;
}
#include <algorithm>
#include <array>
#include <stdexcept>

Generator::Generator() : rng_(std::random_device{}()) {
}

Board Generator::generateSolvedBoard() {
    Board::Grid grid{};

    if (!fillGrid(grid)) 
        throw std::runtime_error("Failed to generate Sudoku board");

    Board board;
    board.loadPuzzle(grid);

    return board;
}

bool Generator::fillGrid(Board::Grid& grid) {
    for (int row = 0; row < Board::SIZE; ++row) {
        for (int col = 0; col < Board::SIZE; ++col) {

            if (grid[row][col] != 0)
                continue;

            std::array<int, Board::SIZE> numbers{};
            std::iota(numbers.begin(), numbers.end(), Board::MIN_DIGIT); // заполнение существующего диапазона

            std::shuffle(numbers.begin(), numbers.end(), rng_); // перемешка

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
    return rules::canPlace([&](int r, int c) { return grid[r][c]; }, row, col, value);
}

int Generator::countEmptyCells(const Board& board) {
    int emptyCells = 0;

    for (int row = 0; row < Board::SIZE; ++row) {
        for (int col = 0; col < Board::SIZE; ++col) {
            if (board.getCell(row, col) == 0) {
                ++emptyCells;
            }
        }
    }

    return emptyCells;
}

GeneratedPuzzle Generator::generateGame(Difficulty difficulty) {
    Board solution = generateSolvedBoard(); // Создаём полное решение
    
    Board::Grid puzzle{}; // Копируем решение в обычный массив

    for (int row = 0; row < Board::SIZE; ++row) {
        for (int col = 0; col < Board::SIZE; ++col) {
            puzzle[row][col] = solution.getCell(row, col);
        }
    }

    int cellsToRemove = 0;

    switch (difficulty) {
        case Difficulty::Easy:
            cellsToRemove = EasyEmptyCells;
            break;

        case Difficulty::Medium:
            cellsToRemove = MediumEmptyCells;
            break;

        case Difficulty::Hard:
            cellsToRemove = HardEmptyCells;
            break;
    }

    std::array<int, Board::CELL_COUNT> positions{};

    std::iota(positions.begin(), positions.end(), 0);

    std::shuffle(positions.begin(), positions.end(), rng_);

    Solver solver;
    int removed = 0;

    for (int i = 0; i < Board::CELL_COUNT && removed < cellsToRemove; ++i) {
        int position = positions[i];

        int row = position / Board::SIZE; // преобразование в координаты двумерного массива
        int col = position % Board::SIZE;

        int oldValue = puzzle[row][col]; // сохраняем чтобы можно было вернуться к прошлому значаению в случае если цифру нельзя поставить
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