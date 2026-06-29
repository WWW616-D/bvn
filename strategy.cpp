#include "strategy.h"
#include "mainwindow.h"

Strategy::Strategy()
{
    priority = 0;
    narutoX = narutoY = 0;
    ichigoX = ichigoY = 0;
    narutoSP = ichigoSP = 0;
    narutoHP = ichigoHP = 0;
    dx = dy = 0;
    narutoCharged = 0;
    ichigoCharged = 0;
    state = 0;
    threatToNaruto = 0;
    threatToIchigo = 0;
    situationScore = 0;
    m_mainWindow = nullptr;
}

float Strategy::getPlayerRangeProb(int state)
{
    int total = 0;
    int rangeCount = 0;
    for (const auto& record : m_history) {
        if (record.state == state) {
            total++;
            if (record.commandType == 10) rangeCount++;
        }
    }
    if (total == 0) return 0.5f;
    return (float)rangeCount / total;
}

float Strategy::getPlayerDefenseProb(int state)
{
    int total = 0;
    int defenseCount = 0;
    for (const auto& record : m_history) {
        if (record.state == state) {
            total++;
            if (record.commandType == 3) defenseCount++;
        }
    }
    if (total == 0) return 0.3f;
    return (float)defenseCount / total;
}

float Strategy::getPlayerGrabProb(int state)
{
    int total = 0;
    int grabCount = 0;
    for (const auto& record : m_history) {
        if (record.state == state) {
            total++;
            if (record.commandType == 11) grabCount++;
        }
    }
    if (total == 0) return 0.33f;
    return (float)grabCount / total;
}

float Strategy::getPlayerAttackProb(int state)
{
    int total = 0;
    int attackCount = 0;
    for (const auto& record : m_history) {
        if (record.state == state) {
            total++;
            if (record.commandType == 2) attackCount++;
        }
    }
    if (total == 0) return 0.33f;
    return (float)attackCount / total;
}

void Strategy::CreatActionRecord(GameData::message* msg)
{
    if (!msg) return;
    Character* naruto = GameData::instance().GetMingRen();
    Character* ichigo = GameData::instance().GetYiHu();
    int narutoX = naruto->GetX();
    int narutoY = naruto->GetY();
    int ichigoX = ichigo->GetX();
    int ichigoY = ichigo->GetY();

    ActionRecord record;
    record.dx = narutoX - ichigoX;
    record.dy = narutoY - ichigoY;
    record.narutoSP = GameData::instance().GetSP();
    record.ichigoSP = GameData::instance().GetYSP();
    record.narutoCharged = naruto->AskPower();
    record.ichigoCharged = ichigo->AskPower();
    record.commandType = msg->type;
    record.state = GetBattleState(record.dx, record.dy);
    record.threatToNaruto = getThreatLevelForNaruto();
    record.threatToIchigo = getThreatLevelForIchigo();

    if (m_history.size() >= MAX_HISTORY) {
        m_history.erase(m_history.begin());
    }
    m_history.push_back(record);
}

int Strategy::evaluateSituation()
{
    int ichigoScore = ichigoHP + ichigoSP * 10 + (ichigoCharged ? 20 : 0) - threatToIchigo * 10;
    int narutoScore = narutoHP + narutoSP * 10 + (narutoCharged ? 20 : 0) - threatToNaruto * 10;
    situationScore = ichigoScore - narutoScore;
    return situationScore;
}

int Strategy::GetBattleState(int dx, int dy)
{
    bool sameRow = (dy == 0);
    bool sameCol = (dx == 0);
    bool canMelee = false;
    bool canRange = false;

    if (sameRow || sameCol) {
        int dist = abs(dx) + abs(dy);
        if (dist <= 1) canMelee = true;
        if (dist <= 3) canRange = true;
    }

    if (canMelee) return 0;
    if (canRange) return 1;
    return 2;
}

int Strategy::getThreatLevelForIchigo() {
    auto& things = GameData::instance().getThings();
    Character* ichigo = GameData::instance().GetYiHu();
    int ichigoX = ichigo->GetX();
    int ichigoY = ichigo->GetY();

    for (const auto& t : things) {
        if (t.owner == 0) {
            if (t.y != ichigoY) continue;
            bool inFront = false;
            if (t.direction == 2 && ichigoX <= t.x) inFront = true;
            if (t.direction == 3 && ichigoX >= t.x) inFront = true;
            if (!inFront) continue;
            int dist = abs(t.x - ichigoX);
            if (dist <= 3) return 2;
            if (dist <= 5) return 1;
        }
    }
    return 0;
}

