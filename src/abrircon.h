#ifndef ABRIRCON_H
#define ABRIRCON_H

#include <QIcon>
#include <QDialog>
#include <QAbstractButton>
#include <QStandardItemModel>

class AbrirCon : public QObject
{
    Q_OBJECT
public:
    struct ElementoAplicacion
    {
        QIcon icon;
        QString iconName;
        QString name;
        QString exec;
        QStringList args;
        QStringList categories; // this is only used on linux
        bool esValorPredeterminado = false;
        void *winAssocHandler = nullptr;
    };

    static const QList<ElementoAplicacion> obtenerAplicacionesDisponibles(const QString &filePath);

    static void mostrarDialogoAbrirCon(QWidget *parent);

    static void abrirConEjecutable(const QString &executablePath, const QString &filePath);

    static void abrirConEjecutable(const QString &executablePath, const QStringList &args,
                                   const QString &filePath);

    static void abrirCon(const QString &filePath, const ElementoAplicacion &openWithItem);

    static QList<ElementoAplicacion> obtenerAplicacionesDeArchivosDesktop(const QString &filePath);
};
Q_DECLARE_METATYPE(AbrirCon::ElementoAplicacion);

namespace Ui {
class DialogoAbrirCon;
}

class DialogoAbrirCon : public QDialog
{
    Q_OBJECT

public:
    struct Categoria
    {
        QString name;
        QString readableName;
        QString iconName;
    };
    explicit DialogoAbrirCon(QWidget *parent = nullptr);

    void rellenarArbol();

    void abrirSeleccionado();

    ~DialogoAbrirCon();

signals:
    void elementoSeleccionado(const QString exec, const QStringList args);

private:
    Ui::DialogoAbrirCon *ui;

    QStandardItemModel *model;

    const QList<Categoria> categories = {
        { "Development", QT_TR_NOOP("Development"), "applications-development" },
        { "Education", QT_TR_NOOP("Education"), "applications-education" },
        { "Game", QT_TR_NOOP("Games"), "applications-games" },
        { "Graphics", QT_TR_NOOP("Graphics"), "applications-graphics" },
        { "Network", QT_TR_NOOP("Internet"), "applications-internet" },
        { "AudioVideo", QT_TR_NOOP("Multimedia"), "applications-multimedia" },
        { "Office", QT_TR_NOOP("Office"), "applications-office" },
        { "Science", QT_TR_NOOP("Science"), "applications-science" },
        { "Settings", QT_TR_NOOP("Settings"), "preferences-system" },
        { "System", QT_TR_NOOP("System"), "applications-system" },
        { "Utility", QT_TR_NOOP("Utilities"), "applications-utilities" },
        { "", QT_TR_NOOP("Other"), "applications-other" }
    };
};

#endif // ABRIRCON_H
