#pragma once
#include <array>
#include <vector>
#include "utils.h"

class Gameboard{

    public:
        
        constexpr static int boardHeight{22},boardWidth{12};

        using gameBoard_t = std::array<std::array<std::pair<int,char>,Gameboard::boardWidth>,Gameboard::boardHeight>;

        static gameBoard_t generateBoard();

        gameBoard_t addMove(gameBoard_t& board,const std::pair<std::array<Point,4>,char>& piece);

        gameBoard_t removeMove(gameBoard_t& board,const std::array<Point,4>& piece);

        void printBoard(const gameBoard_t& board,const long long& score);

        gameBoard_t removeRows(gameBoard_t & board,const std::vector<int>& indices);

        gameBoard_t compressEmptyRows(const std::vector<int>& indices,gameBoard_t & board,const long long& score);

};