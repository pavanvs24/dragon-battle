#include "Game.h"
#include "Battle.h"
#include "ElementDragons.h"
#include "Exceptions.h"
#include "Utils.h"
#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <ctime>


Game::Game() : catalog(CATALOG_SIZE), player(nullptr) {
    std::cout << "\n[Building Catalog...]\n";
    buildCatalog();
    std::cout << "[Catalog built successfully...]\n\n";
}

Game::~Game() {
    delete player;                              // the catalog cleans itself up
}

void Game::buildCatalog() {
    // Each element is its own subclass. The catalog stores them as Dragon* (polymorphism).
    catalog.addOwned(new FireDragon("Ember", 100, 26, 7));
    catalog.addOwned(new WaterDragon("Aqua", 100, 20, 10));
    catalog.addOwned(new EarthDragon("Rocky", 100, 18, 14));
    catalog.addOwned(new AirDragon("Gale", 100, 24, 8));
    catalog.addOwned(new IceDragon("Frost", 100, 22, 11));
    catalog.addOwned(new ElectricDragon("Spark", 100, 28, 6));
    catalog.addOwned(new NatureDragon("Leafy", 100, 19, 12));
    catalog.addOwned(new DarkDragon("Shade", 100, 25, 9));
}

void Game::firstRunSetup() {
    //Trainer Name
    std::string name;
    while (true) {
        name = Utils::readLine("\nEnter your trainer name: ");
        if (name.size() == 0) {
            name = "Trainer";
            std::cout << "\nOK then, We will address you as Trainer :)";
            break;
        }
        else if (name.size() < 3)
            std::cout << "Name should have at least 3 characters.";
        else if (name.size() > 10)
            std::cout << "Name should not have more than 10 characters.";
        else {
            std::cout << "\nWelcome " << name << " !";
            break;
        }
    }
    player = new Player(name);

    //Starter selection
    std::cout << "\nNow, let's get your Starter Dragons set up !\n";
    showCatalog();
    std::cout << '\n';
    int one = Utils::readInt("First Dragon number: ", 1, CATALOG_SIZE);
    player->addDragon(catalog.get(one - 1));
    std::cout << " - " << catalog.get(one - 1).getName() << " joined your stable !\n\n";
    int two = Utils::readInt("Second Dragon number: ", 1, CATALOG_SIZE);
    player->addDragon(catalog.get(two - 1));
    std::cout << " - " << catalog.get(two - 1).getName() << " joined your stable !\n\n";

    std::cout << "Nice... You are all Set to Go !";
}

void Game::mainMenu() {
    int option = 0;
    while (option != 7) {
        std::cout << '\n';
        Utils::banner("MAIN MENU");
        std::cout << "1. Battle (next stage)\n"
                  << "2. Breed Dragons\n"
                  << "3. My Stable\n"
                  << "4. Sort Stable by Power\n"
                  << "5. How to Play\n"
                  << "6. Lifecycle Messages: " << (Dragon::isVerbose() ? "ON" : "OFF") << '\n'
                  << "7. Exit\n" << std::endl;
        option = Utils::readInt("Pick an option: ", 1, 7);

        try {
            switch (option) {
                case 1:
                    startBattle();
                    Utils::pause();
                    break;
                case 2:
                    breedMenu();
                    Utils::pause();
                    break;
                case 3:
                    showStable();
                    Utils::pause();
                    break;
                case 4:
                    sortMenu();
                    Utils::pause();
                    break;
                case 5:
                    howToPlay();
                    Utils::pause();
                    break;
                case 6:
                    toggleLifecycle();
                    break;
                case 7:
                    std::cout << "\nQuitting the Game... See Ya !\n";
                    break;
            }
        }
        catch (const GameException& e) {        // last safety net: the game never crashes
            std::cout << "\n - Something went wrong: " << e.what() << '\n';
        }
    }
}

void Game::startBattle() {
    std::cout << "\n - Preparing the Battlefield...\n";
    int stage = player->getStage();

    int chosen[SQUAD_MAX];
    Player squad = buildSquad(SQUAD_MAX, chosen);
    Player enemy = buildEnemy(stage);

    for (int s = 1; s < stage; s++)
        squad.unlockNextStage();

    // Base-class pointer, derived-class object: run() and title() are decided at runtime.
    Battle* battle;
    if (stage == 3)
        battle = new BossBattle(squad, enemy);
    else
        battle = new Battle(squad, enemy);

    bool won = false;
    try {
        Utils::banner(battle->title());
        won = battle->run();
    }
    catch (...) {                               // free the battle, then pass the error on
        delete battle;
        throw;
    }
    delete battle;                              // virtual destructor

    if (won) {
        //Level up the ORIGINAL dragons (the squad was only a copy)
        for (int i = 0; i < squad.getCount(); i++)
            ++player->getDragon(chosen[i]);

        player->unlockNextStage();
        std::cout << "\n - Stage " << stage << " Cleared !";
        std::cout << "\n - Your Dragons grew stronger !\n";
    }
    else
        std::cout << "\n - DEFEAT...\n";
}

