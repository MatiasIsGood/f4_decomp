// src/f4staging/f4blk_1425c0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <chrono>
#include <stdarg.h>
#include <stdlib.h>
#include <type_traits>
#include "BSTArray.h"

// @f4 0x1425c3190
namespace f4m_1425c3190 {
extern "C" __declspec(dllimport) uint64_t _Xtime_get_ticks(void);

int64_t FUN_1425c3190()
{
    return (int64_t)_Xtime_get_ticks() / 10000;
}
}   // namespace f4m_1425c3190

// @f4 0x1425c31e0
namespace f4m_1425c31e0 {
extern "C" void* DAT_145a679f0;
extern "C" void* FUN_142577070(void* self, void* arg);
extern "C" void FUN_1425c3f00(void* self, void* arg);

extern "C" void FUN_1425c31e0(void* arg1, void* arg2)
{
    void* obj = DAT_145a679f0;
    if (*reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(obj) + 0x54) != 0) {
        void* result = FUN_142577070(obj, arg1);
        if (result != nullptr) {
            FUN_1425c3f00(result, arg2);
        }
    }
}
}   // namespace f4m_1425c31e0

// @f4 0x1425c3220
namespace f4m_1425c3220 {
namespace bnet
{
    enum BNetError : uint64_t { BNetError_None };
}

namespace BSPlatform
{
    enum BNetResult { BNetResult_None };

    struct BSErrorLogInfo
    {
        BSErrorLogInfo(uint64_t errorCode, uint32_t resultCode, void* sourceObject) throw()
            : kind(1), a08(0), a10(0), a18(0), a20(0), error(errorCode), result(resultCode), source(sourceObject),
              a40(0), a48(0), a50(0), a58(0), a60(0)
        {
        }
        uint32_t kind;          // 0x00
        uint64_t a08;           // 0x08
        uint32_t a10;           // 0x10
        uint64_t a18;           // 0x18
        uint64_t a20;           // 0x20
        uint64_t error;         // 0x28
        uint32_t result;        // 0x30
        void* source;           // 0x38
        uint64_t a40;           // 0x40
        uint64_t a48;           // 0x48
        uint64_t a50;           // 0x50
        uint64_t a58;           // 0x58
        uint64_t a60;           // 0x60
    };

    class BSBNetEnvironment
    {
    public:
        int QMinHttpResonseStatusToLog() const;
        char data[0x44];
    };

    BNetResult GetBNetResult(bnet::BNetError error);
    void LogErrorToBNet(const BSErrorLogInfo& info, const char* message);
}

struct EnvHolder_1425c3220
{
    char pad00[0x10];
    BSPlatform::BSBNetEnvironment env;      // 0x10
    uint8_t enabled;                        // 0x54
};

extern EnvHolder_1425c3220* DAT_145a679f0;

void FUN_1425c3220(void* source, bnet::BNetError error)
{
    if (DAT_145a679f0->enabled)
    {
        BSPlatform::BNetResult result = BSPlatform::GetBNetResult(error);
        if (DAT_145a679f0->env.QMinHttpResonseStatusToLog() < 0 || (result != 0x6b && result != 0xf && result != 0x78))
        {
            char message[0x300] = { 0 };
            BSPlatform::BSErrorLogInfo info(error, result, source);
            BSPlatform::LogErrorToBNet(info, message);
        }
    }
}
}   // namespace f4m_1425c3220

