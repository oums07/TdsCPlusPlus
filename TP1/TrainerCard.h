#ifndef TRAINERCARD_H
#define TRAINERCARD_H

#include "Card.h"
#include "PokemonCard.h"
#include <vector>

class TrainerCard : public Card {
private:
    string trainerEffect;

public:
    TrainerCard(string, string = "heal all your action pokemon");
    void displayInfo() override;
    void applyEffect(vector<PokemonCard*>&);
};

#endif