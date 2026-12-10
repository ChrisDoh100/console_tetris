#include <array>
#include "utils.h"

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
        default:
            return rowpiece;
    }
    return rowpiece;
}