// @f4 0x1425c3320
namespace f4m_1425c3320 {
namespace bnet {
enum BNetError { BNET_OK = 0 };
}

namespace BSPlatform {
enum BNetResult {};

struct BSErrorLogInfo {
  unsigned int eType;
  unsigned __int64 uiId;
  unsigned int uiCode;
  __int64 iTimestamp;
  int iHttpStatus;
  int iDetail;
  __int64 iBNetError;
  BNetResult eResult;
  unsigned __int64 uiOperationId;
  unsigned __int64 Parameters[5];
};

struct AsyncRequest {
  char pad00[0x28];
  __int64 iTimestamp;
  char pad30[0x8];
  unsigned int uiCode;
};

struct ResponseStatus {
  int eState;
  __int64 iBNetError;
  int iHttpStatus;
  int iDetail;
  char pad18[0x258 - 0x18];
};

struct AccountAuthenticationStatus {
  ResponseStatus Responses[5];
};

struct BSBNetEnvironment {
  char pad[1];
};

struct BSBethesdaPlatform {
  char pad00[0x10];
  BSBNetEnvironment Environment;
  char pad11[0x54 - 0x11];
  bool bInitialized;
};

struct BSBNetLogger {
  static void SubmitResponseForLogging(
      unsigned __int64 aOperationId, bnet::BNetError aeErrorCode,
      const AccountAuthenticationStatus &arAuthenticationStatus);
};
} // namespace BSPlatform

extern BSPlatform::BSBethesdaPlatform *DAT_145a679f0;
extern BSPlatform::AsyncRequest *FUN_142577070(
    BSPlatform::BSBethesdaPlatform *self, unsigned __int64 auiRequestId);
extern int FUN_1425b1f90(BSPlatform::BSBNetEnvironment *self);
extern BSPlatform::BNetResult FUN_14259c010(__int64 aeErrorCode);
extern void FUN_1425c3790(const BSPlatform::BSErrorLogInfo &aErrorInfo,
                          const char *apLocalOnlyMessage);

namespace BSPlatform {
// src: PC_PDB_2019 0x1425c3320
void BSBNetLogger::SubmitResponseForLogging(
    unsigned __int64 aOperationId, bnet::BNetError aeErrorCode,
    const AccountAuthenticationStatus &arAuthenticationStatus) {
  if (!DAT_145a679f0->bInitialized)
    return;
  unsigned int uiCode = 0;
  __int64 iTimestamp = 0;
  char szLocalMessage[768] = "";
  AsyncRequest *pRequest = FUN_142577070(DAT_145a679f0, aOperationId);
  if (pRequest) {
    uiCode = pRequest->uiCode;
    iTimestamp = pRequest->iTimestamp;
  }
  for (unsigned __int64 i = 0; i < 5; ++i) {
    const ResponseStatus &rResponse =
        arAuthenticationStatus.Responses[(int)i];
    int eState = rResponse.eState;
    if (eState != 1) {
      if (eState != 0)
        continue;
      int iHttpStatus = rResponse.iHttpStatus;
      if (iHttpStatus < FUN_1425b1f90(&DAT_145a679f0->Environment))
        continue;
    }
    {
      BNetResult eResult = FUN_14259c010(rResponse.iBNetError);
      if (FUN_1425b1f90(&DAT_145a679f0->Environment) < 0 ||
          (eResult != 0x6b && eResult != 0xf && eResult != 0x78)) {
        BSErrorLogInfo logErrorInfo = {2,
                                       i,
                                       uiCode,
                                       iTimestamp,
                                       rResponse.iHttpStatus,
                                       rResponse.iDetail,
                                       rResponse.iBNetError,
                                       eResult,
                                       aOperationId};
        FUN_1425c3790(logErrorInfo, szLocalMessage);
      }
    }
  }
}
} // namespace BSPlatform
}   // namespace f4m_1425c3320

