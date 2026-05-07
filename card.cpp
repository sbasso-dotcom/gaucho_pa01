// card.cpp
// Author: Sara Basso
// Implementation of the classes defined in card.h
#include "card.h"
#include <iostream>
using namespace std;

int suitCheck(char s){
    if (s == 'h'){
        return 3;
    }
    if (s == 's'){
        return 2;
    }
    if (s == 'd'){
        return 1;
    }
    if (s == 'c'){
        return 0;
    }
    return -1;
}

int Card::getVal() const {
    return val;
}

char Card::getSuit() const {
    return suit;
}

bool Card::operator>(const Card& c) const{
    return c < *this;
}

bool Card::operator<(const Card& c) const {
    if (suitCheck(suit) != suitCheck(c.suit)){
        return suitCheck(suit) < suitCheck(c.suit);
    }
    return val < c.val;
}

bool Card::operator==(const Card& c) const {
    return suit == c.suit && val == c.val;
}

ostream& operator<<(ostream& out, const Card& card){
    out << card.getSuit() << " ";
    if (card.getVal() == 1){
        out << "a";
    }
    else if (card.getVal() == 11){
        out << "j";
    }
    else if (card.getVal() == 12){
        out << "q";
    }
    else if (card.getVal() == 13){
        out << "k";
    }
    else{
        out << card.getVal();
    }
    return out; 
}