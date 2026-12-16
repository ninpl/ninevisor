#include "dialogoacercade.h"
#include "ui_dialogoacercade.h"

#include "aplicacion.h"

#include <QJsonDocument>

DialogoAcercaDe::DialogoAcercaDe(double givenLatestVersionNum, QWidget *parent)
    : QDialog(parent), ui(new Ui::DialogoAcercaDe)
{
    ui->setupUi(this);

    latestVersionNum = givenLatestVersionNum;

    setAttribute(Qt::WA_DeleteOnClose);
    setWindowFlags(windowFlags() & (~Qt::WindowContextHelpButtonHint | Qt::CustomizeWindowHint));

    // Modal para toda la aplicación en macOS y modal para la ventana en el resto de sistemas
#ifdef Q_OS_MACOS
    setWindowModality(Qt::ApplicationModal);
#else
    setWindowModality(Qt::WindowModal);
#endif

    // Cargar fuentes
    aplicacionActual->asegurarFuenteCargada(":/fonts/Lato-Light.ttf");
    aplicacionActual->asegurarFuenteCargada(":/fonts/Lato-Regular.ttf");

    int modifier = 0;
    // Establecer la fuente del título principal
#ifdef Q_OS_MACOS
    const QFont font1 = QFont("Lato", 96, QFont::Light);
    modifier = 4;
#else
    const QFont font1 = QFont("Lato", 72, QFont::Light);
#endif
    ui->logoLabel->setFont(font1);

    // Establecer la fuente y el texto del subtítulo
    QFont font2 = QFont("Lato", 18 + modifier);
    font2.setStyleName("Regular");
    QString subtitleText = tr("version %1").arg(QString::number(VERSION, 'f', 1));
    // Si es una compilación nocturna, mostrar su número
#ifdef NIGHTLY
    subtitleText = tr("Nightly %1").arg(QT_STRINGIFY(NIGHTLY));
#endif
    ui->subtitleLabel->setFont(font2);
    ui->subtitleLabel->setText(subtitleText);

    // Establecer la fuente y el texto de actualización
    QFont font3 = QFont("Lato", 10 + modifier);
    font3.setStyleName("Regular");
    ui->updateLabel->setFont(font3);
    ui->updateLabel->setTextInteractionFlags(Qt::TextBrowserInteraction);
    ui->updateLabel->setOpenExternalLinks(true);

    // Establecer la fuente, el texto y las propiedades de infoLabel2
    QFont font4 = QFont("Lato", 8 + modifier);
    font4.setStyleName("Regular");
    const QString labelText2 =
            tr("Built with Qt %1 (%2)<br>"
               R"(Source code available under GPLv3 on <a style="color: #03A9F4; text-decoration:none;" href="https://github.com/ninpl/ninevisor">GitHub</a><br>)"
               "Icon glyph created by Guilhem from the Noun Project<br>"
               "Copyright © %3 jurplel and qView contributors (qView base project); Nine Visor "
               "fork by ninpl")
                    .arg(QT_VERSION_STR, QSysInfo::buildCpuArchitecture(), "2018-2025");

    ui->infoLabel2->setFont(font4);
    ui->infoLabel2->setText(labelText2);

    ui->infoLabel2->setTextInteractionFlags(Qt::TextBrowserInteraction);
    ui->infoLabel2->setOpenExternalLinks(true);

#ifndef NINEVISOR_DISABLE_ONLINE_VERSION_CHECK
    if (latestVersionNum < 0.0) {
        aplicacionActual->comprobarActualizaciones(false);
        latestVersionNum = 0.0;
    }
#endif // NINEVISOR_DISABLE_ONLINE_VERSION_CHECK

    actualizarTexto();
}

DialogoAcercaDe::~DialogoAcercaDe()
{
    delete ui;
}

void DialogoAcercaDe::actualizarTexto()
{
#ifndef NINEVISOR_DISABLE_ONLINE_VERSION_CHECK
    QString actualizarTexto = tr("Checking for updates...");
    if (latestVersionNum > VERSION) {
        //: %1 es un número de versión, por ejemplo «actualización 4.0 disponible»
        actualizarTexto = tr("%1 update available").arg(QString::number(latestVersionNum, 'f', 1));
    } else if (latestVersionNum > 0.0) {
        actualizarTexto = tr("No updates available");
    } else if (latestVersionNum < 0.0) {
        actualizarTexto = tr("Error checking for updates");
    }
    actualizarTexto += +"<br>";
#else
    QString actualizarTexto = "";
#endif // NINEVISOR_DISABLE_ONLINE_VERSION_CHECK
    ui->updateLabel->setText(
            actualizarTexto
            + R"(<a style="color: #03A9F4; text-decoration:none;" href="https://github.com/ninpl/ninevisor/">github.com/ninpl/ninevisor</a>)");
}

double DialogoAcercaDe::obtenerNumeroUltimaVersion() const
{
    return latestVersionNum;
}

void DialogoAcercaDe::establecerNumeroUltimaVersion(double value)
{
    latestVersionNum = value;
    actualizarTexto();
}
