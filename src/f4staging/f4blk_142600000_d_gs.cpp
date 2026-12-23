// src/f4staging/f4blk_142600000_d_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14260d940
namespace f4m_14260d940 {
class FeatureRegistry {
public:
    virtual bool Enabled(unsigned int feature) const;
};
struct SdkServices {
    void* primary;
    FeatureRegistry features;
};
extern SdkServices* DAT_1466a3978;
extern void* DAT_1465a22c8;
extern int DAT_1438b09d4;
extern int DAT_1438b09d8;
extern const char DAT_143050460[];
void FUN_1426087a0(int level, const char* message);

struct EventLogResult;
void FUN_1425adae0(EventLogResult*);
struct EventLogResult {
    EventLogResult() { FUN_1425adae0(this); }
    unsigned __int64 fields[4];
    ~EventLogResult();
};
struct EventData;
struct EmptyCallback {};
namespace bnet {
    class BaseCallback {
    public:
        virtual ~BaseCallback() {}
    };
}
struct EventCallback : bnet::BaseCallback {
    unsigned char storage[0x448];
};

EventCallback FUN_142608830(const EmptyCallback&);
EventLogResult FUN_14260e330(const EventData&, const bnet::BaseCallback&);

namespace bnet {
    class EventLog {
    public:
        static EventLogResult CollectErrorData(const EventData& data);
    };
}

// src: string at 0x143050460
EventLogResult bnet::EventLog::CollectErrorData(const EventData& data)
{
    if (!DAT_1466a3978->features.Enabled(14)) {
        if (DAT_1465a22c8 && DAT_1438b09d4 <= 5 && DAT_1438b09d8 >= 0)
            FUN_1426087a0(5, DAT_143050460);
        return EventLogResult();
    }
    EmptyCallback handler;
    return FUN_14260e330(data, FUN_142608830(handler));
}
}   // namespace f4m_14260d940

// @f4 0x14260db30
namespace f4m_14260db30 {
class FeatureRegistry {
public:
    virtual bool Enabled(unsigned int feature) const;
};
struct SdkServices {
    void* primary;
    FeatureRegistry features;
};
extern SdkServices* DAT_1466a3978;
extern void* DAT_1465a22c8;
extern int DAT_1438b09d4;
extern int DAT_1438b09d8;
extern const char DAT_143050500[];
void FUN_1426087a0(int level, const char* message);

struct EventLogResult;
void FUN_1425adae0(EventLogResult*);
struct EventLogResult {
    EventLogResult() { FUN_1425adae0(this); }
    unsigned __int64 fields[4];
    ~EventLogResult();
};
struct EventData;
struct LogContext;
struct LogDetails;
struct EmptyCallback {};
namespace bnet {
    class BaseCallback {
    public:
        virtual ~BaseCallback() {}
    };
}
struct EventCallback : bnet::BaseCallback {
    unsigned char storage[0x448];
};

EventCallback FUN_1426087e0(const EmptyCallback&);
EventLogResult FUN_14260e410(const EventData&, unsigned int, const LogContext&, const LogDetails&, const bnet::BaseCallback&);

namespace bnet {
    class EventLog {
    public:
        static EventLogResult CollectLogData(const EventData& data, unsigned int kind, const LogContext& context, const LogDetails& details);
    };
}

// src: string at 0x143050500
EventLogResult bnet::EventLog::CollectLogData(const EventData& data, unsigned int kind, const LogContext& context, const LogDetails& details)
{
    if (!DAT_1466a3978->features.Enabled(14)) {
        if (DAT_1465a22c8 && DAT_1438b09d4 <= 5 && DAT_1438b09d8 >= 0)
            FUN_1426087a0(5, DAT_143050500);
        return EventLogResult();
    }
    EmptyCallback handler;
    return FUN_14260e410(data, kind, context, details, FUN_1426087e0(handler));
}
}   // namespace f4m_14260db30

// @f4 0x14260dd70
namespace f4m_14260dd70 {
class FeatureRegistry {
public:
  virtual bool isEnabled(unsigned feature) const;
};
struct Runtime {
  void *services;
  FeatureRegistry features;
};
extern Runtime *DAT_1466a3978;
extern void *DAT_1465a22c8;
extern int DAT_1438b09d4, DAT_1438b09d8;
extern const char DAT_143050500[], DAT_1430505a0[], DAT_143050610[];
extern void FUN_1426087a0(int level, const char *message, ...);

static inline void logEventError(const char *message) {
  if (DAT_1465a22c8 && DAT_1438b09d4 <= 5 && DAT_1438b09d8 >= 0)
    FUN_1426087a0(5, message);
}

namespace bnet {
namespace EventLog {
struct RequestHandle;
}
} // namespace bnet
extern void FUN_1425adae0(bnet::EventLog::RequestHandle *);

namespace bnet {
namespace EventLog {
struct RequestHandle {
  void *operation;
  void *context;
  void *owner;
  long long requestId;
  RequestHandle() { FUN_1425adae0(this); }
  ~RequestHandle();
};
struct BatchRange {
  const void *messages;
  size_t count;
};
struct HttpText {
  size_t capacity, length;
  char buffer[512];
};
struct ResponseCallback {
  virtual ~ResponseCallback() {}
  void *context() const { return const_cast<ResponseCallback *>(this); }
  long long id;
  bool enabled;
  void *pending;
  int status, code;
  HttpText headers, message;
  struct OnResponse {
    OnResponse() {}
  } onResponse;
};
// The call passes a private sixteen-byte copy of the batch range.
RequestHandle FUN_14260e520(unsigned, BatchRange, void *);
} // namespace EventLog
} // namespace bnet

// Construction uses caller-supplied storage and returns its address for the
// submission.
extern bnet::EventLog::ResponseCallback
FUN_142608880(const bnet::EventLog::ResponseCallback::OnResponse &);

// src: STRING EventLog::CollectLogData
bnet::EventLog::RequestHandle
FUN_14260dd70(unsigned category, const bnet::EventLog::BatchRange &messages) {
  using namespace bnet::EventLog;
  if (!DAT_1466a3978->features.isEnabled(14)) {
    logEventError(DAT_143050500);
    return RequestHandle();
  }
  if (messages.count > 100) {
    logEventError(DAT_1430505a0);
    return RequestHandle();
  }
  if (!messages.count) {
    logEventError(DAT_143050610);
    return RequestHandle();
  }
  return FUN_14260e520(category, messages,
                       FUN_142608880(ResponseCallback::OnResponse()).context());
}
}   // namespace f4m_14260dd70
