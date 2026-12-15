#ifndef DIALOGOBIENVENIDA_H
#define DIALOGOBIENVENIDA_H

#include <QDialog>

namespace Ui {
class DialogoBienvenida;
}

class DialogoBienvenida : public QDialog
{
    Q_OBJECT

public:
    explicit DialogoBienvenida(QWidget *parent = nullptr);
    ~DialogoBienvenida() override;

private:
    Ui::DialogoBienvenida *ui;
};

#endif // DIALOGOBIENVENIDA_H
