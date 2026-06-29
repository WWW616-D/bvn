#ifndef GAMEDATA_H
#define GAMEDATA_H
#include "allneed.h"
#include "character.h"
#include "mainwindow.h"
class Character;  // 前向声明，避免循环包含

class GameData : public QObject
{
    Q_OBJECT

public:
    struct Point {
        int x;
        int y;
    };
    struct message {
        int direction;  // 0=上, 1=下, 2=左, 3=右
        int type;       // 0=移动, 1=攻击, 2=技能
        int priority;
        message(int d = 0, int t = 0, int p=0) : direction(d), type(t), priority(p) {}
    };
    struct things
    {
        int x, y;
        int damage;
        int direction;
        int speed;
        int type;
        int owner;          // 0=鸣人, 1=一护

        things(int x, int y, int dmg, int dir, int spd, int t, int own)
            : x(x), y(y), damage(dmg), direction(dir), speed(spd), type(t), owner(own) {}
    };
    void addThing(const things& t) { m_things.append(t); }
    void removeThing(int index) { m_things.removeAt(index); }
    void clearThings() { m_things.clear(); }
    QVector<things>& getThings() { return m_things; }
    void moveThings() {
        for (int i = m_things.size() - 1; i >= 0; i--) {
            things& t = m_things[i];
            int speed=t.speed;
            switch (t.direction) {
            case 0: t.y-=speed; break;
            case 1: t.y+=speed; break;
            case 2: t.x-=speed; break;
            case 3: t.x+=speed; break;
            }
            if (t.x < 0 || t.x > 9 || t.y < 0 || t.y > 4) {
                m_things.removeAt(i);
            }
        }
    }
    // 获取单例实例（唯一入口）
    static GameData& instance() {
        static GameData instance;
        return instance;
    }

    // ========== 角色管理 ==========
    void addCharacter(Character* ch) { m_characters.append(ch); }
    void removeCharacter(Character* ch) { m_characters.removeOne(ch); }
    void clearCharacters() { m_characters.clear(); }
    Character* GetMingRen(){return m_characters[0];}
    Character* GetYiHu(){return m_characters[1];}
    const QVector<Character*>& getCharacters() const { return m_characters; }
    // ========== 游戏状态 ==========
    int getCurrentPlayer() const { return m_currentPlayer; }

    void setCurrentPlayer(int player) { m_currentPlayer = player; }

    int isGameOver() const { return m_gameOver; }

    void setGameOver(int over) { m_gameOver = over; }

    // ========== 地图数据（可选）==========
    int getCell(int x, int y) const { return m_mapData[y][x]; }

    void setCell(int x, int y, int value) { m_mapData[y][x] = value; }

    int GetSize(){return this->size;}

    int (&getMap())[5][10] {return m_mapData;}
    void addMingRenMessage(message* a){mingren_messages.enqueue(a);}
    void addYiHuMessage(message* a){yihu_messages.enqueue(a);}
    QQueue<message*>& returnMingRenMessage(){return mingren_messages;}
    QQueue<message*>& returnYiHuMessage(){return yihu_messages;}
    void ReduceAP(int x){AP-=x;}
    void ReduceSP(int x) {
        SP -= x;
        if (SP < 0) SP = 0;
        if (SP > 5) SP = 5;
    }
    void ReduceYAP(int x){YAP-=x;}
    void ReduceYSP(int x) {
        YSP -= x;
        if (YSP < 0) YSP = 0;
        if (YSP > 5) YSP = 5;
    }
    int GetAP(){return AP;}
    int GetSP(){return SP;}
    int GetYAP(){return YAP;}
    int GetYSP(){return YSP;}
    void init(MainWindow*m){m_mainWindow=m;}
    void update(){m_mainWindow->update();}
    QString getImagePath(int index)
    {
        if (index < 0 || index >= (int)m_imagePaths.size()) {
            return "";
        }
        return m_imagePaths[index];
    }

    QString getYImagePath(int index)
    {
        if (index < 0 || index >= (int)m_YimagePaths.size()) {
            return "";
        }
        return m_YimagePaths[index];
    }
private:
    // 私有构造函数（单例模式）
    GameData()
        : m_currentPlayer(0)
        , m_gameOver(false)
    {
        // 初始化地图为0
        for (int i = 0; i < 5; i++) {
            for (int j = 0; j < 10; j++) {
                m_mapData[i][j] = 0;
            }
        }
    }
    // ========== 私有数据 ==========
    QVector<Character*> m_characters;  // 所有角色指针
    QQueue<message*> mingren_messages;
    QQueue<message*> yihu_messages;
    MainWindow* m_mainWindow;
    QVector<things> m_things;
    int m_currentPlayer;                // 当前玩家（0=己方，1=敌方）
    int m_gameOver;
    int m_mapData[5][10];
    // 地图数据（5行10列）
    int size=120;
    int AP=1;
    int SP=4;
    int YAP=1;
    int YSP=4;
    std::vector<QString> m_imagePaths = {
        "picture/death.png",
        "picture/common.png",
        "picture/attack.png",
        "picture/defence.png",
        "picture/rest.png",
        "picture/weishouyu.png",
        "picture/kunai.png",
        "picture/catch.png",
        "picture/flash.png",
        "picture/luoxuanshoulijian.png",
        "picture/charge.png",
        "picture/wanzi.png",
        "picture/destroy.png"
    };

    std::vector<QString> m_YimagePaths = {
        "picture/ydeath.png",
        "picture/ycommon.png",
        "picture/yattack.png",
        "picture/ydefence.png",
        "picture/yrest.png",
        "picture/xushan.png",
        "picture/zhanjibo.png",
        "picture/ycatch.png",
        "picture/yflash.png",
        "picture/yueyatianchong.png",
        "picture/ycharge.png",
        "picture/zhanji.png",
        "picture/destroy.png",
        "picture/chong.png"
    };
};
#endif // GAMEDATA_H