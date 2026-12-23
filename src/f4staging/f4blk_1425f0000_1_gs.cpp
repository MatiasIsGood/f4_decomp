// src/f4staging/f4blk_1425f0000_1_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <atomic>
#include <vector>

// @f4 0x1425f12a0
namespace f4m_1425f12a0 {
extern const char DAT_14304cc70[];
extern "C" __declspec(dllimport) __int64 _Xtime_get_ticks();
extern void (*DAT_1465a34c0)(void *);
extern const char *DAT_1438b63e0;
extern void FUN_1425ddfd0(void *), FUN_1425ddfe0(void *);
extern size_t FUN_14259b740(const char *);
extern void FUN_14257a330(void *, const char *, size_t);
extern void FUN_1425f3620(void *, const char *);
extern void FUN_1425f8000(void *, const void *);
extern void FUN_1425f4ae0(void *);
extern void FUN_1425f1af0(void *), FUN_1425f2650(void *);
extern void FUN_1425f1b20(void *), FUN_1425afd50(void *);
typedef void (*SlotOperation)(void *);
extern void FUN_142937244(void *, size_t, int, SlotOperation, SlotOperation);
extern const void *DAT_14304cb88[], *DAT_14304cbc0[];

extern void FUN_1425ddfc0(void *);
extern void FUN_1425f24d0(void *);
extern void FUN_1425f24b0(void *);
extern void FUN_1425f1bc0(void *);
extern void FUN_1425afc10(void *);
extern void FUN_1425f2590(void *);
extern void FUN_1425f2240(void *);
extern void FUN_1425f2220(void *);
extern void FUN_1425f1e10(void *);
extern void FUN_142579110(void *);
extern void FUN_1425f1d20(void *);

extern void FUN_1425f1ee0(void *);
extern void FUN_1425f22a0(void *);
extern void FUN_1425ec410(void *);
namespace bnet {
class ConnectionInfo;
class SDKTerminatedCB;
class Job;
template <class T> class __declspec(novtable) IDispenser {
  public:
    ~IDispenser() { FUN_1425f1ee0(this); }
    virtual T *Dispense() = 0;
};
class __declspec(novtable) IHttpConnectionProvider {
  public:
    ~IHttpConnectionProvider() { FUN_1425f22a0(this); }
    virtual void *GetConnection() = 0;
};
class __declspec(novtable) IJobCollection {
  public:
    ~IJobCollection() { FUN_1425ec410(this); }
    virtual void AddJob(Job *) = 0;
};

struct OptionalCount {
    size_t count;
    bool present;
    ~OptionalCount() { FUN_142579110(this); }
};

struct FixedText {
    void *allocator;
    size_t size;
    char buffer[256];
    FixedText(const char *s) : size(0) {
        buffer[0] = 0;
        FUN_14257a330(this, s, FUN_14259b740(s));
    }
};
struct EndpointPath {
    void *allocator;
    size_t size;
    char buffer[261];
    // Q14: Bind the source pointer before clearing the destination.
    EndpointPath(const char *const &path) : size(0) {
        buffer[0] = 0;
        FUN_1425f3620(this, path);
    }
};
struct Error {
    size_t code;
    FixedText message;
};
struct Errors {
    void *first, *last, *limit;
    size_t count;
    char storage[0x348];
    Errors() : first(0), last(0), limit(0), count(0) {}
    ~Errors() { FUN_1425f1e10(this); }
};
struct Rate {
    double seconds;
    Rate(double value) : seconds(value) {}
};
class BNetOption {
  public:
    char options[0x14];
    int m_systemActivationSettings;
    char settings[0x18];
    unsigned m_jobThreadCount;
    size_t getLoopCount() const { return m_jobThreadCount; }
    char alignMasks[4];
    char m_threadAffinities[0x108];
    char m_threadPriorities[0x88];
    int m_threadSleepTime;
    char socketOptions[0x24];
    bool m_ignoreSslCertificate;
    char platformOptions[0x2f];
    char persistentUserIdText[0x108];
    bool m_enableSimulatedNetworkFailures;
    double m_requestFailureRate, m_requestDelayRate;
    struct Bounds {
        double min, max;
        Bounds(double lo, double hi) : min(lo), max(hi) {}
    } bounds;
    OptionalCount FUN_1425f44a0() const;
};
struct Mutex_FUN_1425ddfa0 {
    char criticalSection[40];
    // The constructor initializes one critical section and reads no second argument.
    Mutex_FUN_1425ddfa0();
    ~Mutex_FUN_1425ddfa0() { FUN_1425ddfc0(this); }
};
struct Guard {
    Mutex_FUN_1425ddfa0 *mutex;
    Guard(Mutex_FUN_1425ddfa0 *m) : mutex(m) {
        if (mutex)
            FUN_1425ddfd0(mutex);
    }
    ~Guard() {
        if (mutex)
            FUN_1425ddfe0(mutex);
    }
};
class Network;
struct SocketRuntime_FUN_1425f17e0 {
    bool initialized;
    SocketRuntime_FUN_1425f17e0(const BNetOption &, const void *, Network *const &);
    ~SocketRuntime_FUN_1425f17e0() { FUN_1425f24d0(this); }
};
template <bool Jobs> struct QueueBase {
    const void *const *vtable;
    ~QueueBase();
};
template <bool Jobs> struct Queue : QueueBase<Jobs> {
    unsigned index;
    struct Buffer {
        int64_t storage[8];
    } buffers[2];
    Queue() {
        this->vtable = Jobs ? DAT_14304cbc0 : DAT_14304cb88;
        index = 0;
        FUN_142937244(buffers, sizeof(Buffer), 2, Jobs ? FUN_1425f1b20 : FUN_1425f1af0,
                      Jobs ? FUN_1425afd50 : FUN_1425f2650);
    }
    ~Queue();
};
struct LoopContext_FUN_142643d80 {
    char slots[0xd028];
    LoopContext_FUN_142643d80(const void *);
    ~LoopContext_FUN_142643d80() { FUN_1425f24b0(this); }
};
struct LoopContext : LoopContext_FUN_142643d80 {
    int mode, threads;
    Network *jobs, *connections, *callbacks;
    LoopContext(const void *slots, const BNetOption &config, Network *network)
        : LoopContext_FUN_142643d80(slots), mode(config.m_systemActivationSettings),
          threads(config.m_threadSleepTime), jobs(network), connections(network), callbacks(network) {}
};
struct NetworkLoop_FUN_1425f0590 {
    char state[0xd058];
    NetworkLoop_FUN_1425f0590(size_t, const LoopContext &);
    ~NetworkLoop_FUN_1425f0590() { FUN_1425f1bc0(this); }
};
class SDKInternalErrorCB {
  public:
    void *service, *deleter;
    SDKInternalErrorCB(SDKInternalErrorCB &&rhs) : service(rhs.service), deleter(rhs.deleter) {
        rhs.service = 0;
        rhs.deleter = 0;
    }
    ~SDKInternalErrorCB() { FUN_1425afc10(this); }
};
template <class T> struct NetworkAllocator : std::allocator<T> {
    template <class U> struct rebind {
        typedef NetworkAllocator<U> other;
    };
    void deallocate(T *p, size_t) { DAT_1465a34c0(p); }
};
template <class T> struct ThreadVector {
    std::vector<T, NetworkAllocator<T>> dynamic;
    size_t count;
    T local[4];
    ~ThreadVector() {
        if (!dynamic.empty())
            dynamic.clear();
        count = 0;
    }
};
struct ThreadOptions_FUN_1425edbc0 {
    ThreadVector<size_t> masks;
    ThreadVector<int> priorities;
    ThreadOptions_FUN_1425edbc0(const void *, const void *);
};
struct ThreadEntry {
    char handle[0x18];
    size_t error;
};
static __forceinline const ThreadEntry *findError(const ThreadEntry *first, const ThreadEntry *last) {
    while (first != last && !first->error)
        ++first;
    return first;
}
struct ThreadRange {
    size_t count;
    ThreadEntry *entries;
    ThreadEntry *begin() const { return entries; }
    ThreadEntry *end() const { return entries + count; }
};
struct ThreadContainer_FUN_1425f1980 {
    char state[0x88];
    size_t count;
    ThreadEntry *entries;
    // Q14: Keep the scan and error reporting in the same scope.
    __forceinline void checkErrors(Errors &errors, Mutex_FUN_1425ddfa0 &errorsLock) const {
        const ThreadRange view = {count, entries};
        const ThreadEntry *it = findError(view.begin(), view.end());
        if (it != view.end()) {
            Error error = {it->error, DAT_14304cc70};
            Guard guard(&errorsLock);
            FUN_1425f8000(&errors, &error);
        }
    }
    ThreadContainer_FUN_1425f1980(void (*)(void *), NetworkLoop_FUN_1425f0590 *,
                                  const ThreadOptions_FUN_1425edbc0 &);
    ~ThreadContainer_FUN_1425f1980() { FUN_1425f2590(this); }
};
struct AtomicCount {
    std::atomic<long> value;
    AtomicCount() : value(0) {}
    void reset() { value.store(0); }
};
struct AcquirableFreeLessHeap {
    size_t state[6];
    explicit AcquirableFreeLessHeap(size_t);
    ~AcquirableFreeLessHeap() { FUN_1425f2240(this); }
};
template <class T> struct ConfigurationVariable {
    size_t state[5];
    ConfigurationVariable(const char *, T);
    ~ConfigurationVariable() { FUN_1425f1d20(this); }
};
struct WeakService {
    void *object, *control;
    WeakService() : object(0), control(0) {}
    ~WeakService() { FUN_1425f2220(this); }
};
class Network : public IDispenser<Job>, public IHttpConnectionProvider, public IJobCollection {
    virtual Job *Dispense();
    virtual void *GetConnection();
    virtual void AddJob(Job *);
    Errors errors;
    Mutex_FUN_1425ddfa0 errorsLock;
    SocketRuntime_FUN_1425f17e0 sockets;
    Queue<false> callbackQueue;
    OptionalCount configuredCount;
    Queue<true> jobQueue;
    void *currentJob;
    Mutex_FUN_1425ddfa0 jobsLock;
    LoopContext context;
    NetworkLoop_FUN_1425f0590 loop;
    SDKInternalErrorCB service;
    SDKTerminatedCB *user;
    AtomicCount stopping, stopped;
    ThreadContainer_FUN_1425f1980 workers;
    AtomicCount active;
    AcquirableFreeLessHeap heap;
    ConfigurationVariable<int> maxRetries;
    Queue<false> *callbacks;
    bool enableCallbacks;
    AtomicCount pending;
    int64_t startTicks;
    EndpointPath endpoint;
    bool simulateFailures;
    Rate requestFailureRate, requestDelayRate;
    BNetOption::Bounds bounds;
    WeakService cached;
    char cachedState[0xf0];
    Mutex_FUN_1425ddfa0 cacheLock;

