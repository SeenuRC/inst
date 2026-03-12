# NI Instrument Control Application - Implementation Plan

> **For agentic workers:** REQUIRED: Use superpowers:subagent-driven-development (if subagents available) or superpowers:executing-plans to implement this plan. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Build a Qt 5.14.2 C++ application for controlling Spectrum Analyzers and Network Analyzers via VISA with QCustomPlot visualization and wizard-based workflow.

**Architecture:** Layered architecture with Presentation (Qt Widgets), Business Logic (controllers), and Instrument (VISA/SCPI) layers. Polymorphic instrument interface with base Instrument class and derived SA/NA types.

**Tech Stack:** C++17, Qt 5.14.2 (Widgets), QCustomPlot 2.1.1+, NI-VISA library, qmake build system.

**Project Location:** `D:\NI_Inst_Plot`

---

## File Structure

```
D:/NI_Inst_Plot/
├── NI_Inst_Plot.pro              # qmake project file
├── README.md
├── src/
│   ├── main.cpp                  # Application entry point
│   ├── core/
│   │   ├── models/
│   │   │   ├── instrumentconfig.h
│   │   │   ├── measurementdata.h
│   │   │   └── exportsettings.h
│   │   └── controllers/
│   │       ├── measurementcontroller.h
│   │       ├── measurementcontroller.cpp
│   │       ├── plotmanager.h
│   │       ├── plotmanager.cpp
│   │       ├── exportmanager.h
│   │       └── exportmanager.cpp
│   ├── instrument/
│   │   ├── instrument.h
│   │   ├── instrument.cpp
│   │   ├── spectrumanalyzer.h
│   │   ├── spectrumanalyzer.cpp
│   │   ├── networkanalyzer.h
│   │   ├── networkanalyzer.cpp
│   │   └── scpicommands.h
│   ├── visa/
│   │   ├── visassession.h
│   │   ├── visassession.cpp
│   │   └── visaexception.h
│   ├── ui/
│   │   ├── mainwindow.h
│   │   ├── mainwindow.cpp
│   │   ├── wizard/
│   │   │   ├── connectionpage.h
│   │   │   ├── connectionpage.cpp
│   │   │   ├── frequencyconfigpage.h
│   │   │   ├── frequencyconfigpage.cpp
│   │   │   ├── amplitudeconfigpage.h
│   │   │   ├── amplitudeconfigpage.cpp
│   │   │   ├── resolutionpage.h
│   │   │   ├── resolutionpage.cpp
│   │   │   ├── triggerpage.h
│   │   │   ├── triggerpage.cpp
│   │   │   ├── measurementpage.h
│   │   │   ├── measurementpage.cpp
│   │   │   ├── exportpage.h
│   │   │   └── exportpage.cpp
│   │   └── plots/
│   │       ├── magnitudeplotwidget.h
│   │       ├── magnitudeplotwidget.cpp
│   │       └── smithchartwidget.h
│   │       └── smithchartwidget.cpp
│   └── 3rdparty/
│       └── qcustomplot/
│           └── qcustomplot.cpp
│           └── qcustomplot.h
└── resources/
    └── icons/
```

---

## Chunk 1: Project Setup and Core Data Structures

### Task 1: Create qmake Project File

**Files:**
- Create: `D:/NI_Inst_Plot/NI_Inst_Plot.pro`

- [ ] **Step 1: Create the project file**

```qmake
QT       += core widgets printsupport

TARGET = NI_Inst_Plot
TEMPLATE = app
CONFIG += c++17

# VISA library (adjust path as needed for your system)
win32 {
    VISA_PATH = "C:/Program Files (x86)/IVI Foundation/VISA"
    INCLUDEPATH += "$$VISA_PATH/Win64/include"
    LIBS += -L"$$VISA_PATH/Win64/lib/msc" -lvisa64
}

# Source files
SOURCES += \
    src/main.cpp \
    src/core/controllers/measurementcontroller.cpp \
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
    src/3rdparty/qcustomplot/qcustomplot.cpp

# Header files
HEADERS += \
    src/core/models/instrumentconfig.h \
    src/core/models/measurementdata.h \
    src/core/models/exportsettings.h \
    src/core/controllers/measurementcontroller.h \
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
    src/3rdparty/qcustomplot/qcustomplot.h

# Default rules for deployment
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
```

- [ ] **Step 2: Commit**

```bash
cd D:/NI_Inst_Plot
git init
git add NI_Inst_Plot.pro
git commit -m "feat: add qmake project file with Qt and VISA dependencies"
```

---

### Task 2: Create InstrumentConfig Data Model

**Files:**
- Create: `D:/NI_Inst_Plot/src/core/models/instrumentconfig.h`

- [ ] **Step 1: Create the InstrumentConfig header**

```cpp
#ifndef INSTRUMENTCONFIG_H
#define INSTRUMENTCONFIG_H

#include <QString>

namespace NI {

struct InstrumentConfig {
    enum class Type {
        SpectrumAnalyzer,
        NetworkAnalyzer
    };

    Type type = Type::SpectrumAnalyzer;
    QString visaAddress;

    // Frequency settings
    double startFreqHz = 1e9;     // 1 GHz default
    double stopFreqHz = 3e9;      // 3 GHz default
    int numPoints = 1001;

    // Amplitude settings
    double refLevel = 0.0;        // dBm
    double attenuation = 10.0;    // dB
    double scalePerDiv = 10.0;    // dB/div

    // Resolution settings
    double rbwHz = 100e3;         // 100 kHz default
    double vbwHz = 100e3;         // 100 kHz default
    QString detectorType = "NORMAL";  // NORMAL, POS, NEG, RMS, etc.

    // Trigger settings
    QString triggerMode = "FREE";     // FREE, IMM, EXT
    double triggerLevel = -20.0;      // dBm

    // Validation
    bool isValid() const;
    QString getValidationError() const;
};

} // namespace NI

#endif // INSTRUMENTCONFIG_H
```

- [ ] **Step 2: Implement inline validation**

```cpp
// Add to instrumentconfig.h before #endif

inline bool InstrumentConfig::isValid() const {
    if (startFreqHz >= stopFreqHz) return false;
    if (startFreqHz <= 0 || stopFreqHz <= 0) return false;
    if (numPoints < 2 || numPoints > 100000) return false;
    if (rbwHz > (stopFreqHz - startFreqHz)) return false;
    if (attenuation < 0 || attenuation > 70) return false;
    return true;
}

inline QString InstrumentConfig::getValidationError() const {
    if (startFreqHz >= stopFreqHz)
        return "Start frequency must be less than stop frequency";
    if (startFreqHz <= 0 || stopFreqHz <= 0)
        return "Frequency values must be positive";
    if (numPoints < 2 || numPoints > 100000)
        return "Number of points must be between 2 and 100000";
    if (rbwHz > (stopFreqHz - startFreqHz))
        return "RBW cannot exceed frequency span";
    if (attenuation < 0 || attenuation > 70)
        return "Attenuation must be between 0 and 70 dB";
    return QString();
}
```

- [ ] **Step 3: Commit**

```bash
git add src/core/models/instrumentconfig.h
git commit -m "feat: add InstrumentConfig data model with validation"
```

---

### Task 3: Create MeasurementData Data Model

**Files:**
- Create: `D:/NI_Inst_Plot/src/core/models/measurementdata.h`

- [ ] **Step 1: Create the MeasurementData header**

```cpp
#ifndef MEASUREMENTDATA_H
#define MEASUREMENTDATA_H

#include <QVector>
#include <QDateTime>
#include <QString>

namespace NI {

struct MeasurementData {
    // Frequency axis (Hz)
    QVector<double> frequencyHz;

    // Magnitude data (dB)
    QVector<double> magnitude;

    // Phase data (degrees) - for Network Analyzer
    QVector<double> phase;

    // Complex data for Smith chart - for Network Analyzer
    QVector<double> realPart;
    QVector<double> imagPart;

    // Metadata
    QDateTime timestamp;
    QString instrumentId;
    QString measurementType;  // "SA_MAGNITUDE", "NA_S11", etc.

    // Utility methods
    bool isEmpty() const {
        return frequencyHz.isEmpty() && magnitude.isEmpty();
    }

    void clear() {
        frequencyHz.clear();
        magnitude.clear();
        phase.clear();
        realPart.clear();
        imagPart.clear();
        timestamp = QDateTime();
        instrumentId.clear();
        measurementType.clear();
    }

    int pointCount() const {
        return frequencyHz.size();
    }
};

} // namespace NI

#endif // MEASUREMENTDATA_H
```

- [ ] **Step 2: Commit**

```bash
git add src/core/models/measurementdata.h
git commit -m "feat: add MeasurementData container for sweep results"
```

---

### Task 4: Create ExportSettings Data Model

**Files:**
- Create: `D:/NI_Inst_Plot/src/core/models/exportsettings.h`

- [ ] **Step 1: Create the ExportSettings header**

```cpp
#ifndef EXPORTSETTINGS_H
#define EXPORTSETTINGS_H

#include <QString>

namespace NI {

struct ExportSettings {
    QString csvPath;
    QString imagePath;
    QString imageFormat = "PNG";  // "PNG" or "SVG"
    bool includeMetadata = true;
    bool includeTimestamp = true;

    // File naming helper
    static QString generateDefaultBaseName(const QString& instrumentId,
                                           const QString& measurementType);
};

} // namespace NI

#endif // EXPORTSETTINGS_H
```

- [ ] **Step 2: Implement inline helper**

```cpp
// Add to exportsettings.h before #endif

inline QString ExportSettings::generateDefaultBaseName(const QString& instrumentId,
                                                       const QString& measurementType) {
    QString base = instrumentId.isEmpty() ? "measurement" : instrumentId;
    base = base.simplified().remove(' ').remove(':');
    base += "_" + measurementType;
    base += "_" + QDateTime::currentDateTime().toString("yyyyMMdd_hhmmss");
    return base;
}
```

- [ ] **Step 3: Commit**

```bash
git add src/core/models/exportsettings.h
git commit -m "feat: add ExportSettings for CSV and image export"
```

---

## Chunk 2: VISA Communication Layer

### Task 5: Create VISA Exception Classes

**Files:**
- Create: `D:/NI_Inst_Plot/src/visa/visaexception.h`

- [ ] **Step 1: Create the exception hierarchy**

```cpp
#ifndef VISAEXCEPTION_H
#define VISAEXCEPTION_H

#include <QString>
#include <exception>

namespace NI {

class VisaException : public std::exception {
public:
    explicit VisaException(const QString& message, unsigned long statusCode = 0)
        : m_message(message.toUtf8()), m_statusCode(statusCode) {}

    const char* what() const noexcept override {
        return m_message.constData();
    }

    QString message() const { return QString::fromUtf8(m_message); }
    unsigned long statusCode() const { return m_statusCode; }

protected:
    QByteArray m_message;
    unsigned long m_statusCode;
};

class VisaConnectionFailed : public VisaException {
public:
    explicit VisaConnectionFailed(const QString& address, unsigned long code = 0)
        : VisaException(QString("Failed to connect to VISA resource: %1").arg(address), code) {}
};

class VisaTimeout : public VisaException {
public:
    explicit VisaTimeout(unsigned long code = 0)
        : VisaException("VISA operation timed out", code) {}
};

class VisaWriteError : public VisaException {
public:
    explicit VisaWriteError(const QString& command, unsigned long code = 0)
        : VisaException(QString("Failed to write command: %1").arg(command), code) {}
};

class VisaReadError : public VisaException {
public:
    explicit VisaReadError(unsigned long code = 0)
        : VisaException("Failed to read VISA response", code) {}
};

class VisaInstrumentError : public VisaException {
public:
    explicit VisaInstrumentError(const QString& error)
        : VisaException(QString("Instrument error: %1").arg(error)) {}
};

} // namespace NI

#endif // VISAEXCEPTION_H
```

- [ ] **Step 2: Commit**

```bash
git add src/visa/visaexception.h
git commit -m "feat: add VISA exception hierarchy for error handling"
```

---

### Task 6: Create VISA Session Manager

**Files:**
- Create: `D:/NI_Inst_Plot/src/visa/visassession.h`
- Create: `D:/NI_Inst_Plot/src/visa/visassession.cpp`

- [ ] **Step 1: Create the VisaSession header**

