#include "game.h"
#include "utils.h"
#include "gameboard.h"
#include "checks.h"
#include "print.h"
#include "moves.h"
#include <array>
#include <chrono>
#include <queue>

//needs refactoring, create functions to abstract certain parts.

void rungame(){
    Gameboard gameboard;

    auto board = Gameboard::generateBoard();

    GameProgress user{.score=0,.level=1,.linesCleared=0};

    bool exitTrigger{false};

    //Generate future pieces queue.
    std::queue<std::pair<std::array<Point,4>,char>> futurePieces;

    while(futurePieces.size()<4){
        futurePieces.push(getRandomPiece());
    }
    system("cls");
    //Begin game.
    while(!exitTrigger){
        //Move to next piece.
        //how long a move is allowed to take before gravity drops it.
        std::chrono::milliseconds movetime{getLevelTime(user.level)};

        //how long from current to when gravity drop will happen.
        auto gravity_drop = Clock::now()+movetime;

        auto currentPiece = futurePieces.front();

        futurePieces.pop();

        while(futurePieces.size()<4){
            futurePieces.push(getRandomPiece());
        }

        bool gamefinished = checkGameEnd(board, currentPiece);

        if(gamefinished){
            //ask for another game.
            break;
        };

        addMove(board, currentPiece);

        printBoard(board,user,futurePieces);

        bool newPieceNeeded{false};

        while(!newPieceNeeded){
            //implement player move.
            int userMove = playerMove(gravity_drop,movetime);

            if(userMove==2){
                exitTrigger=true;
                break;
            };

            std::pair<std::array<Point,4>,char> potentialMove = getMove(currentPiece,userMove);

            bool goodMove = checkMove(board,potentialMove, currentPiece);

            if(goodMove){
                removeMove(board,currentPiece);
                addMove(board, potentialMove);
                currentPiece=potentialMove;
            }else{
                if(userMove==0){
                    newPieceNeeded=true;
                }
            }
            printBoard(board,user,futurePieces);
        }
        //check board state and update it.
        std::vector<int> completedRows = checkCompleteRows(board,user.linesCleared);
        
        user.score+=calculateScore(completedRows.size(),user.level);
        
        compressEmptyRows(completedRows,board);
        
        printBoard(board,user,futurePieces);
        
        if(user.linesCleared>=10){
            ++user.level;
            user.linesCleared=0;
        }
    }
    
    return;
}