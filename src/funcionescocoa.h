#ifndef FUNCIONESCOCOA_H
#define FUNCIONESCOCOA_H

#include "abrircon.h"

#include <QWindow>
#include <QMenu>

class QWidget;

class FuncionesCocoa
{
public:
    static void mostrarMenu(QMenu *menu, const QPoint &point, QWindow *window);

    static void establecerPreferenciasUsuario();

    static void establecerVistaContenidoCompleta(QWindow *window, const bool enable);

    static void establecerTranslucidez(bool isHidden, bool alwaysDark, QWindow *window);

    static int obtenerAlturaOculta(QWindow *window);

    static int obtenerAlturaBarraTitulo(QWindow *window);

    static bool iniciarMovimientoSistema(QWidget *widget);

    static void arrastrarVentana(QWidget *widget);

    static void cerrarVentana(QWindow *window);

    static void establecerMenuVentana(QMenu *menu);

    static void establecerAlternativa(QMenu *menu, int index);

    static void establecerRecientesDock(const QStringList &recentPathsList);

    static QList<AbrirCon::ElementoAplicacion>
    obtenerAplicacionesDisponibles(const QString &filePath);

    static QString eliminarArchivo(const QString &filePath);

    static QByteArray obtenerPerfilIccVentana(const QWindow *window);
};

#endif // FUNCIONESCOCOA_H
