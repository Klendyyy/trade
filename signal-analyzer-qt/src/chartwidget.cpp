#include "chartwidget.h"
#include <QtCharts/QCandlestickSet>
#include <QVBoxLayout>
#include <QScatterSeries>

ChartWidget::ChartWidget(QWidget *parent)
    : QWidget(parent)
    , m_chartView(nullptr)
    , m_chart(nullptr)
    , m_candleSeries(nullptr)
    , m_axisX(nullptr)
    , m_axisY(nullptr)
{
    setupChart();
}

ChartWidget::~ChartWidget()
{
    clearIndicators();
}

void ChartWidget::setupChart()
{
    m_chart = new QChart();
    m_chart->setTitle("Ценовой график");
    m_chart->setAnimationOptions(QChart::SeriesAnimations);
    m_chart->legend()->setVisible(true);
    m_chart->legend()->setAlignment(Qt::AlignBottom);
    
    // Set dark theme
    m_chart->setBackgroundBrush(QBrush(QColor(30, 30, 40)));
    m_chart->setTitleBrush(QBrush(Qt::white));
    m_chart->legend()->setLabelColor(Qt::white);
    
    m_candleSeries = new QCandlestickSeries();
    m_candleSeries->setName("Цена");
    m_candleSeries->setIncreasingColor(QColor(0, 200, 100));
    m_candleSeries->setDecreasingColor(QColor(200, 50, 50));
    m_candleSeries->setBodyOutlineVisible(true);
    m_candleSeries->setBodyWidth(0.7);
    
    m_chart->addSeries(m_candleSeries);
    
    m_axisX = new QDateTimeAxis();
    m_axisX->setFormat("hh:mm");
    m_axisX->setTitleText("Время");
    m_axisX->setLabelsColor(Qt::white);
    m_axisX->setTitleBrush(QBrush(Qt::white));
    m_axisX->setGridLineColor(QColor(60, 60, 70));
    m_chart->addAxis(m_axisX, Qt::AlignBottom);
    m_candleSeries->attachAxis(m_axisX);
    
    m_axisY = new QValueAxis();
    m_axisY->setTitleText("Цена");
    m_axisY->setLabelsColor(Qt::white);
    m_axisY->setTitleBrush(QBrush(Qt::white));
    m_axisY->setGridLineColor(QColor(60, 60, 70));
    m_chart->addAxis(m_axisY, Qt::AlignLeft);
    m_candleSeries->attachAxis(m_axisY);
    
    m_chartView = new QChartView(m_chart);
    m_chartView->setRenderHint(QPainter::Antialiasing);
    m_chartView->setBackgroundBrush(QBrush(QColor(20, 20, 30)));
    
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->addWidget(m_chartView);
}

void ChartWidget::clearChart()
{
    m_candleSeries->clear();
    clearIndicators();
}

void ChartWidget::clearIndicators()
{
    for (auto *series : m_indicatorSeries) {
        m_chart->removeSeries(series);
        delete series;
    }
    m_indicatorSeries.clear();
}

void ChartWidget::updateChart(const QVector<Candle> &candles)
{
    clearChart();
    
    if (candles.isEmpty()) return;
    
    double minPrice = candles[0].low;
    double maxPrice = candles[0].high;
    
    for (const auto &candle : candles) {
        QCandlestickSet *set = new QCandlestickSet(candle.datetime.toMSecsSinceEpoch());
        set->setOpen(candle.open);
        set->setHigh(candle.high);
        set->setLow(candle.low);
        set->setClose(candle.close);
        
        m_candleSeries->append(set);
        
        minPrice = std::min(minPrice, candle.low);
        maxPrice = std::max(maxPrice, candle.high);
    }
    
    // Set axis ranges
    m_axisX->setRange(candles.first().datetime, candles.last().datetime);
    
    double padding = (maxPrice - minPrice) * 0.1;
    m_axisY->setRange(minPrice - padding, maxPrice + padding);
}

void ChartWidget::addBollingerBands(const QVector<double> &upper,
                                     const QVector<double> &middle,
                                     const QVector<double> &lower,
                                     const QVector<Candle> &candles)
{
    if (upper.size() != candles.size()) return;
    
    QLineSeries *upperSeries = new QLineSeries();
    upperSeries->setName("BB Upper");
    upperSeries->setColor(QColor(100, 100, 255, 150));
    
    QLineSeries *middleSeries = new QLineSeries();
    middleSeries->setName("BB Middle");
    middleSeries->setColor(QColor(100, 100, 255));
    
    QLineSeries *lowerSeries = new QLineSeries();
    lowerSeries->setName("BB Lower");
    lowerSeries->setColor(QColor(100, 100, 255, 150));
    
    for (int i = 0; i < candles.size(); ++i) {
        qint64 time = candles[i].datetime.toMSecsSinceEpoch();
        if (upper[i] != 0) {
            upperSeries->append(time, upper[i]);
            middleSeries->append(time, middle[i]);
            lowerSeries->append(time, lower[i]);
        }
    }
    
    m_chart->addSeries(upperSeries);
    m_chart->addSeries(middleSeries);
    m_chart->addSeries(lowerSeries);
    
    upperSeries->attachAxis(m_axisX);
    upperSeries->attachAxis(m_axisY);
    middleSeries->attachAxis(m_axisX);
    middleSeries->attachAxis(m_axisY);
    lowerSeries->attachAxis(m_axisX);
    lowerSeries->attachAxis(m_axisY);
    
    m_indicatorSeries.append(upperSeries);
    m_indicatorSeries.append(middleSeries);
    m_indicatorSeries.append(lowerSeries);
}

