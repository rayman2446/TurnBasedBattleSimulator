#ifndef BATTLESIM_WARRIOR_H
#define BATTLESIM_WARRIOR_H

#include "Character.h"

namespace BattleSim {

    // Vereiste 4: useful and correct inheritance (explain why)
    // "Warrior erft publiek van Character ('is-a' relatie), waardoor alle basisfunctionaliteit rond HP, inventaris en schadeberekening hergebruikt wordt terwijl Warrior zijn eigen zware aanval toevoegt."
    class Warrior : public Character {
    public:
        explicit Warrior(const std::string& name);

        std::string specialAttack(Character& target) override;
        std::string getClassName() const override;
        std::string getSpecialSkillName() const override;
        int getSpecialManaCost() const override;
    };

} // namespace BattleSim

#endif // BATTLESIM_WARRIOR_H