int Strategy::getThreatLevelForNaruto() {
    auto& things = GameData::instance().getThings();
    Character* naruto = GameData::instance().GetMingRen();
    int narutoX = naruto->GetX();
    int narutoY = naruto->GetY();

    for (const auto& t : things) {
        if (t.owner == 1) {
            int dx = narutoX - t.x;
            int dy = narutoY - t.y;

            switch (t.direction) {
            case 0:
                if (abs(dx) <= 1) {
                    if (dy == -1) return 2;
                    else if (dy == -2) return 1;
                }
                return 0;
            case 1:
                if (abs(dx) <= 1) {
                    if (dy == 1) return 2;
                    else if (dy == 2) return 1;
                }
                return 0;
            case 2:
                if (abs(dy) <= 1) {
                    if (dx == -1) return 2;
                    else if (dx == -2) return 1;
                }
                return 0;
            case 3:
                if (abs(dy) <= 1) {
                    if (dx == 1) return 2;
                    else if (dx == 2) return 1;
                }
                return 0;
            default: return 0;
            }
        }
    }
    return 0;
}

void Strategy::run()
{
    Character* ichigo = GameData::instance().GetYiHu();
    int ichigoY = ichigo->GetY();

    // 随机上下走：0=上，1=下
    int dir = (rand() % 2 == 0) ? 0 : 1;
    int targetY = (dir == 0) ? ichigoY - 1 : ichigoY + 1;

    // 如果出界，走反方向
    if (targetY < 0 || targetY > 4) {
        dir = (dir == 0) ? 1 : 0;
        targetY = (dir == 0) ? ichigoY - 1 : ichigoY + 1;
        // 如果反方向也出界（地图只有5行，实际上不会发生），保底走0
        if (targetY < 0 || targetY > 4) {
            dir = 0;
            targetY = 0;
        }
    }

    GameData::message* msg = new GameData::message(dir, 1, 1);
    GameData::instance().addYiHuMessage(msg);
    if (m_mainWindow) {
        m_mainWindow->addCommand("一护：逃跑");
    }
}

void Strategy::runQ(int priority)
{
    Character* ichigo = GameData::instance().GetYiHu();
    int ichigoY = ichigo->GetY();

    int dir = (rand() % 2 == 0) ? 0 : 1;
    int targetY = (dir == 0) ? ichigoY - 1 : ichigoY + 1;

    if (targetY < 0 || targetY > 4) {
        dir = (dir == 0) ? 1 : 0;
        targetY = (dir == 0) ? ichigoY - 1 : ichigoY + 1;
    }

    if (priority == 0) {
        GameData::message* msg = new GameData::message(dir, 12, 4);
        GameData::instance().addYiHuMessage(msg);
        if (m_mainWindow) {
            m_mainWindow->addCommand("一护：瞬步逃逸（鸣人先手）");
        }
    } else {
        GameData::message* msg = new GameData::message(dir, 1, 1);
        GameData::instance().addYiHuMessage(msg);
        if (m_mainWindow) {
            m_mainWindow->addCommand("一护：移动逃逸（一护先手）");
        }
    }
}

