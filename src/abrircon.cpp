#include "ventanaprincipal.h"
#include "abrircon.h"
#include "funcionescocoa.h"
#include "funcioneswindows.h"
#include "ui_dialogoabrircon.h"

#include <QCollator>
#include <QDir>
#include <QFileDialog>
#include <QProcess>
#include <QStandardPaths>
#include <QMimeDatabase>
#include <QSettings>

#include <QDebug>

const QList<AbrirCon::ElementoAplicacion>
AbrirCon::obtenerAplicacionesDisponibles(const QString &filePath)
{

    QList<ElementoAplicacion> listOfOpenWithItems;
    if (!filePath.isNull() && !QFileInfo::exists(filePath))
        return listOfOpenWithItems;

#if defined Q_OS_MACOS && defined COCOA_LOADED
    listOfOpenWithItems = FuncionesCocoa::obtenerAplicacionesDisponibles(filePath);
#elif defined Q_OS_WIN
#  ifdef WIN32_LOADED
    listOfOpenWithItems = FuncionesWindows::obtenerAplicacionesDisponibles(filePath);
#  endif
#else
    listOfOpenWithItems = obtenerAplicacionesDeArchivosDesktop(filePath);
#endif

    // Orden alfabético natural
    QCollator collator;
    collator.setNumericMode(true);
    std::sort(listOfOpenWithItems.begin(), listOfOpenWithItems.end(),
              [&collator](const AbrirCon::ElementoAplicacion &item0,
                          const AbrirCon::ElementoAplicacion &item1) {
                  return collator.compare(item0.name, item1.name) < 0;
              });

    // Colocar el elemento predeterminado al principio
    for (int i = 0; i < listOfOpenWithItems.length(); i++) {
        const auto &item = listOfOpenWithItems.at(i);
        if (item.esValorPredeterminado)
            listOfOpenWithItems.move(i, 0);
    }

    return listOfOpenWithItems;
}

QList<AbrirCon::ElementoAplicacion>
AbrirCon::obtenerAplicacionesDeArchivosDesktop(const QString &filePath)
{
    QList<ElementoAplicacion> listOfOpenWithItems;

    QString mimeName;
    if (!filePath.isEmpty()) {
        QMimeDatabase mimedb;
        QMimeType mime = mimedb.mimeTypeForFile(filePath, QMimeDatabase::MatchContent);
        mimeName = mime.name();
    }

    // Probablemente esta operación debería ejecutarse de forma asíncrona
    QProcess process;
    process.start("xdg-mime", { "query", "default", mimeName });
    process.waitForFinished();
    QString defaultApplication = process.readAllStandardOutput().trimmed();

    const QStringList &applicationLocations =
            QStandardPaths::standardLocations(QStandardPaths::ApplicationsLocation);
    for (const auto &location : applicationLocations) {
        auto dir = QDir(location);
        const auto &entryInfoList = dir.entryInfoList();
        for (const auto &fileInfo : entryInfoList) {
            // No añadir Nine Visor al menú «Abrir con»
            if (fileInfo.fileName() == "io.github.ninpl.ninevisor.desktop")
                continue;

            if (!fileInfo.fileName().endsWith(".desktop"))
                continue;

            ElementoAplicacion openWithItem;
            // información adicional que almacenar
            QString mimeTypes;
            bool noDisplay = false;

            QFile file(fileInfo.absoluteFilePath());
            file.open(QIODevice::ReadOnly);
            QTextStream in(&file);
            QString line;
            while (in.readLineInto(&line)) {
                if (line.startsWith("Name=", Qt::CaseInsensitive) && openWithItem.name.isEmpty()) {
                    line.remove("Name=", Qt::CaseInsensitive);
                    openWithItem.name = line;
                } else if (line.startsWith("Icon=", Qt::CaseInsensitive)
                           && openWithItem.icon.isNull()) {
                    line.remove("Icon=", Qt::CaseInsensitive);
                    openWithItem.iconName = line;
                } else if (line.startsWith("Categories=", Qt::CaseInsensitive)
                           && openWithItem.categories.isEmpty()) {
                    line.remove("Categories=", Qt::CaseInsensitive);
                    openWithItem.categories = line.split(";");
                } else if (line.startsWith("Exec=", Qt::CaseInsensitive)
                           && openWithItem.exec.isEmpty()) {
                    line.remove("Exec=", Qt::CaseInsensitive);
                    QRegularExpression regExp;
                    regExp.setPattern("%.*");
                    line.remove(regExp);
                    openWithItem.exec = line;
                } else if (line.startsWith("MimeType=", Qt::CaseInsensitive)
                           && mimeTypes.isEmpty()) {
                    line.remove("MimeType=", Qt::CaseInsensitive);
                    mimeTypes = line;
                } else if (line.startsWith("NoDisplay=", Qt::CaseInsensitive)) {
                    line.remove("NoDisplay=");
                    if (!line.compare("true", Qt::CaseInsensitive)) {
                        noDisplay = true;
                    }
                } else if (line.startsWith("Hidden=", Qt::CaseInsensitive)) {
                    line.remove("Hidden=");
                    if (!line.compare("true", Qt::CaseInsensitive)) {
                        noDisplay = true;
                    }
                }
            }
            if ((mimeTypes.contains(mimeName, Qt::CaseInsensitive) || mimeName.isEmpty())
                && !noDisplay) {
                // Si esta aplicación es la predeterminada, recordar su posición para colocarla al
                // principio después de ordenar
                openWithItem.esValorPredeterminado = fileInfo.fileName() == defaultApplication;

                listOfOpenWithItems.append(openWithItem);
            }
        }
    }

    return listOfOpenWithItems;
}

