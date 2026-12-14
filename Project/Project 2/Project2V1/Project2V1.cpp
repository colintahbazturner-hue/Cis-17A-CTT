/*
 * File:   Project_1FinalVersion.cpp
 * Author: Colin Tahbaz-Turner
 * Created: November 16th, 2026 4:29 PM
 * Purpose:  Play Connect Four and keep player records.
 */

//System Libraries
#include <iostream>
#include <iomanip>
#include <fstream>
#include <string>
#include <cstring>
#include <cctype>

using namespace std;

//User Libraries 
#include "Game.h"

//Global Constants Only, No Global Variables
//Like PI, e, Gravity, or conversions

//Function Prototypes Here
int getNum(int,int);                           //Read a validated integer
bool getName(char [],int);                     //Read a player name
bool sameNm(const char [],const char []);      //Compare names ignoring case
Player makePl(const char [],Cell);             //Create a player structure
void makeBd(Board *);                          //Allocate the game board
void freeBd(Board *);                          //Release board memory
void showBd(const Board &);                    //Display the board
bool findRow(const Board &,int,int *);         //Find lowest open row
int countD(const Board &,int,int,int,int,int); //Count pieces in one direction
bool winAt(const Board &,int,int);             //Check for four in a row
bool fullBd(const Board &);                    //Check for a full board
Record makeRc(const char []);                  //Create a player record
bool readRc(fstream &,int,Record &);           //Read a record by position
bool writeRc(fstream &,int,const Record &);    //Write a record by position
bool openDb(fstream &);                        //Open the leaderboard file
int recCnt(fstream &);                         //Count saved records
bool validRc(const Record &);                  //Check saved record values
int findRc(fstream &,const char [],int);       //Find a player record
bool updRec(fstream &,const char [],bool,int); //Update one player record
bool saveHist(const Player &,const Player &);  //Append a completed match
void saveWin(const Player &,const Player &);   //Save a completed match
bool ahead(const Record &,const Record &);     //Compare leaderboard records
void showRec();                                //Display sorted leaderboard
void showHist();                               //Display one player match history
void play();                                   //Play one game
void rules();                                  //Display the rules

//Program Execution Begins Here
int main(){

    //Declare Variables and Initialize
    int choice=0;                           //Main menu selection
    cout<<"CONNECT FOUR"<<endl;

    //Main Menu
    while(choice!=5){
        cout<<endl<<"1. New Game"<<endl;
        cout<<"2. Leaderboard"<<endl;
        cout<<"3. Player History"<<endl;
        cout<<"4. Rules"<<endl;
        cout<<"5. Exit"<<endl;
        cout<<"Choice: ";
        choice=getNum(1,5);
        if(choice==0) choice=5;
        switch(choice){
            case 1: play(); break;                 //Start a new game
            case 2: showRec(); break;              //Display player statistics
            case 3: showHist(); break;             //Display player match history
            case 4: rules(); break;                //Explain the game
            case 5: cout<<"Goodbye!"<<endl; break; //Exit
        }
    }
    return 0;
}

// Read an integer within the given limits.
int getNum(int low,int high){
    int num=0;
    bool good=false;
    while(!good && !cin.eof()){
        if(cin>>num && num>=low && num<=high){
            good=true;
        }else if(!cin.eof()){
            cout<<"Enter a number from "<<low<<" to "<<high<<": ";
        }
        if(!cin.eof()){
            cin.clear();                        
            cin.ignore(1000,'\n');
        }
    }
    return good?num:0;                     //zero signals end of input
}

// Read a player name into a C-string; false means input ended.
bool getName(char name[],int size){
    string temp;
    bool good=false;
    while(!good && getline(cin,temp)){
        if(temp.size()>0 && temp.size()<(unsigned)size){
            good=true;
        }else{
            cout<<"Enter 1 to "<<size-1<<" characters: ";
        }
    }
    if(good) strcpy(name,temp.c_str());       //copy into player name array
    return good;
}

// Compare names without regard to letter case.
bool sameNm(const char a[],const char b[]){
    int i=0;
    while(a[i]!='\0' && b[i]!='\0' &&
          toupper(a[i])==toupper(b[i])){
        i++;                                  //Compare next character
    }
    return a[i]=='\0' && b[i]=='\0';
}

