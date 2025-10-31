#pragma once
#include "GomokuBoard.h"
#include <utility>

class GomokuBot {
private:
    GomokuBoard board;
    char mySymbol;
    char opponentSymbol;
    int maxDepth;

    int evaluateBoard() const;
    int evaluatePosition(int row, int col) const;
    int minimax(int depth, int alpha, int beta, bool maximizingPlayer);

public:
    GomokuBot(const GomokuBoard& initialBoard, char mySym, char oppSym, int depth = 3);
    std::pair<int, int> findBestMove();
};