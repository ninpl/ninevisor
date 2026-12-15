#ifndef VENTANAPRINCIPAL_H
#define VENTANAPRINCIPAL_H

#include "dialogoinformacion.h"
#include "nucleoimagen.h"
#include "vistagrafica.h"
#include "abrircon.h"

#include <QMainWindow>
#include <QShortcut>
#include <QNetworkAccessManager>
#include <QStack>

namespace Ui {
class VentanaPrincipal;
}

class VentanaPrincipal : public QMainWindow
{
    Q_OBJECT

public:
    struct DeletedPaths
    {
        QString pathInTrash;
        QString previousPath;
    };

    explicit VentanaPrincipal(QWidget *parent = nullptr);
    ~VentanaPrincipal() override;

    void solicitarRellenarMenuAbrirCon();

    void rellenarMenuAbrirCon(const QList<AbrirCon::ElementoAplicacion> openWithItems);

    void actualizarPropiedades();

    void actualizarTituloVentana();

    void actualizarRutaArchivoVentana();

    void establecerTamanoVentana();

    bool obtenerImagenCargada() const;

    void establecerInicioConImagen(bool value);

    QScreen *screenContaining(const QRect &rect);

    void abrirReciente(int i);

    void abrirDireccion(const QUrl &url);

    void seleccionarDireccion();

    void recargarArchivo();

    void abrirCarpetaContenedora();

    void abrirCon(const AbrirCon::ElementoAplicacion &exec);

    void mostrarInformacionArchivo();

    void preguntarEliminarArchivo(bool permanent);

    void eliminarArchivo(bool permanent);

    QString eliminarArchivoAlternativoLinux(const QString &path, bool putBack);

    void deshacerEliminacion();

    void copiar();

    void pegar();

    void renombrar();

    void acercar();

    void alejar();

    void restablecerZoom();

    void tamanoOriginal();

    void girarDerecha();

    void girarIzquierda();

    void reflejar();

    void voltear();

    void primerArchivo();

    void archivoAnterior();

    void archivoSiguiente();

    void ultimoArchivo();

    void archivoAleatorio();

    void guardarFotogramaComo();

    void pausar();

    void fotogramaSiguiente();

    void reducirVelocidad();

    void restablecerVelocidad();

    void aumentarVelocidad();

    void alternarPantallaCompleta();

    int obtenerSolapamientoBarraTitulo() const;

    const NucleoImagen::DetallesArchivo &obtenerDetallesArchivoActual() const
    {
        return graphicsView->obtenerDetallesArchivoActual();
    }

public slots:
    void abrirArchivo(const QString &fileName);

    void alternarPresentacion();

    void accionPresentacion();

    void cancelarPresentacion();

    void archivoCambiado();

    void deshabilitarAcciones();

protected:
    bool event(QEvent *event) override;

    void contextMenuEvent(QContextMenuEvent *event) override;

    void showEvent(QShowEvent *event) override;

    void closeEvent(QCloseEvent *event) override;

    void changeEvent(QEvent *event) override;

    void mousePressEvent(QMouseEvent *event) override;

    void mouseDoubleClickEvent(QMouseEvent *event) override;

    void paintEvent(QPaintEvent *event) override;

    void pantallaCompletaCambiada();

protected slots:
    void configuracionActualizada();
    void atajosActualizados();

private:
    Ui::VentanaPrincipal *ui;
    VistaGrafica *graphicsView;

    QMenu *contextMenu;
    QMenu *virtualMenu;

    QTimer *slideshowTimer;

    QShortcut *escShortcut;

    DialogoInformacion *info;

    QColor customBackgroundColor;

    bool justLaunchedWithImage;

    Qt::WindowStates storedWindowState;

    QNetworkAccessManager networkAccessManager;

    QStack<DeletedPaths> lastDeletedFiles;

    QTimer *populateOpenWithTimer;
    QFutureWatcher<QList<AbrirCon::ElementoAplicacion>> openWithFutureWatcher;
};

#endif // VENTANAPRINCIPAL_H
