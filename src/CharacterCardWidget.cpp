#include "CharacterCardWidget.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QStringList>

namespace BattleSim {

    CharacterCardWidget::CharacterCardWidget(int index, bool heroCard, QWidget* parent)
        : QFrame(parent),
          cardIndex(index),
          isHeroCard(heroCard),
          isSelectedTarget(false),
          isAliveState(true) {
        setFrameShape(QFrame::StyledPanel);
        setMinimumWidth(260);
        if (!isHeroCard) {
            setCursor(Qt::PointingHandCursor);
        }

        auto* mainLayout = new QVBoxLayout(this);
        mainLayout->setSpacing(8);
        mainLayout->setContentsMargins(14, 14, 14, 14);

        auto* topRow = new QHBoxLayout();
        headerLabel = new QLabel("Character", this);
        headerLabel->setStyleSheet("font-size: 15px; font-weight: bold; color: #f8fafc;");

        roleBadgeLabel = new QLabel(isHeroCard ? "HELD" : "VIJAND", this);
        roleBadgeLabel->setAlignment(Qt::AlignCenter);
        roleBadgeLabel->setStyleSheet(
            isHeroCard
                ? "background-color: #0284c7; color: white; font-weight: bold; font-size: 11px; padding: 3px 8px; border-radius: 6px;"
                : "background-color: #dc2626; color: white; font-weight: bold; font-size: 11px; padding: 3px 8px; border-radius: 6px;"
        );

        topRow->addWidget(headerLabel);
        topRow->addStretch();
        topRow->addWidget(roleBadgeLabel);
        mainLayout->addLayout(topRow);

        auto* hpTitle = new QLabel("Levenspunten (HP)", this);
        hpTitle->setStyleSheet("color: #cbd5e1; font-size: 11px; font-weight: bold;");
        mainLayout->addWidget(hpTitle);

        hpBar = new QProgressBar(this);
        hpBar->setTextVisible(true);
        hpBar->setMinimumHeight(20);
        mainLayout->addWidget(hpBar);

        auto* manaTitle = new QLabel("Mana (MP)", this);
        manaTitle->setStyleSheet("color: #cbd5e1; font-size: 11px; font-weight: bold;");
        mainLayout->addWidget(manaTitle);

        manaBar = new QProgressBar(this);
        manaBar->setTextVisible(true);
        manaBar->setMinimumHeight(18);
        manaBar->setStyleSheet(
            "QProgressBar { background-color: #1e293b; border: 1px solid #334155; border-radius: 6px; color: white; text-align: center; font-weight: bold; }"
            "QProgressBar::chunk { background-color: #2563eb; border-radius: 5px; }"
        );
        mainLayout->addWidget(manaBar);

        weaponLabel = new QLabel("Wapen: -", this);
        weaponLabel->setStyleSheet("color: #e2e8f0; font-size: 12px; padding-top: 4px;");
        mainLayout->addWidget(weaponLabel);

        effectsLabel = new QLabel("Status: Normaal", this);
        effectsLabel->setWordWrap(true);
        effectsLabel->setStyleSheet("color: #94a3b8; font-size: 12px;");
        mainLayout->addWidget(effectsLabel);

        updateCardStyle();
    }

    void CharacterCardWidget::updateCardStyle() {
        if (!isAliveState) {
            setStyleSheet(
                "CharacterCardWidget { background-color: #111827; border: 2px solid #374151; border-radius: 12px; opacity: 0.6; }"
            );
            return;
        }

        if (isHeroCard) {
            setStyleSheet(
                "CharacterCardWidget { background-color: #1e293b; border: 2px solid #38bdf8; border-radius: 12px; }"
            );
        } else if (isSelectedTarget) {
            setStyleSheet(
                "CharacterCardWidget { background-color: #27202c; border: 2px solid #f59e0b; border-radius: 12px; }"
            );
        } else {
            setStyleSheet(
                "CharacterCardWidget { background-color: #1e293b; border: 2px solid #475569; border-radius: 12px; }"
            );
        }
    }