void Game::breedMenu() {
    if (player == nullptr)
        return;

    int n = player->getCount();
    showStable();
    if (n < 2) {
        std::cout << "\n - You need at least 2 dragons to breed\n";
        return;
    }

    std::cout << '\n';
    int first = Utils::readInt("Select first parent: ", 1, n);
    int second = Utils::readInt("Select second parent: ", 1, n);

    try {
        Dragon& child = player->breed(first - 1, second - 1);
        std::cout << "\n - A new dragon was born !\n\n";
        showStats(child);
    }
    catch (const BreedingException& e) {        // most specific handlers first
        std::cout << "\n - " << e.what() << '\n';
    }
    catch (const TeamFullException& e) {
        std::cout << "\n - Your stable is full. " << e.what() << '\n';
    }
    catch (const GameException& e) {            // anything else from the game
        std::cout << "\n - Oops, The breeding failed... " << e.what() << '\n';
    }
}

void Game::sortMenu() {
    player->sortByPower();
    std::cout << "\n - Stable sorted, strongest dragon first.\n";
    showStable();
}

void Game::toggleLifecycle() {
    Dragon::setVerbose(!Dragon::isVerbose());
    std::cout << "\n - Lifecycle messages are now " << (Dragon::isVerbose() ? "ON" : "OFF") << '\n';
}

void Game::showStable() const {
    Utils::banner("STABLE");
    std::cout << *player;
}

void Game::showCatalog() const {
    std::cout << '\n';
    std::cout << std::left
              << std::setw(4) << "No."
              << std::setw(12) << "Name"
              << std::setw(12) << "Element"
              << std::setw(8) << "HP"
              << std::setw(8) << "ATK"
              << std::setw(8) << "DEF" << '\n';

    std::cout << std::string(52, '-') << '\n';

    for (int i = 0; i < catalog.size(); i++) {
        const Dragon& d = catalog.get(i);
        std::cout << std::setw(4) << i + 1
                  << std::setw(12) << d.getName()
                  << std::setw(12) << d.getElement()
                  << std::setw(8) << d.getHp()
                  << std::setw(8) << d.getAttack()
                  << std::setw(8) << d.getDefense()
                  << '\n';
    }
}

void Game::howToPlay() const {
    Utils::banner("HOW TO PLAY");
    std::cout << "- Goal: beat all 3 stages by knocking out every enemy dragon (stage 3 is a boss battle)\n"
              << "- Moves: Attack, Special (3-turn cooldown), Defend (halves the next hit), Heal (+30 HP, 3 uses per battle), Switch (costs your turn)\n"
              << "- Each element has its own Special: Fire burns, Water and Nature heal, Earth braces, Air breaks guards,\n"
              << "  Ice weakens, Electric hits hard with recoil, Dark ignores defense\n"
              << "- Elements: a strong element deals 1.5x damage, a weak one 0.5x (the battle tells you)\n"
              << "- Damage: your attack plus the move's power, minus the target's defense, with a minimum of 1\n"
              << "- Winning a stage: your dragons level up, and the next stage unlocks\n"
              << "- Breeding: two dragons in your stable make a hybrid with both elements (max 6 dragons)\n"
              << "- Sorting: orders your stable by power; pick option 6 to watch constructors and destructors run\n\n";
}

Player Game::buildSquad(int maxSize, int chosen[]) {
    Player squad("squad");
    int size = (player->getCount() > maxSize) ? maxSize : player->getCount();

    showStable();
    std::cout << '\n';
    for (int i = 0; i < size; i++) {
        int choice = Utils::readInt("Pick Dragon " + std::to_string(i+1) + ": ", 1, player->getCount());
        bool duplicate = false;
        for (int  k = 0; k < i; k++) {
            if (chosen[k] + 1 == choice) {
                duplicate = true;
                break;
            }
        }
        if (duplicate) {
            std::cout << "That dragon is already selected.\n";
            i--;
            continue;
        }
        chosen[i] = choice - 1;
        squad.addDragon(player->getDragon(choice - 1));     // a clone: the stable is untouched
    }
    return squad;
}

Player Game::buildEnemy(int stage) const {
    Player enemy("Wild Trainer");
    int teamSize = (stage == 1) ? 2 : 3;

    for (int i = 0; i < teamSize; i++) {
        int selector = rand() % CATALOG_SIZE;
        enemy.addDragon(catalog.get(selector));

        for (int k = 0; k < stage - 1; k++)
            ++enemy.getDragon(i);
    }
    return enemy;
}

void Game::run() {
    srand(static_cast<unsigned>(time(0)));
    Utils::banner("DRAGON BATTLE");
    firstRunSetup();
    mainMenu();
}