// @f4 0x1425c34b0
namespace f4m_1425c34b0 {
namespace bnet {
enum BNetError : __int64 { BNET_OK = 0 };

class HttpResponseInfo {
public:
  int iHttpStatus;
  int iDetail;
};
} // namespace bnet

namespace BSPlatform {
enum BNetResult {};

struct BSErrorLogInfo {
  unsigned int eType;
  unsigned __int64 uiId;
  unsigned int uiCode;
  __int64 iTimestamp;
  int iHttpStatus;
  int iDetail;
  __int64 iBNetError;
  BNetResult eResult;
  unsigned __int64 uiOperationId;
  unsigned __int64 Parameters[5];
};

struct AsyncRequest {
  char pad00[0x28];
  __int64 iTimestamp;
  char pad30[0x8];
  unsigned int uiCode;
};

struct BSBNetEnvironment {
  char pad[1];
};

struct BSBethesdaPlatform {
  char pad00[0x10];
  BSBNetEnvironment Environment;
  char pad11[0x54 - 0x11];
  bool bInitialized;
};

struct BSBNetLogger {
  static void SubmitResponseForLogging(unsigned __int64 aOperationId,
                                       bnet::BNetError aeErrorCode,
                                       const bnet::HttpResponseInfo &arHttpResponseInfo);
};
} // namespace BSPlatform

extern BSPlatform::BSBethesdaPlatform *DAT_145a679f0;
extern BSPlatform::AsyncRequest *FUN_142577070(BSPlatform::BSBethesdaPlatform *self,
                                               unsigned __int64 auiRequestId);
extern int FUN_1425b1f90(BSPlatform::BSBNetEnvironment *self);
extern BSPlatform::BNetResult FUN_14259c010(bnet::BNetError aeErrorCode);
extern void FUN_1425c3790(const BSPlatform::BSErrorLogInfo &aErrorInfo,
                          const char *apLocalOnlyMessage);

namespace BSPlatform {
// src: PC_PDB_2019 0x1425c34b0
void BSBNetLogger::SubmitResponseForLogging(unsigned __int64 aOperationId,
                                            bnet::BNetError aeErrorCode,
                                            const bnet::HttpResponseInfo &arHttpResponseInfo) {
  if (!DAT_145a679f0->bInitialized)
    return;
  if (aeErrorCode == 0) {
    int iHttpStatus = arHttpResponseInfo.iHttpStatus;
    if (iHttpStatus < FUN_1425b1f90(&DAT_145a679f0->Environment))
      return;
  }
  BNetResult eResult = FUN_14259c010(aeErrorCode);
  if (FUN_1425b1f90(&DAT_145a679f0->Environment) >= 0 &&
      (eResult == 0x6b || eResult == 0xf || eResult == 0x78))
    return;
  unsigned int uiCode = 0;
  __int64 iTimestamp = 0;
  char szLocalMessage[768] = "";
  AsyncRequest *pRequest = FUN_142577070(DAT_145a679f0, aOperationId);
  if (pRequest) {
    uiCode = pRequest->uiCode;
    iTimestamp = pRequest->iTimestamp;
  }
  BSErrorLogInfo logErrorInfo = {3,
                                 0,
                                 uiCode,
                                 iTimestamp,
                                 arHttpResponseInfo.iHttpStatus,
                                 arHttpResponseInfo.iDetail,
                                 aeErrorCode,
                                 eResult,
                                 aOperationId};
  FUN_1425c3790(logErrorInfo, szLocalMessage);
}
} // namespace BSPlatform
}   // namespace f4m_1425c34b0

// @f4 0x1425c3610
namespace f4m_1425c3610 {
namespace BSPlatform {
struct BSBethesdaPlatform;
}
extern BSPlatform::BSBethesdaPlatform* DAT_145a679f0;
namespace BSPlatform {
enum BNetResult { BNET_RESULT_NONE = 0 };

class BSAsyncRequestBase {
public:
	char pad[0x28];
	const char* url;
	char pad2[0x8];
	int requestType;
};

struct BSErrorLogInfo {
	int severity;
	void* context;
	int requestType;
	const char* url;
	const char* reserved;
	unsigned __int64 flags;
	int result;
	unsigned __int64 operationId;
	unsigned __int64 extra[5];
};

struct BSBNetEnvironment {
	int QMinHttpResonseStatusToLog() const;
};

struct BSBethesdaPlatform {
	char pad[0x10];
	char envStorage[0x44];
	bool loggingEnabled;
	friend struct BSBNetLogger;
private:
	BSAsyncRequestBase* GetRequest(unsigned __int64 id) const;
};


void LogErrorToBNet(const BSErrorLogInfo& info, const char* msg);

struct BSBNetLogger {
	static void SubmitResponseForLogging(unsigned __int64 aOperationId, BNetResult aeResult, const char* apResponseMessage);
};

// src: PC_PDB_2019 0x1425c3610
void BSBNetLogger::SubmitResponseForLogging(unsigned __int64 aOperationId, BNetResult aeResult, const char* apResponseMessage)
{
	if (!DAT_145a679f0->loggingEnabled)
		return;
	if (reinterpret_cast<const BSBNetEnvironment*>(DAT_145a679f0->envStorage)->QMinHttpResonseStatusToLog() >= 0 && (aeResult == 0x6b || aeResult == 0xf || aeResult == 0x78))
		return;
	int requestType = 0;
	const char* url = 0;
	char szLocalMessage[0x300];
	szLocalMessage[0] = 0;
	memset(szLocalMessage + 1, 0, 0x2ff);
	BSAsyncRequestBase* request = DAT_145a679f0->GetRequest(aOperationId);
	if (request) {
		requestType = request->requestType;
		url = request->url;
	}
	BSErrorLogInfo logErrorInfo;
	logErrorInfo.flags = 0x1000000000000ull;
	logErrorInfo.severity = 3;
	logErrorInfo.context = 0;
	logErrorInfo.requestType = requestType;
	logErrorInfo.url = url;
	logErrorInfo.reserved = 0;
	memset(logErrorInfo.extra, 0, sizeof(logErrorInfo.extra));
	logErrorInfo.result = aeResult;
	logErrorInfo.operationId = aOperationId;
	LogErrorToBNet(logErrorInfo, szLocalMessage);
}
}
}   // namespace f4m_1425c3610

