#ifndef BATTLESIM_MAGE_H
#define BATTLESIM_MAGE_H

#include "Character.h"

namespace BattleSim {

    class Mage : public Character {
    public:
        explicit Mage(const std::string& name);

        std::string specialAttack(Character& target) override;
        std::string getClassName() const override;
        std::string getSpecialSkillName() const override;
        int getSpecialManaCost() const override;
    };

} // namespace BattleSim

#endif // BATTLESIM_MAGE_H
