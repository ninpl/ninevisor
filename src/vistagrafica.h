#ifndef VISTAGRAFICA_H
#define VISTAGRAFICA_H

#include "nucleoimagen.h"
#include <QGraphicsView>
#include <QImageReader>
#include <QMimeData>
#include <QDir>
#include <QTimer>
#include <QFileInfo>

class VistaGrafica : public QGraphicsView
{
    Q_OBJECT

public:
    VistaGrafica(QWidget *parent = nullptr);

    enum class ScaleMode { restablecerEscala, escalar };
    Q_ENUM(ScaleMode)

    enum class ModoIrAArchivo { constant, first, previous, next, last, random };
    Q_ENUM(ModoIrAArchivo)

    QMimeData *obtenerDatosMIME() const;
    void cargarDatosMIME(const QMimeData *mimeData);
    void cargarArchivo(const QString &fileName);

    void recargarArchivo();

    void acercar(const QPoint &pos = QPoint(-1, -1));

    void alejar(const QPoint &pos = QPoint(-1, -1));

    void escalar(qreal scaleFactor, const QPoint &pos = QPoint(-1, -1));

    void escalarConCalidad();
    void quitarEscalado();

    void restablecerEscala();
    void tamanoOriginal();

    void irAArchivo(const ModoIrAArchivo &mode, int index = 0);

    void configuracionActualizada();

    void cerrarImagen();
    void saltarAlFotogramaSiguiente();
    void establecerPausado(const bool &desiredState);
    void establecerVelocidad(const int &desiredSpeed);
    void girarImagen(int rotation);

    const NucleoImagen::DetallesArchivo &obtenerDetallesArchivoActual() const
    {
        return imageCore.obtenerDetallesArchivoActual();
    }
    const QPixmap &obtenerMapaBitsCargado() const { return imageCore.obtenerMapaBitsCargado(); }
    const QMovie &obtenerAnimacionCargada() const { return imageCore.obtenerAnimacionCargada(); }

signals:
    void cancelarPresentacion();

    void archivoCambiado();

    void elementoImagenCargadaActualizado();

protected:
    void wheelEvent(QWheelEvent *event) override;

    void resizeEvent(QResizeEvent *event) override;

    void dropEvent(QDropEvent *event) override;

    void dragEnterEvent(QDragEnterEvent *event) override;

    void dragMoveEvent(QDragMoveEvent *event) override;

    void dragLeaveEvent(QDragLeaveEvent *event) override;

#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    void enterEvent(QEvent *event) override;
#else
    void enterEvent(QEnterEvent *event) override;
#endif

    void mousePressEvent(QMouseEvent *event) override;

    void mouseMoveEvent(QMouseEvent *event) override;

    void mouseReleaseEvent(QMouseEvent *event) override;

    bool event(QEvent *event) override;

    void ajustarVistaSinMargen(const QRectF &rect);
    void ajustarVistaSinMargen(const QGraphicsItem *item);

    void centerOn(const QPointF &pos);

    void centerOn(qreal x, qreal y);

    void centerOn(const QGraphicsItem *item);

private slots:
    void fotogramaAnimadoCambiado(QRect rect);

    void despuesDeCargar();

    void actualizarElementoImagenCargada();

private:
    void actualizarModoFiltrado();

    QGraphicsPixmapItem *loadedPixmapItem;

    constexpr static int MARGIN = -2;
    constexpr static qreal MAX_EXPENSIVE_SCALING_SIZE = 3;

    // Set to too high a value to activate for now...
    constexpr static qreal MAX_FILTERING_SIZE = 5000;

    qreal currentScale;
    QSize scaledSize;
    bool isOriginalSize;
    QPoint lastZoomEventPos;
    QPointF lastZoomRoundingError;
    QPointF lastScrollRoundingError;

    QTransform absoluteTransform;
    QTransform zoomBasis;
    qreal zoomBasisScaleFactor;

    NucleoImagen imageCore{ this };

    QTimer *expensiveScaleTimerNew;
    QPointF centerPoint;
    Qt::MouseButton mousePressButton;
    Qt::KeyboardModifiers mousePressModifiers;
    QPoint mousePressPosition;
};
#endif // VISTAGRAFICA_H
