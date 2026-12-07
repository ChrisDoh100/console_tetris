#include "pieces.h"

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
