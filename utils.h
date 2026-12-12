#pragma once
#include <array>
#include <string>


struct Point{
    int y;
    int x;

    bool operator==(const Point& other) const {
        return x == other.x && y == other.y;
    }
};

std::pair<std::array<Point,4>,char> getMove(std::pair<std::array<Point,4>,char> curpos,int move);


std::pair<std::array<Point,4>,char> getRotation(std::pair<std::array<Point,4>,char>& curpos,bool direct=false);

std::string getColour(char piecetype);

int playerMove(int level_time);

long long calculateScore(const int& rows);

std::pair<std::array<Point,4>,char> getRandomPiece();