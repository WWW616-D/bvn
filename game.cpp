#include "allneed.h"
#include "game.h"
#include "mainwindow.h"
#include "gamedata.h"
#include "yihu.h"
#include "mingren.h"
typedef GameData::message message;

void game::consumeSP(int type, int who)
{
    // who: 0=鸣人, 1=一护
    int cost = 0;

    switch (type) {
    case 1:  // 移动
        cost = 1;
        break;
    case 2:  // 攻击
        cost = 2;
        break;
    case 3:  // 防御
        cost = 2;
        break;
    case 4:  // 休息
        cost = -1;  // 回复SP
        break;
    case 5:  // 大招
        cost = 5;
        break;
    case 10: // 远攻
        cost = 2;
        break;
    case 11: // 抓取
        cost = 2;
        break;
    case 12: // 瞬步
        cost = 2;
        break;
    case 13: // 飞行物
        cost = 3;
        break;
    case 14: // 蓄能
        cost = 2;
        break;
    default:
        return;  // 未知类型，不扣
    }

    if (who == 0) {
        // 鸣人
        int currentSP = GameData::instance().GetSP();
        if (currentSP >= cost || cost < 0) {
            GameData::instance().ReduceSP(cost);
        }
    } else {
        // 一护
        int currentSP = GameData::instance().GetYSP();
        if (currentSP >= cost || cost < 0) {
            GameData::instance().ReduceYSP(cost);
        }
    }
}
void game::executeAction(Character* character, GameData::message* msg)
{
    // 尝试转换为具体类型
    MingRen* mingren = dynamic_cast<MingRen*>(character);
    YiHu* yihu = dynamic_cast<YiHu*>(character);

    switch (msg->type) {
    case 1: {  // 移动
        int currentX = character->GetX();
        int currentY = character->GetY();
        int newX = currentX;
        int newY = currentY;
        switch (msg->direction) {
        case 0: newY--; break;
        case 1: newY++; break;
        case 2: newX--; break;
        case 3: newX++; break;
        }
        if (newX >= 0 && newX <= 9 && newY >= 0 && newY <= 4) {
            character->MoveTo(msg->direction, newX, newY, character);
            m_mainWindow->update();
        }
        break;
    }
    case 2: {  // 攻击
        character->attack(msg->direction, character);
        m_mainWindow->update();
        break;
    }
    case 3: {  // 防御
        character->defend();
        m_mainWindow->update();
        break;
    }
    case 4: {  // 休息
        character->rest();
        m_mainWindow->update();
        break;
    }
    case 5: {
        if (mingren) {
            mingren->Bijuudama(msg->direction);
        }
        else if (yihu)
        {
            yihu->GranReyCero(msg->direction);
        }
        m_mainWindow->update();
        break;
    }
    case 10: {  // 苦无攻击
        if (mingren) {
            mingren->KunaiAttack(msg->direction);
        } else if (yihu) {
            yihu->SlashWave(msg->direction);
        }
        m_mainWindow->update();
        break;
    }
    case 11: {  // 抓取
        character->Catch(msg->direction, character);
        m_mainWindow->update();
        break;
    }
    case 12: {  // 瞬身
        int currentX = character->GetX();
        int currentY = character->GetY();
        int newX = currentX;
        int newY = currentY;
        switch (msg->direction) {
        case 0: newY -= 2; break;
        case 1: newY += 2; break;
        case 2: newX -= 2; break;
        case 3: newX += 2; break;
        }
        if (newX >= 0 && newX <= 9 && newY >= 0 && newY <= 4) {
            character->FlashTo(msg->direction, newX, newY, character);
        } else {
            switch (msg->direction) {
            case 0: newY++; break;
            case 1: newY--; break;
            case 2: newX++; break;
            case 3: newX--; break;
            }
            character->FlashTo(msg->direction, newX, newY, character);
        }
        break;
    }
    case 13: {  // 飞行物
        if (mingren) {
            mingren->Rasenshuriken(msg->direction);
        }
        if (yihu) {
            yihu->GetsugaTensho(msg->direction);
        }
        break;
    }
    case 14: {  // 蓄能
        character->Charge();
        break;
    }
    default:
        break;
    }
}
void game::work()
{
    auto& mingrenQueue = GameData::instance().returnMingRenMessage();
    auto& yihuQueue = GameData::instance().returnYiHuMessage();
    // 两边队列都为空，结束回合
    if (mingrenQueue.isEmpty() && yihuQueue.isEmpty()) {
        GameData::instance().ReduceAP(-1);
        GameData::instance().ReduceSP(-1);
        GameData::instance().ReduceYSP(-1);
        m_mainWindow->clearCommands();
        m_moveButton->show();
        m_attackButton->show();
        m_defenseButton->show();
        m_skillButton->show();
        m_restButton->show();
        m_BijuudamaButton->show();
        GameData::instance().moveThings();
        m_mainWindow->update();
        WhoFirst=!WhoFirst;
        return;
    }
    ThingsAttack();
    StopDefense();
    // 取两个队列的队首
    GameData::message* mingrenMsg = mingrenQueue.isEmpty() ? nullptr : mingrenQueue.dequeue();
    m_strategy->CreatActionRecord(mingrenMsg);
    GameData::message* yihuMsg = yihuQueue.isEmpty() ? nullptr : yihuQueue.dequeue();
    if (mingrenMsg) {
        consumeSP(mingrenMsg->type, 0);  // 0=鸣人
    }
    if (yihuMsg) {
        consumeSP(yihuMsg->type, 1);     // 1=一护
    }
    int mingrenPrio = mingrenMsg ? mingrenMsg->priority : -1;
    int yihuPrio = yihuMsg ? yihuMsg->priority : -1;
    // 优先级高的先执行
    if (mingrenPrio > yihuPrio || mingrenPrio == yihuPrio && (!WhoFirst)) {
        executeAction(GameData::instance().GetMingRen(), mingrenMsg);
        delete mingrenMsg;
        if (yihuMsg) {
            executeAction(GameData::instance().GetYiHu(), yihuMsg);
            delete yihuMsg;
        }
    } else if (yihuPrio > mingrenPrio||mingrenPrio ==yihuPrio && (WhoFirst) && yihuMsg) {
        executeAction(GameData::instance().GetYiHu(), yihuMsg);
        delete yihuMsg;
        if (mingrenMsg) {
            executeAction(GameData::instance().GetMingRen(), mingrenMsg);
            delete mingrenMsg;
        }
    }
    // 延迟后处理下一条
    QTimer::singleShot(800, this, &game::backState);
    QTimer::singleShot(1600, this, &game::work);
}

