#include "mainwindow.h"
#include <QPixmap>
#include <QThread>
#include <QKeyEvent>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent),
      videoLabel(new QLabel(this)),
      worker(new VideoWorker),
      workerThread(new QThread(this))
{
    setCentralWidget(videoLabel);
    worker->moveToThread(workerThread);
    connect(workerThread, &QThread::started,
            worker, &VideoWorker::start);
    connect(worker, &VideoWorker::finished,
            workerThread, &QThread::quit);
    connect(worker, &VideoWorker::finished,
            worker, &QObject::deleteLater);
    connect(workerThread, &QThread::finished,
            workerThread, &QObject::deleteLater);
    connect(worker, &VideoWorker::frameReady,
            this, &MainWindow::updateFrame);

    workerThread->start();
}

MainWindow::~MainWindow()
{
    if (workerThread && workerThread->isRunning()) {
        worker->stop();
        workerThread->quit();
        workerThread->wait();
    }
}

void MainWindow::keyPressEvent(QKeyEvent *event)
{
    if (event->key() == Qt::Key_S) {
        worker->captureScreenshot();
    } else if (event->key() == Qt::Key_Escape) {
        close();
    } else {
        QMainWindow::keyPressEvent(event);
    }
}

void MainWindow::updateFrame(const QImage &image)
{
    videoLabel->setPixmap(
        QPixmap::fromImage(image).scaled( videoLabel->size(),
            Qt::KeepAspectRatio,
            Qt::SmoothTransformation
        )
    );
}