// Initialize and return a Player structure.
Player makePl(const char name[],Cell piece){
    Player plyr={};
    strcpy(plyr.name,name);
    plyr.piece=piece;
    return plyr;
}

// Allocate the board; return its memory through a pointer parameter.
void makeBd(Board *board){
    board->rows=ROWS;
    board->cols=COLS;
    board->cell=new int*[ROWS];             //allocate pointers for each row
    for(int r=0;r<ROWS;r++){
        board->cell[r]=new int[COLS];       //allocate columns for this row
        for(int c=0;c<COLS;c++){
            board->cell[r][c]=EMPTY;
        }
    }
}

// Release the dynamically allocated board.
void freeBd(Board *board){
    if(board->cell!=0){
        for(int r=0;r<board->rows;r++){
            delete [] board->cell[r];
        }
        delete [] board->cell;
        board->cell=0;                       // reset pointer after deletion
    }
}

// Print the current board.
void showBd(const Board &board){
    cout<<endl<<" 1 2 3 4 5 6 7"<<endl;
    for(int r=0;r<board.rows;r++){
        for(int c=0;c<board.cols;c++){
            char mark='.';
            if(board.cell[r][c]==RED) mark='X';
            if(board.cell[r][c]==YELLOW) mark='O';
            cout<<' '<<mark;
        }
        cout<<endl;
    }
    cout<<endl;
}

// Find an available row and return it using a pointer parameter.
bool findRow(const Board &board,int col,int *row){
    *row=-1;                                                    //No available row yet
    for(int r=board.rows-1;r>=0 && *row==-1;r--){               //bottom to top search
        if(board.cell[r][col]==EMPTY) *row=r;
    }
    return *row!=-1;
}

// Count matching pieces from one position in one direction.
int countD(const Board &board,int row,int col,int dr,int dc,int val){
    int count=0;
    int r=row+dr;                                        //start beside last piece
    int c=col+dc;
    while(r>=0 && r<board.rows && c>=0 && c<board.cols &&
          board.cell[r][c]==val){                        //stop at edge or different piece
        count++;
        r+=dr;                                           //advance along this line
        c+=dc;
    }
    return count;
}

// Check the four possible lines through the last piece.
bool winAt(const Board &board,int row,int col){              //checks horizontal, vertical, and diagonal to find four in a row
    int val=board.cell[row][col];
    const int dr[4]={0,1,1,1};                               //row steps for four directions
    const int dc[4]={1,0,1,-1};                              //column steps for four directions
    bool won=false;
    for(int i=0;i<4;i++){
        int total=1+countD(board,row,col,dr[i],dc[i],val)    //include last piece
                   +countD(board,row,col,-dr[i],-dc[i],val); //count opposite side
        if(total>=4) won=true;                               //four or more in one line
    }
    return won;
}

// Check whether every column is full.
bool fullBd(const Board &board){
    bool full=true;
    for(int c=0;c<board.cols;c++){
        if(board.cell[0][c]==EMPTY) full=false;         //column has room
    }
    return full;
}

// Create a blank record for a player.
Record makeRc(const char name[]){
    Record rec={};
    strcpy(rec.name,name);
    return rec;
}

// Read a binary record at an indexed location.
bool readRc(fstream &file,int index,Record &rec){
    file.clear();
    file.seekg((long)index*sizeof(Record),ios::beg); //move to requested record
    if(!file) return false;
    file.read((char *)&rec,sizeof(rec));             //read one fixed-size record
    return !file.fail();
}

// Write a binary record at an indexed location.
bool writeRc(fstream &file,int index,const Record &rec){
    file.clear();
    file.seekp((long)index*sizeof(Record),ios::beg);            //move to write position
    if(!file) return false;
    file.write((const char *)&rec,sizeof(rec));                 //write one record
    file.flush();
    return !file.fail();
}

// Open the leaderboard for both input and output.
bool openDb(fstream &file){
    file.open("players.dat",ios::in|ios::out|ios::binary);      //Read and write records
    if(!file){
        file.clear();
        ofstream make("players.dat",ios::binary);
        if(!make) return false;
        make.close();
        file.open("players.dat",ios::in|ios::out|ios::binary);  //Read and write records
    }
    return !file.fail();
}

