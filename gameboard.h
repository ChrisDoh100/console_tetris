#pragma once
#include <array>
#include <queue>
#include <vector>
#include "utils.h"


//move addmove/removeMove/printboard/removeandcompress outside of gameboard class tbh.
void printGameControls();

void printFutureBlocks(std::queue<std::pair<std::array<Point,4>,char>> pieces);

class Gameboard{

    public:
        
        constexpr static int boardHeight{22},boardWidth{12};

        using gameBoard_t = std::array<std::array<std::pair<int,char>,Gameboard::boardWidth>,Gameboard::boardHeight>;

        static gameBoard_t generateBoard();

        void addMove(gameBoard_t& board,const std::pair<std::array<Point,4>,char>& piece);

        void removeMove(gameBoard_t& board,const std::array<Point,4>& piece);

        void printBoard(const gameBoard_t& board,const long long score,const int level,long long level_time,std::queue<std::pair<std::array<Point,4>,char>> pieces);

        void removeandcompressEmptyRows(const std::vector<int>& indices,gameBoard_t& board,const long long score);

};