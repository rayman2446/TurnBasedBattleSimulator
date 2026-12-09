#ifndef BATTLESIM_BATTLE_ENGINE_H
#define BATTLESIM_BATTLE_ENGINE_H

#include <memory>
#include <vector>
#include <string>
#include "Character.h"
#include "BattleLogger.h"

namespace BattleSim {

    class BattleEngine {
    private:
        // Vereiste 40: 2 useful and correct smart pointers
        // "std::unique_ptr<Character> beheert exclusief het eigendom van de speler en vijanden in een polymorfe container, terwijl std::shared_ptr<BattleLogger> veilige gedeelde toegang tot de logger biedt zonder handmatige delete."
        std::unique_ptr<Character> player;
        std::vector<std::unique_ptr<Character>> enemies;
        std::shared_ptr<BattleLogger> logger;
        int roundNumber;

        std::unique_ptr<Character> createCharacterByChoice(int choice, const std::string& name) const;
        void displayArenaStatus() const;
        void executePlayerTurn(bool demoMode);
        void executeEnemyTurns();

    public:
        BattleEngine();

        void setupNewGame(int classChoice, const std::string& heroName);
        void saveGame(const std::string& savePath = "savegame.txt") const;
        bool loadGame(const std::string& savePath = "savegame.txt");

        // Vereiste 39: at least 4 useful const references for functions
        // "Door een const std::string& mee te geven aan printBanner voorkomen we kopieergedrag bij het weergeven van kopteksten in de console."
        void printBanner(const std::string& title) const;

        int run(int argc, char* argv[]);
    };

} // namespace BattleSim

#endif // BATTLESIM_BATTLE_ENGINE_H
