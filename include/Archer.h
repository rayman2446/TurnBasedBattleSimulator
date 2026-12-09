#ifndef BATTLESIM_ARCHER_H
#define BATTLESIM_ARCHER_H

#include "Character.h"

namespace BattleSim {

    class Archer : public Character {
    public:
        explicit Archer(const std::string& name);

        std::string basicAttack(Character& target) override;
        std::string specialAttack(Character& target) override;
        std::string getClassName() const override;
        std::string getSpecialSkillName() const override;
        int getSpecialManaCost() const override;
    };

} // namespace BattleSim

#endif // BATTLESIM_ARCHER_H
