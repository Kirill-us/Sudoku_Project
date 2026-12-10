#pragma once

#include <FL/Enumerations.H>

namespace ui
{
    constexpr int WindowWidth = 900;  // ширина окна
    constexpr int WindowHeight = 900; // высота окна

    // Тема оформления: все цвета в одном месте
    struct Theme
    {
        Fl_Color windowBg;        // фон окна
        Fl_Color textColor;       // цвет текста
        Fl_Color buttonBg;        // фон кнопок
        Fl_Color buttonText;      // текст на кнопках
        Fl_Color selectionBg;     // цвет кнопки при нажатии
        Fl_Color gridBg;          // фон клеток сетки
        Fl_Color gridLines;       // линии сетки
        Fl_Color givenDigit;      // исходные цифры (подсказки)
        Fl_Color enteredDigit;    // цифры, введённые игроком
        Fl_Color selectedCell;    // выбранная клетка
        Fl_Color rowColHighlight; // строка/столбец выбранной клетки
        Fl_Color errorCell;       // ошибочная клетка
        Fl_Color hoverCell;       // клетка под мышью
        Fl_Color noteDigit;       // карандашные пометки (мелкие цифры)
    };

    // Светлая тема
    const Theme LightTheme = {
        fl_rgb_color(255, 255, 255), // фон окна
        fl_rgb_color(0, 0, 0),       // текст
        fl_rgb_color(200, 200, 200), // кнопки
        fl_rgb_color(0, 0, 0),       // текст кнопок
        fl_rgb_color(170, 170, 170), // нажатие
        fl_rgb_color(255, 255, 255), // фон клеток
        fl_rgb_color(0, 0, 0),       // линии
        fl_rgb_color(0, 0, 0),       // подсказки
        fl_rgb_color(0, 80, 200),    // ввод игрока
        fl_rgb_color(180, 220, 255), // выбранная клетка
        fl_rgb_color(235, 235, 235), // строка/столбец
        fl_rgb_color(255, 180, 180), // ошибка
        fl_rgb_color(220, 235, 250), // hover
        fl_rgb_color(40, 40, 40)     // пометки
    };

    // Тёмная тема
    const Theme DarkTheme = {
        fl_rgb_color(40, 40, 40),    // фон окна
        fl_rgb_color(240, 240, 240), // текст
        fl_rgb_color(60, 60, 60),    // кнопки
        fl_rgb_color(240, 240, 240), // текст кнопок
        fl_rgb_color(90, 90, 90),    // нажатие
        fl_rgb_color(30, 30, 30),    // фон клеток
        fl_rgb_color(200, 200, 200), // линии
        fl_rgb_color(240, 240, 240), // подсказки
        fl_rgb_color(100, 180, 255), // ввод игрока
        fl_rgb_color(60, 90, 140),   // выбранная клетка
        fl_rgb_color(45, 45, 45),    // строка/столбец
        fl_rgb_color(140, 60, 60),   // ошибка
        fl_rgb_color(50, 70, 100),   // hover
        fl_rgb_color(200, 200, 200)  // пометки
    };

    inline const Theme& theme(bool dark) { return dark ? DarkTheme : LightTheme; }
    const Fl_Color NoteActiveColor = fl_rgb_color(120, 180, 120);
    constexpr double TimerInterval = 1.0;
    constexpr int SecondsPerMinute = 60;
    constexpr int ConfirmChoice = 1;
    extern bool g_darkTheme; // текущая тема (true — тёмная)
}