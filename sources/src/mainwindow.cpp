#include "mainwindow.h"
#include <QAction>
#include <QToolBar>
#include <qmessagebox.h>
#include <QMouseEvent>
using namespace Clipper2Lib;

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle("Qt + Clipper2 Demo");
    resize(800, 600);
    setMouseTracking(true); // 启用鼠标追踪
    isDrawing = false;

	auto drawPolygonAction = new QAction("Draw Polygon", this);
	drawPolygonAction->setStatusTip("Draw and offset a sample polygon");
    connect(drawPolygonAction, &QAction::triggered, this, &MainWindow::drawPolygons);

	auto selectedAction = new QAction("Select Action", this);
    connect(selectedAction, &QAction::triggered, this, &MainWindow::selectEdge);
	auto offsetAction = new QAction("Offset Action", this);
    connect(offsetAction, &QAction::triggered, this, [this]() {
        offsetEdge();
		QMessageBox::information(nullptr, "Offset Action", "Offset action triggered!");
        });


	auto toolbar = addToolBar("Main Toolbar");
	toolbar->addAction(drawPolygonAction);
	toolbar->addAction(selectedAction);
	toolbar->addAction(offsetAction);
    createSamplePolygon();
    offsetPolygon(-30.0); // 向内偏移30个单位
}

MainWindow::~MainWindow()
{
}

void MainWindow::createSamplePolygon()
{
    // 创建一个示例多边形（矩形）
    Path64 subject;
    subject.push_back(Point64(100, 100));
    subject.push_back(Point64(400, 100));
    subject.push_back(Point64(400, 300));
    subject.push_back(Point64(100, 300));
    
    subjectPaths.push_back(subject);
}

void MainWindow::offsetPolygon(double delta)
{
    ClipperOffset offsetter;
    
    // 添加路径并进行偏移
    offsetter.AddPaths(subjectPaths, JoinType::Round, EndType::Polygon);
   // Paths64 solutionPaths;
    // 执行偏移操作
     offsetter.Execute(delta, solutionPaths);
    
    // 简化结果路径
    solutionPaths = SimplifyPaths(solutionPaths, 2.5);
}

void MainWindow::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
    
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    
    // 绘制原始多边形（蓝色）
    painter.setPen(QPen(Qt::blue, 2));
    painter.setBrush(QBrush(QColor(0, 0, 255, 100)));
    
    for (const auto& path : subjectPaths) {
        QPolygonF polygon;
        for (const auto& point : path) {
            polygon << QPointF(static_cast<qreal>(point.x), static_cast<qreal>(point.y));
        }
        painter.drawPolygon(polygon);
    }
    
    // 绘制偏移后的多边形（绿色）
    painter.setPen(QPen(Qt::green, 2));
    painter.setBrush(QBrush(QColor(0, 255, 0, 100)));
    
    for (const auto& path : solutionPaths) {
        QPolygonF polygon;
        for (const auto& point : path) {
            polygon << QPointF(static_cast<qreal>(point.x), static_cast<qreal>(point.y));
        }
        painter.drawPolygon(polygon);
    }

    if (
        //isDrawing && 
        points.size() > 1) {
        // 绘制已确定的线段
        painter.drawPolyline(points);
    }

    if (
       // isDrawing &&
       !points.isEmpty()) {
        // 绘制当前鼠标位置与最后一个点之间的连线
        painter.drawLine(points.last(), currentMovePoint);
    }
}

void MainWindow::drawPolygons()
{
}

void MainWindow::selectEdge()
{
}

void MainWindow::offsetEdge()
{
}
void MainWindow::mousePressEvent(QMouseEvent* event) {
    if (event->button() == Qt::LeftButton) {
        qDebug() << "Press - bLeftClick:" ;
        if (!isDrawing) {
            isDrawing = true;
            points.clear();
        }
        points.append(event->pos());
        update();
    }
}

void MainWindow::mouseMoveEvent(QMouseEvent* event) {
    if (isDrawing) {
        currentMovePoint = event->pos();
        update();
    }
}

void MainWindow::mouseDoubleClickEvent(QMouseEvent* event) {
    if (event->button() == Qt::LeftButton && isDrawing) {
        qDebug() << "DoubleClick - bLeftClick:" ;
        // 双击闭合多边形：将第一个点添加为最后一个点
        if (points.size() > 2) {
            points.append(points.first());
        }
        isDrawing = false;
        update();
        // 可以在这里发出信号，通知多边形绘制完毕
    }
}