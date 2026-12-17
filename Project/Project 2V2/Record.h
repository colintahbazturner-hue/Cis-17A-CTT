#ifndef RECORD_H
#define RECORD_H

#include "Const.h"

#include <fstream>

class Record {
    private:
        char name[SIZE];    //player name
        int wins;           //total wins
        int loses;          //total losses
        int games;          //total games
    public:
        Record();
        Record(const char []);
        void setNam(const char []);
        void addWin();
        void addLos();
        const char *getNam() const {return name;}
        int getWin() const {return wins;}
        int getLos() const {return loses;}
        int getGam() const {return games;}
        bool read(std::fstream &);
        bool write(std::fstream &) const;
        bool valid() const;
};

#endif
