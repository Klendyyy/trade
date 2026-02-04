#ifndef MODELS_H
#define MODELS_H

#include <QString>
#include <QDateTime>
#include <QVector>

// OHLCV Candle data
struct Candle {
    QDateTime datetime;
    double open;
    double high;
    double low;
    double close;
    double volume;
};

// Indicator values for a single point
struct IndicatorValues {
    // RSI
    double rsi = 50.0;
    
    // MACD
    double macdLine = 0.0;
    double macdSignal = 0.0;
    double macdHistogram = 0.0;
    
    // Bollinger Bands
    double bbUpper = 0.0;
    double bbMiddle = 0.0;
    double bbLower = 0.0;
    
    // Stochastic
    double stochK = 50.0;
    double stochD = 50.0;
    
    // ADX
    double adx = 0.0;
    double plusDI = 0.0;
    double minusDI = 0.0;
    
    // SuperTrend
    double superTrend = 0.0;
    bool superTrendBullish = true;
    
    // Parabolic SAR
    double psar = 0.0;
    bool psarBullish = true;
    
    // Moving Averages
    double ema50 = 0.0;
    double sma5 = 0.0;
    double sma13 = 0.0;
    
    // ATR
    double atr = 0.0;
    
    // Current price
    double price = 0.0;
};

// Signal types
enum class SignalType {
    CALL,
    PUT,
    WAIT
};

// Signal strength
enum class SignalStrength {
    STRONG,
    MODERATE,
    WEAK,
    NONE
};

// Analysis result
struct AnalysisResult {
    SignalType signal = SignalType::WAIT;
    SignalStrength strength = SignalStrength::NONE;
    int matchPercent = 0;
    QStringList conditions;
    QString strategyName;
    QString recommendation;
};

// Strategy definition
struct Strategy {
    int id;
    QString name;
    QString winRate;
    QString timeframe;
    QString expiry;
    QStringList requiredIndicators;
};

// Available strategies
inline QVector<Strategy> getStrategies() {
    return {
        {1, "SuperTrend + ADX + RSI", "70-75%", "M5", "3-5 мин", 
         {"SuperTrend", "ADX", "RSI"}},
        {2, "RSI + Bollinger Bands + Stochastic", "60-75%", "M1-M5", "2-5 мин",
         {"RSI", "Bollinger Bands", "Stochastic"}},
        {3, "MACD + Parabolic SAR + EMA", "63-68%", "M1-M5", "5-15 мин",
         {"MACD", "Parabolic SAR", "EMA"}},
        {4, "MACD + RSI + Stochastic", "52-73%", "M15-M30", "15-30 мин",
         {"MACD", "RSI", "Stochastic"}}
    };
}

// Supported symbols
inline QStringList getSupportedSymbols() {
    return {
        "EUR/USD", "GBP/USD", "USD/JPY", "AUD/USD",
        "EUR/GBP", "GBP/JPY", "EUR/JPY", "USD/CHF",
        "BTC/USD", "ETH/USD", "XAU/USD"
    };
}

// Timeframes
inline QStringList getTimeframes() {
    return {"1min", "5min", "15min", "30min", "1h"};
}

#endif // MODELS_H
