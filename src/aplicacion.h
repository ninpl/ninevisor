#ifndef APLICACION_H
#define APLICACION_H

#include "ventanaprincipal.h"
#include "gestorconfiguracion.h"
#include "gestoratajos.h"
#include "gestoracciones.h"
#include "verificadoractualizaciones.h"
#include "dialogoopciones.h"
#include "dialogoacercade.h"
#include "dialogobienvenida.h"

#include <QApplication>
#include <QRegularExpression>

#if defined(aplicacionActual)
#  undef aplicacionActual
#endif

#define aplicacionActual \
    (qobject_cast<Aplicacion *>(QCoreApplication::instance())) // global qvapplication object

#define obtenerConfiguracionBooleana(setting)                       \
    aplicacionActual->obtenerGestorConfiguracion().obtenerBooleano( \
            GestorConfiguracion::Preferencia::setting)
#define obtenerConfiguracionEntera(setting)                       \
    aplicacionActual->obtenerGestorConfiguracion().obtenerEntero( \
            GestorConfiguracion::Preferencia::setting)
#define obtenerConfiguracionDecimal(setting)                       \
    aplicacionActual->obtenerGestorConfiguracion().obtenerDecimal( \
            GestorConfiguracion::Preferencia::setting)
#define obtenerConfiguracionTexto(setting)                       \
    aplicacionActual->obtenerGestorConfiguracion().obtenerTexto( \
            GestorConfiguracion::Preferencia::setting)

class Aplicacion : public QApplication
{
    Q_OBJECT

public:
    explicit Aplicacion(int &argc, char **argv);
    ~Aplicacion() override;

    bool event(QEvent *event) override;

    static void abrirArchivo(VentanaPrincipal *window, const QString &file, bool resize = true);

    static void abrirArchivo(const QString &file, bool resize = true);

    static void seleccionarArchivo(VentanaPrincipal *parent = nullptr);

    static void seleccionarDireccion(VentanaPrincipal *parnet = nullptr);

    static VentanaPrincipal *nuevaVentana();

    VentanaPrincipal *obtenerVentanaPrincipal(bool shouldBeEmpty);

    void comprobarActualizaciones(bool isStartupCheck);

    void actualizacionesComprobadas();

    void menuRecientesActualizado();

    void agregarVentanaActiva(VentanaPrincipal *window);

    void quitarVentanaActiva(VentanaPrincipal *window);

    void abrirDialogoOpciones(QWidget *parent = nullptr);

    void abrirDialogoBienvenida(QWidget *parent = nullptr);

    void abrirDialogoAcercaDe(QWidget *parent = nullptr);

    void ocultarAccionesIncompatibles();

    void definirListasFiltros();

    QMenuBar *obtenerBarraMenu() const { return menuBar; }

    const QStringList &obtenerFiltrosNombre() const { return nameFilterList; }

    const QStringList &obtenerListaExtensionesArchivo() const { return fileExtensionList; }

    const QStringList &obtenerListaNombresTipoMIME() const { return mimeTypeNameList; }

    GestorConfiguracion &obtenerGestorConfiguracion() { return settingsManager; }

    GestorAtajos &obtenerGestorAtajos() { return shortcutManager; }

    GestorAcciones &obtenerGestorAcciones() { return actionManager; }

    void asegurarFuenteCargada(const QString &path);

    static QIcon iconoDesdeFuente(const QString &fontFamily, const QChar &codePoint,
                                  const int pixelSize, const qreal pixelRatio);

    static qreal obtenerLuminosidadPercibida(const QColor &color);

private:
    QList<VentanaPrincipal *> lastActiveWindows;

    QMenu *dockMenu;

    QMenuBar *menuBar;

    QStringList nameFilterList;
    QStringList fileExtensionList;
    QStringList mimeTypeNameList;

    // Este orden es muy importante
    GestorConfiguracion settingsManager;
    GestorAcciones actionManager;
    GestorAtajos shortcutManager;

    QPointer<DialogoOpciones> optionsDialog;
    QPointer<DialogoBienvenida> welcomeDialog;
    QPointer<DialogoAcercaDe> aboutDialog;

#ifndef NINEVISOR_DISABLE_ONLINE_VERSION_CHECK
    VerificadorActualizaciones updateChecker;
#endif // NINEVISOR_DISABLE_ONLINE_VERSION_CHECK

    QSet<QString> loadedFontPaths;
};

#endif // APLICACION_H
