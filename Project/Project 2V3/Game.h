#ifndef GAME_H
#define GAME_H

#include "Board.h"

#include "Player.h"
#include "Stats.h"

class Game {
    private:
        Board board;        //game board
        Player plyr[2];     //two player objects
        int turn;           //current player index
        Stats stats;        //game statistics
        static int count;   //completed games this session
        bool setup();
        void run(bool resumed=false);
        bool save() const;
        bool load();
        void erase();
    public:
        Game();
        void play();
        void resume();
        Stats &getSts() {return stats;}
        static int getCnt() {return count;}
};

#endif
