#include "CombatInspector.h"
#include "Character.h"
#include <sstream>

namespace BattleSim {

    std::string CombatInspector::generateDetailedReport(const Character& character) {
        std::ostringstream oss;
        oss << "[" << character.getClassName() << "] " << character.name
            << " | HP: " << character.hp << "/" << character.maxHp
            << " | Mana: " << character.mana << "/" << character.maxMana
            << " | Totale schade uitgedeeld: " << character.totalDamageDealt
            << " | Actieve effecten: " << character.activeEffects.size();
        return oss.str();
    }

} // namespace BattleSim
