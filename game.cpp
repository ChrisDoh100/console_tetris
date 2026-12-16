#include "game.h"
#include "pieces.h"
#include "utils.h"
#include "gameboard.h"
#include "checks.h"
#include <array>
#include <chrono>
#include <queue>
//needs refactoring, create functions to abstract certain parts.

void rungame(){
    Gameboard gameboard;
    auto board = Gameboard::generateBoard();
    piecesGenerator generator;
    bool exittrigger{false};
    long long score{0};
    int level{1};
    long long linescleared{0};
    std::queue<std::pair<std::array<Point,4>,char>> pieces;
    while(pieces.size()<4){
        pieces.push(getRandomPiece());
    }
    system("cls");
    while(!exittrigger){
        //how long a move is allowed to take before gravity drops it.
        std::chrono::milliseconds movetime{getLevelTime(level)};
        //how long from current to when gravity drop will happen.
        auto gravity_drop = Clock::now()+movetime;
        auto currentpiece = pieces.front();
        pieces.pop();
        while(pieces.size()<4){
            pieces.push(getRandomPiece());
        }
        bool gamefinished = checkGameEnd(board, currentpiece.first);
        if(gamefinished){
            //ask for another game.
            break;
        };
        gameboard.addMove(board, currentpiece);
        gameboard.printBoard(board,score,level,getLevelTime(level),pieces);
        bool newpieceneeded{false};
        while(!newpieceneeded){
            int usermove = playerMove(gravity_drop,movetime);
            if(usermove==2){
                exittrigger=true;
                break;
            };
            std::pair<std::array<Point,4>,char> potentialMove = getMove(currentpiece,usermove);
            bool goodmove = checkMove(board,potentialMove.first, currentpiece.first);
            if(goodmove){
                gameboard.removeMove(board,currentpiece.first);
                gameboard.addMove(board, potentialMove);
                currentpiece=potentialMove;
            }else{
                if(usermove==0){
                    newpieceneeded=true;
                }
            }
            gameboard.printBoard(board,score,level,getLevelTime(level),pieces);
        }
        std::vector<int> completedrows = checkCompleteRows(board,linescleared);
        score+=calculateScore(completedrows.size(),level);
        gameboard.removeandcompressEmptyRows(completedrows,board,score);
        gameboard.printBoard(board,score,level,getLevelTime(level),pieces);
        if(linescleared>=5){
            ++level;
            linescleared=0;
        }
    }
    
    return;
}