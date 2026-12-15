#ifndef DIALOGOACERCADE_H
#define DIALOGOACERCADE_H

#include <QDialog>
#include <QtNetwork>

namespace Ui {
class DialogoAcercaDe;
}

class DialogoAcercaDe : public QDialog
{
    Q_OBJECT

public:
    explicit DialogoAcercaDe(double latestVersionNum = -1.0, QWidget *parent = nullptr);
    ~DialogoAcercaDe() override;

    void actualizarTexto();

    double obtenerNumeroUltimaVersion() const;
    void establecerNumeroUltimaVersion(double value);

private:
    Ui::DialogoAcercaDe *ui;

    double latestVersionNum;
};

#endif // DIALOGOACERCADE_H
