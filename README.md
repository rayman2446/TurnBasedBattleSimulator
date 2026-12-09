# Turn-Based Battle Simulator (C++20)

Een volledig objectgeoriënteerde **Turn-Based Battle Simulator** geschreven in modern **C++20**. Spelers kiezen een heldenklasse (**Warrior**, **Mage** of **Archer**) en nemen het in beurten op tegen een team van AI-vijanden met unieke wapens, statuseffecten (*Burn*, *Poison*), inventarisbeheer, save/load-functionaliteit en een asynchrone multithreaded combat-logger.

---

## Vereiste 1: UML diagram of the entire planned project

Onderstaand UML-klassendiagram toont de volledige architectuur van het project, inclusief overerving (`Character` -> `Warrior`, `Mage`, `Archer`), compositie (`Weapon`, `StatusEffect`, `BattleLogger`), friend-relatie (`CombatInspector`) en de centrale orchestratie door `BattleEngine`:

```mermaid
classDiagram
    direction TB

    class BattleEngine {
        -unique_ptr~Character~ player
        -vector~unique_ptr~Character~~ enemies
        -shared_ptr~BattleLogger~ logger
        -int roundNumber
        +BattleEngine()
        +setupNewGame(int classChoice, string heroName) void
        +saveGame(string savePath) void
        +loadGame(string savePath) bool
        +printBanner(string title) void
        +run(int argc, char** argv) int
        -createCharacterByChoice(int choice, string name) unique_ptr~Character~
        -displayArenaStatus() void
        -executePlayerTurn(bool demoMode) void
        -executeEnemyTurns() void
    }

    class Character {
        <<abstract>>
        -string name
        -int hp
        -int maxHp
        -int mana
        -int maxMana
        -int attackPower
        -unsigned char armor
        -int speed
        -int totalDamageDealt
        -Weapon equippedWeapon
        -map~string, int~ inventory
        -vector~StatusEffect*~ activeEffects
        -StatusEffect* primaryCurse
        +Character(...)
        +~Character()*
        +getName() string
        +getHp() int
        +setHp(int newHp) void
        +isAlive() bool
        +takeDamage(int rawDamage) void
        +healSelf(int amount) Character&
        +isSameCharacter(Character& other) bool
        +useItem(string itemName) string
        +transferItemTo(Character& recipient, string itemName) void
        +applyStatusEffect(string name, int dmg, unsigned char turns) void
        +processStatusEffects() vector~string~
        +basicAttack(Character& target)* string
        +specialAttack(Character& target)* string
        +getClassName()* string
    }

    class Warrior {
        +Warrior(string name)
        +specialAttack(Character& target) string
        +getClassName() string
    }

    class Mage {
        +Mage(string name)
        +specialAttack(Character& target) string
        +getClassName() string
    }

    class Archer {
        +Archer(string name)
        +basicAttack(Character& target) string
        +specialAttack(Character& target) string
        +getClassName() string
    }

    class Weapon {
        -string name
        -int baseDamage
        -unsigned char critChance
        -unsigned char durability
        +Weapon()
        +Weapon(string name, int dmg, unsigned char crit, unsigned char dur)
        +Weapon(Weapon& other)
        +~Weapon()
        +getName() string
        +getBaseDamage() int
        +degrade(unsigned char amount) void
        +isBroken() bool
    }

    class StatusEffect {
        -string name
        -int damagePerTurn
        -unsigned char remainingTurns
        +StatusEffect()
        +StatusEffect(string name, int dmg, unsigned char turns)
        +StatusEffect(StatusEffect& other)
        +~StatusEffect()
        +getName() string
        +getDamagePerTurn() int
        +tickTurn() void
        +isExpired() bool
    }

    class BattleLogger {
        -string logFilePath
        -queue~string~ messageQueue
        -mutex queueMutex
        -condition_variable cv
        -bool stopWorker
        -thread workerThread
        +BattleLogger(string filePath)
        +~BattleLogger()
        +log(string message) void
        +flush() void
        -processQueue() void
    }

    class CombatInspector {
        <<friend>>
        +generateDetailedReport(Character& character)$ string
    }

    class CombatException {
        +CombatException(string message)
    }

    Character <|-- Warrior : inherits
    Character <|-- Mage : inherits
    Character <|-- Archer : inherits
    Character *-- Weapon : composition
    Character o-- StatusEffect : dynamic lifecycle
    BattleEngine *-- Character : owns via unique_ptr
    BattleEngine o-- BattleLogger : shares via shared_ptr
    CombatInspector ..> Character : friend inspection
    Character ..> CombatException : throws
```

---

## Vereiste 20: working build manual as readme on GitHub (project must be possible to build from scratch on a clean PC)

Dit project gebruikt enkel standaard **C++20** zonder externe SDK-afhankelijkheden, zodat het op elke schone Windows-, Linux- of macOS-machine direct gecompileerd kan worden.

### Optie A: Bouwen met CMake (Aanbevolen — Windows, Linux & macOS)

1. **Vereisten op een schone PC:**
   - Een C++20-compatibele compiler (`g++` >= 11, `clang++` >= 14, of MSVC 2022)
   - `cmake` (>= 3.16) en `git`
2. **Repository clonen en compileren:**
   ```bash
   git clone https://github.com/rayman2446/TurnBasedBattleSimulator.git
   cd TurnBasedBattleSimulator
   cmake -B build
   cmake --build build
   ```
