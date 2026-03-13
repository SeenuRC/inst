#ifndef VISASESSION_H
#define VISASESSION_H

#include <QString>
#include "visaexception.h"

#ifndef HAS_VISA
typedef unsigned long ViUInt32;
typedef long ViInt32;
typedef long ViStatus;
typedef ViUInt32 ViSession;
typedef unsigned char ViUInt8;
typedef void* ViBuf;
typedef int ViAttrState;
#define VI_NULL (ViSession)0
#define VI_SUCCESS 0
#define VI_SUCCESS_MAX_CNT 1
#define VI_NO_LOCK 0
#define VI_ATTR_TMO_VALUE 0

#define viOpenDefaultRM(rm) VI_SUCCESS
#define viOpen(rm, res, mode, tmo, vi) VI_SUCCESS
#define viClose(vi)
#define viWrite(vi, buf, cnt, retCnt) VI_SUCCESS
#define viRead(vi, buf, cnt, retCnt) VI_SUCCESS
#define viSetAttribute(vi, attr, state)
#define viGetAttribute(vi, attr, state)
#define viStatusDesc(vi, status, desc)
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
