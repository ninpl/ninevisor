#include "dialogoopciones.h"
#include "ui_dialogoopciones.h"
#include "aplicacion.h"
#include <QColorDialog>
#include <QPalette>
#include <QScreen>
#include <QMessageBox>
#include <QSettings>
#include <QKeySequence>

#include <QDebug>

DialogoOpciones::DialogoOpciones(QWidget *parent) : QDialog(parent), ui(new Ui::DialogoOpciones)
{
    ui->setupUi(this);

    // Establecer el texto de la tecla modificadora según la plataforma
    QString ctrlString = QKeySequence(Qt::ControlModifier).toString().remove('+');
    ui->ctrlDragCheckbox->setText(ui->ctrlDragCheckbox->text().arg(ctrlString));
    ui->ctrlDragCheckbox->setToolTip(ui->ctrlDragCheckbox->toolTip().arg(ctrlString));

    languageRestartMessageShown = false;

    setAttribute(Qt::WA_DeleteOnClose);
    setWindowFlags(windowFlags() & (~Qt::WindowContextHelpButtonHint | Qt::CustomizeWindowHint));

    resize(640, 530);

    aplicacionActual->asegurarFuenteCargada(":/fonts/MaterialIconsOutlined-Regular.otf");

    connect(ui->categoryList, &QListWidget::currentRowChanged, this,
            [this](int currentRow) { ui->stackedWidget->setCurrentIndex(currentRow); });
    connect(ui->buttonBox, &QDialogButtonBox::clicked, this, &DialogoOpciones::botonDialogoPulsado);
    connect(ui->shortcutsTable, &QTableWidget::cellDoubleClicked, this,
            &DialogoOpciones::celdaAtajoDobleClic);
    connect(ui->bgColorCheckbox, &QCheckBox::stateChanged, this,
            &DialogoOpciones::cambioEstadoCasillaColorFondo);
    connect(ui->scalingCheckbox, &QCheckBox::stateChanged, this,
            &DialogoOpciones::cambioEstadoCasillaEscalado);

    QSettings settings;

    rellenarCategorias(settings.value("optionstab", 1).toInt());
    rellenarIdiomas();

    // En macOS, el diálogo no debe depender de ninguna ventana
#ifndef Q_OS_MACOS
    setWindowModality(Qt::WindowModal);
#else
    // Cargar la geometría de la ventana
    restoreGeometry(settings.value("optionsgeometry").toByteArray());
#endif

#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    // Ocultar la detección automática del zoom con la rueda si no es compatible
    // TODO: Esto provoca un problema al guardar y cargar los ajustes
    // con distintas versiones de Qt.
    ui->scrollZoomsComboBox->removeItem(1);
#endif

    if (QOperatingSystemVersion::current()
        < QOperatingSystemVersion(QOperatingSystemVersion::MacOS, 13)) {
        setWindowTitle("Preferences");
    }

#ifdef NINEVISOR_DISABLE_ONLINE_VERSION_CHECK
    ui->updateCheckbox->hide();
#endif // NINEVISOR_DISABLE_ONLINE_VERSION_CHECK

// Ajustes específicos de cada plataforma
#ifdef Q_OS_MACOS
    ui->menubarCheckbox->hide();
#else
    ui->forceDarkModeCheckbox->hide();
    ui->hideTitlebarCheckbox->hide();
    ui->quitOnLastWindowCheckbox->hide();
#endif

// Ocultar la selección de idioma antes de Qt 5.12, que no permite incrustar las traducciones :(
#if (QT_VERSION < QT_VERSION_CHECK(5, 12, 0))
    ui->langComboBox->hide();
    ui->langComboLabel->hide();
#endif

// Ocultar la conversión del espacio de color en versiones anteriores a Qt 5.14, que añadió esta
// función.
#if (QT_VERSION < QT_VERSION_CHECK(5, 14, 0))
    ui->colorSpaceConversionComboBox->hide();
    ui->colorSpaceConversionLabel->hide();
#endif

    sincronizarConfiguracion(false, true);
    connect(ui->windowResizeComboBox, QOverload<int>::of(&QComboBox::currentIndexChanged), this,
            &DialogoOpciones::cambioIndiceListaRedimensionVentana);
    connect(ui->langComboBox, QOverload<int>::of(&QComboBox::currentIndexChanged), this,
            &DialogoOpciones::cambioIndiceListaIdioma);
    connect(ui->scrollZoomsComboBox, QOverload<int>::of(&QComboBox::currentIndexChanged), this,
            &DialogoOpciones::cambioIndiceListaZoomDesplazamiento);
    sincronizarAtajos();
    actualizarBotonesDialogo();
}

