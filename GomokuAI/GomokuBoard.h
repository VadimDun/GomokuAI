#pragma once

#include <vector>
#include <string>
#include <tuple>
#include <utility>
#include <iostream>

const int SIZE = 15;
const int SIZE_OF_FIELD = SIZE * SIZE;

class GomokuBoard {
private:
    char board[SIZE_OF_FIELD];
    std::vector<std::tuple<int, int, char>> moveHistory;
    int lastMoveRow, lastMoveCol;
    static const uint8_t NEIGHBOUR_RADIUS = 2;
    static const uint8_t ADD_RESTRICTION_RADIUS = 2;

    int getIndex(int row, int col) const;
    void updateRestrictions(int row, int col);
    bool hasNeighbors(int row, int col, int radius = NEIGHBOUR_RADIUS) const;

public:
    int restrictions[4]; // [min_r, min_c, max_r, max_c] - ограничивающий прямоугольник

    GomokuBoard();
    void initializeBoard();
    GomokuBoard(const GomokuBoard& other);

    bool makeMove(int row, int col, char player, bool isGame = true);
    bool undoMove();
    bool isWin(int row, int col, char player) const;
    bool isBoardFull() const;

    std::vector<std::pair<int, int>> getPossibleMoves() const;
    void printBoard(std::ostream& out) const;

    char getCell(int row, int col) const;
    int getSize() const;
    int getLastMoveRow() const;
    int getLastMoveCol() const;
};

// Функции для парсинга и форматирования ходов
std::pair<int, int> parseMove(const std::string& moveStr);
std::string formatMove(int row, int col);