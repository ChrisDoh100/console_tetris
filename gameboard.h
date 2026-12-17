#pragma once
#include <array>
#include <queue>
#include <vector>
#include "utils.h"



class Gameboard{

    public:
        
        constexpr static int boardHeight{22},boardWidth{12};

        using gameBoard_t = std::array<std::array<std::pair<int,char>,Gameboard::boardWidth>,Gameboard::boardHeight>;

        static gameBoard_t generateBoard();
};

void compressEmptyRows(const std::vector<int>& indices,Gameboard::gameBoard_t& board);