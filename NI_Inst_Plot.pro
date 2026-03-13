QT += core widgets printsupport

INCLUDEPATH += src/3rdparty/qcustomplot

TARGET = NI_Inst_Plot
TEMPLATE = app
CONFIG += c++17

# ──────────────────────────────────────────────────────────────
# NI-VISA Configuration (adjust paths for your system)
# ──────────────────────────────────────────────────────────────
win32 {
    VISA_PATH = "C:/Program Files (x86)/IVI Foundation/VISA"
    exists($$VISA_PATH/Win64/Include) {
        INCLUDEPATH += "$$VISA_PATH/Win64/Include"
        LIBS += -L"$$VISA_PATH/Win64/Lib_x64/msc" -lvisa64
        DEFINES += HAS_VISA
        message("NI-VISA found")
    } else {
        VISA_PATH2 = "C:/Program Files/IVF/VISA/Win64"
        exists($$VISA_PATH2/Include) {
            INCLUDEPATH += "$$VISA_PATH2/Include"
            LIBS += -L"$$VISA_PATH2/Lib_x64/msc" -lvisa64
            DEFINES += HAS_VISA
            message("NI-VISA found at alternate path")
        } else {
            message("WARNING: NI-VISA not found — DEMO MODE only")
        }
    }
}

# ──────────────────────────────────────────────────────────────
# Source files
# ──────────────────────────────────────────────────────────────
SOURCES += \
    src/main.cpp \
    src/core/controllers/measurementcontroller.cpp \
    src/core/controllers/streamingmeasurementcontroller.cpp \
    src/core/controllers/plotmanager.cpp \
    src/core/controllers/exportmanager.cpp \
    src/instrument/instrument.cpp \
    src/instrument/spectrumanalyzer.cpp \
    src/instrument/networkanalyzer.cpp \
    src/visa/visassession.cpp \
    src/ui/mainwindow.cpp \
    src/ui/wizard/connectionpage.cpp \
    src/ui/wizard/frequencyconfigpage.cpp \
    src/ui/wizard/amplitudeconfigpage.cpp \
    src/ui/wizard/resolutionpage.cpp \
    src/ui/wizard/triggerpage.cpp \
    src/ui/wizard/measurementpage.cpp \
    src/ui/wizard/exportpage.cpp \
    src/ui/plots/magnitudeplotwidget.cpp \
    src/ui/plots/smithchartwidget.cpp \
    src/ui/plots/realtimeplotwidget.cpp \
    src/3rdparty/qcustomplot/qcustomplot.cpp

# Header files
HEADERS += \
    src/core/models/instrumentconfig.h \
    src/core/models/measurementdata.h \
    src/core/models/exportsettings.h \
    src/core/controllers/measurementcontroller.h \
    src/core/controllers/streamingmeasurementcontroller.h \
    src/core/controllers/plotmanager.h \
    src/core/controllers/exportmanager.h \
    src/instrument/instrument.h \
    src/instrument/spectrumanalyzer.h \
    src/instrument/networkanalyzer.h \
    src/instrument/scpicommands.h \
    src/visa/visassession.h \
    src/visa/visaexception.h \
    src/ui/mainwindow.h \
    src/ui/wizard/connectionpage.h \
    src/ui/wizard/frequencyconfigpage.h \
    src/ui/wizard/amplitudeconfigpage.h \
    src/ui/wizard/resolutionpage.h \
    src/ui/wizard/triggerpage.h \
    src/ui/wizard/measurementpage.h \
    src/ui/wizard/exportpage.h \
    src/ui/plots/magnitudeplotwidget.h \
    src/ui/plots/smithchartwidget.h \
    src/ui/plots/realtimeplotwidget.h \
    src/3rdparty/qcustomplot/qcustomplot.h

# Resources
RESOURCES += \
    resources.qrc

# Forms/UI files
FORMS += \
    src/ui/mainwindow.ui \
    src/ui/wizard/connectionpage.ui \
    src/ui/wizard/frequencyconfigpage.ui \
    src/ui/wizard/amplitudeconfigpage.ui \
    src/ui/wizard/resolutionpage.ui \
    src/ui/wizard/triggerpage.ui \
    src/ui/wizard/measurementpage.ui \
    src/ui/wizard/exportpage.ui

# Default rules for deployment
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
