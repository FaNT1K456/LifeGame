#ifndef WIDGET_H
#define WIDGET_H

#include <QWidget>
#include <QMouseEvent>
#include <QRegion>
#include <QPainter>
#include <QList>
#include <QPaintEvent>
#include <qobject.h>
#include "logic.h"
#include <QPushButton>


class Widget : public QWidget
{
    Q_OBJECT

public:
    Widget(QWidget *parent = nullptr);
    ~Widget();

protected:
    void paintEvent(QPaintEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void addCells();
    bool isActivated(int x, int y);
    void mouseMoveEvent(QMouseEvent *event) override;
    void checkMousePress(QPoint pos);
    QList<QList<int>> changed;

protected slots:
    void startSimulation();
    void endSimulation();
    void simulationStep();
    void oneStepSimulation();

private:
    QTimer *simulationTimer;
    QList<QList<QRegion>> cells;
    QPushButton *startSimulationButton = nullptr;
    bool continueSimulation = false;
};
#endif // WIDGET_H
