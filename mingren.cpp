#include "mingren.h"
#include "gamedata.h"
MingRen::MingRen(QWidget*w):Character(1,2
                ,0,w)
{
    int x=GameData::instance().GetSize();
    setGeometry(120, 240, 120, 120);
    setFlat(true);                    // 扁平风格
    setStyleSheet("background: transparent; border: none;");  // 完全透明
    connect(this, &QPushButton::clicked, []() {
        qDebug() << "MingRen clicked!";
    });
    show();
    GameData::instance().addCharacter(this);
}
void MingRen::KunaiAttack(int direction)
{
    qDebug() << "鸣人坐标: (" << GetX() << "," << GetY() << ") 一护坐标: (" << GameData::instance().GetYiHu()->GetX() << "," << GameData::instance().GetYiHu()->GetY() << ")";
    SetState(10);
    SetDirection(direction);
    GameData::instance().update();
    int attackerX = GetX();
    int attackerY = GetY();
    Character* enemy = GameData::instance().GetYiHu();
    int enemyX = enemy->GetX();
    int enemyY = enemy->GetY();

    bool hit = false;

    // 同时判定距离1格和2格
    for (int dist = 1; dist <= 3; dist++) {
        int targetX = attackerX;
        int targetY = attackerY;

        switch (direction) {
        case 0: targetY -= dist; break;
        case 1: targetY += dist; break;
        case 2: targetX -= dist; break;
        case 3: targetX += dist; break;
        }

        // 边界检查
        if (targetX < 0 || targetX > 9 || targetY < 0 || targetY > 4) continue;

        if (targetX == enemyX && targetY == enemyY) {
            hit = true;
            break;
        }
    }
    // 命中判定
    if (hit) {
        if (enemy->GetState() == 3) {
            enemy->beAttacked(5);
            GameData::instance().ReduceYSP(-1);
            GameData::instance().ReduceSP(1);
            if (power)
            {
                enemy->beAttacked(5);
                LosePower();
            }
        } else {
            enemy->beAttacked(15);
            if (power)
            {
                enemy->beAttacked(10);
                LosePower();
            }
        }
    }
    if (!hit)
        qDebug() << "苦无未命中！";
    qDebug() << "鸣人坐标: (" << attackerX << "," << attackerY << ")";
    qDebug() << "一护坐标: (" << enemyX << "," << enemyY << ")";
    qDebug() << "攻击方向:" << direction;
    qDebug() << "一护状态:" << (int)enemy->GetState();
    LosePower();
}
void MingRen::Rasenshuriken(int direction)
{
    SetState(13);
    SetDirection(direction);
    int X=GetX();
    int birthY=GetY();
    int birthX=1;
    qDebug() << "Rasenshuriken direction:" << direction;
    if (direction==2)
        birthX=X-2;
    else if (direction==3)
        birthX=X+2;
    int damage=20;
    if (power)
    {
        damage+=5;
        LosePower();
    }
    GameData::instance().addThing(GameData::things(birthX,birthY,damage,direction,1,0,0));
    Character* enemy = GameData::instance().GetYiHu();
    if (!enemy) return;
}
void MingRen::Bijuudama(int direction)
{
    SetState(5);
    SetDirection(direction);
    GameData::instance().update();
    Character* enemy = GameData::instance().GetYiHu();
    int enemyX = enemy->GetX();
    int enemyY = enemy->GetY();
    bool hit = false;
    switch (direction) {
    case 0:
        if (enemyX == GetX() && enemyY < GetY()) {
            hit = true;
        }
        break;
    case 1:
        if (enemyX == GetX() && enemyY > GetY()) {
            hit = true;
        }
        break;
    case 2:
        if (enemyY == GetY() && enemyX < GetX()) {
            hit = true;
        }
        break;
    case 3:  // 右：列增加，行不变
        if (enemyY == GetY() && enemyX > GetX()) {
            hit = true;
        }
        break;
    }
    if (hit) {
        if (enemy->GetState() == 3) {
            enemy->beAttacked(20);
        } else {
            enemy->beAttacked(50);
        }
    }
    LosePower();
}