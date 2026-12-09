#include "Archer.h"
#include "CombatException.h"

namespace BattleSim {

    Archer::Archer(const std::string& name)
        : Character(name, 110, 50, 15, 9, 18, Weapon("Elven Longbow", 11, 25, 100)) {}

    std::string Archer::basicAttack(Character& target) {
        std::string baseMsg = Character::basicAttack(target);
        return baseMsg + " (Precisieschot)";
    }

    std::string Archer::specialAttack(Character& target) {
        if (isSameCharacter(target)) {
            throw CombatException("Een Archer kan niet op zichzelf schieten!");
        }
        const int manaCost = getSpecialManaCost();
        if (getMana() < manaCost) {
            throw CombatException(getName() + " heeft te weinig mana voor Poison Volley (nodig: 15)!");
        }

        setMana(getMana() - manaCost);
        int rawDamage = getAttackPower() + getEquippedWeapon().getBaseDamage() + 10;
        int hpBefore = target.getHp();
        target.takeDamage(rawDamage);
        int dealt = hpBefore - target.getHp();
        addDamageDealt(dealt);

        target.applyStatusEffect("Poison", 5, 3);

        return getName() + " vuurt [Poison Volley] op " + target.getName() +
               " voor " + std::to_string(dealt) + " schade en vergiftigt het doelwit (Poison 3 beurten)!";
    }

    std::string Archer::getClassName() const {
        return "Archer";
    }

    std::string Archer::getSpecialSkillName() const {
        return "Poison Volley";
    }

    int Archer::getSpecialManaCost() const {
        return 15;
    }

} // namespace BattleSim
