#include <iostream>
#include "GomokuBot.h"

int const DEPTH = 3;

int main(int argc, char* argv[]) {
    setlocale(LC_ALL, "ru");
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <0|1>" << std::endl;
        return 1;
    }

    int color = std::stoi(argv[1]);
    if (color != 0 && color != 1) {
        std::cerr << "Color must be 0 or 1" << std::endl;
        return 1;
    }

    GomokuBoard board;
    bool gameEnded = false;
    MY_SYMBOL = (color == 0) ? 'X' : 'O';
    OPPONENT_SYMBOL = (color == 0) ? 'O' : 'X';

    std::cout << "Start:" << std::endl;
    board.printBoard(std::cout);

    // первый ход - наш
    if (MY_SYMBOL == 'X') {
        GomokuBot bot(board, DEPTH);
        std::pair<int, int> best_move = bot.findBestMove();

        if (best_move.first != -1 && best_move.second != -1) {
            board.makeMove(best_move.first, best_move.second, MY_SYMBOL);
            std::string moveStr = formatMove(best_move.first, best_move.second);

            std::cerr << moveStr << std::endl;

            std::cout << "Bot moved: " << moveStr << std::endl;
            board.printBoard(std::cout);

            if (board.isWin(best_move.first, best_move.second, MY_SYMBOL)) {
                gameEnded = true;
                std::exit(0); // победа
            }
        }
    }

    std::string line;
    // игровой цикл
    while (std::getline(std::cin, line) && !gameEnded) {
        if (line.empty()) continue;

        // отмена хода
        if (line == "u1") {
            if (board.undoMove()) {
                std::cout << "Undo move" << std::endl;
                board.printBoard(std::cout);
            }
            continue;
        }

        std::pair<int, int> move = parseMove(line);
        if (move.first != -1 && move.second != -1) {
            if (board.makeMove(move.first, move.second, OPPONENT_SYMBOL)) {
                std::cout << "Opponent moved: " << line << std::endl;
                board.printBoard(std::cout);

                if (board.isWin(move.first, move.second, OPPONENT_SYMBOL)) {
                    std::exit(3); // поражение
                }
                if (board.isBoardFull()) {
                    std::exit(4); // ничья
                }

                // наш ход
                GomokuBot::clearCache();
                GomokuBot bot(board, DEPTH);
                std::pair<int, int> best_move_bot = bot.findBestMove();

                if (best_move_bot.first != -1 && best_move_bot.second != -1) {
                    board.makeMove(best_move_bot.first, best_move_bot.second, MY_SYMBOL);
                    std::string moveStr = formatMove(best_move_bot.first, best_move_bot.second);

                    std::cerr << moveStr << std::endl;

                    std::cout << "Bot moved: " << moveStr << std::endl;
                    board.printBoard(std::cout);

                    if (board.isWin(best_move_bot.first, best_move_bot.second, MY_SYMBOL)) {
                        std::exit(0); // победа
                    }
                    if (board.isBoardFull()) {
                        std::exit(4); // ничья
                    }
                }
            }
        }
    }

    return 0;
}