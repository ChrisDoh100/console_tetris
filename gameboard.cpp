#include <array>
#include "utils.h"
#include "gameboard.h"
#include <iostream>
#include <queue>
#include <vector>
#include "display.h"
//move certain functions to display,checks,utils.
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
    std::pair<int,int> screen_size = getScreenSize();
    int Xcursorpos {static_cast<int>((static_cast<double>(screen_size.first)/5)*2)};
    int Ycursorpos {0};
    printGameControls();
    for(int row=0;row<board.size();row++){
        std::string row_structure{""};
        Ycursorpos=row;
        setWinCursor(Xcursorpos, Ycursorpos+1);

        for(int square=0;square<board[0].size();square++){
            if((square==0 || square==Gameboard::boardWidth-1) && row<Gameboard::boardHeight-1){
                row_structure+=getColour('W');
            }else if(row==21){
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
    setWinCursor(Xcursorpos-Gameboard::boardWidth, Ycursorpos+3);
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

void printGameControls(){
    std::pair<int,int> screen_size = getScreenSize();
    //shadowed variables
    int Xcursorpos {static_cast<int>((static_cast<double>(screen_size.first)/5))};
    int Ycursorpos {3};
    setWinCursor((short)Xcursorpos,(short)Ycursorpos++);
    std::cout<<"GAME CONTROLS: ";
    std::array<std::string,6> instructions={"\u2193 Down","\u2190 Left",
                                            "\u2192 Right","/ Rotate Right",
                                            ". Rotate Left","Esc Ends The Game"};
    Xcursorpos+=3;
    for(std::string& instruction:instructions){
        setWinCursor(Xcursorpos, Ycursorpos);
        std::cout<<instruction;
        Ycursorpos+=2;
    };
}
void printFutureBlocks(std::queue<std::pair<std::array<Point,4>,char>> pieces){
    std::pair<int,int> screen_size{getScreenSize()};
    //shadowed variables
    int Xcursorpos{static_cast<int>((static_cast<double>(screen_size.first)/5)*3)};
    int Ycursorpos{3};
    setWinCursor(Xcursorpos, Ycursorpos);
    std::cout<<"FUTURE BLOCKS: ";
    Ycursorpos+=2;
    Xcursorpos+=5;
    while(!pieces.empty()){
        auto nextpiece = pieces.front();
        pieces.pop();
        const char colour = nextpiece.second;
        std::array<std::array<bool,6>,2> miniboard={};
        for(auto& position:nextpiece.first){
            miniboard[position.x][position.y-3]=true;
        }
        for(int row=0;row<2;row++){
            std::string row_structure = "";
            setWinCursor(Xcursorpos, Ycursorpos++);
            for(int square=0;square<6;square++){
                if(miniboard[row][square]==1){
                    row_structure+=getFuturePieceColour(colour);
                }else{
                    row_structure+=" ";
                }
            }
            std::cout<<row_structure;
        }
        Ycursorpos++;
    };
}