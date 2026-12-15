#include <array>
#include "utils.h"
#include "pieces.h"
#include <cmath>
#include <conio.h>
#include <random>
#include <chrono>

std::pair<std::array<Point,4>,char> getMove(std::pair<std::array<Point, 4>,char> curpos, int move){

    switch(move){
        case 0:
            for(auto& c:curpos.first){
                c.x+=1;
            }
            return curpos;
        case 1:
            for(auto& c:curpos.first){
                c.y+=1;
            }
            return curpos;
        case -1:
            for(auto& c: curpos.first){
                c.y-=1;
            }
            return curpos;
        case 3:
        //90 rotation.
            curpos = getRotation(curpos,true);
            return curpos;
        case 4:
        //-90 rotation.
            curpos = getRotation(curpos,false);
    }
    return curpos;
};

std::pair<std::array<Point,4>,char> getRotation(std::pair<std::array<Point, 4>,char>& curpos, bool direction){
    //no point rotating a sqaure.
    if(curpos.second=='O'){
        return curpos;
    }
    int pivotx = curpos.first[0].x;
    int pivoty = curpos.first[0].y;
    if(direction){
        //subtract to position pivot at 0,0;
        //change x position sign, then flip positions. For 90 degree rotation.
        //add back pivots.
        for(Point& pos:curpos.first){
            int dx = pos.x-pivotx;
            int dy = pos.y-pivoty;
            pos.x = pivotx-dy;
            pos.y = pivoty+dx; 
        }
    }else{
        //Same as a above but -90 degree rotation.
        for(Point& pos:curpos.first){
            int dx = pos.x-pivotx;
            int dy = pos.y-pivoty;
            pos.y = pivoty -dx;
            pos.x = pivotx +dy;
        }
    }
    return curpos;
};

std::string getColour(char piecetype){
    std::string rowpiece="";
    //using rgb values to indicate background colour "48;2;36;35;34".
    //using rgb values to indicate piece colours "38;2;R;G;Bm", 
    //then resetting ("\033[0m") after displaying piece in choosen colour.
    switch(piecetype){
        case 'I':
        rowpiece+="\033[48;2;36;35;34;38;2;48;193;240m#\033[0m";
        return rowpiece;
        case 'O':
        rowpiece+="\033[48;2;36;35;34;38;2;230;212;21m#\033[0m";
        return rowpiece;
        case 'T':
        rowpiece+="\033[48;2;36;35;34;38;2;237;7;187m#\033[0m";
        return rowpiece;
        case 'J':
        rowpiece+="\033[48;2;36;35;34;38;2;0;0;255m#\033[0m";
        return rowpiece;
        case 'L':
        rowpiece+="\033[48;2;36;35;34;38;2;255;128;0m#\033[0m";
        return rowpiece;
        case 'S':
        rowpiece+="\033[48;2;36;35;34;38;2;255;0;0m#\033[0m";
        return rowpiece;
        case 'Z':
        rowpiece+="\033[48;2;36;35;34;38;2;0;255;0m#\033[0m";
        return rowpiece;
        case 'W':
        rowpiece+="\033[38;2;48;193;240m\xE2\x96\x88\033[0m";
        return rowpiece;
        case 'F':
        rowpiece+="\033[38;2;48;193;240m\xE2\x96\x88\033[0m";
        return rowpiece;
        case 'N':
        rowpiece+="\033[48;2;36;35;34m \033[0m";
        return rowpiece;
        default:
            return rowpiece;
    }
    return rowpiece;
}
int playerMove(Clock::time_point& gravity_time,std::chrono::milliseconds level_time){
    while(true){
        if(_kbhit()){
            int key = _getch();
            if(key==224 || key==0){
                switch(_getch()){
                    case 80: 
                    return 0;

                    case 75:
                    return -1;

                    case 77:
                    return 1;

                    default:
                    return 5;
                }
            }else{
                switch(key){
                    case 27:
                    return 2;

                    case 47:
                    return 3;

                    case 46:
                    return 4;

                    default:
                        return 5;
                }
            };
            return 5;
        }
        //checks while waiting for input if time has been surpassed,if it has returns the drop command.
        if(Clock().now()>=gravity_time){
            gravity_time+=level_time;
            return 0;
        }
    }
};

long long calculateScore(const int rows,const int level){
    long long score{0};
    switch (rows){
        case 1:
            score+=40*level;
            break;
        case 2:
            score+=100*level;
            break;
        case 3:
            score+=300*level;
            break;
        case 4:
            score+=400*level;
            break;
        default:
            break;
    }
    return score;

};

std::pair<std::array<Point,4>,char> getRandomPiece(){
            //using mersenne tower to generate a uniform distribution of pieces.
            //making engine static so it has static duration and doesn't need to be
            //seeded everytime.
            static std::mt19937 mt{std::random_device{}()};
            std::uniform_int_distribution<> piece{0,6};
            return piecesGenerator::tetrinomino[piece(mt)];
        }

long long getLevelTime(int level){
    //modern tetris drop time formula.
    //casting to doubles to prevent overflow.
    double base = .8-((level-1)*.007);
    double exp = level-1;
    double time_seconds = std::pow(base,exp);
    return static_cast<long long>(time_seconds*1000);
}
std::string getFuturePieceColour(char piecetype){
    std::string rowpiece="";
    //using rgb values to indicate background colour "48;2;36;35;34".
    //using rgb values to indicate piece colours "38;2;R;G;Bm", 
    //then resetting ("\033[0m") after displaying piece in choosen colour.
    switch(piecetype){
        case 'I':
        rowpiece+="\033[38;2;48;193;240m#\033[0m";
        return rowpiece;
        case 'O':
        rowpiece+="\033[38;2;230;212;21m#\033[0m";
        return rowpiece;
        case 'T':
        rowpiece+="\033[38;2;237;7;187m#\033[0m";
        return rowpiece;
        case 'J':
        rowpiece+="\033[38;2;0;0;255m#\033[0m";
        return rowpiece;
        case 'L':
        rowpiece+="\033[38;2;255;128;0m#\033[0m";
        return rowpiece;
        case 'S':
        rowpiece+="\033[38;2;255;0;0m#\033[0m";
        return rowpiece;
        case 'Z':
        rowpiece+="\033[38;2;0;255;0m#\033[0m";
        return rowpiece;
        default:
            return rowpiece;
    }
    return rowpiece;
}


