#pragma once
#include <vector>
#include <string>
#include <tuple>
#include <iostream>

const uint8_t SIZE = 15;
const uint8_t SIZE_OF_FIELD = SIZE * SIZE;

class GomokuBoard {
private:
    char board[SIZE_OF_FIELD];
    std::vector<std::tuple<uint8_t, uint8_t, char>> moveHistory;
    uint8_t lastMoveRow, lastMoveCol;

    inline uint8_t getIndex(uint8_t row, uint8_t col) const;
    void initializeBoard();

public:
    GomokuBoard();
    GomokuBoard(const GomokuBoard& other);

    bool makeMove(uint8_t row, uint8_t col, char player);
    bool undoMove();
    bool isWin(uint8_t row, uint8_t col, char player) const;
    bool isBoardFull() const;

    std::vector<std::pair<uint8_t, uint8_t>> getPossibleMoves() const;
    void printBoard(std::ostream& out) const;

    char getCell(uint8_t row, uint8_t col) const;
    uint8_t getSize() const;
    uint8_t getLastMoveRow() const;
    uint8_t getLastMoveCol() const;
};

// Функции для парсинга и форматирования ходов
std::pair<uint8_t, uint8_t> parseMove(const std::string& moveStr);
std::string formatMove(uint8_t row, uint8_t col);