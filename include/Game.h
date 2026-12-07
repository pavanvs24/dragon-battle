#ifndef GAME_H
#define GAME_H

#include "Dragon.h"
#include "Player.h"
#include "Team.h"

class Game {
    private:
        Team<Dragon> catalog;               // CLASS TEMPLATE instantiated with Dragon
        Player* player;

        void buildCatalog();
        void firstRunSetup();
        void mainMenu();
        void startBattle();
        void breedMenu();
        void sortMenu();
        void toggleLifecycle();
        void showStable() const;
        void showCatalog() const;
        void howToPlay() const;
        Player buildSquad(int maxSize, int chosen[]);
        Player buildEnemy(int stage) const;

    public:
        static const int SQUAD_MAX = 3;
        static const int CATALOG_SIZE = 8;

        Game();
        ~Game();
        Game(const Game&) = delete;             // owns a raw pointer: no copying
        Game& operator=(const Game&) = delete;

        void run();
};

#endif
