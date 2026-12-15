#pragma once
#include <array>
#include <chrono>
#include <string>



using Clock = std::chrono::steady_clock;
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

int playerMove(Clock::time_point& gravity_time,std::chrono::milliseconds level_time);

long long calculateScore(const int rows,const int level);

std::pair<std::array<Point,4>,char> getRandomPiece();

long long getLevelTime(int level);

std::string getFuturePieceColour(char piecetype);