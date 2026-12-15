#include "vistagrafica.h"
#include "aplicacion.h"
#include "dialogoinformacion.h"
#include "funcionescocoa.h"
#include "gestorconfiguracion.h"
#include <QRandomGenerator>
#include <QWheelEvent>
#include <QGraphicsPixmapItem>
#include <QGraphicsScene>
#include <QSettings>
#include <QMessageBox>
#include <QMovie>
#include <QtMath>
#include <QGestureEvent>
#include <QScrollBar>

VistaGrafica::VistaGrafica(QWidget *parent) : QGraphicsView(parent)
{
    // GraphicsView setup
    setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setDragMode(QGraphicsView::ScrollHandDrag);
    setFrameShape(QFrame::NoFrame);
    setTransformationAnchor(QGraphicsView::NoAnchor);
    viewport()->setAutoFillBackground(false);

    // part of a pathetic attempt at gesture support
    grabGesture(Qt::PinchGesture);

    // Scene setup
    auto *scene = new QGraphicsScene(-1000000.0, -1000000.0, 2000000.0, 2000000.0, this);
    setScene(scene);

    // Initialize other variables
    currentScale = 1.0;
    scaledSize = QSize();
    isOriginalSize = false;
    lastZoomEventPos = QPoint(-1, -1);
    lastZoomRoundingError = QPointF();
    lastScrollRoundingError = QPointF();
    mousePressButton = Qt::MouseButton::NoButton;
    mousePressModifiers = Qt::KeyboardModifier::NoModifier;
    mousePressPosition = QPoint();

    zoomBasisScaleFactor = 1.0;

    connect(&imageCore, &NucleoImagen::fotogramaAnimadoCambiado, this,
            &VistaGrafica::fotogramaAnimadoCambiado);
    connect(&imageCore, &NucleoImagen::archivoCambiado, this, &VistaGrafica::despuesDeCargar);
    connect(&imageCore, &NucleoImagen::actualizarElementoImagenCargada, this,
            &VistaGrafica::actualizarElementoImagenCargada);

    // Should replace the other timer eventually
    expensiveScaleTimerNew = new QTimer(this);
    expensiveScaleTimerNew->setSingleShot(true);
    expensiveScaleTimerNew->setInterval(50);
    connect(expensiveScaleTimerNew, &QTimer::timeout, this, [this] { escalarConCalidad(); });

    loadedPixmapItem = new QGraphicsPixmapItem();
    scene->addItem(loadedPixmapItem);

    // Connect to settings signal
    connect(&aplicacionActual->obtenerGestorConfiguracion(), &GestorConfiguracion::configuracionActualizada, this,
            &VistaGrafica::configuracionActualizada);
    configuracionActualizada();
}

// Events

void VistaGrafica::resizeEvent(QResizeEvent *event)
{
    QGraphicsView::resizeEvent(event);
    if (!isOriginalSize)
        restablecerEscala();
    else
        centerOn(loadedPixmapItem);
}

void VistaGrafica::dropEvent(QDropEvent *event)
{
    QGraphicsView::dropEvent(event);
    cargarDatosMIME(event->mimeData());
}

void VistaGrafica::dragEnterEvent(QDragEnterEvent *event)
{
    QGraphicsView::dragEnterEvent(event);
    if (event->mimeData()->hasUrls()) {
        event->acceptProposedAction();
    }
}

void VistaGrafica::dragMoveEvent(QDragMoveEvent *event)
{
    QGraphicsView::dragMoveEvent(event);
    event->acceptProposedAction();
}

void VistaGrafica::dragLeaveEvent(QDragLeaveEvent *event)
{
    QGraphicsView::dragLeaveEvent(event);
    event->accept();
}

#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
void VistaGrafica::enterEvent(QEvent *event)
#else
void VistaGrafica::enterEvent(QEnterEvent *event)
#endif
{
    QGraphicsView::enterEvent(event);
    viewport()->setCursor(Qt::ArrowCursor);
}

