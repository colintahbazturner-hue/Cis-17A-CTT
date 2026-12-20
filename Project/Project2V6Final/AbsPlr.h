// Class specification for the abstract player.

#ifndef ABSPLR_H
#define ABSPLR_H
#include "Board.h"

class AbsPlr {
    public:
        virtual ~AbsPlr();
        virtual int getMov(const Board &) const=0;
        virtual const char *getNam() const=0;
        virtual Cell getPce() const=0;
};
#endif