void AbrirCon::mostrarDialogoAbrirCon(QWidget *parent)
{
    auto mainWindow = reinterpret_cast<VentanaPrincipal *>(parent);
    QString filePath = mainWindow->obtenerDetallesArchivoActual().fileInfo.absoluteFilePath();
#ifdef Q_OS_MACOS
    auto openWithDialog = new QFileDialog(parent);
    openWithDialog->setNameFilters({ QT_TR_NOOP("All Applications (*.app)") });
    openWithDialog->setDirectory("/Applications");
    openWithDialog->open();
    connect(openWithDialog, &QFileDialog::fileSelected, [filePath](const QString &executablePath) {
        abrirConEjecutable("open", { "-a", executablePath }, filePath);
    });
#elif defined Q_OS_WIN
#  ifdef WIN32_LOADED
    FuncionesWindows::mostrarDialogoAbrirCon(filePath, mainWindow->windowHandle());
#  else
    auto openWithDialog = new QFileDialog(parent);
    openWithDialog->setWindowTitle("Open with...");
    openWithDialog->setNameFilters({ QT_TR_NOOP("Programs (*.exe *.pif *.com *.bat *.cmd)"),
                                     QT_TR_NOOP("All Files (*)") });
    openWithDialog->setDirectory(
            QProcessEnvironment::systemEnvironment().value("PROGRAMFILES", "C:\\"));
    openWithDialog->open();
    connect(openWithDialog, &QFileDialog::fileSelected, [filePath](const QString &executablePath) {
        abrirConEjecutable(executablePath, filePath);
    });
#  endif
#else
    auto openWithDialog = new DialogoAbrirCon(parent);
    openWithDialog->open();
    connect(openWithDialog, &DialogoAbrirCon::elementoSeleccionado,
            [filePath](const QString &exec, const QStringList &args) {
                abrirConEjecutable(exec, args, filePath);
            });
#endif
}

void AbrirCon::abrirConEjecutable(const QString &executablePath, const QString &filePath)
{
    ElementoAplicacion item;
    item.exec = executablePath;
    abrirCon(filePath, item);
}

void AbrirCon::abrirConEjecutable(const QString &executablePath, const QStringList &args,
                                  const QString &filePath)
{
    ElementoAplicacion item;
    item.exec = executablePath;
    item.args = args;
    abrirCon(filePath, item);
}

void AbrirCon::abrirCon(const QString &filePath, const ElementoAplicacion &openWithItem)
{
    const QString &nativeFilePath = QDir::toNativeSeparators(filePath);
    const QString &exec = openWithItem.exec.trimmed();
    QStringList args = openWithItem.args;

    if (exec.isEmpty() || exec.isNull())
        return;

    // Método nativo de Windows para iniciar aplicaciones
    if (openWithItem.winAssocHandler) {
#if defined Q_OS_WIN && WIN32_LOADED
        FuncionesWindows::abrirConControladorAsociacion(nativeFilePath,
                                                        openWithItem.winAssocHandler);
#endif
    } else {
        args.append(nativeFilePath);
        QProcess::startDetached(exec, args);
    }
}

// Diálogo «Abrir con» para Linux
DialogoAbrirCon::DialogoAbrirCon(QWidget *parent) : QDialog(parent), ui(new Ui::DialogoAbrirCon)
{
    ui->setupUi(this);

    setAttribute(Qt::WA_DeleteOnClose);
    setWindowFlags(windowFlags() & (~Qt::WindowContextHelpButtonHint | Qt::CustomizeWindowHint));

    connect(this, &QDialog::accepted, this, &DialogoAbrirCon::abrirSeleccionado);
    connect(ui->treeView, &QTreeView::doubleClicked, this, &DialogoAbrirCon::abrirSeleccionado);

    model = new QStandardItemModel();

    ui->treeView->setModel(model);
    rellenarArbol();
}

void DialogoAbrirCon::rellenarArbol()
{
    auto listOfAllApps = AbrirCon::obtenerAplicacionesDisponibles(QString());

    for (const auto &category : categories) {
        auto *categoryItem = new QStandardItem(
                QIcon::fromTheme(category.iconName, QIcon::fromTheme("applications-other")),
                category.readableName);
        QMutableListIterator<AbrirCon::ElementoAplicacion> i(listOfAllApps);
        while (i.hasNext()) {
            auto app = i.next();
            if (app.categories.contains(category.name, Qt::CaseInsensitive)
                || category.name.isEmpty()) {
                auto *item = new QStandardItem(QIcon::fromTheme(app.iconName), app.name);
                item->setData(app.exec, Qt::UserRole);
                categoryItem->setChild(categoryItem->rowCount(), item);
                i.remove();
            }
        }
        if (categoryItem->rowCount())
            model->appendRow(categoryItem);
    }
}

void DialogoAbrirCon::abrirSeleccionado()
{
    auto selectedIndexes = ui->treeView->selectionModel()->selectedIndexes();
    if (selectedIndexes.isEmpty())
        return;

    QString exec = selectedIndexes.first().data(Qt::UserRole).toString();
    QStringList args = exec.split(" ");
    exec = args.takeFirst();
    emit elementoSeleccionado(exec, args);
}

DialogoAbrirCon::~DialogoAbrirCon()
{
    delete ui;
}
