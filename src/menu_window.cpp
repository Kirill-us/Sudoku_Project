#include "menu_window.h"
#include "WidgetStyle.h"
#include <FL/Fl_Box.H>
#include <FL/fl_draw.H>
#include <iostream>
#include <FL/fl_ask.H>
#include <FL/Fl_PNG_Image.H>

namespace
{
    constexpr int BoxWidth = 600;
    constexpr int BoxHeight = 60;
    constexpr int BoxX = (ui::WindowWidth - BoxWidth) / 2;
    constexpr int BoxY = (ui::WindowHeight - BoxHeight) / 5;
    constexpr int TextSize = 36;
    constexpr int SudocuSize = 36;
    constexpr int BtnWidth = 300;
    constexpr int BtnHeight = 60;
    constexpr int BtnX = (ui::WindowWidth - BtnWidth) / 2;
    constexpr int NewGameY = BoxY + BoxHeight + 80;
    constexpr int ContinueY = NewGameY + BtnHeight + 20;
    constexpr int ExitY = ContinueY + BtnHeight + 20;

    // Иконки цветовой темы
    constexpr int ThemeBtnSize = 40;
    constexpr int LightBtnX = ui::WindowWidth - 100;
    constexpr int DarkBtnX = ui::WindowWidth - 50;
    constexpr int ThemeBtnY = ui::WindowHeight - 50;

}

MenuWindow::MenuWindow(int w, int h)
    : Fl_Window(w, h, "Sudoku — меню")
{
    color(FL_BACKGROUND_COLOR);
    titleBox = new Fl_Box(BoxX, BoxY, BoxWidth, BoxHeight, "Sudocu");
    titleBox->labelsize(SudocuSize);
    titleBox->align(FL_ALIGN_CENTER | FL_ALIGN_INSIDE);
    titleBox->box(FL_NO_BOX);

    // Новая игра
    newGameButton = new HoverButton(BtnX, NewGameY, BtnWidth, BtnHeight, "Новая игра");
    ui::setupButton(newGameButton, TextSize);
    newGameButton->callback([](Fl_Widget *, void *d)
                            {
        auto* self = static_cast<MenuWindow*>(d);

        int choice = fl_choice(
            "Выберите сложность:",
            "Сложная",
            "Средняя",
            "Лёгкая"
        );

        Difficulty diff;
        switch (choice)
        {
            case 0:  diff = Difficulty::Hard;   break;
            case 1:  diff = Difficulty::Medium; break;
            case 2:  diff = Difficulty::Easy;   break;
            default: return;
        }

        if (self->onNewGame) self->onNewGame(diff); }, this);

    // Продолжить
    continueButton = new HoverButton(BtnX, ContinueY, BtnWidth, BtnHeight, "Продолжить");
    ui::setupButton(continueButton, TextSize);
    continueButton->deactivate();
    continueButton->callback([](Fl_Widget *, void *d)
                             {
        auto* self = static_cast<MenuWindow*>(d);
        if (self->onContinue) self->onContinue(); }, this);

    // Выход
    exitButton = new HoverButton(BtnX, ExitY, BtnWidth, BtnHeight, "Выход");
    ui::setupButton(exitButton, TextSize);
    exitButton->callback([](Fl_Widget *, void *d)
                         {
        auto* self = static_cast<MenuWindow*>(d);
        if (self->onExit) self->onExit(); }, this);

    // Иконки темы
    lightThemeBtn = new HoverButton(LightBtnX, ThemeBtnY, ThemeBtnSize, ThemeBtnSize, "☀");
    lightThemeBtn->labelsize(22);
    lightThemeBtn->box(FL_ROUNDED_BOX);
    lightThemeBtn->callback([](Fl_Widget *, void *d)
                            { static_cast<MenuWindow *>(d)->applyTheme(false); }, this);

    darkThemeBtn = new HoverButton(DarkBtnX, ThemeBtnY, ThemeBtnSize, ThemeBtnSize, "🌙");
    darkThemeBtn->labelsize(22);
    darkThemeBtn->box(FL_ROUNDED_BOX);
    darkThemeBtn->callback([](Fl_Widget *, void *d)
                           { static_cast<MenuWindow *>(d)->applyTheme(true); }, this);

    end();

    applyTheme(true);
    force_position(0);
}

void MenuWindow::setContinueEnabled(bool enabled)
{
    if (enabled)
        continueButton->activate();
    else
        continueButton->deactivate();
}

void MenuWindow::applyTheme(bool dark)
{
    const ui::Theme &t = ui::theme(dark);

    color(t.windowBg);

    titleBox->labelcolor(t.textColor);

    auto styleButton = [&](Fl_Button *btn)
    {
        ui::styleButton(btn, t);
    };
    styleButton(newGameButton);
    styleButton(continueButton);
    styleButton(exitButton);
    styleButton(lightThemeBtn);
    styleButton(darkThemeBtn);

    ui::g_darkTheme = dark;
    if (onThemeChanged)
        onThemeChanged(dark);

    redraw();
}