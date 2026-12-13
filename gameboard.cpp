#include <array>
#include "utils.h"
#include "gameboard.h"
#include <iostream>
#include <queue>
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
void Gameboard::printBoard(const Gameboard::gameBoard_t& board,const long long& score,const int& level,long long leveltime,std::queue<std::pair<std::array<Point,4>,char>> pieces){
    setWinCursor((short)5,(short)3);
    std::cout<<"GAME CONTROLS: "<<"\n";
    setWinCursor((short)7,(short)5);
    std::cout<<"\u2193 Down"<<"\n";
    setWinCursor((short)7,(short)7);
    std::cout<<"\u2190 Left"<<"\n";
    setWinCursor((short)7,(short)9);
    std::cout<<"\u2192 Right"<<"\n";
    setWinCursor((short)7,(short)11);
    std::cout<<"/ Rotate Right"<<"\n";
    setWinCursor((short)7,(short)13);
    std::cout<<". Rotate Left"<<"\n";
    setWinCursor((short)7,(short)15);
    std::cout<<"Esc Ends The Game"<<"\n";
    for(int i=0;i<board.size();i++){
        std::string row="";
        setWinCursor(27, i);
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
    setWinCursor(18, 23);
    std::cout<<"Current Level: "<<level<<" Current Score: "<<score<<"\n";
    std::cout<<"\n\n";
    setWinCursor(50, 3);
    std::cout<<"FUTURE BLOCKS: "<<"\n";
    long long k=5;
    setWinCursor(55, k);
    while(!pieces.empty()){
        auto nextpiece = pieces.front();
        pieces.pop();
        char colour = nextpiece.second;
        std::array<std::array<bool,7>,2> miniboard={};
        for(auto& f:nextpiece.first){
            miniboard[f.x][f.y-3]=true;
        }
        for(int i=0;i<2;i++){
            std::string row = "";
            setWinCursor(55, k);
            for(int j=0;j<6;j++){
                if(miniboard[i][j]==1){
                    row+=getColour(colour);
                }else{
                    row+=" ";
                }
            }
            std::cout<<row<<"\n";
            k++;
        }
        k++;
    };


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