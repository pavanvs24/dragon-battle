#include <cstdlib>
#include "Battle.h"
#include "Utils.h"
#include "Exceptions.h"

// ---------------- BattleLog ----------------
BattleLog::BattleLog() : lines(0) {}

void BattleLog::log(const std::string& text) {
    ++lines;
    std::cout << "\n - " << text << "\n";
}

int BattleLog::getLines() const { return lines; }

// ---------------- Battle ----------------
Battle::Battle(Player &player, Player &enemy)
    : player(player), enemy(enemy), playerActive(0), enemyActive(0),
      turn(1), playerHealsLeft(3), enemyHealsLeft(3) {}

Battle::~Battle() {}

std::string Battle::title() const { return "BATTLE"; }

void Battle::showStatus() const
{
    const Dragon &mine = player.getDragon(playerActive);
    const Dragon &foe = enemy.getDragon(enemyActive);
    std::cout << "\n--- Stage " << player.getStage() << " | Turn " << turn << " ---\n";
    std::cout << "You:   " << mine.getName() << " "
              << Utils::hpBar(mine.getHp(), mine.getMaxHp()) << " "
              << mine.getHp() << "/" << mine.getMaxHp() << " "
              << "(" << mine.getElement() << ", Lv" << mine.getLevel() << ")\n";
    std::cout << "Enemy: " << foe.getName() << " "
              << Utils::hpBar(foe.getHp(), foe.getMaxHp()) << " "
              << foe.getHp() << "/" << foe.getMaxHp() << " "
              << "(" << foe.getElement() << ", Lv" << foe.getLevel() << ")\n";
}

std::string Battle::effectNote(const Dragon& attacker, const Dragon& target) const
{
    int m = attacker.multiplierAgainst(target);
    if (m > 100) return " It's super effective!";
    if (m < 100) return " It's not very effective...";
    return "";
}

void Battle::basicAttack(Dragon& attacker, Dragon& target)
{
    if (attacker.isFainted())
        throw DeadDragonException(attacker.getName());

    int damage = attacker.damageAgainst(target, attacker.getMove(0).getPower());
    int before = target.getHp();
    target -= damage;
    log(attacker.getName() + " uses " + attacker.getMove(0).getName() + " on " + target.getName()
        + " for " + std::to_string(before - target.getHp()) + " damage!" + effectNote(attacker, target));
}

void Battle::specialMove(Dragon& attacker, Dragon& target)
{
    if (attacker.isFainted())
        throw DeadDragonException(attacker.getName());
    if (!attacker.getMove(1).isReady())
        throw InvalidMoveException("Special is still under cooldown!");

    int dealt = attacker.specialAttack(target);        // POLYMORPHIC call: Fire, Water, Dark...
    log(attacker.getName() + " uses " + attacker.getMove(1).getName() + " on " + target.getName()
        + " for " + std::to_string(dealt) + " damage!" + effectNote(attacker, target));
    std::cout << "   (" << attacker.describeSpecial() << ")\n";   // POLYMORPHIC call
}

void Battle::healDragon(Dragon& d, int& healsLeft)
{
    if (d.isFainted())
        throw DeadDragonException(d.getName());
    if (healsLeft <= 0)
        throw InvalidMoveException("No heals left!");

    int before = d.getHp();
    d.heal(30);
    healsLeft--;
    log(d.getName() + " heals with " + std::to_string(d.getHp() - before) + " HP");
}

void Battle::doSwitch()
{
    for (int i = 0; i < player.getCount(); i++)
    {
        const Dragon &d = player.getDragon(i);
        std::cout << i + 1 << ". " << d.getName() << " " << d.getHp() << "/" << d.getMaxHp();
        if (d.isFainted())
        {
            std::cout << " (fainted)";
        }
        std::cout << "\n";
    }
    int pick = Utils::readInt("Switch to: ", 1, player.getCount()) - 1;
    if (pick == playerActive)
        throw InvalidMoveException("Already Fighting!");
    if (player.getDragon(pick).isFainted())
        throw DeadDragonException(player.getDragon(pick).getName());

    playerActive = pick;
    log("The player has picked " + player.getDragon(pick).getName());
}

