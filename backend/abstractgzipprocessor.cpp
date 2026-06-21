#include "abstractgzipprocessor.h"

#include <QtConcurrent/QtConcurrentRun>
#include <QLoggingCategory>
#include <QFutureWatcher>
#include <QIODevice>

Q_DECLARE_LOGGING_CATEGORY(LOG_UNZIP)

AbstractGZipProcessor::AbstractGZipProcessor(QIODevice *in, QIODevice *out, QObject *parent):
    QObject(parent),
    m_in(in),
    m_out(out),
    m_progress(0)
{
    if(!m_in->open(QIODevice::ReadOnly)) {
        setError(BackendError::DiskError, m_in->errorString());
        return;

    } else if(!m_out->open(QIODevice::WriteOnly)) {
        setError(BackendError::DiskError, m_out->errorString());
        return;
    }

    auto *watcher = new QFutureWatcher<void>(this);

    connect(watcher, &QFutureWatcherBase::finished, this, [=]() {
        qCDebug(LOG_UNZIP).noquote() << "Processing finished:" << errorString();
        watcher->deleteLater();
        emit finished();
    });
#if QT_VERSION < 0x060000
    watcher->setFuture(QtConcurrent::run(this, &AbstractGZipProcessor::doProcess));
#else
    watcher->setFuture(QtConcurrent::run(&AbstractGZipProcessor::doProcess, this));
#endif
}

AbstractGZipProcessor::~AbstractGZipProcessor()
{}

double AbstractGZipProcessor::progress() const
{
    return m_progress;
}

void AbstractGZipProcessor::setProgress(double progress)
{
    if(qFuzzyCompare(m_progress, progress)) {
        return;
    }

    m_progress = progress;
    emit progressChanged();
}

void AbstractGZipProcessor::closeFiles()
{
    m_in->close();
    m_out->close();
}
