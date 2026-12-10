#pragma once
#include "Board.h"

namespace rules {
template<class CellAt> // Благодаря этому Generator и Solver могут использовать одни и те же правила даже если работают с полем по-разному

bool canPlace(CellAt cell, int row, int col, int value) {
    for (int i = 0; i < Board::SIZE; ++i) {
        if ((i != col && cell(row, i) == value) || (i != row && cell(i, col) == value)) return false;
    }

    const int firstRow = Board::boxStart(row), firstCol = Board::boxStart(col);

    for (int r = firstRow; r < firstRow + Board::BOX_SIZE; ++r)
        for (int c = firstCol; c < firstCol + Board::BOX_SIZE; ++c)
            if ((r != row || c != col) && cell(r, c) == value) return false;
    return true;
}

}
