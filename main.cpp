#include "mainwindow.h"
#include "game.h"
#include <QApplication>
#include "character.h"
#include "mingren.h"
#include "yihu.h"
#include "strategy.h"
int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    MainWindow w;
    MainWindow* parent=&w;
    Strategy* strategy = new Strategy();
    game mygame(parent,strategy);
    w.setGame(&mygame);
    strategy->setMainWindow(&w);
    w.show();
    return QApplication::exec();
}
