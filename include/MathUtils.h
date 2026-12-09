// Vereiste 13: correct protections (for header files)
// "Door include guards (#ifndef / #define / #endif) te gebruiken voorkomen we dat deze header bij meerdere #includes dubbel wordt gedefinieerd, wat anders redefinition-compilefouten veroorzaakt."
#ifndef BATTLESIM_MATH_UTILS_H
#define BATTLESIM_MATH_UTILS_H

#include <cstdint>

// Vereiste 36: everything in one or more self-made useful namespace(s)
// "Door heel onze battle simulator in de eigen namespace BattleSim onder te brengen, voorkomen we naamconflicten met standaardbibliotheken of toekomstige externe libraries."
namespace BattleSim {

    // Vereiste 34: useful template function or class
    // "Met deze template-functie clampValue kunnen we zowel int-waarden (zoals HP en mana) als unsigned char-waarden (zoals crit-kans en level) type-veilig binnen een minimum- en maximumgrens houden zonder code te dupliceren."
    template <typename T>
    T clampValue(T value, T minVal, T maxVal) {
        if (value < minVal) {
            return minVal;
        }
        if (value > maxVal) {
            return maxVal;
        }
        return value;
    }

    // Vereiste 33: correct usage of inline function
    // "Omdat calculateMitigatedDamage een kleine, veelvuldig aangeroepen schadeformule is tijdens elke aanval, vermijdt inline de overhead van een functie-aanroep terwijl de code toch netjes modulair blijft."
    inline int calculateMitigatedDamage(int rawDamage, unsigned char armor) {
        int reduced = rawDamage - static_cast<int>(armor / 2);
        return (reduced > 1) ? reduced : 1;
    }

} // namespace BattleSim

#endif // BATTLESIM_MATH_UTILS_H