void game::ThingsAttack()
{
    auto& things = GameData::instance().getThings();
    Character* mingren = GameData::instance().GetMingRen();
    Character* yihu = GameData::instance().GetYiHu();
    for (int i = things.size() - 1; i >= 0; i--) {
        auto& t = things[i];
        if (t.type == 0) {
            if (t.owner == 0) {
                if (yihu->GetX() >= t.x - 1 && yihu->GetX() <= t.x + 1 &&
                    yihu->GetY() == t.y) {
                    if (yihu->GetState()!=3)
                        yihu->beAttacked(t.damage);
                }
            } else {
                switch (t.direction) {
                case 0:
                case 1: {
                    if (mingren->GetX() >= t.x - 1 && mingren->GetX() <= t.x + 1 &&
                        mingren->GetY() == t.y) {
                        if (mingren->GetState()!=3)
                        mingren->beAttacked(t.damage);
                        things.removeAt(i);
                    }
                    break;
                }
                case 2:
                case 3: {
                    if (mingren->GetY() >= t.y - 1 && mingren->GetY() <= t.y + 1 &&
                        mingren->GetX() == t.x) {
                        if (mingren->GetState()!=3)
                            mingren->beAttacked(t.damage);
                        things.removeAt(i);
                    }
                    break;
                }
                }
            }
        }
    }
}

