#ifndef DIALOGOOPCIONES_H
#define DIALOGOOPCIONES_H

#include "dialogoatajos.h"
#include "gestorconfiguracion.h"

#include <QDialog>
#include <QCheckBox>
#include <QRadioButton>
#include <QComboBox>
#include <QSpinBox>

namespace Ui {
class DialogoOpciones;
}

class DialogoOpciones : public QDialog
{
    Q_OBJECT

public:
    explicit DialogoOpciones(QWidget *parent = nullptr);
    ~DialogoOpciones() override;

protected:
    void changeEvent(QEvent *event) override;
    void done(int r) override;

    void modificarConfiguracion(QString key, QVariant value);
    void guardarConfiguracion();
    void sincronizarConfiguracion(bool defaults = false, bool makeConnections = false);
    void sincronizarCasilla(QCheckBox *checkbox, const QString &key, bool defaults = false,
                            bool makeConnection = false);
    void sincronizarBotonesOpcion(QList<QRadioButton *> buttons, const QString &key,
                                  bool defaults = false, bool makeConnection = false);
    void sincronizarLista(QComboBox *comboBox, const QString &key, bool defaults = false,
                          bool makeConnection = false);
    void sincronizarDatosLista(QComboBox *comboBox, const QString &key, bool defaults = false,
                               bool makeConnection = false);
    void sincronizarSelectorNumerico(QSpinBox *spinBox, const QString &key, bool defaults = false,
                                     bool makeConnection = false);
    void sincronizarSelectorDecimal(QDoubleSpinBox *doubleSpinBox, const QString &key,
                                    bool defaults = false, bool makeConnection = false);
    void sincronizarAtajos(bool defaults = false);
    void actualizarTablaAtajos();
    void actualizarBotonesDialogo();
    void botonColorFondoPulsado();
    void actualizarBotonColorFondo();
    void rellenarCategorias(int selectedRow);
    void rellenarIdiomas();

private slots:
    void celdaAtajoDobleClic(int row, int column);

    void botonDialogoPulsado(QAbstractButton *button);

    void cambioEstadoCasillaColorFondo(int arg1);

    void cambioEstadoCasillaEscalado(int arg1);

    void cambioIndiceListaRedimensionVentana(int index);

    void cambioIndiceListaIdioma(int index);

    void cambioIndiceListaZoomDesplazamiento(int index);

private:
    Ui::DialogoOpciones *ui;

    QHash<QString, QVariant> transientSettings;

    QList<QStringList> transientShortcuts;

    bool languageRestartMessageShown;
};

#endif // DIALOGOOPCIONES_H
