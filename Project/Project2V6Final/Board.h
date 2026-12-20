// Class specification for the game board.

#ifndef BOARD_H
#define BOARD_H

#include "Const.h"

class Board {
    private:
        int rows;                                       //number of board rows
        int cols;                                       //number of board columns
        int **cell;                                     //pointer to 2D dynamic array
        int countD(int,int,int,int,int) const;
    public:
        Board();
        Board(const Board &);
        Board &operator=(const Board &);
        ~Board();
        void clear();
        void show() const;
        bool findRw(int,int *) const;
        bool place(int,int,Cell);
        bool winAt(int,int) const;
        bool full() const;
        int getRow() const {return rows;}
        int getCol() const {return cols;}
        int getCel(int,int) const;
};

#endif
