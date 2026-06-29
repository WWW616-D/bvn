#include "mainwindow.h"
#include <QPainter>
#include <QApplication>
#include "yihu.h"
#include "mingren.h"
#include "gamedata.h"
void MainWindow::drawNaruto(QPainter& painter)
{
    MingRen* mingren = dynamic_cast<MingRen*>(GameData::instance().GetMingRen());
    if (!mingren) return;

    int x = mingren->GetX();
    int y = mingren->GetY();
    int state = mingren->GetState();
    int px = x * cellSize;
    int py = y * cellSize;
    int direction=mingren->GetDirection();
    int index;
    switch (state) {
    case 0:
    case 1:  index = 1; break;  // common
    case 2:  index = 2; break;  // attack
    case 3:  index = 3; break;  // defence
    case 4:  index = 4; break;  // rest
    case 5:  index = 5; break;  // weishouyu
    case 11: index = 7; break;  // catch
    case 12: index = 8; break;  // flash
    case 13: index = 9; break;  // luoxuanshoulijian
    case 14: index = 10; break; // charge
    default: index = 1; break;
    }
    if (mingren->AskPower()&&state==1)
        index=10;
    QString path = GameData::instance().getImagePath(index);
    QPixmap pixmap(path);
    if (index!=7) {
        painter.drawPixmap(px, py, cellSize, cellSize, pixmap);
    }
    else
    {
        int enemyX = x;
        int enemyY = y;
        switch (direction) {
        case 0: enemyY--; break;
        case 1: enemyY++; break;
        case 2: enemyX--; break;
        case 3: enemyX++; break;
        }
        // 计算抓取显示位置：优先后方，不行就侧面
        int drawX = enemyX;
        int drawY = enemyY;
        // 后方位置（敌人继续沿攻击方向再走一格）
        int backX = enemyX;
        int backY = enemyY;
        switch (direction) {
        case 0: backY--; break;
        case 1: backY++; break;
        case 2: backX--; break;
        case 3: backX++; break;
        }

        if (backX >= 0 && backX <= 9 && backY >= 0 && backY <= 4) {
            drawX = backX;
            drawY = backY;
        } else {
            drawX = x;
            drawY = y;
        }
        int drawPx = drawX * cellSize;
        int drawPy = drawY * cellSize;
        if (!pixmap.isNull()) {
            painter.drawPixmap(drawPx, drawPy, cellSize, cellSize, pixmap);
        }
    }
    if (state == 2) {
        int effectX = x;
        int effectY = y;
        switch (direction) {
        case 0: effectY--; break;  // 上
        case 1: effectY++; break;  // 下
        case 2: effectX--; break;  // 左
        case 3: effectX++; break;  // 右
        }
        if (effectX >= 0 && effectX <= 9 && effectY >= 0 && effectY <= 4) {
            int ex = effectX * cellSize;
            int ey = effectY * cellSize;
            QString effectPath = GameData::instance().getImagePath(11);  // 索引11的攻击特效图
            QPixmap effectPixmap(effectPath);
            if (!effectPixmap.isNull()) {
                painter.drawPixmap(ex, ey, cellSize, cellSize, effectPixmap);
            }
        }
    }
    if (state == 5) {
        int dx = 0, dy = 0;
        switch (direction) {
        case 0: dy = -1; break;
        case 1: dy = 1; break;
        case 2: dx = -1; break;
        case 3: dx = 1; break;
        }

        int currentX = x + dx;
        int currentY = y + dy;
        QString effectPath = GameData::instance().getImagePath(12);  // 尾兽玉特效图

        while (currentX >= 0 && currentX <= 9 && currentY >= 0 && currentY <= 4) {
            int ex = currentX * cellSize;
            int ey = currentY * cellSize;

            QPixmap effectPixmap(effectPath);
            if (!effectPixmap.isNull()) {
                painter.drawPixmap(ex, ey, cellSize, cellSize, effectPixmap);
            }
            currentX += dx;
            currentY += dy;
        }
    }
    if (state == 10) {
        int dx = 0, dy = 0;
        switch (direction) {
        case 0: dy = -1; break;
        case 1: dy = 1; break;
        case 2: dx = -1; break;
        case 3: dx = 1; break;
        }
        QString effectPath = GameData::instance().getImagePath(6);
        QPixmap effectPixmap(effectPath);
        // 前方1、2、3格都绘制
        for (int dist = 1; dist <= 3; dist++) {
            int targetX = x + dx * dist;
            int targetY = y + dy * dist;

            if (targetX >= 0 && targetX <= 9 && targetY >= 0 && targetY <= 4) {
                int ex = targetX * cellSize;
                int ey = targetY * cellSize;
                int angle = 0;
                switch (direction) {
                case 0: angle = 90; break;
                case 1: angle = -90; break;
                case 2: angle = 0; break;
                case 3: angle = 180; break;
                }
                QTransform transform;
                transform.rotate(angle);
                QPixmap rotated = effectPixmap.transformed(transform, Qt::SmoothTransformation);
                painter.drawPixmap(ex, ey, cellSize, cellSize, rotated);
            }
        }
    }
}
void MainWindow::drawIchigo(QPainter& painter)
{
    YiHu* yihu = dynamic_cast<YiHu*>(GameData::instance().GetYiHu());
    if (!yihu) return;

    int x = yihu->GetX();
    int y = yihu->GetY();
    int state = yihu->GetState();
    int px = x * cellSize;
    int py = y * cellSize;
    int direction = yihu->GetDirection();
    int index;
    switch (state) {
    case 0:
    case 1:  index = 1; break;  // common
    case 2:  index = 2; break;  // attack
    case 3:  index = 3; break;  // defence
    case 4:  index = 4; break;  // rest
    case 5:  index = 5; break;  // xushan
    case 11: index = 7; break;  // catch
    case 12: index = 8; break;  // flash
    case 13: index = 9; break;  // yueyatianchong
    case 14: index = 10; break; // charge
    default: index = 1; break;
    }
    if (yihu->AskPower()&&state==1)
        index=10;
    QString path = GameData::instance().getYImagePath(index);
    QPixmap pixmap(path);
    if (index!=7) {
        painter.drawPixmap(px, py, cellSize, cellSize, pixmap);
    }
    else
    {
        int enemyX = x;
        int enemyY = y;
        switch (direction) {
        case 0: enemyY--; break;
        case 1: enemyY++; break;
        case 2: enemyX--; break;
        case 3: enemyX++; break;
        }
        // 计算抓取显示位置：优先后方，不行就侧面
        int drawX = enemyX;
        int drawY = enemyY;
        // 后方位置（敌人继续沿攻击方向再走一格）
        int backX = enemyX;
        int backY = enemyY;
        switch (direction) {
        case 0: backY--; break;
        case 1: backY++; break;
        case 2: backX--; break;
        case 3: backX++; break;
        }
        if (backX >= 0 && backX <= 9 && backY >= 0 && backY <= 4) {
            drawX = backX;
            drawY = backY;
        }
        else {
            drawX = x;
            drawY = y;
        }
        int drawPx = drawX * cellSize;
        int drawPy = drawY * cellSize;
        if (!pixmap.isNull()) {
            painter.drawPixmap(drawPx, drawPy, cellSize, cellSize, pixmap);
        }
    }
    if (state == 2) {
        int effectX = x;
        int effectY = y;
        switch (direction) {
        case 0: effectY--; break;  // 上
        case 1: effectY++; break;  // 下
        case 2: effectX--; break;  // 左
        case 3: effectX++; break;  // 右
        }
        if (effectX >= 0 && effectX <= 9 && effectY >= 0 && effectY <= 4) {
            int ex = effectX * cellSize;
            int ey = effectY * cellSize;
            QString effectPath = GameData::instance().getYImagePath(11);  // 索引11的攻击特效图
            QPixmap effectPixmap(effectPath);
            if (!effectPixmap.isNull()) {
                painter.drawPixmap(ex, ey, cellSize, cellSize, effectPixmap);
            }
        }
    }
    if (state == 5) {
        int dx = 0, dy = 0;
        switch (direction) {
        case 0: dy = -2; break;
        case 1: dy = 2; break;
        case 2: dx = -2; break;
        case 3: dx = 2; break;
        }
        // 中心点：自身前方一格（根据方向偏移）
        int centerX = x + dx;
        int centerY = y + dy;

        QString effectPath = GameData::instance().getYImagePath(12);  // 用一护的图片索引

        // 遍历3×3范围（以center为中心）
        for (int row = -1; row <= 1; row++) {
            for (int col = -1; col <= 1; col++) {
                int targetX = centerX + col;  // X轴偏移（左右）
                int targetY = centerY + row;  // Y轴偏移（上下）

                if (targetX >= 0 && targetX <= 9 && targetY >= 0 && targetY <= 4) {
                    int ex = targetX * cellSize;
                    int ey = targetY * cellSize;
                    QPixmap effectPixmap(effectPath);
                    painter.drawPixmap(ex, ey, cellSize, cellSize, effectPixmap);
                }
            }
        }
    }
    if (state == 10) {
        int dx = 0, dy = 0;
        switch (direction) {
        case 0: dy = -1; break;
        case 1: dy = 1; break;
        case 2: dx = -1; break;
        case 3: dx = 1; break;
        }
        QString effectPath = GameData::instance().getYImagePath(6);
        QPixmap effectPixmap(effectPath);
        // 前方1、2、3格都绘制
        for (int dist = 1; dist <= 3; dist++) {
            int targetX = x + dx * dist;
            int targetY = y + dy * dist;

            if (targetX >= 0 && targetX <= 9 && targetY >= 0 && targetY <= 4) {
                int ex = targetX * cellSize;
                int ey = targetY * cellSize;
                int angle = 0;
                switch (direction) {
                case 0: angle = -90; break;
                case 1: angle = 90; break;
                case 2: angle = 180; break;
                case 3: angle = 0; break;
                }
                QTransform transform;
                transform.rotate(angle);
                QPixmap rotated = effectPixmap.transformed(transform, Qt::SmoothTransformation);
                painter.drawPixmap(ex, ey, cellSize, cellSize, rotated);
            }
        }
    }
}