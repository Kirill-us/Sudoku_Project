#pragma once
#include <FL/Fl_Group.H>
#include <functional>
#include <string>
#include <vector>
#include <map>
#include "HoverButton.h"
#include "Board.h"
#include "WidgetStyle.h"

class DigitPad : public Fl_Group
{
public:
    std::function<void(int)> onDigit;

    DigitPad(int x, int y, int w, int h) : Fl_Group(x, y, w, h)
    {
        constexpr int n = Board::SIZE;
        int bw = w / n;
        int bh = h;
        for (int i = 1; i <= n; ++i)
        {
            auto *b = new HoverButton(x + (i - 1) * bw, y, bw, bh, nullptr);
            b->copy_label(std::to_string(i).c_str());
            ui::setupButton(b, bh / 2);

            b->callback([](Fl_Widget *w, void *d)
                        {
                auto *self = static_cast<DigitPad*>(d);
                int v = self->digits_[w];
                if (self->onDigit) self->onDigit(v); }, this);

            digits_[b] = i;
            buttons_.push_back(b);
        }
        end();
    }

    void applyTheme(Fl_Color bg, Fl_Color fg, Fl_Color sel)
    {
        for (auto *b : buttons_)
        {
            b->color(bg);
            b->labelcolor(fg);
            b->selection_color(sel);
            b->redraw();
        }
    }

private:
    std::vector<HoverButton *> buttons_;
    std::map<Fl_Widget *, int> digits_;
};