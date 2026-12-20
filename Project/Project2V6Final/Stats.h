// Class specification for player statistics and match history.

#ifndef STATS_H
#define STATS_H
#include "Record.h"
#include "Match.h"
#include "AbsPlr.h"
class Stats {
    private:
        bool cpu;
        bool sel();
        bool readRc(std::fstream &,int,Record &);
        bool writRc(std::fstream &,int,const Record &);
        bool openDb(std::fstream &);
        int recCnt(std::fstream &);
        int findRc(std::fstream &,const char [],int);
        bool updRec(std::fstream &,const char [],int,int);
        bool savHst(const AbsPlr &,const AbsPlr &,bool);
        bool ahead(const Record &,const Record &,int);
    public:
        Stats();
        void savWin(const AbsPlr &,const AbsPlr &,bool=false,bool=false);
        void shwRec();
        void shwHst();
        void shwOne();
        void head();
};
#endif