void game::GetStrategy()
{
    YiHu* yihu = dynamic_cast<YiHu*>(GameData::instance().GetYiHu());
    MingRen* mingren = dynamic_cast<MingRen*>(GameData::instance().GetMingRen());
}

void game::StopDefense()
{
    Character* mingren = GameData::instance().GetMingRen();
    Character* yihu = GameData::instance().GetYiHu();
    if (mingren && mingren->GetState() == 3) {
        mingren->SetState(1);
    }
    if (yihu && yihu->GetState() == 3) {
        yihu->SetState(1);
    }
    m_mainWindow->update();
}

void game::backState()
{
    Character* mingren = GameData::instance().GetMingRen();
    Character* yihu = GameData::instance().GetYiHu();
    if (mingren && mingren->GetState() != 3) {
        mingren->SetState(1);
    }
    if (yihu && yihu->GetState() != 3) {
        yihu->SetState(1);
    }
    m_mainWindow->update();
}

void game::MoveClicked()
{
    ClearButtons();
    int currentSP = GameData::instance().GetSP();
    if (currentSP < 1) {
        m_mainWindow->addCommand("SP不足，无法使用技能");
        QTimer::singleShot(500, this, [this]() {
            m_mainWindow->removeLastCommand();
        });
        return;
    }
    int size = GameData::instance().GetSize();
    MingRen* mingren = dynamic_cast<MingRen*>(GameData::instance().GetMingRen());
    Character* yihu = GameData::instance().GetYiHu();
    int x = mingren->GetX();
    int y = mingren->GetY();
    int dy[] = {-1, 1, 0, 0};
    int dx[] = {0, 0, -1, 1};
    for (int i = 0; i < 4; i++) {
        int newX = x + dx[i];
        int newY = y + dy[i];
        if (newX < 0 || newX > 9 || newY < 0 || newY > 4) {
            continue;
        }
        if (newX == yihu->GetX() && newY == yihu->GetY()) {
            continue;
        }
        int btnX = newX * size;
        int btnY = newY * size;
        int btnSize = size / 2;
        int offset = (size - btnSize) / 2;
        QPushButton* btn = new QPushButton("→", m_mainWindow);
        QString btnText;
        switch (i) {
        case 0: btnText = "↑"; break;
        case 1: btnText = "↓"; break;
        case 2: btnText = "←"; break;
        case 3: btnText = "→"; break;
        }
        btn->setText(btnText);
        btn->setGeometry(btnX + offset, btnY + offset, btnSize, btnSize);
        btn->setStyleSheet("background: lightgreen; border: 1px solid black;");
        connect(btn, &QPushButton::clicked, [this, i, mingren]() {
            message* a = new message(i, 1, 1);
            GameData::instance().addMingRenMessage(a);
            GameData::instance().ReduceAP(1);
            QString cmdText;
            switch (i) {
            case 0: cmdText = "↑ 向上移动"; break;
            case 1: cmdText = "↓ 向下移动"; break;
            case 2: cmdText = "← 向左移动"; break;
            case 3: cmdText = "→ 向右移动"; break;
            }
            m_mainWindow->addCommand(cmdText);
            m_mainWindow->update();
            ClearButtons();
            check();
        });
        btn->show();
        m_Buttons.append(btn);
    }
}

