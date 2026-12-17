#ifndef GAME_H
#define GAME_H

#include "Board.h"

#include "Player.h"

class Game {
    private:
        Board board;        //game board
        Player plyr[2];     //two player objects
        int turn;           //current player index
        bool setup();
    public:
        Game();
        void play();
};

#endif
