//System Libraries
#include <iostream>
#include <iomanip>
using namespace std;

//User Libraries
#include "Stats.h"
int getNum(int,int);
bool getName(char [],int);
bool sameNm(const char [],const char []);

// Initialize the statistics mode.
Stats::Stats(){
    cpu=false;
}

// Read a binary record at an indexed location.
bool Stats::readRc(fstream &file,int index,Record &rec){
    file.clear();
    file.seekg((long)index*(SIZE+4*sizeof(int)),ios::beg); //move to requested record
    if(!file) return false;
    rec.read(file);             //read one fixed-size record
    return !file.fail();
}

// Write a binary record at an indexed location.
bool Stats::writRc(fstream &file,int index,const Record &rec){
    file.clear();
    file.seekp((long)index*(SIZE+4*sizeof(int)),ios::beg);            //move to write position
    if(!file) return false;
    rec.write(file);                 //write one record
    file.flush();
    return !file.fail();
}

// Open the leaderboard for both input and output.
bool Stats::openDb(fstream &file){
    file.open((cpu?"playersC.dat":"players3.dat"),ios::in|ios::out|ios::binary);      //Read and write records
    if(!file){
        file.clear();
        fstream make((cpu?"playersC.dat":"players3.dat"),ios::out|ios::app|ios::binary);
        if(!make) return false;
        make.close();
        file.open((cpu?"playersC.dat":"players3.dat"),ios::in|ios::out|ios::binary);  //Read and write records
    }
    return !file.fail();
}

// Count records in the fixed-size binary file.
int Stats::recCnt(fstream &file){
    file.clear();
    file.seekg(0,ios::end);
    long bytes=(long)file.tellg();                              //Measure file length
    if(bytes<0 || bytes%(long)(SIZE+4*sizeof(int))!=0) return -1;
    return (int)(bytes/(SIZE+4*sizeof(int)));
}

