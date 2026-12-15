#include <array>
#include "utils.h"
#include "gameboard.h"
#include <iostream>
#include <queue>
#include <vector>
#include "Cursor.h"

Gameboard::gameBoard_t Gameboard::generateBoard(){
    static Gameboard::gameBoard_t gameboard ={};
    return gameboard;
}

void Gameboard::addMove(Gameboard::gameBoard_t& board,const std::pair<std::array<Point,4>,char>& piece){
    for(auto& position:piece.first){
        board[position.x][position.y].first++;
        board[position.x][position.y].second=piece.second;

    }
}

void Gameboard::removeMove(Gameboard::gameBoard_t &board, const std::array<Point, 4>& piece){
    for(auto& position:piece){
        board[position.x][position.y].first--;
    }
}
void Gameboard::printBoard(const Gameboard::gameBoard_t& board,const long long score,const int level,const long long leveltime,std::queue<std::pair<std::array<Point,4>,char>> pieces){
    printGameControls();
    for(int row=0;row<board.size();row++){
        std::string row_structure="";
        setWinCursor(27, row);
        for(int square=0;square<board[0].size();square++){
            if((square==0 || square==11) && row<21){
                row_structure+=getColour('W');
            }
            else if(row==21){
                row_structure+=getColour('F');
            }else if(board[row][square].first==0){
                row_structure+=getColour('N');
            }else if(board[row][square].first==1){
                row_structure+=getColour(board[row][square].second);
            }
        }
        std::cout<<row_structure;
        std::cout<<"\n";
    }
    setWinCursor(18, 23);
    std::cout<<"Current Level: "<<level<<" Current Score: "<<score<<"\n";
    std::cout<<"\n\n";
    printFutureBlocks(pieces);
}
void Gameboard::removeandcompressEmptyRows(const std::vector<int>& rows,Gameboard::gameBoard_t &board,const long long score){
        //removes designated rows.
        for(auto& row:rows){
            for(int square=0;square<board[row].size();square++){
                board[row][square].first=0;
            }
        };
        //compresses removed rows
        for(int row=0;row<rows.size();row++){
            int curRow = rows[row];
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

void printGameControls(){
    setWinCursor((short)5,(short)3);
    std::cout<<"GAME CONTROLS: "<<"\n";
    std::array<std::string,6> instructions={"\u2193 Down","\u2190 Left",
                                            "\u2192 Right","/ Rotate Right",
                                            ". Rotate Left","Esc Ends The Game"};
    short instruction{0};
    for(int i=5;i<16;i+=2){
        setWinCursor(7, i);
        std::cout<<instructions[instruction]<<"\n";
        ++instruction;
    };
}
void printFutureBlocks(std::queue<std::pair<std::array<Point,4>,char>> pieces){
    setWinCursor(50, 3);
    std::cout<<"FUTURE BLOCKS: "<<"\n";
    long long k=5;
    setWinCursor(55, k);
    while(!pieces.empty()){
        auto nextpiece = pieces.front();
        pieces.pop();
        char colour = nextpiece.second;
        std::array<std::array<bool,7>,2> miniboard={};
        for(auto& position:nextpiece.first){
            miniboard[position.x][position.y-3]=true;
        }
        for(int row=0;row<2;row++){
            std::string row_structure = "";
            setWinCursor(55, k);
            for(int square=0;square<6;square++){
                if(miniboard[row][square]==1){
                    row_structure+=getFuturePieceColour(colour);
                }else{
                    row_structure+=" ";
                }
            }
            std::cout<<row_structure<<"\n";
            k++;
        }
        k++;
    };
}