  public:
    Network(ConnectionInfo &&connectionInfo, const BNetOption &config, SDKInternalErrorCB &&service,
            SDKTerminatedCB *user);
};

// src: PC_PDB_2019 0x1425f12a0
Network::Network(ConnectionInfo &&connectionInfo, const BNetOption &config, SDKInternalErrorCB &&other,
                 SDKTerminatedCB *opaque)
    : sockets(config, &connectionInfo, this), configuredCount(config.FUN_1425f44a0()), currentJob(0),
      context(&connectionInfo, config, this), loop(config.getLoopCount(), context),
      service(static_cast<SDKInternalErrorCB &&>(other)), user(opaque),
      workers(FUN_1425f4ae0, &loop,
              ThreadOptions_FUN_1425edbc0(config.m_threadAffinities, config.m_threadPriorities)),
      heap(0x300000), maxRetries(DAT_1438b63e0, 10), callbacks(&callbackQueue),
      enableCallbacks(config.m_ignoreSslCertificate), startTicks(_Xtime_get_ticks()),
      endpoint(config.persistentUserIdText), simulateFailures(config.m_enableSimulatedNetworkFailures),
      requestFailureRate(config.m_requestFailureRate), requestDelayRate(config.m_requestDelayRate),
      bounds(config.bounds.min, config.bounds.max) {
    stopping.reset();
    stopped.reset();
    workers.checkErrors(errors, errorsLock);
}
}
}   // namespace f4m_1425f12a0