void VistaGrafica::mousePressEvent(QMouseEvent *event)
{
    const auto iniciarMovimientoVentana = [this, event]() {
#ifdef COCOA_LOADED
        return FuncionesCocoa::iniciarMovimientoSistema(window());
#else
#if QT_VERSION >= QT_VERSION_CHECK(5, 15, 0)
        return window()->windowHandle()->startSystemMove();
#else
        Q_UNUSED(event)
        return false;
#endif
#endif
    };

    const auto iniciarMovimientoVentanaAlternativo = [this, event]() {
        mousePressButton = event->button();
        mousePressModifiers = event->modifiers();
        mousePressPosition = event->pos();
    };

    // Check for Ctrl/Cmd drag
    if (event->button() == Qt::LeftButton &&
        event->modifiers().testFlag(Qt::ControlModifier) &&
        aplicacionActual->obtenerGestorConfiguracion().obtenerBooleano(GestorConfiguracion::Preferencia::CtrlDragWindow)) {
        const auto windowState = window()->windowState();
        if (!windowState.testFlag(Qt::WindowFullScreen)
            && !windowState.testFlag(Qt::WindowMaximized)) {
            if (!iniciarMovimientoVentana()) {
                iniciarMovimientoVentanaAlternativo();
            }
            return;
        }
    }

    // Check for titlebar region drag
    if (event->button() == Qt::LeftButton) {
        const auto windowState = window()->windowState();
        if (!windowState.testFlag(Qt::WindowFullScreen)
            && !windowState.testFlag(Qt::WindowMaximized)) {
#ifdef COCOA_LOADED
            // Check if click is in titlebar region
            int titlebarHeight = FuncionesCocoa::obtenerAlturaBarraTitulo(window()->windowHandle());
            if (event->pos().y() <= titlebarHeight) {
                if (!iniciarMovimientoVentana()) {
                    iniciarMovimientoVentanaAlternativo();
                }
                return;
            }
#endif
        }
    }

    QGraphicsView::mousePressEvent(event);
}

void VistaGrafica::mouseMoveEvent(QMouseEvent *event)
{
    if (mousePressButton == Qt::LeftButton) {
        if (mousePressModifiers.testFlag(Qt::ControlModifier)
            && !event->modifiers().testFlag(Qt::ControlModifier)) {
            mousePressButton = Qt::NoButton;
            mousePressModifiers = Qt::NoModifier;
            QGraphicsView::mouseMoveEvent(event);
            return;
        }

        const QPoint delta = event->pos() - mousePressPosition;
        window()->move(window()->pos() + delta);
        return;
    }

    QGraphicsView::mouseMoveEvent(event);
}

void VistaGrafica::mouseReleaseEvent(QMouseEvent *event)
{
    mousePressButton = Qt::NoButton;
    mousePressModifiers = Qt::NoModifier;
    QGraphicsView::mouseReleaseEvent(event);
    viewport()->setCursor(Qt::ArrowCursor);
}

bool VistaGrafica::event(QEvent *event)
{
    // this is for touchpad pinch gestures
    if (event->type() == QEvent::Gesture) {
        auto *gestureEvent = static_cast<QGestureEvent *>(event);
        if (QGesture *pinch = gestureEvent->gesture(Qt::PinchGesture)) {
            auto *pinchGesture = static_cast<QPinchGesture *>(pinch);
            QPinchGesture::ChangeFlags changeFlags = pinchGesture->changeFlags();

            if (changeFlags & QPinchGesture::ScaleFactorChanged) {
                const QPoint hotPoint = mapFromGlobal(pinchGesture->hotSpot().toPoint());
                escalar(pinchGesture->scaleFactor(), hotPoint);
            }

            // Fun rotation stuff maybe later
            //            if (changeFlags & QPinchGesture::RotationAngleChanged) {
            //                qreal rotationDelta = pinchGesture->rotationAngle() -
            //                pinchGesture->lastRotationAngle(); rotate(rotationDelta);
            //                centerOn(loadedPixmapItem);
            //            }
            return true;
        }
    } else if (event->type() == QEvent::NativeGesture) {
        auto *nativeEvent = static_cast<QNativeGestureEvent *>(event);
        if (nativeEvent->gestureType() == Qt::ZoomNativeGesture) {
#if (QT_VERSION >= QT_VERSION_CHECK(6, 0, 0))
            const QPoint eventPos = nativeEvent->position().toPoint();
#else
            const QPoint eventPos = nativeEvent->pos();
#endif
            escalar(nativeEvent->value() + 1, eventPos);
            return true;
        }
    }
    return QGraphicsView::event(event);
}

