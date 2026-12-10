#include <array>
#include "utils.h"
#include "gameboard.h"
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
void Gameboard::printBoard(Gameboard::gameBoard_t& board,long long score){
    setWinCursor((short)0,(short)0);
    for(int i=0;i<board.size();i++){
        std::string row="";
        for(int j=0;j<board[0].size();j++){
            if((j==0 || j==11) && i<21){
                row+="\033[38;2;48;193;240m\xE2\x96\x88\033[0m";
            }
            else if(i==21){
                row+="\033[38;2;48;193;240m\xE2\x96\x88\033[0m";
            }else if(board[i][j].first==0){
                row+="\033[48;2;36;35;34m \033[0m";
            }else if(board[i][j].first==1){
                row+=getColour(board[i][j].second);
            }
        }
        std::cout<<row;
        std::cout<<"\n";
    }
    std::cout<<"\nCurrent Score: "<<score<<"\n";
    std::cout<<"\n\n";
}
//move
int Gameboard::playerMove(){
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

Gameboard::gameBoard_t Gameboard::removeRows(Gameboard::gameBoard_t &board,std::vector<int> indices){
    for(auto& c:indices){
        for(int i=0;i<board[c].size();i++){
            board[c][i].first=0;
        }
    }
    return board;
}

Gameboard::gameBoard_t Gameboard::compressEmptyRows(std::vector<int> indices,Gameboard::gameBoard_t &board,long long score){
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