// @f4 0x1425f17e0
namespace f4m_1425f17e0 {
struct NetConfig1425f17e0 {
    char pad[0x1cc];
    unsigned short wsaVersion;
};

struct WsaData1425f17e0 {
    unsigned short wVersion;
    unsigned short wHighVersion;
    unsigned short iMaxSockets;
    unsigned short iMaxUdpDg;
    char* lpVendorInfo;
    char szDescription[257];
    char szSystemStatus[129];
};

struct FixedString1425f17e0 {
    char dynamicBuffer;
    unsigned __int64 length;
    char buffer[256];
};

struct BNetErrorResult1425f17e0 {
    unsigned __int64 error;
    FixedString1425f17e0 message;
};

extern "C" __declspec(dllimport) int WSAStartup(unsigned short wVersionRequested, WsaData1425f17e0* lpWSAData);
extern "C" unsigned __int64 FUN_142643380(int errorCode);
extern "C" unsigned __int64 FUN_14259b740(const char* text);
extern "C" void FUN_14257a330(FixedString1425f17e0* string, const char* text, unsigned __int64 length);
extern "C" void FUN_142645d70(void* callback, BNetErrorResult1425f17e0* error);
extern "C" const char DAT_14304cce0[];

// Platform network handler constructor: starts WSA and reports a startup failure.
// src: PDB 1.10.155
bool* FUN_1425f17e0(bool* result, NetConfig1425f17e0* config, void* unused, void* onInternalError)
{
    *result = false;
    unsigned short version = config->wsaVersion;
    if (version != 0) {
        WsaData1425f17e0 wsaData;
        int status = WSAStartup(version, &wsaData);
        if (status != 0) {
            BNetErrorResult1425f17e0 error;
            error.error = FUN_142643380(status);
            error.message.length = 0;
            error.message.buffer[0] = 0;
            unsigned __int64 length = FUN_14259b740(DAT_14304cce0);
            FUN_14257a330(&error.message, DAT_14304cce0, length);
            FUN_142645d70(onInternalError, &error);
        } else {
            *result = true;
        }
    }
    return result;
}
}   // namespace f4m_1425f17e0

