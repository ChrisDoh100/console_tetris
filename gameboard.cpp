#include <array>
#include "gameboard.h"
#include "pieces.h"
#include <iostream>
#include <vector>
#include <conio.h>
#include "Cursor.h"
#include <Windows.h>

std::array<std::array<int,Gameboard::boardWidth>,Gameboard::boardHeight> Gameboard::generateBoard(){
    static std::array<std::array<int,Gameboard::boardWidth>,Gameboard::boardHeight> gameboard ={};
    return gameboard;
}

std::array<std::array<int,Gameboard::boardWidth>,Gameboard::boardHeight> Gameboard::addMove(std::array<std::array<int,Gameboard::boardWidth>,Gameboard::boardHeight>& board,std::array<Point,4> piece){
    for(auto& position:piece){
        board[position.x][position.y]++;
    }
    return board;
}

std::array<std::array<int,Gameboard::boardWidth>,Gameboard::boardHeight> Gameboard::removeMove(std::array<std::array<int, Gameboard::boardWidth>, Gameboard::boardHeight> &board, std::array<Point, 4> piece){
    for(auto& c:piece){
        board[c.x][c.y]--;
    }
    return board;
}
bool Gameboard::checkBoard(std::array<std::array<int,Gameboard::boardWidth>,Gameboard::boardHeight>& board){
    for(int i=1;i<board.size();i++){
        for(int j=0;j<board[0].size()-1;j++){
            if(board[i][j]>1){
                return false;
            }
        }
    }
    return true;
}
void Gameboard::printBoard(std::array<std::array<int,Gameboard::boardWidth>,Gameboard::boardHeight>& board,long long score){
    setWinCursor((short)0,(short)0);
    for(int i=0;i<board.size();i++){
        for(int j=0;j<board[0].size();j++){
            if((j==0 || j==11) && i<21){
                std::cout<<"\xE2\x96\x88";
            }
            else if(i==21){
                std::cout<<"\xE2\x96\x80";
            }else if(board[i][j]==0){
                std::cout<<" ";
            }else if(board[i][j]==1){
                std::cout<<"#";
            }
        }
        std::cout<<"\n";
    }
    std::cout<<"\nCurrent Score: "<<score<<"\n";
    std::cout<<"\n\n";
}
//move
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
            default:
                std::cout<<"Five"<<std::endl;
                return 5;
        }
    }else{
        switch(key){
            case 27:
            std::cout<<"Escape"<<std::endl;
            return 2;
            case 47:
            std::cout<<"RotateRight"<<std::endl;
            return 3;
            case 46:
            std::cout<<"RotateLeft"<<std::endl;
            return 4;
            default:
                return 5;
        }
    };
    return 5;
};

bool Gameboard::checkMove(std::array<std::array<int, Gameboard::boardWidth>, Gameboard::boardHeight> &board, std::array<Point, 4> move,std::array<Point,4>oldpos){
    for(auto& c:move){
        std::cout<<c.x<<" "<<c.y<<" "<<Gameboard::boardWidth<<"\n";
        if((c.x>=21 || c.y>=(Gameboard::boardWidth-1) || c.x<0 || c.y<=0)){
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

bool Gameboard::checkGameEnd(std::array<std::array<int, Gameboard::boardWidth>, Gameboard::boardHeight> &board, std::array<Point, 4> position){

    for(auto& c:position){
        if(board[c.x][c.y]==1)return true;
    }
    return false;
}

std::vector<int> Gameboard::checkCompleteRows(std::array<std::array<int,Gameboard::boardWidth>,Gameboard::boardHeight> &board){
    std::vector<int> fullrows;
    for(int i=0;i<board.size();i++){
        bool complete=true;
        for(int j=1;j<board[0].size()-1;j++){
            if(board[i][j]!=1)complete=false;
        }
        if(complete)fullrows.push_back(i);
    }
    return fullrows;
};

std::array<std::array<int,Gameboard::boardWidth>,Gameboard::boardHeight> Gameboard::removeRows(std::vector<int> indices,std::array<std::array<int,Gameboard::boardWidth>,Gameboard::boardHeight> &board){
    for(auto& c:indices){
        for(int i=0;i<board[c].size();i++){
            board[c][i]=0;
        }
    }
    return board;
}

std::array<std::array<int,Gameboard::boardWidth>,Gameboard::boardHeight> Gameboard::compressingEmptyRows(std::vector<int> indices,std::array<std::array<int,Gameboard::boardWidth>,Gameboard::boardHeight> & board,long long score){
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
//move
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
            break;
    }
    return score;

};