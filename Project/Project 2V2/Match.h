#ifndef MATCH_H
#define MATCH_H

#include "Const.h"

#include <fstream>

class Match {
    private:
        char win[SIZE];     //winner name
        char lose[SIZE];    //loser name
    public:
        Match();
        Match(const char [],const char []);
        const char *getWin() const {return win;}
        const char *getLos() const {return lose;}
        bool read(std::fstream &);
        bool write(std::fstream &) const;
};

#endif
