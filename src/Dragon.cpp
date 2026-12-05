#include "Dragon.h"
#include "ElementDragons.h"
#include "Element.h"
#include "Utils.h"
using namespace std;

int  Dragon::totalCreated = 0;
bool Dragon::verbose = false;

Dragon::Dragon(const std::string& name, int elementA, int elementB,
               int hp, int attack, int defense)
    : name(name), element(Element::label(elementA, elementB)),
      elementA(elementA), elementB(elementB == elementA ? -1 : elementB),
      hp(hp), maxHp(hp), attack(attack), defense(defense), level(1), defending(false) {
    moves[0] = Move("Bite", 0, 0);
    moves[1] = Move("Special", 15, 3);
    ++totalCreated;
    trace("Dragon constructor");
}

Dragon::Dragon(const Dragon& other)
    : name(other.name), element(other.element),
      elementA(other.elementA), elementB(other.elementB),
      hp(other.hp), maxHp(other.maxHp), attack(other.attack), defense(other.defense),
      level(other.level), defending(other.defending) {
    moves[0] = other.moves[0];
    moves[1] = other.moves[1];
    ++totalCreated;
    trace("Dragon copy constructor");
}

Dragon::~Dragon() {
    if (verbose)
        cout << "  [Dragon destroyed] " << name << " (" << element << ") removed from memory" << endl;
}

// ---- Protected helpers ----
void Dragon::breakGuard(Dragon& target) { target.defending = false; }

void Dragon::reduceAttack(Dragon& target, int amount) {
    target.attack = Utils::clampValue(target.attack - amount, 1, target.attack);
}

int Dragon::strike(Dragon& target, int bonusPower) {
    int damage = damageAgainst(target, moves[1].getPower() + bonusPower);
    int before = target.hp;
    target -= damage;
    moves[1].use();
    return before - target.hp;
}

void Dragon::trace(const std::string& what) const {
    if (verbose) cout << "  [" << what << "] " << name << endl;
}

// ---- Getters ----
const std::string& Dragon::getName() const { return name; }
const std::string& Dragon::getElement() const { return element; }
int  Dragon::getElementA() const { return elementA; }
int  Dragon::getElementB() const { return elementB; }
int  Dragon::getHp() const { return hp; }
int  Dragon::getMaxHp() const { return maxHp; }
int  Dragon::getAttack() const { return attack; }
int  Dragon::getDefense() const { return defense; }
int  Dragon::getLevel() const { return level; }
int  Dragon::getPower() const { return attack * 2 + defense + maxHp / 10; }
bool Dragon::isFainted() const { return hp <= 0; }
bool Dragon::isDefending() const { return defending; }
Move&       Dragon::getMove(int index) { return moves[index]; }
const Move& Dragon::getMove(int index) const { return moves[index]; }

// ---- Actions (chainable) ----
Dragon& Dragon::heal(int amount) {
    hp = Utils::clampValue(hp + amount, 0, maxHp);
    return *this;
}

Dragon& Dragon::defend() {
    defending = true;
    return *this;
}

Dragon& Dragon::endTurn() {
    for (int i = 0; i < 2; i++) {
        moves[i].tick();
    }
    defending = false;
    return *this;
}

Dragon& Dragon::levelUp() {
    level++; maxHp += 10;
    attack += 2; defense += 1; hp = maxHp;
    return *this;
}

int Dragon::multiplierAgainst(const Dragon& target) const {
    // Best of my elements, against the average of the target's elements.
    int best = 0;
    for (int i = 0; i < 2; ++i) {
        int mine = (i == 0) ? elementA : elementB;
        if (mine < 0) continue;
        int sum = Element::multiplier(mine, target.elementA);
        int n = 1;
        if (target.elementB >= 0) {
            sum += Element::multiplier(mine, target.elementB);
            n = 2;
        }
        int avg = sum / n;
        if (avg > best) best = avg;
    }
    return best;
}

int Dragon::damageAgainst(const Dragon& target, int movePower) const {
    int damage = attack + movePower - target.defense;
    if (damage < 1) damage = 1;
    damage = damage * multiplierAgainst(target) / 100;
    if (damage < 1) damage = 1;
    return damage;
}

// ---- Operators ----
Dragon& Dragon::operator-=(int damage) {
    if (defending) {
        damage /= 2;
        if (damage < 1) damage = 1;
        defending = false;
    }
    hp -= damage;
    if (hp < 0) hp = 0;
    return *this;
}

bool Dragon::operator==(const Dragon& other) const { return getPower() == other.getPower(); }
bool Dragon::operator<(const Dragon& other) const { return getPower() < other.getPower(); }
bool Dragon::operator>(const Dragon& other) const { return getPower() > other.getPower(); }

Dragon& Dragon::operator++() {
    levelUp();                      // virtual call: the real subclass decides how it grows
    return *this;
}

Dragon* Dragon::operator++(int) {
    Dragon* old = clone();          // snapshot of the old state; the CALLER deletes it
    levelUp();
    return old;
}

Dragon* Dragon::operator+(const Dragon& other) const {
    int n1 = name.length(), n2 = other.name.length();
    std::string childName = name.substr(0, n1 / 2) + other.name.substr(n2 / 2);

    int childHp      = (maxHp + other.maxHp) / 2;               // average of the two maxHp
    int childAttack  = (attack + other.attack) / 2 + 2;         // average, then + 2
    int childDefense = (defense + other.defense) / 2 + 2;       // average, then + 2

    // The child takes the PRIMARY element of each parent, so the element text can
    // never grow beyond "A/B". The caller owns the returned object.
    return new HybridDragon(childName, elementA, other.elementA,
                            childHp, childAttack, childDefense);
}

// ---- Friends ----
std::ostream& operator<<(std::ostream& os, const Dragon& d) {
    return os << d.name << " (" << d.element << ", Lv" << d.level << ") HP " << d.hp << "/" << d.maxHp;
}

std::istream& operator>>(std::istream& is, Dragon& d) {
    std::string elementName;
    is >> d.name >> elementName >> d.hp >> d.attack >> d.defense;
    int id = Element::idOf(elementName);
    if (id >= 0) {
        d.elementA = id;
        d.elementB = -1;
        d.element = elementName;
    }
    d.maxHp = d.hp;
    d.defending = false;
    d.level = 1;
    return is;
}

void showStats(const Dragon& d) {
    cout << "=== Dragon Stats ===\n";
    cout << "Name: " << d.name << " (" << d.element << ", Lv" << d.level << ") " << endl;
    cout << "HP: " << d.hp << "/" << d.maxHp << endl;
    cout << "Attack: " << d.attack << " Defense: " << d.defense << endl;
    cout << "Power: " << d.getPower() << endl;
    cout << "Status: " << (d.defending ? "Defending" : "Not defending") << endl;
    cout << "Moves:\n";
    for (int i = 0; i < 2; ++i) {
        cout << "  [" << i << "] " << d.moves[i].getName() << " (Power: " << d.moves[i].getPower()
             << ", " << (d.moves[i].isReady() ? "Ready" : "Cooldown") << ")" << endl;
    }
    cout << "Special effect: " << d.describeSpecial() << endl;   // virtual call
}

int  Dragon::getTotalCreated() { return totalCreated; }
void Dragon::setVerbose(bool on) { verbose = on; }
bool Dragon::isVerbose() { return verbose; }
