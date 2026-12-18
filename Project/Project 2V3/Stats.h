#ifndef STATS_H
#define STATS_H
#include "Record.h"
#include "Match.h"
#include "Player.h"
class Stats {
    private:
        bool readRc(std::fstream &,int,Record &);
        bool writRc(std::fstream &,int,const Record &);
        bool openDb(std::fstream &);
        int recCnt(std::fstream &);
        int findRc(std::fstream &,const char [],int);
        bool updRec(std::fstream &,const char [],int,int);
        bool savHst(const Player &,const Player &,bool);
        bool ahead(const Record &,const Record &,int);
    public:
        void savWin(const Player &,const Player &,bool=false);
        void shwRec();
        void shwHst();
        void shwOne();
        void head();
};
#endif
