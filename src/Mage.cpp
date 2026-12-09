#include "Mage.h"
#include "CombatException.h"

namespace BattleSim {

    Mage::Mage(const std::string& name)
        : Character(name, 95, 80, 12, 6, 14, Weapon("Arcane Staff", 9, 15, 100)) {}

    std::string Mage::specialAttack(Character& target) {
        if (isSameCharacter(target)) {
            throw CombatException("Een Mage kan zichzelf niet verbranden!");
        }
        const int manaCost = getSpecialManaCost();
        if (getMana() < manaCost) {
            throw CombatException(getName() + " heeft onvoldoende mana voor Inferno Fireball (nodig: 20)!");
        }

        setMana(getMana() - manaCost);
        int rawDamage = getAttackPower() + 26;
        int hpBefore = target.getHp();
        target.takeDamage(rawDamage);
        int dealt = hpBefore - target.getHp();
        addDamageDealt(dealt);

        target.applyStatusEffect("Burn", 6, 2);

        return getName() + " werpt [Inferno Fireball] op " + target.getName() +
               " voor " + std::to_string(dealt) + " schade en zet het doelwit in brand (Burn 2 beurten)!";
    }

    std::string Mage::getClassName() const {
        return "Mage";
    }

    std::string Mage::getSpecialSkillName() const {
        return "Inferno Fireball";
    }

    int Mage::getSpecialManaCost() const {
        return 20;
    }

} // namespace BattleSim
