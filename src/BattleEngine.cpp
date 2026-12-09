#include "BattleEngine.h"
#include "Warrior.h"
#include "Mage.h"
#include "Archer.h"
#include "CombatException.h"
#include "CombatInspector.h"
#include <iostream>
#include <algorithm>
#include <fstream>
#include <sstream>
#include <limits>

namespace BattleSim {

    BattleEngine::BattleEngine()
        : logger(std::make_shared<BattleLogger>("battle_log.txt")),
          roundNumber(1) {}

    std::unique_ptr<Character> BattleEngine::createCharacterByChoice(int choice, const std::string& name) const {
        switch (choice) {
            case 1:
                return std::make_unique<Warrior>(name);
            case 2:
                return std::make_unique<Mage>(name);
            case 3:
                return std::make_unique<Archer>(name);
            default:
                throw CombatException("Ongeldige klassekeuze! Kies 1 (Warrior), 2 (Mage) of 3 (Archer).");
        }
    }

    void BattleEngine::setupNewGame(int classChoice, const std::string& heroName) {
        std::string cleanName = heroName.empty() ? "Rayan" : heroName;
        player = createCharacterByChoice(classChoice, cleanName);
        enemies.clear();
        enemies.push_back(std::make_unique<Warrior>("Shadow Knight"));
        enemies.push_back(std::make_unique<Mage>("Dark Pyromancer"));
        roundNumber = 1;

        logger->log("=== Nieuw gevecht gestart voor held: " + player->getName() +
                    " (" + player->getClassName() + ") ===");
    }

    void BattleEngine::saveGame(const std::string& savePath) const {
        if (!player) {
            throw CombatException("Geen actief karakter om op te slaan.");
        }
        std::ofstream out(savePath, std::ios::trunc);
        if (!out.is_open()) {
            throw CombatException("Kan savebestand niet openen: " + savePath);
        }
        out << roundNumber << "\n";
        out << player->serialize() << "\n";
        for (const auto& enemy : enemies) {
            out << enemy->serialize() << "\n";
        }
        logger->log("Spel opgeslagen naar " + savePath);
    }

    bool BattleEngine::loadGame(const std::string& savePath) {
        std::ifstream in(savePath);
        if (!in.is_open()) {
            return false;
        }

        std::string line;
        if (!std::getline(in, line)) {
            return false;
        }
        roundNumber = std::stoi(line);

        auto parseCharacterLine = [this](const std::string& rawLine) -> std::unique_ptr<Character> {
            // Vereiste 44: useful string class usage (c++ functionality)
            // "We gebruiken std::string::find() en substr() om de opgeslagen savegame-regel op te splitsen op het scheidingsteken '|' en de karakterstatus te reconstrueren."
            std::vector<std::string> tokens;
            size_t start = 0;
            size_t pos = rawLine.find('|');
            while (pos != std::string::npos) {
                tokens.push_back(rawLine.substr(start, pos - start));
                start = pos + 1;
                pos = rawLine.find('|', start);
            }
            tokens.push_back(rawLine.substr(start));

            if (tokens.size() < 6) {
                throw CombatException("Beschadigd savebestand gedetecteerd.");
            }

            int cls = 1;
            if (tokens[0] == "Mage") cls = 2;
            else if (tokens[0] == "Archer") cls = 3;

            auto ch = createCharacterByChoice(cls, tokens[1]);
            std::map<std::string, int> inv;
            inv["Health Potion"] = std::stoi(tokens[4]);
            inv["Mana Elixir"] = std::stoi(tokens[5]);
            ch->restoreState(std::stoi(tokens[2]), std::stoi(tokens[3]), inv);
            return ch;
        };

        if (!std::getline(in, line)) return false;
        player = parseCharacterLine(line);

        enemies.clear();
        while (std::getline(in, line)) {
            if (!line.empty()) {
                enemies.push_back(parseCharacterLine(line));
            }
        }

        logger->log("Spel succesvol geladen uit " + savePath);
        return true;
    }

    const Character* BattleEngine::getPlayer() const {
        return player.get();
    }

    const std::vector<std::unique_ptr<Character>>& BattleEngine::getEnemies() const {
        return enemies;
    }

    int BattleEngine::getRoundNumber() const {
        return roundNumber;
    }

    bool BattleEngine::hasLivingEnemies() const {
        return std::any_of(enemies.begin(), enemies.end(),
                           [](const std::unique_ptr<Character>& e) { return e->isAlive(); });
    }

    bool BattleEngine::isBattleOver() const {
        if (!player) return true;
        return !player->isAlive() || !hasLivingEnemies();
    }

    bool BattleEngine::didPlayerWin() const {
        return player && player->isAlive() && !hasLivingEnemies();
    }