void game::AttackClicked()
{
    ClearButtons();
    int currentSP = GameData::instance().GetSP();
    if (currentSP < 2) {
        m_mainWindow->addCommand("SP不足，无法使用技能");
        QTimer::singleShot(500, this, [this]() {
            m_mainWindow->removeLastCommand();
        });
        return;
    }
    int size = GameData::instance().GetSize();
    MingRen* mingren = dynamic_cast<MingRen*>(GameData::instance().GetMingRen());
    int x = mingren->GetX();
    int y = mingren->GetY();
    int dy[] = {-1, 1, 0, 0};
    int dx[] = {0, 0, -1, 1};
    for (int i = 0; i < 4; i++) {
        int newX = x + dx[i];
        int newY = y + dy[i];
        if (newX < 0 || newX > 9 || newY < 0 || newY > 4) {
            continue;
        }
        int btnX = newX * size;
        int btnY = newY * size;
        int btnSize = size / 2;
        int offset = (size - btnSize) / 2;
        QPushButton* btn = new QPushButton("→", m_mainWindow);
        QString btnText;
        switch (i) {
        case 0: btnText = "↑"; break;
        case 1: btnText = "↓"; break;
        case 2: btnText = "←"; break;
        case 3: btnText = "→"; break;
        }
        btn->setText(btnText);
        btn->setGeometry(btnX + offset, btnY + offset, btnSize, btnSize);
        btn->setStyleSheet("background: lightgreen; border: 1px solid black;");
        connect(btn, &QPushButton::clicked, [this, i, mingren]() {
            message* a = new message(i, 2, 2);
            GameData::instance().addMingRenMessage(a);
            GameData::instance().ReduceAP(1);
            QString cmdText;
            switch (i) {
            case 0: cmdText = "向上普通攻击"; break;
            case 1: cmdText = "向下普通攻击"; break;
            case 2: cmdText = "向左普通攻击"; break;
            case 3: cmdText = "向右普通攻击"; break;
            }
            m_mainWindow->addCommand(cmdText);
            m_mainWindow->update();
            ClearButtons();
            check();
        });
        btn->show();
        m_Buttons.append(btn);
    }
}

void game::DefenseClicked()
{
    ClearButtons();
    int currentSP = GameData::instance().GetSP();
    if (currentSP < 2) {
        m_mainWindow->addCommand("SP不足，无法使用技能");
        QTimer::singleShot(500, this, [this]() {
            m_mainWindow->removeLastCommand();
        });
        return;
    }
    int size = GameData::instance().GetSize();
    MingRen* mingren = dynamic_cast<MingRen*>(GameData::instance().GetMingRen());
    int x = mingren->GetX();
    int y = mingren->GetY();
    int btnX = x * size;
    int btnY = y * size;
    int btnSize = size / 2;
    int offset = (size - btnSize) / 2;
    QPushButton* btn = new QPushButton("防", m_mainWindow);
    btn->setGeometry(btnX + offset, btnY + offset, btnSize, btnSize);
    btn->setStyleSheet("background: lightblue; border: 1px solid black; font-size: 20px;");
    btn->setText("🛡️");
    connect(btn, &QPushButton::clicked, [this, mingren]() {
        message* a = new message(0, 3, 3);
        GameData::instance().addMingRenMessage(a);
        GameData::instance().ReduceAP(1);
        QString cmdText = "防御姿态";
        m_mainWindow->addCommand(cmdText);
        m_mainWindow->update();
        ClearButtons();
        check();
    });
    btn->show();
    m_Buttons.append(btn);
}

void game::RestClicked()
{
    ClearButtons();
    int size = GameData::instance().GetSize();
    MingRen* mingren = dynamic_cast<MingRen*>(GameData::instance().GetMingRen());
    int x = mingren->GetX();
    int y = mingren->GetY();
    int btnX = x * size;
    int btnY = y * size;
    int btnSize = size / 2;
    int offset = (size - btnSize) / 2;
    QPushButton* btn = new QPushButton("休", m_mainWindow);
    btn->setGeometry(btnX + offset, btnY + offset, btnSize, btnSize);
    btn->setStyleSheet("background: lightgreen; border: 1px solid black; font-size: 20px;");
    btn->setText("🍥");
    connect(btn, &QPushButton::clicked, [this, mingren]() {
        message* a = new message(0, 4, 1);
        GameData::instance().addMingRenMessage(a);
        GameData::instance().ReduceAP(1);
        QString cmdText = "冥想休息";
        m_mainWindow->addCommand(cmdText);
        m_mainWindow->update();
        ClearButtons();
        check();
    });
    btn->show();
    m_Buttons.append(btn);
}

