#include "apiclient.h"
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QUrlQuery>
#include <QDebug>

ApiClient::ApiClient(QObject *parent)
    : QObject(parent)
    , m_networkManager(new QNetworkAccessManager(this))
    , m_refreshTimer(new QTimer(this))
    , m_outputSize(100)
{
    connect(m_networkManager, &QNetworkAccessManager::finished,
            this, &ApiClient::onNetworkReply);
    connect(m_refreshTimer, &QTimer::timeout,
            this, &ApiClient::onAutoRefresh);
}

ApiClient::~ApiClient()
{
    stopAutoRefresh();
}

void ApiClient::setApiKey(const QString &key)
{
    m_apiKey = key;
}

bool ApiClient::hasApiKey() const
{
    return !m_apiKey.isEmpty();
}

QString ApiClient::convertSymbol(const QString &symbol) const
{
    // Convert from display format to API format
    QString s = symbol;
    s.replace("/", "");
    
    // For crypto pairs
    if (s.startsWith("BTC") || s.startsWith("ETH")) {
        return s;
    }
    
    // For forex, add slash back for Twelve Data
    if (symbol.contains("/")) {
        QString result = symbol;
        result.remove("/");
        return result;
    }
    
    return s;
}

void ApiClient::fetchCandles(const QString &symbol, const QString &interval, int outputSize)
{
    if (m_apiKey.isEmpty()) {
        emit errorOccurred("API ключ не установлен. Получите бесплатный ключ на twelvedata.com");
        return;
    }
    
    m_currentSymbol = symbol;
    m_currentInterval = interval;
    m_outputSize = outputSize;
    
    emit statusChanged("Загрузка данных для " + symbol + "...");
    
    // Build URL for Twelve Data API
    QUrl url("https://api.twelvedata.com/time_series");
    QUrlQuery query;
    query.addQueryItem("symbol", convertSymbol(symbol));
    query.addQueryItem("interval", interval);
    query.addQueryItem("outputsize", QString::number(outputSize));
    query.addQueryItem("apikey", m_apiKey);
    url.setQuery(query);
    
    QNetworkRequest request(url);
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    
    m_networkManager->get(request);
}

void ApiClient::onNetworkReply(QNetworkReply *reply)
{
    reply->deleteLater();
    
    if (reply->error() != QNetworkReply::NoError) {
        emit errorOccurred("Ошибка сети: " + reply->errorString());
        return;
    }
    
    QByteArray data = reply->readAll();
    QVector<Candle> candles = parseResponse(data);
    
    if (candles.isEmpty()) {
        // Check for API error message
        QJsonDocument doc = QJsonDocument::fromJson(data);
        if (doc.isObject()) {
            QJsonObject obj = doc.object();
            if (obj.contains("message")) {
                emit errorOccurred("API ошибка: " + obj["message"].toString());
                return;
            }
        }
        emit errorOccurred("Не удалось получить данные");
        return;
    }
    
    m_lastCandles = candles;
    emit candlesReceived(candles);
    emit statusChanged("Данные получены: " + QString::number(candles.size()) + " свечей");
}

QVector<Candle> ApiClient::parseResponse(const QByteArray &data)
{
    QVector<Candle> candles;
    
    QJsonDocument doc = QJsonDocument::fromJson(data);
    if (!doc.isObject()) {
        return candles;
    }
    
    QJsonObject root = doc.object();
    
    // Check for error
    if (root.contains("status") && root["status"].toString() == "error") {
        return candles;
    }
    
    // Parse values array
    if (!root.contains("values")) {
        return candles;
    }
    
    QJsonArray values = root["values"].toArray();
    
    for (const QJsonValue &val : values) {
        QJsonObject obj = val.toObject();
        
        Candle candle;
        candle.datetime = QDateTime::fromString(obj["datetime"].toString(), "yyyy-MM-dd hh:mm:ss");
        if (!candle.datetime.isValid()) {
            candle.datetime = QDateTime::fromString(obj["datetime"].toString(), "yyyy-MM-dd");
        }
        candle.open = obj["open"].toString().toDouble();
        candle.high = obj["high"].toString().toDouble();
        candle.low = obj["low"].toString().toDouble();
        candle.close = obj["close"].toString().toDouble();
        candle.volume = obj["volume"].toString().toDouble();
        
        candles.append(candle);
    }
    
    // Reverse to have oldest first
    std::reverse(candles.begin(), candles.end());
    
    return candles;
}

void ApiClient::startAutoRefresh(int intervalMs)
{
    m_refreshTimer->start(intervalMs);
}

void ApiClient::stopAutoRefresh()
{
    m_refreshTimer->stop();
}

void ApiClient::onAutoRefresh()
{
    if (!m_currentSymbol.isEmpty() && !m_currentInterval.isEmpty()) {
        fetchCandles(m_currentSymbol, m_currentInterval, m_outputSize);
    }
}

QVector<Candle> ApiClient::getLastCandles() const
{
    return m_lastCandles;
}