DialogoOpciones::~DialogoOpciones()
{
    delete ui;
}

void DialogoOpciones::changeEvent(QEvent *event)
{
    if (event->type() == QEvent::PaletteChange) {
        rellenarCategorias(ui->categoryList->currentRow());
    }
    QDialog::changeEvent(event);
}

void DialogoOpciones::done(int r)
{
    // Guardar la geometría de la ventana
    QSettings settings;
    settings.setValue("optionsgeometry", saveGeometry());
    settings.setValue("optionstab", ui->categoryList->currentRow());

    QDialog::done(r);
}

void DialogoOpciones::modificarConfiguracion(QString key, QVariant value)
{
    transientSettings.insert(key, value);
    actualizarBotonesDialogo();
}

void DialogoOpciones::guardarConfiguracion()
{
    QSettings settings;
    settings.beginGroup("options");

    const auto keys = transientSettings.keys();
    for (const auto &key : keys) {
        const auto &value = transientSettings[key];
        settings.setValue(key, value);
    }

    settings.endGroup();
    settings.beginGroup("shortcuts");

    const auto &shortcutsList = aplicacionActual->obtenerGestorAtajos().obtenerListaAtajos();
    for (int i = 0; i < transientShortcuts.length(); i++) {
        settings.setValue(shortcutsList.value(i).name, transientShortcuts.value(i));
    }

    aplicacionActual->obtenerGestorAtajos().actualizarAtajos();
    aplicacionActual->obtenerGestorConfiguracion().cargarConfiguracion();
}

