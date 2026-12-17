#include "gameboard.h"



void addMove(Gameboard::gameBoard_t& board,const std::pair<std::array<Point,4>,char>& piece){
    for(auto& position:piece.first){
        board[position.x][position.y].first++;
        board[position.x][position.y].second=piece.second;

    }
}

void removeMove(Gameboard::gameBoard_t &board, const std::pair<std::array<Point, 4>,char>& piece){
    for(auto& position:piece.first){
        board[position.x][position.y].first--;
    }
}
