#ifndef DIALOGORENOMBRAR_H
#define DIALOGORENOMBRAR_H

#include <QInputDialog>
#include <QFileInfo>

class DialogoRenombrar : public QInputDialog
{
    Q_OBJECT
public:
    DialogoRenombrar(QWidget *parent, QFileInfo fileInfo);

    void alFinalizar(int result);

signals:
    void nuevoArchivoPorAbrir(const QString &filePath);
    void listoParaRenombrarArchivo();

protected:
    void showEvent(QShowEvent *event) override;

private:
    QFileInfo fileInfo;
};

#endif // DIALOGORENOMBRAR_H