    void CharacterCardWidget::mousePressEvent(QMouseEvent* event) {
        if (!isHeroCard && isAliveState && event->button() == Qt::LeftButton) {
            emit cardClicked(cardIndex);
        }
        QFrame::mousePressEvent(event);
    }

    void CharacterCardWidget::updateFromCharacter(const Character& character) {
        isAliveState = character.isAlive();

        QString title = QString::fromStdString(character.getName() + " (" + character.getClassName() + ")");
        headerLabel->setText(title);

        if (!isAliveState) {
            roleBadgeLabel->setText("VERSLAGEN");
            roleBadgeLabel->setStyleSheet(
                "background-color: #4b5563; color: #d1d5db; font-weight: bold; font-size: 11px; padding: 3px 8px; border-radius: 6px;"
            );
        } else if (isHeroCard) {
            roleBadgeLabel->setText(QString("HELD • SPD %1").arg(character.getSpeed()));
        } else if (isSelectedTarget) {
            roleBadgeLabel->setText(QString("DOELWIT • SPD %1").arg(character.getSpeed()));
            roleBadgeLabel->setStyleSheet(
                "background-color: #d97706; color: white; font-weight: bold; font-size: 11px; padding: 3px 8px; border-radius: 6px;"
            );
        } else {
            roleBadgeLabel->setText(QString("VIJAND • SPD %1").arg(character.getSpeed()));
            roleBadgeLabel->setStyleSheet(
                "background-color: #dc2626; color: white; font-weight: bold; font-size: 11px; padding: 3px 8px; border-radius: 6px;"
            );
        }

        hpBar->setMaximum(character.getMaxHp());
        hpBar->setValue(character.getHp());
        hpBar->setFormat(QString("%1 / %2 HP").arg(character.getHp()).arg(character.getMaxHp()));

        double hpRatio = character.getMaxHp() > 0
            ? static_cast<double>(character.getHp()) / character.getMaxHp()
            : 0.0;
        QString hpColor = "#16a34a"; // Green
        if (hpRatio <= 0.25) {
            hpColor = "#dc2626"; // Red
        } else if (hpRatio <= 0.55) {
            hpColor = "#ea580c"; // Orange
        }
        hpBar->setStyleSheet(QString(
            "QProgressBar { background-color: #0f172a; border: 1px solid #334155; border-radius: 6px; color: white; text-align: center; font-weight: bold; }"
            "QProgressBar::chunk { background-color: %1; border-radius: 5px; }"
        ).arg(hpColor));

        manaBar->setMaximum(character.getMaxMana());
        manaBar->setValue(character.getMana());
        manaBar->setFormat(QString("%1 / %2 MP").arg(character.getMana()).arg(character.getMaxMana()));

        const Weapon& w = character.getEquippedWeapon();
        weaponLabel->setText(QString("Wapen: %1 (DMG +%2 | Armor %3 | Duurzaamheid %4%)")
                                 .arg(QString::fromStdString(w.getName()))
                                 .arg(w.getBaseDamage())
                                 .arg(character.getArmor())
                                 .arg(w.getDurability()));

        const auto& effects = character.getActiveEffects();
        if (effects.empty()) {
            effectsLabel->setText("Actieve effecten: Geen");
            effectsLabel->setStyleSheet("color: #94a3b8; font-size: 12px;");
        } else {
            QStringList list;
            for (const StatusEffect* eff : effects) {
                list << QString("%1 (-%2 HP, %3 beurten)")
                            .arg(QString::fromStdString(eff->getName()))
                            .arg(eff->getDamagePerTurn())
                            .arg(eff->getRemainingTurns());
            }
            effectsLabel->setText("Debuffs: " + list.join(", "));
            effectsLabel->setStyleSheet("color: #fbbf24; font-weight: bold; font-size: 12px;");
        }

        updateCardStyle();
    }

    void CharacterCardWidget::setSelectedTarget(bool selected) {
        isSelectedTarget = selected;
        updateCardStyle();
    }

    int CharacterCardWidget::getCardIndex() const {
        return cardIndex;
    }

} // namespace BattleSim
