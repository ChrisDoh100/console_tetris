#include "game.h"
#include "pieces.h"
#include "intro.h"
#include "utils.h"
#include "gameboard.h"
#include "checks.h"

//NEEDS Refactoring.
void rungame(){
    
    Gameboard gameboard;
    auto board = gameboard.generateBoard();
    piecesGenerator generator;
    bool exittrigger=false;
    long long score{0};
    system("cls");

    while(!exittrigger){
        std::pair<std::array<Point,4>,char> currentpiecepos = getRandomPiece();
        gameboard.printBoard(board,0);
        bool gamefinished = checkGameEnd(board, currentpiecepos.first);
        if(gamefinished){
            break;
        };
        board = gameboard.addMove(board, currentpiecepos);
        gameboard.printBoard(board,score);
        bool newpieceneeded=false;
        
        while(!newpieceneeded){
            int usermove = playerMove();
            if(usermove==2){
                exittrigger=true;
                break;
            };
            std::pair<std::array<Point,4>,char> potentialMove = getMove(currentpiecepos,usermove);
            bool goodmove = checkMove(board,potentialMove.first, currentpiecepos.first);
            if(goodmove){
                board = gameboard.removeMove(board,currentpiecepos.first);
                board = gameboard.addMove(board, potentialMove);
                currentpiecepos=potentialMove;
            }else{
                if(usermove==0){
                    newpieceneeded=true;
                }
            }
            gameboard.printBoard(board,score);
        }
        std::vector<int> completedrows = checkCompleteRows(board);
        sort(completedrows.begin(),completedrows.end());
        int additionalscore = calculateScore(completedrows.size());
        score+=additionalscore;
        board = gameboard.removeRows(board,completedrows);
        gameboard.printBoard(board,score);
        board = gameboard.compressEmptyRows(completedrows,board,score);

    }
    
    return;
}