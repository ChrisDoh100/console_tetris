#include "pieces.h"
#include <stdlib.h>
#include <time.h>
    
std::pair<std::array<Point,4>,char> piecesGenerator::getRandomTetris(){
            srand(time(NULL));
            int number = rand()%7;
            return tetrinomino[number];
        }



std::pair<std::array<Point,4>,char> getRotation(std::pair<std::array<Point, 4>,char>& curpos, bool direction){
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