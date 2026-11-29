#include "TrainerCard.h"

TrainerCard::TrainerCard(string nom, string effet)
    : Card(nom), trainerEffect(effet)
{
}

void TrainerCard::displayInfo() {
    cout << "Trainer Card - Name: " << cardName
         << ", Effect: " << trainerEffect << endl;
}

void TrainerCard::applyEffect(vector<PokemonCard*>& pokemons) {
    if (trainerEffect == "heal all your action pokemon") {
        for (int i = 0; i < pokemons.size(); i++) {
            pokemons[i]->heal();
        }
    }
}