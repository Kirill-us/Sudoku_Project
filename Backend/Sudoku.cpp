#include "Sudoku.h"

Sudoku::Sudoku()
    : difficulty_(Difficulty::Easy),
      gameStarted_(false),
      gameOver_(false),
      errorCount_(0) {
}

void Sudoku::newGame(Difficulty difficulty) {
    difficulty_ = difficulty;

    GeneratedPuzzle generated = generator.generateGame(difficulty_);

    board = generated.puzzle;
    solution_ = generated.solution;

    gameStarted_ = true;
    gameOver_ = false;
    errorCount_ = 0;
}

int Sudoku::getCell(int row, int col) const {
    return board.getCell(row, col);
}

bool Sudoku::makeMove(int row, int col, int value) {
    if (!gameStarted_ || gameOver_)
        return false;
    
    if (row < 0 || row >= 9 || col < 0 || col >= 9) 
        return false;

    if (value < 1 || value > 9)
        return false;

    if (board.isGiven(row, col))
        return false;

    if (!board.setCell(row, col, value)) 
        return false;

    if (!isCorrectMove(row, col, value)) {
        errorCount_++;

        if (errorCount_ >= 3) 
            gameOver_ = true;
    }

    return true;
}

bool Sudoku::isGameWon() const {
    if (!gameStarted_ || gameOver_)
        return false;

    for (int row = 0; row < 9; ++row) {
        for (int col = 0; col < 9; ++col) {
            if (board.getCell(row, col) != solution_.getCell(row, col))
                return false;
        }
    }

    return true;
}

void Sudoku::resetGame() {
    if (!gameStarted_)
        return;

    board.reset();

    errorCount_ = 0;
    gameOver_ = false;
}

const Board& Sudoku::getBoard() const {
    return board;
}

Difficulty Sudoku::getDifficulty() const {
    return difficulty_;
}

int Sudoku::getOriginalCell(int row, int col) const {
    return board.getOriginalCell(row, col);
}

bool Sudoku::isCorrectMove(int row, int col, int value) const {
    if (!gameStarted_) {
        return false;
    }

    if (row < 0 || row >= 9 || col < 0 || col >= 9) {
        return false;
    }

    if (value < 1 || value > 9) {
        return false;
    }

    return solution_.getCell(row, col) == value;
}

int Sudoku::getErrorCount() const {
    return errorCount_;
}

bool Sudoku::isGameOver() const {
    return gameOver_;
}