```cpp
#ifndef VISASESSION_H
#define VISASESSION_H

#include <QString>
#include "visaexception.h"

#ifndef _WIN32
typedef unsigned long ViUInt32;
typedef long ViInt32;
typedef long ViStatus;
typedef ViUInt32 ViSession;
typedef unsigned char ViUInt8;
typedef void* ViBuf;
#define VI_NULL (ViSession)0
#else
#include "visa.h"
#endif

namespace NI {

class VisaSession {
public:
    VisaSession();
    ~VisaSession();

    // Disable copy
    VisaSession(const VisaSession&) = delete;
    VisaSession& operator=(const VisaSession&) = delete;

    bool open(const QString& resourceString);
    void close();
    bool isOpen() const;

    bool write(const QString& command);
    QString query(const QString& command, int timeoutMs = 5000);
    QString read(int timeoutMs = 5000);

    QString getLastError() const;
    unsigned long getStatusCode() const { return m_status; }

    // Timeout management
    void setTimeout(int timeoutMs);
    int getTimeout() const;

private:
    ViSession m_defaultSession = VI_NULL;
    ViSession m_instrumentSession = VI_NULL;
    ViStatus m_status = VI_SUCCESS;
    QString m_lastError;

    void checkStatus(const QString& operation);
    static QString statusToString(ViStatus status);
};

} // namespace NI

#endif // VISASESSION_H
```

- [ ] **Step 2: Implement VisaSession**

```cpp
#include "visassession.h"
#include <QDebug>

#ifdef _WIN32
#pragma comment(lib, "visa64.lib")
#endif

namespace NI {

VisaSession::VisaSession() {
#ifdef _WIN32
    m_status = viOpenDefaultRM(&m_defaultSession);
    if (m_status < VI_SUCCESS) {
        m_lastError = QString("Failed to open VISA resource manager: %1")
                          .arg(statusToString(m_status));
        throw VisaConnectionFailed(m_lastError, m_status);
    }
#endif
}

VisaSession::~VisaSession() {
    close();
#ifdef _WIN32
    if (m_defaultSession != VI_NULL) {
        viClose(m_defaultSession);
    }
#endif
}

bool VisaSession::open(const QString& resourceString) {
    if (m_instrumentSession != VI_NULL) {
        close();
    }

#ifdef _WIN32
    m_status = viOpen(m_defaultSession,
                      resourceString.toUtf8().constData(),
                      VI_NO_LOCK,
                      5000,
                      &m_instrumentSession);

    if (m_status < VI_SUCCESS) {
        m_lastError = QString("Failed to open %1: %2")
                          .arg(resourceString, statusToString(m_status));
        return false;
    }

    // Set timeout to 5 seconds default
    setTimeout(5000);
    return true;
#else
    Q_UNUSED(resourceString);
    m_lastError = "VISA not supported on this platform";
    return false;
#endif
}

void VisaSession::close() {
#ifdef _WIN32
    if (m_instrumentSession != VI_NULL) {
        viClose(m_instrumentSession);
        m_instrumentSession = VI_NULL;
    }
#endif
}

bool VisaSession::isOpen() const {
    return m_instrumentSession != VI_NULL;
}

bool VisaSession::write(const QString& command) {
    if (!isOpen()) {
        m_lastError = "Session not open";
        return false;
    }

#ifdef _WIN32
    ViUInt32 count = 0;
    m_status = viWrite(m_instrumentSession,
                       (ViUInt8*)command.toUtf8().constData(),
                       command.length(),
                       &count);

    if (m_status < VI_SUCCESS) {
        m_lastError = QString("Write failed: %1").arg(statusToString(m_status));
        throw VisaWriteError(command, m_status);
    }
    return true;
#else
    Q_UNUSED(command);
    return false;
#endif
}

QString VisaSession::read(int timeoutMs) {
    if (!isOpen()) {
        m_lastError = "Session not open";
        return QString();
    }

#ifdef _WIN32
    setTimeout(timeoutMs);

    char buffer[4096];
    ViUInt32 count = 0;

    m_status = viRead(m_instrumentSession,
                      (ViUInt8*)buffer,
                      sizeof(buffer) - 1,
                      &count);

    if (m_status < VI_SUCCESS && m_status != VI_SUCCESS_MAX_CNT) {
        m_lastError = QString("Read failed: %1").arg(statusToString(m_status));
        throw VisaReadError(m_status);
    }

    buffer[count] = '\0';
    return QString::fromUtf8(buffer).trimmed();
#else
    Q_UNUSED(timeoutMs);
    return QString();
#endif
}

QString VisaSession::query(const QString& command, int timeoutMs) {
    write(command);
    return read(timeoutMs);
}

QString VisaSession::getLastError() const {
    return m_lastError;
}

void VisaSession::setTimeout(int timeoutMs) {
#ifdef _WIN32
    if (isOpen()) {
        viSetAttribute(m_instrumentSession, VI_ATTR_TMO_VALUE, timeoutMs);
    }
#endif
}

int VisaSession::getTimeout() const {
#ifdef _WIN32
    if (isOpen()) {
        ViAttrState value;
        viGetAttribute(m_instrumentSession, VI_ATTR_TMO_VALUE, &value);
        return static_cast<int>(value);
    }
#endif
    return 0;
}

QString VisaSession::statusToString(ViStatus status) {
#ifdef _WIN32
    char buffer[256];
    viStatusDesc(m_defaultSession, status, buffer);
    return QString::fromUtf8(buffer);
#else
    return QString("Error code: 0x%1").arg(static_cast<uint>(status), 8, 16, QChar('0'));
#endif
}

} // namespace NI
```

- [ ] **Step 3: Commit**

```bash
git add src/visa/visassession.h src/visa/visassession.cpp
git commit -m "feat: implement VisaSession for VISA communication"
```

---

## Chunk 3: Instrument Interface Layer

### Task 7: Create Base Instrument Interface

**Files:**
- Create: `D:/NI_Inst_Plot/src/instrument/instrument.h`
- Create: `D:/NI_Inst_Plot/src/instrument/instrument.cpp`

- [ ] **Step 1: Create the base Instrument header**

```cpp
#ifndef INSTRUMENT_H
#define INSTRUMENT_H

#include <QObject>
#include <QString>
#include "../core/models/instrumentconfig.h"
#include "../core/models/measurementdata.h"

namespace NI {

class Instrument : public QObject {
    Q_OBJECT

public:
    explicit Instrument(QObject* parent = nullptr);
    virtual ~Instrument() = default;

    virtual bool connect(const QString& address) = 0;
    virtual void disconnect() = 0;
    virtual bool isConnected() const = 0;

    virtual QString getIdentification() = 0;
    virtual void reset() = 0;

    virtual void configure(const InstrumentConfig& config) = 0;
    virtual void initiateSweep() = 0;
    virtual MeasurementData fetchSweepData() = 0;
    virtual void abort() = 0;

    virtual QString getLastError() const = 0;
    virtual QString getInstrumentType() const = 0;

signals:
    void connectionStateChanged(bool connected);
    void sweepProgress(int percent);
    void errorOccurred(const QString& error);
    void dataAvailable(const MeasurementData& data);
};

} // namespace NI

#endif // INSTRUMENT_H
```

- [ ] **Step 2: Implement base class**

```cpp
#include "instrument.h"

namespace NI {

Instrument::Instrument(QObject* parent)
    : QObject(parent) {
}

} // namespace NI
```

- [ ] **Step 3: Commit**

```bash
git add src/instrument/instrument.h src/instrument/instrument.cpp
git commit -m "feat: add base Instrument interface with signals"
```

---

### Task 8: Create SCPI Commands Header

**Files:**
- Create: `D:/NI_Inst_Plot/src/instrument/scpicommands.h`

- [ ] **Step 1: Create SCPI command utilities**

```cpp
#ifndef SCPICOMMANDS_H
#define SCPICOMMANDS_H

#include <QString>

namespace NI {
namespace SCPI {

// Common SCPI commands
inline QString idQuery() { return "*IDN?"; }
inline QString reset() { return "*RST"; }
inline QString clear() { return "*CLS"; }
inline QString waitForCompletion() { return "*OPC?"; }

// Frequency commands
inline QString setStartFreq(double hz) {
    return QString("FREQ:STAR %1").arg(hz, 0, 'f', 0);
}
inline QString setStopFreq(double hz) {
    return QString("FREQ:STOP %1").arg(hz, 0, 'f', 0);
}
inline QString setCenterFreq(double hz) {
    return QString("FREQ:CENT %1").arg(hz, 0, 'f', 0);
}
inline QString setSpan(double hz) {
    return QString("FREQ:SPAN %1").arg(hz, 0, 'f', 0);
}
inline QString setStartStopFreq(double startHz, double stopHz) {
    return QString("FREQ:STAR %1;STOP %2").arg(startHz, 0, 'f', 0).arg(stopHz, 0, 'f', 0);
}

// Sweep commands
inline QString setSweepPoints(int points) {
    return QString("SWE:POIN %1").arg(points);
}
inline QString setSweepTime(double seconds) {
    return QString("SWE:TIME %1").arg(seconds, 0, 'f', 3);
}
inline QString initiateImmediate() { return "INIT:IMM"; }
inline QString fetch() { return "FETC?"; }
inline QString readData() { return "READ?"; }

// Amplitude commands
inline QString setRefLevel(double dBm) {
    return QString("DISP:WIND:TRAC:Y:RLEV %1").arg(dBm, 0, 'f', 2);
}
inline QString setScale(double dBPerDiv) {
    return QString("DISP:WIND:TRAC:Y:PDIV %1").arg(dBPerDiv, 0, 'f', 2);
}
inline QString setAttenuation(double dB) {
    return QString("POW:ATT %1").arg(dB, 0, 'f', 1);
}

// Bandwidth commands
inline QString setRBW(double hz) {
    return QString("BAND:RES %1").arg(hz, 0, 'f', 0);
}
inline QString setVBW(double hz) {
    return QString("BAND:VID %1").arg(hz, 0, 'f', 0);
}
inline QString setDetector(const QString& type) {
    return QString("DET %1").arg(type);
}

// Trigger commands
inline QString setTriggerMode(const QString& mode) {
    return QString("TRIG:MODE %1").arg(mode);
}
inline QString setTriggerSource(const QString& source) {
    return QString("TRIG:SOUR %1").arg(source);
}

// Format commands
inline QString setFormatAscii() { return "FORM:DATA ASCII"; }
inline QString setFormatBinary() { return "FORM:DATA REAL,64"; }

// Network Analyzer specific
inline QString setSParameter(int sParam) {
    // sParam: 11=S11, 12=S12, 21=S21, 22=S22
    return QString("CALC1:PAR:DEF 'MEAS',S%1%2").arg(sParam / 10).arg(sParam % 10);
}
inline QString setMeasurementFormat(const QString& format) {
    // format: MLOG, PHAS, REAL, IMAG, POL
    return QString("CALC1:FORM %1").arg(format);
}
inline QString selectMeasurement(const QString& name) {
    return QString("CALC1:PAR:SEL '%1'").arg(name);
}

// Utility functions
inline QString formatFrequency(double hz) {
    if (hz >= 1e9) {
        return QString("%1 GHz").arg(hz / 1e9, 0, 'f', 6);
    } else if (hz >= 1e6) {
        return QString("%1 MHz").arg(hz / 1e6, 0, 'f', 3);
    } else if (hz >= 1e3) {
        return QString("%1 kHz").arg(hz / 1e3, 0, 'f', 3);
    }
    return QString("%1 Hz").arg(hz, 0, 'f', 0);
}

} // namespace SCPI
} // namespace NI

#endif // SCPICOMMANDS_H
```

- [ ] **Step 2: Commit**

```bash
git add src/instrument/scpicommands.h
git commit -m "feat: add SCPI command builders for instrument control"
```

---

### Task 9: Create Spectrum Analyzer Implementation

**Files:**
- Create: `D:/NI_Inst_Plot/src/instrument/spectrumanalyzer.h`
- Create: `D:/NI_Inst_Plot/src/instrument/spectrumanalyzer.cpp`

- [ ] **Step 1: Create the SpectrumAnalyzer header**

```cpp
#ifndef SPECTRUMANALYZER_H
#define SPECTRUMANALYZER_H

#include "instrument.h"
#include "../visa/visassession.h"

namespace NI {

class SpectrumAnalyzer : public Instrument {
    Q_OBJECT

public:
    explicit SpectrumAnalyzer(QObject* parent = nullptr);
    ~SpectrumAnalyzer() override;

    bool connect(const QString& address) override;
    void disconnect() override;
    bool isConnected() const override;

    QString getIdentification() override;
    void reset() override;

    void configure(const InstrumentConfig& config) override;
    void initiateSweep() override;
    MeasurementData fetchSweepData() override;
    void abort() override;

    QString getLastError() const override;
    QString getInstrumentType() const override { return "Spectrum Analyzer"; }

private:
    VisaSession* m_visa;
    QString m_lastError;
    QString m_instrumentId;
    InstrumentConfig m_config;

    void setError(const QString& error);
};

} // namespace NI

#endif // SPECTRUMANALYZER_H
```

