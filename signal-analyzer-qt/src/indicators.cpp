#include "indicators.h"
#include <cmath>
#include <algorithm>

Indicators::Indicators() {}

QVector<double> Indicators::getClosePrices(const QVector<Candle> &candles)
{
    QVector<double> prices;
    for (const auto &c : candles) {
        prices.append(c.close);
    }
    return prices;
}

QVector<double> Indicators::getHighPrices(const QVector<Candle> &candles)
{
    QVector<double> prices;
    for (const auto &c : candles) {
        prices.append(c.high);
    }
    return prices;
}

QVector<double> Indicators::getLowPrices(const QVector<Candle> &candles)
{
    QVector<double> prices;
    for (const auto &c : candles) {
        prices.append(c.low);
    }
    return prices;
}

double Indicators::calculateStdDev(const QVector<double> &data, int period, int index)
{
    if (index < period - 1) return 0.0;
    
    double sum = 0.0;
    for (int i = index - period + 1; i <= index; ++i) {
        sum += data[i];
    }
    double mean = sum / period;
    
    double variance = 0.0;
    for (int i = index - period + 1; i <= index; ++i) {
        variance += std::pow(data[i] - mean, 2);
    }
    
    return std::sqrt(variance / period);
}

QVector<double> Indicators::smaFromValues(const QVector<double> &values, int period)
{
    QVector<double> result(values.size(), 0.0);
    
    for (int i = period - 1; i < values.size(); ++i) {
        double sum = 0.0;
        for (int j = i - period + 1; j <= i; ++j) {
            sum += values[j];
        }
        result[i] = sum / period;
    }
    
    return result;
}

QVector<double> Indicators::emaFromValues(const QVector<double> &values, int period)
{
    QVector<double> result(values.size(), 0.0);
    
    if (values.isEmpty() || period <= 0) return result;
    
    double multiplier = 2.0 / (period + 1);
    
    // First EMA is SMA
    double sum = 0.0;
    for (int i = 0; i < period && i < values.size(); ++i) {
        sum += values[i];
    }
    result[period - 1] = sum / period;
    
    // Calculate EMA
    for (int i = period; i < values.size(); ++i) {
        result[i] = (values[i] - result[i - 1]) * multiplier + result[i - 1];
    }
    
    return result;
}

QVector<double> Indicators::calculateSMA(const QVector<Candle> &candles, int period)
{
    return smaFromValues(getClosePrices(candles), period);
}

QVector<double> Indicators::calculateEMA(const QVector<Candle> &candles, int period)
{
    return emaFromValues(getClosePrices(candles), period);
}

QVector<double> Indicators::calculateRSI(const QVector<Candle> &candles, int period)
{
    QVector<double> closes = getClosePrices(candles);
    QVector<double> rsi(closes.size(), 50.0);
    
    if (closes.size() < period + 1) return rsi;
    
    QVector<double> gains(closes.size(), 0.0);
    QVector<double> losses(closes.size(), 0.0);
    
    // Calculate gains and losses
    for (int i = 1; i < closes.size(); ++i) {
        double change = closes[i] - closes[i - 1];
        if (change > 0) {
            gains[i] = change;
        } else {
            losses[i] = std::abs(change);
        }
    }
    
    // First average
    double avgGain = 0.0, avgLoss = 0.0;
    for (int i = 1; i <= period; ++i) {
        avgGain += gains[i];
        avgLoss += losses[i];
    }
    avgGain /= period;
    avgLoss /= period;
    
    if (avgLoss == 0) {
        rsi[period] = 100.0;
    } else {
        double rs = avgGain / avgLoss;
        rsi[period] = 100.0 - (100.0 / (1.0 + rs));
    }
    
    // Smoothed RSI
    for (int i = period + 1; i < closes.size(); ++i) {
        avgGain = (avgGain * (period - 1) + gains[i]) / period;
        avgLoss = (avgLoss * (period - 1) + losses[i]) / period;
        
        if (avgLoss == 0) {
            rsi[i] = 100.0;
        } else {
            double rs = avgGain / avgLoss;
            rsi[i] = 100.0 - (100.0 / (1.0 + rs));
        }
    }
    
    return rsi;
}

