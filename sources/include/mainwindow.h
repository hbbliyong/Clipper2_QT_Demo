#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QPainter>
#include <vector>
#include "clipper2/clipper.h"
class QAction;
class QToolBar;
class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

protected:
    void paintEvent(QPaintEvent *event) override;

    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mouseDoubleClickEvent(QMouseEvent* event) override;
private :
	void drawPolygons();
	void selectEdge();
	void offsetEdge();
private:
    std::vector<Clipper2Lib::Path64> subjectPaths;
    std::vector<Clipper2Lib::Path64> solutionPaths;
    
    void createSamplePolygon();
    void offsetPolygon(double delta);

    QVector<QPointF> points;
    QPointF currentMovePoint;
    bool isDrawing;
};

#endif // MAINWINDOW_H