void Strategy::melee()
{
    int sp = GameData::instance().GetYSP();
    int dir;
    if (abs(dx) >= abs(dy)) {
        dir = (dx > 0) ? 3 : 2;
    } else {
        dir = (dy > 0) ? 1 : 0;
    }

    if (sp == 1) {
        int roll = rand() % 100;
        if (roll < 40) {
            run();
            if (m_mainWindow) m_mainWindow->addCommand("一护：SP不足，逃跑");
        } else {
            GameData::message* msg = new GameData::message(0, 4, 1);
            GameData::instance().addYiHuMessage(msg);
            if (m_mainWindow) m_mainWindow->addCommand("一护：SP不足，休息");
        }
        return;
    }

    int w[4] = {0};
    int total = 0;
    float defendProb = getPlayerDefenseProb(0);
    w[0] = 0;
    if (sp >= 2) {
        w[0] = 20;
        if (narutoHP < 20) w[0] += 20;
        if (situationScore > 30) w[0] += 10;
        if (defendProb > 0.4f) {
            w[1] -= (int)(defendProb * 20);
            if (w[0]<0)w[0]=0;
        }
    }

    w[1] = 0;
    if (sp >= 2) {
        w[1] = 20;

        if (defendProb > 0.4f) {
            w[1] += (int)(defendProb * 30);
        }
    }

    w[2] = 0;
    if (sp >= 2) {
        w[2] = 10;
        if (narutoHP<=40)w[2]+=10;
        float attackProb = getPlayerAttackProb(0);
        if (attackProb > 0.4f) {
            w[2] += (int)(attackProb * 30);
        }
        if (narutoCharged) w[2] += 10;
    }

    w[3] = 0;
    if (sp >= 1) {
        w[3] = 5;
        if (ichigoHP < 25) w[3] += 10;
        if (situationScore < -30) w[3] += 10;
    }

    if (w[0] == 0 && w[1] == 0 && w[2] == 0 && w[3] == 0) {
        w[0] = 10;
    }

    for (int i = 0; i < 4; i++) total += w[i];
    int roll = rand() % total;
    int cum = 0;
    for (int i = 0; i < 4; i++) {
        cum += w[i];
        if (roll < cum) {
            switch (i) {
            case 0: {
                GameData::message* msg = new GameData::message(dir, 2, 2);
                GameData::instance().addYiHuMessage(msg);
                if (m_mainWindow) m_mainWindow->addCommand("一护：普通攻击");
                return;
            }
            case 1: {
                GameData::message* msg = new GameData::message(dir, 11, 0);
                GameData::instance().addYiHuMessage(msg);
                if (m_mainWindow) m_mainWindow->addCommand("一护：抓取");
                return;
            }
            case 2: {
                GameData::message* msg = new GameData::message(0, 3, 3);
                GameData::instance().addYiHuMessage(msg);
                if (m_mainWindow) m_mainWindow->addCommand("一护：防御");
                return;
            }
            case 3: {
                int moveShortProb = situationScore + 40;
                if (moveShortProb < 0) moveShortProb = 0;
                if (moveShortProb > 100) moveShortProb = 100;

                int roll2 = rand() % 100;
                if (roll2 < moveShortProb) {
                    GameData::message* msg = new GameData::message(dir, 1, 1);
                    GameData::instance().addYiHuMessage(msg);
                    if (m_mainWindow) m_mainWindow->addCommand("一护：向敌人移动");
                } else {
                    moveLong();
                }
                return;
            }
            }
        }
    }
}

void Strategy::moveLong()
{
    Character* ichigo = GameData::instance().GetYiHu();
    int ichigoX = ichigo->GetX();
    int ichigoY = ichigo->GetY();
    Character* naruto = GameData::instance().GetMingRen();

    int validDirs[4];
    int validCount = 0;
    int dirs[4] = {0, 1, 2, 3};

    for (int i = 0; i < 4; i++) {
        int newX = ichigoX;
        int newY = ichigoY;

        switch (dirs[i]) {
        case 0: newY--; break;
        case 1: newY++; break;
        case 2: newX--; break;
        case 3: newX++; break;
        }

        if (newX < 0 || newX > 9 || newY < 0 || newY > 4) continue;
        if (newX == naruto->GetX() && newY == naruto->GetY()) continue;

        validDirs[validCount++] = dirs[i];
    }
    int chosenDir = validDirs[rand() % validCount];
    int moveProb = ichigoHP;
    int roll = rand() % 100;
    if (roll < moveProb) {
        GameData::message* msg = new GameData::message(chosenDir, 1, 1);
        GameData::instance().addYiHuMessage(msg);
        if (m_mainWindow) {
            m_mainWindow->addCommand("一护：移动拉开距离");
        }
    } else {
        if (GameData::instance().GetYSP() >= 2) {
            GameData::message* msg = new GameData::message(chosenDir, 12, 4);
            GameData::instance().addYiHuMessage(msg);
            if (m_mainWindow) {
                m_mainWindow->addCommand("一护：瞬步拉开距离");
            }
        } else {
            GameData::message* msg = new GameData::message(chosenDir, 1, 1);
            GameData::instance().addYiHuMessage(msg);
            if (m_mainWindow) {
                m_mainWindow->addCommand("一护：SP不够瞬步，改移动");
            }
        }
    }
}

