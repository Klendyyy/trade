#include "analyzer.h"
#include <algorithm>

Analyzer::Analyzer() {}

AnalysisResult Analyzer::analyze(const IndicatorValues &values, int strategyId)
{
    switch (strategyId) {
        case 1: return analyzeStrategy1(values);
        case 2: return analyzeStrategy2(values);
        case 3: return analyzeStrategy3(values);
        case 4: return analyzeStrategy4(values);
        default: return analyzeStrategy1(values);
    }
}

AnalysisResult Analyzer::analyzeAll(const IndicatorValues &values)
{
    QVector<AnalysisResult> results;
    
    for (int i = 1; i <= 4; ++i) {
        results.append(analyze(values, i));
    }
    
    // Find the strongest signal
    AnalysisResult best;
    best.matchPercent = 0;
    
    for (const auto &r : results) {
        if (r.signal != SignalType::WAIT && r.matchPercent > best.matchPercent) {
            best = r;
        }
    }
    
    // If no signal found, return WAIT
    if (best.matchPercent == 0) {
        best.signal = SignalType::WAIT;
        best.strength = SignalStrength::NONE;
        best.recommendation = "Нет чёткого сигнала. Ожидайте.";
    }
    
    return best;
}

AnalysisResult Analyzer::createResult(int callScore, int putScore, int totalConditions,
                                       const QStringList &callConditions,
                                       const QStringList &putConditions,
                                       const QString &strategyName)
{
    AnalysisResult result;
    result.strategyName = strategyName;
    
    int callPercent = (callScore * 100) / totalConditions;
    int putPercent = (putScore * 100) / totalConditions;
    
    if (callPercent >= 75) {
        result.signal = SignalType::CALL;
        result.strength = SignalStrength::STRONG;
        result.matchPercent = callPercent;
        result.conditions = callConditions;
        result.recommendation = "🟢 СИЛЬНЫЙ СИГНАЛ CALL (вверх)";
    } else if (putPercent >= 75) {
        result.signal = SignalType::PUT;
        result.strength = SignalStrength::STRONG;
        result.matchPercent = putPercent;
        result.conditions = putConditions;
        result.recommendation = "🔴 СИЛЬНЫЙ СИГНАЛ PUT (вниз)";
    } else if (callPercent >= 50 && callPercent > putPercent) {
        result.signal = SignalType::CALL;
        result.strength = SignalStrength::MODERATE;
        result.matchPercent = callPercent;
        result.conditions = callConditions;
        result.recommendation = "🟡 Умеренный сигнал CALL";
    } else if (putPercent >= 50 && putPercent > callPercent) {
        result.signal = SignalType::PUT;
        result.strength = SignalStrength::MODERATE;
        result.matchPercent = putPercent;
        result.conditions = putConditions;
        result.recommendation = "🟡 Умеренный сигнал PUT";
    } else {
        result.signal = SignalType::WAIT;
        result.strength = SignalStrength::NONE;
        result.matchPercent = std::max(callPercent, putPercent);
        result.conditions = {"Недостаточно условий для входа"};
        result.recommendation = "⏳ ЖДАТЬ - нет чёткого сигнала";
    }
    
    return result;
}

// Strategy 1: SuperTrend + ADX + RSI (70-75%)
AnalysisResult Analyzer::analyzeStrategy1(const IndicatorValues &values)
{
    int callScore = 0;
    int putScore = 0;
    int totalConditions = 4;
    QStringList callConditions;
    QStringList putConditions;
    
    // SuperTrend
    if (values.superTrendBullish) {
        callScore++;
        callConditions << "✅ SuperTrend зелёный (бычий)";
    } else {
        putScore++;
        putConditions << "✅ SuperTrend красный (медвежий)";
    }
    
    // ADX > 25
    if (values.adx > 25) {
        callConditions << QString("✅ ADX = %1 (сильный тренд)").arg(values.adx, 0, 'f', 1);
        putConditions << QString("✅ ADX = %1 (сильный тренд)").arg(values.adx, 0, 'f', 1);
    } else {
        callConditions << QString("⚠️ ADX = %1 (слабый тренд, нужно >25)").arg(values.adx, 0, 'f', 1);
        putConditions << QString("⚠️ ADX = %1 (слабый тренд, нужно >25)").arg(values.adx, 0, 'f', 1);
    }
    
    // +DI vs -DI
    if (values.plusDI > values.minusDI && values.adx > 25) {
        callScore++;
        callConditions << QString("✅ +DI (%1) > -DI (%2)").arg(values.plusDI, 0, 'f', 1).arg(values.minusDI, 0, 'f', 1);
    } else if (values.minusDI > values.plusDI && values.adx > 25) {
        putScore++;
        putConditions << QString("✅ -DI (%1) > +DI (%2)").arg(values.minusDI, 0, 'f', 1).arg(values.plusDI, 0, 'f', 1);
    }
    
    // RSI
    if (values.rsi < 30) {
        callScore++;
        callConditions << QString("✅ RSI = %1 (перепродан)").arg(values.rsi, 0, 'f', 1);
    } else if (values.rsi > 70) {
        putScore++;
        putConditions << QString("✅ RSI = %1 (перекуплен)").arg(values.rsi, 0, 'f', 1);
    } else if (values.rsi < 45) {
        callConditions << QString("⚠️ RSI = %1 (умеренно низкий)").arg(values.rsi, 0, 'f', 1);
    } else if (values.rsi > 55) {
        putConditions << QString("⚠️ RSI = %1 (умеренно высокий)").arg(values.rsi, 0, 'f', 1);
    }
    
    return createResult(callScore, putScore, totalConditions, callConditions, putConditions,
                        "SuperTrend + ADX + RSI");
}

