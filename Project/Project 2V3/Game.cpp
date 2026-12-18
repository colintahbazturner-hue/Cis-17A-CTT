//System Libraries
#include <iostream>
using namespace std;

//User Libraries
#include "Game.h"
bool getName(char [],int);
bool sameNm(const char [],const char []);
int Game::count=0;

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
    run();
}

// Continue the current game.
void Game::run(bool resumed){
    bool done=false;
    int winner=-1;
    while(!done){
        board.show();
        int col=plyr[turn].getMov();
        if(col<0){
            return;
        }
        if(col==COLS){
            if(save()){
                cout<<"Game saved."<<endl;
                return;
            }
            cout<<"Could not save game."<<endl;
        }else if(col==COLS+1){
            if(resumed) erase();
            return;
        }else{
            int row=-1;
            if(!board.findRw(col,&row) || !board.place(row,col,plyr[turn].getPce())){
                cout<<"That column is full."<<endl;
            }else{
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
    }
    if(resumed) erase();
    count++;
    board.show();
    if(winner>=0){                                                //display winner
        cout<<plyr[winner].getNam()<<" wins!"<<endl;       
        stats.savWin(plyr[winner],plyr[1-winner]);
    }else{
        cout<<"Draw game!"<<endl;
        stats.savWin(plyr[0],plyr[1],true);
    }
}

// Save the current board and player information.
bool Game::save() const{
    fstream file("game3.dat",ios::out|ios::binary|ios::trunc);
    if(!file) return false;
    int rows=board.getRow(),cols=board.getCol();
    file.write((const char *)&rows,sizeof(rows));
    file.write((const char *)&cols,sizeof(cols));
    for(int i=0;i<2;i++) file.write(plyr[i].getNam(),SIZE);
    file.write((const char *)&turn,sizeof(turn));
    for(int r=0;r<rows;r++){
        for(int c=0;c<cols;c++){
            int val=board.getCel(r,c);
            file.write((const char *)&val,sizeof(val));
        }
    }
    file.close();
    return !file.fail();
}

// Read a saved game into a temporary board.
bool Game::load(){
    fstream file("game3.dat",ios::in|ios::binary);
    if(!file) return false;
    int rows=0,cols=0,next=-1;
    char names[2][SIZE]={};
    file.read((char *)&rows,sizeof(rows));
    file.read((char *)&cols,sizeof(cols));
    if(!file || rows!=ROWS || cols!=COLS) return false;
    for(int i=0;i<2;i++){
        file.read(names[i],SIZE);
        if(!file || names[i][SIZE-1]!=0 || names[i][0]==0) return false;
    }
    if(sameNm(names[0],names[1])) return false;
    file.read((char *)&next,sizeof(next));
    if(!file || next<0 || next>1) return false;
    int data[ROWS][COLS];
    for(int r=0;r<ROWS;r++){
        for(int c=0;c<COLS;c++){
            file.read((char *)&data[r][c],sizeof(int));
            if(!file || data[r][c]<EMPTY || data[r][c]>YELLOW) return false;
        }
    }
    Board temp;
    for(int r=ROWS-1;r>=0;r--){
        for(int c=0;c<COLS;c++){
            if(data[r][c]!=EMPTY && !temp.place(r,c,(Cell)data[r][c])) return false;
        }
    }
    if(temp.full()) return false;
    board=temp;
    plyr[0]=Player(names[0],RED);
    plyr[1]=Player(names[1],YELLOW);
    turn=next;
    return true;
}

// Clear the save slot after loading a game.
void Game::erase(){
    fstream file("game3.dat",ios::out|ios::trunc|ios::binary);
    if(!file) cout<<"Could not clear save slot."<<endl;
}

// Resume an unfinished game.
void Game::resume(){
    if(load()){
        run(true);
    }else cout<<"No valid saved game available."<<endl;
}