void Strategy::kite()
{
    int sp = GameData::instance().GetYSP();
    int dist = abs(dx) + abs(dy);
    int dir;
    if (abs(dx) >= abs(dy)) {
        dir = (dx > 0) ? 3 : 2;
    } else {
        dir = (dy > 0) ? 1 : 0;
    }

    int w[6] = {0};
    int total = 0;

    w[0] = 0;
    if (sp >= 2) {
        w[0] = 20;
        if (narutoHP < 20) w[0] += 20;
        if (priority) w[0] += 10;
        if (situationScore >= 50) w[2] += 10;
    }

    w[1] = 0;
    if (sp >= 2) {
        w[1] = 15;
        if (ichigoHP < 40) w[1] += 20;
    }

    w[2] = 0;
    if (sp >= 3) {
        w[2] = 5;
        if (dist == 2) w[2] += 20;
        if (ichigoCharged) w[2] += 5;
        if (situationScore >= 40) w[2] += 10;
    }

    w[3] = 0;
    if (!ichigoCharged && sp >= 2) {
        w[3] = 5;
        if (dist >= 3) w[3] += 5;
        if (ichigoHP > 70) w[3] += 5;
    }

    w[4] = 5;
    if (sp <= 2) w[4] += 10;
    if (sp == 1) w[4] += 10;

    w[5] = 0;
    if (sp >= 1) {
        w[5] = 10;
        if (ichigoHP < 25) w[5] += 15;
        if (dist > 3) w[5] += 10;
        if (threatToIchigo >= 2) w[5] += 20;
    }

    float rangeProb = getPlayerRangeProb(1);
    float defenseProb = getPlayerDefenseProb(1);
    if (rangeProb > 0.6) {
        w[1] += (int)(rangeProb * 20);
    }
    if (defenseProb > 0.5) {
        w[0] -= (int)(defenseProb * 20);
        if (w[0] < 0) w[0] = 0;
    }

    for (int i = 0; i < 6; i++) total += w[i];
    int roll = rand() % total;
    int cum = 0;
    for (int i = 0; i < 6; i++) {
        cum += w[i];
        if (roll < cum) {
            switch (i) {
            case 0: {
                GameData::message* msg = new GameData::message(dir, 10, 2);
                GameData::instance().addYiHuMessage(msg);
                if (m_mainWindow) m_mainWindow->addCommand("一护：远攻");
                return;
            }
            case 1: {
                GameData::message* msg = new GameData::message(0, 3, 3);
                GameData::instance().addYiHuMessage(msg);
                if (m_mainWindow) m_mainWindow->addCommand("一护：防御");
                return;
            }
            case 2: {
                GameData::message* msg = new GameData::message(dir, 13, 2);
                GameData::instance().addYiHuMessage(msg);
                if (m_mainWindow) m_mainWindow->addCommand("一护：月牙天冲");
                return;
            }
            case 3: {
                GameData::message* msg = new GameData::message(0, 14, 1);
                GameData::instance().addYiHuMessage(msg);
                if (m_mainWindow) m_mainWindow->addCommand("一护：蓄能");
                return;
            }
            case 4: {
                GameData::message* msg = new GameData::message(0, 4, 1);
                GameData::instance().addYiHuMessage(msg);
                if (m_mainWindow) m_mainWindow->addCommand("一护：休息");
                return;
            }
            case 5: {
                int moveShortProb = situationScore + 40;
                if (moveShortProb < 0) moveShortProb = 0;
                if (moveShortProb > 100) moveShortProb = 100;

                int roll2 = rand() % 100;
                if (roll2 < moveShortProb) {
                    GameData::message* msg = new GameData::message(dir, 1, 1);
                    GameData::instance().addYiHuMessage(msg);
                    if (m_mainWindow) m_mainWindow->addCommand("一护：向敌人移动");
                } else {
                    moveLong();
                }
                return;
            }
            }
        }
    }
}

void Strategy::control()
{
    int sp = GameData::instance().GetYSP();
    int dir;
    if (abs(dx) >= abs(dy)) {
        dir = (dx > 0) ? 3 : 2;
    } else {
        dir = (dy > 0) ? 1 : 0;
    }

    int ChargeProb = 40;
    if (ichigoCharged == 0) {
        int roll = rand() % 100;
        if (roll < ChargeProb && sp >= 2) {
            GameData::message* msg = new GameData::message(0, 14, 1);
            GameData::instance().addYiHuMessage(msg);
            if (m_mainWindow) {
                m_mainWindow->addCommand("一护：蓄能");
            }
            return;
        }
    }

    int roll = rand() % 100;
    int restProb = 100 - 20 * sp;
    if (roll < restProb) {
        GameData::message* msg = new GameData::message(0, 4, 1);
        GameData::instance().addYiHuMessage(msg);
        if (m_mainWindow) {
            m_mainWindow->addCommand("一护：休息");
        }
        return;
    } else {
        int roll2 = rand() % 100;
        if (sp >= 3) {
            int attackProb = -50 + 20 * sp;
            if (roll2 < attackProb) {
                GameData::message* msg = new GameData::message(dir, 13, 2);
                GameData::instance().addYiHuMessage(msg);
                if (m_mainWindow) {
                    m_mainWindow->addCommand("一护：月牙天冲");
                }
                return;
            }
        }
        int moveShortProb = situationScore + 40;
        if (moveShortProb < 0) moveShortProb = 0;
        if (moveShortProb > 100) moveShortProb = 100;

        int roll3 = rand() % 100;
        if (roll3 < moveShortProb) {
            GameData::message* msg = new GameData::message(dir, 1, 1);
            GameData::instance().addYiHuMessage(msg);
            if (m_mainWindow) {
                m_mainWindow->addCommand("一护：向敌人移动");
            }
        } else {
            moveLong();
        }
    }
}

