#include "BattleMainWindow.h"
#include "CombatException.h"
#include <QVBoxLayout>
#include <QGroupBox>
#include <QMessageBox>
#include <QScrollBar>

namespace BattleSim {

    BattleMainWindow::BattleMainWindow(QWidget* parent)
        : QMainWindow(parent),
          selectedEnemyIndex(0),
          heroCard(nullptr) {
        setWindowTitle("Turn-Based Battle Simulator (C++20 / Qt 6)");
        resize(1020, 720);

        autoBattleTimer = new QTimer(this);
        autoBattleTimer->setInterval(950);

        buildUserInterface();

        // Start default game immediately so arena is ready to play
        engine.setupNewGame(1, "Rayan");
        rebuildEnemyCards();
        refreshArenaUI();
        appendLogLine("Welkom in de Arena! Klik op een vijandkaart om je doelwit te kiezen en start een aanval.", "#38bdf8");
    }

    void BattleMainWindow::buildUserInterface() {
        setStyleSheet(
            "QMainWindow { background-color: #0f172a; }"
            "QGroupBox { color: #f8fafc; font-weight: bold; border: 1px solid #334155; border-radius: 10px; margin-top: 10px; padding-top: 10px; }"
            "QGroupBox::title { subcontrol-origin: margin; left: 12px; padding: 0 6px; }"
            "QLabel { color: #f8fafc; }"
            "QLineEdit, QComboBox { background-color: #1e293b; color: #f8fafc; border: 1px solid #475569; border-radius: 6px; padding: 6px 10px; font-size: 13px; }"
            "QPushButton { background-color: #2563eb; color: white; font-weight: bold; border-radius: 8px; padding: 8px 14px; font-size: 13px; }"
            "QPushButton:hover { background-color: #1d4ed8; }"
            "QPushButton:disabled { background-color: #334155; color: #64748b; }"
        );

        auto* central = new QWidget(this);
        setCentralWidget(central);
        auto* rootLayout = new QVBoxLayout(central);
        rootLayout->setSpacing(12);
        rootLayout->setContentsMargins(16, 14, 16, 14);

        // 1. Top Configuration & Persistence Bar
        auto* topBar = new QHBoxLayout();
        classSelector = new QComboBox(this);
        classSelector->addItem("1. Warrior (Tank & Heavy Cleave)");
        classSelector->addItem("2. Mage (Inferno Fireball + Burn)");
        classSelector->addItem("3. Archer (Speed & Poison Volley)");

        heroNameInput = new QLineEdit("Rayan", this);
        heroNameInput->setPlaceholderText("Naam van je held...");
        heroNameInput->setMaximumWidth(170);

        newGameButton = new QPushButton("Nieuw Gevecht", this);
        newGameButton->setStyleSheet("QPushButton { background-color: #059669; } QPushButton:hover { background-color: #047857; }");

        saveButton = new QPushButton("Opslaan", this);
        saveButton->setStyleSheet("QPushButton { background-color: #475569; } QPushButton:hover { background-color: #334155; }");

        loadButton = new QPushButton("Laden", this);
        loadButton->setStyleSheet("QPushButton { background-color: #475569; } QPushButton:hover { background-color: #334155; }");

        autoBattleButton = new QPushButton("Auto-Battle: UIT", this);
        autoBattleButton->setCheckable(true);
        autoBattleButton->setStyleSheet(
            "QPushButton { background-color: #7c3aed; }"
            "QPushButton:checked { background-color: #db2777; }"
        );

        topBar->addWidget(new QLabel("Klasse:", this));
        topBar->addWidget(classSelector);
        topBar->addWidget(new QLabel("Held:", this));
        topBar->addWidget(heroNameInput);
        topBar->addWidget(newGameButton);
        topBar->addStretch();
        topBar->addWidget(saveButton);
        topBar->addWidget(loadButton);
        topBar->addWidget(autoBattleButton);
        rootLayout->addLayout(topBar);

        // 2. Round Banner
        auto* bannerRow = new QHBoxLayout();
        roundBannerLabel = new QLabel("RONDE 1", this);
        roundBannerLabel->setStyleSheet("font-size: 18px; font-weight: bold; color: #38bdf8;");
        targetHintLabel = new QLabel("Geselecteerd doelwit: Shadow Knight (klik op een vijandkaart om te wisselen)", this);
        targetHintLabel->setStyleSheet("font-size: 13px; color: #fbbf24;");

        bannerRow->addWidget(roundBannerLabel);
        bannerRow->addStretch();
        bannerRow->addWidget(targetHintLabel);
        rootLayout->addLayout(bannerRow);

        // 3. Battle Arena (Hero Card vs Enemy Cards)
        auto* arenaLayout = new QHBoxLayout();
        arenaLayout->setSpacing(16);

        auto* heroGroup = new QGroupBox("Jouw Held", this);
        auto* heroBoxLayout = new QVBoxLayout(heroGroup);
        heroCard = new CharacterCardWidget(0, true, this);
        heroBoxLayout->addWidget(heroCard);
        heroBoxLayout->addStretch();

        auto* vsLabel = new QLabel("VS", this);
        vsLabel->setAlignment(Qt::AlignCenter);
        vsLabel->setStyleSheet("font-size: 24px; font-weight: bold; color: #ef4444; padding: 0 8px;");

        auto* enemiesGroup = new QGroupBox("Tegenstanders (Klik om doelwit te kiezen)", this);
        enemiesLayout = new QHBoxLayout(enemiesGroup);
        enemiesLayout->setSpacing(12);

        arenaLayout->addWidget(heroGroup, 1);
        arenaLayout->addWidget(vsLabel, 0);
        arenaLayout->addWidget(enemiesGroup, 2);
        rootLayout->addLayout(arenaLayout);

        // 4. Tactical Action Bar
        auto* actionsGroup = new QGroupBox("Gevechtsacties", this);
        auto* actionsLayout = new QHBoxLayout(actionsGroup);
        actionsLayout->setSpacing(12);

        basicAttackBtn = new QPushButton("Basis-aanval", this);
        basicAttackBtn->setStyleSheet("QPushButton { background-color: #2563eb; padding: 12px; } QPushButton:hover { background-color: #1d4ed8; }");

        specialAttackBtn = new QPushButton("Speciale aanval", this);
        specialAttackBtn->setStyleSheet("QPushButton { background-color: #dc2626; padding: 12px; } QPushButton:hover { background-color: #b91c1c; } QPushButton:disabled { background-color: #334155; color: #64748b; }");

        healthPotionBtn = new QPushButton("Health Potion (+40 HP)", this);
        healthPotionBtn->setStyleSheet("QPushButton { background-color: #16a34a; padding: 12px; } QPushButton:hover { background-color: #15803d; } QPushButton:disabled { background-color: #334155; color: #64748b; }");

        manaElixirBtn = new QPushButton("Mana Elixir (+30 MP)", this);
        manaElixirBtn->setStyleSheet("QPushButton { background-color: #0891b2; padding: 12px; } QPushButton:hover { background-color: #0e7490; } QPushButton:disabled { background-color: #334155; color: #64748b; }");

        actionsLayout->addWidget(basicAttackBtn);
        actionsLayout->addWidget(specialAttackBtn);
        actionsLayout->addWidget(healthPotionBtn);
        actionsLayout->addWidget(manaElixirBtn);
        rootLayout->addWidget(actionsGroup);

        // 5. Combat Log Feed
        auto* logGroup = new QGroupBox("Live Gevechtsverslag (BattleLogger)", this);
        auto* logLayout = new QVBoxLayout(logGroup);
        combatLogView = new QTextBrowser(this);
        combatLogView->setMinimumHeight(170);
        combatLogView->setStyleSheet(
            "QTextBrowser { background-color: #020617; color: #e2e8f0; border: 1px solid #334155; border-radius: 8px; padding: 8px; font-family: Consolas, monospace; font-size: 13px; }"
        );
        logLayout->addWidget(combatLogView);
        rootLayout->addWidget(logGroup, 1);

        // Connect Qt Signals & Slots
        connect(newGameButton, &QPushButton::clicked, this, &BattleMainWindow::onNewGameClicked);
        connect(saveButton, &QPushButton::clicked, this, &BattleMainWindow::onSaveGameClicked);
        connect(loadButton, &QPushButton::clicked, this, &BattleMainWindow::onLoadGameClicked);
        connect(basicAttackBtn, &QPushButton::clicked, this, &BattleMainWindow::onBasicAttackClicked);
        connect(specialAttackBtn, &QPushButton::clicked, this, &BattleMainWindow::onSpecialAttackClicked);
        connect(healthPotionBtn, &QPushButton::clicked, this, &BattleMainWindow::onHealthPotionClicked);
        connect(manaElixirBtn, &QPushButton::clicked, this, &BattleMainWindow::onManaElixirClicked);
        connect(autoBattleButton, &QPushButton::toggled, this, &BattleMainWindow::onToggleAutoBattle);
        connect(autoBattleTimer, &QTimer::timeout, this, &BattleMainWindow::onAutoBattleStep);
    }

