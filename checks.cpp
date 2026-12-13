#include "gameboard.h"


bool checkMove(Gameboard::gameBoard_t &board, std::array<Point, 4> move,std::array<Point,4>oldpos){
    for(auto& c:move){
        if((c.x>=21 || c.y>=(Gameboard::boardWidth-1) || c.x<0 || c.y<=0)){
            return false;
        }else if(board[c.x][c.y].first==1){
            bool checker=false;
            for(auto& k:oldpos){
                if(k.x==c.x && k.y==c.y)checker=true;
            }
            if(!checker)return false;
        }
    }
    return true;
}

bool checkGameEnd(Gameboard::gameBoard_t &board, std::array<Point, 4> position){

    for(auto& c:position){
        if(board[c.x][c.y].first==1)return true;
    }
    return false;
}

std::vector<int> checkCompleteRows(Gameboard::gameBoard_t &board,long long& linescleared){
    std::vector<int> fullrows;
    for(int i=0;i<board.size();i++){
        bool complete=true;
        for(int j=1;j<board[0].size()-1;j++){
            if(board[i][j].first!=1)complete=false;
        }
        if(complete)fullrows.push_back(i);
    }
    linescleared+=fullrows.size();
    return fullrows;
};