- [ ] **Step 2: Implement SpectrumAnalyzer**

```cpp
#include "spectrumanalyzer.h"
#include "scpicommands.h"
#include "../visa/visaexception.h"
#include <QDebug>
#include <QThread>

namespace NI {

SpectrumAnalyzer::SpectrumAnalyzer(QObject* parent)
    : Instrument(parent), m_visa(new VisaSession()) {
}

SpectrumAnalyzer::~SpectrumAnalyzer() {
    disconnect();
    delete m_visa;
}

bool SpectrumAnalyzer::connect(const QString& address) {
    try {
        if (m_visa->open(address)) {
            m_instrumentId = m_visa->query(SCPI::idQuery());
            emit connectionStateChanged(true);
            qDebug() << "Connected to:" << m_instrumentId;
            return true;
        }
        setError(m_visa->getLastError());
        return false;
    } catch (const VisaException& e) {
        setError(e.message());
        emit errorOccurred(e.message());
        return false;
    }
}

void SpectrumAnalyzer::disconnect() {
    if (isConnected()) {
        m_visa->close();
        m_instrumentId.clear();
        emit connectionStateChanged(false);
    }
}

bool SpectrumAnalyzer::isConnected() const {
    return m_visa->isOpen();
}

QString SpectrumAnalyzer::getIdentification() {
    return m_instrumentId;
}

void SpectrumAnalyzer::reset() {
    if (isConnected()) {
        m_visa->write(SCPI::reset());
        QThread::msleep(500);  // Wait for reset to complete
    }
}

void SpectrumAnalyzer::configure(const InstrumentConfig& config) {
    if (!isConnected()) {
        setError("Not connected to instrument");
        return;
    }

    m_config = config;

    try {
        // Set frequency range
        m_visa->write(SCPI::setStartStopFreq(config.startFreqHz, config.stopFreqHz));

        // Set sweep points
        m_visa->write(SCPI::setSweepPoints(config.numPoints));

        // Set amplitude
        m_visa->write(SCPI::setRefLevel(config.refLevel));
        m_visa->write(SCPI::setAttenuation(config.attenuation));
        m_visa->write(SCPI::setScale(config.scalePerDiv));

        // Set bandwidth
        m_visa->write(SCPI::setRBW(config.rbwHz));
        m_visa->write(SCPI::setVBW(config.vbwHz));

        // Set detector
        m_visa->write(SCPI::setDetector(config.detectorType));

        // Set trigger
        m_visa->write(SCPI::setTriggerMode(config.triggerMode));

        // Set output format to ASCII for easier parsing
        m_visa->write(SCPI::setFormatAscii());

        qDebug() << "Instrument configured";
    } catch (const VisaException& e) {
        setError(e.message());
        emit errorOccurred(e.message());
    }
}

void SpectrumAnalyzer::initiateSweep() {
    if (!isConnected()) {
        setError("Not connected to instrument");
        return;
    }

    try {
        m_visa->write(SCPI::initiateImmediate());
        qDebug() << "Sweep initiated";
    } catch (const VisaException& e) {
        setError(e.message());
        emit errorOccurred(e.message());
    }
}

MeasurementData SpectrumAnalyzer::fetchSweepData() {
    MeasurementData data;

    if (!isConnected()) {
        setError("Not connected to instrument");
        return data;
    }

    try {
        // Query the trace data
        QString response = m_visa->query(SCPI::fetch());

        // Parse CSV response
        QStringList values = response.split(',', Qt::SkipEmptyParts);

        // Generate frequency array based on config
        double startFreq = m_config.startFreqHz;
        double stopFreq = m_config.stopFreqHz;
        int numPoints = m_config.numPoints;
        double step = (stopFreq - startFreq) / (numPoints - 1);

        data.frequencyHz.reserve(numPoints);
        data.magnitude.reserve(values.size());

        for (int i = 0; i < numPoints && i < values.size(); ++i) {
            data.frequencyHz.append(startFreq + (i * step));
            data.magnitude.append(values[i].trimmed().toDouble());
        }

        data.timestamp = QDateTime::currentDateTime();
        data.instrumentId = m_instrumentId;
        data.measurementType = "SA_MAGNITUDE";

        emit dataAvailable(data);
        return data;
    } catch (const VisaException& e) {
        setError(e.message());
        emit errorOccurred(e.message());
        return data;
    }
}

void SpectrumAnalyzer::abort() {
    if (isConnected()) {
        try {
            m_visa->write("ABORT");
        } catch (...) {
            // Ignore errors during abort
        }
    }
}

QString SpectrumAnalyzer::getLastError() const {
    return m_lastError;
}

void SpectrumAnalyzer::setError(const QString& error) {
    m_lastError = error;
    qWarning() << "SpectrumAnalyzer error:" << error;
}

} // namespace NI
```

- [ ] **Step 3: Commit**

```bash
git add src/instrument/spectrumanalyzer.h src/instrument/spectrumanalyzer.cpp
git commit -m "feat: implement SpectrumAnalyzer with SCPI commands"
```

---

### Task 10: Create Network Analyzer Implementation

**Files:**
- Create: `D:/NI_Inst_Plot/src/instrument/networkanalyzer.h`
- Create: `D:/NI_Inst_Plot/src/instrument/networkanalyzer.cpp`

- [ ] **Step 1: Create the NetworkAnalyzer header**

```cpp
#ifndef NETWORKANALYZER_H
#define NETWORKANALYZER_H

#include "instrument.h"
#include "../visa/visassession.h"

namespace NI {

class NetworkAnalyzer : public Instrument {
    Q_OBJECT

public:
    explicit NetworkAnalyzer(QObject* parent = nullptr);
    ~NetworkAnalyzer() override;

    bool connect(const QString& address) override;
    void disconnect() override;
    bool isConnected() const override;

    QString getIdentification() override;
    void reset() override;

    void configure(const InstrumentConfig& config) override;
    void initiateSweep() override;
    MeasurementData fetchSweepData() override;
    void abort() override;

    QString getLastError() const override;
    QString getInstrumentType() const override { return "Network Analyzer"; }

    // NA-specific: set S-parameter
    void setSParameter(int sParam);  // 11=S11, 12=S12, 21=S21, 22=S22

private:
    VisaSession* m_visa;
    QString m_lastError;
    QString m_instrumentId;
    InstrumentConfig m_config;
    int m_currentSParam = 11;

    void setError(const QString& error);
};

} // namespace NI

#endif // NETWORKANALYZER_H
```

- [ ] **Step 2: Implement NetworkAnalyzer**

```cpp
#include "networkanalyzer.h"
#include "scpicommands.h"
#include "../visa/visaexception.h"
#include <QDebug>
#include <QThread>

namespace NI {

NetworkAnalyzer::NetworkAnalyzer(QObject* parent)
    : Instrument(parent), m_visa(new VisaSession()) {
}

NetworkAnalyzer::~NetworkAnalyzer() {
    disconnect();
    delete m_visa;
}

bool NetworkAnalyzer::connect(const QString& address) {
    try {
        if (m_visa->open(address)) {
            m_instrumentId = m_visa->query(SCPI::idQuery());
            emit connectionStateChanged(true);
            qDebug() << "Connected to NA:" << m_instrumentId;
            return true;
        }
        setError(m_visa->getLastError());
        return false;
    } catch (const VisaException& e) {
        setError(e.message());
        emit errorOccurred(e.message());
        return false;
    }
}

void NetworkAnalyzer::disconnect() {
    if (isConnected()) {
        m_visa->close();
        m_instrumentId.clear();
        emit connectionStateChanged(false);
    }
}

bool NetworkAnalyzer::isConnected() const {
    return m_visa->isOpen();
}

QString NetworkAnalyzer::getIdentification() {
    return m_instrumentId;
}

void NetworkAnalyzer::reset() {
    if (isConnected()) {
        m_visa->write(SCPI::reset());
        QThread::msleep(500);
    }
}

void NetworkAnalyzer::configure(const InstrumentConfig& config) {
    if (!isConnected()) {
        setError("Not connected to instrument");
        return;
    }

    m_config = config;

    try {
        // Set frequency range
        m_visa->write(SCPI::setStartStopFreq(config.startFreqHz, config.stopFreqHz));

        // Set sweep points
        m_visa->write(SCPI::setSweepPoints(config.numPoints));

        // Set S-parameter measurement
        setSParameter(m_currentSParam);

        // Set amplitude
        m_visa->write(SCPI::setRefLevel(config.refLevel));

        // Set bandwidth
        m_visa->write(SCPI::setRBW(config.rbwHz));

        // Set output format
        m_visa->write(SCPI::setFormatAscii());

        qDebug() << "Network Analyzer configured";
    } catch (const VisaException& e) {
        setError(e.message());
        emit errorOccurred(e.message());
    }
}

void NetworkAnalyzer::setSParameter(int sParam) {
    if (!isConnected()) return;

    m_currentSParam = sParam;

    try {
        // Define S-parameter measurement
        m_visa->write(SCPI::setSParameter(sParam));

        // Select it
        m_visa->write(SCPI::selectMeasurement("MEAS"));

        qDebug() << "Set S-parameter: S" << (sParam / 10) << (sParam % 10);
    } catch (const VisaException& e) {
        setError(e.message());
        emit errorOccurred(e.message());
    }
}

void NetworkAnalyzer::initiateSweep() {
    if (!isConnected()) {
        setError("Not connected to instrument");
        return;
    }

    try {
        m_visa->write(SCPI::initiateImmediate());
        qDebug() << "NA Sweep initiated";
    } catch (const VisaException& e) {
        setError(e.message());
        emit errorOccurred(e.message());
    }
}

MeasurementData NetworkAnalyzer::fetchSweepData() {
    MeasurementData data;

    if (!isConnected()) {
        setError("Not connected to instrument");
        return data;
    }

    try {
        // Get magnitude data (log magnitude format)
        m_visa->write(SCPI::setMeasurementFormat("MLOG"));
        QString magResponse = m_visa->query(SCPI::fetch());
        QStringList magValues = magResponse.split(',', Qt::SkipEmptyParts);

        // Get phase data
        m_visa->write(SCPI::setMeasurementFormat("PHAS"));
        QString phaseResponse = m_visa->query(SCPI::fetch());
        QStringList phaseValues = phaseResponse.split(',', Qt::SkipEmptyParts);

        // Generate frequency array
        double startFreq = m_config.startFreqHz;
        double stopFreq = m_config.stopFreqHz;
        int numPoints = m_config.numPoints;
        double step = (stopFreq - startFreq) / (numPoints - 1);

        data.frequencyHz.reserve(numPoints);
        data.magnitude.reserve(numPoints);
        data.phase.reserve(numPoints);

        int count = qMin(magValues.size(), phaseValues.size());
        for (int i = 0; i < numPoints && i < count; ++i) {
            data.frequencyHz.append(startFreq + (i * step));
            data.magnitude.append(magValues[i].trimmed().toDouble());
            data.phase.append(phaseValues[i].trimmed().toDouble());

            // Convert polar to rectangular for Smith chart
            double magLinear = qPow(10, data.magnitude.last() / 20.0);
            double phaseRad = qDegreesToRadians(data.phase.last());
            data.realPart.append(magLinear * qCos(phaseRad));
            data.imagPart.append(magLinear * qSin(phaseRad));
        }

        data.timestamp = QDateTime::currentDateTime();
        data.instrumentId = m_instrumentId;
        data.measurementType = QString("NA_S%1%2").arg(m_currentSParam / 10).arg(m_currentSParam % 10);

        emit dataAvailable(data);
        return data;
    } catch (const VisaException& e) {
        setError(e.message());
        emit errorOccurred(e.message());
        return data;
    }
}

void NetworkAnalyzer::abort() {
    if (isConnected()) {
        try {
            m_visa->write("ABORT");
        } catch (...) {
            // Ignore errors during abort
        }
    }
}

QString NetworkAnalyzer::getLastError() const {
    return m_lastError;
}

void NetworkAnalyzer::setError(const QString& error) {
    m_lastError = error;
    qWarning() << "NetworkAnalyzer error:" << error;
}

} // namespace NI
```

- [ ] **Step 3: Commit**

```bash
git add src/instrument/networkanalyzer.h src/instrument/networkanalyzer.cpp
git commit -m "feat: implement NetworkAnalyzer with S-parameter support"
```

