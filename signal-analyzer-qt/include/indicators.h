#ifndef INDICATORS_H
#define INDICATORS_H

#include <QVector>
#include "models.h"

class Indicators
{
public:
    Indicators();
    
    // Calculate all indicators for given candles
    IndicatorValues calculate(const QVector<Candle> &candles);
    
    // Individual indicator calculations (return series)
    QVector<double> calculateRSI(const QVector<Candle> &candles, int period = 14);
    
    struct MACDResult {
        QVector<double> macdLine;
        QVector<double> signalLine;
        QVector<double> histogram;
    };
    MACDResult calculateMACD(const QVector<Candle> &candles, 
                             int fastPeriod = 12, int slowPeriod = 26, int signalPeriod = 9);
    
    struct BollingerResult {
        QVector<double> upper;
        QVector<double> middle;
        QVector<double> lower;
    };
    BollingerResult calculateBollingerBands(const QVector<Candle> &candles, 
                                            int period = 20, double stdDev = 2.0);
    
    struct StochasticResult {
        QVector<double> k;
        QVector<double> d;
    };
    StochasticResult calculateStochastic(const QVector<Candle> &candles,
                                         int kPeriod = 14, int dPeriod = 3, int slowing = 3);
    
    struct ADXResult {
        QVector<double> adx;
        QVector<double> plusDI;
        QVector<double> minusDI;
    };
    ADXResult calculateADX(const QVector<Candle> &candles, int period = 14);
    
    struct SuperTrendResult {
        QVector<double> superTrend;
        QVector<bool> bullish;
    };
    SuperTrendResult calculateSuperTrend(const QVector<Candle> &candles,
                                         int period = 10, double multiplier = 3.0);
    
    struct PSARResult {
        QVector<double> psar;
        QVector<bool> bullish;
    };
    PSARResult calculateParabolicSAR(const QVector<Candle> &candles,
                                     double acceleration = 0.02, double maximum = 0.2);
    
    QVector<double> calculateEMA(const QVector<Candle> &candles, int period);
    QVector<double> calculateSMA(const QVector<Candle> &candles, int period);
    QVector<double> calculateATR(const QVector<Candle> &candles, int period = 14);

private:
    // Helper functions
    QVector<double> getClosePrices(const QVector<Candle> &candles);
    QVector<double> getHighPrices(const QVector<Candle> &candles);
    QVector<double> getLowPrices(const QVector<Candle> &candles);
    double calculateStdDev(const QVector<double> &data, int period, int index);
    QVector<double> emaFromValues(const QVector<double> &values, int period);
    QVector<double> smaFromValues(const QVector<double> &values, int period);
};

#endif // INDICATORS_H
