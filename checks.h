#pragma once
#include <array>
#include "gameboard.h"


bool checkMove(Gameboard::gameBoard_t& board, std::array<Point,4> move,std::array<Point,4> oldpos);


bool checkGameEnd(Gameboard::gameBoard_t& board, std::array<Point,4> position);


std::vector<int> checkCompleteRows(Gameboard::gameBoard_t &board,long long& linescleared);


bool checkBoard(Gameboard::gameBoard_t& board);

bool checkplayer();