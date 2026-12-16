#include <QtTest>

#include "aplicacion.h"

class PruebasGestorAcciones : public QObject
{
    Q_OBJECT

public:
    PruebasGestorAcciones();
    ~PruebasGestorAcciones();

private slots:
    void testClonedActionsUntracked();
};

PruebasGestorAcciones::PruebasGestorAcciones() { }

PruebasGestorAcciones::~PruebasGestorAcciones() { }

void PruebasGestorAcciones::testClonedActionsUntracked()
{
    // Get initial counts of certain actions
    int fullscreenCount = aplicacionActual->obtenerGestorAcciones()
                                  .obtenerTodasLasInstanciasDeAccion("fullscreen")
                                  .length();
    int openCount = aplicacionActual->obtenerGestorAcciones()
                            .obtenerTodasLasInstanciasDeAccion("open")
                            .length();
    qDebug() << fullscreenCount;

    // Have window clone actions
    VentanaPrincipal window;
    window.show();
    // Make sure they were cloned
    QVERIFY(aplicacionActual->obtenerGestorAcciones()
                    .obtenerTodasLasInstanciasDeAccion("fullscreen")
                    .length()
            != fullscreenCount);
    QVERIFY(aplicacionActual->obtenerGestorAcciones()
                    .obtenerTodasLasInstanciasDeAccion("open")
                    .length()
            != openCount);
    // Untrack them
    window.close();

    // Make sure the count has not changed from the initial
    QCOMPARE(aplicacionActual->obtenerGestorAcciones()
                     .obtenerTodasLasInstanciasDeAccion("fullscreen")
                     .length(),
             fullscreenCount);
    QCOMPARE(aplicacionActual->obtenerGestorAcciones()
                     .obtenerTodasLasInstanciasDeAccion("open")
                     .length(),
             openCount);
}

int main(int argc, char *argv[])
{
    Aplicacion app(argc, argv);
    PruebasGestorAcciones actionManagerTests;
    return QTest::qExec(&actionManagerTests, argc, argv);
}

#include "tst_gestoraccionestests.moc"
