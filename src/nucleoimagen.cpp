#include "nucleoimagen.h"
#include "aplicacion.h"
#include "funcioneswindows.h"
#include "funcionescocoa.h"
#include "funcioneslinuxx11.h"
#include <cstring>
#include <random>
#include <QMessageBox>
#include <QDir>
#include <QUrl>
#include <QSettings>
#include <QCollator>
#include <QtConcurrent/QtConcurrentRun>
#include <QIcon>
#include <QGuiApplication>
#include <QScreen>

QCache<QString, NucleoImagen::DatosLectura> NucleoImagen::imageCache;

NucleoImagen::NucleoImagen(QObject *parent) : QObject(parent)
{
// Set allocation limit to 8 GiB on Qt6
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    QImageReader::setAllocationLimit(8192);
#endif

    currentRotation = 0;

    connect(&loadedMovie, &QMovie::updated, this, &NucleoImagen::fotogramaAnimadoCambiado);

    connect(&loadFutureWatcher, &QFutureWatcher<DatosLectura>::finished, this,
            [this]() { cargarMapaBits(loadFutureWatcher.result()); });

    largestDimension = 0;
    const auto screenList = QGuiApplication::screens();
    for (auto const &screen : screenList) {
        int largerDimension;
        if (screen->size().height() > screen->size().width()) {
            largerDimension = screen->size().height();
        } else {
            largerDimension = screen->size().width();
        }

        if (largerDimension > largestDimension) {
            largestDimension = largerDimension;
        }
    }

    waitingOnLoad = false;

    // Connect to settings signal
    connect(&aplicacionActual->obtenerGestorConfiguracion(),
            &GestorConfiguracion::configuracionActualizada, this,
            &NucleoImagen::configuracionActualizada);
    configuracionActualizada();
}

void NucleoImagen::cargarArchivo(const QString &fileName, bool isReloading)
{
    if (waitingOnLoad) {
        return;
    }

    QString sanitaryFileName = fileName;

    // sanitize file name if necessary
    QUrl sanitaryUrl = QUrl(fileName);
    if (sanitaryUrl.isLocalFile())
        sanitaryFileName = sanitaryUrl.toLocalFile();

    QFileInfo fileInfo(sanitaryFileName);
    sanitaryFileName = fileInfo.absoluteFilePath();

    if (fileInfo.isDir()) {
        actualizarInformacionCarpeta(sanitaryFileName);
        if (currentFileDetails.folderFileInfoList.isEmpty())
            cerrarImagen();
        else
            cargarArchivo(currentFileDetails.folderFileInfoList.at(0).absoluteFilePath);
        return;
    }

    // Pause playing movie because it feels better that way
    establecerPausado(true);

    currentFileDetails.isLoadRequested = true;
    waitingOnLoad = true;

    QColorSpace targetColorSpace = obtenerEspacioColorDestino();
    QString cacheKey =
            obtenerClaveCacheMapaBits(sanitaryFileName, fileInfo.size(), targetColorSpace);

    // comprobar if cached already before loading the long way
    auto *cachedData = isReloading ? nullptr : NucleoImagen::imageCache.take(cacheKey);
    if (cachedData != nullptr) {
        DatosLectura readData = *cachedData;
        delete cachedData;
        cargarMapaBits(readData);
    }
    // or see if the preloader is already working on it
    else if (preloadFilesInProgress.contains(sanitaryFileName)) {
        waitingOnPreloadFile = sanitaryFileName;
    } else {
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
        loadFutureWatcher.setFuture(QtConcurrent::run(this, &NucleoImagen::leerArchivo,
                                                      sanitaryFileName, targetColorSpace));
#else
        loadFutureWatcher.setFuture(QtConcurrent::run(&NucleoImagen::leerArchivo, this,
                                                      sanitaryFileName, targetColorSpace));
#endif
    }
}

