#ifndef GESTORACCIONES_H
#define GESTORACCIONES_H

#include "ventanaprincipal.h"

#include <QMenuBar>
#include <QMultiHash>

class GestorAcciones : public QObject
{
    Q_OBJECT
public:
    struct ArchivoReciente
    {
        QString fileName;
        QString filePath;

        bool operator==(const ArchivoReciente other) const
        {
            return (fileName == other.fileName && filePath == other.filePath);
        }

        operator QString() const { return "ArchivoReciente(" + fileName + ", " + filePath + ")"; }
    };

    static QList<QAction *> obtenerAccionesAnidadas(const QList<QAction *> &givenActionList)
    {
        QList<QAction *> totalActionList;
        for (const auto &action : givenActionList) {
            if (action->isSeparator())
                continue;

            if (action->menu())
                totalActionList.append(obtenerAccionesAnidadas(action->menu()->actions()));

            totalActionList << action;
        }
        return totalActionList;
    }

    static QList<QAction *> obtenerAccionesPorTipo(const QList<QAction *> &givenActionList,
                                                   const QString &type)
    {
        QList<QAction *> allActionsOfType;

        const auto allNestedActions = obtenerAccionesAnidadas(givenActionList);
        for (const auto &action : allNestedActions) {
            if (action->data() == type)
                allActionsOfType << action;
        }

        return allActionsOfType;
    }

    static QVariantList listaRecientesAListaVariantes(const QList<ArchivoReciente> &recentsList)
    {
        QVariantList variantList;
        for (const auto &recent : recentsList) {
            QStringList stringList = { recent.fileName, recent.filePath };
            variantList.append(QVariant(stringList));
        }
        return variantList;
    }

    static QList<ArchivoReciente> listaVariantesAListaRecientes(const QVariantList &variantList)
    {
        QList<ArchivoReciente> recentsList;
        for (const auto &variant : variantList) {
            auto stringList = variant.toStringList();
            recentsList.append({ stringList.value(0), stringList.value(1) });
        }
        return recentsList;
    }

    explicit GestorAcciones(QObject *parent = nullptr);
    ~GestorAcciones() override;

    void configuracionActualizada();

    QAction *agregarClonAccion(QWidget *parent, const QString &key);

    QAction *obtenerAccion(const QString &key) const;

    QList<QAction *> obtenerTodasLasInstanciasDeAccion(const QString &key) const;

    QList<QAction *> obtenerClonesAccion(const QString &key) const;

    QList<QAction *> obtenerClonesAccion(const QString &key, QWidget *parent) const;

    QList<QMenu *> obtenerClonesMenu(const QString &key) const;

    QList<QMenu *> obtenerClonesMenu(const QString &key, QWidget *parent) const;

    void dejarDeSeguirAccionesClonadas(const QList<QAction *> &actions);

    void dejarDeSeguirAccionesClonadas(const QMenu *menu);

    void dejarDeSeguirAccionesClonadas(const QMenuBar *menuBar);

    void ocultarInstanciasAccion(const QString &key);

    QMenuBar *crearBarraMenu(QWidget *parent = nullptr);

    QMenu *crearMenuVista(bool addIcon = true, QWidget *parent = nullptr);

    QMenu *crearMenuHerramientas(bool addIcon = true, QWidget *parent = nullptr);

    QMenu *crearMenuAyuda(bool addIcon = true, QWidget *parent = nullptr);

    QMenu *crearMenuRecientes(bool includeClearAction = true, QWidget *parent = nullptr);

    void cargarListaRecientes();

    void guardarListaRecientes();

    void agregarArchivoARecientes(const QFileInfo &file);

    void depurarListaRecientes();

    void vaciarListaRecientes();

    void actualizarMenuRecientes();

    QMenu *crearMenuAbrirCon(QWidget *parent = nullptr);

    static void accionActivada(QAction *triggeredAction);

    static void accionActivada(QAction *triggeredAction, VentanaPrincipal *relevantWindow);

    static QIcon obtenerIconoMenuAlmacenable(const QString &cacheKey, const QIcon &icon);

    const QList<ArchivoReciente> &obtenerListaRecientes() const { return recentsList; }

    const QHash<QString, QAction *> &obtenerCatalogoAcciones() const { return actionLibrary; }

    int obtenerLongitudMaxListaRecientes() const { return recentsListMaxLength; };
    int obtenerLongitudMaxAbrirCon() const { return openWithMaxLength; };

signals:
    void menuRecientesActualizado();

protected:
    void inicializarCatalogoAcciones();

    static bool tieneAncestro(QObject *object, QObject *ancestor);

private:
    QHash<QString, QAction *> actionLibrary;

    QMultiHash<QString, QAction *> actionCloneLibrary;

    QMultiHash<QString, QMenu *> menuCloneLibrary;

    QMenu *windowMenu;

    QList<ArchivoReciente> recentsList;

    QTimer *recentsSaveTimer;

    // Settings
    bool isSaveRecentsEnabled;
    int recentsListMaxLength;
    int openWithMaxLength;
};

#endif // GESTORACCIONES_H