bool Strategy::tryUltimate()
{
    qDebug() << "=== 尝试释放大招 ===";
    if (!ichigoCharged) return false;
    if (ichigoSP < 5) return false;
    qDebug() << "✓ 已蓄能";
    qDebug() << "✓ SP充足，当前SP=" << ichigoSP;
    int dirToEnemy;
    if (abs(dx) >= abs(dy)) {
        dirToEnemy = (dx > 0) ? 3 : 2;
    } else {
        dirToEnemy = (dy > 0) ? 1 : 0;
    }

    int centerX = ichigoX;
    int centerY = ichigoY;
    switch (dirToEnemy) {
    case 0: centerY -= 2; break;
    case 1: centerY += 2; break;
    case 2: centerX -= 2; break;
    case 3: centerX += 2; break;
    }

    bool canHit = false;
    for (int row = -1; row <= 1; row++) {
        for (int col = -1; col <= 1; col++) {
            int targetX = centerX + col;
            int targetY = centerY + row;
            if (targetX == narutoX && targetY == narutoY) {
                canHit = true;
                break;
            }
        }
        if (canHit) break;
    }

    if (!canHit) return false;

    int ultProb = 10;
    if (priority == 0) {
        ultProb -= 5;
    } else {
        ultProb += 15;
    }

    if (situationScore > 50) ultProb += 20;
    else if (situationScore > 20) ultProb += 10;
    else if (situationScore < -30) ultProb -= 10;

    if (narutoHP < 50) ultProb += 20;
    if (narutoHP < 20) ultProb += 10;

    if (ultProb < 0) ultProb = 0;
    if (ultProb > 90) ultProb = 90;

    int roll = rand() % 100;
    if (roll >= ultProb) return false;

    GameData::message* msg = new GameData::message(dirToEnemy, 5, 1);
    GameData::instance().addYiHuMessage(msg);
    if (m_mainWindow) {
        m_mainWindow->addCommand(QString("一护：虚闪！命中判定！概率%1%").arg(ultProb));
    }
    return true;
}

void Strategy::GetStrategy(int P)
{
    Character* naruto = GameData::instance().GetMingRen();
    Character* ichigo = GameData::instance().GetYiHu();

    priority = P;
    narutoX = naruto->GetX();
    narutoY = naruto->GetY();
    ichigoX = ichigo->GetX();
    ichigoY = ichigo->GetY();
    narutoSP = GameData::instance().GetSP();
    ichigoSP = GameData::instance().GetYSP();
    narutoHP = naruto->GetHP();
    ichigoHP = ichigo->GetHP();
    dx = narutoX - ichigoX;
    dy = narutoY - ichigoY;
    narutoCharged = naruto->AskPower();
    ichigoCharged = ichigo->AskPower();
    state = GetBattleState(dx, dy);
    threatToNaruto = getThreatLevelForNaruto();
    threatToIchigo = getThreatLevelForIchigo();
    situationScore = evaluateSituation();

    if (tryUltimate())
        return;

    if (threatToIchigo == 2) {
        run();
        if (m_mainWindow) {
            m_mainWindow->addCommand("一护：受到飞行物威胁，逃跑");
        }
        return;
    } else if (narutoSP >= 5 && narutoCharged && dy == 0) {
        runQ(priority);
        if (m_mainWindow) {
            m_mainWindow->addCommand("一护：鸣人可能放大招，逃跑");
        }
        return;
    } else {
        switch (state) {
        case 0:
            melee();
            break;
        case 1:
            kite();
            break;
        case 2:
            control();
            break;
        }
    }
}