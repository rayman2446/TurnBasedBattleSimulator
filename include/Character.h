#ifndef BATTLESIM_CHARACTER_H
#define BATTLESIM_CHARACTER_H

#include <string>
#include <vector>
#include <map>
#include "Weapon.h"
#include "StatusEffect.h"
#include "CombatInspector.h"

namespace BattleSim {

    // Vereiste 2: useful and correct abstraction (explain why)
    // "Character abstraheert de gemeenschappelijke eigenschappen en acties van elke strijder (HP, mana, aanval, verdediging en inventaris), zodat de gevechtsengine niet hoeft te weten hoe elke specifieke klasse intern werkt."
    // Vereiste 7: useful and correct base class
    // "Character fungeert als centrale basisklasse voor Warrior, Mage en Archer en bundelt alle gedeelde combat-logica op een plek."
    // Vereiste 8: useful and correct abstract base class
    // "Omdat een generiek 'Character' zonder specifieke vechtstijl niet mag bestaan, is Character een abstracte basisklasse met pure virtual functies (specialAttack en getClassName)."
    class Character {
        friend class CombatInspector;

    private:
        // Vereiste 3: useful and correct encapsulation (explain why)
        // "Velden zoals hp, mana en totalDamageDealt zijn private zodat externe klassen deze niet ongecontroleerd kunnen aanpassen (bijv. negatieve HP zetten), maar enkel via gecontroleerde methodes zoals takeDamage()."
        // Vereiste 31: useful member variabel
        // "Deze membervariabelen bewaren de actuele gevechtsstatus van een strijder (levenspunten, mana, snelheid en opgebouwde schade) over de verschillende beurten heen."
        std::string name;
        int hp;
        int maxHp;
        int mana;
        int maxMana;
        int attackPower;
        unsigned char armor;
        int speed;
        int totalDamageDealt;

        // Vereiste 6: useful and correct object composition (explain why)
        // "Een Character bezit een Weapon-object, een inventaris-map van items en dynamische StatusEffect-objecten ('has-a' relatie), waardoor uitrusting en effecten modulair beheerd worden."
        Weapon equippedWeapon;

        // Vereiste 45: useful container class
        // "std::map<std::string, int> koppelt itemnamen rechtstreeks aan hun aantal in de inventaris met O(log n) opzoektijd, en std::vector bewaart de actieve statuseffecten."
        std::map<std::string, int> inventory;
        std::vector<StatusEffect*> activeEffects;

        // Vereiste 46: useful usage of nullptr
        // "primaryCurse start veilig als nullptr wanneer het karakter geen hoofdvervloeking heeft, zodat we voor dereferencing expliciet kunnen controleren of de pointer geldig is."
        StatusEffect* primaryCurse = nullptr;

    protected:
        void addDamageDealt(int amount);

    public:
        Character(const std::string& name, int maxHp, int maxMana, int attackPower,
                  unsigned char armor, int speed, const Weapon& startingWeapon);

        // Copy constructor & assignment prevented on polymorphic base to avoid object slicing
        Character(const Character&) = delete;
        Character& operator=(const Character&) = delete;

        virtual ~Character();

        // Vereiste 32: useful getters and setters for member variables
        // "Getters en setters bieden gecontroleerde toegang tot private velden zoals HP en mana, waarbij setters automatisch clampValue() toepassen zodat waarden nooit buiten [0, max] vallen."
        std::string getName() const;
        int getHp() const;
        void setHp(int newHp);
        int getMaxHp() const;
        int getMana() const;
        void setMana(int newMana);
        int getMaxMana() const;
        int getAttackPower() const;
        unsigned char getArmor() const;
        int getSpeed() const;
        const Weapon& getEquippedWeapon() const;
        const std::map<std::string, int>& getInventory() const;
        const std::vector<StatusEffect*>& getActiveEffects() const;

        bool isAlive() const;
        void takeDamage(int rawDamage);
        Character& healSelf(int amount);
        bool isSameCharacter(const Character& other) const;

        // Vereiste 29: useful member function
        // "useItem() voert de volledige logica uit om een consumable uit de inventaris op te zoeken, het effect toe te passen en de voorraad veilig te verlagen."
        std::string useItem(const std::string& itemName);
        void addItem(const std::string& itemName, int quantity = 1);

        // Vereiste 43: 2 useful (modern) call-by-references
        // "Via non-const C++ referenties (Character& recipient) kunnen we zowel het doelwit als het huidige karakter rechtstreeks wijzigen zonder kans op null-pointers."
        void transferItemTo(Character& recipient, const std::string& itemName);

        void applyStatusEffect(const std::string& effectName, int damagePerTurn, unsigned char duration);
        std::vector<std::string> processStatusEffects();

        // Vereiste 9: useful and correct virtual function
        // "basicAttack is virtual zodat subklassen (zoals Archer met kritieke treffers) het standaard aanvalsgedrag kunnen verfijnen indien gewenst."
        virtual std::string basicAttack(Character& target);

        // Pure virtual functions for subclass specialization
        virtual std::string specialAttack(Character& target) = 0;
        virtual std::string getClassName() const = 0;
        virtual std::string getSpecialSkillName() const = 0;
        virtual int getSpecialManaCost() const = 0;

        // Serialization helpers for Save/Load
        std::string serialize() const;
        void restoreState(int savedHp, int savedMana, const std::map<std::string, int>& savedInventory);
    };

} // namespace BattleSim

#endif // BATTLESIM_CHARACTER_H