void VistaGrafica::wheelEvent(QWheelEvent *event)
{
#if (QT_VERSION >= QT_VERSION_CHECK(5, 14, 0))
    const QPoint eventPos = event->position().toPoint();
#else
    const QPoint eventPos = event->pos();
#endif

    const bool modifierPressed = event->modifiers().testFlag(Qt::ControlModifier);
    bool dontZoom = obtenerConfiguracionEntera(ScrollZoom) == 2;
    if (modifierPressed) {
        dontZoom = !dontZoom;
    }

    bool touchDeviceDetected = false;
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    // Auto-detect touchpad
    touchDeviceDetected = event->device()->type() == QInputDevice::DeviceType::TouchPad
            || event->device()->type() == QInputDevice::DeviceType::TouchScreen;
    // Real touchpads are likely to exhibit these characteristics in empirical testing
    touchDeviceDetected = touchDeviceDetected && event->phase() != Qt::NoScrollPhase;
    if (touchDeviceDetected && obtenerConfiguracionEntera(ScrollZoom) == 1) {
        // If this is a touch device, override setting
        dontZoom = !modifierPressed;
    }
#endif

    if (dontZoom) {
        const qreal scrollDivisor = 2.0; // To make scrolling less sensitive
        qreal scrollX = event->angleDelta().x() * (isRightToLeft() ? 1 : -1) / scrollDivisor;
        qreal scrollY = event->angleDelta().y() * -1 / scrollDivisor;

        if (event->modifiers() & Qt::ShiftModifier)
            std::swap(scrollX, scrollY);

        QPointF targetScrollDelta = QPointF(scrollX, scrollY) - lastScrollRoundingError;
        QPoint roundedScrollDelta = targetScrollDelta.toPoint();

        horizontalScrollBar()->setValue(horizontalScrollBar()->value() + roundedScrollDelta.x());
        verticalScrollBar()->setValue(verticalScrollBar()->value() + roundedScrollDelta.y());

        lastScrollRoundingError = roundedScrollDelta - targetScrollDelta;

        return;
    }

    const int yDelta = event->angleDelta().y();
    const qreal yScale = 120.0;

    if (yDelta == 0)
        return;

    const qreal zoomAmountPerWheelClick = obtenerConfiguracionEntera(ScaleFactor)/100.0;
    qreal zoomFactor = zoomAmountPerWheelClick;
    if (obtenerConfiguracionBooleana(FractionalZoom) || touchDeviceDetected) {
        const qreal fractionalWheelClicks = qFabs(yDelta) / yScale;
        zoomFactor *= fractionalWheelClicks;
    }
    zoomFactor += 1.0;

    if (yDelta < 0)
        zoomFactor = qPow(zoomFactor, -1);

    escalar(zoomFactor, eventPos);
}

// Functions

QMimeData *VistaGrafica::obtenerDatosMIME() const
{
    auto *mimeData = new QMimeData();
    if (!obtenerDetallesArchivoActual().isPixmapLoaded)
        return mimeData;

    mimeData->setUrls(
            { QUrl::fromLocalFile(imageCore.obtenerDetallesArchivoActual().fileInfo.absoluteFilePath()) });
    mimeData->setImageData(imageCore.obtenerMapaBitsCargado().toImage());
    return mimeData;
}

void VistaGrafica::cargarDatosMIME(const QMimeData *mimeData)
{
    if (mimeData == nullptr)
        return;

    if (!mimeData->hasUrls())
        return;

    const QList<QUrl> urlList = mimeData->urls();

    bool first = true;
    for (const auto &url : urlList) {
        if (first) {
            cargarArchivo(url.toString());
            emit cancelarPresentacion();
            first = false;
            continue;
        }
        Aplicacion::abrirArchivo(url.toString());
    }
}

