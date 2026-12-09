#ifndef BATTLESIM_CHARACTER_CARD_WIDGET_H
#define BATTLESIM_CHARACTER_CARD_WIDGET_H

#include <QFrame>
#include <QLabel>
#include <QProgressBar>
#include <QMouseEvent>
#include "Character.h"

namespace BattleSim {

    // Vereiste 51: useful Qt class (self made)
    // "CharacterCardWidget is een zelfgemaakte Qt-widgetklasse die erft van QFrame en de visuele status van elk karakter (HP-balk, Mana-balk, wapenstatistieken, actieve debuffs en doelwitselectie) bundelt in een herbruikbaar UI-component."
    class CharacterCardWidget : public QFrame {
        Q_OBJECT

    private:
        int cardIndex;
        bool isHeroCard;
        bool isSelectedTarget;
        bool isAliveState;

        QLabel* headerLabel;
        QLabel* roleBadgeLabel;
        QProgressBar* hpBar;
        QProgressBar* manaBar;
        QLabel* weaponLabel;
        QLabel* effectsLabel;

        void updateCardStyle();

    protected:
        void mousePressEvent(QMouseEvent* event) override;

    public:
        explicit CharacterCardWidget(int index, bool heroCard, QWidget* parent = nullptr);

        void updateFromCharacter(const Character& character);
        void setSelectedTarget(bool selected);
        int getCardIndex() const;

    signals:
        // Vereiste 52: useful usage of signals/slots
        // "Wanneer een speler op een vijandelijke CharacterCardWidget klikt, zendt deze widget het custom Qt-signaal cardClicked(int index) uit naar BattleMainWindow zodat het geselecteerde doelwit direct in de UI en combat-engine wordt bijgewerkt."
        void cardClicked(int index);
    };

} // namespace BattleSim

#endif // BATTLESIM_CHARACTER_CARD_WIDGET_H