    Character* BattleEngine::resolveTarget(int targetIndex) const {
        if (targetIndex >= 0 && static_cast<size_t>(targetIndex) < enemies.size() &&
            enemies[static_cast<size_t>(targetIndex)]->isAlive()) {
            return enemies[static_cast<size_t>(targetIndex)].get();
        }
        for (const auto& enemy : enemies) {
            if (enemy->isAlive()) {
                return enemy.get();
            }
        }
        return nullptr;
    }

    std::vector<std::string> BattleEngine::executeFullTurn(int action, int targetIndex) {
        if (!player || isBattleOver()) {
            throw CombatException("Het gevecht is al afgelopen. Start een nieuw gevecht!");
        }

        Character* target = resolveTarget(targetIndex);
        if (target == nullptr) {
            throw CombatException("Er zijn geen levende vijanden meer over.");
        }

        std::vector<std::string> turnEvents;

        // 1. Process active status effects on player at start of turn
        for (const std::string& msg : player->processStatusEffects()) {
            turnEvents.push_back("[EFFECT] " + msg);
            logger->log(msg);
        }
        if (!player->isAlive()) {
            logger->flush();
            return turnEvents;
        }

        // 2. Execute chosen player action
        std::string resultMsg;
        switch (action) {
            case 1:
                // Vereiste 5: useful and correct polymorphism (explain why)
                // "Via polymorfisme roepen we basicAttack() en specialAttack() aan op de Character-pointer zonder te weten of de onderliggende instantie een Warrior, Mage of Archer is."
                resultMsg = player->basicAttack(*target);
                break;
            case 2:
                // Vereiste 27: useful proven (dynamic) polymorphism
                // "Tijdens runtime wordt via de vtable dynamisch bepaald welke overschreven specialAttack() uitgevoerd wordt (Heavy Cleave, Inferno Fireball of Poison Volley)."
                resultMsg = player->specialAttack(*target);
                break;
            case 3:
                resultMsg = player->useItem("Health Potion");
                break;
            case 4:
                resultMsg = player->useItem("Mana Elixir");
                break;
            case 5:
                saveGame("savegame.txt");
                resultMsg = "Voortgang opgeslagen in savegame.txt!";
                turnEvents.push_back("[SYSTEEM] " + resultMsg);
                logger->flush();
                return turnEvents;
            default:
                throw CombatException("Kies een geldige optie tussen 1 en 5.");
        }

        turnEvents.push_back("[HELD] " + resultMsg);
        logger->log(resultMsg);

        // 3. Enemy turns if any enemy survived
        if (hasLivingEnemies()) {
            auto enemyEvents = executeEnemyTurns();
            turnEvents.insert(turnEvents.end(), enemyEvents.begin(), enemyEvents.end());
        }

        ++roundNumber;
        logger->flush();
        return turnEvents;
    }

    std::vector<std::string> BattleEngine::getFinalInspectorReports() const {
        std::vector<std::string> reports;
        if (player) {
            reports.push_back(CombatInspector::generateDetailedReport(*player));
        }
        for (const auto& enemy : enemies) {
            reports.push_back(CombatInspector::generateDetailedReport(*enemy));
        }
        return reports;
    }

    void BattleEngine::printBanner(const std::string& title) const {
        std::cout << "\n========================================\n"
                  << "  " << title << "\n"
                  << "========================================\n";
    }

    void BattleEngine::displayArenaStatus() const {
        std::cout << "\n--- Ronde " << roundNumber << " ---\n";
        std::cout << "[HELD]   " << player->getName() << " (" << player->getClassName() << ")"
                  << " | HP: " << player->getHp() << "/" << player->getMaxHp()
                  << " | Mana: " << player->getMana() << "/" << player->getMaxMana() << "\n";

        for (size_t i = 0; i < enemies.size(); ++i) {
            // Vereiste 38: at least 4 useful const references for variables
            // "Door 'const std::unique_ptr<Character>& enemy' te gebruiken lezen we elk vijand-object rechtstreeks uit de vector zonder eigendom over te dragen."
            const std::unique_ptr<Character>& enemy = enemies[i];
            std::cout << "[VIJAND " << (i + 1) << "] " << enemy->getName()
                      << " (" << enemy->getClassName() << ")"
                      << " | HP: " << enemy->getHp() << "/" << enemy->getMaxHp()
                      << (enemy->isAlive() ? "" : " [VERSLAGEN]") << "\n";
        }
    }

    void BattleEngine::executePlayerTurn(bool demoMode) {
        int action = 1;
        if (demoMode) {
            if (player->getHp() < 55 && player->getInventory().at("Health Potion") > 0) {
                action = 3;
            } else if (player->getMana() >= 15) {
                action = 2;
            } else {
                action = 1;
            }
        } else {
            std::cout << "\nKies je actie:\n"
                      << "  1. Basis-aanval (" << player->getEquippedWeapon().getName() << ")\n"
                      << "  2. Speciale aanval (kost " << player->getSpecialManaCost() << " Mana)\n"
                      << "  3. Gebruik Health Potion (" << player->getInventory().at("Health Potion") << " over)\n"
                      << "  4. Gebruik Mana Elixir (" << player->getInventory().at("Mana Elixir") << " over)\n"
                      << "  5. Spel opslaan (savegame.txt)\n"
                      << "Keuze: ";
            if (!(std::cin >> action)) {
                if (std::cin.eof()) {
                    std::cout << "\nInvoerstroom gesloten; gevecht wordt gestopt.\n";
                    player->setHp(0);
                    return;
                }
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                throw CombatException("Ongeldige invoer! Voer een cijfer tussen 1 en 5 in.");
            }
        }

        auto events = executeFullTurn(action, 0);
        for (const auto& ev : events) {
            std::cout << ">> " << ev << "\n";
        }
    }

