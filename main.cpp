#include "constants.h"
#include "menu_window.h"
#include "game_window.h"
#include <FL/Fl.H>
#include <FL/fl_ask.H>

namespace ui
{
    bool g_darkTheme = true;
}

int main()
{
    // Начальное положение
    int centerX = (Fl::w() - ui::WindowWidth) / 2;
    int centerY = (Fl::h() - ui::WindowHeight) / 2;

    // Позиция
    int sharedX = centerX;
    int sharedY = centerY;

    MenuWindow menu(ui::WindowWidth, ui::WindowHeight);
    GameWindow game(ui::WindowWidth, ui::WindowHeight);
    game.applyTheme(ui::g_darkTheme);

    // Новая игра
    menu.onNewGame = [&](Difficulty diff)
    {
        sharedX = menu.x();
        sharedY = menu.y();
        game.show();
        game.position(sharedX, sharedY);
        game.newGame(diff);
        menu.hide();
        menu.setContinueEnabled(true);
    };

    // Продолжить
    menu.onContinue = [&]
    {
        sharedX = menu.x();
        sharedY = menu.y();
        game.show();
        game.position(sharedX, sharedY);
        game.resumeFromMenu();
        menu.hide();
    };

    // В меню
    game.onBackToMenu = [&]
    {
        sharedX = game.lastX;
        sharedY = game.lastY;
        menu.show();
        menu.position(sharedX, sharedY);
    };

    // Конец игры lose/win
    game.onGameFinished = [&]
    {
        game.lastX = game.x();
        game.lastY = game.y();
        game.hide();
        menu.show();
        menu.position(game.lastX, game.lastY);
        menu.setContinueEnabled(false);
    };

    // --- Выход ---
    menu.onExit = [&]
    {
        int ans = fl_choice("Выйти из игры?", "Отмена", "Выйти", nullptr);
        if (ans != ui::ConfirmChoice)
            return;
        menu.hide();
        game.hide();
    };

    // смена темы
    menu.onThemeChanged = [&](bool dark)
    {
        game.applyTheme(dark);
    };

    menu.show();
    menu.position(sharedX, sharedY);

    return Fl::run();
}