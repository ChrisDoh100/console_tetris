#pragma once
#include <array>
#include <vector>
#include "utils.h"

class Gameboard{

    public:
        
        constexpr static int boardHeight{22},boardWidth{12};

        using gameBoard_t = std::array<std::array<std::pair<int,char>,Gameboard::boardWidth>,Gameboard::boardHeight>;

        static gameBoard_t generateBoard();

        gameBoard_t addMove(gameBoard_t& board,std::pair<std::array<Point,4>,char> piece);

        gameBoard_t removeMove(gameBoard_t& board,std::array<Point,4> piece);

        void printBoard(gameBoard_t& board,long long score);

        int playerMove();
        //checks.h?
        //std::vector<int> checkCompleteRows(gameBoard_t &board);

        gameBoard_t removeRows(gameBoard_t & board,std::vector<int> indices);

        gameBoard_t compressEmptyRows(std::vector<int> indices,gameBoard_t & board,long long score);
        //utils.h?
        long long calculateScore(std::vector<int> rows);

};