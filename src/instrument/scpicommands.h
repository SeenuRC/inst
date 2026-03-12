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
    return QString("CALC1:PAR:DEF 'MEAS',S%1%2").arg(sParam / 10).arg(sParam % 10);
}
inline QString setMeasurementFormat(const QString& format) {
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
