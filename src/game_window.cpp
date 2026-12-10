#include "game_window.h"
#include <FL/fl_ask.H>
#include <cstdio>
#include <FL/Fl_Box.H>
#include "WidgetStyle.h"

namespace {
constexpr int GridSize = 540, GridTop = 180;
constexpr int Margin = 20, ButtonWidth = 120, ButtonHeight = 40;
constexpr int ButtonFont = 18, LabelFont = 22, TimerFont = 20;
constexpr int ErrorX = 390, ErrorY = 130, ErrorWidth = 200;
constexpr int DifficultyWidth = 300, DifficultyY = 90;
constexpr int PadHeight = 60, PadY = 800;
constexpr int TimerY = 70, TimerWidth = 150;
constexpr int PauseRightOffset = 160, NoteWidth = 60, NoteFont = 28;
}
GameWindow::GameWindow(int w, int h)
    : Fl_Window(w, h, "Sudoku — игра")
{
    const int gridSize = GridSize;
    const int topOffset = GridTop;
    int gx = (w - gridSize) / 2;
    int gy = topOffset;

    grid = new SudokuGrid(gx, gy, gridSize, gridSize);
    grid->setController(&controller);

    backButton = new HoverButton(Margin, Margin, ButtonWidth, ButtonHeight, "← В меню");
    ui::setupButton(backButton, ButtonFont);
    backButton->callback(backCallback, this);

    // Счётчик ошибок
    errorsLabel = new Fl_Box(ErrorX, ErrorY, ErrorWidth, ButtonHeight, "Ошибки: 0");
    errorsLabel->labelsize(LabelFont);
    errorsLabel->align(FL_ALIGN_LEFT | FL_ALIGN_INSIDE);
    errorsLabel->box(FL_NO_BOX);

    // Сложность
    const int labelW = DifficultyWidth;
    int labelX = gx + (gridSize - labelW) / 2;
    int labelY = DifficultyY;
    int labelH = ButtonHeight;

    difficultyLabel = new Fl_Box(labelX, labelY, labelW, labelH, "Сложность: Лёгкая");
    difficultyLabel->labelsize(LabelFont);
    difficultyLabel->align(FL_ALIGN_CENTER | FL_ALIGN_INSIDE);
    difficultyLabel->box(FL_NO_BOX);

    // Панель цифр
    const int padH = PadHeight;
    const int padY = PadY;
    digitPad = new DigitPad(gx, padY, gridSize, padH);
    digitPad->onDigit = [this](int d)
    {
        grid->setCurrentDigit(d);
        grid->take_focus();
    };

    // Таймер
    timerLabel = new Fl_Box(Margin, TimerY, TimerWidth, ButtonHeight, "Время: 00:00");
    timerLabel->labelsize(TimerFont);
    timerLabel->align(FL_ALIGN_LEFT | FL_ALIGN_INSIDE);
    timerLabel->box(FL_NO_BOX);

    // Кнопка паузы
    pauseButton = new HoverButton(w - PauseRightOffset, Margin, ButtonWidth, ButtonHeight, "Пауза");
    ui::setupButton(pauseButton, ButtonFont);
    pauseButton->callback([](Fl_Widget *w, void *d)
                          {
        auto* self = static_cast<GameWindow*>(d);
        
        self->controller.togglePause();
        
        bool paused = self->controller.isPaused();
        w->label(paused ? "▶" : "⏸");
        
        self->grid->setPaused(paused);
        self->updateTimer(); }, this);

    // Карандаш
    const int noteW = NoteWidth;
    const int noteH = ButtonHeight;
    const int noteX = (w - noteW) / 2;
    const int noteY = gy + gridSize + Margin;
    noteButton = new HoverButton(noteX, noteY, noteW, noteH, "✏");
    ui::setupButton(noteButton, NoteFont);
    noteButton->callback([](Fl_Widget *w, void *d)
                         {
        auto *self = static_cast<GameWindow *>(d);
        bool on = !self->grid->isNoteMode();
        self->grid->setNoteMode(on);
        self->grid->take_focus();
        w->color(on ? ui::NoteActiveColor : self->buttonColor_);
        w->redraw(); }, this);

    grid->onGridChanged = [this]
    {
        updateCounters();
        checkGameEnd();
    };

    end();

    Fl::add_timeout(ui::TimerInterval, timerCallback, this);
}

