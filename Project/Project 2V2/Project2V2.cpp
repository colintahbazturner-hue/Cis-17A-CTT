/*
 * File:   Project2V2.cpp
 * Author: Colin Tahbaz-Turner
 * Created: December 15, 2026 12:09 pm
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
#include "Record.h"
#include "Match.h"

//Global Constants Only, No Global Variables
//Like PI, e, Gravity, or conversions

//Function Prototypes Here
int getNum(int,int);                           //Read a validated integer
bool getName(char [],int);                     //Read a player name
bool sameNm(const char [],const char []);      //Compare names ignoring case
bool readRc(fstream &,int,Record &);           //Read a record by position
bool writeRc(fstream &,int,const Record &);    //Write a record by position
bool openDb(fstream &);                        //Open the leaderboard file
int recCnt(fstream &);                         //Count saved records
int findRc(fstream &,const char [],int);       //Find a player record
bool updRec(fstream &,const char [],bool,int); //Update one player record
bool saveHist(const Player &,const Player &);  //Append a completed match
void saveWin(const Player &,const Player &);   //Save a completed match
bool ahead(const Record &,const Record &);     //Compare leaderboard records
void showRec();                                //Display sorted leaderboard
void showHist();                               //Display one player match history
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
            case 1: {Game game; game.play();} break;                 //Start a new game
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

// Read a binary record at an indexed location.
bool readRc(fstream &file,int index,Record &rec){
    file.clear();
    file.seekg((long)index*(SIZE+3*sizeof(int)),ios::beg); //move to requested record
    if(!file) return false;
    rec.read(file);             //read one fixed-size record
    return !file.fail();
}

// Write a binary record at an indexed location.
bool writeRc(fstream &file,int index,const Record &rec){
    file.clear();
    file.seekp((long)index*(SIZE+3*sizeof(int)),ios::beg);            //move to write position
    if(!file) return false;
    rec.write(file);                 //write one record
    file.flush();
    return !file.fail();
}

// Open the leaderboard for both input and output.
bool openDb(fstream &file){
    file.open("players.dat",ios::in|ios::out|ios::binary);      //Read and write records
    if(!file){
        file.clear();
        fstream make("players.dat",ios::out|ios::binary);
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
    if(bytes<0 || bytes%(long)(SIZE+3*sizeof(int))!=0) return -1;
    return (int)(bytes/(SIZE+3*sizeof(int)));
}

// Find a player's record or return the next unused index.
int findRc(fstream &file,const char name[],int count){
    Record rec={};
    int found=count;                                        //next index if player is new
    for(int i=0;i<count && found==count;i++){
        if(!readRc(file,i,rec)) return -1;                  //stop on read failure
        if(!rec.valid()) return -1;                        //reject invalid record
        if(sameNm(rec.getNam(),name)) found=i;
    }
    return found;
}

// Update one player at the chosen record position.
bool updRec(fstream &file,const char name[],bool won,int index){
    int count=recCnt(file);
    if(count<0 || index>count) return false;
    Record rec(name);                                 //start with blank record
    if(index<count && !readRc(file,index,rec)) return false; //load an existing player
    if(won) rec.addWin();                                      //update win or loss
    else rec.addLos();
    return writeRc(file,index,rec);
}

// Append a finished match to the second data file.
bool saveHist(const Player &winner,const Player &loser){
    Match match(winner.getNam(),loser.getNam());
    fstream file("history.dat",ios::out|ios::app|ios::binary);
    if(!file) return false;
    match.write(file);               //append match result to a separate binary file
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
    int widx=findRc(file,winner.getNam(),count);                 //find winner record
    int lidx=findRc(file,loser.getNam(),count);                  //find loser record
    if(widx<0 || lidx<0){
        cout<<"Could not read valid player records."<<endl;
        return;
    }
    if(widx==count && lidx==count) lidx=count+1;             //use next index for second new player
    bool first=updRec(file,winner.getNam(),true,widx);
    bool second=false;
    if(first) second=updRec(file,loser.getNam(),false,lidx);     //update loser next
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
    if(a.getWin()!=b.getWin()) return a.getWin()>b.getWin();                  //compares win count to formulate leaderboard order
    return strcmp(a.getNam(),b.getNam())<0;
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
        good=readRc(file,i,recs[i]);                    //read into the next array element
        if(good) good=recs[i].valid();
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
            cout<<left<<setw(32)<<recs[i].getNam()<<right
                <<setw(7)<<recs[i].getWin()<<setw(8)<<recs[i].getLos()
                <<setw(8)<<recs[i].getGam()<<endl;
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
    fstream file("history.dat",ios::in|ios::binary);                      //open saved match history
    if(!file){
        cout<<"No saved match history available."<<endl;
        return;
    }
    Match match={};
    int games=0;
    int wins=0;
    int loses=0;
    cout<<endl<<"MATCH HISTORY FOR "<<name<<endl;
    while(match.read(file)){                       //read each saved match 
        if(sameNm(name,match.getWin())){                                       //check if player won
            games++;
            wins++;
            cout<<"Match "<<games<<": Won against "<<match.getLos()<<endl;
        }else if(sameNm(name,match.getLos())){                                //check if player lost
            games++;
            loses++;
            cout<<"Match "<<games<<": Lost to "<<match.getWin()<<endl;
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

// Display the game rules.
void rules(){
    cout<<endl<<"CONNECT FOUR RULES"<<endl;
    cout<<"Two players take turns choosing columns 1 through 7."<<endl;
    cout<<"Pieces fall to the lowest open row in that column."<<endl;
    cout<<"Connect four horizontally, vertically, or diagonally to win."<<endl;
    cout<<"A full board without a winner is a draw."<<endl;
}