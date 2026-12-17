#include <array>
#include "gameboard.h"
#include <vector>

//move certain functions to display,checks,utils.
Gameboard::gameBoard_t Gameboard::generateBoard(){
    static Gameboard::gameBoard_t gameboard{};
    return gameboard;
}


void compressEmptyRows(const std::vector<int>& rows,Gameboard::gameBoard_t &board){
        //removes designated rows.
        for(auto& row:rows){
            for(int square=0;square<board[row].size();square++){
                board[row][square].first=0;
            }
        };
        //compresses removed rows
        for(int row=0;row<rows.size();row++){
            int curRow = rows[row];
            //shifts every row above down by one, including colour.
            while(curRow>=1){
                for(int square=0;square<board[0].size();square++){
                    if(board[curRow-1][square].first==1){
                        board[curRow][square].first=1;
                        board[curRow-1][square].first=0;
                        board[curRow][square].second=board[curRow-1][square].second;
                    }
                }
                curRow--;
            }
        }
};