void VistaGrafica::cargarArchivo(const QString &fileName)
{
    imageCore.cargarArchivo(fileName);
}

void VistaGrafica::recargarArchivo()
{
    if (!obtenerDetallesArchivoActual().isPixmapLoaded)
        return;

    imageCore.cargarArchivo(obtenerDetallesArchivoActual().fileInfo.absoluteFilePath(), true);
}

void VistaGrafica::despuesDeCargar()
{
    actualizarElementoImagenCargada();
    aplicacionActual->obtenerGestorAcciones().agregarArchivoARecientes(obtenerDetallesArchivoActual().fileInfo);

    emit archivoCambiado();
}

void VistaGrafica::acercar(const QPoint &pos)
{
    escalar(obtenerConfiguracionEntera(ScaleFactor)/100.0 + 1, pos);
}

void VistaGrafica::alejar(const QPoint &pos)
{
    escalar(qPow(obtenerConfiguracionEntera(ScaleFactor)/100.0 + 1, -1), pos);
}

void VistaGrafica::escalar(qreal scaleFactor, const QPoint &pos)
{
    // don't escalar too far out, dude
    currentScale *= scaleFactor;
    if (currentScale >= 500 || currentScale <= 0.01) {
        currentScale *= qPow(scaleFactor, -1);
        return;
    }

    actualizarModoFiltrado();

    if (pos != lastZoomEventPos) {
        lastZoomEventPos = pos;
        lastZoomRoundingError = QPointF();
    }
    const QPointF scenePos = mapToScene(pos) - lastZoomRoundingError;

    zoomBasisScaleFactor *= scaleFactor;
    setTransform(QTransform(zoomBasis).scale(zoomBasisScaleFactor, zoomBasisScaleFactor));
    absoluteTransform.scale(scaleFactor, scaleFactor);

    // If we are zooming in, we have a point to escalar towards, the mouse is on top of the viewport,
    // and cursor zooming is enabled
    if (currentScale > 1.00001 && pos != QPoint(-1, -1) && underMouse()
        && obtenerConfiguracionBooleana(CursorZoom)) {
        const QPointF p1mouse = mapFromScene(scenePos);
        const QPointF move = p1mouse - pos;
        horizontalScrollBar()->setValue(horizontalScrollBar()->value()
                                        + (move.x() * (isRightToLeft() ? -1 : 1)));
        verticalScrollBar()->setValue(verticalScrollBar()->value() + move.y());
        lastZoomRoundingError = mapToScene(pos) - scenePos;
    } else {
        centerOn(loadedPixmapItem);
    }

    if (obtenerConfiguracionBooleana(ScalingEnabled) && !isOriginalSize) {
        expensiveScaleTimerNew->start();
    }
}

void VistaGrafica::escalarConCalidad()
{
    // Determine if mirrored or flipped
    bool mirrored = false;
    if (transform().m11() < 0)
        mirrored = true;

    bool flipped = false;
    if (transform().m22() < 0)
        flipped = true;

    // If we are above maximum scaling size
    if ((currentScale >= MAX_EXPENSIVE_SCALING_SIZE)
        || (!obtenerConfiguracionBooleana(ScalingTwoEnabled) && currentScale > 1.00001)) {
        // Return to original size
        quitarEscalado();
        return;
    }

    // Map size of the original pixmap to the scale acquired in fitting with modification from
    // zooming percentage
    const QRectF mappedRect =
            absoluteTransform.mapRect(QRectF({}, obtenerDetallesArchivoActual().loadedPixmapSize));
    const QSizeF mappedPixmapSize = mappedRect.size() * devicePixelRatioF();

    // Undo reflejar/voltear before new transform
    if (mirrored)
        scale(-1, 1);

    if (flipped)
        scale(1, -1);

    // Set image to scaled version
    loadedPixmapItem->setPixmap(imageCore.escalarConCalidad(mappedPixmapSize));

    // Reset transformation
    setTransform(
            QTransform::fromScale(qPow(devicePixelRatioF(), -1), qPow(devicePixelRatioF(), -1)));

    // Redo reflejar/voltear after new transform
    if (mirrored)
        scale(-1, 1);

    if (flipped)
        scale(1, -1);

    // Set zoombasis
    zoomBasis = transform();
    zoomBasisScaleFactor = 1.0;
}