void game::ChargeClicked()
{
    ClearButtons();
    int currentSP = GameData::instance().GetSP();
    if (currentSP < 2) {
        m_mainWindow->addCommand("SP不足，无法使用技能");
        QTimer::singleShot(500, this, [this]() {
            m_mainWindow->removeLastCommand();
        });
        return;
    }
    int size = GameData::instance().GetSize();
    MingRen* mingren = dynamic_cast<MingRen*>(GameData::instance().GetMingRen());
    int x = mingren->GetX();
    int y = mingren->GetY();
    int btnX = x * size;
    int btnY = y * size;
    int btnSize = size / 2;
    int offset = (size - btnSize) / 2;
    QPushButton* btn = new QPushButton("蓄气", m_mainWindow);
    btn->setGeometry(btnX + offset, btnY + offset, btnSize, btnSize);
    btn->setStyleSheet("background: lightgreen; border: 1px solid black; font-size: 20px;");
    btn->setText("⚡");
    connect(btn, &QPushButton::clicked, [this, mingren]() {
        message* a = new message(0, 14, 1);
        GameData::instance().addMingRenMessage(a);
        GameData::instance().ReduceAP(1);
        QString cmdText = "蓄气";
        m_mainWindow->addCommand(cmdText);
        m_mainWindow->update();
        ClearButtons();
        check();
    });
    btn->show();
    m_Buttons.append(btn);
}

void game::SkillClicked()
{
    ClearButtons();
    QString btnText[] = {"苦无投掷", "抓取", "瞬身术", "螺旋手里剑", "蓄气"};
    for (int i = 0; i < 5; i++) {
        QPushButton* btn = new QPushButton(btnText[i], m_mainWindow);
        btn->setGeometry(500 + i * 80, 700, 80, 70);
        btn->setStyleSheet("background: lightblue; border: 1px solid black; font-size: 20px;");
        btn->show();
        switch (i) {
        case 0:
            connect(btn, &QPushButton::clicked, [this]() {
                ClearButtons();
                KunaiClicked();
            });
            break;
        case 1:
            connect(btn, &QPushButton::clicked, [this]() {
                ClearButtons();
                CatchClicked();
            });
            break;
        case 2:
            connect(btn, &QPushButton::clicked, [this]() {
                ClearButtons();
                FlashClicked();
            });
            break;
        case 3:
            connect(btn, &QPushButton::clicked, [this]() {
                ClearButtons();
                ShurikenClicked();
            });
            break;
        case 4:
            connect(btn, &QPushButton::clicked, [this]() {
                ClearButtons();
                ChargeClicked();
            });
            break;
        }
        m_Buttons.append(btn);
    }
}

void game::KunaiClicked()
{
    ClearButtons();
    int currentSP = GameData::instance().GetSP();
    if (currentSP < 2) {
        m_mainWindow->addCommand("SP不足，无法使用技能");
        QTimer::singleShot(500, this, [this]() {
            SkillClicked();
            m_mainWindow->removeLastCommand();
        });
        return;
    }
    int size = GameData::instance().GetSize();
    MingRen* mingren = dynamic_cast<MingRen*>(GameData::instance().GetMingRen());
    int x = mingren->GetX();
    int y = mingren->GetY();
    int dy[] = {-1, 1, 0, 0};
    int dx[] = {0, 0, -1, 1};
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 3; j++) {
            int newX = x + dx[i];
            int newY = y + dy[i];
            if (newX < 0 || newX > 9 || newY < 0 || newY > 4) {
                continue;
            }
            int btnX = (x + dx[i] * (1 + j)) * size;
            int btnY = (y + dy[i] * (1 + j)) * size;
            int btnSize = size / 2;
            int offset = (size - btnSize) / 2;
            QPushButton* btn = new QPushButton("→", m_mainWindow);
            QString btnText;
            switch (i) {
            case 0: btnText = "↑"; break;
            case 1: btnText = "↓"; break;
            case 2: btnText = "←"; break;
            case 3: btnText = "→"; break;
            }
            btn->setText(btnText);
            btn->setGeometry(btnX + offset, btnY + offset, btnSize, btnSize);
            btn->setStyleSheet("background: lightgreen; border: 1px solid black;");
            connect(btn, &QPushButton::clicked, [this, i, mingren]() {
                message* a = new message(i, 10, 2);
                GameData::instance().addMingRenMessage(a);
                GameData::instance().ReduceAP(1);
                QString cmdText;
                switch (i) {
                case 0: cmdText = "向上投掷苦无"; break;
                case 1: cmdText = "向下投掷苦无"; break;
                case 2: cmdText = "向左投掷苦无"; break;
                case 3: cmdText = "向右投掷苦无"; break;
                }
                m_mainWindow->addCommand(cmdText);
                m_mainWindow->update();
                ClearButtons();
                check();
            });
            btn->show();
            m_Buttons.append(btn);
        }
    }
}

