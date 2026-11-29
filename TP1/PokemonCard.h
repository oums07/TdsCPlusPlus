#ifndef POKEMONCARD_H
#define POKEMONCARD_H

#include "Card.h"
#include <vector>
#include <tuple>
using namespace std;

typedef vector<tuple<int,int,string,int>> attack;

class PokemonCard : public Card {
private:
    string pokemonType;
    string familyName;
    int evolutionLevel;
    int maxHP;
    int hp;
    attack attacks;

public:
    PokemonCard(string, string, string, int, int,
                int, string, int, int, string, int);

    void displayInfo() override;
    void heal();
    void takeDamage(int);
    void addEnergy();
    int getAttackDamage(int);
    string getAttackDescription(int);
    bool canAttack(int);
    int getAttackCount();
    int getHP();
    string getType();
};

#endif