// @f4 0x1425c3740
namespace f4m_1425c3740 {
extern "C" void* DAT_145a679f0;
extern "C" int32_t FUN_1425b1f90(void* self);

extern "C" bool FUN_1425c3740(uint32_t code)
{
    int32_t result = FUN_1425b1f90(reinterpret_cast<uint8_t*>(DAT_145a679f0) + 0x10);
    if (result >= 0) {
        if (code == 0xF || code == 0x6B || code == 0x78) {
            return false;
        }
    }
    return true;
}
}   // namespace f4m_1425c3740

// @f4 0x1425c3790
namespace f4m_1425c3790 {
extern "C" __declspec(dllimport) __int64 _Xtime_get_ticks();

struct BNetState {
  char startup[10];
  bool initialized;
  char configuration[73];
  bool logErrors;
};
extern BNetState *DAT_145a679f0;
struct BNetError {
  unsigned type;
  __int64 id;
  unsigned code;
  __int64 timestamp;
  int result, detail;
  unsigned service;
  unsigned requestInfo;
  unsigned request;
  unsigned __int64 identifier;
  unsigned __int64 parameters[5];
};
struct LogRequest {
  void *entry, *context, *owner;
};
extern void FUN_1425c3c50(const char *);
extern void FUN_1400431d0(char *, size_t, const char *, ...);
extern void FUN_14260d940(LogRequest *, const char *);
extern void FUN_142597100(LogRequest *);
extern void FUN_1425c3d50(const char *, bool);

// src: LogErrorToBNet diagnostic and serialized error formats
void FUN_1425c3790(const BNetError &error, const char *message) {
  if (!DAT_145a679f0->initialized)
    FUN_1425c3c50("LogErrorToBNet: BNet not initialized");
  if (!DAT_145a679f0->logErrors)
    return;
  char report[1280] = "";
  __int64 timestamp =
      error.timestamp ? error.timestamp : _Xtime_get_ticks() / 10000;
  switch (error.type) {
  case 1:
  case 2:
  case 3:
    FUN_1400431d0(report, sizeof(report),
                  "%u.%u.%I64i.%u.%d.%d.%u.%u.%I64u.%I64i", 1u, error.type,
                  error.id, error.code, error.result, error.detail,
                  error.service, error.request, error.identifier, timestamp);
    break;
  case 99:
    FUN_1400431d0(report, sizeof(report),
                  "%u.%u.%I64i.%u.%I64u.%I64u.%I64u.%I64u.%I64u.%I64i", 1u,
                  error.type, error.id, error.code, error.parameters[0],
                  error.parameters[1], error.parameters[2], error.parameters[3],
                  error.parameters[4], timestamp);
    break;
  }
  if (report[0]) {
    LogRequest request;
    FUN_14260d940(&request, report);
    FUN_142597100(&request);
    if (message && *message) {
      char description[1280] = "";
      strcat_s(description, sizeof(description), message);
      strcat_s(description, sizeof(description), " (");
      strcat_s(description, sizeof(description), report);
      strcat_s(description, sizeof(description), ")");
      FUN_1425c3d50(description, true);
    } else {
      FUN_1425c3d50(report, true);
    }
  }
}
}   // namespace f4m_1425c3790

