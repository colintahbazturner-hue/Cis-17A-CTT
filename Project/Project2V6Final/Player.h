// Class specification for the human player.

#ifndef PLAYER_H
#define PLAYER_H

#include "AbsPlr.h"

class Player:public AbsPlr {
    protected:
        char name[SIZE];                                //player name
        Cell piece;                                     //player piece color RED (X), YELLOW (O)
    public:
        Player();
        Player(const char [],Cell);
        void setNam(const char []);
        void setPce(Cell);
        const char *getNam() const {return name;}
        Cell getPce() const {return piece;}
        int getMov(const Board &) const;
};

#endif