    void BattleMainWindow::rebuildEnemyCards() {
        for (CharacterCardWidget* card : enemyCards) {
            enemiesLayout->removeWidget(card);
            delete card;
        }
        enemyCards.clear();

        const auto& enemies = engine.getEnemies();
        for (size_t i = 0; i < enemies.size(); ++i) {
            auto* card = new CharacterCardWidget(static_cast<int>(i), false, this);
            connect(card, &CharacterCardWidget::cardClicked, this, &BattleMainWindow::onEnemyCardClicked);
            enemiesLayout->addWidget(card);
            enemyCards.push_back(card);
        }
        selectedEnemyIndex = 0;
    }

    void BattleMainWindow::refreshArenaUI() {
        const Character* player = engine.getPlayer();
        const auto& enemies = engine.getEnemies();
        if (!player) return;

        roundBannerLabel->setText(QString("RONDE %1").arg(engine.getRoundNumber()));
        heroCard->updateFromCharacter(*player);

        // Ensure selectedEnemyIndex points to a living enemy if available
        if (selectedEnemyIndex < 0 || static_cast<size_t>(selectedEnemyIndex) >= enemies.size() ||
            !enemies[static_cast<size_t>(selectedEnemyIndex)]->isAlive()) {
            for (size_t i = 0; i < enemies.size(); ++i) {
                if (enemies[i]->isAlive()) {
                    selectedEnemyIndex = static_cast<int>(i);
                    break;
                }
            }
        }

        if (enemyCards.size() != enemies.size()) {
            rebuildEnemyCards();
        }

        QString activeTargetName = "Geen";
        for (size_t i = 0; i < enemies.size(); ++i) {
            bool isTarget = (static_cast<int>(i) == selectedEnemyIndex) && enemies[i]->isAlive();
            enemyCards[i]->setSelectedTarget(isTarget);
            enemyCards[i]->updateFromCharacter(*enemies[i]);
            if (isTarget) {
                activeTargetName = QString::fromStdString(enemies[i]->getName());
            }
        }

        targetHintLabel->setText("Geselecteerd doelwit: " + activeTargetName);

        bool battleActive = !engine.isBattleOver();
        int hpPotions = player->getInventory().at("Health Potion");
        int manaElixirs = player->getInventory().at("Mana Elixir");
        int specialCost = player->getSpecialManaCost();

        basicAttackBtn->setEnabled(battleActive);
        basicAttackBtn->setText(QString("Basis-aanval (%1)")
                                    .arg(QString::fromStdString(player->getEquippedWeapon().getName())));

        specialAttackBtn->setEnabled(battleActive && player->getMana() >= specialCost);
        specialAttackBtn->setText(QString("%1 (%2 MP)")
                                      .arg(QString::fromStdString(player->getSpecialSkillName()))
                                      .arg(specialCost));

        healthPotionBtn->setEnabled(battleActive && hpPotions > 0 && player->getHp() < player->getMaxHp());
        healthPotionBtn->setText(QString("Health Potion (%1 over)").arg(hpPotions));

        manaElixirBtn->setEnabled(battleActive && manaElixirs > 0 && player->getMana() < player->getMaxMana());
        manaElixirBtn->setText(QString("Mana Elixir (%1 over)").arg(manaElixirs));
    }

