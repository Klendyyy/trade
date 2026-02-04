#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QComboBox>
#include <QLabel>
#include <QTextEdit>
#include <QPushButton>
#include <QLineEdit>
#include <QCheckBox>
#include <QSpinBox>
#include <QTimer>
#include <QGroupBox>

#include "apiclient.h"
#include "indicators.h"
#include "analyzer.h"
#include "chartwidget.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onFetchData();
    void onCandlesReceived(const QVector<Candle> &candles);
    void onApiError(const QString &error);
    void onStatusChanged(const QString &status);
    void onAutoRefreshToggled(bool checked);
    void onStrategyChanged(int index);
    void onAnalyze();
    void saveApiKey();

private:
    void setupUi();
    void loadSettings();
    void saveSettings();
    void updateIndicatorDisplay(const IndicatorValues &values);
    void displaySignal(const AnalysisResult &result);
    void updateChart(const QVector<Candle> &candles);
    
    // UI Components
    QWidget *m_centralWidget;
    
    // API Settings
    QLineEdit *m_apiKeyEdit;
    QPushButton *m_saveKeyButton;
    
    // Symbol and timeframe selection
    QComboBox *m_symbolCombo;
    QComboBox *m_timeframeCombo;
    QPushButton *m_fetchButton;
    QCheckBox *m_autoRefreshCheck;
    QSpinBox *m_refreshIntervalSpin;
    
    // Strategy selection
    QComboBox *m_strategyCombo;
    QLabel *m_strategyInfoLabel;
    
    // Chart
    ChartWidget *m_chartWidget;
    
    // Indicator display
    QLabel *m_rsiLabel;
    QLabel *m_macdLabel;
    QLabel *m_bbLabel;
    QLabel *m_stochLabel;
    QLabel *m_adxLabel;
    QLabel *m_superTrendLabel;
    QLabel *m_psarLabel;
    QLabel *m_emaLabel;
    
    // Signal display
    QLabel *m_signalLabel;
    QLabel *m_strengthLabel;
    QLabel *m_percentLabel;
    QTextEdit *m_conditionsEdit;
    
    // Status
    QLabel *m_statusLabel;
    
    // Backend
    ApiClient *m_apiClient;
    Indicators m_indicators;
    Analyzer m_analyzer;
    QVector<Candle> m_currentCandles;
    IndicatorValues m_currentIndicators;
};

#endif // MAINWINDOW_H
