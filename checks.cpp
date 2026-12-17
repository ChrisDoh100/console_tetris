#include "gameboard.h"
#include "display.h"
#include <iostream>

bool checkplayer(){
    //checks if the player wants to play again.
    char play;

    std::pair<int,int> screenSize = getScreenSize();

    std::string userQuestion ="Would you like to player another game?[Y/N]"; 

    setWinCursor((screenSize.first/2)-userQuestion.size()/2, screenSize.second/2);

    std::cout<<userQuestion<<"\n";

    std::cin>>play;

    if(play=='Y')return true;

    return false;

}
bool checkMove(Gameboard::gameBoard_t &board, std::pair<std::array<Point, 4>,char>& move,std::pair<std::array<Point,4>,char>&oldpos){
    //checks if a usermove violates any boundaries/points that are already occupied.
    for(auto& point:move.first){
        
        if((point.x>=(Gameboard::boardHeight-1) || point.y>=(Gameboard::boardWidth-1) || point.x<0 || point.y<=0)){
            return false;

        }else if(board[point.x][point.y].first==1){
            
            bool checker=false;
            
            for(auto& oldpoint:oldpos.first){
                if(oldpoint.x==point.x && oldpoint.y==point.y)checker=true;
            }
            
            if(!checker)return false;
        }
    }
    return true;
}

bool checkGameEnd(Gameboard::gameBoard_t &board, std::pair<std::array<Point, 4>,char>& position){
    //checks if the starting position is occupied->game ends if true.
    for(auto& point:position.first){
        if(board[point.x][point.y].first==1)return true;
    }
    return false;
};

std::vector<int> checkCompleteRows(Gameboard::gameBoard_t &board,int& linescleared){

    std::vector<int> fullrows;

    for(int row=0;row<board.size();row++){

        bool complete=true;

        for(int square=1;square<board[0].size()-1;square++){
            if(board[row][square].first!=1)complete=false;
        }

        if(complete)fullrows.push_back(row);
    }

    linescleared+=fullrows.size();
    return fullrows;
};
