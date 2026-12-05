#ifndef DRAGON_H
#define DRAGON_H

#include <iostream>
#include <string>
#include "Move.h"


class Dragon {
protected:                          // visible to the subclasses (was private in mid-sem)
    std::string name;
    std::string element;            // "Fire" or "Fire/Water" (built from the ids below)
    int  elementA, elementB;        // Element::Type ids, elementB = -1 for a pure dragon
    int  hp, maxHp;
    int  attack, defense;
    int  level;
    bool defending;
    Move moves[2];                  // COMPOSITION: [0] basic attack, [1] special
    static int  totalCreated;       // STATIC members
    static bool verbose;            // prints constructor/destructor order when true

    // Helpers for the subclasses. They are protected + static so a subclass can
    // change ANOTHER dragon without every field being public.
    static void breakGuard(Dragon& target);                 // clears target's defend
    static void reduceAttack(Dragon& target, int amount);   // lowers target's attack (min 1)
    // Performs the special move's base hit (damage with bonusPower extra), starts the
    // special's cooldown and returns the HP the target really lost.
    int strike(Dragon& target, int bonusPower);
    void trace(const std::string& what) const;              // prints only when verbose

public:
    // Single element dragon (elementB = -1) or a hybrid (two elements).
    Dragon(const std::string& name, int elementA, int elementB,
           int hp, int attack, int defense);
    Dragon(const Dragon& other);            // copy constructor
    virtual ~Dragon();                      // VIRTUAL destructor: delete via Dragon* is safe

    // ---- Polymorphic interface ----
    virtual Dragon* clone() const = 0;                  // virtual copy constructor
    virtual int  specialAttack(Dragon& target) = 0;     // each element does something different
    virtual std::string describeSpecial() const = 0;    // one line, shown on the stat card
    virtual Dragon& levelUp();                          // virtual: some elements grow differently

    // ---- Getters ----
    const std::string& getName() const;
    const std::string& getElement() const;
    int  getElementA() const;
    int  getElementB() const;
    int  getHp() const;
    int  getMaxHp() const;
    int  getAttack() const;
    int  getDefense() const;
    int  getLevel() const;
    int  getPower() const;          // attack*2 + defense + maxHp/10
    bool isFainted() const;
    bool isDefending() const;
    Move&       getMove(int index); // 0 = basic, 1 = special
    const Move& getMove(int index) const;

    // ---- Actions (chainable: they return *this) ----
    Dragon& heal(int amount);
    Dragon& defend();
    Dragon& endTurn();              // ticks move cooldowns, clears defend if needed

    // Percent multiplier from the element chart (150 strong, 100 normal, 50 weak).
    int multiplierAgainst(const Dragon& target) const;
    // Damage this dragon deals to target with a move of the given extra power,
    // including the element multiplier.
    int damageAgainst(const Dragon& target, int movePower) const;

    // ---- Operator overloading ----
    Dragon& operator-=(int damage);                 // take damage
    Dragon* operator+(const Dragon& other) const;   // breeding: NEW HybridDragon on the heap
    bool    operator==(const Dragon& other) const;  // compare by power
    bool    operator<(const Dragon& other) const;
    bool    operator>(const Dragon& other) const;
    Dragon& operator++();                           // prefix: level up
    Dragon* operator++(int);                        // postfix: returns a clone of the OLD state

    // ---- Friends ----
    friend std::ostream& operator<<(std::ostream& os, const Dragon& d);
    friend std::istream& operator>>(std::istream& is, Dragon& d);
    friend void showStats(const Dragon& d);

    static int  getTotalCreated();
    static void setVerbose(bool on);
    static bool isVerbose();
};

void showStats(const Dragon& d);    // full stat card

#endif
