// card.h
// Author: Sara Basso
// All class declarations related to defining a single card go here

#ifndef CARD_H
#define CARD_H 
#include <iostream>
using namespace std;
class Card {
    public: 
        Card(char s, int v){
            suit = s;
            val = v;
        }
        Card(){
            suit = 0;
            val = 0;
        }
        bool operator==(const Card& c) const;
        bool operator<(const Card& c) const;
        bool operator>(const Card& c) const;
        int getVal() const;
        char getSuit() const;

    private:
        char suit;
        int val;
};

ostream& operator<<(ostream& out, const Card& card);

#endif
