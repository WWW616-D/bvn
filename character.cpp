#include "character.h"
#include "gamedata.h"
Character::Character(int x, int y, int who, QWidget* parent) : QPushButton(parent)
{
    qDebug() << "Character构造被调用, parent = " << parent;
    ix = x;
    iy = y;

    // 获取顶层窗口
    QWidget* topLevel = parent->window();  // 或者直接传 MainWindow 指针

    // 血条的父控件改为顶层窗口
    m_hpBar = new QProgressBar(topLevel);
    m_hpBar->setRange(0,150);
    m_hpBar->setValue(hp);
    m_hpBar->setStyleSheet(
        "QProgressBar { border: 1px solid gray; background: black; }"
        "QProgressBar::chunk { background: red; }"
        );
    m_hpBar->setGeometry(who*1100, 650, 100, 20);
    m_hpBar->show();

}
void Character::beAttacked(int damage)
{
    // 减少血量，子类可以重写
    hp -= damage;
    m_hpBar->setValue(hp);

    if (hp <= 0) {
        qDebug() << "角色死亡";
        // 延迟1秒再设置游戏结束
        QTimer::singleShot(1000, this, [this]() {
            if (this == GameData::instance().GetMingRen()) {
                GameData::instance().setGameOver(2);
            } else {
                GameData::instance().setGameOver(1);
            }
            GameData::instance().update();
        });
    }
}
void Character::MoveTo(int d,int x,int y,Character* people)
{
    // 获取敌人指针
    Character* enemy = nullptr;
    if (this == GameData::instance().GetMingRen()) {
        enemy = GameData::instance().GetYiHu();
    } else {
        enemy = GameData::instance().GetMingRen();
    }

    // 检查目标格是否有敌人
    if (x == enemy->GetX() && y == enemy->GetY()) {
        // 落点有敌人，无法移动
        qDebug() << "移动失败：目标格被敌人占据";
        return;
    }

    people->ChangeXY(x, y);
    int size = GameData::instance().GetSize();
    int px = y * size;
    int py = x * size;
    people->setGeometry(px, py, size, size);
    SetDirection(d);
    GameData::instance().update();
}

void Character::FlashTo(int direction, int x, int y, Character* people)
{
    // 先设置状态12（瞬步动画）
    SetState(12);
    SetDirection(direction);
    GameData::instance().update();  // 刷新显示瞬步图


    Character* enemy = nullptr;
    if (this == GameData::instance().GetMingRen()) {
        enemy = GameData::instance().GetYiHu();
    } else {
        enemy = GameData::instance().GetMingRen();
    }

    // 检查目标格是否有敌人
    if (x == enemy->GetX() && y == enemy->GetY()) {
        qDebug() << "瞬步失败：目标格被敌人占据";
        // 恢复普通状态
        SetState(1);
        GameData::instance().update();
        return;
    }

    // 移动
    people->ChangeXY(x, y);
    int size = GameData::instance().GetSize();
    int px = y * size;
    int py = x * size;
    people->setGeometry(px, py, size, size);
    GameData::instance().update();

    // 恢复普通状态（或保持瞬步图，看需求）
    // 如果想保留瞬步图，可以延迟再恢复
    QTimer::singleShot(200, this, [this]() {
        SetState(1);
        GameData::instance().update();
    });

}
void Character::attack(int direction, Character* attacker)
{
    SetState(2);
    SetDirection(direction);
    GameData::instance().update();
    int attackerX = attacker->GetX();
    int attackerY = attacker->GetY();

    // 根据方向计算攻击目标位置
    int targetX = attackerX;
    int targetY = attackerY;

    switch (direction) {
    case 0: targetY--; break;
    case 1: targetY++; break;
    case 2: targetX--; break;
    case 3: targetX++; break;
    default: break;
    }
    // 获取另一个角色（敌人）
    Character* enemy = nullptr;
    int who=0;
    if (this == GameData::instance().GetMingRen()) {
        enemy = GameData::instance().GetYiHu();
    } else {
        enemy = GameData::instance().GetMingRen();
        who=1;
    }
    int enemyX = enemy->GetX();
    int enemyY = enemy->GetY();
    // 判定攻击是否命中
    if (targetX == enemyX && targetY == enemyY && enemy->GetState()!=3)
    {
        enemy->beAttacked(20);
        if (power)
        {
            enemy->beAttacked(10);
        }
    } else if (targetX == enemyX && targetY == enemyY && enemy->GetState()==3)
    {
        if (who){GameData::instance().ReduceYSP(1);
            GameData::instance().ReduceSP(-1);}
        else{GameData::instance().ReduceSP(1);
            GameData::instance().ReduceYSP(-1);}
        this->beAttacked(5);
    }
    attacker->LosePower();
}
void Character::Catch(int direction, Character* attacker)
{
    SetState(11);
    SetDirection(direction);
    GameData::instance().update();
    int attackerX = attacker->GetX();
    int attackerY = attacker->GetY();

    // 根据方向计算攻击目标位置
    int targetX = attackerX;
    int targetY = attackerY;

    switch (direction) {
    case 0: targetY--; break;
    case 1: targetY++; break;
    case 2: targetX--; break;
    case 3: targetX++; break;
    default: break;
    }
    // 获取另一个角色（敌人）
    Character* enemy = nullptr;
    int who=0;
    if (this == GameData::instance().GetMingRen()) {
        enemy = GameData::instance().GetYiHu();
    } else {
        enemy = GameData::instance().GetMingRen();
        who=1;
    }
    int enemyX = enemy->GetX();
    int enemyY = enemy->GetY();
    // 判定攻击是否命中
    if (targetX == enemyX && targetY == enemyY && enemy->GetState()==3)
    {
        enemy->beAttacked(30);

    } else if (targetX == enemyX && targetY == enemyY && enemy->GetState()!=3)
    {
       enemy->beAttacked(5);
    }
}
void Character::defend()
{
    SetState(3);
    GameData::instance().update();
}
void Character::rest()
{
    SetState(4);
    int who=1;
    if (this == GameData::instance().GetMingRen()) {
        who=0;
    }
    if (who){GameData::instance().ReduceYSP(-1);}
    else{GameData::instance().ReduceSP(-1);}
    GameData::instance().update();
}
void Character::Charge(){power=1;GameData::instance().update();}
void Character::LosePower(){power=0;GameData::instance().update();}