void game::ShurikenClicked()
{
    ClearButtons();
    int currentSP = GameData::instance().GetSP();
    if (currentSP < 3) {
        m_mainWindow->addCommand("SP不足，无法使用技能");
        QTimer::singleShot(500, this, [this]() {
            SkillClicked();
            m_mainWindow->removeLastCommand();
        });
        return;
    }
    int size = GameData::instance().GetSize();
    MingRen* mingren = dynamic_cast<MingRen*>(GameData::instance().GetMingRen());
    int x = mingren->GetX();
    int y = mingren->GetY();
    int dy[] = {-1, 1, 0, 0};
    int dx[] = {0, 0, -1, 1};
    for (int i = 2; i < 4; i++) {
        int newX = x + dx[i];
        int newY = y + dy[i];
        if (newX < 0 || newX > 9 || newY < 0 || newY > 4) {
            continue;
        }
        int btnX = (x + dx[i]) * size;
        int btnY = (y + dy[i]) * size;
        int btnSize = size / 2;
        int offset = (size - btnSize) / 2;
        QPushButton* btn = new QPushButton("→", m_mainWindow);
        QString btnText;
        switch (i) {
        case 0: btnText = "↑"; break;
        case 1: btnText = "↓"; break;
        case 2: btnText = "←"; break;
        case 3: btnText = "→"; break;
        }
        btn->setText(btnText);
        btn->setGeometry(btnX + offset, btnY + offset, btnSize, btnSize);
        btn->setStyleSheet("background: lightgreen; border: 1px solid black;");
        connect(btn, &QPushButton::clicked, [this, i, mingren]() {
            message* a = new message(i, 13, 2);
            GameData::instance().addMingRenMessage(a);
            GameData::instance().ReduceAP(1);
            QString cmdText;
            switch (i) {
            case 2: cmdText = "向左扔出螺旋手里剑"; break;
            case 3: cmdText = "向右扔出螺旋手里剑"; break;
            }
            m_mainWindow->addCommand(cmdText);
            m_mainWindow->update();
            ClearButtons();
            check();
        });
        btn->show();
        m_Buttons.append(btn);
    }
}

void game::CatchClicked()
{
    ClearButtons();
    int currentSP = GameData::instance().GetSP();
    if (currentSP < 2) {
        m_mainWindow->addCommand("SP不足，无法使用技能");
        QTimer::singleShot(500, this, [this]() {
            m_mainWindow->removeLastCommand();
        });
        return;
    }
    int size = GameData::instance().GetSize();
    MingRen* mingren = dynamic_cast<MingRen*>(GameData::instance().GetMingRen());
    int x = mingren->GetX();
    int y = mingren->GetY();
    int dy[] = {-1, 1, 0, 0};
    int dx[] = {0, 0, -1, 1};
    for (int i = 0; i < 4; i++) {
        int newX = x + dx[i];
        int newY = y + dy[i];
        if (newX < 0 || newX > 9 || newY < 0 || newY > 4) {
            continue;
        }
        int btnX = newX * size;
        int btnY = newY * size;
        int btnSize = size / 2;
        int offset = (size - btnSize) / 2;
        QPushButton* btn = new QPushButton("→", m_mainWindow);
        QString btnText;
        switch (i) {
        case 0: btnText = "↑"; break;
        case 1: btnText = "↓"; break;
        case 2: btnText = "←"; break;
        case 3: btnText = "→"; break;
        }
        btn->setText(btnText);
        btn->setGeometry(btnX + offset, btnY + offset, btnSize, btnSize);
        btn->setStyleSheet("background: lightgreen; border: 1px solid black;");
        connect(btn, &QPushButton::clicked, [this, i, mingren]() {
            message* a = new message(i, 11, 0);
            GameData::instance().addMingRenMessage(a);
            GameData::instance().ReduceAP(1);
            QString cmdText;
            switch (i) {
            case 0: cmdText = "向上抓取"; break;
            case 1: cmdText = "向下抓取"; break;
            case 2: cmdText = "向左抓取"; break;
            case 3: cmdText = "向右抓取"; break;
            }
            m_mainWindow->addCommand(cmdText);
            m_mainWindow->update();
            ClearButtons();
            check();
        });
        btn->show();
        m_Buttons.append(btn);
    }
}