void ChartWidget::addEMA(const QVector<double> &ema, const QVector<Candle> &candles,
                         const QString &name, const QColor &color)
{
    if (ema.size() != candles.size()) return;
    
    QLineSeries *series = new QLineSeries();
    series->setName(name);
    series->setColor(color);
    
    for (int i = 0; i < candles.size(); ++i) {
        if (ema[i] != 0) {
            series->append(candles[i].datetime.toMSecsSinceEpoch(), ema[i]);
        }
    }
    
    m_chart->addSeries(series);
    series->attachAxis(m_axisX);
    series->attachAxis(m_axisY);
    
    m_indicatorSeries.append(series);
}

void ChartWidget::addSuperTrend(const QVector<double> &superTrend,
                                 const QVector<bool> &bullish,
                                 const QVector<Candle> &candles)
{
    if (superTrend.size() != candles.size()) return;
    
    QLineSeries *bullSeries = new QLineSeries();
    bullSeries->setName("SuperTrend (Bull)");
    bullSeries->setColor(QColor(0, 200, 100));
    QPen pen = bullSeries->pen();
    pen.setWidth(2);
    bullSeries->setPen(pen);
    
    QLineSeries *bearSeries = new QLineSeries();
    bearSeries->setName("SuperTrend (Bear)");
    bearSeries->setColor(QColor(200, 50, 50));
    pen = bearSeries->pen();
    pen.setWidth(2);
    bearSeries->setPen(pen);
    
    for (int i = 0; i < candles.size(); ++i) {
        if (superTrend[i] != 0) {
            qint64 time = candles[i].datetime.toMSecsSinceEpoch();
            if (bullish[i]) {
                bullSeries->append(time, superTrend[i]);
            } else {
                bearSeries->append(time, superTrend[i]);
            }
        }
    }
    
    m_chart->addSeries(bullSeries);
    m_chart->addSeries(bearSeries);
    
    bullSeries->attachAxis(m_axisX);
    bullSeries->attachAxis(m_axisY);
    bearSeries->attachAxis(m_axisX);
    bearSeries->attachAxis(m_axisY);
    
    m_indicatorSeries.append(bullSeries);
    m_indicatorSeries.append(bearSeries);
}

void ChartWidget::addParabolicSAR(const QVector<double> &psar,
                                   const QVector<bool> &bullish,
                                   const QVector<Candle> &candles)
{
    if (psar.size() != candles.size()) return;
    
    QScatterSeries *bullSeries = new QScatterSeries();
    bullSeries->setName("PSAR (Bull)");
    bullSeries->setColor(QColor(0, 200, 100));
    bullSeries->setMarkerSize(6);
    
    QScatterSeries *bearSeries = new QScatterSeries();
    bearSeries->setName("PSAR (Bear)");
    bearSeries->setColor(QColor(200, 50, 50));
    bearSeries->setMarkerSize(6);
    
    for (int i = 0; i < candles.size(); ++i) {
        qint64 time = candles[i].datetime.toMSecsSinceEpoch();
        if (bullish[i]) {
            bullSeries->append(time, psar[i]);
        } else {
            bearSeries->append(time, psar[i]);
        }
    }
    
    m_chart->addSeries(bullSeries);
    m_chart->addSeries(bearSeries);
    
    bullSeries->attachAxis(m_axisX);
    bullSeries->attachAxis(m_axisY);
    bearSeries->attachAxis(m_axisX);
    bearSeries->attachAxis(m_axisY);
    
    m_indicatorSeries.append(reinterpret_cast<QLineSeries*>(bullSeries));
    m_indicatorSeries.append(reinterpret_cast<QLineSeries*>(bearSeries));
}

void ChartWidget::showSignal(SignalType signal, const QDateTime &time, double price)
{
    QScatterSeries *signalSeries = new QScatterSeries();
    
    if (signal == SignalType::CALL) {
        signalSeries->setName("📈 CALL");
        signalSeries->setColor(QColor(0, 255, 100));
        signalSeries->setMarkerShape(QScatterSeries::MarkerShapeTriangle);
    } else if (signal == SignalType::PUT) {
        signalSeries->setName("📉 PUT");
        signalSeries->setColor(QColor(255, 50, 50));
        signalSeries->setMarkerShape(QScatterSeries::MarkerShapeTriangle);
    } else {
        delete signalSeries;
        return;
    }
    
    signalSeries->setMarkerSize(20);
    signalSeries->append(time.toMSecsSinceEpoch(), price);
    
    m_chart->addSeries(signalSeries);
    signalSeries->attachAxis(m_axisX);
    signalSeries->attachAxis(m_axisY);
    
    m_indicatorSeries.append(reinterpret_cast<QLineSeries*>(signalSeries));
}