NucleoImagen::DatosLectura NucleoImagen::leerArchivo(const QString &fileName,
                                                     const QColorSpace &targetColorSpace)
{
    QImageReader imageReader;
    imageReader.setAutoTransform(true);

    imageReader.setFileName(fileName);

    QImage readImage;
    if (imageReader.format() == "svg" || imageReader.format() == "svgz") {
        // Render vectors into a high resolution
        QIcon icon;
        icon.addFile(fileName);
        readImage = icon.pixmap(largestDimension).toImage();
        // If this fails, try reading the normal way so that a proper error message is given
        if (readImage.isNull())
            readImage = imageReader.read();
    } else {
        readImage = imageReader.read();
    }

#if QT_VERSION >= QT_VERSION_CHECK(5, 14, 0)
    readImage.convertTo(QImage::Format::Format_ARGB32_Premultiplied);
#else
    readImage = readImage.convertToFormat(QImage::Format::Format_ARGB32_Premultiplied);
#endif
    // Handle color space information

#if QT_VERSION >= QT_VERSION_CHECK(5, 14, 0) && QT_VERSION < QT_VERSION_CHECK(6, 7, 2)
    // Work around Qt ICC profile parsing bug
    if (!readImage.colorSpace().isValid() && !readImage.colorSpace().iccProfile().isEmpty()) {
        QByteArray profileData = readImage.colorSpace().iccProfile();
        if (quitarEtiquetasPequenasPerfilIcc(profileData))
            readImage.setColorSpace(QColorSpace::fromIccProfile(profileData));
    }
#endif

#if QT_VERSION >= QT_VERSION_CHECK(5, 14, 0)
    // Assume image is sRGB if it doesn't specify
    if (!readImage.colorSpace().isValid())
        readImage.setColorSpace(QColorSpace::SRgb);

    // Convert image color space if we have a target that's different
    if (targetColorSpace.isValid() && readImage.colorSpace() != targetColorSpace)
        readImage.convertToColorSpace(targetColorSpace);
#endif

    QFileInfo fileInfo(fileName);

    DatosLectura readData = { readImage,        fileInfo.absoluteFilePath(),
                              fileInfo.size(),  imageReader.size(),
                              targetColorSpace, { } };

    if (readImage.isNull()) {
        readData.errorData = { true, imageReader.error(), imageReader.errorString() };
    }

    return readData;
}

void NucleoImagen::cargarMapaBits(const DatosLectura &readData)
{
    if (readData.errorData.hasError) {
        currentFileDetails = obtenerDetallesArchivoVacio();
        currentFileDetails.errorData = readData.errorData;
    } else {
        currentFileDetails.errorData = { };
    }

    // Do this first so we can keep folder info even when loading errored files
    currentFileDetails.fileInfo = QFileInfo(readData.absoluteFilePath);
    currentFileDetails.actualizarIndiceCargadoCarpeta();
    if (currentFileDetails.loadedIndexInFolder == -1)
        actualizarInformacionCarpeta();

    // Reset mechanism to avoid stalling while loading
    waitingOnLoad = false;

    if (currentFileDetails.errorData.hasError) {
        cargarMapaBitsVacio();
        return;
    }

    loadedPixmap = QPixmap::fromImage(ajustarGiroActual(readData.image));

    // Set file details
    currentFileDetails.isPixmapLoaded = true;
    currentFileDetails.baseImageSize = readData.imageSize;
    currentFileDetails.loadedPixmapSize = loadedPixmap.size();
    if (currentFileDetails.baseImageSize == QSize(-1, -1)) {
        qInfo() << "QImageReader::size gave an invalid size for "
                        + currentFileDetails.fileInfo.fileName()
                        + ", using size from loaded pixmap";
        currentFileDetails.baseImageSize = currentFileDetails.loadedPixmapSize;
    }

    agregarAlCache(std::move(readData));

    // Animation detection
    loadedMovie.setFormat("");
    loadedMovie.stop();
    loadedMovie.setFileName(currentFileDetails.fileInfo.absoluteFilePath());

    // APNG workaround
    if (loadedMovie.format() == "png") {
        loadedMovie.setFormat("apng");
        loadedMovie.setFileName(currentFileDetails.fileInfo.absoluteFilePath());
    }

    if (loadedMovie.isValid() && loadedMovie.frameCount() != 1)
        loadedMovie.start();

    currentFileDetails.isMovieLoaded = loadedMovie.state() == QMovie::Running;

    if (!currentFileDetails.isMovieLoaded)
        if (auto device = loadedMovie.device())
            device->close();

    currentFileDetails.timeSinceLoaded.start();

    emit archivoCambiado();

    solicitarAlmacenamientoCache();
}

