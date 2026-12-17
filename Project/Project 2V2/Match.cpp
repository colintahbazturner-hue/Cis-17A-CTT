//System Libraries
#include <cstring>
using namespace std;

//User Libraries
#include "Match.h"

// Initialize a blank match.
Match::Match(){
    memset(win,0,SIZE);
    memset(lose,0,SIZE);
}

// Initialize a completed match.
Match::Match(const char winner[],const char loser[]){
    memset(win,0,SIZE);
    memset(lose,0,SIZE);
    strncpy(win,winner,SIZE-1);
    strncpy(lose,loser,SIZE-1);
}

// Read a completed match.
bool Match::read(fstream &file){
    char data[2*SIZE];
    file.read(data,2*SIZE);
    if(file){
        memcpy(win,data,SIZE);
        memcpy(lose,data+SIZE,SIZE);
        win[SIZE-1]='\0';
        lose[SIZE-1]='\0';
    }
    return !file.fail();
}

// Write a completed match.
bool Match::write(fstream &file) const{
    file.write(win,SIZE);
    file.write(lose,SIZE);
    return !file.fail();
}
