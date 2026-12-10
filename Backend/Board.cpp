#include "Board.h"
#include <stdexcept> // для обработки исключений
using namespace std;

Board::Board() {
    clear(); // инициализация доски пустыми значениями
}

bool Board::isValidPosition(int row, int col) {
    return row >= 0 && row < SIZE && col >= 0 && col < SIZE;
}

void Board::clear() {
    clearAllNotes();
    cells = {};
    original = {};
}

bool Board::loadPuzzle(const Grid& puzzle) {
    for (int row = 0; row < SIZE; ++row) {
        for (int col = 0; col < SIZE; ++col) {
            if (puzzle[row][col] < 0 || puzzle[row][col] > MAX_DIGIT)
                return false;
        }
    }
    cells = puzzle; // поле которое игрок будет изменять
    original = puzzle;
    clearAllNotes();

    return true;
}

int Board::getCell(int row, int col) const {
    if (!isValidPosition(row, col))
        throw out_of_range("Invalid position");

    return cells[row][col];
}

bool Board::isGiven(int row, int col) const {
    if (!isValidPosition(row, col))
        return false;

    return original[row][col] != 0;
}

bool Board::isValidValue(int row, int col, int value) const {
    if (!isValidPosition(row, col))
        return false;

    if (value < 0 || value > MAX_DIGIT)
        return false;

    if (isGiven(row, col))
        return false;

    return true;
}

bool Board::setCell(int row, int col, int value) {
    if (isValidValue(row, col, value)) {
        cells[row][col] = value;
        if (value != 0)
            clearNotes(row, col);
        return true;
    }
    return false;
}

bool Board::toggleNote(int row, int col, int value) {
    if (!isDigit(value) || !isValidPosition(row, col) || isGiven(row, col) || cells[row][col] != 0)
        return false;

    notes_[row][col].flip(value);
    return true;
}

bool Board::hasNote(int row, int col, int value) const {
    return isDigit(value) && isValidPosition(row, col) && notes_[row][col].test(value);
}

void Board::clearNotes(int row, int col) {
    if (isValidPosition(row, col))
        notes_[row][col].reset();
}

void Board::clearAllNotes() {
    notes_ = {};
}

int Board::getOriginalCell(int row, int col) const {
    if (!isValidPosition(row, col))
        throw std::out_of_range("Invalid cell position");

    return original[row][col];
}

void Board::reset() {
    cells = original;
    clearAllNotes();
}