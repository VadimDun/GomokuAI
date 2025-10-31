#include "GomokuBot.h"
#include <limits>
#include <algorithm>

GomokuBot::GomokuBot(const GomokuBoard& initialBoard, char mySym, char oppSym, int depth)
    : board(initialBoard), mySymbol(mySym), opponentSymbol(oppSym), maxDepth(depth) {
}

int GomokuBot::evaluateBoard() const {
    int score = 0;

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            if (board.getCell(i, j) != '.') {
                score += evaluatePosition(i, j);
            }
        }
    }

    return score;
}

int GomokuBot::evaluatePosition(int row, int col) const {
    char player = board.getCell(row, col);
    int score = 0;
    bool isMyPiece = (player == mySymbol);

    int directions[4][2] = { {1, 0}, {0, 1}, {1, 1}, {1, -1} };

    for (int d = 0; d < 4; d++) {
        int dr = directions[d][0];
        int dc = directions[d][1];

        // Проверяем линии длиной 5
        for (int start = -4; start <= 0; start++) {
            int countMy = 0, countOpponent = 0, countEmpty = 0;
            bool valid = true;

            for (int k = 0; k < 5; k++) {
                int r = row + (start + k) * dr;
                int c = col + (start + k) * dc;

                if (r < 0 || r >= SIZE || c < 0 || c >= SIZE) {
                    valid = false;
                    break;
                }

                char cell = board.getCell(r, c);
                if (cell == mySymbol) countMy++;
                else if (cell == opponentSymbol) countOpponent++;
                else countEmpty++;
            }

            if (!valid) continue;

            if (countOpponent == 0) {
                // Только мои фишки или пустые
                if (countMy == 5) score += 100000;
                else if (countMy == 4 && countEmpty == 1) score += 10000;
                else if (countMy == 3 && countEmpty == 2) score += 1000;
                else if (countMy == 2 && countEmpty == 3) score += 100;
            }
            else if (countMy == 0) {
                // Только фишки противника
                if (countOpponent == 5) score -= 100000;
                else if (countOpponent == 4 && countEmpty == 1) score -= 10000;
                else if (countOpponent == 3 && countEmpty == 2) score -= 1000;
                else if (countOpponent == 2 && countEmpty == 3) score -= 100;
            }
        }
    }

    return isMyPiece ? score : -score;
}

int GomokuBot::minimax(int depth, int alpha, int beta, bool maximizingPlayer) {
    // Проверка терминальных состояний
    int lastRow = board.getLastMoveRow();
    int lastCol = board.getLastMoveCol();

    if (lastRow != -1 && lastCol != -1) {
        char lastPlayer = maximizingPlayer ? opponentSymbol : mySymbol;
        if (board.isWin(lastRow, lastCol, lastPlayer)) {
            return maximizingPlayer ? -1000000 : 1000000;
        }
    }

    if (board.isBoardFull()) {
        return 0;
    }

    if (depth == 0) {
        return evaluateBoard();
    }

    auto possibleMoves = board.getPossibleMoves();

    if (maximizingPlayer) {
        int maxEval = std::numeric_limits<int>::min();
        for (const std::pair<uint8_t, uint8_t>& move : possibleMoves) {
            GomokuBoard newBoard = board;
            newBoard.makeMove(move.first, move.second, mySymbol);
            GomokuBot newBot(newBoard, mySymbol, opponentSymbol, maxDepth - 1);
            int eval = newBot.minimax(depth - 1, alpha, beta, false);
            maxEval = std::max(maxEval, eval);
            alpha = std::max(alpha, eval);
            if (beta <= alpha) {
                break; // Альфа-бета отсечение
            }
        }
        return maxEval;
    }
    else {
        int minEval = std::numeric_limits<int>::max();
        for (const auto& move : possibleMoves) {
            GomokuBoard newBoard = board;
            newBoard.makeMove(move.first, move.second, opponentSymbol);
            GomokuBot newBot(newBoard, mySymbol, opponentSymbol, maxDepth - 1);
            int eval = newBot.minimax(depth - 1, alpha, beta, true);
            minEval = std::min(minEval, eval);
            beta = std::min(beta, eval);
            if (beta <= alpha) {
                break; // Альфа-бета отсечение
            }
        }
        return minEval;
    }
}

std::pair<int, int> GomokuBot::findBestMove() {
    auto possibleMoves = board.getPossibleMoves();
    if (possibleMoves.empty()) {
        return { -1, -1 };
    }

    int bestValue = std::numeric_limits<int>::min();
    std::pair<int, int> bestMove = possibleMoves[0];

    for (const std::pair<uint8_t, uint8_t>& move : possibleMoves) {
        GomokuBoard newBoard = board;
        newBoard.makeMove(move.first, move.second, mySymbol);
        GomokuBot newBot(newBoard, mySymbol, opponentSymbol, maxDepth - 1);
        int moveValue = newBot.minimax(maxDepth - 1, std::numeric_limits<int>::min(),
            std::numeric_limits<int>::max(), false);

        if (moveValue > bestValue) {
            bestValue = moveValue;
            bestMove = move;
        }
    }

    return bestMove;
}