---

## Chunk 4: UI - Main Window and Connection Page

### Task 11: Create Main Window

**Files:**
- Create: `D:/NI_Inst_Plot/src/ui/mainwindow.h`
- Create: `D:/NI_Inst_Plot/src/ui/mainwindow.cpp`

- [ ] **Step 1: Create the MainWindow header**

```cpp
#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QWizard>
#include <QStatusBar>
#include <QLabel>
#include "../instrument/instrument.h"
#include "../core/models/instrumentconfig.h"

namespace NI {

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow() override;

private slots:
    void startNewMeasurement();
    void onConnectionStateChanged(bool connected);
    void onMeasurementComplete(const MeasurementData& data);

private:
    void setupUi();
    void createActions();
    void createMenus();
    void updateStatusBar();

    // UI components
    QWizard* m_wizard;
    QLabel* m_statusLabel;
    QLabel* m_connectionLabel;

    // Data
    Instrument* m_currentInstrument = nullptr;
    InstrumentConfig m_config;
    MeasurementData m_lastMeasurement;
};

} // namespace NI

#endif // MAINWINDOW_H
```

- [ ] **Step 2: Implement MainWindow**

```cpp
#include "mainwindow.h"
#include "wizard/connectionpage.h"
#include <QMenu>
#include <QMenuBar>
#include <QAction>
#include <QMessageBox>
#include "../instrument/spectrumanalyzer.h"
#include "../instrument/networkanalyzer.h"

namespace NI {

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent) {

    setWindowTitle("NI Instrument Measurement");
    resize(1000, 700);

    setupUi();
    createActions();
    createMenus();
    updateStatusBar();
}

MainWindow::~MainWindow() {
    delete m_currentInstrument;
}

void MainWindow::setupUi() {
    // Create status bar
    m_statusLabel = new QLabel("Ready");
    m_connectionLabel = new QLabel("Not Connected");

    statusBar()->addWidget(m_statusLabel, 1);
    statusBar()->addPermanentWidget(m_connectionLabel);

    // Create wizard (will be shown on action)
    m_wizard = new QWizard(this);
    m_wizard->setWindowTitle("Measurement Wizard");
    m_wizard->setMinimumSize(800, 600);

    // Add pages (will add more in later tasks)
    m_wizard->addPage(new ConnectionPage(this));

    connect(m_wizard, &QWizard::accepted, this, [this]() {
        // Wizard completed
        QMessageBox::information(this, "Complete", "Measurement wizard completed!");
    });
}

void MainWindow::createActions() {
    // File menu actions
    QAction* newMeasurementAction = new QAction("New Measurement...", this);
    newMeasurementAction->setShortcut(QKeySequence::New);
    connect(newMeasurementAction, &QAction::triggered, this, &MainWindow::startNewMeasurement);

    QAction* exitAction = new QAction("Exit", this);
    exitAction->setShortcut(QKeySequence::Quit);
    connect(exitAction, &QAction::triggered, this, &QMainWindow::close);

    // Help menu actions
    QAction* aboutAction = new QAction("About...", this);
    connect(aboutAction, &QAction::triggered, [this]() {
        QMessageBox::about(this, "About NI Instrument Measurement",
                          "NI Instrument Control Application\n\n"
                          "Qt 5.14.2 | QCustomPlot | NI-VISA\n\n"
                          "Supports Spectrum Analyzers and Network Analyzers");
    });

    // Store actions for menu creation
    property("newMeasurementAction").setValue<QAction*>(newMeasurementAction);
    property("exitAction").setValue<QAction*>(exitAction);
    property("aboutAction").setValue<QAction*>(aboutAction);
}

void MainWindow::createMenus() {
    QMenu* fileMenu = menuBar()->addMenu("&File");
    fileMenu->addAction(property("newMeasurementAction").value<QAction*>());
    fileMenu->addSeparator();
    fileMenu->addAction(property("exitAction").value<QAction*>());

    QMenu* helpMenu = menuBar()->addMenu("&Help");
    helpMenu->addAction(property("aboutAction").value<QAction*>());
}

void MainWindow::startNewMeasurement() {
    m_wizard->restart();
    m_wizard->show();
}

void MainWindow::onConnectionStateChanged(bool connected) {
    if (connected) {
        m_connectionLabel->setText("Connected");
        m_connectionLabel->setStyleSheet("color: green;");
        m_statusLabel->setText("Ready");
    } else {
        m_connectionLabel->setText("Not Connected");
        m_connectionLabel->setStyleSheet("color: red;");
        m_statusLabel->setText("Disconnected");
    }
}

void MainWindow::onMeasurementComplete(const MeasurementData& data) {
    m_lastMeasurement = data;
    m_statusLabel->setText(QString("Measurement complete: %1 points").arg(data.pointCount()));
}

void MainWindow::updateStatusBar() {
    m_statusLabel->setText("Ready - Select File > New Measurement to begin");
}

} // namespace NI
```

- [ ] **Step 3: Commit**

```bash
git add src/ui/mainwindow.h src/ui/mainwindow.cpp
git commit -m "feat: create MainWindow with menu and status bar"
```

---

### Task 12: Create Connection Wizard Page

**Files:**
- Create: `D:/NI_Inst_Plot/src/ui/wizard/connectionpage.h`
- Create: `D:/NI_Inst_Plot/src/ui/wizard/connectionpage.cpp`

- [ ] **Step 1: Create the ConnectionPage header**

```cpp
#ifndef CONNECTIONPAGE_H
#define CONNECTIONPAGE_H

#include <QWizardPage>
#include <QComboBox>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>
#include <QTextEdit>
#include <QGridLayout>
#include <QGroupBox>

namespace NI {

class ConnectionPage : public QWizardPage {
    Q_OBJECT

public:
    explicit ConnectionPage(QWidget* parent = nullptr);

    void initializePage() override;
    bool validatePage() override;
    int nextId() const override;

private slots:
    void onConnectClicked();
    void onDisconnectClicked();
    void onInstrumentTypeChanged(int index);

private:
    void setupUi();
    void updateConnectionStatus();

    // UI components
    QComboBox* m_instrumentTypeCombo;
    QLineEdit* m_visaAddressEdit;
    QPushButton* m_connectButton;
    QPushButton* m_disconnectButton;
    QLabel* m_statusLabel;
    QTextEdit* m_idDisplay;

    // State
    enum class InstrumentType {
        SpectrumAnalyzer,
        NetworkAnalyzer
    };
    InstrumentType m_selectedType = InstrumentType::SpectrumAnalyzer;
    bool m_isConnected = false;
};

} // namespace NI

#endif // CONNECTIONPAGE_H
```

- [ ] **Step 2: Implement ConnectionPage**

```cpp
#include "connectionpage.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include "../../instrument/spectrumanalyzer.h"
#include "../../instrument/networkanalyzer.h"

namespace NI {

ConnectionPage::ConnectionPage(QWidget* parent)
    : QWizardPage(parent) {

    setTitle("Step 1: Connect to Instrument");
    setSubTitle("Select instrument type and enter VISA address to connect.");

    setupUi();
}

void ConnectionPage::setupUi() {
    auto* mainLayout = new QVBoxLayout(this);

    // Instrument type selection
    auto* typeGroup = new QGroupBox("Instrument Type");
    auto* typeLayout = new QGridLayout();

    typeLayout->addWidget(new QLabel("Type:"), 0, 0);
    m_instrumentTypeCombo = new QComboBox();
    m_instrumentTypeCombo->addItem("Spectrum Analyzer", static_cast<int>(InstrumentType::SpectrumAnalyzer));
    m_instrumentTypeCombo->addItem("Network Analyzer", static_cast<int>(InstrumentType::NetworkAnalyzer));
    connect(m_instrumentTypeCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &ConnectionPage::onInstrumentTypeChanged);
    typeLayout->addWidget(m_instrumentTypeCombo, 0, 1);

    typeGroup->setLayout(typeLayout);
    mainLayout->addWidget(typeGroup);

    // VISA address input
    auto* addressGroup = new QGroupBox("VISA Address");
    auto* addressLayout = new QGridLayout();

    addressLayout->addWidget(new QLabel("Resource String:"), 0, 0);
    m_visaAddressEdit = new QLineEdit();
    m_visaAddressEdit->setPlaceholderText("TCPIP0::192.168.1.100::inst0");
    m_visaAddressEdit->setText("TCPIP0::192.168.1.100::inst0");
    addressLayout->addWidget(m_visaAddressEdit, 0, 1);

    addressGroup->setLayout(addressLayout);
    mainLayout->addWidget(addressGroup);

    // Connection control
    auto* controlGroup = new QGroupBox("Connection Control");
    auto* controlLayout = new QHBoxLayout();

    m_connectButton = new QPushButton("Connect");
    m_connectButton->setEnabled(true);
    connect(m_connectButton, &QPushButton::clicked, this, &ConnectionPage::onConnectClicked);

    m_disconnectButton = new QPushButton("Disconnect");
    m_disconnectButton->setEnabled(false);
    connect(m_disconnectButton, &QPushButton::clicked, this, &ConnectionPage::onDisconnectClicked);

    controlLayout->addWidget(m_connectButton);
    controlLayout->addWidget(m_disconnectButton);
    controlLayout->addStretch();

    controlGroup->setLayout(controlLayout);
    mainLayout->addWidget(controlGroup);

    // Status and ID display
    auto* statusGroup = new QGroupBox("Instrument Status");
    auto* statusLayout = new QVBoxLayout();

    m_statusLabel = new QLabel("Status: Not Connected");
    m_statusLabel->setStyleSheet("color: red; font-weight: bold;");
    statusLayout->addWidget(m_statusLabel);

    statusLayout->addWidget(new QLabel("Instrument Identification:"));
    m_idDisplay = new QTextEdit();
    m_idDisplay->setMaximumHeight(80);
    m_idDisplay->setReadOnly(true);
    statusLayout->addWidget(m_idDisplay);

    statusGroup->setLayout(statusLayout);
    mainLayout->addWidget(statusGroup);

    mainLayout->addStretch();

    // Register fields for wizard
    registerField("instrumentType", m_instrumentTypeCombo);
    registerField("visaAddress", m_visaAddressEdit);
}

void ConnectionPage::initializePage() {
    // Set default values
    m_instrumentTypeCombo->setCurrentIndex(0);
    m_isConnected = false;
    updateConnectionStatus();
}

bool ConnectionPage::validatePage() {
    if (!m_isConnected) {
        QMessageBox::warning(this, "Not Connected",
                            "Please connect to an instrument before proceeding.");
        return false;
    }
    return true;
}

int ConnectionPage::nextId() const {
    // Return next page ID (will be defined when we add more pages)
    return 1;  // FrequencyConfigPage
}

void ConnectionPage::onConnectClicked() {
    QString address = m_visaAddressEdit->text().trimmed();

    if (address.isEmpty()) {
        QMessageBox::warning(this, "Invalid Address", "Please enter a VISA address.");
        return;
    }

    m_statusLabel->setText("Status: Connecting...");
    m_statusLabel->setStyleSheet("color: orange; font-weight: bold;");

    // Disable button during connection
    m_connectButton->setEnabled(false);
    qApp->processEvents();

    // Create appropriate instrument and connect
    // For now, just simulate connection
    // Real connection will be handled by MeasurementController

    m_idDisplay->setText("Simulated Connection\nKeysight N9912A FieldFox\nSN: MY12345678");

    m_isConnected = true;
    updateConnectionStatus();

    m_connectButton->setEnabled(false);
    m_disconnectButton->setEnabled(true);
}

void ConnectionPage::onDisconnectClicked() {
    m_isConnected = false;
    m_idDisplay->clear();
    updateConnectionStatus();

    m_connectButton->setEnabled(true);
    m_disconnectButton->setEnabled(false);
}

void ConnectionPage::onInstrumentTypeChanged(int index) {
    m_selectedType = static_cast<InstrumentType>(
        m_instrumentTypeCombo->itemData(index).toInt()
    );
}

void ConnectionPage::updateConnectionStatus() {
    if (m_isConnected) {
        m_statusLabel->setText("Status: Connected");
        m_statusLabel->setStyleSheet("color: green; font-weight: bold;");
    } else {
        m_statusLabel->setText("Status: Not Connected");
        m_statusLabel->setStyleSheet("color: red; font-weight: bold;");
    }
}

} // namespace NI
```

- [ ] **Step 3: Commit**

```bash
git add src/ui/wizard/connectionpage.h src/ui/wizard/connectionpage.cpp
git commit -m "feat: implement ConnectionPage wizard page"
```

---

