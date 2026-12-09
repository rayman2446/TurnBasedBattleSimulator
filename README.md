# Turn-Based Battle Simulator (C++20 & Qt 6 GUI)

Een volledig objectgeoriënteerde **Turn-Based Battle Simulator** geschreven in modern **C++20** met een grafische **Qt 6 Widgets**-interface én een command-line modus. Spelers kiezen een heldenklasse (**Warrior**, **Mage** of **Archer**), selecteren vijandkaarten als doelwit, gebruiken speciale aanvallen en consumables, en volgen elk gevecht realtime in een kleurgecodeerde log met multithreaded bestandsopslag.

---

## Vereiste 1: UML diagram of the entire planned project

Onderstaand UML-klassendiagram toont de volledige architectuur van het project, inclusief de Qt6 GUI-laag (`BattleMainWindow`, `CharacterCardWidget`), overerving (`Character` -> `Warrior`, `Mage`, `Archer`), compositie (`Weapon`, `StatusEffect`, `BattleLogger`), `friend`-relatie (`CombatInspector`) en smart pointers:

```mermaid
classDiagram
    direction TB

    class BattleMainWindow {
        -BattleEngine engine
        -int selectedEnemyIndex
        -CharacterCardWidget* heroCard
        -vector~CharacterCardWidget*~ enemyCards
        -QTextBrowser* combatLogView
        -QTimer* autoBattleTimer
        +BattleMainWindow(QWidget* parent)
        -onNewGameClicked() void
        -onEnemyCardClicked(int index) void
        -onBasicAttackClicked() void
        -onSpecialAttackClicked() void
        -onHealthPotionClicked() void
        -onManaElixirClicked() void
        -onToggleAutoBattle(bool checked) void
    }

    class CharacterCardWidget {
        -int cardIndex
        -bool isHeroCard
        -bool isSelectedTarget
        -QProgressBar* hpBar
        -QProgressBar* manaBar
        +CharacterCardWidget(int index, bool heroCard, QWidget* parent)
        +updateFromCharacter(Character& character) void
        +setSelectedTarget(bool selected) void
        +cardClicked(int index) signal
    }

    class BattleEngine {
        -unique_ptr~Character~ player
        -vector~unique_ptr~Character~~ enemies
        -shared_ptr~BattleLogger~ logger
        -int roundNumber
        +BattleEngine()
        +setupNewGame(int classChoice, string heroName) void
        +executeFullTurn(int action, int targetIndex) vector~string~
        +saveGame(string savePath) void
        +loadGame(string savePath) bool
        +run(int argc, char** argv) int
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
        +takeDamage(int rawDamage) void
        +healSelf(int amount) Character&
        +useItem(string itemName) string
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
    }

    class StatusEffect {
        -string name
        -int damagePerTurn
        -unsigned char remainingTurns
        +StatusEffect()
        +StatusEffect(string name, int dmg, unsigned char turns)
        +StatusEffect(StatusEffect& other)
        +~StatusEffect()
    }

    class BattleLogger {
        -queue~string~ messageQueue
        -mutex queueMutex
        -condition_variable cv
        -thread workerThread
        +BattleLogger(string filePath)
        +~BattleLogger()
        +log(string message) void
    }

    class CombatInspector {
        <<friend>>
        +generateDetailedReport(Character& character)$ string
    }

    BattleMainWindow *-- CharacterCardWidget : manages UI cards
    BattleMainWindow *-- BattleEngine : drives combat state
    Character <|-- Warrior : inherits
    Character <|-- Mage : inherits
    Character <|-- Archer : inherits
    Character *-- Weapon : composition
    Character o-- StatusEffect : dynamic lifecycle
    BattleEngine *-- Character : owns via unique_ptr
    BattleEngine o-- BattleLogger : shares via shared_ptr
    CombatInspector ..> Character : friend inspection
```

---

## Vereiste 20: working build manual as readme on GitHub (project must be possible to build from scratch on a clean PC)

### Optie A: Bouwen met Qt Creator (Aanbevolen voor de Qt 6 GUI)

1. **Vereisten op een schone PC:**
   - **Qt 6** (bijv. Qt 6.x met MinGW 64-bit op Windows of `qt6-base-dev` op Linux)
   - **CMake** (>= 3.16) en een C++20-compiler (`g++` >= 11, `clang++` >= 14, of MSVC 2022)
