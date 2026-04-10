#ifndef VIDEOWORKER_H
#define VIDEOWORKER_H

#include <QObject>
#include <QImage>

class VideoWorker : public QObject
{
    Q_OBJECT

public:
    explicit VideoWorker(QObject *parent = nullptr);
    ~VideoWorker() override;

public slots:
    void start();
    void stop();
    void captureSnapshot();

signals:
    void frameReady(const QImage &image);
    void finished();

private:
    bool m_running = false;
    bool m_takeSnapshot = false;
};

#endif // VIDEOWORKER_H