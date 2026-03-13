#include <QApplication>
#include <QFile>
#include <QTextStream>
#include <QFont>
#include "ui/mainwindow.h"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    app.setApplicationName("NI Instrument Measurement");
    app.setApplicationVersion("1.0.0");
    app.setOrganizationName("NI Instruments");

    // Set default font
    QFont defaultFont("Segoe UI", 10);
    app.setFont(defaultFont);

    // Load dark theme stylesheet
    QFile styleFile(":/styles/darktheme.qss");
    if (styleFile.open(QFile::ReadOnly | QFile::Text)) {
        QTextStream stream(&styleFile);
        app.setStyleSheet(stream.readAll());
        styleFile.close();
    }

    NI::MainWindow window;
    window.setMinimumSize(1100, 750);
    window.showMaximized();

    return app.exec();
}
