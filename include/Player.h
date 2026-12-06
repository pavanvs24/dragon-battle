#ifndef PLAYER_H
#define PLAYER_H

#include <iostream>
#include <string>
#include "Dragon.h"
#include "Team.h"

class Player : private Team<Dragon> {
private:
    std::string name;
    int stage;                      // highest unlocked stage, starts at 1

public:
    static const int MAX_DRAGONS = 6;

    Player(const std::string& name = "Trainer");
    Player(const Player& other);                // deep copy
    Player& operator=(const Player& other);     // deep copy, self-assignment safe
    ~Player();

    // Stable management (throws TeamFullException, BreedingException, IndexException)
    Player& addDragon(const Dragon& d);         // adds a polymorphic clone; chainable
    Dragon& breed(int i, int j);                // breeds stable[i] + stable[j], returns child
    Dragon&       getDragon(int index);         // bounds-checked, rethrows IndexException
    const Dragon& getDragon(int index) const;
    int  getCount() const;
    bool hasLivingDragon() const;
    int  firstLivingIndex() const;              // -1 if all fainted
    Player& healAll();                          // chainable
    Player& sortByPower();                      // strongest first, chainable

    // Progress
    const std::string& getName() const;
    int  getStage() const;
    Player& unlockNextStage();                  // chainable

    friend std::ostream& operator<<(std::ostream& os, const Player& p);
};

#endif