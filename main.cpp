#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QtCore/qstringliteral.h>
#include "mediacontroller.h"
#include "evdashboardcontroller.h"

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
