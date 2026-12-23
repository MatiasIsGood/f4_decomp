// src/f4staging/f4blk_142700000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x14270b000
namespace f4m_14270b000 {
class BSFixedString {
  const char *data;

public:
  BSFixedString();
  ~BSFixedString();
  BSFixedString &operator=(const BSFixedString &);
  const char *QString() const;
};
extern BSFixedString DAT_14671e730, DAT_14671e740, DAT_14671e738, DAT_14671e748,
    DAT_14671e750;
extern const char *DAT_1438bd970;
extern size_t DAT_14671e758;
extern unsigned DAT_14671e760;
extern int FUN_1400431d0(char *, size_t, const char *, ...);
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned category) : previous(DAT_146a8c9c0) {
    DAT_146a8c9c0 = category;
  }
  void restore() { DAT_146a8c9c0 = previous; }
};
namespace BSScript {
class ErrorLogger {
public:
  enum Severity { Info, Warning, Error, Fatal, Unknown };
};

// src: PC_PDB_2019 0x14270b000
void FormatError(const char *asSelfName, const char *asObjName,
                 const char *asFuncName, const char *asText,
                 ErrorLogger::Severity aeSeverity, char *apOut,
                 unsigned auiStringSize) {
  // static const size_t uiformatStringLenC = strlen(sformatStringC); (guard $S4 = DAT_14671e760)
  if (!(DAT_14671e760 & 1)) {
    DAT_14671e760 |= 1;
    DAT_14671e758 = strlen(DAT_1438bd970);
  }
  if (apOut) {
    MemoryContext context(18);
    {
      BSFixedString sseverity;
      switch (aeSeverity) {
      case ErrorLogger::Info:
        sseverity = DAT_14671e730;
        break;
      case ErrorLogger::Warning:
        sseverity = DAT_14671e740;
        break;
      case ErrorLogger::Error:
        sseverity = DAT_14671e738;
        break;
      case ErrorLogger::Fatal:
        sseverity = DAT_14671e748;
        break;
      case ErrorLogger::Unknown:
        sseverity = DAT_14671e750;
        break;
      }
      size_t prefixLength = DAT_14671e758 + strlen(sseverity.QString()) +
                            strlen(asSelfName) + strlen(asObjName) +
                            strlen(asFuncName);
      if (auiStringSize >= prefixLength) {
        size_t available = auiStringSize - prefixLength;
        if (strlen(asText) >= available) {
          char struncatedText[1024];
          size_t count = available < sizeof(struncatedText) - 1
                             ? available
                             : sizeof(struncatedText) - 1;
          strncpy_s(struncatedText, count + 1, asText, count);
          struncatedText[count] = 0;
          const char *severityText = sseverity.QString();
          FUN_1400431d0(apOut, auiStringSize, DAT_1438bd970, severityText,
                        struncatedText, asSelfName, asObjName, asFuncName);
        } else {
          const char *severityText = sseverity.QString();
          FUN_1400431d0(apOut, auiStringSize, DAT_1438bd970, severityText,
                        asText, asSelfName, asObjName, asFuncName);
        }
      } else if (auiStringSize) {
        apOut[0] = 0;
      }
    }
    context.restore();
  }
}
} // namespace BSScript
}   // namespace f4m_14270b000

// @f4 0x14270b250
namespace f4m_14270b250 {
class BSFixedString {
  const char *data;

public:
  BSFixedString();
  BSFixedString(const BSFixedString &);
  ~BSFixedString();
  BSFixedString &operator=(const BSFixedString &);
  const char *QString() const;
};



extern __declspec(thread) unsigned DAT_146a8c9c0;
extern const BSFixedString DAT_14671e730;
extern const BSFixedString DAT_14671e738;
extern const BSFixedString DAT_14671e740;
extern const BSFixedString DAT_14671e748;
extern const BSFixedString DAT_14671e750;
extern size_t DAT_14671e768;
extern unsigned DAT_14671e770;
extern const char *DAT_1438bd978;
extern int FormatTextBuffer(char *, size_t, const char *, ...);

struct MemoryContext {
  unsigned previous;
  MemoryContext() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = 18; }
  ~MemoryContext() { DAT_146a8c9c0 = previous; }
};