2. **Openen en starten:**
   ```bash
   git clone https://github.com/rayman2446/TurnBasedBattleSimulator.git
   ```
   - Open `CMakeLists.txt` in **Qt Creator** (`File` -> `Open File or Project...`).
   - Selecteer je **Desktop Qt 6 MinGW / GCC Kit** en klik op **Configure Project**.
   - Selecteer linksonder als run-target **`BattleSimulator`** (voor de grafische Qt-interface) of **`BattleTests`** (voor de unit tests) en druk op **Run (`Ctrl+R`)**.

### Optie B: Bouwen vanaf de command-line met CMake

```bash
git clone https://github.com/rayman2446/TurnBasedBattleSimulator.git
cd TurnBasedBattleSimulator
cmake -B build -DCMAKE_PREFIX_PATH="C:/Qt/6.12.1/mingw_64"
cmake --build build
```
*(Laat `-DCMAKE_PREFIX_PATH=...` weg op systemen zonder Qt6 om automatisch `BattleSimulatorCLI` en `BattleTests` te bouwen.)*

---

## Vereiste 53: test-driven development (= written test plan or unit tests)

Het project bevat een geschreven testplan en geautomatiseerde unit tests in `tests/test_battle.cpp`:

| Test ID | Testnaam | Geteste Functionaliteit | Verwacht Resultaat |
| :--- | :--- | :--- | :--- |
| **TC-01** | `testMathAndTemplates` | `clampValue<T>()` en `calculateMitigatedDamage()` | Waarden worden begrensd binnen `[min, max]`; schade is minimaal `1`. |
| **TC-02** | `testConstructorsAndComposition` | Default constructor, constructor forwarding & copy constructor van `Weapon` | Standaardwapen krijgt `"Rusty Iron Sword"`, kopie behoudt alle statistieken. |
| **TC-03** | `testPolymorphismAndCombat` | Polymorfe aanroep van `specialAttack()` op `Warrior`, `Mage` en `Archer` | Juiste subclass-aanval en `Burn`/`Poison`-effecten worden toegepast. |
| **TC-04** | `testExceptionsAndThisPointer` | `CombatException` bij zelfaanval of `0` mana + chaining met `*this` | `CombatException` wordt geworpen; `healSelf().healSelf()` verhoogt HP correct. |
| **TC-05** | `testSaveAndLoadPersistence` | Serialisatie en file-I/O via `saveGame()` en `loadGame()` | Karakterstatus en inventaris worden exact hersteld uit bestand. |

---

## Vereiste 54: solve bug ticket (with pull request or commit message issue link and issue branch)

1. Maak op GitHub onder **Issues** een ticket aan, bijvoorbeeld:  
   *Issue #1: `Fix infinite loop when stdin reaches EOF without interactive terminal`*
2. Maak een aparte issue-branch aan en push je fix:
   ```bash
   git checkout -b fix/issue-1-cin-eof
   git add src/BattleEngine.cpp
   git commit -m "Fix #1: handle EOF on std::cin cleanly"
   git push -u origin fix/issue-1-cin-eof
   ```
3. Open een **Pull Request** van `fix/issue-1-cin-eof` naar `master` met `Closes #1` in de beschrijving en merge de PR.

---

## Vereiste 55: report a bug ticket on another project

1. Open de GitHub-repository van een medestudent en test de build/invoer op randgevallen.
2. Open een duidelijk **Issue** met reproductiestappen, verwacht gedrag en voorgestelde fix.
3. Noteer hier de link naar jouw gerapporteerde issue:
   - *Gerapporteerd bug-ticket:* `<plak hier de GitHub-link naar jouw issue op het project van een medestudent>`

---

## Vereiste 60: a nice extra that you think that should deserve grading

1. **Interactieve Qt 6 Battle Arena (`BattleMainWindow` & `CharacterCardWidget`):** Klikbare vijandkaarten om doelwitten te selecteren, dynamische HP/Mana-voortgangsbalken, debuff-badges en een `QTimer`-gestuurde *Auto-Battle*-modus.
2. **Asynchrone multithreaded combat-logger (`BattleLogger`):** Schrijft gevechtslogs realtime naar `battle_log.txt` op een aparte `std::thread`.
3. **Save/Load-systeem (`savegame.txt`) & `CombatInspector`:** Volledige persistentie en statistiek-inspectie via een `friend`-klasse.