// Strategy 2: RSI + Bollinger Bands + Stochastic (60-75%)
AnalysisResult Analyzer::analyzeStrategy2(const IndicatorValues &values)
{
    int callScore = 0;
    int putScore = 0;
    int totalConditions = 3;
    QStringList callConditions;
    QStringList putConditions;
    
    // RSI oversold/overbought
    if (values.rsi < 30) {
        callScore++;
        callConditions << QString("✅ RSI = %1 (< 30 перепродан)").arg(values.rsi, 0, 'f', 1);
    } else if (values.rsi > 70) {
        putScore++;
        putConditions << QString("✅ RSI = %1 (> 70 перекуплен)").arg(values.rsi, 0, 'f', 1);
    } else {
        callConditions << QString("❌ RSI = %1 (нужно < 30)").arg(values.rsi, 0, 'f', 1);
        putConditions << QString("❌ RSI = %1 (нужно > 70)").arg(values.rsi, 0, 'f', 1);
    }
    
    // Bollinger Bands position
    double bbRange = values.bbUpper - values.bbLower;
    double pricePosition = (values.price - values.bbLower) / bbRange;
    
    if (pricePosition < 0.1) { // Near lower band
        callScore++;
        callConditions << "✅ Цена у нижней полосы BB";
    } else if (pricePosition > 0.9) { // Near upper band
        putScore++;
        putConditions << "✅ Цена у верхней полосы BB";
    } else {
        callConditions << QString("❌ Цена в середине BB (%1%)").arg(pricePosition * 100, 0, 'f', 0);
        putConditions << QString("❌ Цена в середине BB (%1%)").arg(pricePosition * 100, 0, 'f', 0);
    }
    
    // Stochastic
    if (values.stochK < 20) {
        callScore++;
        callConditions << QString("✅ Stochastic = %1 (< 20)").arg(values.stochK, 0, 'f', 1);
    } else if (values.stochK > 80) {
        putScore++;
        putConditions << QString("✅ Stochastic = %1 (> 80)").arg(values.stochK, 0, 'f', 1);
    }
    
    return createResult(callScore, putScore, totalConditions, callConditions, putConditions,
                        "RSI + Bollinger Bands + Stochastic");
}

// Strategy 3: MACD + Parabolic SAR + EMA (63-68%)
AnalysisResult Analyzer::analyzeStrategy3(const IndicatorValues &values)
{
    int callScore = 0;
    int putScore = 0;
    int totalConditions = 3;
    QStringList callConditions;
    QStringList putConditions;
    
    // Price vs EMA(50)
    if (values.price > values.ema50) {
        callScore++;
        callConditions << "✅ Цена выше EMA(50) - восходящий тренд";
    } else {
        putScore++;
        putConditions << "✅ Цена ниже EMA(50) - нисходящий тренд";
    }
    
    // Parabolic SAR
    if (values.psarBullish) {
        callScore++;
        callConditions << "✅ Parabolic SAR под ценой (бычий)";
    } else {
        putScore++;
        putConditions << "✅ Parabolic SAR над ценой (медвежий)";
    }
    
    // MACD
    if (values.macdHistogram > 0) {
        callScore++;
        callConditions << QString("✅ MACD гистограмма положительная (%1)")
                          .arg(values.macdHistogram, 0, 'f', 5);
    } else {
        putScore++;
        putConditions << QString("✅ MACD гистограмма отрицательная (%1)")
                          .arg(values.macdHistogram, 0, 'f', 5);
    }
    
    return createResult(callScore, putScore, totalConditions, callConditions, putConditions,
                        "MACD + Parabolic SAR + EMA");
}

// Strategy 4: MACD + RSI + Stochastic (52-73%)
AnalysisResult Analyzer::analyzeStrategy4(const IndicatorValues &values)
{
    int callScore = 0;
    int putScore = 0;
    int totalConditions = 3;
    QStringList callConditions;
    QStringList putConditions;
    
    // MACD crossover (using histogram as proxy)
    if (values.macdLine > values.macdSignal) {
        callScore++;
        callConditions << "✅ MACD линия выше сигнальной (бычий)";
    } else {
        putScore++;
        putConditions << "✅ MACD линия ниже сигнальной (медвежий)";
    }
    
    // RSI vs 50
    if (values.rsi > 50) {
        callScore++;
        callConditions << QString("✅ RSI = %1 (> 50)").arg(values.rsi, 0, 'f', 1);
    } else {
        putScore++;
        putConditions << QString("✅ RSI = %1 (< 50)").arg(values.rsi, 0, 'f', 1);
    }
    
    // Stochastic vs 50
    if (values.stochK > 50) {
        callScore++;
        callConditions << QString("✅ Stochastic = %1 (> 50)").arg(values.stochK, 0, 'f', 1);
    } else {
        putScore++;
        putConditions << QString("✅ Stochastic = %1 (< 50)").arg(values.stochK, 0, 'f', 1);
    }
    
    return createResult(callScore, putScore, totalConditions, callConditions, putConditions,
                        "MACD + RSI + Stochastic");
}
