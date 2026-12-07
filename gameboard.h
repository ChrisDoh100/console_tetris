#pragma once
#include "pieces.h"
#include <array>
#include <vector>

class Gameboard{

    public:
        constexpr static int boardHeight{22},boardWidth{12};

        static std::array<std::array<int,boardWidth>, boardHeight> generateBoard();

        std::array<std::array<int,boardWidth>,boardHeight> addMove(std::array<std::array<int,boardWidth>,boardHeight>& board,std::array<Point,4> piece);

        std::array<std::array<int,boardWidth>,boardHeight> removeMove(std::array<std::array<int,boardWidth>,boardHeight>& board,std::array<Point,4> piece);

        bool checkBoard(std::array<std::array<int,boardWidth>,boardHeight>& board);

        void printBoard(std::array<std::array<int,boardWidth>,boardHeight>& board,long long score);

        int playerMove();

        bool checkMove(std::array<std::array<int,boardWidth>,boardHeight>&board,std::array<Point,4> move,std::array<Point,4> oldpos);

        bool checkGameEnd(std::array<std::array<int,boardWidth>,boardHeight>& board, std::array<Point,4> position);
        
        std::vector<int> checkCompleteRows(std::array<std::array<int,boardWidth>,boardHeight> &board);

        std::array<std::array<int,boardWidth>,boardHeight> removeRows(std::vector<int> indices,std::array<std::array<int,boardWidth>,boardHeight> & board);

        std::array<std::array<int,boardWidth>,boardHeight> compressingEmptyRows(std::vector<int> indices,std::array<std::array<int,boardWidth>,boardHeight> & board,long long score);

        long long calculateScore(std::vector<int> rows);

};