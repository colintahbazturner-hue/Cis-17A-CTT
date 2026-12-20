// Class implementation for board allocation, piece placement, and win detection.

//System Libraries
#include <iostream>
using namespace std;

//User Libraries
#include "Board.h"

// Allocate the game board.
Board::Board(){
    rows=ROWS;
    cols=COLS;
    cell=new int*[rows];
    for(int r=0;r<rows;r++){
        cell[r]=new int[cols];
    }
    clear();
}

// Clear the game board.
void Board::clear(){
    for(int r=0;r<rows;r++){
        for(int c=0;c<cols;c++){
            cell[r][c]=EMPTY;
        }
    }
}

// Release the dynamically allocated board.
Board::~Board(){
    for(int r=0;r<rows;r++){
        delete [] cell[r];
    }
    delete [] cell;
}

// Retrieve a piece or return -1 for invalid coordinates.
int Board::getCel(int row,int col) const{
    if(row<0 || row>=rows || col<0 || col>=cols) return -1;
    return cell[row][col];
}

// Place a piece in the lowest open row.
bool Board::place(int row,int col,Cell piece){
    int open=-1;
    if(!findRw(col,&open) || open!=row) return false;
    if(piece!=RED && piece!=YELLOW) return false;
    cell[row][col]=piece;
    return true;
}

// Print the current board.
void Board::show() const{
    cout<<endl<<" 1 2 3 4 5 6 7"<<endl;
    for(int r=0;r<rows;r++){
        for(int c=0;c<cols;c++){
            char mark='.';
            if(cell[r][c]==RED) mark='X';
            if(cell[r][c]==YELLOW) mark='O';
            cout<<' '<<mark;
        }
        cout<<endl;
    }
    cout<<endl;
}

// Find an available row and return it using a pointer parameter.
bool Board::findRw(int col,int *row) const{
    *row=-1;                                            //no available row yet
    if(col<0 || col>=cols) return false;
    for(int r=rows-1;r>=0 && *row==-1;r--){             //bottom to top search
        if(cell[r][col]==EMPTY) *row=r;
    }
    return *row!=-1;
}

// Count matching pieces from one position in one direction.
int Board::countD(int row,int col,int dr,int dc,int val) const{
    int count=0;
    int r=row+dr;                                       //start beside last piece
    int c=col+dc;
    while(r>=0 && r<rows && c>=0 && c<cols &&
          cell[r][c]==val){                             //stop at edge or different piece
        count++;
        r+=dr;                                          //advance along this line
        c+=dc;
    }
    return count;
}

// Check for four matching pieces along any of the four directions.
bool Board::winAt(int row,int col) const{
    if(getCel(row,col)<=EMPTY) return false;
    int val=cell[row][col];
    const int dr[4]={0,1,1,1};                          //row steps for four directions
    const int dc[4]={1,0,1,-1};                         //column steps for four directions
    bool won=false;
    for(int i=0;i<4;i++){
        int total=1+countD(row,col,dr[i],dc[i],val)     //include last piece
                   +countD(row,col,-dr[i],-dc[i],val);  //count opposite side
        if(total>=4) won=true;                          //four or more in one line
    }
    return won;
}

// Check whether every column is full.
bool Board::full() const{
    bool full=true;
    for(int c=0;c<cols;c++){
        if(cell[0][c]==EMPTY) full=false;               //column has room
    }
    return full;
}

// Allocate an independent copy of the board.
Board::Board(const Board &other){
    rows=other.rows;
    cols=other.cols;
    cell=new int*[rows];
    for(int r=0;r<rows;r++){
        cell[r]=new int[cols];
        for(int c=0;c<cols;c++) cell[r][c]=other.cell[r][c];
    }
}

// Copy the contents of a board of the same fixed dimensions.
Board &Board::operator=(const Board &other){
    if(this!=&other){
        for(int r=0;r<rows;r++){
            for(int c=0;c<cols;c++) cell[r][c]=other.cell[r][c];
        }
    }
    return *this;
}
