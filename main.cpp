// This file should implement the game using a custom implementation of a BST (based on your earlier BST implementation)
#include <iostream>
#include <fstream>
#include <string>
#include "card.h"
#include "card_list.h"
//Do not include set in this file

using namespace std;

int main(int argv, char** argc){
  if(argv < 3){
    cout << "Please provide 2 file names" << endl;
    return 1;
  }
  
  ifstream cardFile1 (argc[1]);
  ifstream cardFile2 (argc[2]);
  string line;

  if (cardFile1.fail() || cardFile2.fail() ){
    cout << "Could not open file " << argc[2];
    return 1;
  }

  //Read each file
  CardBST alice, bob;

  while (getline (cardFile1, line) && (line.length() > 0)){
    char suit = line[0];
    string val = line.substr(2);
    int value;
    if (val == "a"){
      value = 1;
    }
    else if (val == "j"){
      value = 11;
    }
    else if (val == "q"){
      value = 12;
    }
    else if (val == "k"){
      value = 13;
    }
    else {
      value = stoi(val);
    }
    alice.insert(Card(suit,value));
  }
  cardFile1.close();


  while (getline (cardFile2, line) && (line.length() > 0)){
    char suit = line[0];
    string val = line.substr(2);
    int value;
    if (val == "a"){
      value = 1;
    }
    else if (val == "j"){
      value = 11;
    }
    else if (val == "q"){
      value = 12;
    }
    else if (val == "k"){
      value = 13;
    }
    else {
      value = stoi(val);
    }
    bob.insert(Card(suit,value));
  }
  cardFile2.close();



  bool aturn = true;
  while (true){
    bool found = false;

    if (aturn == true){
      for (auto it = alice.begin(); it != alice.end(); ++it){
        if (bob.contains(*it)){
          cout << "Alice picked matching card " << *it << endl;
          Card match = *it;
          bob.remove(match);
          alice.remove(match);
          found = true;
          break;
        }
      }
    }
    else {

      for (auto it = bob.rbegin(); it != bob.rend(); --it){        
        if (alice.contains(*it)){
          cout << "Bob picked matching card " << *it << endl;
          alice.remove(*it);
          bob.remove(*it);
          found = true;
          break;
        }
      }
    }
    if (found == false){
      break;
    }
  aturn = !aturn;
  }
  cout << "\nAlice's cards:" << endl;
  for (auto it = alice.begin(); it != alice.end(); ++it){
    cout << *it << endl;
  }

  cout << "\nBob's cards:" << endl;
  for (auto it = bob.begin(); it != bob.end(); ++it){
    cout << *it << endl;
  }
  
  return 0;
}
