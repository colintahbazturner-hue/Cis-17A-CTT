// Class implementation for updating, storing, and comparing player records.

//System Libraries
#include <cstring>
#include <iomanip>
using namespace std;

//User Libraries
#include "Record.h"

// Initialize a blank record.
Record::Record(){
    setNam("");
    wins=loses=draws=games=0;
}

// Initialize a record for a player.
Record::Record(const char name[]){
    setNam(name);
    wins=loses=draws=games=0;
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
    file.read((char *)&draws,sizeof(draws));
    file.read((char *)&games,sizeof(games));
    return !file.fail();
}

// Write the fields of one record.
bool Record::write(fstream &file) const{
    file.write(name,SIZE);
    file.write((const char *)&wins,sizeof(wins));
    file.write((const char *)&loses,sizeof(loses));
    file.write((const char *)&draws,sizeof(draws));
    file.write((const char *)&games,sizeof(games));
    return !file.fail();
}

// Check the saved name and consistency of game totals.
bool Record::valid() const{
    for(int i=0;i<SIZE;i++){
        if(name[i]=='\0') return i>0 && wins>=0 && loses>=0 && draws>=0 && games>=0 &&
            wins<=games && loses<=games-wins && draws==games-wins-loses;
    }
    return false;
}

// Record a draw.
void Record::addDrw(){
    draws++;
    games++;
}

// Calculate the percentage of games won.
float Record::pct() const{
    return games>0?100.0f*wins/games:0.0f;
}

// Compare records by wins and then by name.
bool Record::operator<(const Record &other) const{
    if(wins!=other.wins) return wins<other.wins;
    return strcmp(name,other.name)>0;
}

// Display a row of player statistics.
ostream &operator<<(ostream &out,const Record &rec){
    out<<left<<setw(32)<<rec.name<<right<<setw(7)<<rec.wins
       <<setw(8)<<rec.loses<<setw(7)<<rec.draws<<setw(8)<<rec.games
       <<setw(9)<<fixed<<setprecision(1)<<rec.pct();
    return out;
}
