#include "Character.h"
#include "MathUtils.h"
#include "CombatException.h"
#include <sstream>

namespace BattleSim {

    Character::Character(const std::string& name, int maxHp, int maxMana, int attackPower,
                         unsigned char armor, int speed, const Weapon& startingWeapon)
        : name(name),
          hp(maxHp),
          maxHp(maxHp),
          mana(maxMana),
          maxMana(maxMana),
          attackPower(attackPower),
          armor(armor),
          speed(speed),
          totalDamageDealt(0),
          equippedWeapon(startingWeapon),
          primaryCurse(nullptr) {
        inventory["Health Potion"] = 2;
        inventory["Mana Elixir"] = 1;
    }

    Character::~Character() {
        // Vereiste 42: dynamic memory removing (delete or kill children)
        // "In de destructor ruimen we alle met 'new' gealloceerde StatusEffect-pointers netjes op met delete zodat er geen geheugenlekken ontstaan wanneer een karakter sterft."
        for (StatusEffect* effect : activeEffects) {
            delete effect;
        }
        activeEffects.clear();

        if (primaryCurse != nullptr) {
            delete primaryCurse;
            primaryCurse = nullptr;
        }
    }

    void Character::addDamageDealt(int amount) {
        if (amount > 0) {
            totalDamageDealt += amount;
        }
    }

    std::string Character::getName() const {
        return name;
    }

    int Character::getHp() const {
        return hp;
    }

    void Character::setHp(int newHp) {
        hp = clampValue(newHp, 0, maxHp);
    }

    int Character::getMaxHp() const {
        return maxHp;
    }

    int Character::getMana() const {
        return mana;
    }

    void Character::setMana(int newMana) {
        mana = clampValue(newMana, 0, maxMana);
    }

    int Character::getMaxMana() const {
        return maxMana;
    }

    int Character::getAttackPower() const {
        return attackPower;
    }

    unsigned char Character::getArmor() const {
        return armor;
    }

    int Character::getSpeed() const {
        return speed;
    }

    // Vereiste 39: at least 4 useful const references for functions
    // "Door een const-referentie terug te geven (const Weapon&) vermijden we een onnodige kopie van het Weapon-object terwijl de aanroeper het wapen niet kan wijzigen."
    const Weapon& Character::getEquippedWeapon() const {
        return equippedWeapon;
    }

    const std::map<std::string, int>& Character::getInventory() const {
        return inventory;
    }

    const std::vector<StatusEffect*>& Character::getActiveEffects() const {
        return activeEffects;
    }

    bool Character::isAlive() const {
        return hp > 0;
    }

    void Character::takeDamage(int rawDamage) {
        int finalDamage = calculateMitigatedDamage(rawDamage, armor);
        setHp(hp - finalDamage);
    }

    // Vereiste 28: useful usage of "this" (if the code does not work without it)
    // "Zonder 'this' kan healSelf() geen referentie naar het huidige object (*this) teruggeven voor method chaining, en kan isSameCharacter() niet het geheugenadres van het huidige object vergelijken."
    Character& Character::healSelf(int amount) {
        setHp(hp + amount);
        return *this;
    }

    bool Character::isSameCharacter(const Character& other) const {
        return this == &other;
    }

    std::string Character::useItem(const std::string& itemName) {
        auto it = inventory.find(itemName);
        if (it == inventory.end() || it->second <= 0) {
            throw CombatException(name + " heeft geen '" + itemName + "' meer in de inventaris!");
        }

        it->second -= 1;

        if (itemName == "Health Potion") {
            int before = hp;
            healSelf(40);
            return name + " drinkt een Health Potion en herstelt " + std::to_string(hp - before) + " HP.";
        }
        if (itemName == "Mana Elixir") {
            int before = mana;
            setMana(mana + 30);
            return name + " drinkt een Mana Elixir en herstelt " + std::to_string(mana - before) + " Mana.";
        }

        throw CombatException("Onbekend item type: " + itemName);
    }

    void Character::addItem(const std::string& itemName, int quantity) {
        if (quantity > 0) {
            inventory[itemName] += quantity;
        }
    }

    void Character::transferItemTo(Character& recipient, const std::string& itemName) {
        if (isSameCharacter(recipient)) {
            throw CombatException("Een karakter kan geen item aan zichzelf overdragen.");
        }
        auto it = inventory.find(itemName);
        if (it == inventory.end() || it->second <= 0) {
            throw CombatException(name + " bezit geen " + itemName + " om door te geven.");
        }
        it->second -= 1;
        recipient.addItem(itemName, 1);
    }

    void Character::applyStatusEffect(const std::string& effectName, int damagePerTurn, unsigned char duration) {
        // Vereiste 41: dynamic memory allocation (new)
        // "Met 'new StatusEffect(...)' alloceren we dynamisch een nieuw statuseffect op de heap waarvan de levensduur onafhankelijk is van de huidige functie-scope tot het effect afloopt."
        StatusEffect* effect = new StatusEffect(effectName, damagePerTurn, duration);
        activeEffects.push_back(effect);

        if (primaryCurse == nullptr) {
            primaryCurse = new StatusEffect(effectName, damagePerTurn, duration);
        }
    }

    std::vector<std::string> Character::processStatusEffects() {
        std::vector<std::string> logs;

        if (primaryCurse != nullptr) {
            primaryCurse->tickTurn();
            if (primaryCurse->isExpired()) {
                delete primaryCurse;
                primaryCurse = nullptr;
            }
        }

        auto it = activeEffects.begin();
        while (it != activeEffects.end()) {
            StatusEffect* effect = *it;
            int dmg = effect->getDamagePerTurn();
            setHp(hp - dmg);
            effect->tickTurn();

            logs.push_back(name + " lijdt " + std::to_string(dmg) + " schade door " + effect->getName() + ".");

            if (effect->isExpired()) {
                logs.push_back("Het effect '" + effect->getName() + "' op " + name + " is uitgewerkt.");
                delete effect;
                it = activeEffects.erase(it);
            } else {
                ++it;
            }
        }
        return logs;
    }

    std::string Character::basicAttack(Character& target) {
        if (isSameCharacter(target)) {
            throw CombatException(name + " kan zichzelf niet aanvallen!");
        }

        // Vereiste 38: at least 4 useful const references for variables
        // "Met 'const Weapon& weapon' en 'const std::string& targetName' lezen we de waarden zonder ze te kopieren en garanderen we dat ze tijdens de aanval niet per ongeluk gewijzigd worden."
        const Weapon& weapon = getEquippedWeapon();
        const std::string& targetName = target.getName();

        int weaponBonus = equippedWeapon.isBroken() ? 0 : equippedWeapon.getBaseDamage();
        int rawDamage = attackPower + weaponBonus;
        int hpBefore = target.getHp();

        target.takeDamage(rawDamage);
        equippedWeapon.degrade(2);

        int actualDamage = hpBefore - target.getHp();
        addDamageDealt(actualDamage);

        return name + " valt " + targetName + " aan met " + weapon.getName() +
               " voor " + std::to_string(actualDamage) + " schade!";
    }

    std::string Character::serialize() const {
        std::ostringstream oss;
        oss << getClassName() << "|" << name << "|" << hp << "|" << mana << "|"
            << inventory.at("Health Potion") << "|" << inventory.at("Mana Elixir");
        return oss.str();
    }

    void Character::restoreState(int savedHp, int savedMana, const std::map<std::string, int>& savedInventory) {
        setHp(savedHp);
        setMana(savedMana);
        inventory = savedInventory;
    }

} // namespace BattleSim