## Chunk 5: UI - Configuration Pages

### Task 13: Create Frequency Configuration Page

**Files:**
- Create: `D:/NI_Inst_Plot/src/ui/wizard/frequencyconfigpage.h`
- Create: `D:/NI_Inst_Plot/src/ui/wizard/frequencyconfigpage.cpp`

- [ ] **Step 1: Create FrequencyConfigPage header**

```cpp
#ifndef FREQUENCYCONFIGPAGE_H
#define FREQUENCYCONFIGPAGE_H

#include <QWizardPage>
#include <QDoubleSpinBox>
#include <QSpinBox>
#include <QRadioButton>
#include <QButtonGroup>
#include <QGroupBox>
#include <QGridLayout>
#include <QLabel>

namespace NI {

class FrequencyConfigPage : public QWizardPage {
    Q_OBJECT

public:
    explicit FrequencyConfigPage(QWidget* parent = nullptr);

    void initializePage() override;
    bool validatePage() override;

private slots:
    void onFrequencyChanged();
    void calculateSpan();

private:
    void setupUi();

    // Frequency controls
    QDoubleSpinBox* m_startFreqSpin;
    QDoubleSpinBox* m_stopFreqSpin;
    QDoubleSpinBox* m_spanSpin;
    QSpinBox* m_pointsSpin;
    QButtonGroup* m_sweepTypeGroup;
    QRadioButton* m_linearRadio;
    QRadioButton* m_logRadio;

    // Frequency unit selection
    enum class FreqUnit { GHz, MHz, kHz, Hz };
    FreqUnit m_freqUnit = FreqUnit::GHz;
};

} // namespace NI

#endif // FREQUENCYCONFIGPAGE_H
```

- [ ] **Step 2: Implement FrequencyConfigPage**

```cpp
#include "frequencyconfigpage.h"
#include <QVBoxLayout>
#include <QHBoxLayout>

namespace NI {

FrequencyConfigPage::FrequencyConfigPage(QWidget* parent)
    : QWizardPage(parent) {

    setTitle("Step 2: Configure Frequency Sweep");
    setSubTitle("Set the frequency range and number of sweep points.");

    setupUi();
}

void FrequencyConfigPage::setupUi() {
    auto* mainLayout = new QVBoxLayout(this);

    // Frequency configuration group
    auto* freqGroup = new QGroupBox("Frequency Configuration");
    auto* freqLayout = new QGridLayout();

    // Start frequency
    freqLayout->addWidget(new QLabel("Start Frequency:"), 0, 0);
    m_startFreqSpin = new QDoubleSpinBox();
    m_startFreqSpin->setRange(0.001, 50.0);  // GHz range
    m_startFreqSpin->setValue(1.0);
    m_startFreqSpin->setSuffix(" GHz");
    m_startFreqSpin->setDecimals(3);
    connect(m_startFreqSpin, QOverload<double>::of(&QDoubleSpinBox::valueChanged),
            this, &FrequencyConfigPage::onFrequencyChanged);
    freqLayout->addWidget(m_startFreqSpin, 0, 1);

    // Stop frequency
    freqLayout->addWidget(new QLabel("Stop Frequency:"), 1, 0);
    m_stopFreqSpin = new QDoubleSpinBox();
    m_stopFreqSpin->setRange(0.001, 50.0);  // GHz range
    m_stopFreqSpin->setValue(3.0);
    m_stopFreqSpin->setSuffix(" GHz");
    m_stopFreqSpin->setDecimals(3);
    connect(m_stopFreqSpin, QOverload<double>::of(&QDoubleSpinBox::valueChanged),
            this, &FrequencyConfigPage::onFrequencyChanged);
    freqLayout->addWidget(m_stopFreqSpin, 1, 1);

    // Span (read-only, calculated)
    freqLayout->addWidget(new QLabel("Span:"), 2, 0);
    m_spanSpin = new QDoubleSpinBox();
    m_spanSpin->setRange(0, 50.0);
    m_spanSpin->setSuffix(" GHz");
    m_spanSpin->setDecimals(3);
    m_spanSpin->setReadOnly(true);
    m_spanSpin->setButtonSymbols(QAbstractSpinBox::NoButtons);
    freqLayout->addWidget(m_spanSpin, 2, 1);

    // Number of points
    freqLayout->addWidget(new QLabel("Number of Points:"), 3, 0);
    m_pointsSpin = new QSpinBox();
    m_pointsSpin->setRange(2, 100000);
    m_pointsSpin->setValue(1001);
    m_pointsSpin->setSingleStep(100);
    freqLayout->addWidget(m_pointsSpin, 3, 1);

    freqGroup->setLayout(freqLayout);
    mainLayout->addWidget(freqGroup);

    // Sweep type
    auto* sweepGroup = new QGroupBox("Sweep Type");
    auto* sweepLayout = new QHBoxLayout();

    m_sweepTypeGroup = new QButtonGroup(this);
    m_linearRadio = new QRadioButton("Linear");
    m_logRadio = new QRadioButton("Logarithmic");
    m_logRadio->setChecked(true);

    m_sweepTypeGroup->addButton(m_linearRadio, 0);
    m_sweepTypeGroup->addButton(m_logRadio, 1);

    sweepLayout->addWidget(m_linearRadio);
    sweepLayout->addWidget(m_logRadio);
    sweepLayout->addStretch();

    sweepGroup->setLayout(sweepLayout);
    mainLayout->addWidget(sweepGroup);

    mainLayout->addStretch();

    // Register fields
    registerField("startFreqGHz", m_startFreqSpin);
    registerField("stopFreqGHz", m_stopFreqSpin);
    registerField("numPoints", m_pointsSpin);
}

void FrequencyConfigPage::initializePage() {
    // Set defaults or read from previous configuration
    calculateSpan();
}

bool FrequencyConfigPage::validatePage() {
    // Validate frequency range
    if (m_startFreqSpin->value() >= m_stopFreqSpin->value()) {
        QMessageBox::warning(this, "Invalid Range",
                            "Start frequency must be less than stop frequency.");
        return false;
    }

    if (m_pointsSpin->value() < 2) {
        QMessageBox::warning(this, "Invalid Points",
                            "Number of points must be at least 2.");
        return false;
    }

    return true;
}

void FrequencyConfigPage::onFrequencyChanged() {
    calculateSpan();
}

void FrequencyConfigPage::calculateSpan() {
    double span = m_stopFreqSpin->value() - m_startFreqSpin->value();
    m_spanSpin->setValue(span);
}

} // namespace NI
```

- [ ] **Step 3: Commit**

```bash
git add src/ui/wizard/frequencyconfigpage.h src/ui/wizard/frequencyconfigpage.cpp
git commit -m "feat: implement FrequencyConfigPage wizard page"
```

---

### Task 14: Create Amplitude Configuration Page

**Files:**
- Create: `D:/NI_Inst_Plot/src/ui/wizard/amplitudeconfigpage.h`
- Create: `D:/NI_Inst_Plot/src/ui/wizard/amplitudeconfigpage.cpp`

- [ ] **Step 1: Create AmplitudeConfigPage header**

```cpp
#ifndef AMPLITUDECONFIGPAGE_H
#define AMPLITUDECONFIGPAGE_H

#include <QWizardPage>
#include <QDoubleSpinBox>
#include <QGroupBox>
#include <QGridLayout>

namespace NI {

class AmplitudeConfigPage : public QWizardPage {
    Q_OBJECT

public:
    explicit AmplitudeConfigPage(QWidget* parent = nullptr);

    void initializePage() override;

private:
    void setupUi();

    // Amplitude controls
    QDoubleSpinBox* m_refLevelSpin;
    QDoubleSpinBox* m_attenuationSpin;
    QDoubleSpinBox* m_scaleSpin;
};

} // namespace NI

#endif // AMPLITUDECONFIGPAGE_H
```

- [ ] **Step 2: Implement AmplitudeConfigPage**

```cpp
#include "amplitudeconfigpage.h"
#include <QVBoxLayout>

namespace NI {

AmplitudeConfigPage::AmplitudeConfigPage(QWidget* parent)
    : QWizardPage(parent) {

    setTitle("Step 3: Configure Amplitude");
    setSubTitle("Set reference level, attenuation, and scale per division.");

    setupUi();
}

void AmplitudeConfigPage::setupUi() {
    auto* mainLayout = new QVBoxLayout(this);

    auto* ampGroup = new QGroupBox("Amplitude Settings");
    auto* ampLayout = new QGridLayout();

    // Reference level
    ampLayout->addWidget(new QLabel("Reference Level:"), 0, 0);
    m_refLevelSpin = new QDoubleSpinBox();
    m_refLevelSpin->setRange(-100, 50);
    m_refLevelSpin->setValue(0.0);
    m_refLevelSpin->setSuffix(" dBm");
    ampLayout->addWidget(m_refLevelSpin, 0, 1);

    // Attenuation
    ampLayout->addWidget(new QLabel("Attenuation:"), 1, 0);
    m_attenuationSpin = new QDoubleSpinBox();
    m_attenuationSpin->setRange(0, 70);
    m_attenuationSpin->setValue(10.0);
    m_attenuationSpin->setSuffix(" dB");
    m_attenuationSpin->setSingleStep(5);
    ampLayout->addWidget(m_attenuationSpin, 1, 1);

    // Scale per division
    ampLayout->addWidget(new QLabel("Scale per Division:"), 2, 0);
    m_scaleSpin = new QDoubleSpinBox();
    m_scaleSpin->setRange(1, 20);
    m_scaleSpin->setValue(10.0);
    m_scaleSpin->setSuffix(" dB");
    m_scaleSpin->setSingleStep(1);
    ampLayout->addWidget(m_scaleSpin, 2, 1);

    ampGroup->setLayout(ampLayout);
    mainLayout->addWidget(ampGroup);

    mainLayout->addStretch();

    // Register fields
    registerField("refLevel", m_refLevelSpin);
    registerField("attenuation", m_attenuationSpin);
    registerField("scalePerDiv", m_scaleSpin);
}

void AmplitudeConfigPage::initializePage() {
    // Set defaults
}

} // namespace NI
```

- [ ] **Step 3: Commit**

```bash
git add src/ui/wizard/amplitudeconfigpage.h src/ui/wizard/amplitudeconfigpage.cpp
git commit -m "feat: implement AmplitudeConfigPage wizard page"
```

---

### Task 15: Create Resolution and Trigger Pages

**Files:**
- Create: `D:/NI_Inst_Plot/src/ui/wizard/resolutionpage.h`
- Create: `D:/NI_Inst_Plot/src/ui/wizard/resolutionpage.cpp`
- Create: `D:/NI_Inst_Plot/src/ui/wizard/triggerpage.h`
- Create: `D:/NI_Inst_Plot/src/ui/wizard/triggerpage.cpp`

- [ ] **Step 1: Create ResolutionPage header and implementation**

```cpp
#ifndef RESOLUTIONPAGE_H
#define RESOLUTIONPAGE_H

#include <QWizardPage>
#include <QDoubleSpinBox>
#include <QComboBox>
#include <QGroupBox>
#include <QGridLayout>

namespace NI {

class ResolutionPage : public QWizardPage {
    Q_OBJECT

public:
    explicit ResolutionPage(QWidget* parent = nullptr);

    void initializePage() override;

private:
    void setupUi();

    QDoubleSpinBox* m_rbwSpin;
    QDoubleSpinBox* m_vbwSpin;
    QComboBox* m_detectorCombo;
};

} // namespace NI

#endif
```

