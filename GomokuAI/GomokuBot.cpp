#include "GomokuBot.h"
#include <limits>
#include <algorithm>
#include <sstream>
#include <vector>
#include <functional>

// Определяем внешние переменные
char MY_SYMBOL;
char OPPONENT_SYMBOL;

// Инициализация статического члена
std::unordered_map<size_t, int> GomokuBot::stateCache;

size_t GomokuBot::getBoardHash() const {
    std::string boardState;
    boardState.reserve(SIZE_OF_FIELD + 1);

    // Собираем состояние доски в строку
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            boardState += board.getCell(i, j);
        }
    }
    boardState += MY_SYMBOL;

    // Используем std::hash для создания size_t хэша
    return std::hash<std::string>{}(boardState);
}

void GomokuBot::clearCache() {
    stateCache.clear();
}

GomokuBot::GomokuBot(const GomokuBoard& initialBoard, int depth)
    : board(initialBoard), maxDepth(depth) {
}

// Проходит length клеток из данной клетки в переданном направлении и оценивает
int GomokuBot::analyzeLine(int startRow, int startCol, int dr, int dc, int length) const {
    int score = 0;
    int countMy = 0, countOpponent = 0, countEmpty = 0;
    std::vector<int> emptyPositions;

    // Анализируем линию
    for (int k = 0; k < length; k++) {
        int r = startRow + k * dr;
        int c = startCol + k * dc;

        if (r >= SIZE || c < 0 || c >= SIZE || r < 0) {
            return 0; // Линия выходит за пределы доски
        }

        char cell = board.getCell(r, c);
        if (cell == MY_SYMBOL) {
            countMy++;
        }
        else if (cell == OPPONENT_SYMBOL) {
            countOpponent++;
        }
        else {
            countEmpty++;
            emptyPositions.push_back(k);
        }
    }

    // Не анализируем линии, где есть фишки обоих игроков
    if (countMy > 0 && countOpponent > 0) {
        return 0;
    }

    //// ОЦЕНКА НАШИХ УГРОЗ
    //if (countMy > 0) {
    //    if (countMy == 5) return 1000000;
    //    if (countMy == 4) {
    //        int emptyPos = emptyPositions[0];
    //        bool openBefore = (emptyPos > 0);
    //        bool openAfter = (emptyPos < length - 1);

    //        if (openBefore && openAfter) return 50000; // Открытая четверка
    //        else if (openBefore || openAfter) return 25000; // Полуоткрытая четверка
    //        else return 10000; // Закрытая четверка
    //    }
    //    if (countMy == 3) {
    //        if (emptyPositions[1] - emptyPositions[0] == 1) {
    //            return 5000; // Открытая тройка
    //        }
    //        return 1000; // Обычная тройка
    //    }
    //    if (countMy == 2) return 100;
    //    if (countMy == 1) return 10;
    //}

    //// ОЦЕНКА УГРОЗ ПРОТИВНИКА (ВАЖНО!)
    //if (countOpponent > 0) {
    //    if (countOpponent == 5) return -1000000;
    //    if (countOpponent == 4) {
    //        int emptyPos = emptyPositions[0];
    //        bool openBefore = (emptyPos > 0);
    //        bool openAfter = (emptyPos < length - 1);

    //        if (openBefore && openAfter) return -100000; // Открытая четверка противника
    //        else if (openBefore || openAfter) return -80000; // Полуоткрытая четверка
    //        else return -50000; // Закрытая четверка
    //    }
    //    if (countOpponent == 3) {
    //        if (emptyPositions.size() == 2 && emptyPositions[1] - emptyPositions[0] == 1) {
    //            return -20000; // Открытая тройка противника - опасно!
    //        }
    //        return -10000; // Обычная тройка противника
    //    }
    //    if (countOpponent == 2) return -200;
    //    if (countOpponent == 1) return -20;
    //}

       // ОЦЕНКА НАШИХ УГРОЗ
    if (countMy > 0) {
        if (countMy == 5) return 1000000;
        if (countMy == 4) {
            int emptyPos = emptyPositions[0];

            int before_r = startRow - dr;
            int before_c = startCol - dc;
            bool openBefore = (emptyPos == 0) ? true :
                (before_r >= 0 && before_c >= 0 && board.getCell(before_r, before_c) == '.');

            int after_r = startRow + length * dr;
            int after_c = startCol + length * dc;
            bool openAfter = (emptyPos == length - 1) ? true:
                (after_r < SIZE && after_c < SIZE && board.getCell(after_r, after_c) == '.');

            if (openBefore && openAfter) return 70000; // Открытая четверка
            else if (openBefore || openAfter) return 25000; // Полуоткрытая четверка
            else return 10000; // Закрытая четверка
        }
        if (countMy == 3) {
            // находятся ли пустые клетки на концах
            if ((emptyPositions[0] == 0 && (emptyPositions[1] == 1 || emptyPositions[1] == length - 1)) || (emptyPositions[0] == length - 2 && emptyPositions[1] == length - 1)) {
                int before_r = startRow - dr;
                int before_c = startCol - dc;
                bool openBefore = (emptyPositions[0] == 0) ? true :
                    (before_r >= 0 && before_c >= 0 && board.getCell(before_r, before_c) == '.');

                int after_r = startRow + length * dr;
                int after_c = startCol + length * dc;
                bool openAfter = (emptyPositions[1] == length - 1) ? true : 
                    (after_r < SIZE && after_c < SIZE && board.getCell(after_r, after_c) == '.');

                if (openBefore && openAfter) return 5000; // Открытая тройка
                else if (openBefore || openAfter) return 2000; // Полуоткрытая тройка
            }
            return 1000; // Обычная тройка
        }
        if (countMy == 2) return 100;
        if (countMy == 1) return 10;
    }

    // ОЦЕНКА УГРОЗ ПРОТИВНИКА (ВАЖНО!)
    if (countOpponent > 0) {
        if (countOpponent == 5) return -1000000;
        if (countOpponent == 4) {
            int emptyPos = emptyPositions[0];

            int before_r = startRow - dr;
            int before_c = startCol - dc;
            bool openBefore = (emptyPos == 0) ? true :
                (before_r >= 0 && before_c >= 0 && board.getCell(before_r, before_c) == '.');

            int after_r = startRow + length * dr;
            int after_c = startCol + length * dc;
            bool openAfter = (emptyPos == length - 1) ? true :
                (after_r < SIZE && after_c < SIZE && board.getCell(after_r, after_c) == '.');

            if (openBefore && openAfter) return -100000;  // Открытая четверка
            else if (openBefore || openAfter) return -80000; // Полуоткрытая четверка
            else return -50000; // Закрытая четверка
        }
        if (countOpponent == 3) {
            // находятся ли пустые клетки на концах
            if (emptyPositions[1] - emptyPositions[0] == 1) {
                int before_r = startRow - dr;
                int before_c = startCol - dc;
                bool openBefore = (emptyPositions[0] == 0) ? true :
                    (before_r >= 0 && before_c >= 0 && board.getCell(before_r, before_c) == '.');

                int after_r = startRow + length * dr;
                int after_c = startCol + length * dc;
                bool openAfter = (emptyPositions[1] == length - 1) ? true :
                    (after_r < SIZE && after_c < SIZE && board.getCell(after_r, after_c) == '.');

                if (openBefore && openAfter) return -30000; // Открытая тройка
                else if (openBefore || openAfter) return -15000; // Полуоткрытая тройка
            }
            return -10000; // Обычная тройка
        }
        if (countOpponent == 2) return -200;
        if (countOpponent == 1) return -20;
    }

    return 0;
}

