#include "gestorconfiguracion.h"

#include <QSettings>
#include <QTranslator>
#include <QLocale>
#include <QCoreApplication>
#include <QDir>
#include <QMetaEnum>

#include <QDebug>

// Preferencia definition structure for initialization
struct DefinicionConfiguracion
{
    GestorConfiguracion::Preferencia setting;
    QVariant defaultValue;
    const char *key;
};

// Master list of all settings with their data and keys
static const DefinicionConfiguracion settingDefinitions[] = {
    // Window settings
    { GestorConfiguracion::Preferencia::BgColorEnabled, true, "bgcolorenabled" },
    { GestorConfiguracion::Preferencia::BgColor, "#212121", "bgcolor" },
    { GestorConfiguracion::Preferencia::TitleBarMode, 1, "titlebarmode" },
    { GestorConfiguracion::Preferencia::WindowResizeMode, 1, "windowresizemode" },
    { GestorConfiguracion::Preferencia::MinWindowResizedPercentage, 20,
      "minwindowresizedpercentage" },
    { GestorConfiguracion::Preferencia::MaxWindowResizedPercentage, 70,
      "maxwindowresizedpercentage" },
    { GestorConfiguracion::Preferencia::HideTitlebar, false, "hidetitlebar" },
    { GestorConfiguracion::Preferencia::ForceDarkMode, true, "forcedarkmode" },
    { GestorConfiguracion::Preferencia::QuitOnLastWindow, false, "quitonlastwindow" },
    { GestorConfiguracion::Preferencia::MenuBarEnabled, false, "menubarenabled" },
    { GestorConfiguracion::Preferencia::FullScreenDetails, false, "fullscreendetails" },
    { GestorConfiguracion::Preferencia::CtrlDragWindow, false, "ctrldragwindow" },
    // Image settings
    { GestorConfiguracion::Preferencia::FilteringEnabled, true, "filteringenabled" },
    { GestorConfiguracion::Preferencia::ScalingEnabled, true, "scalingenabled" },
    { GestorConfiguracion::Preferencia::ScalingTwoEnabled, true, "scalingtwoenabled" },
    { GestorConfiguracion::Preferencia::ScaleFactor, 25, "scalefactor" },
    { GestorConfiguracion::Preferencia::ScrollZoom, 1, "scrollzoom" },
    { GestorConfiguracion::Preferencia::FractionalZoom, false, "fractionalzoom" },
    { GestorConfiguracion::Preferencia::CursorZoom, true, "cursorzoom" },
    { GestorConfiguracion::Preferencia::CropMode, 0, "cropmode" },
    { GestorConfiguracion::Preferencia::PastActualSizeEnabled, true, "pastactualsizeenabled" },
    { GestorConfiguracion::Preferencia::ColorSpaceConversion, 1, "colorspaceconversion" },
    // Miscellaneous settings
    { GestorConfiguracion::Preferencia::Language, "system", "language" },
    { GestorConfiguracion::Preferencia::SortMode, 0, "sortmode" },
    { GestorConfiguracion::Preferencia::SortDescending, false, "sortdescending" },
    { GestorConfiguracion::Preferencia::PreloadingMode, 1, "preloadingmode" },
    { GestorConfiguracion::Preferencia::LoopFoldersEnabled, true, "loopfoldersenabled" },
    { GestorConfiguracion::Preferencia::SlideshowReversed, false, "slideshowreversed" },
    { GestorConfiguracion::Preferencia::SlideshowTimer, 5, "slideshowtimer" },
    { GestorConfiguracion::Preferencia::AfterDelete, 2, "afterdelete" },
    { GestorConfiguracion::Preferencia::AskDelete, true, "askdelete" },
    { GestorConfiguracion::Preferencia::AllowMimeContentDetection, false,
      "allowmimecontentdetection" },
    { GestorConfiguracion::Preferencia::SaveRecents, true, "saverecents" },
    { GestorConfiguracion::Preferencia::UpdateNotifications, false, "updatenotifications" },
    { GestorConfiguracion::Preferencia::SkipHidden, true, "skiphidden" }
};

// settingKeys is a file-static variable, it doesn't need to be a member
static QVector<QString> settingKeys;

GestorConfiguracion::GestorConfiguracion(QObject *parent) : QObject(parent)
{
    inicializarCacheConfiguracion();
    cargarConfiguracion();
    cargarTraduccion();
}

QString GestorConfiguracion::obtenerIdiomaSistema() const
{
    auto entries = QDir(":/i18n/").entryList();
    entries.prepend("ninevisor_en.ts");
    const auto centries = entries;

    const auto languages = QLocale::system().uiLanguages();
    for (auto language : languages) {
        language.replace('-', '_');
        const auto countryless = language.left(2);

        for (auto entry : centries) {
            entry.remove(0, 10);
            entry.remove(entry.length() - 3, 3);

            if (entry == language)
                return language;

            if (entry == countryless)
                return countryless;
        }
    }
    return "en";
}

bool GestorConfiguracion::cargarTraduccion() const
{
    QString lang = obtenerTexto("language");
    if (lang == "system")
        lang = obtenerIdiomaSistema();

    if (lang == "en")
        return true;

    QTranslator *translator = new QTranslator();
    bool success = translator->load("ninevisor_" + lang + ".qm", QLatin1String(":/i18n"));
    if (success) {
        qInfo() << "Loaded translation" << lang;
        QCoreApplication::installTranslator(translator);
    }
    return success;
}