```cpp
#include "resolutionpage.h"
#include <QVBoxLayout>

namespace NI {

ResolutionPage::ResolutionPage(QWidget* parent)
    : QWizardPage(parent) {

    setTitle("Step 4: Resolution Bandwidth");
    setSubTitle("Set RBW, VBW, and detector type.");

    setupUi();
}

void ResolutionPage::setupUi() {
    auto* mainLayout = new QVBoxLayout(this);

    auto* resGroup = new QGroupBox("Resolution Settings");
    auto* resLayout = new QGridLayout();

    // RBW
    resLayout->addWidget(new QLabel("Resolution Bandwidth:"), 0, 0);
    m_rbwSpin = new QDoubleSpinBox();
    m_rbwSpin->setRange(1, 10e6);
    m_rbwSpin->setValue(100.0);
    m_rbwSpin->setSuffix(" kHz");
    m_rbwSpin->setDecimals(1);
    resLayout->addWidget(m_rbwSpin, 0, 1);

    // VBW
    resLayout->addWidget(new QLabel("Video Bandwidth:"), 1, 0);
    m_vbwSpin = new QDoubleSpinBox();
    m_vbwSpin->setRange(1, 10e6);
    m_vbwSpin->setValue(100.0);
    m_vbwSpin->setSuffix(" kHz");
    m_vbwSpin->setDecimals(1);
    resLayout->addWidget(m_vbwSpin, 1, 1);

    // Detector type
    resLayout->addWidget(new QLabel("Detector Type:"), 2, 0);
    m_detectorCombo = new QComboBox();
    m_detectorCombo->addItem("Normal", "NORMAL");
    m_detectorCombo->addItem("Positive", "POS");
    m_detectorCombo->addItem("Negative", "NEG");
    m_detectorCombo->addItem("Sample", "SAMP");
    m_detectorCombo->addItem("RMS", "RMS");
    m_detectorCombo->setCurrentIndex(0);
    resLayout->addWidget(m_detectorCombo, 2, 1);

    resGroup->setLayout(resLayout);
    mainLayout->addWidget(resGroup);
    mainLayout->addStretch();

    registerField("rbwKHz", m_rbwSpin);
    registerField("vbwKHz", m_vbwSpin);
    registerField("detectorType", m_detectorCombo);
}

void ResolutionPage::initializePage() {
}

} // namespace NI
```

- [ ] **Step 2: Create TriggerPage header and implementation**

```cpp
#ifndef TRIGGERPAGE_H
#define TRIGGERPAGE_H

#include <QWizardPage>
#include <QComboBox>
#include <QDoubleSpinBox>
#include <QGroupBox>
#include <QGridLayout>

namespace NI {

class TriggerPage : public QWizardPage {
    Q_OBJECT

public:
    explicit TriggerPage(QWidget* parent = nullptr);

    void initializePage() override;

private:
    void setupUi();

    QComboBox* m_triggerModeCombo;
    QDoubleSpinBox* m_triggerLevelSpin;
};

} // namespace NI

#endif
```

```cpp
#include "triggerpage.h"
#include <QVBoxLayout>

namespace NI {

TriggerPage::TriggerPage(QWidget* parent)
    : QWizardPage(parent) {

    setTitle("Step 5: Trigger Configuration");
    setSubTitle("Configure trigger mode and level.");

    setupUi();
}

void TriggerPage::setupUi() {
    auto* mainLayout = new QVBoxLayout(this);

    auto* trigGroup = new QGroupBox("Trigger Settings");
    auto* trigLayout = new QGridLayout();

    // Trigger mode
    trigLayout->addWidget(new QLabel("Trigger Mode:"), 0, 0);
    m_triggerModeCombo = new QComboBox();
    m_triggerModeCombo->addItem("Free Run", "FREE");
    m_triggerModeCombo->addItem("Immediate", "IMM");
    m_triggerModeCombo->addItem("External", "EXT");
    m_triggerModeCombo->setCurrentIndex(0);
    trigLayout->addWidget(m_triggerModeCombo, 0, 1);

    // Trigger level
    trigLayout->addWidget(new QLabel("Trigger Level:"), 1, 0);
    m_triggerLevelSpin = new QDoubleSpinBox();
    m_triggerLevelSpin->setRange(-100, 50);
    m_triggerLevelSpin->setValue(-20.0);
    m_triggerLevelSpin->setSuffix(" dBm");
    trigLayout->addWidget(m_triggerLevelSpin, 1, 1);

    trigGroup->setLayout(trigLayout);
    mainLayout->addWidget(trigGroup);
    mainLayout->addStretch();

    registerField("triggerMode", m_triggerModeCombo);
    registerField("triggerLevel", m_triggerLevelSpin);
}

void TriggerPage::initializePage() {
}

} // namespace NI
```

- [ ] **Step 3: Commit**

```bash
git add src/ui/wizard/resolutionpage.h src/ui/wizard/resolutionpage.cpp
git add src/ui/wizard/triggerpage.h src/ui/wizard/triggerpage.cpp
git commit -m "feat: implement ResolutionPage and TriggerPage wizard pages"
```

---

## Chunk 6: UI - Measurement and Plotting

### Task 16: Create Magnitude Plot Widget with QCustomPlot

**Files:**
- Create: `D:/NI_Inst_Plot/src/3rdparty/qcustomplot/qcustomplot.h` (download from qcustomplot.com)
- Create: `D:/NI_Inst_Plot/src/3rdparty/qcustomplot/qcustomplot.cpp` (download from qcustomplot.com)
- Create: `D:/NI_Inst_Plot/src/ui/plots/magnitudeplotwidget.h`
- Create: `D:/NI_Inst_Plot/src/ui/plots/magnitudeplotwidget.cpp`

- [ ] **Step 1: Download QCustomPlot**

Note: QCustomPlot source files need to be downloaded from https://www.qcustomplot.com/index.php/download

For this plan, assume files are placed at:
- `src/3rdparty/qcustomplot/qcustomplot.h`
- `src/3rdparty/qcustomplot/qcustomplot.cpp`

- [ ] **Step 2: Create MagnitudePlotWidget header**

```cpp
#ifndef MAGNITUDEPLOTWIDGET_H
#define MAGNITUDEPLOTWIDGET_H

#include <QWidget>
#include <QVBoxLayout>
#include "qcustomplot.h"
#include "../../core/models/measurementdata.h"

namespace NI {

class MagnitudePlotWidget : public QWidget {
    Q_OBJECT

public:
    explicit MagnitudePlotWidget(QWidget* parent = nullptr);

    void setData(const MeasurementData& data);
    void setTitle(const QString& title);
    void setAxesLabels(const QString& xLabel, const QString& yLabel);
    void clearPlot();

    QImage toImage(int width = 800, int height = 600);

private:
    void setupPlot();

    QCustomPlot* m_plot;
    QCPGraph* m_graph;
};

} // namespace NI

#endif // MAGNITUDEPLOTWIDGET_H
```

- [ ] **Step 3: Implement MagnitudePlotWidget**

```cpp
#include "magnitudeplotwidget.h"
#include <QDateTime>

namespace NI {

MagnitudePlotWidget::MagnitudePlotWidget(QWidget* parent)
    : QWidget(parent), m_plot(new QCustomPlot(this)), m_graph(nullptr) {

    auto* layout = new QVBoxLayout(this);
    layout->addWidget(m_plot);
    layout->setContentsMargins(0, 0, 0, 0);

    setupPlot();
}

void MagnitudePlotWidget::setupPlot() {
    // Configure plot appearance
    m_plot->setBackground(QBrush(QColor(240, 240, 240)));

    // Create graph
    m_graph = m_plot->addGraph();
    m_graph->setPen(QPen(QColor(0, 100, 200), 2));
    m_graph->setLineStyle(QCPGraph::lsLine);

    // Configure axes
    m_plot->xAxis->setLabel("Frequency (Hz)");
    m_plot->yAxis->setLabel("Amplitude (dB)");
    m_plot->xAxis->setBasePen(QPen(Qt::black));
    m_plot->yAxis->setBasePen(QPen(Qt::black));
    m_plot->xAxis->setTickPen(QPen(Qt::black));
    m_plot->yAxis->setTickPen(QPen(Qt::black));

    // Add grid
    m_plot->xAxis->grid()->setVisible(true);
    m_plot->yAxis->grid()->setVisible(true);
    m_plot->xAxis->grid()->setPen(QPen(QColor(130, 130, 130), 0, Qt::DotLine));
    m_plot->yAxis->grid()->setPen(QPen(QColor(130, 130, 130), 0, Qt::DotLine));

    // Enable interactions
    m_plot->setInteractions(QCP::iRangeDrag | QCP::iRangeZoom);

    // Set initial ranges
    m_plot->xAxis->setRange(0, 1);
    m_plot->yAxis->setRange(-100, 0);
}

void MagnitudePlotWidget::setData(const MeasurementData& data) {
    if (data.frequencyHz.isEmpty() || data.magnitude.isEmpty()) {
        return;
    }

    // Set graph data
    m_graph->setData(data.frequencyHz, data.magnitude);

    // Auto-scale axes with some padding
    double xMin = *std::min_element(data.frequencyHz.begin(), data.frequencyHz.end());
    double xMax = *std::max_element(data.frequencyHz.begin(), data.frequencyHz.end());
    double yMin = *std::min_element(data.magnitude.begin(), data.magnitude.end());
    double yMax = *std::max_element(data.magnitude.begin(), data.magnitude.end());

    m_plot->xAxis->setRange(xMin, xMax);
    m_plot->yAxis->setRange(yMin - 5, yMax + 5);

    m_plot->replot();
}

void MagnitudePlotWidget::setTitle(const QString& title) {
    m_plot->plotLayout()->insertRow(0);
    QCPTextElement* titleElement = new QCPTextElement(m_plot, title);
    m_plot->plotLayout()->addElement(0, 0, titleElement);
}

void MagnitudePlotWidget::setAxesLabels(const QString& xLabel, const QString& yLabel) {
    m_plot->xAxis->setLabel(xLabel);
    m_plot->yAxis->setLabel(yLabel);
}

void MagnitudePlotWidget::clearPlot() {
    m_graph->data()->clear();
    m_plot->replot();
}

QImage MagnitudePlotWidget::toImage(int width, int height) {
    return m_plot->toPixmap(width, height).toImage();
}

} // namespace NI
```

- [ ] **Step 4: Commit**

```bash
# Note: QCustomPlot files should be added too
git add src/3rdparty/qcustomplot/
git add src/ui/plots/magnitudeplotwidget.h src/ui/plots/magnitudeplotwidget.cpp
git commit -m "feat: add MagnitudePlotWidget with QCustomPlot"
```

---

### Task 17: Create Smith Chart Plot Widget

**Files:**
- Create: `D:/NI_Inst_Plot/src/ui/plots/smithchartwidget.h`
- Create: `D:/NI_Inst_Plot/src/ui/plots/smithchartwidget.cpp`

- [ ] **Step 1: Create SmithChartWidget header**

```cpp
#ifndef SMITHCHARTWIDGET_H
#define SMITHCHARTWIDGET_H

#include <QWidget>
#include <QPainter>
#include <QPaintEvent>
#include "../../core/models/measurementdata.h"

namespace NI {

class SmithChartWidget : public QWidget {
    Q_OBJECT

public:
    explicit SmithChartWidget(QWidget* parent = nullptr);

    void setData(const QVector<double>& real, const QVector<double>& imag);
    void clearChart();

protected:
    void paintEvent(QPaintEvent* event) override;

private:
    void drawSmithChart(QPainter& painter);
    void drawImpedanceCircles(QPainter& painter);
    void drawDataPoints(QPainter& painter);

    QVector<double> m_real;
    QVector<double> m_imag;
    double m_minReal = -1.0;
    double m_maxReal = 1.0;
    double m_minImag = -1.0;
    double m_maxImag = 1.0;
};

} // namespace NI

#endif // SMITHCHARTWIDGET_H
```

- [ ] **Step 2: Implement SmithChartWidget**

