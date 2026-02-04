#ifndef ANALYZER_H
#define ANALYZER_H

#include "models.h"
#include "indicators.h"

class Analyzer
{
public:
    Analyzer();
    
    // Analyze using specific strategy
    AnalysisResult analyze(const IndicatorValues &values, int strategyId);
    
    // Analyze all strategies and return best signal
    AnalysisResult analyzeAll(const IndicatorValues &values);

private:
    // Strategy-specific analysis methods
    AnalysisResult analyzeStrategy1(const IndicatorValues &values); // SuperTrend + ADX + RSI
    AnalysisResult analyzeStrategy2(const IndicatorValues &values); // RSI + BB + Stochastic
    AnalysisResult analyzeStrategy3(const IndicatorValues &values); // MACD + PSAR + EMA
    AnalysisResult analyzeStrategy4(const IndicatorValues &values); // MACD + RSI + Stochastic
    
    // Helper to determine signal from scores
    AnalysisResult createResult(int callScore, int putScore, int totalConditions,
                                const QStringList &callConditions, 
                                const QStringList &putConditions,
                                const QString &strategyName);
};

#endif // ANALYZER_H
