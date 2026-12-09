#include "StatusEffect.h"
#include "MathUtils.h"

namespace BattleSim {

    StatusEffect::StatusEffect()
        : StatusEffect("Minor Fatigue", 1, 1) {}

    StatusEffect::StatusEffect(const std::string& name, int damagePerTurn, unsigned char remainingTurns)
        : name(name),
          damagePerTurn(clampValue(damagePerTurn, 0, 200)),
          remainingTurns(remainingTurns) {}

    StatusEffect::StatusEffect(const StatusEffect& other)
        : name(other.name),
          damagePerTurn(other.damagePerTurn),
          remainingTurns(other.remainingTurns) {}

    StatusEffect::~StatusEffect() = default;

    std::string StatusEffect::getName() const {
        return name;
    }

    int StatusEffect::getDamagePerTurn() const {
        return damagePerTurn;
    }

    unsigned char StatusEffect::getRemainingTurns() const {
        return remainingTurns;
    }

    void StatusEffect::tickTurn() {
        if (remainingTurns > 0) {
            --remainingTurns;
        }
    }

    bool StatusEffect::isExpired() const {
        return remainingTurns == 0;
    }

} // namespace BattleSim
