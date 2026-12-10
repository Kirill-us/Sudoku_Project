#pragma once
#include <FL/Fl_Window.H>
#include <functional>
#include <FL/Fl_Box.H>
#include "HoverButton.h"
#include "Generator.h"

class MenuWindow : public Fl_Window
{
public:
    std::function<void(Difficulty)> onNewGame; // колбэк «Новая игра» (передаёт сложность)
    std::function<void()> onContinue;          // колбэк «Продолжить»
    std::function<void()> onExit;              // колбэк «Выход»
    std::function<void(bool)> onThemeChanged;  // колбэк смены темы (true — тёмная)

    MenuWindow(int w, int h); // создаёт окно и кнопки меню

    void setContinueEnabled(bool enabled); // вкл/выкл кнопку «Продолжить»
    void applyTheme(bool dark);            // применить светлую/тёмную тему

private:
    Fl_Button *newGameButton;  // кнопка «Новая игра»
    Fl_Button *continueButton; // кнопка «Продолжить»
    Fl_Button *exitButton;     // кнопка «Выход»
    Fl_Button *lightThemeBtn;  // кнопка «☀» (светлая тема)
    Fl_Button *darkThemeBtn;   // кнопка «🌙» (тёмная тема)
    Fl_Box *titleBox;          // заголовок «Добро пожаловать в игру!»
};