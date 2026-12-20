// Class implementation for storing and reading match results.

//System Libraries
#include <cstring>
using namespace std;

//User Libraries
#include "Match.h"

// Initialize a blank match.
Match::Match(){
    draw=false;
    memset(win,0,SIZE);
    memset(lose,0,SIZE);
}

// Initialize a completed match.
Match::Match(const char winner[],const char loser[],bool draw){
    this->draw=draw;
    memset(win,0,SIZE);
    memset(lose,0,SIZE);
    strncpy(win,winner,SIZE-1);
    strncpy(lose,loser,SIZE-1);
}

// Read a match and validate its draw flag.
bool Match::read(fstream &file){
    char flag=0;
    file.read(win,SIZE);
    file.read(lose,SIZE);
    file.read(&flag,1);
    if(!file || (flag!=0 && flag!=1)) return false;
    draw=flag==1;
    win[SIZE-1]='\0';
    lose[SIZE-1]='\0';
    return true;
}

// Write a completed match.
bool Match::write(fstream &file) const{
    file.write(win,SIZE);
    file.write(lose,SIZE);
    char flag=draw?1:0;
    file.write(&flag,1);
    return !file.fail();
}
