#include "EnergyCard.h"

EnergyCard::EnergyCard(string type)
    : Card("Energy"), EnergyType(type)
{
}

void EnergyCard::displayInfo() {
    cout << "Energy Card - Type: " << EnergyType << endl;
}

string EnergyCard::getEnergyType() {
    return EnergyType;
}