// @f4 0x1425f1980
namespace f4m_1425f1980 {
template <class T, size_t Capacity>
struct InlineStorage {
    T* begin;
    T* end;
    T* capacityEnd;
    size_t localSize;
    T local[Capacity];  // Inline elements when the heap range is empty.
};

struct SmallVecPair;
void FUN_1425f1a20(SmallVecPair*, const SmallVecPair&);

struct SmallVecPair {
    InlineStorage<uint64_t, 4> affinity;  // Inferred thread affinity masks.
    InlineStorage<int, 4> priority;       // Inferred thread priorities.
    SmallVecPair(const SmallVecPair& rhs) { FUN_1425f1a20(this, rhs); }
    ~SmallVecPair();
};

// The accessor at 0x1426454E0 indexes one of twenty servers from ConnectionInfo.cpp.
struct ServerConnectionInfo
{
    InlineStorage<wchar_t, 128> firstString;
    InlineStorage<wchar_t, 128> secondString;
    uint16_t uiUnknown240;  // meaning unknown
    bool uiUnknown242;      // meaning unknown
    uint32_t uiUnknown244;  // meaning unknown
    InlineStorage<char, 2048> thirdString;
};

// src: reasoned name from the constructor bound at 0x1425f0590
class Object_1425f0590
{
public:
    ServerConnectionInfo servers[20];  // One configuration per BNetServer.
    uint64_t uiUnknownD020;  // meaning unknown
    uint32_t uiUnknownD028;  // meaning unknown
    uint32_t uiUnknownD02C;  // meaning unknown
    uint64_t uiUnknownD030;  // meaning unknown
    uint64_t uiUnknownD038;  // meaning unknown
    uint64_t uiUnknownD040;  // meaning unknown
    size_t count;
};

class Holder_1425f1c60;
namespace bnet { class NetworkLoop; }
typedef void (*ThreadFunction)(bnet::NetworkLoop*);

struct ThreadRange {
    ThreadFunction function;
    Object_1425f0590* source;
    SmallVecPair options;
    size_t first;

    ThreadRange(ThreadFunction entry, Object_1425f0590* owner, const SmallVecPair& opts)
        : function(entry), source(owner), options(opts), first(0) {}
};

void FUN_1425f0630(Holder_1425f1c60*, size_t, const ThreadRange&);

class Holder_1425f1c60 {
public:
    Holder_1425f1c60(size_t count, const ThreadRange& range)
    {
        FUN_1425f0630(this, count, range);
    }
    ~Holder_1425f1c60();
};

namespace bnet {
class Network {
public:
    class ThreadContainer : public Holder_1425f1c60 {
    public:
        ThreadContainer(ThreadFunction, Object_1425f0590*, const SmallVecPair&);
    };
};
}

// src: reasoned name from the Network constructor and ThreadOptions, 0x1425f1980
bnet::Network::ThreadContainer::ThreadContainer(ThreadFunction function, Object_1425f0590* source,
                                                const SmallVecPair& options)
    : Holder_1425f1c60(source->count, ThreadRange(function, source, options))
{
}
}   // namespace f4m_1425f1980
