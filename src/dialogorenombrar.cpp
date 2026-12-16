#include "dialogorenombrar.h"

#include <QDir>
#include <QMessageBox>

DialogoRenombrar::DialogoRenombrar(QWidget *parent, QFileInfo fileInfo) : QInputDialog(parent)
{
    setAttribute(Qt::WA_DeleteOnClose);
    setWindowFlag(Qt::WindowContextHelpButtonHint, false);

    this->fileInfo = fileInfo;

    setWindowTitle(tr("Rename..."));
    setLabelText(tr("File name:"));
    setTextValue(fileInfo.fileName());
    resize(350, height());

    connect(this, &QInputDialog::finished, this, &DialogoRenombrar::alFinalizar);
}

void DialogoRenombrar::alFinalizar(int result)
{
    if (!fileInfo.isWritable()) {
        QMessageBox::critical(this, tr("Error"),
                              tr("No se pudo renombrar %1:\nNo hay permiso de escritura o el "
                                 "archivo es de solo lectura.")
                                      .arg(fileInfo.fileName()));
        return;
    }

    if (result) {
        const auto newFileName = textValue();
        const auto newFilePath =
                QDir::cleanPath(fileInfo.absolutePath() + QDir::separator() + newFileName);

        emit listoParaRenombrarArchivo();

        if (fileInfo.absoluteFilePath() != newFilePath) {
            if (QFile::rename(fileInfo.absoluteFilePath(), newFilePath)) {
                emit nuevoArchivoPorAbrir(newFilePath);
            } else {
                QMessageBox::critical(this, tr("Error"),
                                      tr("No se pudo renombrar %1:\nComprueba que todos los "
                                         "caracteres sean válidos.")
                                              .arg(fileInfo.fileName()));
            }
        }
    }
}

void DialogoRenombrar::showEvent(QShowEvent *event)
{
    QInputDialog::showEvent(event);

    QLineEdit *lineEdit = findChild<QLineEdit *>();
    const auto &lastDot = lineEdit->text().lastIndexOf(".");
    if (lastDot != -1)
        lineEdit->setSelection(0, lastDot);
}