    void BattleMainWindow::appendLogLine(const QString& text, const QString& colorHex) {
        combatLogView->append(QString("<span style='color:%1;'>%2</span>").arg(colorHex, text.toHtmlEscaped()));
        combatLogView->verticalScrollBar()->setValue(combatLogView->verticalScrollBar()->maximum());
    }

    void BattleMainWindow::handlePlayerAction(int actionCode) {
        try {
            auto events = engine.executeFullTurn(actionCode, selectedEnemyIndex);
            for (const std::string& ev : events) {
                QString qEv = QString::fromStdString(ev);
                if (qEv.startsWith("[HELD]")) {
                    appendLogLine(qEv, "#4ade80");
                } else if (qEv.startsWith("[VIJAND]")) {
                    appendLogLine(qEv, "#f87171");
                } else if (qEv.startsWith("[EFFECT]")) {
                    appendLogLine(qEv, "#fbbf24");
                } else {
                    appendLogLine(qEv, "#38bdf8");
                }
            }
            refreshArenaUI();
            checkAndDisplayGameOver();
        } catch (const CombatException& ex) {
            appendLogLine(QString("[WAARSCHUWING] %1").arg(ex.what()), "#f97316");
        }
    }

    void BattleMainWindow::checkAndDisplayGameOver() {
        if (!engine.isBattleOver()) {
            return;
        }

        if (autoBattleButton->isChecked()) {
            autoBattleButton->setChecked(false);
        }

        appendLogLine("========================================", "#94a3b8");
        if (engine.didPlayerWin()) {
            appendLogLine("OVERWINNING! Alle tegenstanders zijn verslagen!", "#4ade80");
        } else {
            appendLogLine("NEDERLAAG! Je held is gevallen in de arena.", "#ef4444");
        }

        appendLogLine("--- Eindrapport (CombatInspector) ---", "#c084fc");
        for (const std::string& rep : engine.getFinalInspectorReports()) {
            appendLogLine(QString::fromStdString(rep), "#e9d5ff");
        }
    }

