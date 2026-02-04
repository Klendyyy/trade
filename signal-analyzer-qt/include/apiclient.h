#ifndef APICLIENT_H
#define APICLIENT_H

#include <QObject>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QTimer>
#include "models.h"

class ApiClient : public QObject
{
    Q_OBJECT

public:
    explicit ApiClient(QObject *parent = nullptr);
    ~ApiClient();

    // Set API key (Twelve Data)
    void setApiKey(const QString &key);
    
    // Fetch candle data
    void fetchCandles(const QString &symbol, const QString &interval, int outputSize = 100);
    
    // Start/stop auto-refresh
    void startAutoRefresh(int intervalMs = 60000);
    void stopAutoRefresh();
    
    // Get last fetched data
    QVector<Candle> getLastCandles() const;
    
    // Check if API key is set
    bool hasApiKey() const;

signals:
    void candlesReceived(const QVector<Candle> &candles);
    void errorOccurred(const QString &error);
    void statusChanged(const QString &status);

private slots:
    void onNetworkReply(QNetworkReply *reply);
    void onAutoRefresh();

private:
    QNetworkAccessManager *m_networkManager;
    QTimer *m_refreshTimer;
    QString m_apiKey;
    QString m_currentSymbol;
    QString m_currentInterval;
    int m_outputSize;
    QVector<Candle> m_lastCandles;
    
    QString convertSymbol(const QString &symbol) const;
    QVector<Candle> parseResponse(const QByteArray &data);
};

#endif // APICLIENT_H
