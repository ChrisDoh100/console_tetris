
#pragma once
#include <array>
#include <algorithm>
#include <string>



struct Point{
    int y;
    int x;

    bool operator==(const Point& other) const {
        return x == other.x && y == other.y;
    }
};

class piecesGenerator{
    private:
        std::array<std::pair<std::array<Point,4>,char>,7> tetrinomino={{{{{{4,0},{3,0},{5,0},{6,0}}},'I'},
                                                        {{{{4,0},{3,0},{3,1},{4,1}}},'O'},
                                                        {{{{4,0},{3,0},{5,0},{4,1}}},'T'},
                                                        {{{{3,1},{3,0},{4,1},{5,1}}},'J'},
                                                        {{{{3,1},{3,0},{5,0},{4,0}}},'L'},
                                                        {{{{4,0},{3,0},{4,1},{5,1}}},'S'},
                                                        {{{{3,1},{4,1},{4,0},{5,0}}},'Z'}}};;
    public:
        std::pair<std::array<Point,4>,char> getRandomTetris();
};

std::pair<std::array<Point,4>,char> getRotation(std::pair<std::array<Point,4>,char>& curpos,bool direct=false);

std::string getColour(char piecetype);
