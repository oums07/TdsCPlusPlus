#ifndef PLAYER_H
#define PLAYER_H

#include <iostream>
#include <string>
#include <vector>
#include "Card.h"
#include "PokemonCard.h"
#include "EnergyCard.h"
#include "TrainerCard.h"

using namespace std;

class Player {
private:
    string playerName;
    vector<Card*> benchCards;
    vector<PokemonCard*> actionCards;

public:
    Player(string);
    ~Player();

    void addCardToBench(Card*);
    void activatePokemonCard(int);
    void attachEnergyCard(int, int);
    vector<Card*> displayBench();
    vector<PokemonCard*> displayAction();
    void attack(int, int, Player&, int);
    void useTrainer(int);
};

#endif