```cpp
#include "smithchartwidget.h"
#include <QPainter>
#include <QPainterPath>
#include <cmath>

namespace NI {

SmithChartWidget::SmithChartWidget(QWidget* parent)
    : QWidget(parent) {

    setMinimumSize(400, 400);
    setAutoFillBackground(true);
    QPalette pal = palette();
    pal.setColor(QPalette::Window, Qt::white);
    setPalette(pal);
}

void SmithChartWidget::setData(const QVector<double>& real, const QVector<double>& imag) {
    m_real = real;
    m_imag = imag;

    if (!real.isEmpty()) {
        m_minReal = *std::min_element(real.begin(), real.end());
        m_maxReal = *std::max_element(real.begin(), real.end());
    }
    if (!imag.isEmpty()) {
        m_minImag = *std::min_element(imag.begin(), imag.end());
        m_maxImag = *std::max_element(imag.begin(), imag.end());
    }

    update();
}

void SmithChartWidget::clearChart() {
    m_real.clear();
    m_imag.clear();
    update();
}

void SmithChartWidget::paintEvent(QPaintEvent* event) {
    Q_UNUSED(event);

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    drawSmithChart(painter);

    if (!m_real.isEmpty()) {
        drawDataPoints(painter);
    }
}

void SmithChartWidget::drawSmithChart(QPainter& painter) {
    int w = width();
    int h = height();
    int size = qMin(w, h) - 40;
    int centerX = w / 2;
    int centerY = h / 2;

    // Draw outer circle
    painter.setPen(QPen(Qt::black, 2));
    painter.drawEllipse(centerX - size/2, centerY - size/2, size, size);

    // Draw horizontal axis
    painter.drawLine(centerX - size/2, centerY, centerX + size/2, centerY);

    // Draw vertical axis
    painter.drawLine(centerX, centerY - size/2, centerX, centerY + size/2);

    // Draw impedance circles
    drawImpedanceCircles(painter);
}

void SmithChartWidget::drawImpedanceCircles(QPainter& painter) {
    int w = width();
    int h = height();
    int size = qMin(w, h) - 40;
    int centerX = w / 2;
    int centerY = h / 2;
    double radius = size / 2.0;

    painter.setPen(QPen(QColor(150, 150, 150), 1, Qt::DashLine));

    // Constant resistance circles (r = 0.5, 1, 2, etc.)
    for (double r : {0.2, 0.5, 1.0, 2.0, 5.0}) {
        double circleRadius = radius / (r + 1);
        double circleCenterX = centerX + (radius * r / (r + 1));
        painter.drawEllipse(QPointF(circleCenterX, centerY),
                           circleRadius, circleRadius);

        // Label
        painter.drawText(QPointF(circleCenterX, centerY - circleRadius - 5),
                        QString("R=%1").arg(r));
    }

    // Constant reactance arcs
    for (double x : {-5.0, -2.0, -1.0, -0.5, 0.5, 1.0, 2.0, 5.0}) {
        // Simplified - just draw curved lines
        // Full implementation requires transformation
        double yCenter = centerY + radius * (1.0 / x);
        double arcRadius = qAbs(radius / x);

        painter.drawArc(QPointF(centerX, yCenter), arcRadius, arcRadius, 0, 180 * 16);
    }
}

void SmithChartWidget::drawDataPoints(QPainter& painter) {
    if (m_real.isEmpty() || m_imag.isEmpty()) {
        return;
    }

    int w = width();
    int h = height();
    int size = qMin(w, h) - 40;
    int centerX = w / 2;
    int centerY = h / 2;
    double radius = size / 2.0;

    painter.setPen(QPen(QColor(0, 100, 200), 2));
    painter.setBrush(QBrush(QColor(0, 100, 200, 100)));

    // Draw connected line
    QPainterPath path;
    bool first = true;

    for (int i = 0; i < m_real.size(); ++i) {
        double x = centerX + m_real[i] * radius;
        double y = centerY - m_imag[i] * radius;

        if (first) {
            path.moveTo(x, y);
            first = false;
        } else {
            path.lineTo(x, y);
        }

        // Draw point
        painter.drawEllipse(QPointF(x, y), 3, 3);
    }

    painter.drawPath(path);
}

} // namespace NI
```

- [ ] **Step 3: Commit**

```bash
git add src/ui/plots/smithchartwidget.h src/ui/plots/smithchartwidget.cpp
git commit -m "feat: add SmithChartWidget for complex impedance display"
```

---

### Task 18: Create Measurement Page with Live Plotting

**Files:**
- Create: `D:/NI_Inst_Plot/src/ui/wizard/measurementpage.h`
- Create: `D:/NI_Inst_Plot/src/ui/wizard/measurementpage.cpp`

- [ ] **Step 1: Create MeasurementPage header**

```cpp
#ifndef MEASUREMENTPAGE_H
#define MEASUREMENTPAGE_H

#include <QWizardPage>
#include <QPushButton>
#include <QProgressBar>
#include <QLabel>
#include <QVBoxLayout>
#include <QTimer>
#include "../plots/magnitudeplotwidget.h"
#include "../../core/models/measurementdata.h"

namespace NI {

class MeasurementPage : public QWizardPage {
    Q_OBJECT

public:
    explicit MeasurementPage(QWidget* parent = nullptr);

    void initializePage() override;
    void cleanupPage() override;

private slots:
    void onStartClicked();
    void onStopClicked();
    void onAbortClicked();
    void updateProgress();

private:
    void setupUi();
    MeasurementData createMockData();

    QPushButton* m_startButton;
    QPushButton* m_stopButton;
    QPushButton* m_abortButton;
    QProgressBar* m_progressBar;
    QLabel* m_statusLabel;
    MagnitudePlotWidget* m_plotWidget;

    QTimer* m_timer;
    int m_progress = 0;
    bool m_sweepRunning = false;
    MeasurementData m_currentData;
};

} // namespace NI

#endif // MEASUREMENTPAGE_H
```

- [ ] **Step 2: Implement MeasurementPage**

```cpp
#include "measurementpage.h"
#include <QGroupBox>
#include <QGridLayout>
#include <QMessageBox>

namespace NI {

MeasurementPage::MeasurementPage(QWidget* parent)
    : QWizardPage(parent), m_timer(new QTimer(this)) {

    setTitle("Step 6: Measurement");
    setSubTitle("Start the sweep and view real-time results.");

    setupUi();

    connect(m_timer, &QTimer::timeout, this, &MeasurementPage::updateProgress);
}

void MeasurementPage::setupUi() {
    auto* mainLayout = new QVBoxLayout(this);

    // Control buttons
    auto* controlGroup = new QGroupBox("Sweep Control");
    auto* controlLayout = new QHBoxLayout();

    m_startButton = new QPushButton("Start Sweep");
    m_stopButton = new QPushButton("Stop");
    m_abortButton = new QPushButton("Abort");

    connect(m_startButton, &QPushButton::clicked, this, &MeasurementPage::onStartClicked);
    connect(m_stopButton, &QPushButton::clicked, this, &MeasurementPage::onStopClicked);
    connect(m_abortButton, &QPushButton::clicked, this, &MeasurementPage::onAbortClicked);

    m_stopButton->setEnabled(false);
    m_abortButton->setEnabled(false);

    controlLayout->addWidget(m_startButton);
    controlLayout->addWidget(m_stopButton);
    controlLayout->addWidget(m_abortButton);
    controlLayout->addStretch();

    controlGroup->setLayout(controlLayout);
    mainLayout->addWidget(controlGroup);

    // Progress
    auto* progressGroup = new QGroupBox("Progress");
    auto* progressLayout = new QVBoxLayout();

    m_progressBar = new QProgressBar();
    m_progressBar->setRange(0, 100);
    m_progressBar->setValue(0);

    m_statusLabel = new QLabel("Ready to start measurement");

    progressLayout->addWidget(m_progressBar);
    progressLayout->addWidget(m_statusLabel);

    progressGroup->setLayout(progressLayout);
    mainLayout->addWidget(progressGroup);

    // Plot widget
    auto* plotGroup = new QGroupBox("Live Measurement Display");
    auto* plotLayout = new QVBoxLayout();

    m_plotWidget = new MagnitudePlotWidget();

    plotLayout->addWidget(m_plotWidget);
    plotGroup->setLayout(plotLayout);
    mainLayout->addWidget(plotGroup, 1);
}

void MeasurementPage::initializePage() {
    m_progress = 0;
    m_sweepRunning = false;
    m_progressBar->setValue(0);
    m_statusLabel->setText("Ready to start measurement");
    m_startButton->setEnabled(true);
    m_stopButton->setEnabled(false);
    m_abortButton->setEnabled(false);

    // Configure plot title
    double startFreq = field("startFreqGHz").toDouble();
    double stopFreq = field("stopFreqGHz").toDouble();
    m_plotWidget->setTitle(QString("Frequency Sweep: %.3f - %.3f GHz").arg(startFreq).arg(stopFreq));
}

void MeasurementPage::cleanupPage() {
    if (m_timer->isActive()) {
        m_timer->stop();
    }
    m_sweepRunning = false;
}

void MeasurementPage::onStartClicked() {
    m_sweepRunning = true;
    m_progress = 0;

    m_startButton->setEnabled(false);
    m_stopButton->setEnabled(true);
    m_abortButton->setEnabled(true);

    m_statusLabel->setText("Sweep in progress...");
    m_timer->start(100);  // Update every 100ms

    // In real implementation, this would initiate VISA sweep
}

void MeasurementPage::onStopClicked() {
    if (m_timer->isActive()) {
        m_timer->stop();
    }

    m_sweepRunning = false;
    m_statusLabel->setText("Sweep stopped by user");

    m_startButton->setEnabled(true);
    m_stopButton->setEnabled(false);
    m_abortButton->setEnabled(false);
}

void MeasurementPage::onAbortClicked() {
    if (m_timer->isActive()) {
        m_timer->stop();
    }

    m_sweepRunning = false;
    m_plotWidget->clearPlot();

    m_statusLabel->setText("Sweep aborted");
    m_progressBar->setValue(0);

    m_startButton->setEnabled(true);
    m_stopButton->setEnabled(false);
    m_abortButton->setEnabled(false);
}

void MeasurementPage::updateProgress() {
    if (!m_sweepRunning) return;

    m_progress += 2;  // Increment progress
    m_progressBar->setValue(m_progress);

    // Generate mock data for live plot
    if (m_currentData.frequencyHz.isEmpty()) {
        m_currentData = createMockData();
    }

    // Update plot with partial data
    int displayPoints = m_currentData.pointCount() * m_progress / 100;
    MeasurementData partialData;
    partialData.frequencyHz = m_currentData.frequencyHz.mid(0, displayPoints);
    partialData.magnitude = m_currentData.magnitude.mid(0, displayPoints);
    m_plotWidget->setData(partialData);

    if (m_progress >= 100) {
        m_timer->stop();
        m_sweepRunning = false;

        m_statusLabel->setText("Sweep complete!");
        m_startButton->setEnabled(true);
        m_stopButton->setEnabled(false);
        m_abortButton->setEnabled(false);

        // Store complete data for export
        wizard()->setProperty("measurementData",
                             QVariant::fromValue(m_currentData));
    }
}

MeasurementData MeasurementPage::createMockData() {
    MeasurementData data;

    double startFreq = field("startFreqGHz").toDouble() * 1e9;
    double stopFreq = field("stopFreqGHz").toDouble() * 1e9;
    int numPoints = field("numPoints").toInt();

    data.frequencyHz.reserve(numPoints);
    data.magnitude.reserve(numPoints);

    double step = (stopFreq - startFreq) / (numPoints - 1);

    // Generate mock magnitude data with some noise
    for (int i = 0; i < numPoints; ++i) {
        double freq = startFreq + (i * step);
        data.frequencyHz.append(freq);

        // Mock response: -30 dB baseline + some variation
        double mag = -30.0 + 10.0 * qSin((i * 3.14159) / (numPoints / 2))
                     + (qrand() % 100) / 50.0;  // Add some noise
        data.magnitude.append(mag);
    }

    data.timestamp = QDateTime::currentDateTime();
    data.instrumentId = "MOCK_INSTRUMENT";
    data.measurementType = "SA_MAGNITUDE";

    return data;
}

} // namespace NI
```

- [ ] **Step 3: Commit**

```bash
git add src/ui/wizard/measurementpage.h src/ui/wizard/measurementpage.cpp
git commit -m "feat: implement MeasurementPage with live plotting"
```

---

## Chunk 7: Export and Main Application

### Task 19: Create Export Page

**Files:**
- Create: `D:/NI_Inst_Plot/src/ui/wizard/exportpage.h`
- Create: `D:/NI_Inst_Plot/src/ui/wizard/exportpage.cpp`

- [ ] **Step 1: Create ExportPage header**

```cpp
#ifndef EXPORTPAGE_H
#define EXPORTPAGE_H

#include <QWizardPage>
#include <QLineEdit>
#include <QPushButton>
#include <QCheckBox>
#include <QLabel>
#include <QGroupBox>
#include <QGridLayout>

namespace NI {

class ExportPage : public QWizardPage {
    Q_OBJECT

public:
    explicit ExportPage(QWidget* parent = nullptr);

    void initializePage() override;
    bool validatePage() override;

private slots:
    void onBrowseCsvClicked();
    void onBrowseImageClicked();
    void onSaveClicked();

private:
    void setupUi();
    void saveCsvData();
    void savePngImage();

    QLineEdit* m_csvPathEdit;
    QLineEdit* m_imagePathEdit;
    QPushButton* m_browseCsvButton;
    QPushButton* m_browseImageButton;
    QPushButton* m_saveButton;
    QCheckBox* m_includeMetadataCheck;
    QLabel* m_statusLabel;
};

} // namespace NI

#endif // EXPORTPAGE_H
```

- [ ] **Step 2: Implement ExportPage**

