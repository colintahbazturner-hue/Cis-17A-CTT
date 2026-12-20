// Class implementation for player information and human move selection.

//System Libraries
#include <iostream>
#include <cstring>
using namespace std;

//User Libraries
#include "Player.h"
int getNum(int,int);

// Initialize a blank player.
Player::Player(){
    setNam("");
    piece=EMPTY;
}

// Initialize a player with a name and piece.
Player::Player(const char name[],Cell piece){
    setNam(name);
    setPce(piece);
}

// Set the player name.
void Player::setNam(const char name[]){
    memset(this->name,0,SIZE);
    strncpy(this->name,name,SIZE-1);
}

// Set the player piece.
void Player::setPce(Cell piece){
    this->piece=piece;
}

// Read a column, save or abandon selection.
int Player::getMov(const Board &) const{
    cout<<name<<" ("<<(piece==RED?'X':'O')<<"), choose column 1-7 (8 save, 9 abandon): ";
    return getNum(1,COLS+2)-1;
}
