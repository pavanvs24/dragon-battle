#ifndef BATTLE_H
#define BATTLE_H

#include <string>
#include "Player.h"


class BattleLog {
private:
    int lines;                              // messages printed so far
protected:
    BattleLog();
    void log(const std::string& text);      // prints " - text"
    int  getLines() const;
};

class Battle : protected BattleLog {
protected:                                  // protected so BossBattle can use them
    Player& player;                         // references: set in the initializer list
    Player& enemy;
    int playerActive;                       // index of the dragon currently fighting
    int enemyActive;
    int turn;
    int playerHealsLeft;
    int enemyHealsLeft;

    // Moves. They throw InvalidMoveException / DeadDragonException on illegal actions.
    void basicAttack(Dragon& attacker, Dragon& target);
    void specialMove(Dragon& attacker, Dragon& target);
    void healDragon(Dragon& d, int& healsLeft);
    std::string effectNote(const Dragon& attacker, const Dragon& target) const;

    virtual void enemyTurn();               // VIRTUAL: BossBattle replaces the enemy AI

private:
    void showStatus() const;
    bool playerTurn();                      // false if the player forfeits
    void doSwitch();                        // asks for a dragon, throws if it is not allowed
    void switchIfFainted(Player& who, int& active);

public:
    Battle(Player& player, Player& enemy);
    virtual ~Battle();                      // virtual: deleting through Battle* is safe
    virtual std::string title() const;      // banner text
    bool run();                             // true if the player wins
};

// PUBLIC INHERITANCE + overriding: the stage 3 fight against a stronger enemy AI.
class BossBattle : public Battle {
protected:
    void enemyTurn() override;
public:
    BossBattle(Player& player, Player& enemy);
    ~BossBattle();
    std::string title() const override;
};

#endif
