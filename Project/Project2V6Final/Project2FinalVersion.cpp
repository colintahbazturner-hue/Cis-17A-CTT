/*
 * File:   Project2FinalVersion.cpp
 * Author: Colin Tahbaz-Turner
 * Created: December 19th, 2026 9:21 PM
 * Purpose:  Play Connect Four against a person or computer,
 *           save unfinished games, and display player statistics.
 */

//System Libraries
#include <iostream>
#include <string>
#include <cstring>
#include <cctype>
#include <cstdlib>
#include <ctime>

using namespace std;

//User Libraries
#include "AbsPlr.cpp"
#include "Board.cpp"
#include "Player.cpp"
#include "CpuPlr.cpp"
#include "Record.cpp"
#include "Match.cpp"
#include "Stats.cpp"
#include "Game.cpp"

//Global Constants Only, No Global Variables
//Like PI, e, Gravity, or conversions

//Function Prototypes Here
int getNum(int,int);                                    //Read a validated integer
bool getName(char [],int);                              //Read a player name
bool sameNm(const char [],const char []);               //Compare names ignoring case
void rules();                                           //Display the rules

//Program Execution Begins Here
int main(){

    //Declare Variables and Initialize
    srand(time(0));
    Game game;
    Stats &stats=game.getSts();
    int choice=0;                                       //Main menu selection
    cout<<"CONNECT FOUR"<<endl;

    //Main Menu
    while(choice!=8){
        cout<<endl<<"1. New Game"<<endl;
        cout<<"2. Resume Game"<<endl;
        cout<<"3. Leaderboard"<<endl;
        cout<<"4. Player History"<<endl;
        cout<<"5. Player Statistics"<<endl;
        cout<<"6. Head-to-head Statistics"<<endl;
        cout<<"7. Rules"<<endl;
        cout<<"8. Exit"<<endl;
        cout<<"Completed this session: "<<Game::getCnt()<<endl;
        cout<<"Choice: ";
        choice=getNum(1,8);
        if(choice==0) choice=8;
        switch(choice){
            case 1: game.play(); break;
            case 2: game.resume(); break;
            case 3: stats.shwRec(); break;
            case 4: stats.shwHst(); break;
            case 5: stats.shwOne(); break;
            case 6: stats.head(); break;
            case 7: rules(); break;
            case 8: cout<<"Goodbye!"<<endl; break;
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
    return good?num:0;                                  //zero signals end of input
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
    if(good) strcpy(name,temp.c_str());                 //copy into player name array
    return good;
}

// Compare names without regard to letter case.
bool sameNm(const char a[],const char b[]){
    int i=0;
    while(a[i]!='\0' && b[i]!='\0' &&
          toupper((unsigned char)a[i])==toupper((unsigned char)b[i])){
        i++;                                            //Compare next character
    }
    return a[i]=='\0' && b[i]=='\0';
}

// Display the game rules.
void rules(){
    cout<<endl<<"CONNECT FOUR RULES"<<endl;
    cout<<"Two players take turns choosing columns 1 through 7."<<endl;
    cout<<"Pieces fall to the lowest open row in that column."<<endl;
    cout<<"Connect four horizontally, vertically, or diagonally to win."<<endl;
    cout<<"A full board without a winner is a draw."<<endl;
    cout<<"Play another person or a computer at three difficulty levels."<<endl;
    cout<<"Choose 8 to save or 9 to abandon during your turn."<<endl;
}
