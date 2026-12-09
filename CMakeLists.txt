cmake_minimum_required(VERSION 3.16)
project(TurnBasedBattleSimulator VERSION 2.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Threads REQUIRED)
find_package(Qt6 COMPONENTS Widgets QUIET)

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

if(Qt6_FOUND)
    message(STATUS "Qt6 Widgets gevonden: Qt6 GUI (BattleSimulator) wordt mee gecompileerd.")
    set(GUI_HEADERS
        include/CharacterCardWidget.h
        include/BattleMainWindow.h
    )
    set(GUI_SOURCES
        src/CharacterCardWidget.cpp
        src/BattleMainWindow.cpp
        src/gui_main.cpp
    )

    add_executable(BattleSimulator ${GUI_SOURCES} ${GUI_HEADERS} ${CORE_SOURCES})
    target_link_libraries(BattleSimulator PRIVATE Qt6::Widgets Threads::Threads)
    if(WIN32)
        set_target_properties(BattleSimulator PROPERTIES WIN32_EXECUTABLE ON)
    endif()
else()
    message(STATUS "Qt6 Widgets niet gevonden: alleen CLI-versie en tests worden gecompileerd.")
endif()

add_executable(BattleSimulatorCLI src/main.cpp ${CORE_SOURCES})
target_link_libraries(BattleSimulatorCLI PRIVATE Threads::Threads)

enable_testing()
add_executable(BattleTests tests/test_battle.cpp ${CORE_SOURCES})
target_link_libraries(BattleTests PRIVATE Threads::Threads)
add_test(NAME AllBattleTests COMMAND BattleTests)
