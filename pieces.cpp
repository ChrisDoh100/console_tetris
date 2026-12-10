#include "pieces.h"
#include <stdlib.h>
#include <time.h>
    
std::pair<std::array<Point,4>,char> piecesGenerator::getRandomPiece(){
            //random generation needs to change.
            srand(time(NULL));
            int number = rand()%7;
            return tetrinomino[number];
        }