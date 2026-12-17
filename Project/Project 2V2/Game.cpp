//System Libraries
#include <iostream>
using namespace std;

//User Libraries
#include "Game.h"
bool getName(char [],int);
bool sameNm(const char [],const char []);
void saveWin(const Player &,const Player &);

// Initialize the game.
Game::Game(){
    turn=0;
}

// Read the names of both players.
bool Game::setup(){
    char name[SIZE]={};
    cout<<"Player 1 (X) name: ";
    if(!getName(name,SIZE)){
        return false;
    }
    plyr[0]=Player(name,RED);
    bool valid=false;
    while(!valid){
        cout<<"Player 2 (O) name: ";
        if(!getName(name,SIZE)){
            return false;
        }
        valid=!sameNm(name,plyr[0].getNam());
        if(!valid) cout<<"Use a different player name."<<endl;
    }
    plyr[1]=Player(name,YELLOW);
    return true;
}

// Play one complete two-player game.
void Game::play(){
    board.clear();
    if(!setup()) return;
    turn=0;                            //player 1 moves first
    bool done=false;
    int winner=-1;
    while(!done){
        board.show();
        int col=plyr[turn].getMov();
        if(col<0){
            return;
        }
        int row=-1;
        if(!board.findRw(col,&row)){
            cout<<"That column is full."<<endl;
        }else{
            board.place(row,col,plyr[turn].getPce()); //drop piece
            if(board.winAt(row,col)){                        //check last move for a win
                done=true;
                winner=turn;
            }else if(board.full()){                         //board filled without winner
                done=true;
            }else{
                turn=1-turn;                            //alternate between two players
            }
        }
    }
    board.show();
    if(winner>=0){                                                //display winner
        cout<<plyr[winner].getNam()<<" wins!"<<endl;       
        saveWin(plyr[winner],plyr[1-winner]);
    }else{
        cout<<"Draw game!"<<endl;
    }
}
