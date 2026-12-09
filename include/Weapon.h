#ifndef BATTLESIM_WEAPON_H
#define BATTLESIM_WEAPON_H

#include <string>

namespace BattleSim {

    class Weapon {
    private:
        std::string name;
        int baseDamage;

        // Vereiste 37: 2 useful unsigned chars or other better usage of memory efficient type
        // "Een kritieke trefkans (0-100%) en wapenduurzaamheid (0-100) kunnen nooit negatief zijn en overschrijden nooit 255; unsigned char gebruikt slechts 1 byte per veld in plaats van 4 bytes voor een int."
        unsigned char critChance;
        unsigned char durability;

    public:
        // Vereiste 21: at least 2 default constructors
        // "Deze default constructor maakt het mogelijk om elk nieuw karakter automatisch uit te rusten met een standaard basiswapen zonder verplicht parameters mee te geven."
        Weapon();

        // Vereiste 22: at least 2 parameterized constructors
        // "Met deze geparametriseerde constructor kunnen we specifieke wapens met eigen naam, schade, crit-kans en duurzaamheid aanmaken voor verschillende klassen of vijanden."
        // Vereiste 30: default values in function definition
        // "De standaardwaarde durability = 100 zorgt ervoor dat nieuwe wapens standaard op volledige duurzaamheid starten, terwijl beschadigde wapens toch expliciet ingeladen kunnen worden."
        Weapon(const std::string& name, int baseDamage, unsigned char critChance, unsigned char durability = 100);

        // Vereiste 23: at least 2 copy constructors
        // "Wanneer een vijand of wapen als sjabloon wordt gekloond voor een volgende gevechtsronde, zorgt deze copy constructor voor een veilige diepe kopie van naam en statistieken."
        Weapon(const Weapon& other);

        // Vereiste 24: at least 2 destructors
        // "De destructor ruimt het Weapon-object deterministisch op wanneer het bijbehorende karakter wordt verwijderd."
        ~Weapon();

        Weapon& operator=(const Weapon& other) = default;

        std::string getName() const;
        int getBaseDamage() const;
        unsigned char getCritChance() const;
        unsigned char getDurability() const;

        void degrade(unsigned char amount = 5);
        bool isBroken() const;
    };

} // namespace BattleSim

#endif // BATTLESIM_WEAPON_H
