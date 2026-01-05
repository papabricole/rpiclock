#ifndef HACLIENT_H
#define HACLIENT_H

#include <QObject>
#include <QQmlEngine> // Needed for provider function
#include <QJSEngine>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QTimer>
#include <QMap>

// Helper class for specific sensor subscriptions
class HASubscription : public QObject {
    Q_OBJECT
    Q_PROPERTY(QString value READ value NOTIFY valueChanged)
public:
    explicit HASubscription(QObject *parent = nullptr) : QObject(parent), m_value("N/A") {}
    QString value() const { return m_value; }
    void setValue(const QString &v) { if (m_value != v) { m_value = v; emit valueChanged(); } }
signals:
    void valueChanged();
private:
    QString m_value;
};

class HAClient : public QObject {
    Q_OBJECT
public:
    // Singleton Access for C++
    static HAClient* instance(); 

    // Provider function for QML (Requirement for Qt 5.11)
    static QObject* qmlInstance(QQmlEngine *engine, QJSEngine *scriptEngine);

    Q_INVOKABLE void setConfig(const QString &url, const QString &token);
    Q_INVOKABLE HASubscription* subscribe(const QString &entityId);

private slots:
    void poll();

private:
    explicit HAClient(QObject *parent = nullptr);
    QNetworkAccessManager m_nam;
    QTimer m_timer;
    QString m_url;
    QString m_token;
    QMap<QString, HASubscription*> m_subs;
};

Q_DECLARE_METATYPE(HASubscription*)

#endif