void NucleoImagen::cerrarImagen()
{
    currentFileDetails = obtenerDetallesArchivoVacio();
    cargarMapaBitsVacio();
}

void NucleoImagen::cargarMapaBitsVacio()
{
    loadedPixmap = QPixmap();
    loadedMovie.stop();
    loadedMovie.setFileName("");

    emit archivoCambiado();
}

NucleoImagen::DetallesArchivo NucleoImagen::obtenerDetallesArchivoVacio()
{
    return { QFileInfo(),
             currentFileDetails.folderFileInfoList,
             currentFileDetails.loadedIndexInFolder,
             false,
             false,
             false,
             QSize(),
             QSize(),
             QElapsedTimer(),
             { } };
}

// All file logic, sorting, etc should be moved to a different class or file
QList<NucleoImagen::ArchivoCompatible>
NucleoImagen::obtenerArchivosCompatibles(const QString &dirPath) const
{
    int sortMode = obtenerConfiguracionEntera(SortMode);
    QList<ArchivoCompatible> fileList;

    QMimeDatabase mimeDb;
    const auto &extensions = aplicacionActual->obtenerListaExtensionesArchivo();
    const auto &mimeTypes = aplicacionActual->obtenerListaNombresTipoMIME();

    QMimeDatabase::MatchMode mimeMatchMode = obtenerConfiguracionBooleana(AllowMimeContentDetection)
            ? QMimeDatabase::MatchDefault
            : QMimeDatabase::MatchExtension;

    // skip hidden files if user wants to
    QDir::Filters filters = QDir::Files;

    auto &settingsManager = aplicacionActual->obtenerGestorConfiguracion();
    if (!settingsManager.obtenerBooleano("skiphidden"))
        filters |= QDir::Hidden;

    const QFileInfoList currentFolder = QDir(dirPath).entryInfoList(filters, QDir::Unsorted);
    for (const QFileInfo &fileInfo : currentFolder) {
        bool matched = false;
        const QString absoluteFilePath = fileInfo.absoluteFilePath();
        const QString fileName = fileInfo.fileName();
        for (const QString &extension : extensions) {
            if (fileName.endsWith(extension, Qt::CaseInsensitive)) {
                matched = true;
                break;
            }
        }
        QString mimeType;
        if (!matched || sortMode == 4) {
            mimeType = mimeDb.mimeTypeForFile(absoluteFilePath, mimeMatchMode).name();
            matched |= mimeTypes.contains(mimeType);
        }

        // ignore macOS ._ metadata files
        if (fileName.startsWith("._")) {
            matched = false;
        }

        if (matched) {
            fileList.append({ absoluteFilePath, fileName,
                              sortMode == 1 ? fileInfo.lastModified().toMSecsSinceEpoch() : 0,
#if QT_VERSION >= QT_VERSION_CHECK(5, 12, 0)
                              sortMode == 2 ? fileInfo.birthTime().toMSecsSinceEpoch() : 0,
#else
                              sortMode == 2 ? fileInfo.created().toMSecsSinceEpoch() : 0,
#endif
                              sortMode == 3 ? fileInfo.size() : 0,
                              sortMode == 4 ? mimeType : QString() });
        }
    }

    return fileList;
}

