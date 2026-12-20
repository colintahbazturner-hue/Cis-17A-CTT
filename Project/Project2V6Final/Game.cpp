// Class implementation for game execution, saving, and loading.

//System Libraries
#include <iostream>
using namespace std;

//User Libraries
#include "Game.h"
int getNum(int,int);
bool getName(char [],int);
bool sameNm(const char [],const char []);
int Game::count=0;

// Initialize the game.
Game::Game(){
    turn=0;
    level=0;
    plyr[0]=plyr[1]=0;
}

// Release the players when the game is destroyed.
Game::~Game(){
    clrPlr();
}

// Release the current players.
void Game::clrPlr(){
    for(int i=0;i<2;i++){
        delete plyr[i];
        plyr[i]=0;
    }
}

// Select the game mode and initialize players.
bool Game::setup(){
    clrPlr();
    cout<<"1. Two players  2. Computer: ";
    int mode=getNum(1,2);
    if(mode==0) return false;
    level=0;
    char name[SIZE]={};
    cout<<"Player 1 (X) name: ";
    if(!getName(name,SIZE)){
        return false;
    }
    plyr[0]=new Player(name,RED);
    if(mode==2){
        if(sameNm(name,"Computer")){
            cout<<"Choose a name other than Computer."<<endl;
            return false;
        }
        cout<<"1. Easy  2. Medium  3. Hard: ";
        level=getNum(1,3);
        if(level==0) return false;
        plyr[1]=new CpuPlr(level);
        return true;
    }
    bool valid=false;
    while(!valid){
        cout<<"Player 2 (O) name: ";
        if(!getName(name,SIZE)){
            return false;
        }
        valid=!sameNm(name,plyr[0]->getNam());
        if(!valid) cout<<"Use a different player name."<<endl;
    }
    plyr[1]=new Player(name,YELLOW);
    return true;
}

// Start a new game.
void Game::play(){
    board.clear();
    if(!setup()) return;
    turn=0;                                             //player 1 moves first
    run();
}

// Continue the current game.
void Game::run(bool resumed){
    bool done=false;
    int winner=-1;
    while(!done){
        board.show();
        int col=plyr[turn]->getMov(board);
        if(col<0){
            return;
        }
        if(col==COLS){
            int saved=save(resumed);
            if(saved==1){
                cout<<"Game saved."<<endl;
                return;
            }
            if(saved==0) cout<<"Save canceled."<<endl;
            else cout<<"Could not save game."<<endl;
        }else if(col==COLS+1){
            if(resumed) erase();
            return;
        }else{
            int row=-1;
            if(!board.findRw(col,&row) || !board.place(row,col,plyr[turn]->getPce())){
                cout<<"That column is full."<<endl;
            }else{
                if(board.winAt(row,col)){               //check last move for a win
                    done=true;
                    winner=turn;
                }else if(board.full()){                 //board filled without winner
                    done=true;
                }else{
                    turn=1-turn;                        //alternate between two players
                }
            }
        }
    }
    if(resumed) erase();
    count++;
    board.show();
    if(winner>=0){                                      //display winner
        cout<<plyr[winner]->getNam()<<" wins!"<<endl;
        stats.savWin(*plyr[winner],*plyr[1-winner],false,level>0);
    }else{
        cout<<"Draw game!"<<endl;
        stats.savWin(*plyr[0],*plyr[1],true,level>0);
    }
}

// Save the current board and player information.
int Game::save(bool resumed) const{
    fstream old("game4.dat",ios::in|ios::binary);
    if(!resumed && old && old.peek()!=EOF){
        cout<<"Overwrite saved game? 1. Yes  2. No: ";
        if(getNum(1,2)!=1) return false;
    }
    old.close();
    fstream file("game4.dat",ios::out|ios::binary|ios::trunc);
    if(!file) return -1;
    int rows=board.getRow(),cols=board.getCol();
    file.write((const char *)&rows,sizeof(rows));
    file.write((const char *)&cols,sizeof(cols));
    for(int i=0;i<2;i++) file.write(plyr[i]->getNam(),SIZE);
    file.write((const char *)&turn,sizeof(turn));
    file.write((const char *)&level,sizeof(level));
    for(int r=0;r<rows;r++){
        for(int c=0;c<cols;c++){
            int val=board.getCel(r,c);
            file.write((const char *)&val,sizeof(val));
        }
    }
    file.close();
    return file.fail()?-1:1;
}

// Validate saved data before restoring the board and players.
bool Game::load(){
    fstream file("game4.dat",ios::in|ios::binary);
    if(!file) return false;
    int rows=0,cols=0,next=-1,diff=0;
    char names[2][SIZE]={};
    file.read((char *)&rows,sizeof(rows));
    file.read((char *)&cols,sizeof(cols));
    if(!file || rows!=ROWS || cols!=COLS) throw BadDat();
    for(int i=0;i<2;i++){
        file.read(names[i],SIZE);
        if(!file || names[i][SIZE-1]!=0 || names[i][0]==0) throw BadDat();
    }
    if(sameNm(names[0],names[1])) throw BadDat();
    file.read((char *)&next,sizeof(next));
    if(!file || next<0 || next>1) throw BadDat();
    file.read((char *)&diff,sizeof(diff));
    if(!file || diff<0 || diff>3) throw BadDat();
    int data[ROWS][COLS];
    for(int r=0;r<ROWS;r++){
        for(int c=0;c<COLS;c++){
            file.read((char *)&data[r][c],sizeof(int));
            if(!file || data[r][c]<EMPTY || data[r][c]>YELLOW) throw BadDat();
        }
    }
    Board temp;
    for(int r=ROWS-1;r>=0;r--){
        for(int c=0;c<COLS;c++){
            if(data[r][c]!=EMPTY && !temp.place(r,c,(Cell)data[r][c])) throw BadDat();
        }
    }
    if(temp.full()) throw BadDat();
    board=temp;
    clrPlr();
    level=diff;
    plyr[0]=new Player(names[0],RED);
    if(level>0) plyr[1]=new CpuPlr(level);
    else plyr[1]=new Player(names[1],YELLOW);
    turn=next;
    return true;
}

// Clear the save slot after finishing or abandoning a resumed game.
void Game::erase(){
    fstream file("game4.dat",ios::out|ios::trunc|ios::binary);
    if(!file) cout<<"Could not clear save slot."<<endl;
}

// Resume an unfinished game.
void Game::resume(){
    bool loaded=false;
    // Handle invalid saved data before starting the game.
    try{
        loaded=load();
    }catch(BadDat){
        cout<<"Saved game contains invalid data."<<endl;
        return;
    }
    if(loaded) run(true);
    else cout<<"No valid saved game available."<<endl;
}
