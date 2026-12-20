// Class specification for individual player statistics.

#ifndef RECORD_H
#define RECORD_H

#include "Const.h"

#include <fstream>

class Record {
    private:
        char name[SIZE];                                //player name
        int wins;                                       //total wins
        int loses;                                      //total losses
        int draws;                                      //total draws
        int games;                                      //total games
    public:
        Record();
        Record(const char []);
        void setNam(const char []);
        void addWin();
        void addLos();
        void addDrw();
        int getDrw() const {return draws;}
        float pct() const;
        bool operator<(const Record &) const;
        friend std::ostream &operator<<(std::ostream &,const Record &);
        const char *getNam() const {return name;}
        int getWin() const {return wins;}
        int getLos() const {return loses;}
        int getGam() const {return games;}
        bool read(std::fstream &);
        bool write(std::fstream &) const;
        bool valid() const;
};

#endif
