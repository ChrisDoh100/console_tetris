#include "pieces.h"
#include <array>
#include <vector>

class Gameboard{

    public:

        std::array<std::array<int,10>, 20> generateBoard();

        std::array<std::array<int,10>,20> addMove(std::array<std::array<int,10>,20>& board,std::array<Point,4> piece);

        std::array<std::array<int,10>,20> removeMove(std::array<std::array<int,10>,20>& board,std::array<Point,4> piece);

        bool checkBoard(std::array<std::array<int,10>,20>& board);

        void printBoard(std::array<std::array<int,10>,20>& board,long long score);

        int playerMove();

        bool checkMove(std::array<std::array<int,10>,20>&board,std::array<Point,4> move,std::array<Point,4> oldpos);

        bool checkGameEnd(std::array<std::array<int,10>,20>& board, std::array<Point,4> position);
        
        std::vector<int> checkCompleteRows(std::array<std::array<int,10>,20> &board);

        std::array<std::array<int,10>,20> removeRows(std::vector<int> indices,std::array<std::array<int,10>,20> & board);

        std::array<std::array<int,10>,20> compressingEmptyRows(std::vector<int> indices,std::array<std::array<int,10>,20> & board,long long score);

        long long calculateScore(std::vector<int> rows);

};