#include "videoworker.h"

#include <QDateTime>
#include <QThread>
#include <opencv2/opencv.hpp>

VideoWorker::VideoWorker(QObject *parent)
    : QObject(parent)
{
}

VideoWorker::~VideoWorker()
{
    stop();
}

void VideoWorker::start()
{
    cv::VideoCapture cap(0, cv::CAP_V4L2);
    if (!cap.isOpened()) {
        emit finished();
        return;
    }

    int frameWidth  = static_cast<int>(cap.get(cv::CAP_PROP_FRAME_WIDTH));
    int frameHeight = static_cast<int>(cap.get(cv::CAP_PROP_FRAME_HEIGHT));

    cv::VideoWriter writer(
        "output.avi",
        cv::VideoWriter::fourcc('M', 'J', 'P', 'G'),
        30,
        cv::Size(frameWidth, frameHeight)
    );

    if (!writer.isOpened()) {
        cap.release();
        emit finished();
        return;
    }

    m_running = true;

    while (m_running) {
        cv::Mat frame;
        cap >> frame;

        if (frame.empty())
            continue;

        writer.write(frame);

        cv::Mat rgbFrame;
        cv::cvtColor(frame, rgbFrame, cv::COLOR_BGR2RGB);

        QImage img(
            rgbFrame.data,
            rgbFrame.cols,
            rgbFrame.rows,
            static_cast<int>(rgbFrame.step),
            QImage::Format_RGB888
        );

        emit frameReady(img.copy());

        if (m_takeSnapshot) {
            QString fileName =
                "snapshot_" +
                QDateTime::currentDateTime().toString("yyyyMMdd_hhmmss") +
                ".png";

            cv::imwrite(fileName.toStdString(), frame);
            m_takeSnapshot = false;
        }

        QThread::msleep(30);
    }

    cap.release();
    writer.release();

    emit finished();
}

void VideoWorker::stop()
{
    m_running = false;
}

void VideoWorker::captureSnapshot()
{
    m_takeSnapshot = true;
}