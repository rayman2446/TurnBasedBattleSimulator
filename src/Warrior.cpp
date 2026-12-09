#include "Warrior.h"
#include "CombatException.h"

namespace BattleSim {

    Warrior::Warrior(const std::string& name)
        : Character(name, 140, 30, 16, 14, 10, Weapon("Greatsword", 12, 10, 100)) {}

    std::string Warrior::specialAttack(Character& target) {
        if (isSameCharacter(target)) {
            throw CombatException("Een Warrior kan zichzelf niet aanvallen!");
        }
        const int manaCost = getSpecialManaCost();
        if (getMana() < manaCost) {
            throw CombatException(getName() + " heeft te weinig mana voor Heavy Cleave (nodig: 15)!");
        }

        setMana(getMana() - manaCost);
        int rawDamage = (getAttackPower() + getEquippedWeapon().getBaseDamage()) * 2;
        int hpBefore = target.getHp();
        target.takeDamage(rawDamage);
        int dealt = hpBefore - target.getHp();
        addDamageDealt(dealt);

        return getName() + " gebruikt [Heavy Cleave] op " + target.getName() +
               " en slaat voor " + std::to_string(dealt) + " verpletterende schade!";
    }

    std::string Warrior::getClassName() const {
        return "Warrior";
    }

    std::string Warrior::getSpecialSkillName() const {
        return "Heavy Cleave";
    }

    int Warrior::getSpecialManaCost() const {
        return 15;
    }

} // namespace BattleSim