// Find a player's record or return the next unused index.
int Stats::findRc(fstream &file,const char name[],int count){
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
bool Stats::updRec(fstream &file,const char name[],int result,int index){
    int count=recCnt(file);
    if(count<0 || index>count) return false;
    Record rec(name);                                 //start with blank record
    if(index<count && !readRc(file,index,rec)) return false; //load an existing player
    if(result==1) rec.addWin();                                      //update win or loss
    else if(result==0) rec.addLos();
    else rec.addDrw();
    return writRc(file,index,rec);
}

// Append a finished match to the second data file.
bool Stats::savHst(const AbsPlr &winner,const AbsPlr &loser,bool draw){
    Match match(winner.getNam(),loser.getNam(),draw);
    fstream file((cpu?"historyC.dat":"history3.dat"),ios::out|ios::app|ios::binary);
    if(!file) return false;
    match.write(file);               //append match result to a separate binary file
    return !file.fail();
}

// Save both player results and a match-history entry.
void Stats::savWin(const AbsPlr &winner,const AbsPlr &loser,bool draw,bool comp){
    cpu=comp;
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
    bool first=updRec(file,winner.getNam(),draw?2:1,widx);
    bool second=false;
    if(first) second=updRec(file,loser.getNam(),draw?2:0,lidx);     //update loser next
    if(!first || !second){
        cout<<"Could not finish leaderboard update."<<endl;
        return;
    }
    cout<<"Leaderboard updated."<<endl;
    if(!savHst(winner,loser,draw)){                             //save history after leaderboard
        cout<<"Could not save match history."<<endl;
    }
}

// Compare records using the selected sorting mode.
bool Stats::ahead(const Record &a,const Record &b,int mode){
    if(mode==2 && a.pct()!=b.pct()) return a.pct()>b.pct();
    if(mode==3 && a.getGam()!=b.getGam()) return a.getGam()>b.getGam();
    return b<a;
}

// Display records using selection sort.
void Stats::shwRec(){
    if(!sel()) return;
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
    cout<<"Sort by 1. Wins  2. Win percentage  3. Games: ";
    int mode=getNum(1,3);
    if(mode==0) return;
    Record *recs=new Record[count];                       //hold records for sorting
    bool good=true;
    for(int i=0;i<count && good;i++){
        good=readRc(file,i,recs[i]);                    //read into the next array element
        if(good) good=recs[i].valid();
    }
    if(good){
        for(int i=0;i<count-1;i++){                       //selection sort
            int best=i;
            for(int j=i+1;j<count;j++){
                if(ahead(recs[j],recs[best],mode)) best=j;
            }
            if(best!=i){
                Record temp=recs[i];
                recs[i]=recs[best];
                recs[best]=temp;
            }
        }
        cout<<endl<<left<<setw(32)<<"Player"<<right
            <<setw(7)<<"Wins"<<setw(8)<<"Losses"<<setw(7)<<"Draws"
            <<setw(8)<<"Games"<<setw(9)<<"Win %"<<endl;
        for(int i=0;i<count;i++){
            cout<<recs[i]<<endl;
        }
    }else{
        cout<<"Could not read leaderboard."<<endl;
    }
    delete [] recs;                                     //release leaderboard memory
}

// Display saved matches involving one player.
void Stats::shwHst(){
    if(!sel()) return;
    char name[SIZE]={};
    cout<<"Enter player name: ";
    if(!getName(name,SIZE)) return;
    fstream file((cpu?"historyC.dat":"history3.dat"),ios::in|ios::binary);                      //open saved match history
    if(!file){
        cout<<"No saved match history available."<<endl;
        return;
    }
    Match match={};
    int games=0;
    int wins=0;
    int loses=0;
    int draws=0;
    cout<<endl<<"MATCH HISTORY FOR "<<name<<endl;
    bool good=true;
    file.peek();
    while(good && file){
        good=match.read(file);
        if(good){                       //read each saved match
            if(match.isDrw() && (sameNm(name,match.getWin()) || sameNm(name,match.getLos()))){
                games++;
                draws++;
                cout<<"Match "<<games<<": Draw against "
                    <<(sameNm(name,match.getWin())?match.getLos():match.getWin())<<endl;
            }else if(sameNm(name,match.getWin())){                                       //check if player won
                games++;
                wins++;
                cout<<"Match "<<games<<": Won against "<<match.getLos()<<endl;
            }else if(sameNm(name,match.getLos())){                                //check if player lost
                games++;
                loses++;
                cout<<"Match "<<games<<": Lost to "<<match.getWin()<<endl;
            }
        }
        if(good) file.peek();
    }
    if(!good || !file.eof()){                                 //incomplete record check
        cout<<"Could not read complete match history."<<endl;
        return;
    }
    if(games==0){
        cout<<"No matches found for this player."<<endl;
    }else{
        cout<<"Wins: "<<wins<<"  Losses: "<<loses<<"  Draws: "<<draws<<endl;
    }
}

// Display a single player record.
void Stats::shwOne(){
    if(!sel()) return;
    char name[SIZE]={};
    cout<<"Enter player name: ";
    if(!getName(name,SIZE)) return;
    fstream file;
    if(!openDb(file)){
        cout<<"Could not open the leaderboard."<<endl;
        return;
    }
    int count=recCnt(file);
    int index=count<0?-1:findRc(file,name,count);
    Record rec;
    if(index>=0 && index<count && readRc(file,index,rec)){
        cout<<"Player: "<<rec.getNam()<<endl;
        cout<<"Wins: "<<rec.getWin()<<endl;
        cout<<"Losses: "<<rec.getLos()<<endl;
        cout<<"Draws: "<<rec.getDrw()<<endl;
        cout<<"Games: "<<rec.getGam()<<endl;
        cout<<"Win percentage: "<<fixed<<setprecision(1)<<rec.pct()<<"%"<<endl;
    }else cout<<"No player record available."<<endl;
}

// Compare the results of two players.
void Stats::head(){
    if(!sel()) return;
    char first[SIZE]={},second[SIZE]={};
    cout<<"First player: ";
    if(!getName(first,SIZE)) return;
    cout<<"Second player: ";
    if(!getName(second,SIZE)) return;
    if(sameNm(first,second)){
        cout<<"Use different names."<<endl;
        return;
    }
    fstream file((cpu?"historyC.dat":"history3.dat"),ios::in|ios::binary);
    if(!file){
        cout<<"No match history available."<<endl;
        return;
    }
    Match match;
    int wins=0,loses=0,draws=0;
    bool good=true;
    file.peek();
    while(good && file){
        good=match.read(file);
        if(good){
            bool a=sameNm(first,match.getWin()) && sameNm(second,match.getLos());
            bool b=sameNm(second,match.getWin()) && sameNm(first,match.getLos());
            if(a || b){
                if(match.isDrw()) draws++;
                else if(a) wins++;
                else loses++;
            }
        }
        if(good) file.peek();
    }
    if(!good || !file.eof()){
        cout<<"Could not read complete match history."<<endl;
        return;
    }
    cout<<first<<" wins: "<<wins<<endl;
    cout<<second<<" wins: "<<loses<<endl;
    cout<<"Draws: "<<draws<<endl;
}

// Select which match records to display.
bool Stats::sel(){
    cout<<"1. Human matches  2. Computer matches: ";
    int mode=getNum(1,2);
    cpu=mode==2;
    return mode!=0;
}