// @f4 0x1425c39c0
namespace f4m_1425c39c0 {
namespace BSPlatform {
struct BSEventLogInfo {
  int type;
  __int64 timestamp;
  const char *sessionId;
  const char *category;
  const char *eventType;
  const char *source;
  const char *payload;
};
struct LogState {
  char platformState[10];
  bool initialized;
  bool disabled;
  char productState[68];
  int productId;
  char environmentState[8];
  bool loggingEnabled;
  bool production;
};
struct LogRequest {
  void *request;
  void *owner;
  void *state;
};
} // namespace BSPlatform
extern BSPlatform::LogState * __restrict DAT_145a679f0;
extern void FUN_1425c3c50(const char *);
extern int FUN_1425b1870();
extern const char *FUN_142607960(uint32_t);
extern void FUN_14260db30(BSPlatform::LogRequest *, const char *, unsigned int,
                          const char *, const char *);
extern void FUN_142597100(BSPlatform::LogRequest *);
extern void FUN_1425c3d50(const char *, uint8_t);
int FormatTextBuffer(char *, size_t, const char *, ...);

namespace BSPlatform {
// src: PC_PDB_2019 0x1425c39c0
void LogEventToBNet(const BSEventLogInfo &aEventInfo,
                    const char *apLocalOnlyMessage) {
  if (!DAT_145a679f0->initialized)
    FUN_1425c3c50("LogEventToBNet: BNet not initialized");
  if (DAT_145a679f0->loggingEnabled && !DAT_145a679f0->disabled) {
    __int64 timestamp = aEventInfo.timestamp;
    if (!timestamp)
      timestamp = std::chrono::duration_cast<std::chrono::milliseconds>(
                      std::chrono::system_clock::now().time_since_epoch())
                      .count();
    if (aEventInfo.type == 99) {
      char szHeader[2048] = "";
      char szSessionId[260] = "null";
      if (aEventInfo.sessionId && *aEventInfo.sessionId)
        FormatTextBuffer(szSessionId, sizeof(szSessionId), "\"%s\"",
                         aEventInfo.sessionId);
      bool production = DAT_145a679f0->production;
      int productId = DAT_145a679f0->productId;
      __int64 milliseconds;
      const char *eventType = aEventInfo.eventType ? aEventInfo.eventType : "";
      milliseconds = timestamp % 1000;
      FormatTextBuffer(
          szHeader, sizeof(szHeader),
          "{ \"event_type\": \"%s\", \"product_id\": %d, \"environment\": "
          "\"%s\", \"platform_id\": %d, \"player_ip\": null, \"server_ip\": "
          "null, \"server_source\": null, \"server_version\": null, "
          "\"game_version\": \"%s\", \"timestamp\": %I64i, \"timestamp_ms\": "
          "%I64i, \"session_id\": %s }",
          eventType, productId, FUN_142607960(production ? 1 : 0),
          FUN_1425b1870(), "1.10.163.0", (timestamp / 1000), milliseconds, szSessionId);
      const char * data;
      auto t1 = aEventInfo.payload;
      data = aEventInfo.payload ? t1 : "";
      bool live = DAT_145a679f0->production;
      const char *name = aEventInfo.eventType ? aEventInfo.eventType : "";
      LogRequest request;
      FUN_14260db30(&request, name, live ? 1 : 0, szHeader, data);
      FUN_142597100(&request);
    }
    FUN_1425c3d50(apLocalOnlyMessage, true);
  }
}
} // namespace BSPlatform
}   // namespace f4m_1425c39c0

// @f4 0x1425c3c50
namespace f4m_1425c3c50 {
extern "C" __declspec(dllimport) int __cdecl vsprintf_s(char*, size_t, const char*, va_list);

extern const char* DAT_1438b2890;
extern const char* DAT_1438b2898;
extern bool DAT_1438b28b8;

// src: PC_PDB_2019 0x141cf37f0
class BSLog
{
public:
    bool WriteEntry(const char*, bool);
};

extern BSLog* FUN_141cf37f0(BSLog*, const char*, const char*, bool, unsigned int, unsigned int);
extern BSLog DAT_1465a3390;
extern "C" void DAT_142c04b80();

namespace
{
    // src: reasoned from the local log constructor and exit registration
    struct LocalLogRegistration
    {
        LocalLogRegistration()
        {
            FUN_141cf37f0(&DAT_1465a3390, DAT_1438b2890, DAT_1438b2898, true, 4, 2048);
            atexit(DAT_142c04b80);
        }
    };

