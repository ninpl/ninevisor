#ifndef NUCLEOIMAGEN_H
#define NUCLEOIMAGEN_H

#include <QObject>
#include <QImageReader>
#include <QPixmap>
#include <QMovie>
#include <QFileInfo>
#include <QFutureWatcher>
#include <QTimer>
#include <QCache>
#include <QElapsedTimer>

#if QT_VERSION >= QT_VERSION_CHECK(5, 14, 0)
#  include <QColorSpace>
#else
typedef QString QColorSpace;
#endif

class NucleoImagen : public QObject
{
    Q_OBJECT

public:
    struct ArchivoCompatible
    {
        QString absoluteFilePath;
        QString fileName;

        // Only populated if needed for sorting
        qint64 lastModified;
        qint64 lastCreated;
        qint64 size;
        QString mimeType;
    };

    struct ErrorData
    {
        bool hasError = false;
        int errorNum = 0;
        QString errorString;
    };

    struct DetallesArchivo
    {
        QFileInfo fileInfo;
        QList<ArchivoCompatible> folderFileInfoList;
        int loadedIndexInFolder = -1;
        bool isLoadRequested = false;
        bool isPixmapLoaded = false;
        bool isMovieLoaded = false;
        QSize baseImageSize;
        QSize loadedPixmapSize;
        QElapsedTimer timeSinceLoaded;
        ErrorData errorData;

        void actualizarIndiceCargadoCarpeta();
    };

    struct DirInfo
    {
        QString dirPath;
        qsizetype fileCount;
        int sortMode;
        bool sortDescending;

        bool operator!=(const DirInfo &other) const
        {
            return dirPath != other.dirPath || fileCount != other.fileCount
                    || sortMode != other.sortMode || sortDescending != other.sortDescending;
        }
    };

    struct DatosLectura
    {
        QImage image;
        QString absoluteFilePath;
        qint64 fileSize;
        QSize imageSize;
        QColorSpace targetColorSpace;
        ErrorData errorData;
    };

    explicit NucleoImagen(QObject *parent = nullptr);

    void cargarArchivo(const QString &fileName, bool isReloading = false);
    DatosLectura leerArchivo(const QString &fileName, const QColorSpace &targetColorSpace);
    void cargarMapaBits(const DatosLectura &readData);
    void cerrarImagen();
    QList<ArchivoCompatible> obtenerArchivosCompatibles(const QString &dirPath) const;
    void actualizarInformacionCarpeta(QString dirPath = QString());
    void solicitarAlmacenamientoCache();
    void solicitarArchivoEnCache(const QString &filePath, const QColorSpace &targetColorSpace);
    void agregarAlCache(const DatosLectura &&readImageAndFileInfo);
    static QString obtenerClaveCacheMapaBits(const QString &absoluteFilePath,
                                             const qint64 &fileSize,
                                             const QColorSpace &targetColorSpace);
    QColorSpace obtenerEspacioColorDestino() const;
    QColorSpace detectarEspacioColorPantalla() const;
#if QT_VERSION >= QT_VERSION_CHECK(5, 14, 0) && QT_VERSION < QT_VERSION_CHECK(6, 7, 2)
    static bool quitarEtiquetasPequenasPerfilIcc(QByteArray &profile);
#endif

    void configuracionActualizada();

    void saltarAlFotogramaSiguiente();
    void establecerPausado(bool desiredState);
    void establecerVelocidad(int desiredSpeed);

    void girarImagen(int rotation);
    QImage ajustarGiroActual(const QImage &imageToRotate);
    QPixmap ajustarGiroActual(const QPixmap &pixmapToRotate);

    QPixmap escalarConCalidad(const int desiredWidth, const int desiredHeight);
    QPixmap escalarConCalidad(const QSizeF desiredSize);

    // returned const reference is read-only
    const QPixmap &obtenerMapaBitsCargado() const { return loadedPixmap; }
    const QMovie &obtenerAnimacionCargada() const { return loadedMovie; }
    const DetallesArchivo &obtenerDetallesArchivoActual() const { return currentFileDetails; }
    int obtenerGiroActual() const { return currentRotation; }

signals:
    void fotogramaAnimadoCambiado(QRect rect);

    void actualizarElementoImagenCargada();

    void archivoCambiado();

protected:
    void cargarMapaBitsVacio();
    DetallesArchivo obtenerDetallesArchivoVacio();

private:
    QPixmap loadedPixmap;
    QMovie loadedMovie;

    DetallesArchivo currentFileDetails;
    int currentRotation;

    QFutureWatcher<DatosLectura> loadFutureWatcher;

    int colorSpaceConversion;

    static QCache<QString, DatosLectura> imageCache;

    DirInfo lastDirInfo;
    unsigned randomSortSeed = 0;

    QStringList lastFilesPreloaded;
    QStringList preloadFilesInProgress;
    QString waitingOnPreloadFile;

    int largestDimension;

    bool waitingOnLoad;
};

#endif // NUCLEOIMAGEN_H
