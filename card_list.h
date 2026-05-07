// card_list.h
// Author: Sara Basso
// All class declarations related to defining a BST that represents a player's hand

#ifndef CARD_LIST_H
#define CARD_LIST_H
#include "card.h"
#include <iostream>
using namespace std;

class CardBST {
    private:
        struct Node {
            Card card;
            Node* parent;
            Node* left;
            Node* right;
            Node(const Card& c) {
                card = c;
                parent = nullptr;
                left = nullptr;
                right = nullptr;
            }
        };
        Node* root;
        void deleteBST(Node* n);
        void printBST(Node* n) const;
        Node* findMin(Node* n) const;   
        
    public:
        CardBST();
        ~CardBST();
        void print() const;
        bool contains(const Card& c) const;
        void insert(const Card& c);
        void remove(const Card& c);

        class Iterator {
            public:
                Iterator(Node* n);
                Card operator*() const;
                Iterator& operator++();
                Iterator& operator--();
                bool operator!=(const Iterator& other) const;
                bool operator==(const Iterator& other) const;
            private:
                Node* current; 
            };

            Iterator begin() const;
            Iterator end() const;
            Iterator rbegin() const;
            Iterator rend() const;
      
};

#endif
