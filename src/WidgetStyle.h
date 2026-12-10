#pragma once
#include "constants.h"
#include <FL/Fl_Button.H>
namespace ui {
inline void styleButton(Fl_Button* button, const Theme& t) {
    button->color(t.buttonBg);
    button->labelcolor(t.buttonText);
    button->selection_color(t.selectionBg);
}
inline void setupButton(Fl_Button* button, int fontSize, bool downBox = true) {
    button->labelsize(fontSize);
    button->box(FL_ROUNDED_BOX);
    if (downBox) button->down_box(FL_ROUNDED_BOX);
}
}