namespace BSScript {
namespace ErrorLogger {
enum Severity { kInfo, kWarning, kError, kFatal, kCritical };
}

// src: PC_PDB_2019 0x14270b250
void FormatError(const char *asText, ErrorLogger::Severity aeSeverity,
                 char *apOut, unsigned auiStringSize) {
  if (!(DAT_14671e770 & 1)) {
    DAT_14671e770 |= 1;
    DAT_14671e768 = strlen(DAT_1438bd978);
  }
  if (!apOut)
    return;
  MemoryContext context;
  BSFixedString sseverity;
  switch (aeSeverity) {
  case ErrorLogger::kInfo:
    sseverity = DAT_14671e730;
    break;
  case ErrorLogger::kWarning:
    sseverity = DAT_14671e740;
    break;
  case ErrorLogger::kError:
    sseverity = DAT_14671e738;
    break;
  case ErrorLogger::kFatal:
    sseverity = DAT_14671e748;
    break;
  case ErrorLogger::kCritical:
    sseverity = DAT_14671e750;
    break;
  }
  size_t used = strlen(sseverity.QString()) + DAT_14671e768;
  if (auiStringSize >= used) {
    char struncatedText[0x400];
    size_t room = auiStringSize - used;
    if (strlen(asText) >= room) {
      size_t n = room < 0x3ff ? room : 0x3ff;
      strncpy_s(struncatedText, n + 1, asText, n);
      struncatedText[n] = 0;
      const char *pseverity = sseverity.QString();
      FormatTextBuffer(apOut, auiStringSize, DAT_1438bd978, pseverity,
                       struncatedText);
    } else {
      const char *pseverity = sseverity.QString();
      FormatTextBuffer(apOut, auiStringSize, DAT_1438bd978, pseverity,
                       asText);
    }
  } else if (auiStringSize) {
    apOut[0] = 0;
  }
}
} // namespace BSScript
}   // namespace f4m_14270b250

// @f4 0x14270b440
#pragma push_macro("BSsprintf")
#pragma push_macro("sErrorSeverityC")
#pragma push_macro("sFatalSeverityC")
#pragma push_macro("sInfoSeverityC")
#pragma push_macro("sInvalidSeverityC")
#pragma push_macro("sWarningSeverityC")
namespace f4m_14270b440 {
// Formats one cached script error message: a source name, the severity and the
// message supplied by the thread's script stack.

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& other);
    BSFixedString& operator=(const char* text);
    const char* QString() const;

private:
    const char* m_data;
};

class MessageSource {
public:
    virtual ~MessageSource();
    virtual void GetMessage(BSFixedString& message) = 0;
};

#define BSsprintf FormatTextBuffer
int FormatTextBuffer(char* buffer, size_t maxLength, const char* format, ...);

#define sInfoSeverityC DAT_14671e730
#define sErrorSeverityC DAT_14671e738
#define sWarningSeverityC DAT_14671e740
#define sFatalSeverityC DAT_14671e748
#define sInvalidSeverityC DAT_14671e750

extern BSFixedString DAT_14671e730;
extern BSFixedString DAT_14671e738;
extern BSFixedString DAT_14671e740;
extern BSFixedString DAT_14671e748;
extern BSFixedString DAT_14671e750;

enum Severity {
    kInfo = 0,
    kWarning = 1,
    kError = 2,
    kFatal = 3,
    kInvalid = 4
};

struct lambda_96ccd3487d363b9ff44245908443dff5 {
    const char* sourceName;
    MessageSource* source;
    Severity severity;

    void operator()(BSFixedString& arsMessage) const;
};

// src: PC_PDB_2019 0x14270b440
void lambda_96ccd3487d363b9ff44245908443dff5::operator()(BSFixedString& arsMessage) const
{
    BSFixedString severityString;
    switch (severity) {
    case kInfo:    severityString = sInfoSeverityC;    break;
    case kWarning: severityString = sWarningSeverityC; break;
    case kError:   severityString = sErrorSeverityC;   break;
    case kFatal:   severityString = sFatalSeverityC;   break;
    case kInvalid: severityString = sInvalidSeverityC; break;
    }

    BSFixedString errMessage;
    source->GetMessage(errMessage);

    char messageBuffer[0x400];
    BSsprintf(messageBuffer, sizeof(messageBuffer), "%s : %s: %s", sourceName, severityString.QString(), errMessage.QString());
    arsMessage = messageBuffer;
}
}   // namespace f4m_14270b440
#pragma pop_macro("BSsprintf")
#pragma pop_macro("sErrorSeverityC")
#pragma pop_macro("sFatalSeverityC")
#pragma pop_macro("sInfoSeverityC")
#pragma pop_macro("sInvalidSeverityC")
#pragma pop_macro("sWarningSeverityC")