void NucleoImagen::actualizarInformacionCarpeta(QString dirPath)
{
    if (dirPath.isEmpty()) {
        dirPath = currentFileDetails.fileInfo.path();

        // No directory specified and a file is not already loaded from which we can infer one
        if (dirPath.isEmpty())
            return;
    }

    currentFileDetails.folderFileInfoList = obtenerArchivosCompatibles(dirPath);

    DirInfo dirInfo = { dirPath, currentFileDetails.folderFileInfoList.count(),
                        obtenerConfiguracionEntera(SortMode),
                        obtenerConfiguracionBooleana(SortDescending) };
    // If the current folder changed since the last image, assign a new seed for random sorting
    if (lastDirInfo != dirInfo)
        randomSortSeed = std::chrono::system_clock::now().time_since_epoch().count();
    lastDirInfo = dirInfo;

    const auto sortFn = [&]() {
        // Sorting
        switch (dirInfo.sortMode) {
        case 0: {
            // Natural sorting
            QCollator collator;
            collator.setNumericMode(true);
            std::sort(currentFileDetails.folderFileInfoList.begin(),
                      currentFileDetails.folderFileInfoList.end(),
                      [&](const ArchivoCompatible &file1, const ArchivoCompatible &file2) {
                          if (dirInfo.sortDescending)
                              return collator.compare(file1.fileName, file2.fileName) > 0;
                          else
                              return collator.compare(file1.fileName, file2.fileName) < 0;
                      });
            break;
        }
        case 1:
            // Date modified
            std::sort(currentFileDetails.folderFileInfoList.begin(),
                      currentFileDetails.folderFileInfoList.end(),
                      [&](const ArchivoCompatible &file1, const ArchivoCompatible &file2) {
                          if (dirInfo.sortDescending)
                              return file1.lastModified < file2.lastModified;
                          else
                              return file1.lastModified > file2.lastModified;
                      });
            break;
        case 2:
            // Date created
            std::sort(currentFileDetails.folderFileInfoList.begin(),
                      currentFileDetails.folderFileInfoList.end(),
                      [&](const ArchivoCompatible &file1, const ArchivoCompatible &file2) {
                          if (dirInfo.sortDescending)
                              return file1.lastCreated < file2.lastCreated;
                          else
                              return file1.lastCreated > file2.lastCreated;
                      });
            break;
        case 3:
            // Size
            std::sort(currentFileDetails.folderFileInfoList.begin(),
                      currentFileDetails.folderFileInfoList.end(),
                      [&](const ArchivoCompatible &file1, const ArchivoCompatible &file2) {
                          if (dirInfo.sortDescending)
                              return file1.size < file2.size;
                          else
                              return file1.size > file2.size;
                      });
            break;
        case 4: {
            // Type
            QCollator collator;
            std::sort(currentFileDetails.folderFileInfoList.begin(),
                      currentFileDetails.folderFileInfoList.end(),
                      [&](const ArchivoCompatible &file1, const ArchivoCompatible &file2) {
                          if (dirInfo.sortDescending)
                              return collator.compare(file1.mimeType, file2.mimeType) > 0;
                          else
                              return collator.compare(file1.mimeType, file2.mimeType) < 0;
                      });
            break;
        }
        case 5:
            // Random
            std::shuffle(currentFileDetails.folderFileInfoList.begin(),
                         currentFileDetails.folderFileInfoList.end(),
                         std::default_random_engine(randomSortSeed));
            break;
        default:
            Q_ASSERT(false);
            break;
        }
    };

    sortFn();

    // Set current file index variable
    currentFileDetails.actualizarIndiceCargadoCarpeta();
}

