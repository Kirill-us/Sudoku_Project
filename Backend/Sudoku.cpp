#include "Sudoku.h"
namespace { constexpr int MaxErrors = 3; } // namespace нужен для использоания данной константы только в этом файле

Sudoku::Sudoku():
    difficulty_(Difficulty::Easy),
    gameStarted_(false),
    gameOver_(false),
    errorCount_(0),
    paused_(false),
    elapsedBeforePause_(0) {} // накопление времени перед паузой

void Sudoku::newGame(Difficulty difficulty) {
    difficulty_ = difficulty;

    GeneratedPuzzle generated = generator.generateGame(difficulty_);

    board = generated.puzzle;
    solution_ = generated.solution;

    gameStarted_ = true;
    gameOver_ = false;
    errorCount_ = 0;

    // time
    paused_ = false;
    elapsedBeforePause_ = 0;
    startTime_ = std::chrono::steady_clock::now();
}

int Sudoku::getCell(int row, int col) const {
    return board.getCell(row, col);
} // тк гуи не может обращаться напрямую к getsell(который вне sudoku)

bool Sudoku::makeMove(int row, int col, int value) {
    if (!gameStarted_ || gameOver_ || paused_)
        return false;
    
    if (!Board::isValidPosition(row, col)) 
        return false;

    if (!Board::isDigit(value))
        return false;

    if (board.isGiven(row, col))
        return false;

    if (!board.setCell(row, col, value)) 
        return false;

    if (!isCorrectMove(row, col, value)) {
        errorCount_++;

        if (errorCount_ >= MaxErrors) {
            elapsedBeforePause_ = getElapsedSeconds();
            gameOver_ = true;
        }
    }

    if (!gameOver_ && isGameWon()) {
        elapsedBeforePause_ += std::chrono::duration_cast<std::chrono::seconds>(
            std::chrono::steady_clock::now() - startTime_).count();
    }

    return true;
}

bool Sudoku::isGameWon() const {
    if (!gameStarted_ || gameOver_)
        return false;

    for (int row = 0; row < Board::SIZE; ++row) {
        for (int col = 0; col < Board::SIZE; ++col) {
            if (board.getCell(row, col) != solution_.getCell(row, col))
                return false;
        }
    }

    return true;
}

void Sudoku::resetGame() {
    if (!gameStarted_) {
        return;
    }

    board.reset();

    errorCount_ = 0;
    gameOver_ = false;
    paused_ = false;
    elapsedBeforePause_ = 0;
    startTime_ = std::chrono::steady_clock::now();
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
    if (!gameStarted_) 
        return false;

    if (!Board::isValidPosition(row, col))
        return false;

    if (!Board::isDigit(value))
        return false;

    return solution_.getCell(row, col) == value;
}

int Sudoku::getErrorCount() const {
    return errorCount_;
}

bool Sudoku::isGameOver() const {
    return gameOver_;
}

// ui
int Sudoku::remaining(int digit) const { // сколько экз цифры остлаось поставить на поле
    if (!Board::isDigit(digit)) {
        return 0;
    }

    if (!gameStarted_) {
        return Board::SIZE;
    }

    int count = 0;

    for (int row = 0; row < Board::SIZE; ++row) {
        for (int col = 0; col < Board::SIZE; ++col) {
            if (board.getCell(row, col) == digit) {
                ++count;
            }
        }
    }

    int result = Board::SIZE - count;
    return result < 0 ? 0 : result;
}

bool Sudoku::hasProgress() const {
    if (!gameStarted_) {
        return false;
    }

    for (int row = 0; row < Board::SIZE; ++row) {
        for (int col = 0; col < Board::SIZE; ++col) {
            if (board.getCell(row, col) != 0 &&
                !board.isGiven(row, col)) {
                return true;
            }
        }
    }

    return false;
}

bool Sudoku::clearCell(int row, int col) {
    if (!gameStarted_ || gameOver_ || paused_) {
        return false;
    }

    if (!Board::isValidPosition(row, col)) {
        return false;
    }

    if (board.isGiven(row, col)) {
        return false;
    }

    return board.setCell(row, col, 0);
}

bool Sudoku::isCellWrong(int row, int col) const {
    if (!gameStarted_) {
        return false;
    }

    if (!Board::isValidPosition(row, col)) {
        return false;
    }

    int value = board.getCell(row, col);

    if (value == 0 || board.isGiven(row, col)) {
        return false;
    }

    return !isCorrectMove(row, col, value);
}

// time

void Sudoku::togglePause() {
    if (!gameStarted_ || gameOver_ || isGameWon()) {
        return;
    }

    if (!paused_) {
        elapsedBeforePause_ = getElapsedSeconds();
        paused_ = true;
    } else {
        startTime_ = std::chrono::steady_clock::now();
        paused_ = false;
    }
}

bool Sudoku::isPaused() const { // возвращает продолжительность игры в секундах, не учитывая время нахождения на паузе
    return paused_;
}

int Sudoku::getElapsedSeconds() const {
    if (!gameStarted_) {
        return 0;
    }

    if (paused_ || gameOver_ || isGameWon()) {
        return elapsedBeforePause_;
    }

    auto now = std::chrono::steady_clock::now();

    return elapsedBeforePause_ + std::chrono::duration_cast<std::chrono::seconds> (now - startTime_).count();
}