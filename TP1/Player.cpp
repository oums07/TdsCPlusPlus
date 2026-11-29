#include "Player.h"

Player::Player(string nom) : playerName(nom) {
}

Player::~Player() {
    for (Card* card : benchCards) {
        delete card;
    }

    for (PokemonCard* pokemon : actionCards) {
        delete pokemon;
    }
}

void Player::addCardToBench(Card* card) {
    benchCards.push_back(card);
}

void Player::activatePokemonCard(int index) {
    if (index < 0 || index >= (int)benchCards.size()) {
        cout << "Invalid index" << endl;
        return;
    }

    PokemonCard* pokemon = (PokemonCard*) benchCards[index];

    actionCards.push_back(pokemon);
    benchCards.erase(benchCards.begin() + index);

    cout << playerName << " is activating a Pokemon Card: "
         << pokemon->getName() << endl;
}

void Player::attachEnergyCard(int energyIndex, int pokemonIndex) {
    if (energyIndex < 0 || energyIndex >= (int)benchCards.size()
        || pokemonIndex < 0 || pokemonIndex >= (int)actionCards.size()) {
        cout << "Invalid index" << endl;
        return;
    }

    EnergyCard* energy = (EnergyCard*) benchCards[energyIndex];
    PokemonCard* pokemon = actionCards[pokemonIndex];

    if (energy->getEnergyType() != pokemon->getType()) {
        cout << "Energy type does not match Pokemon type" << endl;
        return;
    }

    pokemon->addEnergy();

    cout << playerName << " is attaching Energy Card of type "
         << energy->getEnergyType()
         << " to the Pokemon " << pokemon->getName() << endl;

    benchCards.erase(benchCards.begin() + energyIndex);
    delete energy;
}

vector<Card*> Player::displayBench() {
    cout << "Bench cards for Player " << playerName << ":" << endl;

    for (int i = 0; i < (int)benchCards.size(); i++) {
        benchCards[i]->displayInfo();
    }

    return benchCards;
}

vector<PokemonCard*> Player::displayAction() {
    cout << "Action cards for Player " << playerName << ":" << endl;

    for (int i = 0; i < (int)actionCards.size(); i++) {
        actionCards[i]->displayInfo();
    }

    return actionCards;
}

void Player::attack(int pokemonIndex, int attackIndex,
                    Player& opponent, int targetIndex) {

    if (pokemonIndex < 0 || pokemonIndex >= (int)actionCards.size()
        || targetIndex < 0 || targetIndex >= (int)opponent.actionCards.size()) {
        cout << "Invalid Pokemon index" << endl;
        return;
    }

    PokemonCard* pokemon = actionCards[pokemonIndex];
    PokemonCard* target = opponent.actionCards[targetIndex];

    if (attackIndex < 0 || attackIndex >= pokemon->getAttackCount()) {
        cout << "Only " << pokemon->getAttackCount()
             << " attacks exist." << endl;
        return;
    }

    if (!pokemon->canAttack(attackIndex)) {
        cout << "Not enough energy to attack" << endl;
        return;
    }

    int damage = pokemon->getAttackDamage(attackIndex);

    cout << playerName << " attacking "
         << opponent.playerName << "'s Pokemon "
         << target->getName()
         << " with the Pokemon " << pokemon->getName()
         << " with its attack: "
         << pokemon->getAttackDescription(attackIndex) << endl;

    target->takeDamage(damage);

    cout << "Reducing " << damage << " from "
         << opponent.playerName << "'s Pokemon's HP" << endl;

    if (target->getHP() > 0) {
        cout << "Pokemon " << target->getName()
             << " is still alive" << endl;
    }
    else {
        cout << "Pokemon " << target->getName()
             << " is defeated" << endl;
    }
}

void Player::useTrainer(int index) {
    if (index < 0 || index >= (int)benchCards.size()) {
        cout << "Invalid index" << endl;
        return;
    }

    TrainerCard* trainer = (TrainerCard*) benchCards[index];

    cout << playerName
         << " is using the Trainer Card" << endl;

    trainer->applyEffect(actionCards);

    benchCards.erase(benchCards.begin() + index);
    delete trainer;
}