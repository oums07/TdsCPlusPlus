#ifndef ENERGYCARD_H
#define ENERGYCARD_H

#include "Card.h"

class EnergyCard : public Card {
private:
    string EnergyType;

public:
    EnergyCard(string);
    void displayInfo() override;
    string getEnergyType();
};

#endif