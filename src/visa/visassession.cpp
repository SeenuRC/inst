#include "visassession.h"
#include <QDebug>

#ifdef HAS_VISA
#pragma comment(lib, "visa64.lib")
#endif

namespace NI {

VisaSession::VisaSession() {
#ifdef HAS_VISA
    m_status = viOpenDefaultRM(&m_defaultSession);
    if (m_status < VI_SUCCESS) {
        m_lastError = QString("Failed to open VISA resource manager: %1")
                          .arg(statusToString(m_status));
        throw VisaConnectionFailed(m_lastError, m_status);
    }
#else
    m_lastError = "VISA library not available on this platform/build";
#endif
}

VisaSession::~VisaSession() {
    close();
#ifdef HAS_VISA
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

    setTimeout(5000);
    return true;
#else
    Q_UNUSED(resourceString);
    m_lastError = "VISA not supported on this platform";
    return false;
#endif
}

void VisaSession::close() {
#ifdef HAS_VISA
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

#ifdef HAS_VISA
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
#ifdef HAS_VISA
    if (isOpen()) {
        viSetAttribute(m_instrumentSession, VI_ATTR_TMO_VALUE, timeoutMs);
    }
#else
    Q_UNUSED(timeoutMs);
#endif
}

int VisaSession::getTimeout() const {
#ifdef HAS_VISA
    if (isOpen()) {
        ViAttrState value;
        viGetAttribute(m_instrumentSession, VI_ATTR_TMO_VALUE, &value);
        return static_cast<int>(value);
    }
#endif
    return 0;
}

QString VisaSession::statusToString(ViStatus status) {
#ifdef HAS_VISA
    char buffer[256];
    ViSession rm = VI_NULL;
    viOpenDefaultRM(&rm);
    viStatusDesc(rm, status, buffer);
    viClose(rm);
    return QString::fromUtf8(buffer);
#else
    return QString("Error code: 0x%1").arg(static_cast<uint>(status), 8, 16, QChar('0'));
#endif
}

} // namespace NI