3. **Applicatie en unit tests uitvoeren:**
   - **Linux / macOS:**
     ```bash
     ./build/BattleTests
     ./build/BattleSimulator
     ```
   - **Windows (MinGW / MSVC):**
     ```powershell
     .\build\BattleTests.exe
     .\build\BattleSimulator.exe
     ```
   - **Automatische demo-modus zonder invoer:**
     ```bash
     ./build/BattleSimulator --demo
     ```

### Optie B: Rechtstreeks compileren met `g++` of `make`

```bash
make all
make test
./BattleSimulator
```
Of handmatig in één commando:
```bash
g++ -std=c++20 -Wall -Wextra -Wpedantic -pthread -Iinclude src/main.cpp src/Weapon.cpp src/StatusEffect.cpp src/Character.cpp src/Warrior.cpp src/Mage.cpp src/Archer.cpp src/CombatInspector.cpp src/BattleLogger.cpp src/BattleEngine.cpp -o BattleSimulator
```

---

## Vereiste 53: test-driven development (= written test plan or unit tests)

Het project bevat zowel een geschreven testplan als een geautomatiseerde testsuite in `tests/test_battle.cpp`:

| Test ID | Testnaam | Geteste Functionaliteit | Verwacht Resultaat |
| :--- | :--- | :--- | :--- |
| **TC-01** | `testMathAndTemplates` | `clampValue<T>()` en `calculateMitigatedDamage()` | Waarden worden begrensd binnen `[min, max]`; schade is minimaal `1`. |
| **TC-02** | `testConstructorsAndComposition` | Default constructor, constructor forwarding & copy constructor van `Weapon` | Standaardwapen krijgt `"Rusty Iron Sword"`, kopie behoudt alle statistieken. |
| **TC-03** | `testPolymorphismAndCombat` | Polymorfe aanroep van `specialAttack()` op `Warrior`, `Mage` en `Archer` | Juiste subclass-aanval en `Burn`/`Poison`-effecten worden toegepast. |
| **TC-04** | `testExceptionsAndThisPointer` | `CombatException` bij zelfaanval of `0` mana + chaining met `*this` | `CombatException` wordt geworpen; `healSelf().healSelf()` verhoogt HP correct. |
| **TC-05** | `testSaveAndLoadPersistence` | Serialisatie en file-I/O via `saveGame()` en `loadGame()` | Karakterstatus en inventaris worden exact hersteld uit bestand. |

---

## Vereiste 54: solve bug ticket (with pull request or commit message issue link and issue branch)

Volg bij het werken in je eigen GitHub-repository deze exacte workflow voor het oplossen van een bugticket (zodat de commit-geschiedenis en PR aantoonbaar zijn):
1. Maak op GitHub onder **Issues** een ticket aan, bijvoorbeeld:  
   *Issue #1: `Fix crash when non-numeric input is entered in battle menu`*
2. Maak lokaal een aparte issue-branch aan en los de bug op:
   ```bash
   git checkout -b fix/issue-1-menu-input-validation
   git add src/BattleEngine.cpp
   git commit -m "Fix #1: validate non-numeric input in battle action menu"
   git push -u origin fix/issue-1-menu-input-validation
   ```
3. Open op GitHub een **Pull Request** van `fix/issue-1-menu-input-validation` naar `master` met in de beschrijving `Closes #1` en merge de PR.

---

## Vereiste 55: report a bug ticket on another project

1. Open de GitHub-repository van een medestudent.
2. Test zijn/haar build-handleiding op een schone clone en controleer randgevallen (bijv. lege invoer, delen door nul, ontbrekende `#include` of geheugenlekken).
3. Open een duidelijk en constructief **Issue** op de repository van die medestudent met:
   - **Stappen om te reproduceren**
   - **Verwacht gedrag vs. actueel gedrag**
   - **Voorgestelde oplossing**
4. Noteer hier de link naar jouw gerapporteerde issue:
   - *Gerapporteerd bug-ticket:* `<plak hier de GitHub-link naar jouw issue op het project van een medestudent>`

---

## Vereiste 60: a nice extra that you think that should deserve grading

Naast alle verplichte C++- en OOP-vereisten bevat dit project drie doordachte extra's:
1. **Asynchrone multithreaded combat-logger (`BattleLogger`):** Gebruikt een dedicated `std::thread`, `std::mutex` en `std::condition_variable` om elk gevechtsverslag realtime naar `battle_log.txt` weg te schrijven zonder de UI-loop te blokkeren.
2. **Save/Load-systeem met custom serialisatie (`savegame.txt`):** Spelers kunnen hun voortgang tussentijds opslaan en later hervatten met behoud van klasse, HP, mana en inventaris.
3. **Automatische `--demo`-modus & `CombatInspector`:** Via `./BattleSimulator --demo` speelt de simulator een volledig gevecht automatisch uit en genereert via een `friend`-klasse een gedetailleerd eindrapport.

---

## Mappenstructuur

```text
TurnBasedBattleSimulator/
├── CMakeLists.txt
├── Makefile
├── .gitignore
├── README.md
├── include/
│   ├── Archer.h
│   ├── BattleEngine.h
│   ├── BattleLogger.h
│   ├── Character.h
│   ├── CombatException.h
│   ├── CombatInspector.h
│   ├── Mage.h
│   ├── MathUtils.h
│   ├── StatusEffect.h
│   └── Weapon.h
├── src/
│   ├── Archer.cpp
│   ├── BattleEngine.cpp
│   ├── BattleLogger.cpp
│   ├── Character.cpp
│   ├── CombatInspector.cpp
│   ├── Mage.cpp
│   ├── StatusEffect.cpp
│   ├── Weapon.cpp
│   └── main.cpp
└── tests/
    └── test_battle.cpp
```
