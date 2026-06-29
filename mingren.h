#ifndef MINGREN_H
#define MINGREN_H
#include "allneed.h"
#include "character.h"
class MingRen: public Character{
    Q_OBJECT
public:
    MingRen(QWidget* w);
    void KunaiAttack(int direction);
    void Rasenshuriken(int direction);
    void Bijuudama(int direction);
private:

};

#endif // MINGREN_H
