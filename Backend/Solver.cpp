#include "Solver.h"
#include "Rules.h"

bool Solver::isValidMove(const Board& board, int row, int col, int value) const {
    return Board::isValidPosition(row, col) && Board::isDigit(value) && board.getCell(row, col) == Board::EMPTY && rules::canPlace([&](int r, int c) { return board.getCell(r, c); }, row, col, value);
}

bool Solver::isBoardValid(const Board& board) const {
    for (int r = 0; r < Board::SIZE; ++r)
        for (int c = 0; c < Board::SIZE; ++c) {
            int value = board.getCell(r, c);
            if (value != Board::EMPTY && !rules::canPlace([&](int i, int j) { return board.getCell(i, j); }, r, c, value)) return false;
        }
    return true;
}

int Solver::search(Board& board, int limit, bool keepSolution) const {
    for (int r = 0; r < Board::SIZE; ++r)
        for (int c = 0; c < Board::SIZE; ++c) {
            if (board.getCell(r, c) != Board::EMPTY)
                continue;
            int count = 0; // счетчик решений
            // limit - ограничение колва решений (2)
            for (int value = Board::MIN_DIGIT; value <= Board::MAX_DIGIT; ++value) {
                if (!isValidMove(board, r, c, value) || !board.setCell(r, c, value))
                    continue; // попытка записать значение в клетку
                count += search(board, limit - count, keepSolution);
                if (keepSolution && count > 0) 
                    return count;
                board.setCell(r, c, Board::EMPTY);
                if (count >= limit) 
                    return count;
            }
            return count;
        }
    return 1;
}

bool Solver::solve(Board& board) const {
    return isBoardValid(board) && search(board, 1, true) == 1;
}

int Solver::countSolutions(Board board, int limit) {
    return limit > 0 && isBoardValid(board) ? search(board, limit, false) : 0;
}