void NucleoImagen::solicitarAlmacenamientoCache()
{
    int preloadingMode = obtenerConfiguracionEntera(PreloadingMode);
    if (preloadingMode == 0) {
        NucleoImagen::imageCache.clear();
        return;
    }

    QColorSpace targetColorSpace = obtenerEspacioColorDestino();

    int preloadingDistance = 1;

    if (preloadingMode > 1)
        preloadingDistance = 4;

    QStringList filesToPreload;
    for (int i = currentFileDetails.loadedIndexInFolder - preloadingDistance;
         i <= currentFileDetails.loadedIndexInFolder + preloadingDistance; i++) {
        int index = i;

        // Don't try to cache the currently loaded image
        if (index == currentFileDetails.loadedIndexInFolder)
            continue;

        // keep within index range
        if (obtenerConfiguracionBooleana(LoopFoldersEnabled)) {
            if (index > currentFileDetails.folderFileInfoList.length() - 1)
                index = index - (currentFileDetails.folderFileInfoList.length());
            else if (index < 0)
                index = index + (currentFileDetails.folderFileInfoList.length());
        }

        // if still out of range after looping, just cancel the cache for this index
        if (index > currentFileDetails.folderFileInfoList.length() - 1 || index < 0
            || currentFileDetails.folderFileInfoList.isEmpty())
            continue;

        QString filePath = currentFileDetails.folderFileInfoList[index].absoluteFilePath;
        filesToPreload.append(filePath);

        solicitarArchivoEnCache(filePath, targetColorSpace);
    }
    lastFilesPreloaded = filesToPreload;
}

void NucleoImagen::solicitarArchivoEnCache(const QString &filePath,
                                           const QColorSpace &targetColorSpace)
{
    QFile imgFile(filePath);
    QString cacheKey = obtenerClaveCacheMapaBits(filePath, imgFile.size(), targetColorSpace);

    // comprobar if image is already loaded or requested
    if (NucleoImagen::imageCache.contains(cacheKey) || lastFilesPreloaded.contains(filePath))
        return;

    if (imgFile.size() / 1024 > NucleoImagen::imageCache.maxCost() / 2)
        return;

    preloadFilesInProgress.append(filePath);

    auto *cacheFutureWatcher = new QFutureWatcher<DatosLectura>();
    connect(cacheFutureWatcher, &QFutureWatcher<DatosLectura>::finished, this,
            [cacheFutureWatcher, this]() {
                const DatosLectura readData = cacheFutureWatcher->result();
                if (waitingOnPreloadFile == readData.absoluteFilePath) {
                    cargarMapaBits(readData);
                    waitingOnPreloadFile = QString();
                } else {
                    agregarAlCache(std::move(readData));
                }
                preloadFilesInProgress.removeAll(readData.absoluteFilePath);
                cacheFutureWatcher->deleteLater();
            });

#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    cacheFutureWatcher->setFuture(
            QtConcurrent::run(this, &NucleoImagen::leerArchivo, filePath, targetColorSpace));
#else
    cacheFutureWatcher->setFuture(
            QtConcurrent::run(&NucleoImagen::leerArchivo, this, filePath, targetColorSpace));
#endif
}

void NucleoImagen::agregarAlCache(const DatosLectura &&readData)
{
    if (readData.image.isNull())
        return;

    QString cacheKey = obtenerClaveCacheMapaBits(readData.absoluteFilePath, readData.fileSize,
                                                 readData.targetColorSpace);
    qint64 pixmapMemoryBytes = static_cast<qint64>(readData.image.width()) * readData.image.height()
            * readData.image.depth() / 8;

    qint64 pixmapMemoryKiB = qMax(pixmapMemoryBytes / 1024, 1LL);
    NucleoImagen::imageCache.insert(cacheKey, new DatosLectura(std::move(readData)),
                                    pixmapMemoryKiB);
}

QString NucleoImagen::obtenerClaveCacheMapaBits(const QString &absoluteFilePath,
                                                const qint64 &fileSize,
                                                const QColorSpace &targetColorSpace)
{
#if QT_VERSION >= QT_VERSION_CHECK(5, 14, 0)
    QString targetColorSpaceHash =
            QCryptographicHash::hash(targetColorSpace.iccProfile(), QCryptographicHash::Md5)
                    .toHex();
#else
    QString targetColorSpaceHash = "";
#endif
    return absoluteFilePath + "\n" + QString::number(fileSize) + "\n" + targetColorSpaceHash;
}

QColorSpace NucleoImagen::obtenerEspacioColorDestino() const
{
#if QT_VERSION >= QT_VERSION_CHECK(5, 14, 0)
    return colorSpaceConversion == 1    ? detectarEspacioColorPantalla()
            : colorSpaceConversion == 2 ? QColorSpace::SRgb
            : colorSpaceConversion == 3 ? QColorSpace::DisplayP3
                                        : QColorSpace();
#else
    return { };
#endif
}

