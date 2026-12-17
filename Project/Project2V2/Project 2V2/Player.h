#ifndef PLAYER_H
#define PLAYER_H

#include "Const.h"

class Player {
    private:
        char name[SIZE];    //player name
        Cell piece;         //player piece color RED (X), YELLOW (O)
    public:
        Player();
        Player(const char [],Cell);
        void setNam(const char []);
        void setPce(Cell);
        const char *getNam() const {return name;}
        Cell getPce() const {return piece;}
        int getMov() const;
};

#endif
