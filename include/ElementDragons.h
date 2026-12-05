#ifndef ELEMENTDRAGONS_H
#define ELEMENTDRAGONS_H

#include "Dragon.h"


class FireDragon : public Dragon {
public:
    FireDragon(const std::string& name, int hp, int attack, int defense);
    FireDragon(const FireDragon& other);
    ~FireDragon();
    Dragon* clone() const override;
    int specialAttack(Dragon& target) override;
    std::string describeSpecial() const override;
    Dragon& levelUp() override;
};

class WaterDragon : public Dragon {
public:
    WaterDragon(const std::string& name, int hp, int attack, int defense);
    WaterDragon(const WaterDragon& other);
    ~WaterDragon();
    Dragon* clone() const override;
    int specialAttack(Dragon& target) override;
    std::string describeSpecial() const override;
    Dragon& levelUp() override;
};

class EarthDragon : public Dragon {
public:
    EarthDragon(const std::string& name, int hp, int attack, int defense);
    EarthDragon(const EarthDragon& other);
    ~EarthDragon();
    Dragon* clone() const override;
    int specialAttack(Dragon& target) override;
    std::string describeSpecial() const override;
    Dragon& levelUp() override;
};

class AirDragon : public Dragon {
public:
    AirDragon(const std::string& name, int hp, int attack, int defense);
    AirDragon(const AirDragon& other);
    ~AirDragon();
    Dragon* clone() const override;
    int specialAttack(Dragon& target) override;
    std::string describeSpecial() const override;
};

class IceDragon : public Dragon {
public:
    IceDragon(const std::string& name, int hp, int attack, int defense);
    IceDragon(const IceDragon& other);
    ~IceDragon();
    Dragon* clone() const override;
    int specialAttack(Dragon& target) override;
    std::string describeSpecial() const override;
};

class ElectricDragon : public Dragon {
public:
    ElectricDragon(const std::string& name, int hp, int attack, int defense);
    ElectricDragon(const ElectricDragon& other);
    ~ElectricDragon();
    Dragon* clone() const override;
    int specialAttack(Dragon& target) override;
    std::string describeSpecial() const override;
};

class NatureDragon : public Dragon {
public:
    NatureDragon(const std::string& name, int hp, int attack, int defense);
    NatureDragon(const NatureDragon& other);
    ~NatureDragon();
    Dragon* clone() const override;
    int specialAttack(Dragon& target) override;
    std::string describeSpecial() const override;
};

class DarkDragon : public Dragon {
public:
    DarkDragon(const std::string& name, int hp, int attack, int defense);
    DarkDragon(const DarkDragon& other);
    ~DarkDragon();
    Dragon* clone() const override;
    int specialAttack(Dragon& target) override;
    std::string describeSpecial() const override;
};

// Result of breeding (Dragon::operator+). Holds two elements, so the element text
// can never grow: always "A" or "A/B".
class HybridDragon : public Dragon {
public:
    HybridDragon(const std::string& name, int elementA, int elementB,
                 int hp, int attack, int defense);
    HybridDragon(const HybridDragon& other);
    ~HybridDragon();
    Dragon* clone() const override;
    int specialAttack(Dragon& target) override;
    std::string describeSpecial() const override;
};

#endif