void game::FlashClicked()
{
    ClearButtons();
    int currentSP = GameData::instance().GetSP();
    if (currentSP < 2) {
        m_mainWindow->addCommand("SP不足，无法使用技能");
        QTimer::singleShot(500, this, [this]() {
            m_mainWindow->removeLastCommand();
        });
        return;
    }
    int size = GameData::instance().GetSize();
    MingRen* mingren = dynamic_cast<MingRen*>(GameData::instance().GetMingRen());
    Character* yihu = GameData::instance().GetYiHu();
    int x = mingren->GetX();
    int y = mingren->GetY();
    int dy[] = {-2, 2, 0, 0};
    int dx[] = {0, 0, -2, 2};
    for (int i = 0; i < 4; i++) {
        int newX = x + dx[i];
        int newY = y + dy[i];
        if (newX < 0 || newX > 9 || newY < 0 || newY > 4) {
            newX = x + dx[i] / 2;
            newY = y + dy[i] / 2;
            if (newX < 0 || newX > 9 || newY < 0 || newY > 4)
                continue;
        }
        if (newX == yihu->GetX() && newY == yihu->GetY()) {
            continue;
        }
        int btnX = newX * size;
        int btnY = newY * size;
        int btnSize = size / 2;
        int offset = (size - btnSize) / 2;
        QPushButton* btn = new QPushButton("→", m_mainWindow);
        QString btnText;
        switch (i) {
        case 0: btnText = "↑"; break;
        case 1: btnText = "↓"; break;
        case 2: btnText = "←"; break;
        case 3: btnText = "→"; break;
        }
        btn->setText(btnText);
        btn->setGeometry(btnX + offset, btnY + offset, btnSize, btnSize);
        btn->setStyleSheet("background: lightgreen; border: 1px solid black;");
        connect(btn, &QPushButton::clicked, [this, i, mingren]() {
            message* a = new message(i, 12, 4);
            GameData::instance().addMingRenMessage(a);
            GameData::instance().ReduceAP(1);
            QString cmdText;
            switch (i) {
            case 0: cmdText = "↑ 向上瞬身"; break;
            case 1: cmdText = "↓ 向下瞬身"; break;
            case 2: cmdText = "← 向左瞬身"; break;
            case 3: cmdText = "→ 向右瞬身"; break;
            }
            m_mainWindow->addCommand(cmdText);
            m_mainWindow->update();
            ClearButtons();
            check();
        });
        btn->show();
        m_Buttons.append(btn);
    }
}

