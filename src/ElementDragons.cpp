#include "ElementDragons.h"
#include "Element.h"
#include "Utils.h"

using namespace std;

// ---------------- FireDragon ----------------
FireDragon::FireDragon(const std::string& name, int hp, int attack, int defense)
    : Dragon(name, Element::FIRE, -1, hp, attack, defense) {
    moves[1] = Move("Flame Burst", 15, 3);
    trace("FireDragon constructor");
}

FireDragon::FireDragon(const FireDragon& other) : Dragon(other) {
    trace("FireDragon copy constructor");
}

FireDragon::~FireDragon() { trace("FireDragon destructor"); }

Dragon* FireDragon::clone() const { return new FireDragon(*this); }

int FireDragon::specialAttack(Dragon& target) {
    return strike(target, 6);
}

std::string FireDragon::describeSpecial() const { return "Burns the target: +6 bonus damage."; }

Dragon& FireDragon::levelUp() {
    Dragon::levelUp();
    attack += 1;                    // fire dragons gain extra attack
    return *this;
}

// ---------------- WaterDragon ----------------
WaterDragon::WaterDragon(const std::string& name, int hp, int attack, int defense)
    : Dragon(name, Element::WATER, -1, hp, attack, defense) {
    moves[1] = Move("Tidal Wave", 15, 3);
    trace("WaterDragon constructor");
}

WaterDragon::WaterDragon(const WaterDragon& other) : Dragon(other) {
    trace("WaterDragon copy constructor");
}

WaterDragon::~WaterDragon() { trace("WaterDragon destructor"); }

Dragon* WaterDragon::clone() const { return new WaterDragon(*this); }

int WaterDragon::specialAttack(Dragon& target) {
    int dealt = strike(target, 0);
    heal(10);
    return dealt;
}

std::string WaterDragon::describeSpecial() const { return "Hits, then heals the user for 10 HP."; }

Dragon& WaterDragon::levelUp() {
    Dragon::levelUp();
    maxHp += 5;                     // water dragons gain extra HP
    hp = maxHp;
    return *this;
}

// ---------------- EarthDragon ----------------
EarthDragon::EarthDragon(const std::string& name, int hp, int attack, int defense)
    : Dragon(name, Element::EARTH, -1, hp, attack, defense) {
    moves[1] = Move("Boulder Slam", 15, 3);
    trace("EarthDragon constructor");
}

EarthDragon::EarthDragon(const EarthDragon& other) : Dragon(other) {
    trace("EarthDragon copy constructor");
}

EarthDragon::~EarthDragon() { trace("EarthDragon destructor"); }

Dragon* EarthDragon::clone() const { return new EarthDragon(*this); }

int EarthDragon::specialAttack(Dragon& target) {
    int dealt = strike(target, 0);
    defend();
    return dealt;
}

std::string EarthDragon::describeSpecial() const { return "Hits, then the user braces (halves the next hit taken)."; }

Dragon& EarthDragon::levelUp() {
    Dragon::levelUp();
    defense += 1;                   // earth dragons gain extra defense
    return *this;
}

// ---------------- AirDragon ----------------
AirDragon::AirDragon(const std::string& name, int hp, int attack, int defense)
    : Dragon(name, Element::AIR, -1, hp, attack, defense) {
    moves[1] = Move("Gale Strike", 15, 3);
    trace("AirDragon constructor");
}

AirDragon::AirDragon(const AirDragon& other) : Dragon(other) {
    trace("AirDragon copy constructor");
}

AirDragon::~AirDragon() { trace("AirDragon destructor"); }

Dragon* AirDragon::clone() const { return new AirDragon(*this); }

int AirDragon::specialAttack(Dragon& target) {
    breakGuard(target);
    return strike(target, 0);
}

std::string AirDragon::describeSpecial() const { return "Breaks the target's guard, so Defend does not help."; }

// ---------------- IceDragon ----------------
IceDragon::IceDragon(const std::string& name, int hp, int attack, int defense)
    : Dragon(name, Element::ICE, -1, hp, attack, defense) {
    moves[1] = Move("Frost Bite", 15, 3);
    trace("IceDragon constructor");
}

