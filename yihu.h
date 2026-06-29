#ifndef YIHU_H
#define YIHU_H
#include "allneed.h"
#include "character.h"
class YiHu: public Character{
    Q_OBJECT
public:
    YiHu(QWidget* w);
    void SlashWave(int direction);
    void GetsugaTensho(int direction);
    void GranReyCero(int diretion);
private:
    int level=0;
};


#endif
