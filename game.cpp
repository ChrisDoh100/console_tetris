#include "game.h"
#include "pieces.h"
#include "intro.h"
#include "utils.h"
#include "gameboard.h"


void rungame(){
    
    Gameboard gameboard;
    std::array<std::array<int,Gameboard::boardWidth>,Gameboard::boardHeight> board = gameboard.generateBoard();
    piecesGenerator generator;
    bool exittrigger=false;
    long long score{0};
    system("cls");

    while(!exittrigger){
        std::pair<std::array<Point,4>,char> currentpiecepos = generator.getRandomTetris();
        gameboard.printBoard(board,0);
        bool gamefinished = gameboard.checkGameEnd(board, currentpiecepos.first);
        if(gamefinished){
            break;
        };
        board = gameboard.addMove(board, currentpiecepos.first);
        gameboard.printBoard(board,score);
        bool newpieceneeded=false;
        
        while(!newpieceneeded){
            int usermove = gameboard.playerMove();
            if(usermove==2){
                exittrigger=true;
                break;
            }else if(usermove==5)continue;
            std::pair<std::array<Point,4>,char> potentialMove = getMove(currentpiecepos,usermove);
            bool goodmove = gameboard.checkMove(board,potentialMove.first, currentpiecepos.first);
            if(goodmove){
                board = gameboard.removeMove(board,currentpiecepos.first);
                board = gameboard.addMove(board, potentialMove.first);
                currentpiecepos=potentialMove;
            }else{
                if(!goodmove && usermove==0){
                    newpieceneeded=true;
                }
            }
            gameboard.printBoard(board,score);
        }
        std::vector<int> completedrows = gameboard.checkCompleteRows(board);
        sort(completedrows.begin(),completedrows.end());
        //remove array blocks from board
        int additionalscore = gameboard.calculateScore(completedrows);
        score+=additionalscore;
        board = gameboard.removeRows(completedrows,board);
        gameboard.printBoard(board,score);
        board = gameboard.compressingEmptyRows(completedrows,board,score);

    }
    
    return;
}