void DialogoOpciones::sincronizarConfiguracion(bool defaults, bool makeConnections)
{
    auto &settingsManager = aplicacionActual->obtenerGestorConfiguracion();
    settingsManager.cargarConfiguracion();

    // bgcolorenabled
    sincronizarCasilla(ui->bgColorCheckbox, "bgcolorenabled", defaults, makeConnections);
    if (ui->bgColorCheckbox->isChecked())
        ui->bgColorButton->setEnabled(true);
    else
        ui->bgColorButton->setEnabled(false);
    // bgcolor
    ui->bgColorButton->setText(settingsManager.obtenerTexto("bgcolor", defaults));
    transientSettings.insert("bgcolor", ui->bgColorButton->text());
    actualizarBotonColorFondo();
    connect(ui->bgColorButton, &QPushButton::clicked, this,
            &DialogoOpciones::botonColorFondoPulsado);
    // titlebarmode
    sincronizarBotonesOpcion({ ui->titlebarRadioButton0, ui->titlebarRadioButton1,
                               ui->titlebarRadioButton2, ui->titlebarRadioButton3 },
                             "titlebarmode", defaults, makeConnections);
    // windowresizemode
    sincronizarLista(ui->windowResizeComboBox, "windowresizemode", defaults, makeConnections);
    cambioIndiceListaRedimensionVentana(ui->windowResizeComboBox->currentIndex());
    // minwindowresizedpercentage
    sincronizarSelectorNumerico(ui->minWindowResizeSpinBox, "minwindowresizedpercentage", defaults,
                                makeConnections);
    // maxwindowresizedperecentage
    sincronizarSelectorNumerico(ui->maxWindowResizeSpinBox, "maxwindowresizedpercentage", defaults,
                                makeConnections);
    // hidetitlebar
    sincronizarCasilla(ui->hideTitlebarCheckbox, "hidetitlebar", defaults, makeConnections);
    // forcedarkmode
    sincronizarCasilla(ui->forceDarkModeCheckbox, "forcedarkmode", defaults, makeConnections);
    // quitonlastwindow
    sincronizarCasilla(ui->quitOnLastWindowCheckbox, "quitonlastwindow", defaults, makeConnections);
    // ctrldragwindow
    sincronizarCasilla(ui->ctrlDragCheckbox, "ctrldragwindow", defaults, makeConnections);
    // menubarenabled
    sincronizarCasilla(ui->menubarCheckbox, "menubarenabled", defaults, makeConnections);
    // fullscreendetails
    sincronizarCasilla(ui->detailsInFullscreen, "fullscreendetails", defaults, makeConnections);
    // filteringenabled
    sincronizarCasilla(ui->filteringCheckbox, "filteringenabled", defaults, makeConnections);
    // scalingenabled
    sincronizarCasilla(ui->scalingCheckbox, "scalingenabled", defaults, makeConnections);
    ui->scalingTwoCheckbox->setEnabled(ui->scalingCheckbox->isChecked());
    // scalingtwoenabled
    sincronizarCasilla(ui->scalingTwoCheckbox, "scalingtwoenabled", defaults, makeConnections);
    // scalefactor
    sincronizarSelectorNumerico(ui->scaleFactorSpinBox, "scalefactor", defaults, makeConnections);
    // scrollzoom
    sincronizarLista(ui->scrollZoomsComboBox, "scrollzoom", defaults, makeConnections);
    // fractionalzoom
    sincronizarCasilla(ui->fractionalZoomCheckbox, "fractionalzoom", defaults, makeConnections);
    // cursorzoom
    sincronizarCasilla(ui->cursorZoomCheckbox, "cursorzoom", defaults, makeConnections);
    // cropmode
    sincronizarLista(ui->cropModeComboBox, "cropmode", defaults, makeConnections);
    // pastactualsizeenabled
    sincronizarCasilla(ui->pastActualSizeCheckbox, "pastactualsizeenabled", defaults,
                       makeConnections);
    // colorspaceconversion
    sincronizarLista(ui->colorSpaceConversionComboBox, "colorspaceconversion", defaults,
                     makeConnections);
    // language
    sincronizarDatosLista(ui->langComboBox, "language", defaults, makeConnections);
    // sortmode
    sincronizarLista(ui->sortComboBox, "sortmode", defaults, makeConnections);
    // sortdescending
    sincronizarBotonesOpcion({ ui->descendingRadioButton0, ui->descendingRadioButton1 },
                             "sortdescending", defaults, makeConnections);
    // preloadingmode
    sincronizarLista(ui->preloadingComboBox, "preloadingmode", defaults, makeConnections);
    // loopfolders
    sincronizarCasilla(ui->loopFoldersCheckbox, "loopfoldersenabled", defaults, makeConnections);
    // slideshowreversed
    sincronizarLista(ui->slideshowDirectionComboBox, "slideshowreversed", defaults,
                     makeConnections);
    // slideshowtimer
    sincronizarSelectorDecimal(ui->slideshowTimerSpinBox, "slideshowtimer", defaults,
                               makeConnections);
    // afterdelete
    sincronizarLista(ui->afterDeletionComboBox, "afterdelete", defaults, makeConnections);
    // askdelete
    sincronizarCasilla(ui->askDeleteCheckbox, "askdelete", defaults, makeConnections);
    // allowmimecontentdetection
    sincronizarCasilla(ui->mimeContentDetectionCheckbox, "allowmimecontentdetection", defaults,
                       makeConnections);
    // saverecents
    sincronizarCasilla(ui->saveRecentsCheckbox, "saverecents", defaults, makeConnections);
    // updatenotifications
    sincronizarCasilla(ui->updateCheckbox, "updatenotifications", defaults, makeConnections);
    // skiphidden
    sincronizarCasilla(ui->skipHiddenCheckbox, "skiphidden", defaults, makeConnections);
}

