#include "pieces.h"
#include <stdlib.h>
#include <time.h>
    
std::pair<std::array<Point,4>,char> piecesGenerator::getRandomTetris(){
            srand(time(NULL));
            int number = rand()%7;
            return tetrinomino[number];
        }



std::pair<std::array<Point,4>,char> getRotation(std::pair<std::array<Point, 4>,char>& curpos, bool direct){
    if(curpos.second=='O'){
        return curpos;
    }
    if(direct){
        //subtract to position pivot at 0,0;
        //change x position sign, then flip positions. For 90 degree rotation.
        //add back pivots.
        int pivotx = curpos.first[0].x;
        int pivoty = curpos.first[0].y;
        for(Point& pos:curpos.first){
            int dx = pos.x-pivotx;
            int dy = pos.y-pivoty;
            pos.x = pivotx-dy;
            pos.y = pivoty+dx; 
        }
    }
    return curpos;
};