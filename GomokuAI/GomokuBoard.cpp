#include "GomokuBoard.h"
#include <algorithm>
#include <sstream>

inline uint8_t GomokuBoard::getIndex(uint8_t row, uint8_t col) const {
    return row * SIZE + col;
}

GomokuBoard::GomokuBoard() {
    initializeBoard();
    lastMoveRow = -1;
    lastMoveCol = -1;
}

void GomokuBoard::initializeBoard() {
    for (uint8_t i = 0; i < SIZE_OF_FIELD; i++) {
        board[i] = '.';
    }
}

GomokuBoard::GomokuBoard(const GomokuBoard& other) {
    for (uint8_t i = 0; i < SIZE_OF_FIELD; i++) {
        board[i] = other.board[i];
    }
    moveHistory = other.moveHistory;
    lastMoveRow = other.lastMoveRow;
    lastMoveCol = other.lastMoveCol;
}

bool GomokuBoard::makeMove(uint8_t row, uint8_t col, char player) {
    if (row >= 0 && row < SIZE && col >= 0 && col < SIZE && board[getIndex(row, col)] == '.') {
        board[getIndex(row, col)] = player;
        moveHistory.push_back(std::make_tuple(row, col, player));
        lastMoveRow = row;
        lastMoveCol = col;
        return true;
    }
    return false;
}

bool GomokuBoard::undoMove() {
    if (!moveHistory.empty()) {
        std::tuple<uint8_t, uint8_t, char>& lastMove = moveHistory.back();
        uint8_t row = std::get<0>(lastMove);
        uint8_t col = std::get<1>(lastMove);
        board[getIndex(row, col)] = '.';
        moveHistory.pop_back();

        if (!moveHistory.empty()) {
            std::tuple<uint8_t, uint8_t, char>& prevMove = moveHistory.back();
            lastMoveRow = std::get<0>(prevMove);
            lastMoveCol = std::get<1>(prevMove);
        }
        else {
            lastMoveRow = -1;
            lastMoveCol = -1;
        }
        return true;
    }
    return false;
}

bool GomokuBoard::isWin(uint8_t row, uint8_t col, char player) const {
    if (row == -1 || col == -1) return false;

    uint8_t directions[4][2][2] = {
        {{0, 1}, {0, -1}},   // horizontal
        {{1, 0}, {-1, 0}},   // vertical
        {{1, 1}, {-1, -1}},  // diagonal /
        {{1, -1}, {-1, 1}}   // \ diagonal 
    };

    for (uint8_t i = 0; i < 4; i++) {
        uint8_t count = 1;

        for (uint8_t j = 0; j < 2; j++) {
            uint8_t dr = directions[i][j][0];
            uint8_t dc = directions[i][j][1];
            uint8_t r = row + dr;
            uint8_t c = col + dc;

            while (r >= 0 && r < SIZE && c >= 0 && c < SIZE && board[getIndex(r, c)] == player) {
                if (++count >= 5) {
                    return true;
                }
                r += dr;
                c += dc;
            }
        }
    }
    return false;
}

bool GomokuBoard::isBoardFull() const {
    return std::find(std::begin(board), std::end(board), '.') == std::end(board);
    //for (uint8_t i = 0; i < SIZE_OF_FIELD; i++) {
    //    if (board[i] == '.') {
    //        return false;
    //    }
    //}
    //return true;
}

std::vector<std::pair<uint8_t, uint8_t>> GomokuBoard::getPossibleMoves() const {
    std::vector<std::pair<uint8_t, uint8_t>> moves;

    // Если есть последний ход, ищем ходы только в окрестности существующих фишек
    if (lastMoveRow != -1) {
        for (uint8_t i = std::max(0, lastMoveRow - 2); i <= std::min(SIZE - 1, lastMoveRow + 2); i++) {
            for (uint8_t j = std::max(0, lastMoveCol - 2); j <= std::min(SIZE - 1, lastMoveCol + 2); j++) {
                if (board[getIndex(i, j)] == '.') {
                    moves.push_back({ i, j });
                }
            }
        }
    }

    // Если нет ходов в окрестности или их мало, добавляем случайные ходы
    if (moves.empty()) {
        for (uint8_t i = 0; i < SIZE; i++) {
            for (uint8_t j = 0; j < SIZE; j++) {
                if (board[getIndex(i, j)] == '.') {
                    moves.push_back({ i, j });
                }
            }
        }
    }

    return moves;
}

void GomokuBoard::printBoard(std::ostream& out) const {
    out << "   ";
    for (char c = 'a'; c < 'p'; c++) {
        out << c << " ";
    }
    out << std::endl;

    for (uint8_t i = 0; i < SIZE; i++) {
        out << (i < 9 ? " " : "") << i + 1 << " ";
        for (uint8_t j = 0; j < SIZE; j++) {
            out << board[getIndex(i, j)] << " ";
        }
        out << std::endl;
    }
}

char GomokuBoard::getCell(uint8_t row, uint8_t col) const {
    return board[getIndex(row, col)];
}

uint8_t GomokuBoard::getSize() const {
    return SIZE;
}

uint8_t GomokuBoard::getLastMoveRow() const {
    return lastMoveRow;
}

uint8_t GomokuBoard::getLastMoveCol() const {
    return lastMoveCol;
}

// Реализации функций для парсинга и форматирования ходов
std::pair<uint8_t, uint8_t> parseMove(const std::string& moveStr) {
    if (moveStr.length() < 2 || moveStr == "u1") return { -1, -1 };

    char colChar = tolower(moveStr[0]);
    std::string rowStr = moveStr.substr(1);

    uint8_t col = colChar - 'a';
    uint8_t row;
    try {
        row = std::stoi(rowStr) - 1;
    }
    catch (...) {
        return { -1, -1 };
    }

    return { row, col };
}

std::string formatMove(uint8_t row, uint8_t col) {
    std::string move;
    move += char('a' + col);
    move += std::to_string(row + 1);
    return move;
}