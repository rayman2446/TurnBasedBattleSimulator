#include "Weapon.h"
#include "MathUtils.h"

namespace BattleSim {

    // Vereiste 26: constructor forwarding
    // "De default constructor delegeert rechtstreeks naar de geparametriseerde constructor om duplicatie van validatie- en initialisatielogica te voorkomen."
    Weapon::Weapon()
        : Weapon("Rusty Iron Sword", 8, 5, 100) {}

    // Vereiste 25: member initialization in constructors (the stuff behind a colon)
    // "Via de member initialization list worden alle velden direct bij constructie geinitialiseerd in plaats van eerst default-geinitialiseerd en daarna overschreven te worden."
    Weapon::Weapon(const std::string& name, int baseDamage, unsigned char critChance, unsigned char durability)
        : name(name),
          baseDamage(clampValue(baseDamage, 1, 500)),
          critChance(clampValue<unsigned char>(critChance, 0, 100)),
          durability(clampValue<unsigned char>(durability, 0, 100)) {}

    Weapon::Weapon(const Weapon& other)
        : name(other.name),
          baseDamage(other.baseDamage),
          critChance(other.critChance),
          durability(other.durability) {}

    Weapon::~Weapon() = default;

    std::string Weapon::getName() const {
        return name;
    }

    int Weapon::getBaseDamage() const {
        return baseDamage;
    }

    unsigned char Weapon::getCritChance() const {
        return critChance;
    }

    unsigned char Weapon::getDurability() const {
        return durability;
    }

    void Weapon::degrade(unsigned char amount) {
        if (durability <= amount) {
            durability = 0;
        } else {
            durability = static_cast<unsigned char>(durability - amount);
        }
    }

    bool Weapon::isBroken() const {
        return durability == 0;
    }

} // namespace BattleSim
