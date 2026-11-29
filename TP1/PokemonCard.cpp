#include "PokemonCard.h"

PokemonCard::PokemonCard(
    string nom,
    string type,
    string famille,
    int level,
    int max_hp,
    int cout1,
    string description1,
    int degats1,
    int cout2,
    string description2,
    int degats2
) : Card(nom),
    pokemonType(type),
    familyName(famille),
    evolutionLevel(level),
    maxHP(max_hp),
    hp(max_hp)
{
    attacks.push_back(make_tuple(cout1, 0, description1, degats1));
    attacks.push_back(make_tuple(cout2, 0, description2, degats2));
}

void PokemonCard::displayInfo() {
    cout << "Pokemon Card - Name: " << cardName
         << ", Type: " << pokemonType
         << ", Evolution Level: " << evolutionLevel
         << " of the family " << familyName
         << ", HP: " << hp << endl;

    cout << "Attacks:" << endl;

    for (int i = 0; i < (int)attacks.size(); i++) {
        cout << "Attack #" << i << ":" << endl;
        cout << "Attack cost: " << get<0>(attacks[i]) << endl;
        cout << "Attack current energy storage: "
             << get<1>(attacks[i]) << endl;
        cout << "Attack description: "
             << get<2>(attacks[i]) << endl;
        cout << "Attack damage: "
             << get<3>(attacks[i]) << endl;
    }
}

void PokemonCard::heal() {
    hp = maxHP;
}

void PokemonCard::takeDamage(int damage) {
    hp -= damage;

    if (hp < 0) {
        hp = 0;
    }
}

void PokemonCard::addEnergy() {
    for (int i = 0; i < (int)attacks.size(); i++) {
        get<1>(attacks[i])++;
    }
}

bool PokemonCard::canAttack(int index) {
    if (index < 0 || index >= (int)attacks.size()) {
        return false;
    }

    return hp > 0 &&
           get<1>(attacks[index]) >= get<0>(attacks[index]);
}

int PokemonCard::getAttackDamage(int index) {
    return get<3>(attacks[index]);
}

string PokemonCard::getAttackDescription(int index) {
    return get<2>(attacks[index]);
}

int PokemonCard::getAttackCount() {
    return attacks.size();
}

int PokemonCard::getHP() {
    return hp;
}

string PokemonCard::getType() {
    return pokemonType;
}