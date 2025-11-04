#pragma once

#include "GomokuBoard.h"
#include <utility>
#include <unordered_map>

// Внешние переменные для символов игроков
extern char MY_SYMBOL;
extern char OPPONENT_SYMBOL;

class GomokuBot {
private:
    GomokuBoard board;
    int maxDepth;

    static std::unordered_map<size_t, int> stateCache;
    size_t getBoardHash() const;

    int evaluateBoard() const;
    int analyzeLine(int startRow, int startCol, int dr, int dc, int length) const;
    int minimax(int alpha, int beta, bool maximizingPlayer);

public:
    GomokuBot(const GomokuBoard& initialBoard, int depth = 3);
    std::pair<int, int> findBestMove();

    static void clearCache();
};