int GomokuBot::evaluateBoard() const {
    size_t hash = getBoardHash();
    auto it = stateCache.find(hash);
    if (it != stateCache.end()) {
        return it->second;
    }

    int totalScore = 0;
    int directions[4][2] = { {0, 1}, {1, 0}, {1, 1}, {1, -1} };
    int line_len = 5;

    int min_r = std::max(board.restrictions[0] - 3, 0);
    int min_c = std::max(board.restrictions[1] - 3, 0);
    int max_r = board.restrictions[2];
    int max_c = board.restrictions[3];

    //for (int i = 0; i < SIZE; i++) {
    //    for (int j = 0; j < SIZE; j++) {
    for (int i = min_r; i < max_r; i++) {
        for (int j = min_c; j < max_c; j++) {
            for (int d = 0; d < 4; d++) {
                int dr = directions[d][0];
                int dc = directions[d][1];

                if (i <= SIZE - 5 * dr && j <= SIZE - 5 * dc && j >= 5 * -dc - 1) {
                    totalScore += analyzeLine(i, j, dr, dc, line_len);
                }
            }
        }
    }

    stateCache[hash] = totalScore;
    return totalScore;
}

int GomokuBot::minimax(int alpha, int beta, bool maximizingPlayer) {
    int lastRow = board.getLastMoveRow();
    int lastCol = board.getLastMoveCol();

    if (lastRow != -1 && lastCol != -1) {
        char lastPlayer = maximizingPlayer ? OPPONENT_SYMBOL : MY_SYMBOL;
        if (board.isWin(lastRow, lastCol, lastPlayer)) {
            if (lastPlayer == MY_SYMBOL) return 1000000 - maxDepth;
            else return -1000000 + maxDepth;
        }
    }

    if (board.isBoardFull()) return 0;
    if (maxDepth == 0) return evaluateBoard();

    std::vector<std::pair<int, int>> possibleMoves = board.getPossibleMoves();

    // делим ходы на срочные и обычные
    std::vector<std::pair<int, int>> urgentMoves;
    std::vector<std::pair<int, int>> normalMoves;

    for (const std::pair<int, int>& move : possibleMoves) {
        GomokuBoard winTest = board;
        winTest.makeMove(move.first, move.second, MY_SYMBOL);
        if (winTest.isWin(move.first, move.second, MY_SYMBOL)) {
            urgentMoves.push_back(move);
            continue;
        }

        GomokuBoard blockTest = board;
        blockTest.makeMove(move.first, move.second, OPPONENT_SYMBOL);
        if (blockTest.isWin(move.first, move.second, OPPONENT_SYMBOL)) {
            urgentMoves.push_back(move);
            continue;
        }

        normalMoves.push_back(move);
    }

    if (!urgentMoves.empty()) {
        possibleMoves = urgentMoves;
    }
    else {
        // Сортируем обычные ходы по перспективности
        std::vector<std::pair<std::pair<int, int>, int>> movesWithScore;
        for (const std::pair<int, int>& move : normalMoves) {
            GomokuBoard testBoard = board;
            testBoard.makeMove(move.first, move.second, maximizingPlayer ? MY_SYMBOL : OPPONENT_SYMBOL);
            int centerDist = abs(move.first - SIZE / 2) + abs(move.second - SIZE / 2);
            int quickScore = (SIZE * 2 - centerDist) * 10; // Предпочтение центру

            // Бонус за соседство с фишками
            for (int i = -1; i <= 1; i++) {
                for (int j = -1; j <= 1; j++) {
                    if (i == 0 && j == 0) continue;
                    int r = move.first + i;
                    int c = move.second + j;
                    if (r >= 0 && r < SIZE && c >= 0 && c < SIZE) {
                        if (board.getCell(r, c) == MY_SYMBOL) quickScore += 50;
                        else if (board.getCell(r, c) == OPPONENT_SYMBOL) quickScore += 25;
                    }
                }
            }

            movesWithScore.push_back({ move, quickScore });
        }

        std::sort(movesWithScore.begin(), movesWithScore.end(),
            [maximizingPlayer](const auto& a, const auto& b) {
                return maximizingPlayer ? (a.second > b.second) : (a.second < b.second);
            });

        possibleMoves.clear();
        for (const auto& item : movesWithScore) {
            possibleMoves.push_back(item.first);
        }
    }

    if (maximizingPlayer) {
        int maxEval = std::numeric_limits<int>::min();
        for (const std::pair<int, int>& move : possibleMoves) {
            GomokuBoard newBoard = board;
            newBoard.makeMove(move.first, move.second, MY_SYMBOL);
            GomokuBot newBot(newBoard, maxDepth - 1);
            int eval = newBot.minimax(alpha, beta, false);

            if (eval > maxEval) {
                maxEval = eval;
            }
            alpha = std::max(alpha, eval);
            if (beta <= alpha) break;
        }
        return maxEval;
    }
    else {
        int minEval = std::numeric_limits<int>::max();
        for (const std::pair<int, int>& move : possibleMoves) {
            GomokuBoard newBoard = board;
            newBoard.makeMove(move.first, move.second, OPPONENT_SYMBOL);
            GomokuBot newBot(newBoard, maxDepth - 1);
            int eval = newBot.minimax(alpha, beta, true);

            if (eval < minEval) {
                minEval = eval;
            }
            beta = std::min(beta, eval);
            if (beta <= alpha) break;
        }
        return minEval;
    }
}

