#ifndef GESTORATAJOS_H
#define GESTORATAJOS_H

#include <QObject>
#include <QKeySequence>

class GestorAtajos : public QObject
{
    Q_OBJECT
public:
    struct SShortcut
    {
        QString readableName;
        QString name;
        QStringList defaultShortcuts;
        QStringList shortcuts;
    };

    static QStringList vinculosTeclaAListaTexto(QKeySequence::StandardKey sequence)
    {
        const auto seqList = QKeySequence::keyBindings(sequence);
        QStringList strings;
        for (const auto &seq : seqList) {
            strings << seq.toString();
        }
        return strings;
    }

    static QList<QKeySequence> listaTextoAListaSecuenciasTecla(const QStringList &stringList)
    {

        QList<QKeySequence> keySequences;
        for (const auto &string : stringList) {
            keySequences << QKeySequence::fromString(string);
        }
        return keySequences;
    }

    static QString listaTextoATextoLegible(QStringList stringList)
    {
        return QKeySequence::fromString(stringList.join(", ")).toString(QKeySequence::NativeText);
    }

    static QStringList textoLegibleAListaTexto(QString shortcutString)
    {
        return QKeySequence::fromString(shortcutString, QKeySequence::NativeText)
                .toString()
                .split(", ");
    }

    explicit GestorAtajos(QObject *parent = nullptr);

    void actualizarAtajos();

    void ocultarAtajos();

    void establecerAtajoOculto(const QString &shortcut);

    void establecerAtajosOcultos(const QStringList &shortcuts);

    const QList<SShortcut> &obtenerListaAtajos() const { return shortcutsList; }

signals:
    void atajosActualizados();

protected:
    void inicializarListaAtajos();

private:
    QList<SShortcut> shortcutsList;

    QStringList hiddenShortcuts;
};

#endif // GESTORATAJOS_H
