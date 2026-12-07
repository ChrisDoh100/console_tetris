#pragma once
#include "pieces.h"
#include <array>
#include <vector>

class Gameboard{

    public:
        
        constexpr static int boardHeight{22},boardWidth{12};

        using gameBoard_t = std::array<std::array<std::pair<int,char>,Gameboard::boardWidth>,Gameboard::boardHeight>;

        static gameBoard_t generateBoard();

        gameBoard_t addMove(gameBoard_t& board,std::pair<std::array<Point,4>,char> piece);

        gameBoard_t removeMove(gameBoard_t& board,std::array<Point,4> piece);

        bool checkBoard(gameBoard_t& board);

        void printBoard(gameBoard_t& board,long long score);

        int playerMove();

        bool checkMove(gameBoard_t&board, std::array<Point,4> move,std::array<Point,4> oldpos);

        bool checkGameEnd(gameBoard_t& board, std::array<Point,4> position);
        
        std::vector<int> checkCompleteRows(gameBoard_t &board);

        gameBoard_t removeRows(gameBoard_t & board,std::vector<int> indices);

        gameBoard_t compressingEmptyRows(std::vector<int> indices,gameBoard_t & board,long long score);

        long long calculateScore(std::vector<int> rows);

};