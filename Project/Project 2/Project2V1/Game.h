#ifndef GAME_H
#define GAME_H

// Project 1 - Connect Four
// Structures and constants shared by the game functions.

const int ROWS=6;       //number of board rows
const int COLS=7;       //number of board columns
const int SIZE=32;

enum Cell { EMPTY=0, RED=1, YELLOW=2 };

struct Board {
    int rows;           //number of rows
    int cols;           //number of columns
    int **cell;         //pointer to 2D dynamic array
};

struct Player {
    char name[SIZE];    //player name
    Cell piece;         //player piece color RED (X), YELLOW (O)
};

struct Game {
    Board board;        //game board
    Player plyr[2];     //two player structures
    int turn;           //current player index
};

struct Match {
    char win[SIZE];     //winner name
    char lose[SIZE];    //loser name
};

struct Record {
    char name[SIZE];    //player name
    int wins;           //total wins
    int loses;          //total losses
    int games;          //total games
};

#endif