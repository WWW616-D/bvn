#include "mainwindow.h"
#include <QPainter>
#include <QApplication>
#include "yihu.h"
#include "mingren.h"
#include "gamedata.h"
#include "game.h"
#include <QPainterPath>
char MainWindow::GetWhoFirst() const
{
    return m_game ? m_game->GetWhoFirst() : 0;
}
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    GameData::instance().init(this);
    setupBoard();
}
MainWindow::~MainWindow()
{
}
void MainWindow::mousePressEvent(QMouseEvent *event)
{
    if (currentState == MENU)
    {
        currentState = GAME;
        update();
        QMainWindow::mousePressEvent(event);
        setupCommandPanel(this);
        m_game->Fighting(this);  // 直接调用 Game 的函数
    }
}
void MainWindow::setupCommandPanel(QWidget* m)
{
    // 在棋盘上方或右侧创建一个小面板
    m_commandLabel = new QLabel(m);
    m_commandLabel->setGeometry(10, 5*120+100, 300, 50);
    m_commandLabel->setStyleSheet(
        "background: rgba(0,0,0,0.7);"
        "color: white;"
        "border: 1px solid gray;"
        "border-radius: 5px;"
        "padding: 5px;"
        "font-size: 12px;"
        );
    m_commandLabel->setAlignment(Qt::AlignTop | Qt::AlignLeft);
    m_commandLabel->setText("本回合命令：\n(无)");
    m_commandLabel->show();
}

void MainWindow::addCommand(const QString& cmd)
{
    m_commands.append(cmd);
    while (m_commands.size() > 5) {
        m_commands.removeFirst();
    }
    QString text = "本回合命令：";
    for (int i = 0; i < m_commands.size(); i++) {
        text += QString("  %1. %2\n").arg(i + 1).arg(m_commands[i]);
    }
    m_commandLabel->setText(text);
}
void MainWindow::clearCommands()
{
    m_commands.clear();
    m_commandLabel->setText("📋 本回合命令：\n(无)");
}
void MainWindow::removeLastCommand()
{
    if (!m_commands.isEmpty()) {
        m_commands.removeLast();
    }
    QString text = "本回合命令：";
    if (m_commands.isEmpty()) {
        text += "\n(无)";
    } else {
        for (int i = 0; i < m_commands.size(); i++) {
            text += QString("\n  %1. %2").arg(i + 1).arg(m_commands[i]);
        }
    }
    m_commandLabel->setText(text);
}
void MainWindow::setupBoard()
{
    int windowWidth = cols * cellSize;
    int windowHeight = rows * cellSize+150;
    this->setFixedSize(windowWidth, windowHeight);
    this->setWindowTitle("战棋棋盘");
    this->setStyleSheet("background-color: white");
}
void MainWindow::Drawmap(QPainter& painter)
{
    painter.setRenderHint(QPainter::Antialiasing, true);

    // 1. 画背景（棋盘底色）
    painter.fillRect(0, 0, cols * cellSize, rows * cellSize, QColor(240, 230, 210));

    // 2. 画格子（浅色交替）
    for (int row = 0; row < rows; row++) {
        for (int col = 0; col < cols; col++) {
            QColor color = ((row + col) % 2 == 0) ? QColor(240, 230, 210) : QColor(220, 210, 190);
            painter.fillRect(col * cellSize, row * cellSize, cellSize, cellSize, color);
        }
    }

    // 3. 画网格线（细线）
    painter.setPen(QPen(Qt::gray, 1));
    for (int col = 0; col <= cols; col++) {
        painter.drawLine(col * cellSize, 0, col * cellSize, rows * cellSize);
    }
    for (int row = 0; row <= rows; row++) {
        painter.drawLine(0, row * cellSize, cols * cellSize, row * cellSize);
    }

    // 4. 加粗中间竖线（中线）
    painter.setPen(QPen(Qt::black, 4));
    int middleCol = cols / 2;
    painter.drawLine(middleCol * cellSize, 0, middleCol * cellSize, rows * cellSize);

    // 5. 画双方半场标记（可选）
    painter.setPen(QPen(QColor(0, 0, 0, 30), 2));
    painter.setFont(QFont("Arial", 14, QFont::Bold));
    painter.drawText(10, rows * cellSize - 10, "鸣人");
    painter.drawText(middleCol * cellSize + 10, rows * cellSize - 10, "一护");
}