void VistaGrafica::quitarEscalado()
{
    // Determine if mirrored or flipped
    bool mirrored = false;
    if (transform().m11() < 0)
        mirrored = true;

    bool flipped = false;
    if (transform().m22() < 0)
        flipped = true;

    // Return to original size
    if (obtenerDetallesArchivoActual().isMovieLoaded)
        loadedPixmapItem->setPixmap(obtenerAnimacionCargada().currentPixmap());
    else
        loadedPixmapItem->setPixmap(obtenerMapaBitsCargado());

    setTransform(absoluteTransform);

    // Redo reflejar/voltear after new transform
    if (mirrored)
        scale(-1, 1);

    if (flipped)
        scale(1, -1);

    // Reset transformation
    zoomBasis = transform();
    zoomBasisScaleFactor = 1.0;
}

void VistaGrafica::actualizarModoFiltrado()
{
    const bool exceededSmoothScaleLimit = currentScale >= MAX_FILTERING_SIZE;
    loadedPixmapItem->setTransformationMode(!exceededSmoothScaleLimit
                                                            && obtenerConfiguracionBooleana(FilteringEnabled)
                                                    ? Qt::SmoothTransformation
                                                    : Qt::FastTransformation);
}

void VistaGrafica::fotogramaAnimadoCambiado(QRect rect)
{
    Q_UNUSED(rect)

    if (obtenerConfiguracionBooleana(ScalingEnabled)) {
        escalarConCalidad();
    } else {
        loadedPixmapItem->setPixmap(obtenerAnimacionCargada().currentPixmap());
    }
}

void VistaGrafica::actualizarElementoImagenCargada()
{
    // set pixmap and offset
    loadedPixmapItem->setPixmap(obtenerMapaBitsCargado());
    scaledSize = loadedPixmapItem->boundingRect().size().toSize();

    restablecerEscala();

    emit elementoImagenCargadaActualizado();
}

void VistaGrafica::restablecerEscala()
{
    if (!obtenerDetallesArchivoActual().isPixmapLoaded)
        return;

    ajustarVistaSinMargen(loadedPixmapItem);

    if (obtenerConfiguracionBooleana(ScalingEnabled))
        expensiveScaleTimerNew->start();
}

void VistaGrafica::tamanoOriginal()
{
    if (isOriginalSize) {
        // If we are at the actual original size
        if (transform() == QTransform()) {
            restablecerEscala(); // back to normal mode
            return;
        }
    }
    quitarEscalado();

    resetTransform();
    centerOn(loadedPixmapItem);

    zoomBasis = transform();
    zoomBasisScaleFactor = 1.0;
    absoluteTransform = transform();

    isOriginalSize = true;
}