// Count records in the fixed-size binary file.
int recCnt(fstream &file){
    file.clear();
    file.seekg(0,ios::end);
    long bytes=(long)file.tellg();                              //Measure file length
    if(bytes<0 || bytes%(long)sizeof(Record)!=0) return -1;
    return (int)(bytes/sizeof(Record));
}

// Check that a saved name is a valid C-string.
bool validRc(const Record &rec){
    for(int i=0;i<SIZE;i++){
        if(rec.name[i]=='\0') return i>0;                       //name cant be empty
    }
    return false;                              
}

// Find a player's record or return the next unused index.
int findRc(fstream &file,const char name[],int count){
    Record rec={};
    int found=count;                                        //next index if player is new
    for(int i=0;i<count && found==count;i++){
        if(!readRc(file,i,rec)) return -1;                  //stop on read failure
        if(!validRc(rec)) return -1;                        //reject invalid record
        if(sameNm(rec.name,name)) found=i;
    }
    return found;
}

// Update one player at the chosen record position.
bool updRec(fstream &file,const char name[],bool won,int index){
    int count=recCnt(file);
    if(count<0 || index>count) return false;
    Record rec=makeRc(name);                                 //start with blank record
    if(index<count && !readRc(file,index,rec)) return false; //load an existing player
    rec.games++;                                             //record completed match
    if(won) rec.wins++;                                      //update win or loss
    else rec.loses++;
    return writeRc(file,index,rec);
}

// Append a finished match to the second data file.
bool saveHist(const Player &winner,const Player &loser){
    Match match={};
    strcpy(match.win,winner.name);
    strcpy(match.lose,loser.name);
    ofstream file("history.dat",ios::out|ios::app|ios::binary);
    if(!file) return false;
    file.write((char *)&match,sizeof(match));               //append match result to a seperate binary file
    return !file.fail();
}

// Save both player results and a match-history entry.
void saveWin(const Player &winner,const Player &loser){
    fstream file;
    if(!openDb(file)){
        cout<<"Could not open the leaderboard."<<endl;
        return;
    }
    int count=recCnt(file);
    if(count<0){
        cout<<"Invalid leaderboard file."<<endl;
        return;
    }
    int widx=findRc(file,winner.name,count);                 //find winner record
    int lidx=findRc(file,loser.name,count);                  //find loser record
    if(widx<0 || lidx<0){
        cout<<"Could not read valid player records."<<endl;
        return;
    }
    if(widx==count && lidx==count) lidx=count+1;             //use next index for second new player
    bool first=updRec(file,winner.name,true,widx);
    bool second=false;
    if(first) second=updRec(file,loser.name,false,lidx);     //update loser next
    if(!first || !second){
        cout<<"Could not finish leaderboard update."<<endl;
        return;
    }
    cout<<"Leaderboard updated."<<endl;
    if(!saveHist(winner,loser)){                             //save history after leaderboard
        cout<<"Could not save match history."<<endl;
    }
}

// Compare records for descending wins, then alphabetical name.
bool ahead(const Record &a,const Record &b){
    if(a.wins!=b.wins) return a.wins>b.wins;                  //compares win count to formulate leaderboard order
    return strcmp(a.name,b.name)<0;
}

// Display records sorted by wins using selection sort.
void showRec(){
    fstream file;
    if(!openDb(file)){
        cout<<"Could not open the leaderboard."<<endl;
        return;
    }
    int count=recCnt(file);
    if(count<0){
        cout<<"Invalid leaderboard file."<<endl;
        return;
    }
    if(count==0){
        cout<<"No completed matches yet."<<endl;
        return;
    }
    Record *recs=new Record[count];                       //hold records for sorting
    bool good=true;
    for(int i=0;i<count && good;i++){
        good=readRc(file,i,*(recs+i));                    //read into the next array element
        if(good) good=validRc(recs[i]);
    }
    if(good){
        for(int i=0;i<count-1;i++){                       //selection sort by wins
            int best=i;
            for(int j=i+1;j<count;j++){
                if(ahead(recs[j],recs[best])) best=j;
            }
            if(best!=i){
                Record temp=recs[i];
                recs[i]=recs[best];
                recs[best]=temp;
            }
        }
        cout<<endl<<left<<setw(32)<<"Player"<<right
            <<setw(7)<<"Wins"<<setw(8)<<"Losses"<<setw(8)<<"Games"<<endl;
        for(int i=0;i<count;i++){
            cout<<left<<setw(32)<<recs[i].name<<right
                <<setw(7)<<recs[i].wins<<setw(8)<<recs[i].loses
                <<setw(8)<<recs[i].games<<endl;
        }
    }else{
        cout<<"Could not read leaderboard."<<endl;
    }
    delete [] recs;                                     //release leaderboard memory
}

