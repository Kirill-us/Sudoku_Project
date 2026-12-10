#pragma once

#include <FL/Fl_Widget.H>
#include <functional>
#include <array>
#include <bitset>

class GameController;

class SudokuGrid : public Fl_Widget
{
public:
    SudokuGrid(int x, int y, int w, int h); // конструктор: создаёт сетку 9×9

    void setController(GameController *c) { controller = c; } // привязать игровую логику
    void refresh() { redraw(); }                              // перерисовать

    void draw() override;           // отрисовка поля, цифр, пометок
    int handle(int event) override; // мышь и клавиатура
    void setCurrentDigit(int d);    // ввод цифры (0 — стереть)

    std::function<void()> onGridChanged; // колбэк: поле изменилось

    void setPaused(bool paused); // пауза (скрывает поле, пишет «ПАУЗА»)

    // карандаш
    void setNoteMode(bool on) // вкл/выкл режим пометок
    {
        noteMode_ = on;
        redraw();
    }
    bool isNoteMode() const { return noteMode_; } // включён ли режим пометок
    void clearAllNotes();                         // стереть все пометки

private:
    GameController *controller = nullptr; // игровая логика

    int selectedRow = -1;     // выбранная строка (-1 — нет)
    int selectedCol = -1;     // выбранный столбец (-1 — нет)
    int highlightedDigit = 0; // подсвеченная цифра (0 — нет)

    int cellSize() const;                                         // размер клетки в пикселях
    void cellFromMouse(int mx, int my, int &row, int &col) const; // мышь → строка/столбец
    bool isPaused = false;                                        // на паузе?

    bool noteMode_ = false;                                 // режим карандаша
    void notifyChanged();
};