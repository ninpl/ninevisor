#include "dialogobienvenida.h"
#include "ui_dialogobienvenida.h"

#include "aplicacion.h"

#include <QSettings>

DialogoBienvenida::DialogoBienvenida(QWidget *parent) : QDialog(parent), ui(new Ui::DialogoBienvenida)
{
    ui->setupUi(this);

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
    const QFont font1 = QFont("Lato", 72, QFont::Light);
    modifier = 4;
#else
    QFont font1 = QFont("Lato", 54, QFont::Light);
#endif
    ui->logoLabel->setFont(font1);

    // Establecer la fuente y el texto del subtítulo
    QFont font2 = QFont("Lato", 14 + modifier);
    font2.setStyleName("Regular");
    const QString subtitleText =
            tr("Thank you for downloading Nine Visor.<br>Here's a few tips to get you started:");
    ui->subtitleLabel->setFont(font2);
    ui->subtitleLabel->setText(subtitleText);

    // set info font & text
    QFont font3 = QFont("Lato", 12 + modifier);
    font3.setStyleName("Regular");
    const QString actualizarTexto = tr("<ul><li>Right click to access the main menu</li><li>Drag the "
                                  "image to reposition it</li><li>Scroll to zoom in and "
                                  "out</li><li>Use arrow keys to switch files</li></ul>");
    ui->infoLabel->setFont(font3);
    ui->infoLabel->setText(actualizarTexto);

    ui->infoLabel->setTextInteractionFlags(Qt::TextBrowserInteraction);
    ui->infoLabel->setOpenExternalLinks(true);

#ifdef NINEVISOR_DISABLE_ONLINE_VERSION_CHECK
    ui->updateCheckBox->hide();
#else
    ui->updateCheckBox->setChecked(aplicacionActual->obtenerGestorConfiguracion().obtenerBooleano("updatenotifications"));
    connect(ui->updateCheckBox, &QCheckBox::stateChanged, aplicacionActual, [](int state) {
        QSettings settings;
        settings.beginGroup("options");
        settings.setValue("updatenotifications", state > 0);
        aplicacionActual->obtenerGestorConfiguracion().cargarConfiguracion();
    });
#endif // NINEVISOR_DISABLE_ONLINE_VERSION_CHECK
}

DialogoBienvenida::~DialogoBienvenida()
{
    delete ui;
}
