#include <QApplication>
#include "ui/mainwindow.h"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    app.setApplicationName("NI Instrument Measurement");
    app.setApplicationVersion("1.0.0");
    app.setOrganizationName("NI Instruments");

    NI::MainWindow window;
    window.show();

    return app.exec();
}
