#pragma once

#include "abstractgzipprocessor.h"

class GZipUncompressor : public AbstractGZipProcessor
{
    Q_OBJECT

public:
    GZipUncompressor(QIODevice *in, QIODevice* out, QObject *parent = nullptr);

protected:
    void doProcess() override;
};
