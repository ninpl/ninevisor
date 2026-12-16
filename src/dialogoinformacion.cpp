#include "dialogoinformacion.h"
#include "ui_dialogoinformacion.h"
#include <QDateTime>
#include <QMimeDatabase>
#include <QTimer>

static int calcularMaximoComunDivisor(int a, int b)
{
    return (b == 0) ? a : calcularMaximoComunDivisor(b, a % b);
}

DialogoInformacion::DialogoInformacion(QWidget *parent)
    : QDialog(parent), ui(new Ui::DialogoInformacion)
{
    ui->setupUi(this);
    setWindowFlags(windowFlags() & (~Qt::WindowContextHelpButtonHint | Qt::CustomizeWindowHint));

    width = 0;
    height = 0;
    frameCount = 0;
}

DialogoInformacion::~DialogoInformacion()
{
    delete ui;
}

void DialogoInformacion::establecerInformacion(const QFileInfo &value, const int &value2,
                                               const int &value3, const int &value4)
{
    selectedFileInfo = value;
    width = value2;
    height = value3;
    frameCount = value4;

    // Si el diálogo está visible, acabamos de navegar a otra imagen. En vez de ejecutar
    // actualizarInformacion de inmediato, añadirla a la cola de eventos. Esto evita un posible
    // retraso (posiblemente específico de Windows) al llamar a adjustSize si la fuente contiene
    // ciertos caracteres (por ejemplo, chinos) la primera vez que se usan. Al menos en Windows,
    // aplazar el trabajo hasta el siguiente ciclo de eventos permite que la ventana principal se
    // repinte antes y mejora la respuesta percibida. Sin embargo, si el diálogo no está visible,
    // estamos preparando su presentación para una imagen que ya está abierta. En ese caso no hay
    // prisa por repintar la ventana principal, y debemos procesar aquí las actualizaciones de forma
    // síncrona para evitar que quien llama muestre el diálogo antes de que esté listo y aparezca
    // información antigua o texto provisional.
    if (isVisible())
        QTimer::singleShot(0, this, &DialogoInformacion::actualizarInformacion);
    else
        actualizarInformacion();
}

void DialogoInformacion::actualizarInformacion()
{
    QLocale locale = QLocale::system();
    QMimeDatabase mimedb;
    QMimeType mime = mimedb.mimeTypeForFile(selectedFileInfo.absoluteFilePath(),
                                            QMimeDatabase::MatchContent);
    // Calcular los megapíxeles y redondearlos a una décima
    const double megapixels =
            static_cast<double>(
                    qRound(((static_cast<double>((width * height)))) / 1000000 * 10 + 0.5))
            / 10;

    ui->nameLabel->setText(selectedFileInfo.fileName());
    ui->typeLabel->setText(mime.name());
    ui->locationLabel->setText(selectedFileInfo.path());
    ui->sizeLabel->setText(tr("%1 (%2 bytes)")
                                   .arg(formatearBytes(selectedFileInfo.size()),
                                        locale.toString(selectedFileInfo.size())));
    ui->modifiedLabel->setText(selectedFileInfo.lastModified().toString(locale.dateTimeFormat()));
    ui->dimensionsLabel->setText(tr("%1 x %2 (%3 MP)")
                                         .arg(QString::number(width), QString::number(height),
                                              QString::number(megapixels)));
    int gcd = calcularMaximoComunDivisor(width, height);
    if (gcd != 0)
        ui->ratioLabel->setText(QString::number(width / gcd) + ":" + QString::number(height / gcd));
    if (frameCount != 0) {
        ui->framesLabel2->show();
        ui->framesLabel->show();
        ui->framesLabel->setText(QString::number(frameCount));
    } else {
        ui->framesLabel2->hide();
        ui->framesLabel->hide();
    }
    window()->adjustSize();
}
