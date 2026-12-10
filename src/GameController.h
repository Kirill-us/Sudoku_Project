#pragma once
#include "Sudoku.h"

class GameController
{
public:
    GameController(); // конструктор

    void newGame(Difficulty difficulty = Difficulty::Easy); // начать новую игру

    int getCell(int r, int c) const;      // значение клетки (0 — пусто)
    bool isGiven(int r, int c) const;     // клетка-подсказка (нельзя менять)
    bool isCellWrong(int r, int c) const; // в клетке ошибочная цифра

    bool trySetCell(int r, int c, int digit); // поставить цифру (false — нельзя)
    bool clearCell(int r, int c);             // стереть цифру

    int errors() const;               // количество ошибок
    int remaining(int digit) const;   // сколько раз цифра ещё не поставлена
    bool hasProgress() const;         // есть ли введённые цифры
    bool isSolved() const;            // судоку решено
    bool isGameOver() const;          // игра проиграна (3 ошибки)
    Difficulty getDifficulty() const; // текущая сложность

    int getElapsedSeconds() const; // прошедшее время в секундах
    void togglePause();            // пауза / продолжить
    bool isPaused() const;         // на паузе?

    bool toggleNote(int r, int c, int d) { return sudoku.toggleNote(r,c,d); }
    bool hasNote(int r, int c, int d) const { return sudoku.hasNote(r,c,d); }
    void clearNotes(int r, int c) { sudoku.clearNotes(r,c); }
    void clearAllNotes() { sudoku.clearAllNotes(); }
private:
    Sudoku sudoku; // игровая логика
};