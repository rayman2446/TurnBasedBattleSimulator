#ifndef BATTLESIM_STATUS_EFFECT_H
#define BATTLESIM_STATUS_EFFECT_H

#include <string>

namespace BattleSim {

    class StatusEffect {
    private:
        std::string name;
        int damagePerTurn;
        unsigned char remainingTurns;

    public:
        // Vereiste 21: at least 2 default constructors
        // "Deze tweede default constructor initialiseert een neutraal statuseffect voor tijdelijke buff/debuff-slots of arrays."
        StatusEffect();

        // Vereiste 22: at least 2 parameterized constructors
        // "Deze tweede geparametriseerde constructor maakt concrete effecten zoals Poison of Burn aan met exacte schade per beurt en duur."
        StatusEffect(const std::string& name, int damagePerTurn, unsigned char remainingTurns);

        // Vereiste 23: at least 2 copy constructors
        // "Deze tweede copy constructor maakt het mogelijk om een actief statuseffect te dupliceren (bijv. bij een spreuk die effecten verspreidt)."
        StatusEffect(const StatusEffect& other);

        // Vereiste 24: at least 2 destructors
        // "De destructor van StatusEffect wordt aangeroepen zodra een effect afloopt en met delete uit het dynamisch geheugen wordt verwijderd."
        ~StatusEffect();

        std::string getName() const;
        int getDamagePerTurn() const;
        unsigned char getRemainingTurns() const;
        void tickTurn();
        bool isExpired() const;
    };

} // namespace BattleSim

#endif // BATTLESIM_STATUS_EFFECT_H
