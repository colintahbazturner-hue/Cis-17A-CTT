// Class specification for a completed match.

#ifndef MATCH_H
#define MATCH_H

#include "Const.h"

#include <fstream>

class Match {
    private:
        char win[SIZE];                                 //first player name
        bool draw;                                      //draw outcome
        char lose[SIZE];                                //second player name
    public:
        Match();
        Match(const char [],const char [],bool=false);
        bool isDrw() const {return draw;}
        const char *getWin() const {return win;}
        const char *getLos() const {return lose;}
        bool read(std::fstream &);
        bool write(std::fstream &) const;
};

#endif
