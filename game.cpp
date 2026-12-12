#include "game.h"
#include "pieces.h"
#include "utils.h"
#include "gameboard.h"
#include "checks.h"

void rungame(){
    Gameboard gameboard;
    auto board = Gameboard::generateBoard();
    piecesGenerator generator;
    bool exittrigger{false};
    long long score{0};
    system("cls");
    while(!exittrigger){
        std::pair<std::array<Point,4>,char> currentpiecepos = getRandomPiece();
        bool gamefinished = checkGameEnd(board, currentpiecepos.first);
        if(gamefinished){
            break;
        };
        gameboard.addMove(board, currentpiecepos);
        gameboard.printBoard(board,score);
        bool newpieceneeded{false};
        while(!newpieceneeded){
            int usermove = playerMove(500);
            if(usermove==2){
                exittrigger=true;
                break;
            };
            std::pair<std::array<Point,4>,char> potentialMove = getMove(currentpiecepos,usermove);
            bool goodmove = checkMove(board,potentialMove.first, currentpiecepos.first);
            if(goodmove){
                gameboard.removeMove(board,currentpiecepos.first);
                gameboard.addMove(board, potentialMove);
                currentpiecepos=potentialMove;
            }else{
                if(usermove==0){
                    newpieceneeded=true;
                }
            }
            gameboard.printBoard(board,score);
        }
        std::vector<int> completedrows = checkCompleteRows(board);
        score+=calculateScore(completedrows.size());
        gameboard.removeandcompressEmptyRows(completedrows,board,score);
        gameboard.printBoard(board,score);
    }
    
    return;
}