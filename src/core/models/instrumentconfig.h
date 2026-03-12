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

} // namespace NI

#endif // INSTRUMENTCONFIG_H
