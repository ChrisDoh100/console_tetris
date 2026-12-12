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

Gameboard::gameBoard_t Gameboard::addMove(Gameboard::gameBoard_t& board,const std::pair<std::array<Point,4>,char>& piece){
    for(auto& position:piece.first){
        board[position.x][position.y].first++;
        board[position.x][position.y].second=piece.second;

    }
    return board;
}

Gameboard::gameBoard_t Gameboard::removeMove(Gameboard::gameBoard_t &board, const std::array<Point, 4>& piece){
    for(auto& c:piece){
        board[c.x][c.y].first--;
    }
    return board;
}
void Gameboard::printBoard(const Gameboard::gameBoard_t& board,const long long& score){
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
Gameboard::gameBoard_t Gameboard::removeandcompressEmptyRows(const std::vector<int>& indices,Gameboard::gameBoard_t &board,const long long& score){
        //removes designated rows.
        for(auto& c:indices){
            for(int i=0;i<board[c].size();i++){
                board[c][i].first=0;
            }
        };
        //compresses removed rows
        for(int i=0;i<indices.size();i++){
            int position = indices[i];
            while(position>=1){
                for(int j=0;j<board[0].size();j++){
                    if(board[position-1][j].first==1){
                        board[position][j].first=1;
                        board[position-1][j].first=0;
                        board[position][j].second=board[position-1][j].second;
                    }
                }
                position--;
            }
        }
        return board;
};