#include "aplicacion.h"
#include "dialogoopciones.h"
#include "funcionescocoa.h"
#include "verificadoractualizaciones.h"

#include <QFileOpenEvent>
#include <QSettings>
#include <QTimer>
#include <QFileDialog>
#include <QFontDatabase>

Aplicacion::Aplicacion(int &argc, char **argv) : QApplication(argc, argv)
{
    setDesktopFileName("io.github.ninpl.ninevisor.desktop");

    // Conexiones
    connect(&actionManager, &GestorAcciones::menuRecientesActualizado, this,
            &Aplicacion::menuRecientesActualizado);

#ifndef NINEVISOR_DISABLE_ONLINE_VERSION_CHECK
    connect(&updateChecker, &VerificadorActualizaciones::actualizacionesComprobadas, this,
            &Aplicacion::actualizacionesComprobadas);
#endif // NINEVISOR_DISABLE_ONLINE_VERSION_CHECK

    // Añadir una búsqueda alternativa de iconos del tema en Linux con Qt > 5.11
#if defined Q_OS_UNIX && !defined Q_OS_MACOS && QT_VERSION >= QT_VERSION_CHECK(5, 11, 0)
    QIcon::setFallbackSearchPaths(QIcon::fallbackSearchPaths() << "/usr/share/pixmaps");
#endif

    definirListasFiltros();

    // Comprobar actualizaciones
    // TODO: moverlo hasta después del primer evento de visualización de la ventana
    if (obtenerGestorConfiguracion().obtenerBooleano("updatenotifications")) {
        comprobarActualizaciones(true);
    }

    // Evitar que aparezcan iconos no deseados en macOS y Windows
    // (en algunos casos se reemplaza este comportamiento)
#if defined Q_OS_MACOS || defined Q_OS_WIN
    setAttribute(Qt::AA_DontShowIconsInMenus);
#endif
    // Los estilos Adwaita de Qt deberían ocultar los iconos para mantener una apariencia coherente
    if (style()->objectName() == "adwaita-dark" || style()->objectName() == "adwaita")
        setAttribute(Qt::AA_DontShowIconsInMenus);

    // Configurar el menú del Dock de macOS
    dockMenu = new QMenu();
    connect(dockMenu, &QMenu::triggered, this,
            [](QAction *triggeredAction) { GestorAcciones::accionActivada(triggeredAction); });

    actionManager.cargarListaRecientes();

#ifdef Q_OS_MACOS
    actionManager.agregarClonAccion(dockMenu, "newwindow");
    actionManager.agregarClonAccion(dockMenu, "open");
    dockMenu->setAsDockMenu();
#endif

    // Crear la barra de menús
    menuBar = actionManager.crearBarraMenu();
    connect(menuBar, &QMenuBar::triggered, this,
            [](QAction *triggeredAction) { GestorAcciones::accionActivada(triggeredAction); });

    // Establecer los ajustes propios de macOS
#ifdef COCOA_LOADED
    FuncionesCocoa::establecerPreferenciasUsuario();
#endif
#ifdef Q_OS_MACOS
    setQuitOnLastWindowClosed(obtenerGestorConfiguracion().obtenerBooleano("quitonlastwindow"));
#endif

    ocultarAccionesIncompatibles();
}

Aplicacion::~Aplicacion()
{
    dockMenu->deleteLater();
    menuBar->deleteLater();
}

bool Aplicacion::event(QEvent *event)
{
    if (event->type() == QEvent::FileOpen) {
        auto *openEvent = static_cast<QFileOpenEvent *>(event);
        abrirArchivo(obtenerVentanaPrincipal(true), openEvent->file());
    } else if (event->type() == QEvent::ApplicationStateChange) {
        auto *stateEvent = static_cast<QApplicationStateChangeEvent *>(event);
        if (stateEvent->applicationState() == Qt::ApplicationActive)
            settingsManager.cargarConfiguracion();
    }
    return QApplication::event(event);
}

void Aplicacion::abrirArchivo(VentanaPrincipal *window, const QString &file, bool resize)
{
    window->establecerInicioConImagen(resize);
    window->abrirArchivo(file);
}

void Aplicacion::abrirArchivo(const QString &file, bool resize)
{
    auto *window = aplicacionActual->obtenerVentanaPrincipal(true);

    Aplicacion::abrirArchivo(window, file, resize);
}

