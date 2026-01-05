#include "haclient.h"

HAClient::HAClient(QObject *parent) : QObject(parent) {
    connect(&m_timer, &QTimer::timeout, this, &HAClient::poll);
}

HAClient* HAClient::instance() {
    static HAClient* inst = new HAClient();
    return inst;
}

// This is the bridge for Qt 5.11
QObject* HAClient::qmlInstance(QQmlEngine *engine, QJSEngine *scriptEngine) {
    Q_UNUSED(engine)
    Q_UNUSED(scriptEngine)
    
    // Ensure the C++ singleton isn't accidentally deleted by QML's garbage collector
    QQmlEngine::setObjectOwnership(instance(), QQmlEngine::CppOwnership);
    return instance();
}

void HAClient::setConfig(const QString &url, const QString &token) {
    m_url = url; 
    m_token = token;
    if (!m_timer.isActive()) m_timer.start(5000); 
}

HASubscription* HAClient::subscribe(const QString &entityId) {
    if (!m_subs.contains(entityId)) {
        m_subs.insert(entityId, new HASubscription(this));
    }
    return m_subs[entityId];
}

void HAClient::poll() {
    if (m_token.isEmpty()) return;
    QNetworkRequest req(QUrl(m_url + "/api/states"));
    req.setRawHeader("Authorization", ("Bearer " + m_token).toUtf8());
    
    QNetworkReply *reply = m_nam.get(req);
    connect(reply, &QNetworkReply::finished, [this, reply]() {
        if (reply->error() == QNetworkReply::NoError) {
            QJsonArray arr = QJsonDocument::fromJson(reply->readAll()).array();
            for (const QJsonValue &v : arr) {
                QString id = v.toObject()["entity_id"].toString();
                if (m_subs.contains(id)) 
                    m_subs[id]->setValue(v.toObject()["state"].toString());
            }
        }
        reply->deleteLater();
    });
}