    // src: PC_PDB_2019 0x1425c3c50
    bool WriteLocalLogMessage(const char* apMessage, bool abFlush)
    {
        if (DAT_1438b28b8 && *apMessage) {
            static LocalLogRegistration registration;
            return DAT_1465a3390.WriteEntry(apMessage, abFlush);
        }
        return false;
    }
}

namespace BSPlatform
{
    // src: reasoned from the two flags that gate local logging
    class BSBethesdaPlatform
    {
    public:
        uint64_t unk00;
        uint16_t unk08;
        bool suppressLocalLog;
        uint32_t unk0C;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
        uint64_t unk38;
        uint64_t unk40;
        uint64_t unk48;
        uint32_t unk50;
        bool forceLocalLog;
    };
}

extern BSPlatform::BSBethesdaPlatform* DAT_145a679f0;

namespace BSPlatform
{
    // src: PC_PDB_2019 0x1425c3c50
    void LogLocalOnlyMessage(const char* apFormat, ...)
    {
        BSBethesdaPlatform* pinstanceS = DAT_145a679f0;
        if (pinstanceS->forceLocalLog || !pinstanceS->suppressLocalLog) {
            char szBuffer[1280] = { 0 };
            va_list ap;
            va_start(ap, apFormat);
            vsprintf_s(szBuffer, sizeof(szBuffer), apFormat, ap);
            va_end(ap);
            WriteLocalLogMessage(szBuffer, false);
        }
    }
}
}   // namespace f4m_1425c3c50

// @f4 0x1425c3d50
namespace f4m_1425c3d50 {
// src: PC_PDB_2019 0x1425c3d50

extern unsigned char DAT_1438b28b8;
extern const char* DAT_1438b2890;
extern const char* DAT_1438b2898;
extern "C" void DAT_142c04b80();
extern void* FUN_141cf37f0(void*, const char*, const char*, bool, unsigned int, unsigned int);
extern "C" bool FUN_141cf3d20(void*, const char*, bool);

class BSLog
{
public:
    BSLog(const char* title, const char* folder, bool append, unsigned int maxLogs, unsigned int bufferSize)
    {
        FUN_141cf37f0(this, title, folder, append, maxLogs, bufferSize);
        atexit(DAT_142c04b80);
    }

private:
    std::aligned_storage<0x58, 8>::type m_storage;
};

namespace
{
    // src: PC_PDB_2019 0x1425c3d50
    bool DAT_1465a33e8(const char* apMessage, bool bShouldOutputToDebugConsole)
    {
        if (DAT_1438b28b8 && apMessage && *apMessage) {
            static BSLog DAT_1465a3390(DAT_1438b2890, DAT_1438b2898, true, 4, 0x800);
            return FUN_141cf3d20(&DAT_1465a3390, apMessage, false);
        }
        return true;
    }
}
}   // namespace f4m_1425c3d50

// @f4 0x1425c3f00
namespace f4m_1425c3f00 {
// src: PC_PDB_2019 0x1425c3f00

class BSFixedString {
public:
    BSFixedString(const char* apString);
    ~BSFixedString();
    BSFixedString& operator=(BSFixedString&& arOther);
    const char* QString() const;

private:
    void* pData;
};

namespace BSCRC32 {
    enum ForceCaseMode {
        FORCE_NONE = 0
    };
    uint32_t GenerateCRC(uint32_t& arCRC, const char* __restrict apString, ForceCaseMode aeForceCase, uint32_t auiSeed);
}

namespace BSPlatform {

class BSAsyncRequestBase {
public:
    virtual ~BSAsyncRequestBase();
    void SetName(const char* apName);

private:
    uint8_t reserved08[0x28];
    BSFixedString strName;      // 0x30
    uint32_t uiNameCRC;         // 0x38
};

// Stores the request name and caches its CRC for fast lookups.
void BSAsyncRequestBase::SetName(const char* apName) {
    strName = BSFixedString(apName);
    const char* pName = strName.QString();
    BSCRC32::GenerateCRC(uiNameCRC, pName, BSCRC32::FORCE_NONE, 0);
}

}
}   // namespace f4m_1425c3f00

