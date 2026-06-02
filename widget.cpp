#include "widget.h"
#include <qapplication.h>
#include <qdebug.h>
#include <qevent.h>
#include <qnamespace.h>
#include <qpushbutton.h>
#include <qregion.h>
#include "logic.h"
#include <QDebug>
#include <QPushButton>
#include <QThread>
#include <qthread.h>
#include <QApplication>
#include <QCoreApplication>
#include <QEventLoop>
#include <QTimer>



Widget::Widget(QWidget *parent)
    : QWidget(parent)
{
    this->resize(1045, 1130);
    this->addCells();
    this->startSimulationButton = new QPushButton("Start Simulation", this);
    this->startSimulationButton->setGeometry(25, 1090, 200, 30);
    connect(this->startSimulationButton, &QPushButton::clicked, this, &Widget::startSimulation);

    this->simulationTimer = new QTimer(this);
    connect(this->simulationTimer, &QTimer::timeout, this, &Widget::simulationStep);

    QPushButton *oneStepSimulationButton = new QPushButton("One Step", this);
    connect(oneStepSimulationButton, &QPushButton::clicked, this, &Widget::oneStepSimulation);

    oneStepSimulationButton->setGeometry(250, 1090, 200, 30);
}

Widget::~Widget() {}

void Widget::oneStepSimulation() {
    nextGeneration();
    this->update();
}

void Widget::simulationStep() {
    if (this->continueSimulation) {
        nextGeneration();
        this->update();
    } else {
        this->simulationTimer->stop();
    }
}

void Widget::paintEvent(QPaintEvent *event) {
    QPainter painter(this);
    for (int i = 0; i < this->cells.length(); ++i) {
        for (int j = 0; j < this->cells[i].length(); ++j) {
            painter.setClipRegion(cells[i][j]);

            QColor color;
            if (isActivated(i, j)) color = Qt::black;
            else color = Qt::white;

            painter.fillRect(cells[i][j].boundingRect(), color);
        }
    }
}

void Widget::startSimulation() {
    this->continueSimulation = true;
    connect(this->startSimulationButton, &QPushButton::clicked, this, &Widget::endSimulation);
    this->startSimulationButton->setText("End Simulation");
    this->simulationTimer->start(250);
}


bool Widget::isActivated(int x, int y) {
    if (getUniverseState()[x][y] == '*') {
        return true;
    }
    return false;
}

void Widget::endSimulation() {
    this->continueSimulation = false;
    this->startSimulationButton->setText("Start Simulation");
    connect(this->startSimulationButton, &QPushButton::clicked, this, &Widget::startSimulation);
}



void Widget::checkMousePress(QPoint pos) {
    if (this->continueSimulation) return;
    for (int i = 0; i < this->cells.length(); ++i) {
        for (int j = 0; j < this->cells[i].length(); ++j) {
            if (this->cells[i][j].contains(pos) && !changed.contains(QList<int> {i, j})) {
                if (this->isActivated(i, j)) {
                    changeUniverse(i, j, ' ');
                }
                else {
                    changeUniverse(i, j, '*');
                }
                changed.append(QList<int> {i, j});
                for (int x = 0; x < changed.length(); ++x) {
                    qDebug() << changed[x][0] << ' ' << changed[x][1];
                    qDebug() << '\n';
                }

                this->update();
            }
        }
    }


}


void Widget::mousePressEvent(QMouseEvent *event) {
    changed.clear();

    if (event->buttons() & Qt::LeftButton) {
         this->checkMousePress(event->pos());
         event->accept();
    }
}


void Widget::mouseMoveEvent(QMouseEvent *event) {

    if (event->buttons() & Qt::LeftButton) {
        this->checkMousePress(event->pos());
        event->accept();
    }

}

void Widget::addCells() {
    for (int i = 1; i < 31; i++) {
        this->cells.append(QList<QRegion>());
        for (int j = 1; j < 31; j++) {
            int x = i * 33;
            int y = j * 35;
            this->cells[i - 1].append(QRegion(x, y, 25, 25, QRegion::Rectangle));
        }
    }
}
