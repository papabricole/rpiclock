#include <QCursor>
#include <QGuiApplication>
#include <QQmlApplicationEngine>

#include "haclient.h"

int
main(int argc, char* argv[])
{
    QCoreApplication::setAttribute(Qt::AA_EnableHighDpiScaling);

    QGuiApplication app(argc, argv);
    app.setOverrideCursor(QCursor(Qt::BlankCursor));

    // This makes HASubscription* a known type to the QML engine
    qmlRegisterType<HASubscription>(); 

    // Your existing singleton registration
    qmlRegisterSingletonType<HAClient>("HomeAssistant", 1, 0, "HAClient", HAClient::qmlInstance);
    
    QQmlApplicationEngine engine;

    const QUrl url(QStringLiteral("qrc:/RpiClock.qml"));
    QObject::connect(
      &engine,
      &QQmlApplicationEngine::objectCreated,
      &app,
      [url](QObject* obj, const QUrl& objUrl) {
          if (!obj && url == objUrl)
              QCoreApplication::exit(-1);
      },
      Qt::QueuedConnection);
    engine.load(url);

    return app.exec();
}
