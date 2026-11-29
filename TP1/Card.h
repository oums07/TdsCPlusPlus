#ifndef CARD_H
#define CARD_H

#include <iostream>
#include <string>
using namespace std;

class Card {
protected:
    string cardName;

public:
    Card(string nom);
    virtual void displayInfo() = 0;
    string getName() const;
    virtual ~Card() = default;
};

#endif