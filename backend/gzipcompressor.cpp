#include "gzipcompressor.h"

#include <QLoggingCategory>
#include <QIODevice>
#include <QDebug>

#include <zlib.h>

Q_DECLARE_LOGGING_CATEGORY(LOG_UNZIP)

#define CHUNK_SIZE 1024

GZipCompressor::GZipCompressor(QIODevice *in, QIODevice *out, QObject *parent):
    AbstractGZipProcessor(in, out, parent)
{}

void GZipCompressor::doProcess()
{
    const auto totalSize = m_in->bytesAvailable();

    if(!totalSize) {
        setError(BackendError::DataError, QStringLiteral("The input file is empty"));
        return;
    }

    qCDebug(LOG_UNZIP) << "Compressing file with size of" << totalSize << "bytes...";

    z_stream stream;
    stream.zalloc = Z_NULL;
    stream.zfree = Z_NULL;
    stream.opaque = Z_NULL;

    const auto err = deflateInit2(&stream, Z_DEFAULT_COMPRESSION, Z_DEFLATED, 15 | 16, 8, Z_DEFAULT_STRATEGY);
    if(err != Z_OK) {
        setError(BackendError::UnknownError, QStringLiteral("Failed to initialise deflate method"));
        return;
    }

    char inbuf[CHUNK_SIZE];
    char outbuf[CHUNK_SIZE];
    int flushMode;

    do {
        const auto n = m_in->read(inbuf, CHUNK_SIZE);
        stream.avail_in = n;
        stream.next_in = (Bytef*)inbuf;
        flushMode = m_in->bytesAvailable() ? Z_NO_FLUSH : Z_FINISH;

        do {
            stream.avail_out = CHUNK_SIZE;
            stream.next_out = (Bytef*)outbuf;

            const auto err = deflate(&stream, flushMode);

            if(err == Z_STREAM_ERROR) {
                deflateEnd(&stream);
                setError(BackendError::DataError, QStringLiteral("Error during compression"));
                return;
            }

            m_out->write(outbuf, CHUNK_SIZE - stream.avail_out);

        } while(!stream.avail_out);

    } while(flushMode != Z_FINISH);

    deflateEnd(&stream);
    closeFiles();
}
