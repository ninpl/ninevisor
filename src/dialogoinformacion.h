#ifndef DIALOGOINFORMACION_H
#define DIALOGOINFORMACION_H

#include <QDialog>
#include <QFileInfo>
#include <QLocale>

namespace Ui {
class DialogoInformacion;
}

class DialogoInformacion : public QDialog
{
    Q_OBJECT

public:
    explicit DialogoInformacion(QWidget *parent = nullptr);
    ~DialogoInformacion();

    void establecerInformacion(const QFileInfo &value, const int &value2, const int &value3,
                               const int &value4);

    void actualizarInformacion();

private:
    Ui::DialogoInformacion *ui;

    QFileInfo selectedFileInfo;
    int width;
    int height;

    int frameCount;

public:
    // Si está disponible Qt 5.10, se usará la función integrada; en Qt 5.9 se usará una solución
    // propia
    static QString formatearBytes(qint64 bytes)
    {
        QString sizeString;
#if (QT_VERSION >= QT_VERSION_CHECK(5, 10, 0))
        QLocale locale;
        sizeString = locale.formattedDataSize(bytes);
#else
        double size = bytes;

        int reductionAmount = 0;
        double newSize = size / 1024;
        while (newSize > 1024) {
            newSize /= 1024;
            reductionAmount++;
            if (reductionAmount > 2)
                break;
        }

        QString unit;
        switch (reductionAmount) {
        case 0: {
            unit = " KiB";
            break;
        }
        case 1: {
            unit = " MiB";
            break;
        }
        case 2: {
            unit = " GiB";
            break;
        }
        case 3: {
            unit = " TiB";
            break;
        }
        }

        sizeString = QString::number(newSize, 'f', 2) + unit;
#endif
        return sizeString;
    }
};

#endif // DIALOGOINFORMACION_H
