#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QtCore/qstringliteral.h>
#include "mediacontroller.h"
#include "evdashboardcontroller.h"
#include "serialcontroller.h"

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);
    QQmlApplicationEngine engine;

    // Register MediaController to QML
    MediaController mediaController;
    engine.rootContext()->setContextProperty("mediaController", &mediaController);

    // Register EVDashboardController to QML
    EVDashboardController evDashboardController;
    engine.rootContext()->setContextProperty("evDashboard", &evDashboardController);

    // Register SerialController to QML
    SerialController serialController;
    serialController.connectSerialPort("COM3", QSerialPort::Baud115200);
    engine.rootContext()->setContextProperty("serialController", &serialController);

    QObject::connect(&serialController, &SerialController::seatbeltStatusChanged, &evDashboardController, &EVDashboardController::updateSeatbeltWarning);
    QObject::connect(&serialController, &SerialController::lowBeamStatusChanged, &evDashboardController, &EVDashboardController::updateLowBeam);
    QObject::connect(&serialController, &SerialController::highBeamStatusChanged, &evDashboardController, &EVDashboardController::updateHighBeam);
    QObject::connect(&serialController, &SerialController::coolantErrorChanged, &evDashboardController, &EVDashboardController::updateCoolantError);
    QObject::connect(&serialController, &SerialController::gearPositionChanged, &evDashboardController, &EVDashboardController::updateCurrentGear);

    // Define QML entry point URL
    const QUrl url(QStringLiteral("qrc:/infotainment-app/Main.qml"));

    // Handle load failure
    QObject::connect(&engine, &QQmlApplicationEngine::objectCreated,
                     &app, [url](QObject *obj, const QUrl &objUrl) {
                         if (!obj && objUrl == url)
                             QCoreApplication::exit(-1);
                     }, Qt::QueuedConnection);

    // Load QML
    engine.load(url);

    return app.exec();
}