void Aplicacion::seleccionarArchivo(VentanaPrincipal *parent)
{
    QSettings settings;
    settings.beginGroup("recents");

    auto *fileDialog = new QFileDialog(parent, tr("Open..."));
    fileDialog->setDirectory(settings.value("lastFileDialogDir", QDir::homePath()).toString());
    fileDialog->setFileMode(QFileDialog::ExistingFiles);
    fileDialog->setNameFilters(aplicacionActual->obtenerFiltrosNombre());
    if (parent)
        fileDialog->setWindowModality(Qt::WindowModal);

    connect(fileDialog, &QFileDialog::filesSelected, fileDialog,
            [parent](const QStringList &elementoSeleccionado) {
                bool isFirstLoop = true;
                for (const auto &file : elementoSeleccionado) {
                    if (isFirstLoop && parent)
                        parent->abrirArchivo(file);
                    else
                        Aplicacion::abrirArchivo(file);

                    isFirstLoop = false;
                }

                // Establecer lastFileDialogDir
                QSettings settings;
                settings.beginGroup("recents");
                settings.setValue("lastFileDialogDir",
                                  QFileInfo(elementoSeleccionado.constFirst()).path());
            });
    fileDialog->show();
}

VentanaPrincipal *Aplicacion::nuevaVentana()
{
    auto *w = new VentanaPrincipal();
    w->show();
    w->raise();

    return w;
}

VentanaPrincipal *Aplicacion::obtenerVentanaPrincipal(bool shouldBeEmpty)
{
    // Intentar usar una de las últimas ventanas activas
    for (const auto &window : qAsConst(lastActiveWindows)) {
        if (!window)
            continue;

        if (shouldBeEmpty) {
            // La información del archivo se establece al solicitar la carga de una imagen, aunque
            // aún no se haya cargado
            if (!window->obtenerDetallesArchivoActual().isLoadRequested) {
                return window;
            }
        } else {
            return window;
        }
    }

    // Si ninguna de ellas es válida, buscar en la lista una VentanaPrincipal existente
    const auto topLevelWidgets = QApplication::topLevelWidgets();
    for (const auto &widget : topLevelWidgets) {
        if (auto *window = qobject_cast<VentanaPrincipal *>(widget)) {
            if (shouldBeEmpty) {
                if (!window->obtenerDetallesArchivoActual().isLoadRequested) {
                    return window;
                }
            } else {
                return window;
            }
        }
    }

    // Si no hay ninguna válida, crear una nueva.
    auto *window = nuevaVentana();
    return window;
}

void Aplicacion::comprobarActualizaciones(bool isStartupCheck)
{
#ifndef NINEVISOR_DISABLE_ONLINE_VERSION_CHECK
    updateChecker.comprobar(isStartupCheck);
#endif // NINEVISOR_DISABLE_ONLINE_VERSION_CHECK
}

void Aplicacion::actualizacionesComprobadas()
{
#ifndef NINEVISOR_DISABLE_ONLINE_VERSION_CHECK
    if (aboutDialog) {
        aboutDialog->establecerNumeroUltimaVersion(updateChecker.obtenerNumeroUltimaVersion());
    } else if (updateChecker.obtenerNumeroUltimaVersion() > VERSION
               && obtenerGestorConfiguracion().obtenerBooleano("updatenotifications")) {
        updateChecker.abrirDialogo();
    }
#endif // NINEVISOR_DISABLE_ONLINE_VERSION_CHECK
}

void Aplicacion::menuRecientesActualizado()
{
#ifdef COCOA_LOADED
    QStringList recentsPathList;
    for (const auto &recent : actionManager.obtenerListaRecientes()) {
        recentsPathList << recent.filePath;
    }
    FuncionesCocoa::establecerRecientesDock(recentsPathList);
#endif
}

void Aplicacion::agregarVentanaActiva(VentanaPrincipal *window)
{
    if (!window)
        return;

    if (!lastActiveWindows.isEmpty() && window == lastActiveWindows.first())
        return;

    lastActiveWindows.prepend(window);

    if (lastActiveWindows.length() > 5)
        lastActiveWindows.removeLast();
}

void Aplicacion::quitarVentanaActiva(VentanaPrincipal *window)
{
    if (!window)
        return;

    lastActiveWindows.removeAll(window);
}

void Aplicacion::abrirDialogoOpciones(QWidget *parent)
{
#ifdef Q_OS_MACOS
    // En macOS, el diálogo no debe depender de ninguna ventana
    parent = nullptr;
#endif

    if (optionsDialog) {
        optionsDialog->raise();
        optionsDialog->activateWindow();
        return;
    }

    optionsDialog = new DialogoOpciones(parent);
    optionsDialog->show();
}

void Aplicacion::abrirDialogoBienvenida(QWidget *parent)
{
#ifdef Q_OS_MACOS
    // En macOS, el diálogo no debe depender de ninguna ventana
    parent = nullptr;
#endif

    if (welcomeDialog) {
        welcomeDialog->raise();
        welcomeDialog->activateWindow();
        return;
    }

    welcomeDialog = new DialogoBienvenida(parent);
    welcomeDialog->show();
}

