#include <cassert>
#include <iostream>
#include <memory>
#include <cstdio>
#include "MathUtils.h"
#include "Weapon.h"
#include "StatusEffect.h"
#include "Warrior.h"
#include "Mage.h"
#include "Archer.h"
#include "CombatException.h"
#include "CombatInspector.h"
#include "BattleEngine.h"

using namespace BattleSim;

// Vereiste 53: test-driven development (= written test plan or unit tests)
// "Deze geautomatiseerde unit tests verifiëren elke kerncomponent (schadeberekening, polymorfisme, statuseffecten, exceptions en save/load file-I/O) zodat regressies direct opgespoord worden."
void testMathAndTemplates() {
    assert(clampValue(150, 0, 100) == 100);
    assert(clampValue(-10, 0, 100) == 0);
    assert(clampValue<unsigned char>(250, 0, 100) == 100);
    assert(calculateMitigatedDamage(20, 10) == 15);
    assert(calculateMitigatedDamage(3, 20) == 1); // Minimum 1 damage
}

void testConstructorsAndComposition() {
    Weapon defaultSword;
    assert(defaultSword.getName() == "Rusty Iron Sword");
    assert(defaultSword.getDurability() == 100);

    Weapon customAxe("Battle Axe", 18, 15, 80);
    Weapon copiedAxe(customAxe);
    assert(copiedAxe.getName() == "Battle Axe");
    assert(copiedAxe.getBaseDamage() == 18);
    assert(copiedAxe.getDurability() == 80);
}

void testPolymorphismAndCombat() {
    std::unique_ptr<Character> warrior = std::make_unique<Warrior>("Arthur");
    std::unique_ptr<Character> mage = std::make_unique<Mage>("Merlin");
    std::unique_ptr<Character> archer = std::make_unique<Archer>("Robin");

    assert(warrior->getClassName() == "Warrior");
    assert(mage->getClassName() == "Mage");
    assert(archer->getClassName() == "Archer");

    int mageHpBefore = mage->getHp();
    warrior->specialAttack(*mage);
    assert(mage->getHp() < mageHpBefore);

    // Process Burn/Poison status effects
    archer->specialAttack(*warrior);
    auto logs = warrior->processStatusEffects();
    assert(!logs.empty());
}

void testExceptionsAndThisPointer() {
    Warrior w("TestWarrior");
    bool threwSelfAttack = false;
    try {
        w.basicAttack(w);
    } catch (const CombatException&) {
        threwSelfAttack = true;
    }
    assert(threwSelfAttack);

    // Exhaust mana and verify exception on specialAttack
    w.setMana(0);
    Mage dummy("Dummy");
    bool threwNoMana = false;
    try {
        w.specialAttack(dummy);
    } catch (const CombatException&) {
        threwNoMana = true;
    }
    assert(threwNoMana);

    // Test method chaining with *this
    w.setHp(50);
    w.healSelf(20).healSelf(10);
    assert(w.getHp() == 80);
}

void testSaveAndLoadPersistence() {
    const std::string testSave = "test_savegame.tmp";
    BattleEngine engine;
    engine.setupNewGame(2, "SaveHero");
    engine.saveGame(testSave);

    BattleEngine loadedEngine;
    assert(loadedEngine.loadGame(testSave));
    std::remove(testSave.c_str());
}

int main() {
    std::cout << "Starten van BattleSimulator Unit Tests...\n";
    testMathAndTemplates();
    std::cout << "  [OK] testMathAndTemplates\n";
    testConstructorsAndComposition();
    std::cout << "  [OK] testConstructorsAndComposition\n";
    testPolymorphismAndCombat();
    std::cout << "  [OK] testPolymorphismAndCombat\n";
    testExceptionsAndThisPointer();
    std::cout << "  [OK] testExceptionsAndThisPointer\n";
    testSaveAndLoadPersistence();
    std::cout << "  [OK] testSaveAndLoadPersistence\n";
    std::cout << "Alle unit tests zijn succesvol geslaagd!\n";
    return 0;
}
