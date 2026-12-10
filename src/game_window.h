#pragma once

#include <FL/Fl_Window.H>
#include <functional>
#include <FL/Fl_Box.H>
#include "sudoku_grid.h"
#include "HoverButton.h"
#include "GameController.h"
#include "Generator.h"
#include "DigitPad.h"

class GameWindow : public Fl_Window
{
public:
    GameWindow(int w, int h); // создаёт окно и виджеты
    ~GameWindow();            // снимает таймаут

    void newGame(Difficulty difficulty = Difficulty::Easy); // новая игра
    void pauseForMenu();                                    // пауза при уходе в меню
    void resumeFromMenu();                                  // снятие паузы при возврате
    void applyTheme(bool dark);                             // применить тему
    bool hasUnsavedProgress() const;                        // есть ли введённые цифры

    std::function<void()> onBackToMenu;   // колбэк «В меню»
    std::function<void()> onGameFinished; // колбэк конец игры
    int lastX = 0;                        // X окна для возврата
    int lastY = 0;                        // Y окна для возврата

private:
    GameController controller;                          // игровая логика
    SudokuGrid *grid;                                   // сетка 9×9
    Fl_Button *backButton;                              // кнопка «← В меню»
    static void backCallback(Fl_Widget *w, void *data); // обработчик «В меню»
    Fl_Box *errorsLabel;                                // метка ошибок
    void updateCounters();                              // обновить ошибки
    Fl_Box *difficultyLabel;                            // метка сложности
    void updateDifficultyLabel();                       // обновить сложность
    bool gameOverShown = false;                         // защита от повтора «проигрыш»
    bool gameWonShown = false;                          // защита от повтора «победа»
    void checkGameEnd();                                // проверка конца игры
    Fl_Box *timerLabel;                                 // метка времени
    static void timerCallback(void *data);              // тик таймера
    void updateTimer();                                 // обновить время
    Fl_Button *pauseButton;                             // кнопка паузы
    Fl_Button *noteButton = nullptr;                    // кнопка «✏ Карандаш»
    Fl_Color buttonColor_ = FL_BACKGROUND_COLOR;        // базовый цвет «Карандаша»
    DigitPad *digitPad = nullptr;                       // панель цифр 1–9
};