    void BattleMainWindow::onNewGameClicked() {
        if (autoBattleButton->isChecked()) {
            autoBattleButton->setChecked(false);
        }
        int classChoice = classSelector->currentIndex() + 1;
        std::string name = heroNameInput->text().trimmed().toStdString();
        engine.setupNewGame(classChoice, name);
        combatLogView->clear();
        rebuildEnemyCards();
        refreshArenaUI();
        appendLogLine(QString("Nieuw gevecht gestart met %1!").arg(QString::fromStdString(engine.getPlayer()->getName())), "#38bdf8");
    }

    void BattleMainWindow::onSaveGameClicked() {
        try {
            engine.saveGame("savegame.txt");
            appendLogLine("[SYSTEEM] Spel opgeslagen naar savegame.txt", "#38bdf8");
        } catch (const CombatException& ex) {
            QMessageBox::warning(this, "Opslaan mislukt", ex.what());
        }
    }

    void BattleMainWindow::onLoadGameClicked() {
        if (autoBattleButton->isChecked()) {
            autoBattleButton->setChecked(false);
        }
        if (engine.loadGame("savegame.txt")) {
            combatLogView->clear();
            rebuildEnemyCards();
            refreshArenaUI();
            appendLogLine("[SYSTEEM] Savegame geladen uit savegame.txt!", "#38bdf8");
        } else {
            QMessageBox::information(this, "Geen savegame", "Er is nog geen savegame.txt gevonden om te laden.");
        }
    }

    void BattleMainWindow::onEnemyCardClicked(int index) {
        selectedEnemyIndex = index;
        refreshArenaUI();
    }

    void BattleMainWindow::onBasicAttackClicked() {
        handlePlayerAction(1);
    }

    void BattleMainWindow::onSpecialAttackClicked() {
        handlePlayerAction(2);
    }

    void BattleMainWindow::onHealthPotionClicked() {
        handlePlayerAction(3);
    }

    void BattleMainWindow::onManaElixirClicked() {
        handlePlayerAction(4);
    }

    void BattleMainWindow::onToggleAutoBattle(bool checked) {
        if (checked) {
            if (engine.isBattleOver()) {
                onNewGameClicked();
            }
            autoBattleButton->setText("Auto-Battle: AAN");
            autoBattleTimer->start();
        } else {
            autoBattleTimer->stop();
            autoBattleButton->setText("Auto-Battle: UIT");
        }
    }

    void BattleMainWindow::onAutoBattleStep() {
        if (engine.isBattleOver()) {
            autoBattleButton->setChecked(false);
            return;
        }
        const Character* player = engine.getPlayer();
        if (player->getHp() < player->getMaxHp() / 2 && player->getInventory().at("Health Potion") > 0) {
            handlePlayerAction(3);
        } else if (player->getMana() >= player->getSpecialManaCost()) {
            handlePlayerAction(2);
        } else {
            handlePlayerAction(1);
        }
    }

} // namespace BattleSim
