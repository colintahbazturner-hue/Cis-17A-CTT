// Class specification for the Connect Four game.

#ifndef GAME_H
#define GAME_H

#include "Board.h"
#include "CpuPlr.h"
#include "Stats.h"

class Game {
    private:
        Board board;                                    //game board
        AbsPlr *plyr[2];                                //two player pointers
        int level;                                      //zero for two human players
        int turn;                                       //current player index
        Stats stats;                                    //game statistics
        static int count;                               //completed games this session
        Game(const Game &);
        Game &operator=(const Game &);
        bool setup();
        void clrPlr();
        void run(bool resumed=false);
        int save(bool) const;
        class BadDat {};                                //invalid saved game data
        bool load();
        void erase();
    public:
        Game();
        ~Game();
        void play();
        void resume();
        Stats &getSts() {return stats;}
        static int getCnt() {return count;}
};

#endif
