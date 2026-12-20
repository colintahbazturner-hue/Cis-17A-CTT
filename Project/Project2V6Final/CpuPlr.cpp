// Class implementation for computer move selection.

//System Libraries
#include <iostream>
#include <cstdlib>
#include <vector>
using namespace std;

//User Libraries
#include "CpuPlr.h"

// Initialize the computer player.
CpuPlr::CpuPlr(int level):Player("Computer",YELLOW){
    this->level=level;
}

// Find an immediate winning column for the given piece.
int CpuPlr::winCol(const Board &board,Cell color) const{
    int col=-1;
    for(int c=0;c<COLS && col<0;c++){
        int row;
        if(board.findRw(c,&row)){
            Board temp(board);
            temp.place(row,c,color);
            if(temp.winAt(row,c)) col=c;
        }
    }
    return col;
}

// Choose a move according to the difficulty.
int CpuPlr::getMov(const Board &board) const{
    vector<int> legal;                                  //available columns
    for(int c=0;c<COLS;c++){
        int row;
        if(board.findRw(c,&row)) legal.push_back(c);
    }
    if(legal.empty()) return -1;
    int col=-1;
    Cell other=piece==RED?YELLOW:RED;
    if(level>=2){
        col=winCol(board,piece);
        if(col<0) col=winCol(board,other);
    }
    if(level==3 && col<0){
        int order[COLS]={3,2,4,1,5,0,6};
        for(int i=0;i<COLS && col<0;i++){
            int row,c=order[i];
            if(board.findRw(c,&row)){
                Board temp(board);
                temp.place(row,c,piece);
                if(winCol(temp,other)<0) col=c;
            }
        }
    }
    if(col<0) col=legal[rand()%legal.size()];           //choose a random available column
    cout<<name<<" chooses column "<<col+1<<endl;
    return col;
}
