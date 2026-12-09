#ifndef BATTLESIM_COMBAT_EXCEPTION_H
#define BATTLESIM_COMBAT_EXCEPTION_H

#include <stdexcept>
#include <string>

namespace BattleSim {

    // Vereiste 48: useful exception handling
    // "Een eigen CombatException-klasse laat ons ongeldige gevechtsacties (zoals een speciale aanval uitvoeren zonder voldoende mana of een leeg item gebruiken) gestructureerd opvangen zonder dat het spel crasht."
    class CombatException : public std::runtime_error {
    public:
        explicit CombatException(const std::string& message)
            : std::runtime_error(message) {}
    };

} // namespace BattleSim

#endif // BATTLESIM_COMBAT_EXCEPTION_H
