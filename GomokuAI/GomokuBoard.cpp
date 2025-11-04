#include "GomokuBoard.h"
#include <algorithm>
#include <sstream>

inline int GomokuBoard::getIndex(int row, int col) const {
    return row * SIZE + col;
}

GomokuBoard::GomokuBoard() {
    initializeBoard();
    lastMoveRow = -1;
    lastMoveCol = -1;
    // Инициализируем ограничивающий прямоугольник (вся доска)
    restrictions[0] = 0;     // min_r
    restrictions[1] = 0;     // min_c
    restrictions[2] = SIZE - 1; // max_r
    restrictions[3] = SIZE - 1; // max_c
}

void GomokuBoard::initializeBoard() {
    for (int i = 0; i < SIZE_OF_FIELD; i++) {
        board[i] = '.';
    }
}

GomokuBoard::GomokuBoard(const GomokuBoard& other) {
    for (int i = 0; i < SIZE_OF_FIELD; i++) {
        board[i] = other.board[i];
    }
    moveHistory = other.moveHistory;
    lastMoveRow = other.lastMoveRow;
    lastMoveCol = other.lastMoveCol;
    for (int i = 0; i < 4; i++) {
        restrictions[i] = other.restrictions[i];
    }
}

void GomokuBoard::updateRestrictions(int row, int col) {
    // Обновляем ограничивающий прямоугольник
    restrictions[0] = std::min(restrictions[0], row); // min_r
    restrictions[1] = std::min(restrictions[1], col); // min_c
    restrictions[2] = std::max(restrictions[2], row); // max_r
    restrictions[3] = std::max(restrictions[3], col); // max_c
}

bool GomokuBoard::hasNeighbors(int row, int col, int radius) const {
    for (int i = std::max(0, row - radius); i <= std::min(SIZE - 1, row + radius); i++) {
        for (int j = std::max(0, col - radius); j <= std::min(SIZE - 1, col + radius); j++) {
            if (i == row && j == col) continue;
            if (board[getIndex(i, j)] != '.') {
                return true;
            }
        }
    }
    return false;
}

bool GomokuBoard::makeMove(int row, int col, char player) {
    if (row >= 0 && row < SIZE && col >= 0 && col < SIZE && board[getIndex(row, col)] == '.') {
        board[getIndex(row, col)] = player;
        moveHistory.push_back(std::make_tuple(row, col, player));
        lastMoveRow = row;
        lastMoveCol = col;
        updateRestrictions(row, col);
        return true;
    }
    return false;
}

bool GomokuBoard::undoMove() {
    if (!moveHistory.empty()) {
        std::tuple<int, int, char> lastMove = moveHistory.back();
        int row = std::get<0>(lastMove);
        int col = std::get<1>(lastMove);
        board[getIndex(row, col)] = '.';
        moveHistory.pop_back();

        if (!moveHistory.empty()) {
            std::tuple<int, int, char> prevMove = moveHistory.back();
            lastMoveRow = std::get<0>(prevMove);
            lastMoveCol = std::get<1>(prevMove);

            // Пересчитываем ограничивающий прямоугольник
            restrictions[0] = SIZE; restrictions[1] = SIZE;
            restrictions[2] = 0; restrictions[3] = 0;
            for (const std::tuple<int, int, char>& move : moveHistory) {
                int r = std::get<0>(move);
                int c = std::get<1>(move);
                updateRestrictions(r, c);
            }
        }
        else {
            lastMoveRow = -1;
            lastMoveCol = -1;
            restrictions[0] = 0; restrictions[1] = 0;
            restrictions[2] = SIZE - 1; restrictions[3] = SIZE - 1;
        }
        return true;
    }
    return false;
}

bool GomokuBoard::isWin(int row, int col, char player) const {
    if (row == -1 || col == -1) return false;

    int directions[4][2][2] = {
        {{0, 1}, {0, -1}},   // horizontal
        {{1, 0}, {-1, 0}},   // vertical
        {{1, 1}, {-1, -1}},  // diagonal /
        {{1, -1}, {-1, 1}}   // \ diagonal 
    };

    for (int i = 0; i < 4; i++) {
        int count = 1;

        for (int j = 0; j < 2; j++) {
            int dr = directions[i][j][0];
            int dc = directions[i][j][1];
            int r = row + dr;
            int c = col + dc;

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
}

std::vector<std::pair<int, int>> GomokuBoard::getPossibleMoves() const {
    std::vector<std::pair<int, int>> moves;

    // поиск в радиусе 2 клеток от ограничивающего прямоугольника
    int min_r = std::max(0, restrictions[0] - ADD_RESTRICTION_RADIUS);
    int min_c = std::max(0, restrictions[1] - ADD_RESTRICTION_RADIUS);
    int max_r = std::min(SIZE - 1, restrictions[2] + ADD_RESTRICTION_RADIUS);
    int max_c = std::min(SIZE - 1, restrictions[3] + ADD_RESTRICTION_RADIUS);

    for (int i = min_r; i <= max_r; i++) {
        for (int j = min_c; j <= max_c; j++) {
            if (board[getIndex(i, j)] == '.' && hasNeighbors(i, j)) {
                moves.push_back({ i, j });
            }
        }
    }

    // Если нет ходов в окрестности, добавляем центральные ходы
    if (moves.empty()) {
        //for (int i = 5; i < 10; i++) {
        //    for (int j = 5; j < 10; j++) {
        //        if (board[getIndex(i, j)] == '.') {
        //            moves.push_back({ i, j });
        //        }
        //    }
        //}
        moves.push_back({7, 7});
    }

    return moves;
}

void GomokuBoard::printBoard(std::ostream& out) const {
    out << "   ";
    for (char c = 'a'; c < 'p'; c++) {
        out << c << " ";
    }
    out << std::endl;

    for (int i = 0; i < SIZE; i++) {
        out << (i < 9 ? " " : "") << i + 1 << " ";
        for (int j = 0; j < SIZE; j++) {
            out << board[getIndex(i, j)] << " ";
        }
        out << std::endl;
    }
}

char GomokuBoard::getCell(int row, int col) const {
    return board[getIndex(row, col)];
}

int GomokuBoard::getSize() const {
    return SIZE;
}

int GomokuBoard::getLastMoveRow() const {
    return lastMoveRow;
}

int GomokuBoard::getLastMoveCol() const {
    return lastMoveCol;
}

// Реализации функций для парсинга и форматирования ходов
std::pair<int, int> parseMove(const std::string& moveStr) {
    if (moveStr.length() < 2 || moveStr == "u1") return { -1, -1 };

    char colChar = tolower(moveStr[0]);
    std::string rowStr = moveStr.substr(1);

    int col = colChar - 'a';
    int row;
    try {
        row = std::stoi(rowStr) - 1;
    }
    catch (...) {
        return { -1, -1 };
    }

    return { row, col };
}

std::string formatMove(int row, int col) {
    std::string move;
    move += char('a' + col);
    move += std::to_string(row + 1);
    return move;
}