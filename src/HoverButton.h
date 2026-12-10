#pragma once

#include <FL/Fl_Button.H>
#include <FL/Fl.H>
#include <FL/fl_draw.H>

class HoverButton : public Fl_Button
{
    bool hovered_ = false;

public:
    HoverButton(int x, int y, int w, int h, const char *l = 0)
        : Fl_Button(x, y, w, h, l)
    {
        box(FL_THIN_UP_BOX);
        down_box(FL_THIN_DOWN_BOX);
    }

    int handle(int event) override
    {
        switch (event)
        {
        case FL_ENTER:
            if (!hovered_)
            {
                hovered_ = true;
                redraw();
            }
            return 1;
        case FL_LEAVE:
            if (hovered_)
            {
                hovered_ = false;
                redraw();
            }
            return 1;
        }
        return Fl_Button::handle(event);
    }

    void draw() override
    {
        Fl_Color saved = color();
        if (hovered_ && active_r())
            Fl_Button::color(fl_lighter(saved));

        Fl_Button::draw();

        Fl_Button::color(saved);
    }
};