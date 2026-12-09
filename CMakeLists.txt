cmake_minimum_required(VERSION 3.16)
project(TurnBasedBattleSimulator VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Threads REQUIRED)

include_directories(include)

set(CORE_SOURCES
    src/Weapon.cpp
    src/StatusEffect.cpp
    src/Character.cpp
    src/Warrior.cpp
    src/Mage.cpp
    src/Archer.cpp
    src/CombatInspector.cpp
    src/BattleLogger.cpp
    src/BattleEngine.cpp
)

add_executable(BattleSimulator src/main.cpp ${CORE_SOURCES})
target_link_libraries(BattleSimulator PRIVATE Threads::Threads)

if(MSVC)
    target_compile_options(BattleSimulator PRIVATE /W4)
else()
    target_compile_options(BattleSimulator PRIVATE -Wall -Wextra -Wpedantic)
endif()

enable_testing()
add_executable(BattleTests tests/test_battle.cpp ${CORE_SOURCES})
target_link_libraries(BattleTests PRIVATE Threads::Threads)
add_test(NAME AllBattleTests COMMAND BattleTests)
