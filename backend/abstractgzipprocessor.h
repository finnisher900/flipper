#pragma once

#include <QObject>

#include "failable.h"

class QIODevice;

class AbstractGZipProcessor : public QObject, public Failable
{
    Q_OBJECT

public:
    AbstractGZipProcessor(QIODevice *in, QIODevice *out, QObject *parent = nullptr);
    virtual ~AbstractGZipProcessor();

    double progress() const;

signals:
    void finished();
    void progressChanged();

protected:
    void setProgress(double progress);
    void closeFiles();

    virtual void doProcess() = 0;

    QIODevice *m_in;
    QIODevice *m_out;

private:
    double m_progress;
};