QColorSpace NucleoImagen::detectarEspacioColorPantalla() const
{
#if QT_VERSION >= QT_VERSION_CHECK(5, 14, 0)
    QWindow *window = static_cast<QWidget *>(parent())->window()->windowHandle();

    QByteArray profileData;
#  ifdef WIN32_LOADED
    profileData = FuncionesWindows::obtenerPerfilIccVentana(window);
#  endif
#  ifdef COCOA_LOADED
    profileData = FuncionesCocoa::obtenerPerfilIccVentana(window);
#  endif
#  ifdef X11_LOADED
    profileData = FuncionesLinuxX11::obtenerPerfilIccVentana(window);
#  endif

    if (!profileData.isEmpty()) {
        QColorSpace colorSpace = QColorSpace::fromIccProfile(profileData);
#  if QT_VERSION < QT_VERSION_CHECK(6, 7, 2)
        if (!colorSpace.isValid() && quitarEtiquetasPequenasPerfilIcc(profileData))
            colorSpace = QColorSpace::fromIccProfile(profileData);
#  endif
        return colorSpace;
    }
#endif

    return { };
}

#if QT_VERSION >= QT_VERSION_CHECK(5, 14, 0) && QT_VERSION < QT_VERSION_CHECK(6, 7, 2)
// Workaround for QTBUG-125241
bool NucleoImagen::quitarEtiquetasPequenasPerfilIcc(QByteArray &profile)
{
    const int offsetTagCount = 128;
    const qsizetype length = profile.length();
    qsizetype offset = offsetTagCount;
    char *data = profile.data();
    bool foundTinyData = false;
    // read tag count
    if (length - offset < 4)
        return false;
    quint32 tagCount = qFromBigEndian<quint32>(data + offset);
    offset += 4;
    // so we don't have to worry about overflows
    if (tagCount > 99999)
        return false;
    // loop through tags
    if (length - offset < qsizetype(tagCount * 12))
        return false;
    while (tagCount) {
        tagCount -= 1;
        const quint32 dataSize = qFromBigEndian<quint32>(data + offset + 8);
        if (dataSize >= 12) {
            // this tag is fine
            offset += 12;
            continue;
        }
        // qt will fail on this tag, remove it
        foundTinyData = true;
        if (tagCount) {
            // shift subsequent tags back
            std::memmove(data + offset, data + offset + 12, tagCount * 12);
        }
        // zero fill gap at end
        std::memset(data + offset + (tagCount * 12), 0, 12);
        // decrement tag count
        qToBigEndian(qFromBigEndian<quint32>(data + offsetTagCount) - 1, data + offsetTagCount);
    }
    return foundTinyData;
}
#endif

void NucleoImagen::saltarAlFotogramaSiguiente()
{
    if (currentFileDetails.isMovieLoaded)
        loadedMovie.jumpToNextFrame();
}

void NucleoImagen::establecerPausado(bool desiredState)
{
    if (currentFileDetails.isMovieLoaded)
        loadedMovie.setPaused(desiredState);
}

void NucleoImagen::establecerVelocidad(int desiredSpeed)
{
    if (desiredSpeed < 0)
        desiredSpeed = 0;

    if (desiredSpeed > 1000)
        desiredSpeed = 1000;

    if (currentFileDetails.isMovieLoaded)
        loadedMovie.setSpeed(desiredSpeed);
}

void NucleoImagen::girarImagen(int rotation)
{
    currentRotation += rotation;

    // normalize between 360 and 0
    currentRotation = (currentRotation % 360 + 360) % 360;
    QTransform transform;

    QImage transformedImage;
    if (currentFileDetails.isMovieLoaded) {
        transform.rotate(currentRotation);
        transformedImage = loadedMovie.currentImage().transformed(transform);
    } else {
        transform.rotate(rotation);
        transformedImage = loadedPixmap.toImage().transformed(transform);
    }

    loadedPixmap.convertFromImage(transformedImage);

    currentFileDetails.loadedPixmapSize = QSize(loadedPixmap.width(), loadedPixmap.height());
    emit actualizarElementoImagenCargada();
}

