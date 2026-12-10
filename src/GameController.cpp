#include "GameController.h"

GameController::GameController()
{
}

void GameController::newGame(Difficulty difficulty)
{
    sudoku.newGame(difficulty);
}

int GameController::getCell(int r, int c) const
{
    return sudoku.getCell(r, c);
}

bool GameController::isGiven(int r, int c) const
{
    return sudoku.getOriginalCell(r, c) != 0;
}

bool GameController::isCellWrong(int r, int c) const
{
    return sudoku.isCellWrong(r, c);
}

bool GameController::trySetCell(int r, int c, int digit)
{
    return sudoku.makeMove(r, c, digit);
}

bool GameController::clearCell(int r, int c)
{
    return sudoku.clearCell(r, c);
}

int GameController::errors() const
{
    return sudoku.getErrorCount();
}

int GameController::remaining(int digit) const
{
    return sudoku.remaining(digit);
}

bool GameController::hasProgress() const
{
    return sudoku.hasProgress();
}

bool GameController::isSolved() const
{
    return sudoku.isGameWon();
}

bool GameController::isGameOver() const
{
    return sudoku.isGameOver();
}

Difficulty GameController::getDifficulty() const
{
    return sudoku.getDifficulty();
}

int GameController::getElapsedSeconds() const
{
    return sudoku.getElapsedSeconds();
}

void GameController::togglePause()
{
    sudoku.togglePause();
}

bool GameController::isPaused() const
{
    return sudoku.isPaused();
}