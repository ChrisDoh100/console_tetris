#include "print.h"
#include "display.h"
#include <iostream>
#include "utils.h"



void printBoard(const Gameboard::gameBoard_t& board,GameProgress& user,std::queue<std::pair<std::array<Point,4>,char>> futurePieces){
    std::pair<int,int> screen_size{getScreenSize()};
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
    std::cout<<"Current Level: "<<user.level<<" Current Score: "<<user.score<<" Linescleared: "<<user.linesCleared<<"\n";
    std::cout<<"\n\n";
    printFutureBlocks(futurePieces);
}

void printGameControls(){
    std::pair<int,int> screen_size{getScreenSize()};
    //shadowed variables
    int Xcursorpos {static_cast<int>((static_cast<double>(screen_size.first)/5))};
    int Ycursorpos {3};
    setWinCursor((short)Xcursorpos,(short)Ycursorpos++);
    std::cout<<"GAME CONTROLS: ";
    std::array<std::string,6> instructions{"\u2193 Down","\u2190 Left",
                                            "\u2192 Right","/ Rotate Right",
                                            ". Rotate Left","Esc Ends The Game"};
    Xcursorpos+=3;
    for(std::string& instruction:instructions){
        setWinCursor(Xcursorpos, Ycursorpos);
        std::cout<<instruction;
        Ycursorpos+=2;
    };
}
void printFutureBlocks(std::queue<std::pair<std::array<Point,4>,char>> futurePieces){
    std::pair<int,int> screen_size{getScreenSize()};
    //shadowed variables
    //positioning future block section.
    int Xcursorpos{static_cast<int>((static_cast<double>(screen_size.first)/5)*3)};
    int Ycursorpos{3};
    setWinCursor(Xcursorpos, Ycursorpos);
    std::cout<<"FUTURE BLOCKS: ";
    Ycursorpos+=2;
    Xcursorpos+=5;
    while(!futurePieces.empty()){
        auto nextpiece{futurePieces.front()};
        futurePieces.pop();
        const char colour{nextpiece.second};
        //printing each piece to a mini 6x2 board.
        std::array<std::array<bool,6>,2> miniboard{};
        for(auto& position:nextpiece.first){
            //shifts point position of each position by 3
            miniboard[position.x][position.y-3]=true;
        }
        for(int row=0;row<2;row++){
            std::string row_structure{""};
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