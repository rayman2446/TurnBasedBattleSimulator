#ifndef BATTLESIM_COMBAT_INSPECTOR_H
#define BATTLESIM_COMBAT_INSPECTOR_H

#include <string>

namespace BattleSim {

    class Character;

    // Vereiste 35: useful friend function or class
    // "CombatInspector is gedeclareerd als friend class van Character zodat deze diagnostische klasse rechtstreeks toegang heeft tot interne tellers (zoals totalDamageDealt en activeEffects) voor het eindrapport, zonder die velden publiek te maken."
    class CombatInspector {
    public:
        static std::string generateDetailedReport(const Character& character);
    };

} // namespace BattleSim

#endif // BATTLESIM_COMBAT_INSPECTOR_H