void DialogoOpciones::sincronizarCasilla(QCheckBox *checkbox, const QString &key, bool defaults,
                                         bool makeConnection)
{
    auto val = aplicacionActual->obtenerGestorConfiguracion().obtenerBooleano(key, defaults);
    checkbox->setChecked(val);
    transientSettings.insert(key, val);

    if (makeConnection) {
        connect(checkbox, &QCheckBox::stateChanged, this,
                [this, key](int arg1) { modificarConfiguracion(key, static_cast<bool>(arg1)); });
    }
}

void DialogoOpciones::sincronizarBotonesOpcion(QList<QRadioButton *> buttons, const QString &key,
                                               bool defaults, bool makeConnection)
{
    auto val = aplicacionActual->obtenerGestorConfiguracion().obtenerEntero(key, defaults);
    buttons.value(val)->setChecked(true);
    transientSettings.insert(key, val);

    if (makeConnection) {
        for (int i = 0; i < buttons.length(); i++) {
            connect(buttons.value(i), &QRadioButton::clicked, this,
                    [this, key, i] { modificarConfiguracion(key, i); });
        }
    }
}

void DialogoOpciones::sincronizarLista(QComboBox *comboBox, const QString &key, bool defaults,
                                       bool makeConnection)
{
    auto val = aplicacionActual->obtenerGestorConfiguracion().obtenerEntero(key, defaults);
    comboBox->setCurrentIndex(val);
    transientSettings.insert(key, val);

    if (makeConnection) {
        connect(comboBox, QOverload<int>::of(&QComboBox::currentIndexChanged), this,
                [this, key](int index) { modificarConfiguracion(key, index); });
    }
}

void DialogoOpciones::sincronizarDatosLista(QComboBox *comboBox, const QString &key, bool defaults,
                                            bool makeConnection)
{
    auto val = aplicacionActual->obtenerGestorConfiguracion().obtenerTexto(key, defaults);
    comboBox->setCurrentIndex(comboBox->findData(val));
    transientSettings.insert(key, val);

    if (makeConnection) {
        connect(comboBox, QOverload<int>::of(&QComboBox::currentIndexChanged), this,
                [this, key, comboBox](int index) {
                    Q_UNUSED(index)
                    modificarConfiguracion(key, comboBox->currentData());
                });
    }
}

void DialogoOpciones::sincronizarSelectorNumerico(QSpinBox *spinBox, const QString &key,
                                                  bool defaults, bool makeConnection)
{
    auto val = aplicacionActual->obtenerGestorConfiguracion().obtenerEntero(key, defaults);
    spinBox->setValue(val);
    transientSettings.insert(key, val);

    if (makeConnection) {
        connect(spinBox, QOverload<int>::of(&QSpinBox::valueChanged), this,
                [this, key](int arg1) { modificarConfiguracion(key, arg1); });
    }
}

void DialogoOpciones::sincronizarSelectorDecimal(QDoubleSpinBox *doubleSpinBox, const QString &key,
                                                 bool defaults, bool makeConnection)
{
    auto val = aplicacionActual->obtenerGestorConfiguracion().obtenerDecimal(key, defaults);
    doubleSpinBox->setValue(val);
    transientSettings.insert(key, val);

    if (makeConnection) {
        connect(doubleSpinBox, QOverload<double>::of(&QDoubleSpinBox::valueChanged), this,
                [this, key](double arg1) { modificarConfiguracion(key, arg1); });
    }
}

void DialogoOpciones::sincronizarAtajos(bool defaults)
{
    aplicacionActual->obtenerGestorAtajos().actualizarAtajos();

    transientShortcuts.clear();
    const auto &shortcutsList = aplicacionActual->obtenerGestorAtajos().obtenerListaAtajos();
    ui->shortcutsTable->setRowCount(shortcutsList.length());

    for (int i = 0; i < shortcutsList.length(); i++) {
        const GestorAtajos::SShortcut &shortcut = shortcutsList.value(i);

        // Añadir el atajo a la lista temporal
        if (defaults)
            transientShortcuts.append(shortcut.defaultShortcuts);
        else
            transientShortcuts.append(shortcut.shortcuts);

        // Añadir el atajo a la tabla
        auto *nameItem = new QTableWidgetItem();
        nameItem->setText(shortcut.readableName);
        ui->shortcutsTable->setItem(i, 0, nameItem);

        auto *shortcutsItem = new QTableWidgetItem();
        shortcutsItem->setText(GestorAtajos::listaTextoATextoLegible(transientShortcuts.value(i)));
        ui->shortcutsTable->setItem(i, 1, shortcutsItem);
    }
    actualizarTablaAtajos();
}

