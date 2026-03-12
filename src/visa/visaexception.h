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