// Display saved matches involving one player.
void showHist(){
    char name[SIZE]={};
    cout<<"Enter player name: ";
    if(!getName(name,SIZE)) return;
    ifstream file("history.dat",ios::in|ios::binary);                      //open saved match history
    if(!file){
        cout<<"No saved match history available."<<endl;
        return;
    }
    Match match={};
    int games=0;
    int wins=0;
    int loses=0;
    cout<<endl<<"MATCH HISTORY FOR "<<name<<endl;
    while(file.read((char *)&match,sizeof(match))){                       //read each saved match 
        if(sameNm(name,match.win)){                                       //check if player won
            games++;
            wins++;
            cout<<"Match "<<games<<": Won against "<<match.lose<<endl;
        }else if(sameNm(name,match.lose)){                                //check if player lost
            games++;
            loses++;
            cout<<"Match "<<games<<": Lost to "<<match.win<<endl;
        }
    }
    if(file.bad() || (file.gcount()!=0)){                                 //incomplete record check
        cout<<"Could not read complete match history."<<endl;
        return;
    }
    if(games==0){
        cout<<"No matches found for this player."<<endl;
    }else{
        cout<<"Wins: "<<wins<<"  Losses: "<<loses<<endl;
    }
}

// Play one complete two-player game.
void play(){
    Game game={};
    game.board.cell=0;                                  //no memory allocated yet
    makeBd(&game.board);
    char name[SIZE]={};
    cout<<"Player 1 (X) name: ";
    if(!getName(name,SIZE)){
        freeBd(&game.board);
        return;
    }
    game.plyr[0]=makePl(name,RED);
    bool valid=false;
    while(!valid){
        cout<<"Player 2 (O) name: ";
        if(!getName(name,SIZE)){
            freeBd(&game.board);
            return;
        }
        valid=!sameNm(name,game.plyr[0].name);
        if(!valid) cout<<"Use a different player name."<<endl;
    }
    game.plyr[1]=makePl(name,YELLOW);
    game.turn=0;                            //player 1 moves first
    bool done=false;
    int winner=-1;
    while(!done){
        showBd(game.board);
        cout<<game.plyr[game.turn].name<<" ("
            <<(game.turn==0?'X':'O')<<"), choose column 1-7: ";
        int col=getNum(1,COLS)-1;
        if(col<0){
            freeBd(&game.board);
            return;
        }
        int row=-1;
        if(!findRow(game.board,col,&row)){
            cout<<"That column is full."<<endl;
        }else{
            game.board.cell[row][col]=game.plyr[game.turn].piece; //Drop piece
            if(winAt(game.board,row,col)){                        //Check last move for a win
                done=true;
                winner=game.turn;
            }else if(fullBd(game.board)){                         //Board filled without winner
                done=true;
            }else{
                game.turn=1-game.turn;                            //altrnate between two players
            }
        }
    }
    showBd(game.board);
    if(winner>=0){                                                //display winner
        cout<<game.plyr[winner].name<<" wins!"<<endl;       
        saveWin(game.plyr[winner],game.plyr[1-winner]);
    }else{
        cout<<"Draw game!"<<endl;
    }
    freeBd(&game.board);
}

// Display the game rules.
void rules(){
    cout<<endl<<"CONNECT FOUR RULES"<<endl;
    cout<<"Two players take turns choosing columns 1 through 7."<<endl;
    cout<<"Pieces fall to the lowest open row in that column."<<endl;
    cout<<"Connect four horizontally, vertically, or diagonally to win."<<endl;
    cout<<"A full board without a winner is a draw."<<endl;
}