bool Battle::playerTurn()
{
    while (true)
    {
        Dragon &mine = player.getDragon(playerActive);
        Dragon &foe = enemy.getDragon(enemyActive);

        std::cout << "1. Attack  2. Special  3. Defend  4. Heal (" << playerHealsLeft << " left)  5. Switch  6. Stats  7. Forfeit\n";
        int choice = Utils::readInt("Choose: ", 1, 7);
        try
        {
            switch (choice)
            {
            case 1:
                basicAttack(mine, foe);
                return true;
            case 2:
                specialMove(mine, foe);
                return true;
            case 3:
                mine.defend();
                log(mine.getName() + " braces for the next hit!");
                return true;
            case 4:
                healDragon(mine, playerHealsLeft);
                return true;
            case 5:
                doSwitch();
                return true;
            case 6:
                std::cout << "\n--- Your dragon ---\n";
                showStats(mine);
                std::cout << "\n--- Enemy dragon ---\n";
                showStats(foe);
                std::cout << "\n";
                break;
            case 7:
                std::cout << player.getName() << " forfeits the battle!\n";
                return false;
            }
        }
        catch (const InvalidMoveException &e)      // the turn is NOT used up: ask again
        {
            std::cout << "\n - " << e.what() << "\n";
        }
        catch (const DeadDragonException &e)
        {
            std::cout << "\n - " << e.what() << "\n";
        }
    }
}

void Battle::enemyTurn()
{
    std::cout << "# Enemy's Turn";
    Dragon &mine = enemy.getDragon(enemyActive);
    Dragon &foe = player.getDragon(playerActive);
    int roll = rand() % 100 + 1;

    if (roll <= 70)
    {
        basicAttack(mine, foe);
    }
    else if (roll <= 90)
    {
        mine.defend();
        log(mine.getName() + " braces for the next hit!");
    }
    else
    {
        try
        {
            if (mine.getHp() >= mine.getMaxHp() / 2)
                throw InvalidMoveException("not hurt enough to heal");
            healDragon(mine, enemyHealsLeft);
        }
        catch (const InvalidMoveException &)       // cannot heal: attack instead
        {
            basicAttack(mine, foe);
        }
    }
}

void Battle::switchIfFainted(Player &who, int &active)
{
    if (!who.getDragon(active).isFainted())
    {
        return;
    }
    int next = who.firstLivingIndex();
    log(who.getDragon(active).getName() + " fainted!");
    if (next != -1)
    {
        active = next;
        log(who.getDragon(next).getName() + " enters the battle arena!");
        std::cout << "\n";
    }
}

bool Battle::run()
{
    while (player.hasLivingDragon() && enemy.hasLivingDragon())
    {
        showStatus();
        player.getDragon(playerActive).endTurn();
        if (!playerTurn())
        {
            return false;
        }
        switchIfFainted(enemy, enemyActive);
        if (!enemy.hasLivingDragon())
        {
            break;
        }
        enemy.getDragon(enemyActive).endTurn();
        enemyTurn();                                // VIRTUAL: Battle or BossBattle version
        switchIfFainted(player, playerActive);
        if (!player.hasLivingDragon())
        {
            break;
        }
        turn++;
    }
    return player.hasLivingDragon();
}

// ---------------- BossBattle ----------------
BossBattle::BossBattle(Player &player, Player &enemy)
    : Battle(player, enemy)                         // base constructor runs first
{
    enemyHealsLeft = 5;                             // protected member of Battle
    log("A boss challenger appears! It can use its special move and heal 5 times.");
}

BossBattle::~BossBattle() {}

std::string BossBattle::title() const { return "BOSS BATTLE"; }

void BossBattle::enemyTurn()
{
    std::cout << "# Boss's Turn";
    Dragon &mine = enemy.getDragon(enemyActive);
    Dragon &foe = player.getDragon(playerActive);
    int roll = rand() % 100 + 1;

    try
    {
        if (roll <= 45)
            specialMove(mine, foe);                 // may throw: still on cooldown
        else if (roll <= 80)
            basicAttack(mine, foe);
        else if (roll <= 90)
        {
            mine.defend();
            log(mine.getName() + " braces for the next hit!");
        }
        else
            healDragon(mine, enemyHealsLeft);       // may throw: no heals left
    }
    catch (const InvalidMoveException &)
    {
        basicAttack(mine, foe);                     // fallback
    }
}
