#ifndef FUNCIONESWINDOWS_H
#define FUNCIONESWINDOWS_H

#include "abrircon.h"

#include <qfileiconprovider.h>

class FuncionesWindows
{
public:
    static QList<AbrirCon::ElementoAplicacion>
    obtenerAplicacionesDisponibles(const QString &filePath);

    static void abrirConControladorAsociacion(const QString &filePath, void *winAssocHandler);

    static void mostrarDialogoAbrirCon(const QString &filePath, const QWindow *parent);

    static QStringList obtenerArgumentosLineaComandos();

    static QByteArray obtenerPerfilIccVentana(const QWindow *window);
};

#endif // FUNCIONESWINDOWS_H