void GameWindow::newGame(Difficulty difficulty)
{
    controller.newGame(difficulty);
    gameOverShown = false;
    gameWonShown = false;

    grid->setNoteMode(false);
    grid->clearAllNotes();
    if (noteButton)
    {
        noteButton->color(buttonColor_);
        noteButton->redraw();
    }

    grid->refresh();
    updateCounters();
    updateDifficultyLabel();
    updateTimer();
    pauseButton->label("⏸");
    grid->setPaused(false);

    Fl::remove_timeout(timerCallback, this);
    Fl::add_timeout(ui::TimerInterval, timerCallback, this);
}

bool GameWindow::hasUnsavedProgress() const
{
    return controller.hasProgress();
}

void GameWindow::backCallback(Fl_Widget *w, void *data)
{
    auto *self = static_cast<GameWindow *>(data);
    if (self->hasUnsavedProgress())
    {
        int ans = fl_choice(
            "Вернуться в меню?\nПрогресс сохранится.",
            "Отмена", "Выйти", nullptr);
        if (ans != ui::ConfirmChoice)
            return;
    }

    self->pauseForMenu();
    self->lastX = self->x();
    self->lastY = self->y();
    self->hide();
    if (self->onBackToMenu)
        self->onBackToMenu();
}

void GameWindow::updateCounters()
{
    char buf[32];
    std::snprintf(buf, sizeof(buf), "Ошибки: %d", controller.errors());
    errorsLabel->copy_label(buf);
}

void GameWindow::applyTheme(bool dark)
{
    const ui::Theme &t = ui::theme(dark);

    color(t.windowBg);
    ui::styleButton(backButton, t);

    errorsLabel->labelcolor(t.textColor);
    difficultyLabel->labelcolor(t.textColor);

    ui::styleButton(pauseButton, t);

    timerLabel->labelcolor(t.textColor);

    buttonColor_ = t.buttonBg;
    if (noteButton)
    {
        ui::styleButton(noteButton, t);
        if (grid->isNoteMode())
            noteButton->color(ui::NoteActiveColor);
        noteButton->redraw();
    }

    if (digitPad)
        digitPad->applyTheme(t.buttonBg, t.buttonText, t.selectionBg);

    grid->redraw();
}
void GameWindow::updateDifficultyLabel()
{
    const char *diff = "";
    switch (controller.getDifficulty())
    {
    case Difficulty::Easy:
        diff = "Лёгкая";
        break;
    case Difficulty::Medium:
        diff = "Средняя";
        break;
    case Difficulty::Hard:
        diff = "Сложная";
        break;
    }

    char buf[64];
    std::snprintf(buf, sizeof(buf), "Сложность: %s", diff);
    difficultyLabel->copy_label(buf);
}

void GameWindow::checkGameEnd()
{
    if (controller.isGameOver() && !gameOverShown)
    {
        gameOverShown = true;
        fl_message("Вы проиграли!");
        if (onGameFinished)
            onGameFinished();
    }
    else if (controller.isSolved() && !gameWonShown)
    {
        gameWonShown = true;
        fl_message("Вы выиграли, поздравляем!");
        if (onGameFinished)
            onGameFinished();
    }
}

void GameWindow::timerCallback(void *data)
{
    auto *self = static_cast<GameWindow *>(data);

    self->updateTimer();

    if (!self->controller.isGameOver() && !self->controller.isSolved())
    {
        Fl::repeat_timeout(ui::TimerInterval, timerCallback, self);
    }
}

void GameWindow::updateTimer()
{
    int sec = controller.getElapsedSeconds();
    int m = sec / ui::SecondsPerMinute;
    int s = sec % ui::SecondsPerMinute;

    char buf[32];
    std::snprintf(buf, sizeof(buf), "Время: %02d:%02d", m, s);
    timerLabel->copy_label(buf);
}

void GameWindow::pauseForMenu()
{
    if (controller.isGameOver() || controller.isSolved())
        return;

    if (!controller.isPaused())
        controller.togglePause();
    pauseButton->label("▶");
    grid->setPaused(true);
    updateTimer();
}

void GameWindow::resumeFromMenu()
{
    if (controller.isGameOver() || controller.isSolved())
        return;

    if (controller.isPaused())
        controller.togglePause();
    pauseButton->label("⏸");
    grid->setPaused(false);
    updateTimer();
}

GameWindow::~GameWindow()
{
    Fl::remove_timeout(timerCallback, this);
}