void MainWindow::DrawGameStart(QPainter &painter)
{
    // 获取窗口大小
    int width = this->width();
    int height = this->height();

    QString path = "D:\\game\\BVN\\picture\\bestmenu.png";
    QPixmap pixmap(path);
    if (!pixmap.isNull()) {
        painter.drawPixmap(0, 0, width, height, pixmap);
    }
    painter.setPen(QPen(Qt::black, 3));
    QFont font = painter.font();
    font.setPointSize(24);
    font.setBold(true);
    painter.setFont(font);
    // 底部提示
    font.setPointSize(16);
    painter.setFont(font);
    painter.setPen(Qt::darkGray);
    painter.drawText(width / 2 - 100, height - 30, "点击任意位置开始游戏");
}
void MainWindow::drawData(QPainter& painter)
{
    int ap = GameData::instance().GetAP();
    int sp = GameData::instance().GetSP();
    int ysp = GameData::instance().GetYSP();
    int panelX = 320;  // 命令面板右侧
    int panelY = 5 * cellSize + 100;
    int panelWidth = 150;
    int panelHeight = 50;
    // 绘制半透明背景
    painter.fillRect(panelX, panelY, panelWidth, panelHeight, QColor(0, 0, 0, 180));
    painter.setPen(QPen(Qt::white, 1));
    painter.drawRect(panelX, panelY, panelWidth, panelHeight);
    // 绘制文字
    painter.setPen(Qt::white);
    QFont font = painter.font();
    font.setPointSize(10);
    painter.setFont(font);
    painter.drawText(panelX + 10, panelY + 20, QString("你的技能点: %1").arg(sp));
    painter.drawText(panelX + 10, panelY + 40, QString("敌方技能点: %1").arg(ysp));
    char whoFirst = GetWhoFirst();
    QString firstText = whoFirst ? "敌方先手" : "你先手";
    painter.drawText(panelX + 100, panelY + 20, firstText);
}
void MainWindow::drawThings(QPainter& painter)
{
    auto& things = GameData::instance().getThings();
    int size = GameData::instance().GetSize();

    for (const auto& t : things)
    {
        if (t.owner == 0) {
            int centerX = t.x * size + size / 2;
            int centerY = t.y * size + size / 2;
            int halfSize = size / 2;

            // ===== 1. 真正的扁椭圆（横向5格宽，纵向0.5格高）=====
            float ellipseW = size * 3.0;   // 横向5格宽
            float ellipseH = size * 0.6;   // 纵向0.6格高（非常扁）

            // ===== 2. 扁椭圆光晕 =====
            QPainterPath path;
            path.addEllipse(QPointF(centerX, centerY), ellipseW / 2, ellipseH / 2);
            painter.fillPath(path, QColor(100, 200, 255, 120));  // 光晕加深：40→80
            painter.setPen(QPen(QColor(100, 200, 255, 120), 1.5, Qt::DashLine));  // 边框加深：80→120
            painter.drawPath(path);

            // ===== 3. 中心球体光晕 =====
            QRadialGradient glow(centerX, centerY, halfSize * 2.2);
            glow.setColorAt(0, QColor(100, 200, 255, 150));  // 80→150
            glow.setColorAt(0.5, QColor(60, 160, 255, 100)); // 40→100
            glow.setColorAt(1, QColor(100, 200, 255, 0));
            painter.setBrush(QBrush(glow));
            painter.setPen(Qt::NoPen);
            painter.drawEllipse(centerX - halfSize * 2.2, centerY - halfSize * 2.2,
                                halfSize * 4.4, halfSize * 4.4);

            // ===== 4. 核心球体 =====
            QRadialGradient body(centerX, centerY, halfSize * 1.2);
            body.setColorAt(0, QColor(180, 235, 255, 230));
            body.setColorAt(0.6, QColor(80, 180, 255, 200));
            body.setColorAt(1, QColor(30, 100, 200, 180));
            painter.setBrush(QBrush(body));
            painter.setPen(QPen(QColor(0, 120, 255, 200), 2));
            painter.drawEllipse(centerX - halfSize * 1.2, centerY - halfSize * 1.2,
                                halfSize * 2.4, halfSize * 2.4);

            // ===== 5. 高光 =====
            QRadialGradient inner(centerX - halfSize * 0.2, centerY - halfSize * 0.3, halfSize * 0.7);
            inner.setColorAt(0, QColor(255, 255, 255, 220));
            inner.setColorAt(0.5, QColor(200, 240, 255, 120));
            inner.setColorAt(1, QColor(150, 220, 255, 30));
            painter.setBrush(QBrush(inner));
            painter.setPen(QPen(QColor(255, 255, 255, 80), 1));
            painter.drawEllipse(centerX - halfSize * 0.7, centerY - halfSize * 0.7,
                                halfSize * 1.4, halfSize * 1.4);

            // ===== 6. 核心亮点 =====
            QRadialGradient core(centerX - halfSize * 0.15, centerY - halfSize * 0.25, halfSize * 0.2);
            core.setColorAt(0, QColor(255, 255, 255, 250));
            core.setColorAt(1, QColor(200, 240, 255, 0));
            painter.setBrush(QBrush(core));
            painter.setPen(Qt::NoPen);
            painter.drawEllipse(centerX - halfSize * 0.3, centerY - halfSize * 0.35,
                                halfSize * 0.6, halfSize * 0.6);

            // ===== 7. 旋转手里剑纹理 =====
            painter.save();
            painter.translate(centerX, centerY);
            painter.setPen(QPen(QColor(255, 255, 255, 130), 2));
            for (int i = 0; i < 4; i++) {
                painter.rotate(45);
                painter.drawLine(0, 0, halfSize * 0.85, 0);
                painter.drawLine(halfSize * 0.3, -halfSize * 0.1, halfSize * 0.85, 0);
                painter.drawLine(halfSize * 0.3, halfSize * 0.1, halfSize * 0.85, 0);
                painter.rotate(45);
            }
            painter.restore();

            // ===== 8. ✧ 标记 =====
            painter.setFont(QFont("微软雅黑", 13, QFont::Bold));
            painter.setPen(QPen(QColor(255, 255, 255, 220)));
            painter.drawText(centerX - 10, centerY + 6, "✧");

            // ===== 9. 左右两侧范围小标记 =====
            painter.setPen(QPen(QColor(100, 200, 255, 80), 2));
            for (int side = -1; side <= 1; side += 2) {
                int dotX = centerX + side * size;
                painter.drawEllipse(dotX - 6, centerY - 6, 12, 12);
            }
        }
        if (t.type == 0 && t.owner == 1) {
            QString effectPath = GameData::instance().getYImagePath(13);
            QPixmap effectPixmap(effectPath);

            if (effectPixmap.isNull()) continue;

            // 根据方向旋转图片
            int angle = 0;
            switch (t.direction) {
            case 0: angle = -90; break;      // 向上 → 不转
            case 1: angle = 90; break;    // 向下 → 转180°
            case 2: angle = 180; break;    // 向左 → 转270°
            case 3: angle = 0; break;     // 向右 → 转90°
            }
            QTransform transform;
            transform.rotate(angle);
            QPixmap rotated = effectPixmap.transformed(transform, Qt::SmoothTransformation);

            // 月牙天冲：横跨3格的剑气
            if (t.direction == 0 || t.direction == 1) {
                // 上下方向：左右展开（横向3格）
                int drawX = (t.x - 1) * size;
                int drawY = t.y * size;
                painter.drawPixmap(drawX, drawY, size * 3, size, rotated);
            } else {
                // 左右方向：上下展开（纵向3格）
                int drawX = t.x * size;
                int drawY = (t.y - 1) * size;
                painter.drawPixmap(drawX, drawY, size, size * 3, rotated);
            }
        }
    }
}
void MainWindow::drawEnd(QPainter& painter)
{
    int width = this->width();
    int height = this->height();

    // 半透明黑色遮罩
    painter.fillRect(0, 0, width, height, QColor(0, 0, 0, 150));

    int gameOver = GameData::instance().isGameOver();  // 1=玩家获胜, 2=电脑获胜

    if (gameOver == 1) {
        // 玩家获胜
        QString path = "D:\\game\\BVN\\picture\\win.png";
        QPixmap pixmap(path);
        if (!pixmap.isNull()) {
            painter.drawPixmap(0, 0, width, height, pixmap);
        }
    } else if (gameOver == 2) {
        // 电脑获胜
        QString path = "D:\\game\\BVN\\picture\\dead.png";
        QPixmap pixmap(path);
        if (!pixmap.isNull()) {
            painter.drawPixmap(0, 0, width, height, pixmap);
        }
    }
}
void MainWindow::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);  // 避免编译器警告
    QPainter painter(this);
    if (!GameData::instance().isGameOver()){
        if(currentState== MENU)
        {
            DrawGameStart(painter);
        }
        else if(currentState== GAME)
        {
            Drawmap(painter);
            drawData(painter);
            drawIchigo(painter);
            drawNaruto(painter);
            drawThings(painter);
        }
    }
    else
    {
        drawEnd(painter);
        if (m_game) {
            // 通过game隐藏按钮
            m_game->hideAllButtons();
        }
    }
}