void GestorConfiguracion::cargarConfiguracion()
{
    QSettings settings;
    settings.beginGroup("options");
    bool changed = false;

    // Get the meta enum for Preferencia
    QMetaEnum metaEnum = QMetaEnum::fromType<Preferencia>();
    Q_ASSERT(metaEnum.keyCount() == settingDataCache.size());

    // Loop through all enum values and load from file
    for (int i = 0; i < metaEnum.keyCount(); ++i) {
        Preferencia setting = static_cast<Preferencia>(metaEnum.value(i));
        DatoConfiguracion &data = settingDataCache[i];
        const QString &key = obtenerClavePreferencia(setting);

        QVariant newValue = settings.value(key, data.defaultValue);
        if (data.value != newValue) {
            changed = true;
            data.value = newValue;
        }
    }

    if (changed)
        emit configuracionActualizada();
}

// Legacy string-based API - find setting by key and delegate to enum-based method
const QVariant GestorConfiguracion::obtenerConfiguracion(const QString &key, bool defaults) const
{
    // Find the setting enum that matches this key
    for (const auto &def : settingDefinitions) {
        if (QString(def.key) == key) {
            return obtenerConfiguracion(def.setting, defaults);
        }
    }

    qWarning() << "Error: Invalid settings key: " + key;
    return QVariant();
}

bool GestorConfiguracion::obtenerBooleano(const QString &key, bool defaults) const
{
    auto value = obtenerConfiguracion(key, defaults);
    if (value.canConvert<bool>())
        return value.toBool();
    return false;
}

int GestorConfiguracion::obtenerEntero(const QString &key, bool defaults) const
{
    auto value = obtenerConfiguracion(key, defaults);
    if (value.canConvert<int>())
        return value.toInt();
    return 0;
}

double GestorConfiguracion::obtenerDecimal(const QString &key, bool defaults) const
{
    auto value = obtenerConfiguracion(key, defaults);
    if (value.canConvert<double>())
        return value.toDouble();
    return 0.0;
}

const QString GestorConfiguracion::obtenerTexto(const QString &key, bool defaults) const
{
    auto value = obtenerConfiguracion(key, defaults);
    if (value.canConvert<QString>())
        return value.toString();
    return "";
}

bool GestorConfiguracion::esValorPredeterminado(const QString &key) const
{
    // Find the setting enum that matches this key
    for (const auto &def : settingDefinitions) {
        if (QString(def.key) == key) {
            return esValorPredeterminado(def.setting);
        }
    }
    return true; // Unknown keys are considered "default"
}

// Enum-based access methods
const GestorConfiguracion::DatoConfiguracion &
GestorConfiguracion::obtenerDatoConfiguracion(Preferencia setting) const
{
    const int index = static_cast<int>(setting);
    Q_ASSERT(index >= 0 && index < settingDataCache.size());
    return settingDataCache[index];
}

const QString &GestorConfiguracion::obtenerClavePreferencia(Preferencia setting)
{
    static const QString empty;
    int index = static_cast<int>(setting);
    if (index >= 0 && index < settingKeys.size()) {
        return settingKeys[index];
    }
    return empty;
}

const QVariant GestorConfiguracion::obtenerConfiguracion(Preferencia setting, bool defaults) const
{
    const DatoConfiguracion &data = obtenerDatoConfiguracion(setting);
    if (!defaults && !data.value.isNull())
        return data.value;
    return data.defaultValue;
}

bool GestorConfiguracion::obtenerBooleano(Preferencia setting, bool defaults) const
{
    auto value = obtenerConfiguracion(setting, defaults);
    if (value.canConvert<bool>())
        return value.toBool();
    return false;
}

int GestorConfiguracion::obtenerEntero(Preferencia setting, bool defaults) const
{
    auto value = obtenerConfiguracion(setting, defaults);
    if (value.canConvert<int>())
        return value.toInt();
    return 0;
}

double GestorConfiguracion::obtenerDecimal(Preferencia setting, bool defaults) const
{
    auto value = obtenerConfiguracion(setting, defaults);
    if (value.canConvert<double>())
        return value.toDouble();
    return 0.0;
}

const QString GestorConfiguracion::obtenerTexto(Preferencia setting, bool defaults) const
{
    auto value = obtenerConfiguracion(setting, defaults);
    if (value.canConvert<QString>())
        return value.toString();
    return "";
}

bool GestorConfiguracion::esValorPredeterminado(Preferencia setting) const
{
    const DatoConfiguracion &data = obtenerDatoConfiguracion(setting);
    return data.value.isNull() || data.value == data.defaultValue;
}

void GestorConfiguracion::inicializarCacheConfiguracion()
{
    QMetaEnum metaEnum = QMetaEnum::fromType<GestorConfiguracion::Preferencia>();
    int enumCount = metaEnum.keyCount();

    settingDataCache.resize(enumCount);
    settingKeys.resize(enumCount);

    // Fill vectors based on definitions
    for (const auto &def : settingDefinitions) {
        int index = static_cast<int>(def.setting);
        settingDataCache[index] = { def.defaultValue, { } };
        settingKeys[index] = def.key;
    }
}
