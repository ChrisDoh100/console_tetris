#include <array>
#include "gameboard.h"
#include "pieces.h"
#include <iostream>
#include <vector>
#include <conio.h>
#include "Cursor.h"
#include <Windows.h>




std::array<std::array<int,10>,20> Gameboard::generateBoard(){
    std::array<std::array<int,10>,20> gameboard ={};
    return gameboard;
}

std::array<std::array<int,10>,20> Gameboard::addMove(std::array<std::array<int,10>,20>& board,std::array<Point,4> piece){
    constexpr int width{9};
    for(auto& position:piece){
        board[position.x][position.y]++;
    }
    return board;
}

std::array<std::array<int,10>,20> Gameboard::removeMove(std::array<std::array<int, 10>, 20> &board, std::array<Point, 4> piece){
    for(auto& c:piece){
        board[c.x][c.y]--;
    }
    return board;
}
bool Gameboard::checkBoard(std::array<std::array<int,10>,20>& board){
    for(int i=0;i<board.size();i++){
        for(int j=0;j<board[0].size();j++){
            if(board[i][j]>1){
                return false;
            }
        }
    }
    return true;
}
void Gameboard::printBoard(std::array<std::array<int,10>,20>& board,long long score){
    setWinCursor((short)0,(short)0);
    for(int i=0;i<board.size();i++){
        for(int j=0;j<board[0].size();j++){
            if(board[i][j]==0){
                std::cout<<".";
            }else if(board[i][j]==1){
                std::cout<<(char)254;
            }
        }
        std::cout<<"\n";
    }
    std::cout<<"\nCurrent Score: "<<score<<"\n";
    std::cout<<"\n\n";
}
int Gameboard::playerMove(){
    //need to add an escape sequence/character.
    int key = _getch();
    if(key==224 || key==0){
        switch(_getch()){
            case 80: 
                std::cout<<"Down"<<std::endl;
                return 0;
            case 75:
                std::cout<<"Left"<<std::endl;
                return -1;
            case 77:
                std::cout<<"Right"<<std::endl;
                return 1;
            case 72:    
                std::cout<<"Rotate"<<std::endl;
                return 3;
            default:
                std::cout<<"Four"<<std::endl;
                return 4;
        }
    }else if(key==27){
        std::cout<<"Escape"<<std::endl;
        return 2;
    };
    
    std::cout<<"Four"<<std::endl;
    return 4;
};

bool Gameboard::checkMove(std::array<std::array<int, 10>, 20> &board, std::array<Point, 4> move,std::array<Point,4>oldpos){
    for(auto& c:move){
        if((c.x>=20 || c.y>=10 || c.y<0 || c.x<0)){
            return false;
        }else if(board[c.x][c.y]==1){
            bool checker=false;
            for(auto& k:oldpos){
                if(k.x==c.x && k.y==c.y)checker=true;
            }
            if(!checker)return false;
        }
    }
    return true;
}

bool Gameboard::checkGameEnd(std::array<std::array<int, 10>, 20> &board, std::array<Point, 4> position){

    for(auto& c:position){
        if(board[c.x][c.y]==1)return true;
    }
    return false;
}

std::vector<int> Gameboard::checkCompleteRows(std::array<std::array<int,10>,20> &board){
    std::vector<int> fullrows;
    for(int i=0;i<board.size();i++){
        bool complete=true;
        for(int j=0;j<board[0].size();j++){
            if(board[i][j]!=1)complete=false;
        }
        if(complete)fullrows.push_back(i);
    }
    return fullrows;
};

std::array<std::array<int,10>,20> Gameboard::removeRows(std::vector<int> indices,std::array<std::array<int,10>,20> &board){
    for(auto& c:indices){
        for(int i=0;i<board[c].size();i++){
            board[c][i]=0;
        }
    }
    return board;
}

std::array<std::array<int,10>,20> Gameboard::compressingEmptyRows(std::vector<int> indices,std::array<std::array<int,10>,20> & board,long long score){
        for(int i=0;i<indices.size();i++){
            int position = indices[i];
            while(position>=1){
                for(int j=0;j<board[0].size();j++){
                    if(board[position-1][j]==1){
                        board[position][j]=1;
                        board[position-1][j]=0;
                    }
                }
                position--;
            }
            printBoard(board,score);
        }
        return board;
};

long long Gameboard::calculateScore(std::vector<int> completedRows){
    long long score{0};
    long long rows=completedRows.size();
    switch (rows){
        case 1:
            score+=40;
            break;
        case 2:
            score+=100;
            break;
        case 3:
            score+=300;
            break;
        case 4:
            score+=400;
            break;
        
        default:
            score+=0;
            break;
    }
    return score;

};