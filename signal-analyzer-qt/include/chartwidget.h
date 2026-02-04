#ifndef CHARTWIDGET_H
#define CHARTWIDGET_H

#include <QWidget>
#include <QtCharts/QChartView>
#include <QtCharts/QCandlestickSeries>
#include <QtCharts/QLineSeries>
#include <QtCharts/QDateTimeAxis>
#include <QtCharts/QValueAxis>
#include "models.h"

class ChartWidget : public QWidget
{
    Q_OBJECT

public:
    explicit ChartWidget(QWidget *parent = nullptr);
    ~ChartWidget();

    // Update chart with new candles
    void updateChart(const QVector<Candle> &candles);
    
    // Add indicator overlays
    void addBollingerBands(const QVector<double> &upper, 
                           const QVector<double> &middle,
                           const QVector<double> &lower,
                           const QVector<Candle> &candles);
    
    void addEMA(const QVector<double> &ema, const QVector<Candle> &candles, 
                const QString &name, const QColor &color);
    
    void addSuperTrend(const QVector<double> &superTrend, 
                       const QVector<bool> &bullish,
                       const QVector<Candle> &candles);
    
    void addParabolicSAR(const QVector<double> &psar,
                         const QVector<bool> &bullish,
                         const QVector<Candle> &candles);
    
    // Clear all indicators
    void clearIndicators();
    
    // Show signal on chart
    void showSignal(SignalType signal, const QDateTime &time, double price);

private:
    QChartView *m_chartView;
    QChart *m_chart;
    QCandlestickSeries *m_candleSeries;
    QDateTimeAxis *m_axisX;
    QValueAxis *m_axisY;
    QVector<QLineSeries*> m_indicatorSeries;
    
    void setupChart();
    void clearChart();
};

#endif // CHARTWIDGET_H
