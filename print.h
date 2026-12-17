#pragma once
#include "gameboard.h"
#include "utils.h"


void printBoard(const Gameboard::gameBoard_t& board,GameProgress& user,std::queue<std::pair<std::array<Point,4>,char>> pieces);

void printGameControls();

void printFutureBlocks(std::queue<std::pair<std::array<Point, 4>, char>> pieces);