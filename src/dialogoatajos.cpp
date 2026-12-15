#include "dialogoatajos.h"
#include "ui_dialogoatajos.h"
#include "aplicacion.h"

#include <QMessageBox>

#include <QDebug>

DialogoAtajos::DialogoAtajos(int index,
                                   ObtenerAtajoTemporalCallback obtenerAtajoTemporal,
                                   QWidget *parent)
    : QDialog(parent), ui(new Ui::DialogoAtajos)
{
    ui->setupUi(this);

    setAttribute(Qt::WA_DeleteOnClose);
    setWindowFlags(windowFlags() & (~Qt::WindowContextHelpButtonHint | Qt::CustomizeWindowHint));

    connect(ui->buttonBox, &QDialogButtonBox::clicked, this, &DialogoAtajos::botonDialogoPulsado);

    shortcutObject = aplicacionActual->obtenerGestorAtajos().obtenerListaAtajos().value(index);
    this->index = index;
    this->obtenerAtajoTemporal = obtenerAtajoTemporal;
    ui->keySequenceEdit->setKeySequence(obtenerAtajoTemporal(index).join(", "));
#if QT_VERSION >= QT_VERSION_CHECK(6, 4, 0)
    ui->keySequenceEdit->setClearButtonEnabled(true);
#endif
}

DialogoAtajos::~DialogoAtajos()
{
    delete ui;
}

void DialogoAtajos::done(int r)
{
    if (r == QDialog::Accepted) {
        return;
    }

    QDialog::done(r);
}

void DialogoAtajos::botonDialogoPulsado(QAbstractButton *button)
{
    if (ui->buttonBox->buttonRole(button) == QDialogButtonBox::AcceptRole) {
        QStringList shortcutsStringList = ui->keySequenceEdit->keySequence().toString().split(", ");
        const auto sequenceList = GestorAtajos::listaTextoAListaSecuenciasTecla(shortcutsStringList);

        for (const auto &sequence : sequenceList) {
            auto conflictingShortcut = atajoYaAsignado(sequence, shortcutObject.name);
            if (!conflictingShortcut.isEmpty()) {
                QString nativeShortcutString = sequence.toString(QKeySequence::NativeText);
                QMessageBox::warning(this, tr("Shortcut Already Used"),
                                     tr("\"%1\" is already bound to \"%2\"")
                                             .arg(nativeShortcutString, conflictingShortcut));
                return;
            }
        }

        aceptarValidado();

        emit listaAtajosCambiada(index, shortcutsStringList);
    } else if (ui->buttonBox->buttonRole(button) == QDialogButtonBox::ResetRole) {
        ui->keySequenceEdit->setKeySequence(shortcutObject.defaultShortcuts.join(", "));
    }
}

QString DialogoAtajos::atajoYaAsignado(const QKeySequence &chosenSequence,
                                               const QString &exemptShortcut)
{
    if (chosenSequence.isEmpty())
        return "";

    const auto &shortcutsList = aplicacionActual->obtenerGestorAtajos().obtenerListaAtajos();
    for (int i = 0; i < shortcutsList.length(); i++) {
        const auto &shortcut = shortcutsList.value(i);
        const auto sequenceList =
                GestorAtajos::listaTextoAListaSecuenciasTecla(obtenerAtajoTemporal(i));

        if (sequenceList.contains(chosenSequence) && shortcut.name != exemptShortcut)
            return shortcut.readableName;
    }
    return "";
}

void DialogoAtajos::aceptarValidado()
{
    QDialog::done(1);
}