void DialogoOpciones::actualizarTablaAtajos()
{
    for (int i = 0; i < transientShortcuts.length(); i++) {
        const QStringList &shortcuts = transientShortcuts.value(i);
        ui->shortcutsTable->item(i, 1)->setText(GestorAtajos::listaTextoATextoLegible(shortcuts));
    }
    actualizarBotonesDialogo();
}

void DialogoOpciones::celdaAtajoDobleClic(int row, int column)
{
    Q_UNUSED(column)
    auto obtenerAtajoTemporal = [this](int index) { return transientShortcuts.value(index); };
    auto *shortcutDialog = new DialogoAtajos(row, obtenerAtajoTemporal, this);
    connect(shortcutDialog, &DialogoAtajos::listaAtajosCambiada, this,
            [this](int index, const QStringList &stringListShortcuts) {
                transientShortcuts.replace(index, stringListShortcuts);
                actualizarTablaAtajos();
            });
    shortcutDialog->open();
}

void DialogoOpciones::botonDialogoPulsado(QAbstractButton *button)
{
    auto role = ui->buttonBox->buttonRole(button);
    if (role == QDialogButtonBox::AcceptRole || role == QDialogButtonBox::ApplyRole) {
        guardarConfiguracion();
        if (role == QDialogButtonBox::ApplyRole)
            button->setEnabled(false);
    } else if (role == QDialogButtonBox::ResetRole) {
        sincronizarConfiguracion(true);
        sincronizarAtajos(true);
    }
}

void DialogoOpciones::actualizarBotonesDialogo()
{
    QPushButton *defaultsButton = ui->buttonBox->button(QDialogButtonBox::RestoreDefaults);
    QPushButton *applyButton = ui->buttonBox->button(QDialogButtonBox::Apply);
    defaultsButton->setEnabled(false);
    applyButton->setEnabled(false);

    // ajustes
    const QList<QString> settingKeys = transientSettings.keys();
    for (const auto &key : settingKeys) {
        const auto &transientValue = transientSettings.value(key);
        const auto &savedValue =
                aplicacionActual->obtenerGestorConfiguracion().obtenerConfiguracion(key);
        const auto &defaultValue =
                aplicacionActual->obtenerGestorConfiguracion().obtenerConfiguracion(key, true);

        if (transientValue != savedValue)
            applyButton->setEnabled(true);
        if (transientValue != defaultValue)
            defaultsButton->setEnabled(true);
    }

    // atajos
    const QList<GestorAtajos::SShortcut> &shortcutsList =
            aplicacionActual->obtenerGestorAtajos().obtenerListaAtajos();
    for (int i = 0; i < transientShortcuts.length(); i++) {
        const auto &transientValue = transientShortcuts.value(i);
        QStringList savedValue = shortcutsList.value(i).shortcuts;
        QStringList defaultValue = shortcutsList.value(i).defaultShortcuts;

        if (transientValue != savedValue)
            applyButton->setEnabled(true);
        if (transientValue != defaultValue)
            defaultsButton->setEnabled(true);
    }
}

void DialogoOpciones::botonColorFondoPulsado()
{

    auto *colorDialog = new QColorDialog(ui->bgColorButton->text(), this);
    colorDialog->setWindowModality(Qt::WindowModal);
    connect(colorDialog, &QDialog::accepted, colorDialog, [this, colorDialog] {
        auto selectedColor = colorDialog->currentColor();

        if (!selectedColor.isValid())
            return;

        modificarConfiguracion("bgcolor", selectedColor.name());
        ui->bgColorButton->setText(selectedColor.name());
        actualizarBotonColorFondo();
        colorDialog->deleteLater();
    });
    colorDialog->open();
}

