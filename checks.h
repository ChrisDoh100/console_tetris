#pragma once
#include <array>
#include "gameboard.h"


bool checkMove(Gameboard::gameBoard_t& board, std::pair<std::array<Point,4>,char>& move,std::pair<std::array<Point,4>,char>& oldpos);


bool checkGameEnd(Gameboard::gameBoard_t& board, std::pair<std::array<Point,4>,char>& position);


std::vector<int> checkCompleteRows(Gameboard::gameBoard_t &board,int& linescleared);


bool checkBoard(Gameboard::gameBoard_t& board);

bool checkplayer();