Indicators::MACDResult Indicators::calculateMACD(const QVector<Candle> &candles,
                                                  int fastPeriod, int slowPeriod, int signalPeriod)
{
    MACDResult result;
    QVector<double> closes = getClosePrices(candles);
    
    result.macdLine.resize(closes.size());
    result.signalLine.resize(closes.size());
    result.histogram.resize(closes.size());
    
    QVector<double> fastEMA = emaFromValues(closes, fastPeriod);
    QVector<double> slowEMA = emaFromValues(closes, slowPeriod);
    
    // MACD Line = Fast EMA - Slow EMA
    for (int i = 0; i < closes.size(); ++i) {
        result.macdLine[i] = fastEMA[i] - slowEMA[i];
    }
    
    // Signal Line = EMA of MACD Line
    result.signalLine = emaFromValues(result.macdLine, signalPeriod);
    
    // Histogram = MACD Line - Signal Line
    for (int i = 0; i < closes.size(); ++i) {
        result.histogram[i] = result.macdLine[i] - result.signalLine[i];
    }
    
    return result;
}

Indicators::BollingerResult Indicators::calculateBollingerBands(const QVector<Candle> &candles,
                                                                 int period, double stdDev)
{
    BollingerResult result;
    QVector<double> closes = getClosePrices(candles);
    
    result.upper.resize(closes.size());
    result.middle.resize(closes.size());
    result.lower.resize(closes.size());
    
    result.middle = smaFromValues(closes, period);
    
    for (int i = period - 1; i < closes.size(); ++i) {
        double sd = calculateStdDev(closes, period, i);
        result.upper[i] = result.middle[i] + stdDev * sd;
        result.lower[i] = result.middle[i] - stdDev * sd;
    }
    
    return result;
}

Indicators::StochasticResult Indicators::calculateStochastic(const QVector<Candle> &candles,
                                                              int kPeriod, int dPeriod, int slowing)
{
    StochasticResult result;
    QVector<double> highs = getHighPrices(candles);
    QVector<double> lows = getLowPrices(candles);
    QVector<double> closes = getClosePrices(candles);
    
    result.k.resize(closes.size(), 50.0);
    result.d.resize(closes.size(), 50.0);
    
    QVector<double> rawK(closes.size(), 50.0);
    
    // Calculate raw %K
    for (int i = kPeriod - 1; i < closes.size(); ++i) {
        double highestHigh = highs[i];
        double lowestLow = lows[i];
        
        for (int j = i - kPeriod + 1; j <= i; ++j) {
            highestHigh = std::max(highestHigh, highs[j]);
            lowestLow = std::min(lowestLow, lows[j]);
        }
        
        if (highestHigh != lowestLow) {
            rawK[i] = 100.0 * (closes[i] - lowestLow) / (highestHigh - lowestLow);
        }
    }
    
    // Apply slowing (SMA of raw %K)
    result.k = smaFromValues(rawK, slowing);
    
    // %D is SMA of %K
    result.d = smaFromValues(result.k, dPeriod);
    
    return result;
}

QVector<double> Indicators::calculateATR(const QVector<Candle> &candles, int period)
{
    QVector<double> atr(candles.size(), 0.0);
    
    if (candles.size() < 2) return atr;
    
    QVector<double> tr(candles.size(), 0.0);
    
    // True Range
    tr[0] = candles[0].high - candles[0].low;
    for (int i = 1; i < candles.size(); ++i) {
        double hl = candles[i].high - candles[i].low;
        double hpc = std::abs(candles[i].high - candles[i - 1].close);
        double lpc = std::abs(candles[i].low - candles[i - 1].close);
        tr[i] = std::max({hl, hpc, lpc});
    }
    
    // First ATR is simple average
    double sum = 0.0;
    for (int i = 0; i < period && i < candles.size(); ++i) {
        sum += tr[i];
    }
    atr[period - 1] = sum / period;
    
    // Smoothed ATR
    for (int i = period; i < candles.size(); ++i) {
        atr[i] = (atr[i - 1] * (period - 1) + tr[i]) / period;
    }
    
    return atr;
}