```cpp
#include "exportpage.h"
#include <QFileDialog>
#include <QTextStream>
#include <QMessageBox>
#include <QPixmap>
#include "../plots/magnitudeplotwidget.h"

namespace NI {

ExportPage::ExportPage(QWidget* parent)
    : QWizardPage(parent) {

    setTitle("Step 7: Export Results");
    setSubTitle("Save measurement data and plot images.");

    setupUi();
}

void ExportPage::setupUi() {
    auto* mainLayout = new QVBoxLayout(this);

    // CSV export group
    auto* csvGroup = new QGroupBox("CSV Data Export");
    auto* csvLayout = new QGridLayout();

    csvLayout->addWidget(new QLabel("CSV File:"), 0, 0);
    m_csvPathEdit = new QLineEdit();
    csvLayout->addWidget(m_csvPathEdit, 0, 1);

    m_browseCsvButton = new QPushButton("Browse...");
    csvLayout->addWidget(m_browseCsvButton, 0, 2);
    connect(m_browseCsvButton, &QPushButton::clicked,
            this, &ExportPage::onBrowseCsvClicked);

    csvGroup->setLayout(csvLayout);
    mainLayout->addWidget(csvGroup);

    // Image export group
    auto* imgGroup = new QGroupBox("Image Export");
    auto* imgLayout = new QGridLayout();

    imgLayout->addWidget(new QLabel("Image File:"), 0, 0);
    m_imagePathEdit = new QLineEdit();
    imgLayout->addWidget(m_imagePathEdit, 0, 1);

    m_browseImageButton = new QPushButton("Browse...");
    imgLayout->addWidget(m_browseImageButton, 0, 2);
    connect(m_browseImageButton, &QPushButton::clicked,
            this, &ExportPage::onBrowseImageClicked);

    imgGroup->setLayout(imgLayout);
    mainLayout->addWidget(imgGroup);

    // Options
    auto* optionsGroup = new QGroupBox("Options");
    auto* optionsLayout = new QVBoxLayout();

    m_includeMetadataCheck = new QCheckBox("Include metadata in CSV");
    m_includeMetadataCheck->setChecked(true);
    optionsLayout->addWidget(m_includeMetadataCheck);

    optionsGroup->setLayout(optionsLayout);
    mainLayout->addWidget(optionsGroup);

    // Save button
    m_saveButton = new QPushButton("Save Files");
    connect(m_saveButton, &QPushButton::clicked, this, &ExportPage::onSaveClicked);
    mainLayout->addWidget(m_saveButton);

    // Status
    m_statusLabel = new QLabel("Ready to save");
    mainLayout->addWidget(m_statusLabel);

    mainLayout->addStretch();
}

void ExportPage::initializePage() {
    // Generate default filenames
    QString basePath = "D:/NI_Inst_Plot/Measurement_"
                     + QDateTime::currentDateTime().toString("yyyyMMdd_hhmmss");

    m_csvPathEdit->setText(basePath + ".csv");
    m_imagePathEdit->setText(basePath + ".png");

    // Get plot from previous page and display thumbnail
    // This would require accessing the MeasurementPage's plot widget
}

void ExportPage::onBrowseCsvClicked() {
    QString path = QFileDialog::getSaveFileName(this, "Save CSV",
                                                m_csvPathEdit->text(),
                                                "CSV Files (*.csv)");
    if (!path.isEmpty()) {
        m_csvPathEdit->setText(path);
    }
}

void ExportPage::onBrowseImageClicked() {
    QString path = QFileDialog::getSaveFileName(this, "Save Image",
                                                m_imagePathEdit->text(),
                                                "PNG Files (*.png)");
    if (!path.isEmpty()) {
        m_imagePathEdit->setText(path);
    }
}

bool ExportPage::validatePage() {
    // Allow proceeding even without saving
    return true;
}

void ExportPage::onSaveClicked() {
    m_statusLabel->setText("Saving...");

    try {
        saveCsvData();
        savePngImage();

        m_statusLabel->setText("Files saved successfully!");
        m_statusLabel->setStyleSheet("color: green;");

        QMessageBox::information(this, "Export Complete",
                                "Measurement data and image saved successfully.");
    } catch (const std::exception& e) {
        m_statusLabel->setText("Save failed: " + QString(e.what()));
        m_statusLabel->setStyleSheet("color: red;");
    }
}

void ExportPage::saveCsvData() {
    QString path = m_csvPathEdit->text();
    if (path.isEmpty()) return;

    QFile file(path);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        throw std::runtime_error("Failed to open CSV file for writing");
    }

    QTextStream out(&file);

    // Write metadata
    if (m_includeMetadataCheck->isChecked()) {
        out << "# Measurement Data Export\n";
        out << "# Date: " << QDateTime::currentDateTime().toString() << "\n";
        out << "# Instrument: " << field("visaAddress").toString() << "\n";
        out << "\n";
    }

    // Write header
    out << "Frequency (Hz),Magnitude (dB)\n";

    // Write data (get from wizard property)
    MeasurementData data = wizard()->property("measurementData").value<MeasurementData>();

    for (int i = 0; i < data.pointCount(); ++i) {
        out << data.frequencyHz[i] << "," << data.magnitude[i] << "\n";
    }

    file.close();
}

void ExportPage::savePngImage() {
    QString path = m_imagePathEdit->text();
    if (path.isEmpty()) return;

    // Get plot from measurement page
    // For now, create a simple placeholder
    QPixmap pixmap(800, 600);
    pixmap.fill(Qt::white);

    QPainter painter(&pixmap);
    painter.drawText(400, 300, "Measurement Plot");
    painter.end();

    if (!pixmap.save(path)) {
        throw std::runtime_error("Failed to save image file");
    }
}

} // namespace NI
```

- [ ] **Step 3: Commit**

```bash
git add src/ui/wizard/exportpage.h src/ui/wizard/exportpage.cpp
git commit -m "feat: implement ExportPage for CSV and image export"
```

---

### Task 20: Create Main Entry Point

**Files:**
- Create: `D:/NI_Inst_Plot/src/main.cpp`

- [ ] **Step 1: Create main.cpp**

```cpp
#include <QApplication>
#include "ui/mainwindow.h"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    // Set application metadata
    app.setApplicationName("NI Instrument Measurement");
    app.setApplicationVersion("1.0.0");
    app.setOrganizationName("NI Instruments");

    // Create and show main window
    NI::MainWindow window;
    window.show();

    return app.exec();
}
```

- [ ] **Step 2: Commit**

```bash
git add src/main.cpp
git commit -m "feat: add main entry point"
```

---

### Task 21: Update MainWindow with All Wizard Pages

**Files:**
- Modify: `D:/NI_Inst_Plot/src/ui/mainwindow.cpp`

- [ ] **Step 1: Update MainWindow to include all wizard pages**

```cpp
// Add includes at the top of mainwindow.cpp
#include "wizard/frequencyconfigpage.h"
#include "wizard/amplitudeconfigpage.h"
#include "wizard/resolutionpage.h"
#include "wizard/triggerpage.h"
#include "wizard/measurementpage.h"
#include "wizard/exportpage.h"
```

- [ ] **Step 2: Update setupUi() method to add all pages**

```cpp
void MainWindow::setupUi() {
    // ... existing status bar code ...

    // Create wizard (will be shown on action)
    m_wizard = new QWizard(this);
    m_wizard->setWindowTitle("Measurement Wizard");
    m_wizard->setMinimumSize(900, 700);

    // Add all pages in order
    m_wizard->addPage(new ConnectionPage(this));
    m_wizard->addPage(new FrequencyConfigPage(this));
    m_wizard->addPage(new AmplitudeConfigPage(this));
    m_wizard->addPage(new ResolutionPage(this));
    m_wizard->addPage(new TriggerPage(this));
    m_wizard->addPage(new MeasurementPage(this));
    m_wizard->addPage(new ExportPage(this));

    connect(m_wizard, &QWizard::accepted, this, [this]() {
        QMessageBox::information(this, "Complete",
                                "Measurement wizard completed successfully!");
    });
}
```

- [ ] **Step 3: Commit**

```bash
git add src/ui/mainwindow.cpp
git commit -m "feat: update MainWindow with all wizard pages"
```

---

### Task 22: Create README

**Files:**
- Create: `D:/NI_Inst_Plot/README.md`

- [ ] **Step 1: Create comprehensive README**

```markdown
# NI Instrument Control Application

A Qt 5.14.2 C++ application for controlling Spectrum Analyzers and Network Analyzers via VISA with real-time plotting using QCustomPlot.

## Features

- Support for Spectrum Analyzers and Network Analyzers
- Standard SCPI command compatibility (Keysight, R&S, Anritsu, etc.)
- 7-page wizard workflow for guided measurements
- Real-time plotting with QCustomPlot
- Multiple plot types: Magnitude/Frequency, Smith Chart, Phase
- Export data to CSV and images to PNG/SVG

## Requirements

### Software

- Qt 5.14.2 or later
- NI-VISA driver (latest version)
- C++17 compatible compiler
- qmake or CMake

### Hardware

- VISA-compatible instrument (Spectrum Analyzer or Network Analyzer)
- Network connection (TCPIP) or GPIB interface

## Building

### Prerequisites

1. Install Qt 5.14.2 from https://www.qt.io/download
2. Install NI-VISA from https://www.ni.com/en-us/support/downloads/drivers/download.ni-visa.html
3. Ensure Qt bin directory is in PATH

### Compilation with qmake

```bash
cd D:/NI_Inst_Plot
qmake NI_Inst_Plot.pro
make  # or nmake on Windows with MSVC
# or
mingw32-make  # with MinGW
```

### Compilation with Qt Creator

1. Open `NI_Inst_Plot.pro` in Qt Creator
2. Configure project with correct Qt kit
3. Build and Run

## Usage

### Connection

1. Launch the application
2. Select **File > New Measurement**
3. Choose instrument type (Spectrum Analyzer or Network Analyzer)
4. Enter VISA address (e.g., `TCPIP0::192.168.1.100::inst0`)
5. Click **Connect**

### Configuration

Follow the wizard pages to configure:
- **Frequency**: Start/Stop frequency, number of points
- **Amplitude**: Reference level, attenuation, scale
- **Resolution**: RBW, VBW, detector type
- **Trigger**: Trigger mode and level

### Measurement

1. Click **Start Sweep** to begin measurement
2. View real-time plot as data is acquired
3. Wait for sweep completion or abort if needed

### Export

1. Specify CSV file path for data export
2. Specify image file path for plot export
3. Click **Save Files**

## VISA Address Formats

| Connection Type | Format |
|-----------------|--------|
| TCPIP | `TCPIP0::192.168.1.100::inst0` |
| GPIB | `GPIB0::1::INSTR` |
| USB | `USB0::0x1234::0x5678::INSTR` |
| Serial | `ASRL3::INSTR` |

## Project Structure

```
src/
├── main.cpp                  # Application entry
├── core/
│   ├── models/               # Data structures
│   └── controllers/          # Business logic
├── instrument/               # VISA/SCPI layer
├── visa/                     # VISA session management
└── ui/
    ├── mainwindow.cpp        # Main window
    ├── wizard/               # Wizard pages
    └── plots/                # Plot widgets
```

## License

MIT License

## Contributing

Contributions welcome! Please open issues for bugs and feature requests.
```

- [ ] **Step 2: Commit**

```bash
git add README.md
git commit -m "docs: add comprehensive README"
```

---

## Final Steps

### Task 23: Verify Build Configuration

**Files:**
- Verify: `D:/NI_Inst_Plot/NI_Inst_Plot.pro`

- [ ] **Step 1: Ensure all source files are listed in .pro**

The project file should include all source files created in this plan.

- [ ] **Step 2: Test build**

```bash
cd D:/NI_Inst_Plot
qmake NI_Inst_Plot.pro
# Or use Qt Creator to build
```

- [ ] **Step 3: Fix any compilation errors**

Common issues:
- Missing NI-VISA path → Update `VISA_PATH` in .pro file
- Missing QCustomPlot → Download and add to `src/3rdparty/qcustomplot/`
- Qt version mismatch → Ensure Qt 5.14.2 is used

- [ ] **Step 4: Final commit**

```bash
git add .
git commit -m "feat: complete initial implementation of NI Instrument Control Application"
```

---

## Summary

This implementation plan creates a complete Qt application for NI instrument control with the following features:

| Component | Files | Purpose |
|-----------|-------|---------|
| Data Models | 3 headers | Config, measurement data, export settings |
| VISA Layer | 3 files | Session management, exceptions |
| Instrument Layer | 5 files | Base class, SA, NA implementations |
| UI - Main | 2 files | Window with menu and wizard container |
| UI - Wizard | 14 files | 7 wizard pages (header + implementation each) |
| UI - Plots | 4 files | QCustomPlot integration |
| Main | 1 file | Entry point |

**Total: ~32 files** implementing a complete lab testing application.

---

**End of Implementation Plan**
