#ifndef GESTORCONFIGURACION_H
#define GESTORCONFIGURACION_H

#include <QVariant>
#include <QVector>

struct DatoConfiguracion
{
    QVariant defaultValue;
    QVariant value;
};

class GestorConfiguracion : public QObject
{
    Q_OBJECT
public:
    enum class Preferencia {
        // Window settings
        BgColorEnabled = 0,
        BgColor,
        TitleBarMode,
        WindowResizeMode,
        MinWindowResizedPercentage,
        MaxWindowResizedPercentage,
        HideTitlebar,
        ForceDarkMode,
        QuitOnLastWindow,
        MenuBarEnabled,
        FullScreenDetails,
        CtrlDragWindow,
        // Image settings
        FilteringEnabled,
        ScalingEnabled,
        ScalingTwoEnabled,
        ScaleFactor,
        ScrollZoom,
        FractionalZoom,
        CursorZoom,
        CropMode,
        PastActualSizeEnabled,
        ColorSpaceConversion,
        // Miscellaneous settings
        Language,
        SortMode,
        SortDescending,
        PreloadingMode,
        LoopFoldersEnabled,
        SlideshowReversed,
        SlideshowTimer,
        AfterDelete,
        AskDelete,
        AllowMimeContentDetection,
        SaveRecents,
        UpdateNotifications,
        SkipHidden
    };
    Q_ENUM(Preferencia)

    struct DatoConfiguracion
    {
        QVariant defaultValue;
        QVariant value;
    };

    explicit GestorConfiguracion(QObject *parent = nullptr);

    QString obtenerIdiomaSistema() const;

    bool cargarTraduccion() const;

    void cargarConfiguracion();

    // String-based access (legacy)
    const QVariant obtenerConfiguracion(const QString &key, bool defaults = false) const;
    bool obtenerBooleano(const QString &key, bool defaults = false) const;
    int obtenerEntero(const QString &key, bool defaults = false) const;
    double obtenerDecimal(const QString &key, bool defaults = false) const;
    const QString obtenerTexto(const QString &key, bool defaults = false) const;
    bool esValorPredeterminado(const QString &key) const;

    // Enum-based access (optimized)
    const QVariant obtenerConfiguracion(Preferencia setting, bool defaults = false) const;
    bool obtenerBooleano(Preferencia setting, bool defaults = false) const;
    int obtenerEntero(Preferencia setting, bool defaults = false) const;
    double obtenerDecimal(Preferencia setting, bool defaults = false) const;
    const QString obtenerTexto(Preferencia setting, bool defaults = false) const;
    bool esValorPredeterminado(Preferencia setting) const;

    // Direct enum-based access to setting data
    const DatoConfiguracion &obtenerDatoConfiguracion(Preferencia setting) const;

signals:
    void configuracionActualizada();

private:
    void inicializarCacheConfiguracion();
    QVector<DatoConfiguracion> settingDataCache;
    static const QString &obtenerClavePreferencia(Preferencia setting);
};

#endif // GESTORCONFIGURACION_H