Indicators::ADXResult Indicators::calculateADX(const QVector<Candle> &candles, int period)
{
    ADXResult result;
    result.adx.resize(candles.size(), 0.0);
    result.plusDI.resize(candles.size(), 0.0);
    result.minusDI.resize(candles.size(), 0.0);
    
    if (candles.size() < period + 1) return result;
    
    QVector<double> tr(candles.size(), 0.0);
    QVector<double> plusDM(candles.size(), 0.0);
    QVector<double> minusDM(candles.size(), 0.0);
    
    // Calculate TR, +DM, -DM
    for (int i = 1; i < candles.size(); ++i) {
        double hl = candles[i].high - candles[i].low;
        double hpc = std::abs(candles[i].high - candles[i - 1].close);
        double lpc = std::abs(candles[i].low - candles[i - 1].close);
        tr[i] = std::max({hl, hpc, lpc});
        
        double upMove = candles[i].high - candles[i - 1].high;
        double downMove = candles[i - 1].low - candles[i].low;
        
        if (upMove > downMove && upMove > 0) {
            plusDM[i] = upMove;
        }
        if (downMove > upMove && downMove > 0) {
            minusDM[i] = downMove;
        }
    }
    
    // Smooth TR, +DM, -DM
    QVector<double> smoothTR(candles.size(), 0.0);
    QVector<double> smoothPlusDM(candles.size(), 0.0);
    QVector<double> smoothMinusDM(candles.size(), 0.0);
    
    // First smoothed values
    for (int i = 1; i <= period; ++i) {
        smoothTR[period] += tr[i];
        smoothPlusDM[period] += plusDM[i];
        smoothMinusDM[period] += minusDM[i];
    }
    
    for (int i = period + 1; i < candles.size(); ++i) {
        smoothTR[i] = smoothTR[i - 1] - (smoothTR[i - 1] / period) + tr[i];
        smoothPlusDM[i] = smoothPlusDM[i - 1] - (smoothPlusDM[i - 1] / period) + plusDM[i];
        smoothMinusDM[i] = smoothMinusDM[i - 1] - (smoothMinusDM[i - 1] / period) + minusDM[i];
    }
    
    // Calculate +DI and -DI
    QVector<double> dx(candles.size(), 0.0);
    for (int i = period; i < candles.size(); ++i) {
        if (smoothTR[i] != 0) {
            result.plusDI[i] = 100.0 * smoothPlusDM[i] / smoothTR[i];
            result.minusDI[i] = 100.0 * smoothMinusDM[i] / smoothTR[i];
        }
        
        double diSum = result.plusDI[i] + result.minusDI[i];
        if (diSum != 0) {
            dx[i] = 100.0 * std::abs(result.plusDI[i] - result.minusDI[i]) / diSum;
        }
    }
    
    // Calculate ADX (smoothed DX)
    double sumDX = 0.0;
    for (int i = period; i < period * 2 && i < candles.size(); ++i) {
        sumDX += dx[i];
    }
    if (period * 2 - 1 < candles.size()) {
        result.adx[period * 2 - 1] = sumDX / period;
    }
    
    for (int i = period * 2; i < candles.size(); ++i) {
        result.adx[i] = (result.adx[i - 1] * (period - 1) + dx[i]) / period;
    }
    
    return result;
}

Indicators::SuperTrendResult Indicators::calculateSuperTrend(const QVector<Candle> &candles,
                                                              int period, double multiplier)
{
    SuperTrendResult result;
    result.superTrend.resize(candles.size(), 0.0);
    result.bullish.resize(candles.size(), true);
    
    QVector<double> atr = calculateATR(candles, period);
    
    QVector<double> upperBand(candles.size(), 0.0);
    QVector<double> lowerBand(candles.size(), 0.0);
    
    for (int i = period - 1; i < candles.size(); ++i) {
        double hl2 = (candles[i].high + candles[i].low) / 2.0;
        upperBand[i] = hl2 + multiplier * atr[i];
        lowerBand[i] = hl2 - multiplier * atr[i];
    }
    
    // SuperTrend calculation
    for (int i = period; i < candles.size(); ++i) {
        // Adjust bands based on previous values
        if (lowerBand[i] > lowerBand[i - 1] || candles[i - 1].close < lowerBand[i - 1]) {
            // Keep current lower band
        } else {
            lowerBand[i] = lowerBand[i - 1];
        }
        
        if (upperBand[i] < upperBand[i - 1] || candles[i - 1].close > upperBand[i - 1]) {
            // Keep current upper band
        } else {
            upperBand[i] = upperBand[i - 1];
        }
        
        // Determine trend
        if (i == period) {
            result.bullish[i] = true;
        } else if (result.superTrend[i - 1] == upperBand[i - 1]) {
            result.bullish[i] = candles[i].close > upperBand[i];
        } else {
            result.bullish[i] = candles[i].close >= lowerBand[i];
        }
        
        result.superTrend[i] = result.bullish[i] ? lowerBand[i] : upperBand[i];
    }
    
    return result;
}

