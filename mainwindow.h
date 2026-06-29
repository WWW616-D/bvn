#ifndef MAINWINDOW_H
#define MAINWINDOW_H
#include "allneed.h"
#include "yihu.h"
#include "mingren.h"
class game;
class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
    void setGame(game *game) { m_game = game; };
    enum GameState { MENU, GAME, OVER };
    GameState currentState = MENU;
    void addCommand(const QString& cmd);
    void clearCommands();  // 新回合时清空
    void setupCommandPanel(QWidget* m);
    void drawEnd(QPainter& painter);
    void removeLastCommand();
    void drawThings(QPainter& painter);
    char GetWhoFirst() const;
protected:
    void paintEvent(QPaintEvent *event) override;  // 绘图事件
private:
    void drawData(QPainter& painter);
    void setupBoard();  // 初始化棋盘
    void Drawmap(QPainter& painter);
    void DrawGameStart(QPainter &painter);
    void mousePressEvent(QMouseEvent *event) override; //告知重写
    void drawNaruto(QPainter& painter);  // 鸣人
    void drawIchigo(QPainter& painter);  // 一护
    void drawKunai(QPainter& painter, int cx, int cy, int direction);
    int rows = 5;       // 行数
    int cols = 10;      // 列数
    int cellSize = 120;  // 每个格子的大小（像素）
    game *m_game = nullptr;
    YiHu* yihu;
    MingRen* mingren;
    QLabel* m_commandLabel;      // 显示命令的标签
    QVector<QString> m_commands; // 存储本回合命令（最多5条）
};


#endif // MAINWINDOW_H