// Class specification for the computer player.

#ifndef CPUPLR_H
#define CPUPLR_H
#include "Player.h"

class CpuPlr:public Player {
    private:
        int level;
        int winCol(const Board &,Cell) const;
    public:
        CpuPlr(int);
        int getMov(const Board &) const;
};
#endif
