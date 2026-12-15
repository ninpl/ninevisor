#ifndef VERIFICADORACTUALIZACIONES_H
#define VERIFICADORACTUALIZACIONES_H

#include <QtNetwork>

class VerificadorActualizaciones : public QObject
{
    Q_OBJECT
public:
    explicit VerificadorActualizaciones(QObject *parent = nullptr);

    void comprobar(bool isStartupCheck);

    void abrirDialogo();

    double obtenerNumeroUltimaVersion() const { return latestVersionNum; }

signals:
    void actualizacionesComprobadas();

protected:
    void enviarSolicitud(const QUrl &url);

    void leerRespuesta(QNetworkReply *reply);

    QDateTime obtenerHoraUltimaComprobacion() const;

    void establecerHoraUltimaComprobacion(QDateTime value);

private:
    const QString UPDATE_URL = "https://api.github.com/repos/ninpl/ninevisor/releases";
    const QString DOWNLOAD_URL = "https://github.com/ninpl/ninevisor/releases";
    // If update checking is enabled, this rate limits the auto-comprobar that happens at startup
    const int STARTUP_CHECK_INTERVAL_HOURS = 4;

    double latestVersionNum;

    QString changelog;

    QDateTime releaseDate;

    QNetworkAccessManager netAccessManager;
};

#endif // VERIFICADORACTUALIZACIONES_H
