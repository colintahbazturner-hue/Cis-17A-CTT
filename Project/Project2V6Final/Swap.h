// Function template for swapping two values.

#ifndef SWAP_H
#define SWAP_H

// Exchange two values of the same type.
template<class T>
void swapVl(T &a,T &b){
    T temp=a;
    a=b;
    b=temp;
}

#endif
