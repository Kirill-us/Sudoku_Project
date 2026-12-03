
#ifndef SUDOKU_H
#define SUDOKU_H

#include "Board.h"
#include "Solver.h"
#include "Generator.h"
#include <chrono>

class Sudoku {
public:
    Sudoku();

    void newGame(Difficulty difficulty);

    int getCell(int row, int col) const;

    bool makeMove(int row, int col, int value);

    bool isGameWon() const; // Проверить победу

    void resetGame(); // Сбросить игру

    const Board& getBoard() const; // Получить текущее поле

    Difficulty getDifficulty() const;

    int getOriginalCell(int row, int col) const;

    // Проверить, является ли ход правильным решением
    bool isCorrectMove(int row, int col, int value) const;

    int getErrorCount() const;

    bool isGameOver() const;

    // ui
    int remaining(int digit) const;
    bool hasProgress() const;
    bool clearCell(int row, int col);
    bool isCellWrong(int row, int col) const;

    // time
    void togglePause();
    bool isPaused() const;
    int getElapsedSeconds() const;

private:
    Board board;
    Generator generator;
    Solver solver;

    Difficulty difficulty_;

    bool gameStarted_;
    bool gameOver_;

    int errorCount_;
    
    Board solution_;

    // time
    bool paused_;
    int elapsedBeforePause_;
    std::chrono::steady_clock::time_point startTime_;
};

#endif