void VistaGrafica::irAArchivo(const ModoIrAArchivo &mode, int index)
{
    bool shouldRetryFolderInfoUpdate = false;

    // Update folder info only after a little idle time as an optimization for when
    // the user is rapidly navigating through files.
    if (!obtenerDetallesArchivoActual().timeSinceLoaded.isValid()
        || obtenerDetallesArchivoActual().timeSinceLoaded.hasExpired(3000)) {
        // Make sure the file still exists because if it disappears from the file listing we'll lose
        // track of our index within the folder. Use the static 'exists' method to avoid caching.
        // If we skip updating now, flag it for retry later once we locate a new file.
        if (QFile::exists(obtenerDetallesArchivoActual().fileInfo.absoluteFilePath()))
            imageCore.actualizarInformacionCarpeta();
        else
            shouldRetryFolderInfoUpdate = true;
    }

    const auto &fileList = obtenerDetallesArchivoActual().folderFileInfoList;
    if (fileList.isEmpty())
        return;

    int newIndex = obtenerDetallesArchivoActual().loadedIndexInFolder;
    int searchDirection = 0;

    switch (mode) {
    case ModoIrAArchivo::constant: {
        newIndex = index;
        break;
    }
    case ModoIrAArchivo::first: {
        newIndex = 0;
        searchDirection = 1;
        break;
    }
    case ModoIrAArchivo::previous: {
        if (newIndex == 0) {
            if (obtenerConfiguracionBooleana(LoopFoldersEnabled))
                newIndex = fileList.size() - 1;
            else
                emit cancelarPresentacion();
        } else
            newIndex--;
        searchDirection = -1;
        break;
    }
    case ModoIrAArchivo::next: {
        if (fileList.size() - 1 == newIndex) {
            if (obtenerConfiguracionBooleana(LoopFoldersEnabled))
                newIndex = 0;
            else
                emit cancelarPresentacion();
        } else
            newIndex++;
        searchDirection = 1;
        break;
    }
    case ModoIrAArchivo::last: {
        newIndex = fileList.size() - 1;
        searchDirection = -1;
        break;
    }
    case ModoIrAArchivo::random: {
        if (fileList.size() > 1) {
            int randomIndex;
            do {
                randomIndex = QRandomGenerator::global()->bounded(
                        int(fileList.size()));
            } while (randomIndex == newIndex);
            newIndex = randomIndex;
        }
        searchDirection = 1;
        break;
    }
    }

    if (searchDirection != 0) {
        while (searchDirection == 1 && newIndex < fileList.size() - 1
               && !QFile::exists(fileList.value(newIndex).absoluteFilePath))
            newIndex++;
        while (searchDirection == -1 && newIndex > 0
               && !QFile::exists(fileList.value(newIndex).absoluteFilePath))
            newIndex--;
    }

    const QString nextImageFilePath = fileList.value(newIndex).absoluteFilePath;

    if (!QFile::exists(nextImageFilePath)
        || nextImageFilePath == obtenerDetallesArchivoActual().fileInfo.absoluteFilePath())
        return;

    if (shouldRetryFolderInfoUpdate) {
        // If the user just deleted a file through Nine Visor, cerrarImagen will have been called which
        // empties currentFileDetails.fileInfo. In this case actualizarInformacionCarpeta can't infer the
        // directory from fileInfo like it normally does, so we'll explicity pass in the folder
        // here.
        imageCore.actualizarInformacionCarpeta(QFileInfo(nextImageFilePath).path());
    }

    cargarArchivo(nextImageFilePath);
}