void DialogoOpciones::actualizarBotonColorFondo()
{
    QPixmap newPixmap = QPixmap(32, 32);
    newPixmap.fill(ui->bgColorButton->text());
    ui->bgColorButton->setIcon(QIcon(newPixmap));
}

void DialogoOpciones::cambioEstadoCasillaColorFondo(int arg1)
{
    if (arg1 > 0)
        ui->bgColorButton->setEnabled(true);
    else
        ui->bgColorButton->setEnabled(false);

    actualizarBotonColorFondo();
}

void DialogoOpciones::cambioEstadoCasillaEscalado(int arg1)
{
    if (arg1 > 0)
        ui->scalingTwoCheckbox->setEnabled(true);
    else
        ui->scalingTwoCheckbox->setEnabled(false);
}

void DialogoOpciones::cambioIndiceListaRedimensionVentana(int index)
{
    bool enableRelatedControls = index != 0;
    ui->minWindowResizeLabel->setEnabled(enableRelatedControls);
    ui->minWindowResizeSpinBox->setEnabled(enableRelatedControls);
    ui->maxWindowResizeLabel->setEnabled(enableRelatedControls);
    ui->maxWindowResizeSpinBox->setEnabled(enableRelatedControls);
}

void DialogoOpciones::rellenarCategorias(int selectedRow)
{
    const int iconSize = 24;
    const int listRightPadding = 3;
    auto addItem = [&](const QChar &iconChar, const QString &text) {
        ui->categoryList->addItem(new QListWidgetItem(
                aplicacionActual->iconoDesdeFuente("Material Icons Outlined", iconChar, iconSize,
                                                   devicePixelRatioF()),
                text));
    };
    ui->categoryList->setIconSize(QSize(iconSize, iconSize));
    ui->categoryList->setFont(QApplication::font());
    const QString currentStyle = qApp->style()->objectName();
    if (currentStyle.compare("fusion", Qt::CaseInsensitive) == 0
        || currentStyle.compare("macos", Qt::CaseInsensitive) == 0) {
        const QColor textColor = QApplication::palette().color(QPalette::WindowText);
        QPalette palette = ui->categoryList->palette();
        palette.setColor(QPalette::HighlightedText, textColor);
        palette.setColor(QPalette::Highlight,
                         aplicacionActual->obtenerLuminosidadPercibida(textColor) > 0.5
                                 ? QColor(0, 65, 127)
                                 : QColor(75, 166, 255));
        ui->categoryList->setPalette(palette);
    }
    ui->categoryList->clear();
    addItem(u'\ue069', tr("Window"));
    addItem(u'\ue3f4', tr("Image"));
    addItem(u'\ue429', tr("Miscellaneous"));
    addItem(u'\ue312', tr("Shortcuts"));
    ui->categoryList->setCurrentRow(selectedRow);
    ui->categoryList->setFixedWidth(ui->categoryList->sizeHintForColumn(0)
                                    + ui->categoryList->frameWidth() + listRightPadding);
}

void DialogoOpciones::rellenarIdiomas()
{
    ui->langComboBox->clear();

    ui->langComboBox->addItem(tr("System Language"), "system");

    // Colocar el inglés por separado al principio porque no tiene archivo de traducción
    QLocale eng("en");
    ui->langComboBox->addItem("English (en)", "en");

    const auto entries = QDir(":/i18n/").entryList();
    for (auto entry : entries) {
        entry.remove(0, 6);
        entry.remove(entry.length() - 3, 3);
        QLocale locale(entry);

        const QString langString = locale.nativeLanguageName() + " (" + entry + ")";

        ui->langComboBox->addItem(langString, entry);
    }
}

void DialogoOpciones::cambioIndiceListaIdioma(int index)
{
    Q_UNUSED(index)
    if (!languageRestartMessageShown) {
        QMessageBox::information(this, tr("Restart Required"),
                                 tr("You must restart Nine Visor to change the language."));
        languageRestartMessageShown = true;
    }
}

void DialogoOpciones::cambioIndiceListaZoomDesplazamiento(int index)
{
    const bool zoomScrollEnabled = index != 2;
    ui->fractionalZoomCheckbox->setEnabled(zoomScrollEnabled);
}
