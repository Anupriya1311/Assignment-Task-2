#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QLabel>
#include <QKeyEvent>
#include <QImage>
#include <QThread>

#include "videoworker.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

protected:
    void keyPressEvent(QKeyEvent *event) override;

private slots:
    void updateFrame(const QImage &image);

private:
    QLabel *videoLabel = nullptr;
    VideoWorker *worker = nullptr;
    QThread *workerThread = nullptr;
};

#endif // MAINWINDOW_H