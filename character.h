#ifndef CHARACTER_H
#define CHARACTER_H
#include "allneed.h"
class Character: public QPushButton{
    Q_OBJECT
public:
    Character(int x,int y,int who,QWidget* parent = nullptr);
    int GetX(){return ix;}
    int GetY(){return iy;}
    void ChangeXY(int x,int y){ix=x;iy=y;}
    void SetState(char x){state=x;}
    void MoveTo(int d,int x,int y,Character* people);
    void attack(int direction, Character* attacker);
    void defend();
    char GetState(){return state;}
    void SetDirection(char x){direction=x;}
    int GetDirection(){return direction;}
    void Catch(int direction, Character* attacker);
    void FlashTo(int direction,int x,int y,Character* people);
    void rest();
    void Charge();
    void LosePower();
    char power=0;
    char AskPower(){return power;}
    void beAttacked(int damage);
    int GetHP(){return hp;}
private:
    int defense=100;
    int hp=150;
    int mp=100;
    int mpback=10;
    char state=1;
    int direction;
    int ix;
    int iy;

    QProgressBar* m_hpBar;
    QProgressBar* m_mpBar;
};
#endif // CHARACTER_H
