#include "mainwindow.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QGroupBox>
#include <QSplitter>
#include <QSettings>
#include <QMessageBox>
#include <QFont>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , m_apiClient(new ApiClient(this))
{
    setupUi();
    loadSettings();
    
    // Connect signals
    connect(m_apiClient, &ApiClient::candlesReceived, this, &MainWindow::onCandlesReceived);
    connect(m_apiClient, &ApiClient::errorOccurred, this, &MainWindow::onApiError);
    connect(m_apiClient, &ApiClient::statusChanged, this, &MainWindow::onStatusChanged);
    
    connect(m_fetchButton, &QPushButton::clicked, this, &MainWindow::onFetchData);
    connect(m_saveKeyButton, &QPushButton::clicked, this, &MainWindow::saveApiKey);
    connect(m_autoRefreshCheck, &QCheckBox::toggled, this, &MainWindow::onAutoRefreshToggled);
    connect(m_strategyCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), 
            this, &MainWindow::onStrategyChanged);
}

MainWindow::~MainWindow()
{
    saveSettings();
}

void MainWindow::setupUi()
{
    setWindowTitle("📊 Signal Analyzer - Бинарные опционы");
    setMinimumSize(1200, 800);
    
    // Set dark theme
    setStyleSheet(R"(
        QMainWindow, QWidget { background-color: #1a1a2e; color: #ffffff; }
        QGroupBox { 
            border: 1px solid #3a3a5a; 
            border-radius: 8px; 
            margin-top: 12px; 
            padding-top: 10px;
            font-weight: bold;
        }
        QGroupBox::title { 
            subcontrol-origin: margin; 
            left: 10px; 
            padding: 0 5px;
            color: #00d4ff;
        }
        QComboBox, QLineEdit, QSpinBox { 
            background-color: #2a2a4a; 
            border: 1px solid #4a4a6a; 
            border-radius: 5px; 
            padding: 8px;
            color: #ffffff;
        }
        QComboBox:hover, QLineEdit:hover { border-color: #00d4ff; }
        QComboBox::drop-down { border: none; }
        QComboBox::down-arrow { image: none; border: none; }
        QPushButton { 
            background-color: #4a4a8a; 
            border: none; 
            border-radius: 5px; 
            padding: 10px 20px;
            font-weight: bold;
        }
        QPushButton:hover { background-color: #5a5a9a; }
        QPushButton:pressed { background-color: #3a3a7a; }
        QPushButton#fetchButton { background-color: #0066cc; }
        QPushButton#fetchButton:hover { background-color: #0077dd; }
        QTextEdit { 
            background-color: #2a2a4a; 
            border: 1px solid #4a4a6a; 
            border-radius: 5px;
        }
        QLabel { color: #cccccc; }
        QCheckBox { color: #ffffff; }
        QCheckBox::indicator { width: 18px; height: 18px; }
    )");
    
    m_centralWidget = new QWidget(this);
    setCentralWidget(m_centralWidget);
    
    QHBoxLayout *mainLayout = new QHBoxLayout(m_centralWidget);
    
    // Left panel - Controls
    QWidget *leftPanel = new QWidget();
    leftPanel->setMaximumWidth(350);
    QVBoxLayout *leftLayout = new QVBoxLayout(leftPanel);
    
    // API Key Group
    QGroupBox *apiGroup = new QGroupBox("🔑 API Ключ (Twelve Data)");
    QVBoxLayout *apiLayout = new QVBoxLayout(apiGroup);
    m_apiKeyEdit = new QLineEdit();
    m_apiKeyEdit->setPlaceholderText("Введите API ключ...");
    m_apiKeyEdit->setEchoMode(QLineEdit::Password);
    m_saveKeyButton = new QPushButton("Сохранить ключ");
    QLabel *apiHelpLabel = new QLabel("<a href='https://twelvedata.com/apikey' style='color:#00d4ff;'>Получить бесплатный ключ</a>");
    apiHelpLabel->setOpenExternalLinks(true);
    apiLayout->addWidget(m_apiKeyEdit);
    apiLayout->addWidget(m_saveKeyButton);
    apiLayout->addWidget(apiHelpLabel);
    leftLayout->addWidget(apiGroup);
    
    // Symbol & Timeframe Group
    QGroupBox *symbolGroup = new QGroupBox("📈 Актив и таймфрейм");
    QGridLayout *symbolLayout = new QGridLayout(symbolGroup);
    
    symbolLayout->addWidget(new QLabel("Актив:"), 0, 0);
    m_symbolCombo = new QComboBox();
    m_symbolCombo->addItems(getSupportedSymbols());
    symbolLayout->addWidget(m_symbolCombo, 0, 1);
    
    symbolLayout->addWidget(new QLabel("Таймфрейм:"), 1, 0);
    m_timeframeCombo = new QComboBox();
    m_timeframeCombo->addItems(getTimeframes());
    m_timeframeCombo->setCurrentIndex(1); // 5min default
    symbolLayout->addWidget(m_timeframeCombo, 1, 1);
    
    m_fetchButton = new QPushButton("📥 Загрузить данные");
    m_fetchButton->setObjectName("fetchButton");
    symbolLayout->addWidget(m_fetchButton, 2, 0, 1, 2);
    
    m_autoRefreshCheck = new QCheckBox("Авто-обновление");
    symbolLayout->addWidget(m_autoRefreshCheck, 3, 0);
    
    m_refreshIntervalSpin = new QSpinBox();
    m_refreshIntervalSpin->setRange(10, 300);
    m_refreshIntervalSpin->setValue(60);
    m_refreshIntervalSpin->setSuffix(" сек");
    symbolLayout->addWidget(m_refreshIntervalSpin, 3, 1);
    
    leftLayout->addWidget(symbolGroup);
    
    // Strategy Group
    QGroupBox *strategyGroup = new QGroupBox("🎯 Стратегия");
    QVBoxLayout *strategyLayout = new QVBoxLayout(strategyGroup);
    
    m_strategyCombo = new QComboBox();
    for (const auto &s : getStrategies()) {
        m_strategyCombo->addItem(QString("🏆 %1 (%2)").arg(s.name).arg(s.winRate), s.id);
    }
    strategyLayout->addWidget(m_strategyCombo);
    
    m_strategyInfoLabel = new QLabel();
    m_strategyInfoLabel->setWordWrap(true);
    m_strategyInfoLabel->setStyleSheet("color: #aaaaaa; font-size: 11px;");
    strategyLayout->addWidget(m_strategyInfoLabel);
    onStrategyChanged(0);
    
    leftLayout->addWidget(strategyGroup);
    
    // Indicator Values Group
    QGroupBox *indicatorGroup = new QGroupBox("📊 Значения индикаторов");
    QGridLayout *indLayout = new QGridLayout(indicatorGroup);
    
    m_rsiLabel = new QLabel("RSI: —");
    m_macdLabel = new QLabel("MACD: —");
    m_bbLabel = new QLabel("BB: —");
    m_stochLabel = new QLabel("Stochastic: —");
    m_adxLabel = new QLabel("ADX: —");
    m_superTrendLabel = new QLabel("SuperTrend: —");
    m_psarLabel = new QLabel("PSAR: —");
    m_emaLabel = new QLabel("EMA(50): —");
    
    indLayout->addWidget(m_rsiLabel, 0, 0);
    indLayout->addWidget(m_stochLabel, 0, 1);
    indLayout->addWidget(m_macdLabel, 1, 0);
    indLayout->addWidget(m_adxLabel, 1, 1);
    indLayout->addWidget(m_bbLabel, 2, 0);
    indLayout->addWidget(m_superTrendLabel, 2, 1);
    indLayout->addWidget(m_psarLabel, 3, 0);
    indLayout->addWidget(m_emaLabel, 3, 1);
    
    leftLayout->addWidget(indicatorGroup);
    
    // Signal Group
    QGroupBox *signalGroup = new QGroupBox("🚦 СИГНАЛ");
    QVBoxLayout *signalLayout = new QVBoxLayout(signalGroup);
    
    m_signalLabel = new QLabel("—");
    m_signalLabel->setAlignment(Qt::AlignCenter);
    m_signalLabel->setStyleSheet("font-size: 32px; font-weight: bold; padding: 15px;");
    signalLayout->addWidget(m_signalLabel);
    
    m_strengthLabel = new QLabel("Сила: —");
    m_strengthLabel->setAlignment(Qt::AlignCenter);
    signalLayout->addWidget(m_strengthLabel);
    
    m_percentLabel = new QLabel("Совпадение: —");
    m_percentLabel->setAlignment(Qt::AlignCenter);
    signalLayout->addWidget(m_percentLabel);
    
    m_conditionsEdit = new QTextEdit();
    m_conditionsEdit->setReadOnly(true);
    m_conditionsEdit->setMaximumHeight(120);
    m_conditionsEdit->setPlaceholderText("Условия сигнала появятся здесь...");
    signalLayout->addWidget(m_conditionsEdit);
    
    leftLayout->addWidget(signalGroup);
    
    // Status
    m_statusLabel = new QLabel("Готов к работе");
    m_statusLabel->setStyleSheet("color: #888888; padding: 5px;");
    leftLayout->addWidget(m_statusLabel);
    
    leftLayout->addStretch();
    
    // Right panel - Chart
    QWidget *rightPanel = new QWidget();
    QVBoxLayout *rightLayout = new QVBoxLayout(rightPanel);
    
    m_chartWidget = new ChartWidget();
    rightLayout->addWidget(m_chartWidget);
    
    // Add to main layout
    mainLayout->addWidget(leftPanel);
    mainLayout->addWidget(rightPanel, 1);
}

void MainWindow::loadSettings()
{
    QSettings settings("SignalAnalyzer", "BinaryOptions");
    QString apiKey = settings.value("apiKey").toString();
    if (!apiKey.isEmpty()) {
        m_apiKeyEdit->setText(apiKey);
        m_apiClient->setApiKey(apiKey);
    }
    
    int symbolIndex = settings.value("symbolIndex", 0).toInt();
    m_symbolCombo->setCurrentIndex(symbolIndex);
    
    int tfIndex = settings.value("timeframeIndex", 1).toInt();
    m_timeframeCombo->setCurrentIndex(tfIndex);
}

void MainWindow::saveSettings()
{
    QSettings settings("SignalAnalyzer", "BinaryOptions");
    settings.setValue("symbolIndex", m_symbolCombo->currentIndex());
    settings.setValue("timeframeIndex", m_timeframeCombo->currentIndex());
}

void MainWindow::saveApiKey()
{
    QString apiKey = m_apiKeyEdit->text().trimmed();
    if (apiKey.isEmpty()) {
        QMessageBox::warning(this, "Ошибка", "Введите API ключ");
        return;
    }
    
    QSettings settings("SignalAnalyzer", "BinaryOptions");
    settings.setValue("apiKey", apiKey);
    m_apiClient->setApiKey(apiKey);
    
    m_statusLabel->setText("✅ API ключ сохранён");
}

void MainWindow::onFetchData()
{
    if (!m_apiClient->hasApiKey()) {
        QMessageBox::warning(this, "Ошибка", "Сначала введите и сохраните API ключ");
        return;
    }
    
    QString symbol = m_symbolCombo->currentText();
    QString interval = m_timeframeCombo->currentText();
    
    m_fetchButton->setEnabled(false);
    m_fetchButton->setText("Загрузка...");
    
    m_apiClient->fetchCandles(symbol, interval, 100);
}

void MainWindow::onCandlesReceived(const QVector<Candle> &candles)
{
    m_fetchButton->setEnabled(true);
    m_fetchButton->setText("📥 Загрузить данные");
    
    if (candles.isEmpty()) {
        m_statusLabel->setText("❌ Нет данных");
        return;
    }
    
    m_currentCandles = candles;
    
    // Calculate indicators
    m_currentIndicators = m_indicators.calculate(candles);
    
    // Update display
    updateIndicatorDisplay(m_currentIndicators);
    updateChart(candles);
    
    // Analyze
    onAnalyze();
}

void MainWindow::onApiError(const QString &error)
{
    m_fetchButton->setEnabled(true);
    m_fetchButton->setText("📥 Загрузить данные");
    m_statusLabel->setText("❌ " + error);
    
    QMessageBox::warning(this, "Ошибка API", error);
}

void MainWindow::onStatusChanged(const QString &status)
{
    m_statusLabel->setText(status);
}

void MainWindow::onAutoRefreshToggled(bool checked)
{
    if (checked) {
        int intervalMs = m_refreshIntervalSpin->value() * 1000;
        m_apiClient->startAutoRefresh(intervalMs);
        m_statusLabel->setText("🔄 Авто-обновление включено");
    } else {
        m_apiClient->stopAutoRefresh();
        m_statusLabel->setText("⏹ Авто-обновление выключено");
    }
}

void MainWindow::onStrategyChanged(int index)
{
    auto strategies = getStrategies();
    if (index >= 0 && index < strategies.size()) {
        const auto &s = strategies[index];
        m_strategyInfoLabel->setText(
            QString("Таймфрейм: %1 | Экспирация: %2\nИндикаторы: %3")
                .arg(s.timeframe)
                .arg(s.expiry)
                .arg(s.requiredIndicators.join(", "))
        );
    }
    
    // Re-analyze if we have data
    if (!m_currentCandles.isEmpty()) {
        onAnalyze();
    }
}

void MainWindow::onAnalyze()
{
    int strategyId = m_strategyCombo->currentData().toInt();
    AnalysisResult result = m_analyzer.analyze(m_currentIndicators, strategyId);
    displaySignal(result);
}

void MainWindow::updateIndicatorDisplay(const IndicatorValues &values)
{
    // RSI
    QString rsiColor = values.rsi < 30 ? "#00ff88" : (values.rsi > 70 ? "#ff4444" : "#ffffff");
    m_rsiLabel->setText(QString("<span style='color:%1'>RSI: %2</span>")
                        .arg(rsiColor).arg(values.rsi, 0, 'f', 1));
    m_rsiLabel->setTextFormat(Qt::RichText);
    
    // Stochastic
    QString stochColor = values.stochK < 20 ? "#00ff88" : (values.stochK > 80 ? "#ff4444" : "#ffffff");
    m_stochLabel->setText(QString("<span style='color:%1'>Stoch: %2/%3</span>")
                          .arg(stochColor)
                          .arg(values.stochK, 0, 'f', 1)
                          .arg(values.stochD, 0, 'f', 1));
    m_stochLabel->setTextFormat(Qt::RichText);
    
    // MACD
    QString macdColor = values.macdHistogram > 0 ? "#00ff88" : "#ff4444";
    m_macdLabel->setText(QString("<span style='color:%1'>MACD: %2</span>")
                         .arg(macdColor)
                         .arg(values.macdHistogram, 0, 'f', 5));
    m_macdLabel->setTextFormat(Qt::RichText);
    
    // ADX
    QString adxColor = values.adx > 25 ? "#00ff88" : "#ffaa00";
    m_adxLabel->setText(QString("<span style='color:%1'>ADX: %2</span>")
                        .arg(adxColor).arg(values.adx, 0, 'f', 1));
    m_adxLabel->setTextFormat(Qt::RichText);
    
    // Bollinger Bands
    double bbPos = (values.price - values.bbLower) / (values.bbUpper - values.bbLower) * 100;
    m_bbLabel->setText(QString("BB: %1%").arg(bbPos, 0, 'f', 0));
    
    // SuperTrend
    QString stColor = values.superTrendBullish ? "#00ff88" : "#ff4444";
    QString stText = values.superTrendBullish ? "БЫЧИЙ ▲" : "МЕДВЕЖИЙ ▼";
    m_superTrendLabel->setText(QString("<span style='color:%1'>ST: %2</span>")
                               .arg(stColor).arg(stText));
    m_superTrendLabel->setTextFormat(Qt::RichText);
    
    // PSAR
    QString psarColor = values.psarBullish ? "#00ff88" : "#ff4444";
    QString psarText = values.psarBullish ? "ПОД ▲" : "НАД ▼";
    m_psarLabel->setText(QString("<span style='color:%1'>PSAR: %2</span>")
                         .arg(psarColor).arg(psarText));
    m_psarLabel->setTextFormat(Qt::RichText);
    
    // EMA
    QString emaColor = values.price > values.ema50 ? "#00ff88" : "#ff4444";
    QString emaText = values.price > values.ema50 ? "выше" : "ниже";
    m_emaLabel->setText(QString("<span style='color:%1'>EMA50: %2</span>")
                        .arg(emaColor).arg(emaText));
    m_emaLabel->setTextFormat(Qt::RichText);
}

void MainWindow::displaySignal(const AnalysisResult &result)
{
    QString signalText;
    QString signalStyle;
    
    switch (result.signal) {
        case SignalType::CALL:
            signalText = "📈 CALL ▲";
            signalStyle = "color: #00ff88; background-color: #004422; border-radius: 10px;";
            break;
        case SignalType::PUT:
            signalText = "📉 PUT ▼";
            signalStyle = "color: #ff4444; background-color: #442222; border-radius: 10px;";
            break;
        default:
            signalText = "⏳ ЖДАТЬ";
            signalStyle = "color: #888888; background-color: #333333; border-radius: 10px;";
    }
    
    m_signalLabel->setText(signalText);
    m_signalLabel->setStyleSheet("font-size: 32px; font-weight: bold; padding: 15px; " + signalStyle);
    
    QString strengthText;
    switch (result.strength) {
        case SignalStrength::STRONG: strengthText = "💪 СИЛЬНЫЙ"; break;
        case SignalStrength::MODERATE: strengthText = "⚡ Умеренный"; break;
        case SignalStrength::WEAK: strengthText = "⚠️ Слабый"; break;
        default: strengthText = "— Нет сигнала";
    }
    m_strengthLabel->setText("Сила: " + strengthText);
    
    m_percentLabel->setText(QString("Совпадение условий: %1%").arg(result.matchPercent));
    
    QString conditionsText = result.conditions.join("\n");
    m_conditionsEdit->setText(conditionsText);
    
    // Show signal on chart
    if (!m_currentCandles.isEmpty() && result.signal != SignalType::WAIT) {
        const auto &lastCandle = m_currentCandles.last();
        m_chartWidget->showSignal(result.signal, lastCandle.datetime, lastCandle.close);
    }
}

void MainWindow::updateChart(const QVector<Candle> &candles)
{
    m_chartWidget->updateChart(candles);
    
    // Add indicators based on selected strategy
    int strategyId = m_strategyCombo->currentData().toInt();
    
    if (strategyId == 1) {
        // SuperTrend + ADX + RSI
        auto st = m_indicators.calculateSuperTrend(candles, 10, 3.0);
        m_chartWidget->addSuperTrend(st.superTrend, st.bullish, candles);
    } else if (strategyId == 2) {
        // RSI + BB + Stochastic
        auto bb = m_indicators.calculateBollingerBands(candles, 20, 2.0);
        m_chartWidget->addBollingerBands(bb.upper, bb.middle, bb.lower, candles);
    } else if (strategyId == 3) {
        // MACD + PSAR + EMA
        auto psar = m_indicators.calculateParabolicSAR(candles, 0.02, 0.2);
        m_chartWidget->addParabolicSAR(psar.psar, psar.bullish, candles);
        
        auto ema = m_indicators.calculateEMA(candles, 50);
        m_chartWidget->addEMA(ema, candles, "EMA(50)", QColor(255, 200, 0));
    } else if (strategyId == 4) {
        // MACD + RSI + Stochastic - just EMA for reference
        auto ema = m_indicators.calculateEMA(candles, 20);
        m_chartWidget->addEMA(ema, candles, "EMA(20)", QColor(100, 200, 255));
    }
}
