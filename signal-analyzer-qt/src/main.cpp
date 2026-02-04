#include <QApplication>
#include <QStyleFactory>
#include "mainwindow.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    
    // Set application info
    app.setApplicationName("Signal Analyzer");
    app.setApplicationVersion("1.0.0");
    app.setOrganizationName("SignalAnalyzer");
    
    // Use Fusion style for consistent look
    app.setStyle(QStyleFactory::create("Fusion"));
    
    // Dark palette
    QPalette darkPalette;
    darkPalette.setColor(QPalette::Window, QColor(26, 26, 46));
    darkPalette.setColor(QPalette::WindowText, Qt::white);
    darkPalette.setColor(QPalette::Base, QColor(42, 42, 74));
    darkPalette.setColor(QPalette::AlternateBase, QColor(26, 26, 46));
    darkPalette.setColor(QPalette::ToolTipBase, Qt::white);
    darkPalette.setColor(QPalette::ToolTipText, Qt::white);
    darkPalette.setColor(QPalette::Text, Qt::white);
    darkPalette.setColor(QPalette::Button, QColor(42, 42, 74));
    darkPalette.setColor(QPalette::ButtonText, Qt::white);
    darkPalette.setColor(QPalette::BrightText, Qt::red);
    darkPalette.setColor(QPalette::Link, QColor(0, 212, 255));
    darkPalette.setColor(QPalette::Highlight, QColor(0, 102, 204));
    darkPalette.setColor(QPalette::HighlightedText, Qt::white);
    app.setPalette(darkPalette);
    
    MainWindow window;
    window.show();
    
    return app.exec();
}
