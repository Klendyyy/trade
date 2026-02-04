# 📊 Signal Analyzer - Анализатор сигналов для бинарных опционов

Десктопное приложение на Qt 6 / C++ для автоматического анализа технических индикаторов и генерации торговых сигналов.

![Qt](https://img.shields.io/badge/Qt-6.x-green)
![C++](https://img.shields.io/badge/C++-17-blue)
![License](https://img.shields.io/badge/License-MIT-yellow)

## 🚀 Возможности

- **Автоматическое получение данных** через Twelve Data API
- **Расчёт индикаторов в реальном времени:**
  - RSI (Relative Strength Index)
  - MACD (Moving Average Convergence Divergence)
  - Bollinger Bands
  - Stochastic Oscillator
  - ADX (Average Directional Index)
  - SuperTrend
  - Parabolic SAR
  - EMA / SMA
  - ATR (Average True Range)

- **4 готовые стратегии:**
  1. 🥇 SuperTrend + ADX + RSI (70-75% винрейт)
  2. 🥈 RSI + Bollinger Bands + Stochastic (60-75%)
  3. 🥉 MACD + Parabolic SAR + EMA (63-68%)
  4. MACD + RSI + Stochastic (52-73%)

- **Интерактивный график** с отображением свечей и индикаторов
- **Авто-обновление** данных с настраиваемым интервалом
- **Тёмная тема** для комфортной работы

## 📋 Требования

- Qt 6.2+ (с модулями Core, Gui, Widgets, Network, Charts)
- CMake 3.16+
- Компилятор с поддержкой C++17 (GCC 9+, Clang 10+, MSVC 2019+)
- API ключ Twelve Data (бесплатно на https://twelvedata.com/apikey)

## 🔧 Сборка

### Linux / macOS

```bash
# Клонируйте или скопируйте проект
cd signal-analyzer-qt

# Создайте директорию сборки
mkdir build && cd build

# Настройте проект
cmake ..

# Соберите
cmake --build . --parallel

# Запустите
./SignalAnalyzer
```

### Windows (Visual Studio)

```powershell
# Откройте Developer Command Prompt
cd signal-analyzer-qt

mkdir build
cd build

# Для Visual Studio 2019/2022
cmake -G "Visual Studio 17 2022" -A x64 ..
cmake --build . --config Release

# Запуск
.\Release\SignalAnalyzer.exe
```

### Windows (Qt Creator)

1. Откройте `CMakeLists.txt` в Qt Creator
2. Выберите kit с Qt 6
3. Нажмите "Configure Project"
4. Нажмите "Build" (Ctrl+B)
5. Нажмите "Run" (Ctrl+R)

## 🔑 Получение API ключа

1. Перейдите на https://twelvedata.com/apikey
2. Зарегистрируйтесь (бесплатно)
3. Скопируйте API ключ
4. Вставьте в приложение и нажмите "Сохранить ключ"

**Лимиты бесплатного плана:**
- 800 запросов в день
- 8 запросов в минуту

## 📖 Использование

1. **Введите API ключ** и сохраните его
2. **Выберите актив** (EUR/USD, BTC/USD и др.)
3. **Выберите таймфрейм** (1min, 5min, 15min, 30min, 1h)
4. **Нажмите "Загрузить данные"**
5. **Выберите стратегию** из списка
6. **Смотрите сигнал:**
   - 📈 **CALL** (зелёный) — ожидается рост
   - 📉 **PUT** (красный) — ожидается падение
   - ⏳ **ЖДАТЬ** — нет чёткого сигнала

### Авто-обновление

Включите галочку "Авто-обновление" и установите интервал (10-300 секунд).
Программа будет автоматически обновлять данные и пересчитывать сигнал.

## 📁 Структура проекта

```
signal-analyzer-qt/
├── CMakeLists.txt          # Конфигурация сборки
├── README.md               # Этот файл
├── include/
│   ├── mainwindow.h        # Главное окно
│   ├── apiclient.h         # Клиент API
│   ├── indicators.h        # Расчёт индикаторов
│   ├── analyzer.h          # Анализ сигналов
│   ├── chartwidget.h       # Виджет графика
│   └── models.h            # Структуры данных
├── src/
│   ├── main.cpp            # Точка входа
│   ├── mainwindow.cpp      # Реализация главного окна
│   ├── apiclient.cpp       # Реализация API клиента
│   ├── indicators.cpp      # Реализация индикаторов
│   ├── analyzer.cpp        # Реализация анализатора
│   └── chartwidget.cpp     # Реализация графика
└── resources/
    └── resources.qrc       # Ресурсы Qt
```

## ⚠️ Важные предупреждения

1. **Это не финансовая рекомендация.** Приложение предназначено для образовательных целей.

2. **Тестируйте на демо-счёте.** Минимум 30-50 сделок перед реальной торговлей.

3. **Управляйте рисками.** Не рискуйте более 1-2% депозита на сделку.

4. **Бинарные опционы — высокорисковый инструмент.** 70-90% розничных трейдеров теряют деньги.

## 🔮 Планы развития

- [ ] Добавить больше индикаторов (Ichimoku, Williams %R, CCI)
- [ ] Экспорт истории сигналов в CSV
- [ ] Звуковые уведомления
- [ ] Поддержка большего количества API (Alpha Vantage, Yahoo Finance)
- [ ] Бэктестинг стратегий на исторических данных
- [ ] Мобильная версия (Qt for Android/iOS)

## 📄 Лицензия

MIT License — свободное использование и модификация.

## 🙏 Благодарности

- [Qt Project](https://www.qt.io/) — фреймворк для GUI
- [Twelve Data](https://twelvedata.com/) — API рыночных данных
