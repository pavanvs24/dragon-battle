#include <iostream>
#include <iomanip>
#include <string>
#include "Player.h"

Player::Player(const std::string& name)
    : Team<Dragon>(MAX_DRAGONS), name(name), stage(1) {}

Player::Player(const Player& other)
    : Team<Dragon>(other), name(other.name), stage(other.stage) {}

Player& Player::operator=(const Player& other) {
    if (this != &other) {
        Team<Dragon>::operator=(other);
        name = other.name;
        stage = other.stage;
    }
    return *this;
}

Player::~Player() {}

Player& Player::addDragon(const Dragon& d) {
    add(d);
    return *this;
}

Dragon& Player::breed(int i, int j) {
    if (i == j) {
        throw BreedingException("A dragon cannot breed with itself");
    }
    if (isFull()) {
        throw TeamFullException(MAX_DRAGONS);
    }

    Dragon& first = getDragon(i);
    Dragon& second = getDragon(j);
    Dragon* child = first + second;     // returns heap-allocated HybridDragon*
    return addOwned(child);
}

Dragon& Player::getDragon(int index) {
    try {
        return get(index);
    }
    catch (const IndexException& e) {
        std::cout << "[" << name << "] " << e.what() << '\n';
        throw;
    }
}

const Dragon& Player::getDragon(int index) const {
    try {
        return get(index);
    }
    catch (const IndexException& e) {
        std::cout << "[" << name << "] " << e.what() << '\n';
        throw;
    }
}

int Player::getCount() const {
    return size();
}

bool Player::hasLivingDragon() const {
    return firstLivingIndex() != -1;
}

int Player::firstLivingIndex() const {
    for (int i = 0; i < size(); ++i) {
        if (!get(i).isFainted()) {
            return i;
        }
    }
    return -1;
}

Player& Player::healAll() {
    for (int i = 0; i < size(); ++i) {
        get(i).heal(get(i).getMaxHp());
    }
    return *this;
}

Player& Player::sortByPower() {
    sortDescending();
    return *this;
}

const std::string& Player::getName() const {
    return name;
}

int Player::getStage() const {
    return stage;
}

Player& Player::unlockNextStage() {
    if (stage < 3) {
        stage++;
    }
    return *this;
}

std::ostream& operator<<(std::ostream& os, const Player& p) {
    os << "Player: " << p.name << ", Stage: " << p.stage
       << ", Stable: (" << p.size() << ")\n";
    os << std::left
       << std::setw(4) << "No."
       << std::setw(12) << "Name"
       << std::setw(5) << "Lvl"
       << std::setw(10) << "HP"
       << std::setw(6) << "ATK"
       << std::setw(6) << "DEF"
       << std::setw(18) << "Element" << '\n';

    os << std::string(60, '-') << '\n';

    for (int i = 0; i < p.size(); ++i) {
        const Dragon& d = p.get(i);
        os << std::left
           << std::setw(4) << i + 1
           << std::setw(12) << d.getName()
           << std::setw(5) << d.getLevel()
           << std::setw(10) << std::to_string(d.getHp()) + "/" + std::to_string(d.getMaxHp())
           << std::setw(6) << d.getAttack()
           << std::setw(6) << d.getDefense()
           << std::setw(18) << d.getElement() << '\n';
    }
    return os;
}