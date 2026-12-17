#pragma once
#include <array>
#include <chrono>
#include <string>

struct Point{
    int y;
    int x;
};

struct GameProgress{
    long long score{0};
    int level{1};
    int linesCleared{0};
};

using Clock = std::chrono::steady_clock;

std::pair<std::array<Point,4>,char> getMove(std::pair<std::array<Point,4>,char> curpos,int move);

void getRotation(std::pair<std::array<Point,4>,char>& curpos,bool direct=false);

std::string getColour(char piecetype);

int playerMove(Clock::time_point& gravity_time,std::chrono::milliseconds level_time);

long long calculateScore(const int rows,const int level);

std::pair<std::array<Point,4>,char> getRandomPiece();

long long getLevelTime(int level);

std::string getFuturePieceColour(char piecetype);