#ifndef BATTLESIM_BATTLE_MAIN_WINDOW_H
#define BATTLESIM_BATTLE_MAIN_WINDOW_H

#include <QMainWindow>
#include <QComboBox>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>
#include <QTextBrowser>
#include <QTimer>
#include <QHBoxLayout>
#include <vector>
#include "BattleEngine.h"
#include "CharacterCardWidget.h"

namespace BattleSim {

    // Vereiste 56: meaningful usage of a GUI (not just a screen that shows some text and a textfield)
    // "BattleMainWindow biedt een volwaardige grafische gevechtsarena met visuele HP/Mana-balken, klikbare vijandkaarten voor doelwitselectie, een dynamische actie-toolbar met voorraad- en manacontrole, een automatische QTimer-gevechtsmodus en een kleurgecodeerd HTML-gevechtsverslag."
    class BattleMainWindow : public QMainWindow {
        Q_OBJECT

    private:
        BattleEngine engine;
        int selectedEnemyIndex;

        QComboBox* classSelector;
        QLineEdit* heroNameInput;
        QPushButton* newGameButton;
        QPushButton* saveButton;
        QPushButton* loadButton;
        QPushButton* autoBattleButton;

        QLabel* roundBannerLabel;
        QLabel* targetHintLabel;

        CharacterCardWidget* heroCard;
        QHBoxLayout* enemiesLayout;
        std::vector<CharacterCardWidget*> enemyCards;

        QPushButton* basicAttackBtn;
        QPushButton* specialAttackBtn;
        QPushButton* healthPotionBtn;
        QPushButton* manaElixirBtn;

        QTextBrowser* combatLogView;
        QTimer* autoBattleTimer;

        void buildUserInterface();
        void rebuildEnemyCards();
        void refreshArenaUI();
        void appendLogLine(const QString& text, const QString& colorHex = "#e2e8f0");
        void handlePlayerAction(int actionCode);
        void checkAndDisplayGameOver();

    private slots:
        void onNewGameClicked();
        void onSaveGameClicked();
        void onLoadGameClicked();
        void onEnemyCardClicked(int index);
        void onBasicAttackClicked();
        void onSpecialAttackClicked();
        void onHealthPotionClicked();
        void onManaElixirClicked();
        void onToggleAutoBattle(bool checked);
        void onAutoBattleStep();

    public:
        explicit BattleMainWindow(QWidget* parent = nullptr);
    };

} // namespace BattleSim

#endif // BATTLESIM_BATTLE_MAIN_WINDOW_H