// @f4 0x1425c3f60
namespace f4m_1425c3f60 {
// src: PC_PDB_2019 0x1425c3f60
// BSPlatform::BSCreationClubManager::BSCreationClubManager(apParent, apAccountManager) (BSPlatform/BSCreationClubManager.cpp)

// BSTArrayHeapAllocator::BSTArrayHeapAllocator / ~BSTArrayHeapAllocator, BSTArrayBase::BSTArrayBase / ~BSTArrayBase
void FUN_141b10fd0(void* apAllocator);
void FUN_141b11250(void* apAllocator);
void FUN_141b10d00(BSTArrayBase* apBase);
void FUN_141b10fc0(BSTArrayBase* apBase);

// The allocator and count bases with their (out-of-line) constructors.
template <class Allocator>
struct BSTArrayAllocatorPart : Allocator
{
    BSTArrayAllocatorPart() { FUN_141b10fd0(this); }
    ~BSTArrayAllocatorPart() { FUN_141b11250(this); }
};

struct BSTArrayBasePart : BSTArrayBase
{
    BSTArrayBasePart() { FUN_141b10d00(this); }
    ~BSTArrayBasePart() { FUN_141b10fc0(this); }
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public BSTArrayAllocatorPart<Allocator>, public BSTArrayBasePart
{
};

// src: PC_PDB_2019 (BSStringT<char,-1,DynamicMemoryManagementPol>, reduced)
class DynamicMemoryManagementPol;
template <class T, int N, class Policy>
class BSStringT
{
public:
    T* pString;          // 00
    uint16_t usLen;      // 08
    uint16_t usMaxLen;   // 0a
};

namespace BSPlatform
{
    class BSBethesdaPlatform;
    class BSBNetAccountManager;

    // src: PC_PDB_2019 (BSPlatform::BSCreationClubManager)
    class BSCreationClubManager
    {
    public:
        BSCreationClubManager(BSBethesdaPlatform* apParent, BSBNetAccountManager* apAccountManager);

        BSBethesdaPlatform* pParent;                                                   // 00
        BSBNetAccountManager* pAccountManager;                                         // 08
        BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol> > CachedCategories;   // 10
    };

    BSCreationClubManager::BSCreationClubManager(BSBethesdaPlatform* apParent, BSBNetAccountManager* apAccountManager)
        : pParent(apParent), pAccountManager(apAccountManager)
    {
    }
}
}   // namespace f4m_1425c3f60

// @f4 0x1425c3fb0
namespace f4m_1425c3fb0 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void* FUN_140b5a940(void*);

void FUN_1425c3fb0(Object* apArg1)
{
    FUN_140b5a940(&apArg1->m10);
}
}   // namespace f4m_1425c3fb0

// @f4 0x1425c3fc0
namespace f4m_1425c3fc0 {
// Does nothing (an empty override or callback).
void FUN_1425c3fc0()
{
}
}   // namespace f4m_1425c3fc0

// @f4 0x1425c3fd0
namespace f4m_1425c3fd0 {
void FUN_1425c3fd0()
{
}
}   // namespace f4m_1425c3fd0

// @f4 0x1425c3fe0
namespace f4m_1425c3fe0 {
// Does nothing (an empty override or callback).
void FUN_1425c3fe0()
{
}
}   // namespace f4m_1425c3fe0

// @f4 0x1425c3ff0
namespace f4m_1425c3ff0 {
struct TargetObject
{
    uint64_t unk00;
    uint8_t unk08;
    uint8_t unk09;
    uint8_t unk0a;
    uint8_t unk0b;
};

extern "C" bool FUN_1425c3ff0(TargetObject* self)
{
    TargetObject* target = (TargetObject*)self->unk00;
    if (target != nullptr && target->unk0a != 0)
    {
        return true;
    }
    return false;
}
}   // namespace f4m_1425c3ff0
