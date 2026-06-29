#ifndef STRATEGY_H
#define STRATEGY_H

#include "allneed.h"
#include "gamedata.h"
#include "mainwindow.h"
class Strategy
{
public:
    Strategy();
    void setMainWindow(MainWindow* window) { m_mainWindow = window; }
    struct ActionRecord {
        int dx;
        int dy;
        int narutoSP;
        int ichigoSP;
        bool narutoCharged;
        bool ichigoCharged;
        int commandType;
        int state;
        int threatToNaruto;      // 鸣人面临的威胁（一护的飞行物）
        int threatToIchigo;      // 一护面临的威胁（鸣人的飞行物）
    };
    void CreatActionRecord(GameData::message* msg);
    int GetBattleState(int dx, int dy);
    void GetStrategy(int P);
    int getThreatLevelForNaruto();
    int getThreatLevelForIchigo();
    void run();
    void runQ(int priority);
    void melee();
    void kite();
    void control();
    void moveLong();
    int evaluateSituation();
    float getPlayerRangeProb(int state);
    float getPlayerDefenseProb(int state);
    float getPlayerGrabProb(int state);
    float getPlayerAttackProb(int state);
    bool tryUltimate();
    static const int MAX_HISTORY = 10;
    std::vector<ActionRecord> m_history;
private:
    int priority;
    int narutoX, narutoY;
    int ichigoX, ichigoY;
    int narutoSP, ichigoSP;
    int dx, dy;
    char narutoCharged;
    char ichigoCharged;
    int state;
    int threatToNaruto;
    int threatToIchigo;
    int narutoHP, ichigoHP;
    int situationScore;
    MainWindow* m_mainWindow = nullptr;
};

#endif // STRATEGY_H