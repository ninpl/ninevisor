#ifndef DIALOGOATAJOS_H
#define DIALOGOATAJOS_H

#include <functional>
#include <QDialog>
#include <QAbstractButton>
#include "gestoratajos.h"

namespace Ui {
class DialogoAtajos;
}

class DialogoAtajos : public QDialog
{
    Q_OBJECT

public:
    using ObtenerAtajoTemporalCallback = std::function<QStringList(int)>;

    explicit DialogoAtajos(int index,
                              const ObtenerAtajoTemporalCallback obtenerAtajoTemporal,
                              QWidget *parent = nullptr);
    ~DialogoAtajos() override;

    QString atajoYaAsignado(const QKeySequence &chosenSequence, const QString &exemptShortcut);
    void aceptarValidado();

signals:
    void listaAtajosCambiada(int index, QStringList shortcutsStringList);

private slots:
    void botonDialogoPulsado(QAbstractButton *button);

private:
    void done(int r) override;

    Ui::DialogoAtajos *ui;

    GestorAtajos::SShortcut shortcutObject;
    int index;
    ObtenerAtajoTemporalCallback obtenerAtajoTemporal;
};

#endif // DIALOGOATAJOS_H