Indicators::PSARResult Indicators::calculateParabolicSAR(const QVector<Candle> &candles,
                                                          double acceleration, double maximum)
{
    PSARResult result;
    result.psar.resize(candles.size(), 0.0);
    result.bullish.resize(candles.size(), true);
    
    if (candles.size() < 2) return result;
    
    double af = acceleration;
    double ep = candles[0].high;
    result.psar[0] = candles[0].low;
    result.bullish[0] = true;
    
    for (int i = 1; i < candles.size(); ++i) {
        // Calculate SAR
        result.psar[i] = result.psar[i - 1] + af * (ep - result.psar[i - 1]);
        
        bool reverse = false;
        
        if (result.bullish[i - 1]) {
            // In uptrend
            if (candles[i].low < result.psar[i]) {
                reverse = true;
                result.psar[i] = ep;
                ep = candles[i].low;
                af = acceleration;
            } else {
                if (candles[i].high > ep) {
                    ep = candles[i].high;
                    af = std::min(af + acceleration, maximum);
                }
                // Ensure SAR is below prior two lows
                result.psar[i] = std::min(result.psar[i], candles[i - 1].low);
                if (i > 1) {
                    result.psar[i] = std::min(result.psar[i], candles[i - 2].low);
                }
            }
        } else {
            // In downtrend
            if (candles[i].high > result.psar[i]) {
                reverse = true;
                result.psar[i] = ep;
                ep = candles[i].high;
                af = acceleration;
            } else {
                if (candles[i].low < ep) {
                    ep = candles[i].low;
                    af = std::min(af + acceleration, maximum);
                }
                // Ensure SAR is above prior two highs
                result.psar[i] = std::max(result.psar[i], candles[i - 1].high);
                if (i > 1) {
                    result.psar[i] = std::max(result.psar[i], candles[i - 2].high);
                }
            }
        }
        
        result.bullish[i] = reverse ? !result.bullish[i - 1] : result.bullish[i - 1];
    }
    
    return result;
}

IndicatorValues Indicators::calculate(const QVector<Candle> &candles)
{
    IndicatorValues values;
    
    if (candles.isEmpty()) return values;
    
    int last = candles.size() - 1;
    values.price = candles[last].close;
    
    // RSI
    QVector<double> rsi = calculateRSI(candles, 14);
    values.rsi = rsi[last];
    
    // MACD
    MACDResult macd = calculateMACD(candles, 12, 26, 9);
    values.macdLine = macd.macdLine[last];
    values.macdSignal = macd.signalLine[last];
    values.macdHistogram = macd.histogram[last];
    
    // Bollinger Bands
    BollingerResult bb = calculateBollingerBands(candles, 20, 2.0);
    values.bbUpper = bb.upper[last];
    values.bbMiddle = bb.middle[last];
    values.bbLower = bb.lower[last];
    
    // Stochastic
    StochasticResult stoch = calculateStochastic(candles, 14, 3, 3);
    values.stochK = stoch.k[last];
    values.stochD = stoch.d[last];
    
    // ADX
    ADXResult adx = calculateADX(candles, 14);
    values.adx = adx.adx[last];
    values.plusDI = adx.plusDI[last];
    values.minusDI = adx.minusDI[last];
    
    // SuperTrend
    SuperTrendResult st = calculateSuperTrend(candles, 10, 3.0);
    values.superTrend = st.superTrend[last];
    values.superTrendBullish = st.bullish[last];
    
    // Parabolic SAR
    PSARResult psar = calculateParabolicSAR(candles, 0.02, 0.2);
    values.psar = psar.psar[last];
    values.psarBullish = psar.bullish[last];
    
    // EMAs
    QVector<double> ema50 = calculateEMA(candles, 50);
    values.ema50 = ema50[last];
    
    QVector<double> sma5 = calculateSMA(candles, 5);
    QVector<double> sma13 = calculateSMA(candles, 13);
    values.sma5 = sma5[last];
    values.sma13 = sma13[last];
    
    // ATR
    QVector<double> atr = calculateATR(candles, 14);
    values.atr = atr[last];
    
    return values;
}