std::pair<int, int> GomokuBot::findBestMove() {
    std::vector<std::pair<int, int>> possibleMoves = board.getPossibleMoves();
    if (possibleMoves.empty()) return { -1, -1 };

    for (const std::pair<int, int>& move : possibleMoves) {

        GomokuBoard testBoardWin = board;
        if (testBoardWin.makeMove(move.first, move.second, MY_SYMBOL)) {
            if (testBoardWin.isWin(move.first, move.second, MY_SYMBOL)) {
                std::cout << "WINNING MOVE FOUND: " << formatMove(move.first, move.second) << std::endl;
                return move;
            }
        }

        GomokuBoard testBoardLose = board; 
        if (testBoardLose.makeMove(move.first, move.second, OPPONENT_SYMBOL)) {
            if (testBoardLose.isWin(move.first, move.second, OPPONENT_SYMBOL)) {
                std::cout << "BLOCKING OPPONENT WIN: " << formatMove(move.first, move.second) << std::endl;
                return move;
            }
        }
    }

    int bestValue = std::numeric_limits<int>::min();
    std::pair<int, int> bestMove = possibleMoves[0];

    for (const std::pair<int, int>& move : possibleMoves) {
        GomokuBoard newBoard = board;
        newBoard.makeMove(move.first, move.second, MY_SYMBOL);
        GomokuBot newBot(newBoard, maxDepth - 1);
        int moveValue = newBot.minimax(std::numeric_limits<int>::min(),
            std::numeric_limits<int>::max(), false);

        if (moveValue > bestValue) {
            bestValue = moveValue;
            bestMove = move;
        }
    }

    std::cout << "SELECTED MOVE: " << formatMove(bestMove.first, bestMove.second)
        << " score: " << bestValue << std::endl;
    return bestMove;
}