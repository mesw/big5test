#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQuickStyle>
#include "QuestionModel.h"
#include "TestController.h"

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    QCoreApplication::setOrganizationName("Big5Org");
    QCoreApplication::setApplicationName("Big5Wasm");

    QQuickStyle::setStyle("Material");

    // Register our C++ classes to QML
    qmlRegisterType<QuestionModel>("Big5App", 1, 0, "QuestionModel");
    qmlRegisterType<TestController>("Big5App", 1, 0, "TestController");

    QQmlApplicationEngine engine;
    using namespace Qt::StringLiterals;
    const QUrl url(u"qrc:/qt/qml/Big5App/qml/Main.qml"_s);
    QObject::connect(
        &engine,
        &QQmlApplicationEngine::objectCreationFailed,
        &app,
        []() { QCoreApplication::exit(-1); },
        Qt::QueuedConnection);
    engine.load(url);

    return app.exec();
}
