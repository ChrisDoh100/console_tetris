#include "pieces.h"

std::pair<std::array<Point,4>,char> getMove(std::pair<std::array<Point, 4>,char> curpos, int direction,bool rotate=false){

    switch(direction){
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
            curpos = getRotation(curpos,rotate);
            return curpos;
    }
    return curpos;
};