void game::BijuudamaClicked()
{
    ClearButtons();
    MingRen* mingren = dynamic_cast<MingRen*>(GameData::instance().GetMingRen());
    int currentSP = GameData::instance().GetSP();
    if (currentSP < 5 || !(mingren->AskPower())) {
        m_mainWindow->addCommand("SP不足或未进入强化状态，无法使用尾兽玉");
        QTimer::singleShot(500, this, [this]() {
            m_mainWindow->removeLastCommand();
        });
        return;
    }
    int size = GameData::instance().GetSize();
    int x = mingren->GetX();
    int y = mingren->GetY();
    int dx[] = {0, 0, -1, 1};
    int dy[] = {-1, 1, 0, 0};
    for (int i = 0; i < 4; i++) {
        for (int dist = 1; dist <= 9; dist++) {
            int newX = x + dx[i] * dist;
            int newY = y + dy[i] * dist;
            if (newX < 0 || newX > 9 || newY < 0 || newY > 4) {
                break;
            }
            int btnX = newX * size;
            int btnY = newY * size;
            QPushButton* btn = new QPushButton(m_mainWindow);
            btn->setGeometry(btnX, btnY, size, size);
            btn->setStyleSheet("background: darkred; border: 2px solid red; font-size: 16px; color: white;");
            connect(btn, &QPushButton::clicked, [this, i, mingren, dist]() {
                message* a = new message(i, 5, 1);
                GameData::instance().addMingRenMessage(a);
                GameData::instance().ReduceAP(1);
                m_mainWindow->update();
                QString cmdText;
                switch (i) {
                case 0: cmdText = QString("向上尾兽玉 %1格").arg(dist); break;
                case 1: cmdText = QString("向下尾兽玉 %1格").arg(dist); break;
                case 2: cmdText = QString("向左尾兽玉 %1格").arg(dist); break;
                case 3: cmdText = QString("向右尾兽玉 %1格").arg(dist); break;
                }
                m_mainWindow->addCommand(cmdText);
                ClearButtons();
                check();
            });
            btn->show();
            m_Buttons.append(btn);
        }
    }
}

void game::CreatButton(QWidget* w)
{
    int size = GameData::instance().GetSize();

    m_moveButton = new QPushButton("move", w);
    m_moveButton->setGeometry(200, 600, 100, 100);
    m_moveButton->setStyleSheet("background: red;");
    connect(m_moveButton, &QPushButton::clicked, this, &game::MoveClicked);
    m_moveButton->show();

    m_attackButton = new QPushButton("attack", w);
    m_attackButton->setGeometry(350, 600, 100, 100);
    m_attackButton->setStyleSheet("background: red;");
    connect(m_attackButton, &QPushButton::clicked, this, &game::AttackClicked);
    m_attackButton->show();

    m_defenseButton = new QPushButton("defense", w);
    m_defenseButton->setGeometry(500, 600, 100, 100);
    m_defenseButton->setStyleSheet("background: red;");
    connect(m_defenseButton, &QPushButton::clicked, this, &game::DefenseClicked);
    m_defenseButton->show();

    m_skillButton = new QPushButton("skill", w);
    m_skillButton->setGeometry(650, 600, 100, 100);
    m_skillButton->setStyleSheet("background: red;");
    connect(m_skillButton, &QPushButton::clicked, this, &game::SkillClicked);
    m_skillButton->show();

    m_restButton = new QPushButton("rest", w);
    m_restButton->setGeometry(800, 600, 100, 100);
    m_restButton->setStyleSheet("background: red;");
    connect(m_restButton, &QPushButton::clicked, this, &game::RestClicked);
    m_restButton->show();

    m_BijuudamaButton = new QPushButton(" Bijuudama", w);
    m_BijuudamaButton->setGeometry(950, 600, 100, 100);
    m_BijuudamaButton->setStyleSheet("background: red;");
    connect(m_BijuudamaButton, &QPushButton::clicked, this, &game::BijuudamaClicked);
    m_BijuudamaButton->show();
}
void game::hideAllButtons()
{
    if (m_moveButton) m_moveButton->hide();
    if (m_attackButton) m_attackButton->hide();
    if (m_defenseButton) m_defenseButton->hide();
    if (m_skillButton) m_skillButton->hide();
    if (m_restButton) m_restButton->hide();
    if (m_BijuudamaButton) m_BijuudamaButton->hide();
}
void game::Fighting(QWidget* w)
{
    qDebug() << "Fighting收到的w:" << w;
    if (!w) return;
    MingRen* mingren = new MingRen(w);
    YiHu* yihu = new YiHu(w);
    CreatButton(w);
}