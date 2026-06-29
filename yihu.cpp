#include "yihu.h"
#include "gamedata.h"
YiHu::YiHu(QWidget*w):Character(8,2,1,w)
{
    int x=GameData::instance().GetSize();
    setGeometry(960, 240, 120, 120);
    setFlat(true);                    // 扁平风格
    setStyleSheet("background: transparent; border: none;");  // 完全透明
    connect(this, &QPushButton::clicked, []() {
        qDebug() << "MingRen clicked!";
    });
    show();
    GameData::instance().addCharacter(this);
}
void YiHu::SlashWave(int direction)
{
    SetState(10);
    SetDirection(direction);
    GameData::instance().update();
    int attackerX = GetX();
    int attackerY = GetY();
    Character* enemy = GameData::instance().GetMingRen();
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
            enemy->beAttacked(0);
            GameData::instance().ReduceSP(-1);
            GameData::instance().ReduceYSP(1);
        }
        else {
            enemy->beAttacked(10+5*level);
        }
        if (level<2)
        {
            level++;
            if (level<2&&power)
                level++;
            else if (level>=2&&power)
                enemy->beAttacked(10);
        }
        LosePower();
    }
    LosePower();
}
void YiHu::GetsugaTensho(int direction)
{
    SetState(13);
    SetDirection(direction);
    int X=GetX();
    int Y=GetY();
    int birthX=X;
    int birthY=Y;
    switch (direction)
    {
        case (0):birthY--;break;
        case (1):birthY++;break;
        case (2):birthX--;break;
        case (3):birthX++;break;
    }
    qDebug() << "Rasenshuriken direction:" << direction;

    int damage=30;
    if (power)
    {
        damage+=10;
        LosePower();
    }
    GameData::instance().addThing(GameData::things(birthX,birthY,damage,direction,1,0,1));
    // ===== 创建时立即进行一次伤害判定 =====
    Character* enemy = GameData::instance().GetMingRen();
    if (!enemy) return;

    // 月牙天冲判定范围：垂直3格
    // 根据飞行物方向判断范围
    bool inRange = false;
    int enemyX = enemy->GetX();
    int enemyY = enemy->GetY();

    if (direction == 0 || direction == 1) {
        // 上下方向：左右展开（X轴±1）
        if (abs(enemyX - birthX) <= 1 && enemyY == birthY) {
            inRange = true;
        }
    } else if (direction == 2 || direction == 3) {
        // 左右方向：上下展开（Y轴±1）
        if (abs(enemyY - birthY) <= 1 && enemyX == birthX) {
            inRange = true;
        }
    }

    if (inRange) {
        if (enemy->GetState() == 3) {
            // 防御时造成10穿透伤害
            enemy->beAttacked(5);
            qDebug() << "月牙天冲被防御，造成10穿透伤害";
        } else {
            enemy->beAttacked(damage);
            qDebug() << "月牙天冲创建时命中，伤害:" << damage;
        }
    }
}
void YiHu::GranReyCero(int direction)
{
    SetState(5);
    SetDirection(direction);
    int minX, maxX, minY, maxY;
    int x=GetX();
    int y=GetY();
    switch (direction) {
    case 0:  // 上
        minX = x - 1; maxX = x + 1;
        minY = y - 3; maxY = y - 1;
        break;
    case 1:  // 下
        minX = x - 1; maxX = x + 1;
        minY = y + 1; maxY = y + 3;
        break;
    case 2:  // 左
        minX = x - 3; maxX = x - 1;
        minY = y - 1; maxY = y + 1;
        break;
    case 3:  // 右
        minX = x + 1; maxX = x + 3;
        minY = y - 1; maxY = y + 1;
        break;
    }
    Character* mingren=GameData::instance().GetMingRen();
    int mx=mingren->GetX();
    int my=mingren->GetY();
    if (mx>=minX&&mx<=maxX&&my>=minY&&my<=maxY)
    {

        if (mingren->GetState()==3)
        {
            mingren->beAttacked(20);
        }
        else
            mingren->beAttacked(50);
    }
    LosePower();
}