// card_list.cpp
// Author: Sara Basso
// Implementation of the classes defined in card_list.h
#include "card_list.h"

CardBST::CardBST(){
    root = nullptr;
}

void CardBST::insert(const Card& c){
    Node* newNode = new Node(c);
    if (root == nullptr){
        root = newNode;
    }
    else {
        Node* curr = root;
        Node* parent = nullptr;
        while (curr != nullptr){
            parent = curr;
            if (c < curr->card){
                curr = curr->left;
            }
            else {
                curr = curr->right;
            }
        }
        newNode->parent = parent;
        if (c < parent->card){
            parent->left = newNode;
        }
        else {
            parent->right = newNode;
        }
    }
}

bool CardBST::contains(const Card& c) const{
    Node* tmp = root;
    if (tmp == nullptr){
        return false;
    }
    while (tmp != nullptr){
        if (tmp->card == c){
            return true;
        }
        else if (c < tmp->card){
            tmp = tmp->left;
        }
        else if (c > tmp->card){
            tmp = tmp->right;
        }
    }
    return false;
}

void CardBST::printBST(Node* n) const{
    if (n == nullptr){
        return;
    }
    printBST(n->left);
    cout << n->card << endl;
    printBST(n->right);
}

void CardBST::print() const {
    printBST(root);
}

void CardBST::deleteBST(Node* n){
    if (n == nullptr){
        return;
    }
    deleteBST(n->left);
    deleteBST(n->right);
    delete n;
}

CardBST::~CardBST(){
    deleteBST(root);
}

void CardBST::remove(const Card& c) {
    Node* curr = root;
    while (curr != nullptr){
        if (c == curr->card){
            break;
        }
        else if (c < curr->card){
            curr = curr->left;
        }
        else {
            curr = curr->right;
        }
    }
    if (curr == nullptr){
        return;
    }
    if (curr->left == nullptr && curr->right == nullptr){
        Node* check = curr->parent;
        if (curr == root){
            root = nullptr;
        }
        else {
            if (check->left == curr){
                check->left = nullptr;
            }
            else if (check->right == curr){
                check->right = nullptr;
            }
        }
        delete curr;
    } 
    else if (curr->left == nullptr || curr->right == nullptr){
        Node* child;
        if (curr->left != nullptr){
            child = curr->left;
        }
        else {
            child = curr->right;
        }
        if (curr == root){
            root = child;
        }
        else {
            Node* parent = curr->parent;
            if (parent->left == curr){
                parent->left = child;
            }
            else if (parent->right == curr){
                parent->right = child;
            }
        }
        child->parent = curr->parent;
        delete curr; 
    }
    else {
        Node* successor = findMin(curr->right);
        curr->card = successor->card;
        if (successor->right != nullptr){
            if (successor->parent->left == successor){
                successor->parent->left = successor->right;
            }
            else{
                successor->parent->right = successor->right;
            }
            successor->right->parent = successor->parent;
        }
        else {
            if (successor->parent->left == successor){
                successor->parent->left = nullptr;
            }
            else{
                successor->parent->right = nullptr;
            }
        } 
        delete successor;
    }
}

CardBST::Node* CardBST::findMin(Node* n) const {
    while (n->left != nullptr){
        n = n->left;
    }
    return n;
}

Card CardBST::Iterator::operator*() const{
    return current->card;
}

bool CardBST::Iterator:: operator==(const Iterator& other) const{
    return current == other.current;
}

bool CardBST::Iterator:: operator!=(const Iterator& other) const{
    return !(*this == other);
}

CardBST::Iterator& CardBST::Iterator::operator++(){
    if (current->right != nullptr){
        current = current->right;
        while (current->left != nullptr){
            current = current->left;
        }
    }
    else {
        Node* parent = current->parent;
        while (parent != nullptr && current == parent->right){
            current = parent;
            parent = parent->parent;
        }
        current = parent;
    }
    return *this; 
}
CardBST::Iterator& CardBST::Iterator::operator--(){
    if (current == nullptr){
        return *this;
    }
    
    if (current->left != nullptr){
        current = current->left;
        while (current->right != nullptr){
            current = current->right;
        }
    }
    else {
        Node* parent = current->parent;
        while (parent != nullptr && current == parent->left){
            current = parent;
            parent = parent->parent;
        }
        current = parent;
    }
    return *this; 
}

CardBST::Iterator CardBST::end() const {
    return Iterator(nullptr);
}

CardBST::Iterator CardBST::rend() const {
    return Iterator(nullptr);
}

CardBST::Iterator CardBST::begin() const{
    if (root == nullptr){
        return Iterator(nullptr);
    }
    Node* curr = root;
    while (curr->left != nullptr){
        curr = curr->left;
    }
    return Iterator(curr);
}

CardBST::Iterator CardBST::rbegin() const{
    if (root == nullptr){
        return Iterator(nullptr);
    }
    Node* curr = root;
    while (curr->right != nullptr){
        curr = curr->right;
    }
    return Iterator(curr);
}

CardBST::Iterator::Iterator(Node* n){
    current = n;
}