#ifndef BOARD_H
#define BOARD_H

#include <array>
#include <bitset>

class Board {
public:
    static constexpr int BOX_SIZE = 3;
    static constexpr int SIZE = BOX_SIZE * BOX_SIZE;
    static constexpr int CELL_COUNT = SIZE * SIZE;
    static constexpr int EMPTY = 0;
    static constexpr int MIN_DIGIT = 1;
    static constexpr int MAX_DIGIT = SIZE;
    static bool isValidPosition(int row, int col);
    static bool isDigit(int value) { return value >= MIN_DIGIT && value <= MAX_DIGIT; }
    static constexpr int boxStart(int index) { return index / BOX_SIZE * BOX_SIZE; } // размер доски (9x9)
    using Grid = std::array<std::array<int, SIZE>, SIZE>;
    using Notes = std::bitset<SIZE + 1>;

    Board(); // создает поле по умолчяанию(пустое)

    int getCell(int row, int col) const; // возвращает значение клетки

    bool loadPuzzle(const Grid& puzzle); // // Загружает новую головоломку

    bool setCell(int row, int col, int value); // изменяет значение клетки игроком

    bool toggleNote(int row, int col, int value);
    bool hasNote(int row, int col, int value) const;
    void clearNotes(int row, int col);
    void clearAllNotes();

    bool isGiven(int row, int col) const; // проверяет, является ли клетка заданной

    bool isValidValue(int row, int col, int value) const;

    void clear(); // очищает доску, удаляя все значения клеток

    int getOriginalCell(int row, int col) const;
    void reset();

private:
    Grid cells; // текущее состояние игрового поля.
    Grid original; // исходные числа головоломки.
    std::array<std::array<Notes, SIZE>, SIZE> notes_{};

};

#endif