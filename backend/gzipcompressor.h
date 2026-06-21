#pragma once

#include "abstractgzipprocessor.h"

class GZipCompressor : public AbstractGZipProcessor
{
    Q_OBJECT

public:
    GZipCompressor(QIODevice *in, QIODevice *out, QObject *parent = nullptr);

protected:
    void doProcess() override;
};