void Aplicacion::abrirDialogoAcercaDe(QWidget *parent)
{
#ifdef Q_OS_MACOS
    // En macOS, el diálogo no debe depender de ninguna ventana
    parent = nullptr;
#endif

    if (aboutDialog) {
        aboutDialog->raise();
        aboutDialog->activateWindow();
        return;
    }

#ifndef NINEVISOR_DISABLE_ONLINE_VERSION_CHECK
    aboutDialog = new DialogoAcercaDe(updateChecker.obtenerNumeroUltimaVersion(), parent);
#else
    aboutDialog = new DialogoAcercaDe(-1, parent);
#endif // NINEVISOR_DISABLE_ONLINE_VERSION_CHECK
    aboutDialog->show();
}

void Aplicacion::ocultarAccionesIncompatibles()
{
    // Acciones de eliminación
#if (QT_VERSION < QT_VERSION_CHECK(5, 15, 0))
    auto ocultarAccionesEliminar = [this] {
        obtenerGestorAcciones().ocultarInstanciasAccion("delete");
        obtenerGestorAcciones().ocultarInstanciasAccion("undo");

        obtenerGestorAtajos().establecerAtajosOcultos({ "delete", "undo" });
    };
#  if defined Q_OS_UNIX && !defined Q_OS_MACOS
    QProcess *testGio = new QProcess(this);
    testGio->start("gio", QStringList());
    connect(testGio, QOverload<int, QProcess::ExitStatus>::of(&QProcess::finished),
            [ocultarAccionesEliminar, testGio, this]() {
                if (testGio->error() == QProcess::FailedToStart) {
                    qInfo() << "No backup gio trash backend found";
                    ocultarAccionesEliminar();
                } else {
                    qInfo() << "Using backup gio trash backend";
                }
            });
#  elif defined Q_OS_WIN || (defined Q_OS_MACOS && !COCOA_LOADED)
    qInfo() << "Qt version too old for trash feature";
    ocultarAccionesEliminar();
#  endif
#endif
}

void Aplicacion::definirListasFiltros()
{
    const auto &byteArrayFormats = QImageReader::supportedImageFormats();

    auto filterString = tr("Supported Images") + " (";
    fileExtensionList.reserve(byteArrayFormats.size() - 1);

    const auto agregarExtension = [&](const QString &extension) {
        filterString += "*" + extension + " ";
        fileExtensionList << extension;
    };

    // Crear las listas de filtros en un único recorrido
    for (const auto &byteArray : byteArrayFormats) {
        const auto fileExtension = "." + QString::fromUtf8(byteArray);
        // Qt 5.15 parece haber añadido compatibilidad con PDF en QImageReader, pero está muy rota
        // en Nine Visor
        if (fileExtension == ".pdf")
            continue;

        agregarExtension(fileExtension);

        // Registrar extensiones adicionales que admiten los decodificadores aunque no las anuncien
        if (fileExtension == ".jpg") {
            agregarExtension(".jpe");
            agregarExtension(".jfi");
#if QT_VERSION < QT_VERSION_CHECK(6, 8, 0)
            agregarExtension(".jfif");
#endif
        } else if (fileExtension == ".heic") {
            agregarExtension(".heics");
        } else if (fileExtension == ".heif") {
            agregarExtension(".heifs");
            agregarExtension(".hif");
        }
    }
    filterString.chop(1);
    filterString += ")";

    // Crear la lista de tipos MIME
    const auto &byteArrayMimeTypes = QImageReader::supportedMimeTypes();
    mimeTypeNameList.reserve(byteArrayMimeTypes.size() - 1);
    for (const auto &byteArray : byteArrayMimeTypes) {
        // Qt 5.15 parece haber añadido compatibilidad con PDF en QImageReader, pero está muy rota
        // en Nine Visor
        const QString mime = QString::fromUtf8(byteArray);
        if (mime == "application/pdf")
            continue;

        mimeTypeNameList << mime;
    }

    // Crear la lista de filtros por nombre para los diálogos de archivos
    nameFilterList << filterString;
    nameFilterList << tr("All Files") + " (*)";
}

void Aplicacion::asegurarFuenteCargada(const QString &path)
{
    if (loadedFontPaths.contains(path))
        return;

    QFontDatabase::addApplicationFont(path);
    loadedFontPaths.insert(path);
}

QIcon Aplicacion::iconoDesdeFuente(const QString &fontFamily, const QChar &codePoint,
                                   const int pixelSize, const qreal pixelRatio)
{
    const int scaledPixelSize = qRound(pixelSize * pixelRatio);

    QFont font(fontFamily);
    font.setPixelSize(pixelSize);

    QPixmap pixmap(scaledPixelSize, scaledPixelSize);
    pixmap.fill(Qt::transparent);
    pixmap.setDevicePixelRatio(pixelRatio);

    QPainter painter(&pixmap);
    painter.setFont(font);
    painter.setPen(QApplication::palette().color(QPalette::WindowText));
    painter.drawText(pixmap.rect(), codePoint);

    return QIcon(pixmap);
}

qreal Aplicacion::obtenerLuminosidadPercibida(const QColor &color)
{
    return (color.red() * 0.299 + color.green() * 0.587 + color.blue() * 0.114) / 255.0;
}