QImage NucleoImagen::ajustarGiroActual(const QImage &imageToRotate)
{
    if (!currentRotation)
        return imageToRotate;

    QTransform transform;
    transform.rotate(currentRotation);
    return imageToRotate.transformed(transform);
}

// TODO: Remove this function---extremely inefficient
QPixmap NucleoImagen::ajustarGiroActual(const QPixmap &pixmapToRotate)
{
    if (!currentRotation)
        return pixmapToRotate;

    return QPixmap::fromImage(ajustarGiroActual(pixmapToRotate.toImage()));
}

QPixmap NucleoImagen::escalarConCalidad(const int desiredWidth, const int desiredHeight)
{
    return escalarConCalidad(QSizeF(desiredWidth, desiredHeight));
}

QPixmap NucleoImagen::escalarConCalidad(const QSizeF desiredSize)
{
    if (!currentFileDetails.isPixmapLoaded)
        return QPixmap();

    QSize size = QSize(loadedPixmap.width(), loadedPixmap.height());
    size.scale(desiredSize.toSize(), Qt::KeepAspectRatio);

    // Get the current frame of the animation if this is an animation
    QPixmap relevantPixmap;
    if (!currentFileDetails.isMovieLoaded) {
        relevantPixmap = loadedPixmap;
    } else {
        relevantPixmap = loadedMovie.currentPixmap();
        relevantPixmap = ajustarGiroActual(relevantPixmap);
    }

    // If we are really close to the original size, just return the original
    if (abs(desiredSize.width() - relevantPixmap.width()) < 1
        && abs(desiredSize.height() - relevantPixmap.height()) < 1) {
        return relevantPixmap;
    }

    return relevantPixmap.scaled(size, Qt::KeepAspectRatio, Qt::SmoothTransformation);
    ;
}

void NucleoImagen::configuracionActualizada()
{
    auto &settingsManager = aplicacionActual->obtenerGestorConfiguracion();

    // preloading mode
    // Cost is in KiB
    switch (obtenerConfiguracionEntera(PreloadingMode)) {
    case 0: {
        NucleoImagen::imageCache.setMaxCost(0);
        break;
    }
    case 1: {
        NucleoImagen::imageCache.setMaxCost(256000);
        break;
    }
    case 2: {
        NucleoImagen::imageCache.setMaxCost(2048000);
        break;
    }
    default:
        Q_ASSERT(false);
    }

    // update folder info to reflect new settings (e.g. sort order)
    actualizarInformacionCarpeta();

    bool changedImagePreprocessing = false;

    // colorspaceconversion
    if (colorSpaceConversion != obtenerConfiguracionEntera(ColorSpaceConversion)) {
        colorSpaceConversion = obtenerConfiguracionEntera(ColorSpaceConversion);
        changedImagePreprocessing = true;
    }

    if (changedImagePreprocessing && currentFileDetails.isPixmapLoaded)
        cargarArchivo(currentFileDetails.fileInfo.absoluteFilePath());
}

void NucleoImagen::DetallesArchivo::actualizarIndiceCargadoCarpeta()
{
    const QString targetPath = fileInfo.absoluteFilePath().normalized(QString::NormalizationForm_D);
    for (int i = 0; i < folderFileInfoList.length(); i++) {
        // Compare absoluteFilePath first because it's way faster, but double-comprobar with
        // QFileInfo::operator== because it respects file system case sensitivity rules
        QString candidatePath =
                folderFileInfoList[i].absoluteFilePath.normalized(QString::NormalizationForm_D);
        if (candidatePath.compare(targetPath, Qt::CaseInsensitive) == 0
            && QFileInfo(folderFileInfoList[i].absoluteFilePath) == fileInfo) {
            loadedIndexInFolder = i;
            return;
        }
    }
    loadedIndexInFolder = -1;
}
