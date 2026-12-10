#include "sudoku_grid.h"
#include "GameController.h"
#include "constants.h"
#include <FL/fl_draw.H>

SudokuGrid::SudokuGrid(int x, int y, int w, int h)
    : Fl_Widget(x, y, w, h)
{
    set_visible_focus();
}

int SudokuGrid::cellSize() const
{
    return w() / Board::SIZE;
}

void SudokuGrid::cellFromMouse(int mx, int my, int &row, int &col) const
{
    int cs = cellSize();
    col = (mx - x()) / cs;
    row = (my - y()) / cs;
}

void SudokuGrid::draw()
{
    if (!controller)
        return;

    int cs = cellSize();
    if (isPaused)
    {
        const ui::Theme &t = ui::theme(ui::g_darkTheme);

        fl_color(t.gridBg);
        fl_rectf(x(), y(), w(), h());

        fl_font(FL_HELVETICA_BOLD, cs * 2 / 3);
        fl_color(t.textColor);
        fl_draw("ПАУЗА", x(), y(), w(), h(), FL_ALIGN_CENTER);

        return;
    }

    const ui::Theme &t = ui::theme(ui::g_darkTheme);

    // 1. Фон
    fl_color(t.gridBg);
    fl_rectf(x(), y(), w(), h());

    // 2. Подсветка одинаковых цифр (по клику)
    if (highlightedDigit != 0)
    {
        for (int i = 0; i < Board::SIZE; ++i)
            for (int j = 0; j < Board::SIZE; ++j)
                if (controller->getCell(i, j) == highlightedDigit)
                {
                    fl_color(t.selectedCell);
                    fl_rectf(x() + j * cs, y() + i * cs, cs, cs);
                }
    }

    // 3. Подсветка строки и столбца выбранной клетки
    if (selectedRow >= 0 && selectedCol >= 0)
    {
        fl_color(t.rowColHighlight);

        // вся строка
        fl_rectf(x(), y() + selectedRow * cs, w(), cs);

        // весь столбец
        fl_rectf(x() + selectedCol * cs, y(), cs, h());
    }

    // 3b. Сама выбранная клетка — поверх строки/столбца
    if (selectedRow >= 0 && selectedCol >= 0)
    {
        fl_color(t.selectedCell);
        fl_rectf(x() + selectedCol * cs, y() + selectedRow * cs, cs, cs);
    }

    // 4. Ошибки
    for (int i = 0; i < Board::SIZE; ++i)
        for (int j = 0; j < Board::SIZE; ++j)
            if (controller->isCellWrong(i, j))
            {
                fl_color(t.errorCell);
                fl_rectf(x() + j * cs, y() + i * cs, cs, cs);
            }

    // 5. Линии
    for (int i = 0; i <= Board::SIZE; ++i)
    {
        int thickness = (i % Board::BOX_SIZE == 0) ? 3 : 1;
        fl_line_style(FL_SOLID, thickness);
        fl_color(t.gridLines);
        int lx = x() + i * cs;
        int ly = y() + i * cs;
        fl_line(lx, y(), lx, y() + h());
        fl_line(x(), ly, x() + w(), ly);
    }
    fl_line_style(0);

    // 6. Цифры
    fl_font(FL_HELVETICA, cs * 2 / 3);
    for (int i = 0; i < Board::SIZE; ++i)
        for (int j = 0; j < Board::SIZE; ++j)
        {
            int cur = controller->getCell(i, j);
            if (cur != 0)
            {
                bool isGiven = controller->isGiven(i, j);
                fl_color(isGiven ? t.givenDigit : t.enteredDigit);
                char buf[2] = {char('0' + cur), 0};
                fl_draw(buf, x() + j * cs, y() + i * cs, cs, cs, FL_ALIGN_CENTER);
            }
        }

    // 7. Пометки карандаш
    for (int i = 0; i < Board::SIZE; ++i)
        for (int j = 0; j < Board::SIZE; ++j)
        {
            if (controller->getCell(i, j) != 0)
                continue;

            int cw = cs / Board::BOX_SIZE;
            int ch = cs / Board::BOX_SIZE;
            fl_font(FL_HELVETICA, cs / 4);

            for (int n = 1; n <= Board::SIZE; ++n)
            {
                if (!controller->hasNote(i, j, n))
                    continue;

                int nr = (n - 1) / Board::BOX_SIZE;
                int nc = (n - 1) % Board::BOX_SIZE;

                int nx = x() + j * cs + nc * cw;
                int ny = y() + i * cs + nr * ch;

                fl_color(t.noteDigit);
                char buf[2] = {char('0' + n), 0};
                fl_draw(buf, nx, ny, cw, ch, FL_ALIGN_CENTER);
            }
        }
}

int SudokuGrid::handle(int event)
{
    if (!controller)
        return Fl_Widget::handle(event);

    switch (event)
    {
    case FL_PUSH:
    {
        int mx = Fl::event_x();
        int my = Fl::event_y();
        if (mx < x() || mx >= x() + w() || my < y() || my >= y() + h())
            return 0;

        int r, c;
        cellFromMouse(mx, my, r, c);
        if (!Board::isValidPosition(r, c))
            return 0;

        selectedRow = r;
        selectedCol = c;
        highlightedDigit = controller->getCell(r, c);
        take_focus();
        notifyChanged();
        return 1;
    }

    case FL_KEYDOWN:
    {
        if (isPaused)
            return 0;

        if (selectedRow < 0 || selectedCol < 0)
            return 0;

        int key = Fl::event_key();

        if (key >= '1' && key <= '9')
        {
            setCurrentDigit(key - '0');
            return 1;
        }

        if (key == FL_BackSpace || key == FL_Delete)
        {
            setCurrentDigit(0);
            return 1;
        }

        return 0;
    }

    case FL_FOCUS:
    case FL_UNFOCUS:
        redraw();
        return 1;

    default:
        return Fl_Widget::handle(event);
    }
}

void SudokuGrid::setPaused(bool paused)
{
    isPaused = paused;
    redraw();
}

void SudokuGrid::setCurrentDigit(int d)
{
    if (!controller)
        return;
    if (selectedRow < 0 || selectedCol < 0)
        return;
    if (isPaused || (d != Board::EMPTY && !Board::isDigit(d)))
        return;

    if (d == 0)
    {
        controller->clearNotes(selectedRow, selectedCol);
        if (controller->clearCell(selectedRow, selectedCol))
        {
            highlightedDigit = 0;
            notifyChanged();
        }
        return;
    }

    if (noteMode_)
    {
        if (controller->toggleNote(selectedRow, selectedCol, d))
        {
            notifyChanged();
        }
        return;
    }

    if (controller->trySetCell(selectedRow, selectedCol, d))
    {
        highlightedDigit = d;
        notifyChanged();
    }
}

void SudokuGrid::clearAllNotes()
{
    if (controller) controller->clearAllNotes();
    redraw();
}
void SudokuGrid::notifyChanged() {
    redraw();
    if (onGridChanged) onGridChanged();
}
