#ifndef GAME_H
#define GAME_H
#include "allneed.h"
#include "mingren.h"
#include "gamedata.h"
#include "strategy.h"
class MainWindow;
class game : public QObject
{
    Q_OBJECT
    public:
        game(MainWindow* w,Strategy* strategy){m_mainWindow=w;m_strategy=strategy;}
        void Fighting(QWidget* w);
        void CreatButton(QWidget* w);
        void MoveClicked();
        void ClearButtons()
        {
            for (QPushButton* btn : m_Buttons) {
                btn->hide();
                btn->deleteLater();
            }
            m_Buttons.clear();
        }
        void work();
        void check(){if (GameData::instance().GetAP()==0){m_moveButton->hide();m_attackButton->hide();m_defenseButton->hide();m_skillButton->hide();m_restButton->hide();m_BijuudamaButton->hide();
                m_strategy->GetStrategy(WhoFirst);
                QTimer::singleShot(600, this, &game::work);}}
        void AttackClicked();
        void DefenseClicked();
        void backState();
        void GetStrategy();
        void executeAction(Character* character, GameData::message* msg);
        void SkillClicked();
        void RestClicked();
        void KunaiClicked();
        void CatchClicked();
        void FlashClicked();
        void ShurikenClicked();
        void ChargeClicked();
         void hideAllButtons();
        void ThingsAttack();
        void StopDefense();
        void ChangePriority(){WhoFirst=!WhoFirst;}
        void BijuudamaClicked();
        void consumeSP(int type, int who);
        char GetWhoFirst() const { return WhoFirst; }
    private:
        MainWindow* m_mainWindow = nullptr;
        Strategy* m_strategy;
        QVector<QPushButton*> m_Buttons;
        QPushButton* m_moveButton = nullptr;
        QPushButton* m_attackButton = nullptr;
        QPushButton* m_defenseButton = nullptr;
        QPushButton* m_skillButton = nullptr;
        QPushButton* m_restButton = nullptr;
        QPushButton* m_BijuudamaButton = nullptr;
        char WhoFirst=0;
};
#endif // GAME_H