void VistaGrafica::ajustarVistaSinMargen(const QRectF &rect)
{
#ifdef COCOA_LOADED
    int obscuredHeight = FuncionesCocoa::obtenerAlturaOculta(window()->windowHandle());
#else
    int obscuredHeight = 0;
#endif

    // Set adjusted image size / bounding rect based on
    QSize adjustedImageSize = obtenerDetallesArchivoActual().loadedPixmapSize;
    QRectF adjustedBoundingRect = rect;

    switch (obtenerConfiguracionEntera(CropMode)) { // should be enum tbh
    case 1: // only take into account height
    {
        adjustedImageSize.setWidth(1);
        adjustedBoundingRect.setWidth(1);
        break;
    }
    case 2: // only take into account width
    {
        adjustedImageSize.setHeight(1);
        adjustedBoundingRect.setHeight(1);
        break;
    }
    }
    adjustedBoundingRect.moveCenter(rect.center());

    if (!scene() || adjustedBoundingRect.isNull())
        return;

    // Reset the view scale to 1:1.
    QRectF unity = transform().mapRect(QRectF(0, 0, 1, 1));
    if (unity.isEmpty())
        return;
    scale(1 / unity.width(), 1 / unity.height());

    // Determine what we are resizing to
    const int adjWidth = width() - MARGIN;
    const int adjHeight = height() - MARGIN - obscuredHeight;

    QRectF viewRect;
    // Resize to window size unless you are meant to stop at the actual size, basically
    if (obtenerConfiguracionBooleana(PastActualSizeEnabled)
        || (adjustedImageSize.width() >= adjWidth || adjustedImageSize.height() >= adjHeight)) {
        viewRect = viewport()->rect().adjusted(MARGIN, MARGIN, -MARGIN, -MARGIN);
        viewRect.setHeight(viewRect.height() - obscuredHeight);
    } else {
        // stop at actual size
        viewRect = QRect(QPoint(), obtenerDetallesArchivoActual().loadedPixmapSize);
        QPoint center = this->rect().center();
        center.setY(center.y() - obscuredHeight);
        viewRect.moveCenter(center);
    }

    if (viewRect.isEmpty())
        return;

    // Find the ideal x / y scaling ratio to fit \a rect in the view.
    QRectF sceneRect = transform().mapRect(adjustedBoundingRect);
    if (sceneRect.isEmpty())
        return;

    qreal xratio = viewRect.width() / sceneRect.width();
    qreal yratio = viewRect.height() / sceneRect.height();

    xratio = yratio = qMin(xratio, yratio);

    // Find and set the transform required to fit the original image
    // Compact version of above code
    QRectF sceneRect2 = transform().mapRect(QRectF({}, adjustedImageSize));
    qreal absoluteRatio =
            qMin(viewRect.width() / sceneRect2.width(), viewRect.height() / sceneRect2.height());

    absoluteTransform = QTransform::fromScale(absoluteRatio, absoluteRatio);

    // Scale and center on the center of \a rect.
    scale(xratio, yratio);
    centerOn(adjustedBoundingRect.center());

    // variables
    zoomBasis = transform();

    isOriginalSize = false;
    currentScale = 1.0;
    actualizarModoFiltrado();
    zoomBasisScaleFactor = 1.0;
}

void VistaGrafica::ajustarVistaSinMargen(const QGraphicsItem *item)
{
    return ajustarVistaSinMargen(item->sceneBoundingRect());
}

void VistaGrafica::centerOn(const QPointF &pos)
{
#ifdef COCOA_LOADED
    int obscuredHeight = FuncionesCocoa::obtenerAlturaOculta(window()->windowHandle());
#else
    int obscuredHeight = 0;
#endif

    qreal width = viewport()->width();
    qreal height = viewport()->height() - obscuredHeight;
    QPointF viewPoint = transform().map(pos);

    if (isRightToLeft()) {
        qint64 horizontal = 0;
        horizontal += horizontalScrollBar()->minimum();
        horizontal += horizontalScrollBar()->maximum();
        horizontal -= int(viewPoint.x() - width / 2.0);
        horizontalScrollBar()->setValue(horizontal);
    } else {
        horizontalScrollBar()->setValue(int(viewPoint.x() - width / 2.0));
    }

    verticalScrollBar()->setValue(int(viewPoint.y() - obscuredHeight - (height / 2.0)));
}

void VistaGrafica::centerOn(qreal x, qreal y)
{
    centerOn(QPointF(x, y));
}

void VistaGrafica::centerOn(const QGraphicsItem *item)
{
    centerOn(item->sceneBoundingRect().center());
}

void VistaGrafica::configuracionActualizada()
{
    if (obtenerDetallesArchivoActual().isPixmapLoaded)
        restablecerEscala();
}

void VistaGrafica::cerrarImagen()
{
    imageCore.cerrarImagen();
}

void VistaGrafica::saltarAlFotogramaSiguiente()
{
    imageCore.saltarAlFotogramaSiguiente();
}

void VistaGrafica::establecerPausado(const bool &desiredState)
{
    imageCore.establecerPausado(desiredState);
}

void VistaGrafica::establecerVelocidad(const int &desiredSpeed)
{
    imageCore.establecerVelocidad(desiredSpeed);
}

void VistaGrafica::girarImagen(int rotation)
{
    imageCore.girarImagen(rotation);
}
