//System Libraries
#include <cstring>
using namespace std;

//User Libraries
#include "Record.h"

// Initialize a blank record.
Record::Record(){
    setNam("");
    wins=loses=games=0;
}

// Initialize a record for a player.
Record::Record(const char name[]){
    setNam(name);
    wins=loses=games=0;
}

// Set the player name.
void Record::setNam(const char name[]){
    memset(this->name,0,SIZE);
    strncpy(this->name,name,SIZE-1);
}

// Record a win.
void Record::addWin(){
    wins++;
    games++;
}

// Record a loss.
void Record::addLos(){
    loses++;
    games++;
}

// Read the fields of one record.
bool Record::read(fstream &file){
    file.read(name,SIZE);
    file.read((char *)&wins,sizeof(wins));
    file.read((char *)&loses,sizeof(loses));
    file.read((char *)&games,sizeof(games));
    return !file.fail();
}

// Write the fields of one record.
bool Record::write(fstream &file) const{
    file.write(name,SIZE);
    file.write((const char *)&wins,sizeof(wins));
    file.write((const char *)&loses,sizeof(loses));
    file.write((const char *)&games,sizeof(games));
    return !file.fail();
}

// Check that a saved name is a valid C-string.
bool Record::valid() const{
    for(int i=0;i<SIZE;i++){
        if(name[i]=='\0') return i>0;
    }
    return false;
}
