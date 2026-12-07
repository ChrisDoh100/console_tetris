#include <array>
#include "gameboard.h"
#include "pieces.h"
#include <iostream>
#include <vector>
#include <conio.h>
#include "Cursor.h"
#include <Windows.h>

Gameboard::gameBoard_t Gameboard::generateBoard(){
    static Gameboard::gameBoard_t gameboard ={};
    return gameboard;
}

Gameboard::gameBoard_t Gameboard::addMove(Gameboard::gameBoard_t& board,std::pair<std::array<Point,4>,char> piece){
    for(auto& position:piece.first){
        board[position.x][position.y].first++;
        board[position.x][position.y].second=piece.second;

    }
    return board;
}

Gameboard::gameBoard_t Gameboard::removeMove(Gameboard::gameBoard_t &board, std::array<Point, 4> piece){
    for(auto& c:piece){
        board[c.x][c.y].first--;
    }
    return board;
}
bool Gameboard::checkBoard(Gameboard::gameBoard_t& board){
    for(int i=1;i<board.size();i++){
        for(int j=0;j<board[0].size()-1;j++){
            if(board[i][j].first>1){
                return false;
            }
        }
    }
    return true;
}
void Gameboard::printBoard(Gameboard::gameBoard_t& board,long long score){
    setWinCursor((short)0,(short)0);
    for(int i=0;i<board.size();i++){
        std::string row="";
        for(int j=0;j<board[0].size();j++){
            if((j==0 || j==11) && i<21){
                row+="\xE2\x96\x88";
            }
            else if(i==21){
                row+="\xE2\x96\x80";
            }else if(board[i][j].first==0){
                row+=" ";
            }else if(board[i][j].first==1){
                if(board[i][j].second=='O'){
                    row+="\033[31m#\033[0m";
                }else{
                    row+="#";
                }
            }
        }
        std::cout<<row;
        std::cout<<"\n";
    }
    std::cout<<"\nCurrent Score: "<<score<<"\n";
    std::cout<<"Y\033[31m#\033[0m\n";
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

bool Gameboard::checkMove(Gameboard::gameBoard_t &board, std::array<Point, 4> move,std::array<Point,4>oldpos){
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

bool Gameboard::checkGameEnd(Gameboard::gameBoard_t &board, std::array<Point, 4> position){

    for(auto& c:position){
        if(board[c.x][c.y].first==1)return true;
    }
    return false;
}

std::vector<int> Gameboard::checkCompleteRows(Gameboard::gameBoard_t &board){
    std::vector<int> fullrows;
    for(int i=0;i<board.size();i++){
        bool complete=true;
        for(int j=1;j<board[0].size()-1;j++){
            if(board[i][j].first!=1)complete=false;
        }
        if(complete)fullrows.push_back(i);
    }
    return fullrows;
};

Gameboard::gameBoard_t Gameboard::removeRows(Gameboard::gameBoard_t &board,std::vector<int> indices){
    for(auto& c:indices){
        for(int i=0;i<board[c].size();i++){
            board[c][i].first=0;
        }
    }
    return board;
}

Gameboard::gameBoard_t Gameboard::compressingEmptyRows(std::vector<int> indices,Gameboard::gameBoard_t &board,long long score){
        for(int i=0;i<indices.size();i++){
            int position = indices[i];
            while(position>=1){
                for(int j=0;j<board[0].size();j++){
                    if(board[position-1][j].first==1){
                        board[position][j].first=1;
                        board[position-1][j].first=0;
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