IceDragon::IceDragon(const IceDragon& other) : Dragon(other) {
    trace("IceDragon copy constructor");
}

IceDragon::~IceDragon() { trace("IceDragon destructor"); }

Dragon* IceDragon::clone() const { return new IceDragon(*this); }

int IceDragon::specialAttack(Dragon& target) {
    int dealt = strike(target, 0);
    reduceAttack(target, 3);
    return dealt;
}

std::string IceDragon::describeSpecial() const { return "Hits and lowers the target's attack by 3."; }

// ---------------- ElectricDragon ----------------
ElectricDragon::ElectricDragon(const std::string& name, int hp, int attack, int defense)
    : Dragon(name, Element::ELECTRIC, -1, hp, attack, defense) {
    moves[1] = Move("Thunder Crash", 15, 3);
    trace("ElectricDragon constructor");
}

ElectricDragon::ElectricDragon(const ElectricDragon& other) : Dragon(other) {
    trace("ElectricDragon copy constructor");
}

ElectricDragon::~ElectricDragon() { trace("ElectricDragon destructor"); }

Dragon* ElectricDragon::clone() const { return new ElectricDragon(*this); }

int ElectricDragon::specialAttack(Dragon& target) {
    int dealt = strike(target, 8);
    hp = Utils::clampValue(hp - 5, 1, maxHp);
    return dealt;
}

std::string ElectricDragon::describeSpecial() const { return "+8 bonus damage, but the user takes 5 recoil (never faints)."; }

// ---------------- NatureDragon ----------------
NatureDragon::NatureDragon(const std::string& name, int hp, int attack, int defense)
    : Dragon(name, Element::NATURE, -1, hp, attack, defense) {
    moves[1] = Move("Vine Drain", 15, 3);
    trace("NatureDragon constructor");
}

NatureDragon::NatureDragon(const NatureDragon& other) : Dragon(other) {
    trace("NatureDragon copy constructor");
}

NatureDragon::~NatureDragon() { trace("NatureDragon destructor"); }

Dragon* NatureDragon::clone() const { return new NatureDragon(*this); }

int NatureDragon::specialAttack(Dragon& target) {
    int dealt = strike(target, 0);
    heal(8);
    return dealt;
}

std::string NatureDragon::describeSpecial() const { return "Hits, then drains 8 HP back to the user."; }

// ---------------- DarkDragon ----------------
DarkDragon::DarkDragon(const std::string& name, int hp, int attack, int defense)
    : Dragon(name, Element::DARK, -1, hp, attack, defense) {
    moves[1] = Move("Shadow Rend", 15, 3);
    trace("DarkDragon constructor");
}

DarkDragon::DarkDragon(const DarkDragon& other) : Dragon(other) {
    trace("DarkDragon copy constructor");
}

DarkDragon::~DarkDragon() { trace("DarkDragon destructor"); }

Dragon* DarkDragon::clone() const { return new DarkDragon(*this); }

int DarkDragon::specialAttack(Dragon& target) {
    return strike(target, target.getDefense());
}

std::string DarkDragon::describeSpecial() const { return "Ignores the target's defense completely."; }

// ---------------- HybridDragon ----------------
HybridDragon::HybridDragon(const std::string& name, int elementA, int elementB,
                           int hp, int attack, int defense)
    : Dragon(name, elementA, elementB, hp, attack, defense) {
    moves[1] = Move("Fusion Blast", 15, 3);
    trace("HybridDragon constructor");
}

HybridDragon::HybridDragon(const HybridDragon& other) : Dragon(other) {
    trace("HybridDragon copy constructor");
}

HybridDragon::~HybridDragon() { trace("HybridDragon destructor"); }

Dragon* HybridDragon::clone() const { return new HybridDragon(*this); }

int HybridDragon::specialAttack(Dragon& target) {
    return strike(target, 5);
}

std::string HybridDragon::describeSpecial() const { return "Combines both elements: +5 bonus damage."; }