    std::vector<std::string> BattleEngine::executeEnemyTurns() {
        std::vector<std::string> enemyLogs;

        // Vereiste 49: useful usage of a lambda function
        // "Met een inline lambda-functie sorteren we de vijanden dynamisch op snelheid (speed) zodat de snelste tegenstander als eerste zijn beurt uitvoert."
        std::sort(enemies.begin(), enemies.end(),
                  [](const std::unique_ptr<Character>& a, const std::unique_ptr<Character>& b) {
                      return a->getSpeed() > b->getSpeed();
                  });

        for (auto& enemy : enemies) {
            if (!enemy->isAlive()) {
                continue;
            }

            for (const std::string& msg : enemy->processStatusEffects()) {
                enemyLogs.push_back("[EFFECT] " + msg);
                logger->log(msg);
            }
            if (!enemy->isAlive() || !player->isAlive()) {
                continue;
            }

            std::string enemyActionMsg;
            try {
                if (enemy->getHp() < enemy->getMaxHp() / 3 && enemy->getInventory().at("Health Potion") > 0) {
                    enemyActionMsg = enemy->useItem("Health Potion");
                } else if (enemy->getMana() >= 20 && roundNumber % 2 == 0) {
                    enemyActionMsg = enemy->specialAttack(*player);
                } else {
                    enemyActionMsg = enemy->basicAttack(*player);
                }
            } catch (const CombatException&) {
                enemyActionMsg = enemy->basicAttack(*player);
            }

            enemyLogs.push_back("[VIJAND] " + enemyActionMsg);
            logger->log(enemyActionMsg);
        }

        return enemyLogs;
    }

    int BattleEngine::run(int argc, char* argv[]) {
        bool demoMode = (argc > 1 && std::string(argv[1]) == "--demo");

        printBanner("TURN-BASED BATTLE SIMULATOR (C++20)");

        if (demoMode) {
            setupNewGame(3, "Rayan");
        } else {
            std::cout << "Kies je heldenklasse:\n"
                      << "  1. Warrior (Hoge HP & Armor, Heavy Cleave)\n"
                      << "  2. Mage    (Hoge Mana, Inferno Fireball + Burn)\n"
                      << "  3. Archer  (Hoge Speed & Crit, Poison Volley)\n"
                      << "  4. Laad vorig spel (savegame.txt)\n"
                      << "Keuze: ";
            int choice = 1;
            if (!(std::cin >> choice)) {
                if (std::cin.eof()) {
                    std::cout << "\nGeen interactieve terminal gedetecteerd, overschakelen naar demo-modus...\n";
                    demoMode = true;
                    setupNewGame(3, "Rayan");
                } else {
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    choice = 1;
                }
            }

            if (!demoMode) {
                if (choice == 4 && loadGame("savegame.txt")) {
                    std::cout << "Savegame succesvol geladen!\n";
                } else {
                    std::cout << "Naam van je held: ";
                    std::string heroName;
                    if (!(std::cin >> heroName)) {
                        heroName = "Hero";
                    }
                    if (choice < 1 || choice > 3) {
                        choice = 1;
                    }
                    setupNewGame(choice, heroName);
                }
            }
        }

        while (!isBattleOver()) {
            displayArenaStatus();
            try {
                executePlayerTurn(demoMode);
            } catch (const CombatException& ex) {
                std::cout << "[WAARSCHUWING] " << ex.what() << "\n";
                logger->log(std::string("[EXCEPTION] ") + ex.what());
            }
        }

        printBanner("GEVECHT AFGELOPEN");
        if (didPlayerWin()) {
            std::cout << "OVERWINNING! " << player->getName() << " heeft alle vijanden verslagen!\n";
            logger->log("Resultaat: Overwinning voor " + player->getName());
        } else {
            std::cout << "NEDERLAAG! " << player->getName() << " is gevallen in de arena.\n";
            logger->log("Resultaat: Nederlaag voor " + player->getName());
        }

        std::cout << "\n--- Eindrapport (CombatInspector) ---\n";
        for (const auto& report : getFinalInspectorReports()) {
            std::cout << report << "\n";
        }

        logger->flush();
        std::cout << "\nVolledig gevechtslogboek opgeslagen in 'battle_log.txt'.\n";
        return 0;
    }

} // namespace BattleSim
