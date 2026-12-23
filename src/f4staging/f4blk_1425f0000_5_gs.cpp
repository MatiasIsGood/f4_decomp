// src/f4staging/f4blk_1425f0000_5_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <utility>
#include <vector>
#include <atomic>
#include <chrono>
#include <string.h>
#include <algorithm>

// @f4 0x1425f5090
namespace f4m_1425f5090 {
struct Object
{
    uint8_t pad0[0x1b088];
    void*       m1b088;
    uint8_t pad1b090[0x8c];
    unsigned char m1b11c;
};

extern Object* DAT_1466a3978;

// The text the request is made from. Its destructor has nothing to do.
struct RequestText
{
    virtual ~RequestText() {}

    uint8_t data[1096];
};

RequestText FUN_1425ee6e0(void*);

struct Request;
void FUN_142597100(Request*);

// Sent as soon as it is made.
struct Request
{
    Request(int kind, const RequestText& text);
    ~Request() { FUN_142597100(this); }

    uint8_t data[32];
};


void FUN_1425f5090()
{
    uint64_t tmp;
    if (DAT_1466a3978->m1b11c != 0 && DAT_1466a3978->m1b088 != 0)
    {
        Request(1, FUN_1425ee6e0(&tmp));
    }
}
}   // namespace f4m_1425f5090

// @f4 0x1425f5610
namespace f4m_1425f5610 {
extern void (*DAT_1465a34c0)(void* apBlock);   // the library's deallocator
extern void* (*DAT_1465a34b8)(size_t auiSize);   // the library's allocator

namespace bnet {

enum LoggerSeverity {
    kLoggerSeverity_Error = 4
};

class BdkMemoryLogT;

// The library's logger.
class Logger {
public:
    template <class T>
    static void Log(LoggerSeverity aeSeverity, const char* apCategory, ...);
};

}  // namespace bnet

extern void* DAT_1465a22c8;          // the log sink, when one is set
extern int DAT_1438b09d4;            // the most severe level that is logged
extern int DAT_1438b09d8;            // the logging threshold
extern const char DAT_1430383c0[];   // the library's log category

namespace bnet {
namespace _impl {

// The library's allocator: the deallocator above and its allocator counterpart.
template <class T>
class StdAllocator {
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;
    template <class U> struct rebind { typedef StdAllocator<U> other; };

    StdAllocator() {}
    template <class U> StdAllocator(const StdAllocator<U>&) {}

    pointer address(reference arValue) const { return &arValue; }
    pointer allocate(size_type auiCount) { return static_cast<pointer>(DAT_1465a34b8(auiCount * sizeof(T))); }
    void deallocate(pointer apBlock, size_type) { DAT_1465a34c0(apBlock); }
    size_type max_size() const { return size_t(-1) / sizeof(T); }
    template <class U, class A> void construct(U* apWhere, A&& arValue) { ::new (static_cast<void*>(apWhere)) U(std::forward<A>(arValue)); }
    template <class U> void destroy(U* apWhere) { if (apWhere)
            apWhere->~U(); }
};

template <class T, class U>
bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
template <class T, class U>
bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }

namespace _detail {

// Text kept in place only (no heap part).
template <class T, int N, int B1, int B2, class TAllocator>
class FixedString {
public:
    FixedString() : uiLength(0) { acBuffer[0] = 0; }
    FixedString(FixedString&& arOther) : uiLength(0) {
        acBuffer[0] = 0;
        Append(arOther.acBuffer, arOther.uiLength);
        arOther.Clear();
    }
    FixedString& operator=(const FixedString& arOther) {
        Clear();
        Append(arOther.acBuffer, arOther.uiLength);
        return *this;
    }
    void Clear() {
        uiLength = 0;
        acBuffer[0] = 0;
    }

private:
    void Append(const T* apText, unsigned __int64 auiLength);

    unsigned __int64 uiReserved;
    unsigned __int64 uiLength;
    T acBuffer[N];
};

// Appends text, keeping what does not fit out and the terminator in place.
template <class T, int N, int B1, int B2, class TAllocator>
void FixedString<T, N, B1, B2, TAllocator>::Append(const T* apText, unsigned __int64 auiLength)
{
    if (!apText) {
        if (auiLength && DAT_1465a22c8 && DAT_1438b09d4 <= kLoggerSeverity_Error && DAT_1438b09d8 >= 0)
            Logger::Log<BdkMemoryLogT>(kLoggerSeverity_Error, DAT_1430383c0, "Appending FixedString with nullptr");
        return;
    }
    if (!auiLength)
        return;
    const unsigned __int64 uiFree = N - 1 - uiLength;
    const unsigned __int64 uiCopy = std::min(uiFree, auiLength);
    memcpy(acBuffer + uiLength, apText, uiCopy);
    uiLength += uiCopy;
    acBuffer[uiLength] = 0;
}

}  // namespace _detail

// A critical section.
struct Mutex {
    void FUN_1425ddfd0();   // Lock
    void FUN_1425ddfe0();   // Unlock

    unsigned char acData[0x28];
};

// Holds a mutex for its lifetime.
class MutexLock {
public:
    explicit MutexLock(Mutex* apMutex) : pMutex(apMutex) {
        if (pMutex)
            pMutex->FUN_1425ddfd0();
    }
    ~MutexLock() {
        if (pMutex)
            pMutex->FUN_1425ddfe0();
    }

private:
    Mutex* pMutex;
};

}  // namespace _impl

// An error code with its message.
struct BNetErrorInfo {
    BNetErrorInfo(BNetErrorInfo&& arOther) : uiCode(arOther.uiCode), kMessage(std::move(arOther.kMessage)) {}
    BNetErrorInfo& operator=(const BNetErrorInfo& arOther) {
        uiCode = arOther.uiCode;
        kMessage = arOther.kMessage;
        return *this;
    }

    unsigned __int64 uiCode;
    _impl::_detail::FixedString<char, 256, 0, 0, _impl::StdAllocator<char> > kMessage;
};

}  // namespace bnet

// FixedVector<BNetErrorInfo, 1>: the heap vector, the count and one error in place.
struct ErrorQueue_1425f5610 {
    bnet::BNetErrorInfo* begin() { return !kHeap.empty() ? &*kHeap.begin() : reinterpret_cast<bnet::BNetErrorInfo*>(acStatic); }
    bool empty() const { return uiCount == 0; }
    bnet::BNetErrorInfo* FUN_1425f7a20(bnet::BNetErrorInfo* apWhere);   // erase

    std::vector<bnet::BNetErrorInfo, bnet::_impl::StdAllocator<bnet::BNetErrorInfo> > kHeap;
    unsigned __int64 uiCount;
    unsigned char acStatic[sizeof(bnet::BNetErrorInfo)];
};

// An error that may be set.
struct OptionalError_1425f5610 {
    OptionalError_1425f5610& operator=(const bnet::BNetErrorInfo& arError) {
        bHasValue = true;
        kValue = arError;
        return *this;
    }

    bool bHasValue;
    bnet::BNetErrorInfo kValue;
};

// The listener told about each error.
class ErrorListener_1425f5610 {
public:
    virtual void Reserved0();
    virtual void OnError();

    void SetError(const bnet::BNetErrorInfo& arError) { kError = arError; }

    unsigned __int64 uiReserved;
    OptionalError_1425f5610 kError;             // 0x10
    unsigned __int64 uiLastErrorCode;           // 0x130
};

// A queued job.
class Job_1425f5610 {
public:
    virtual void Reserved0();
    virtual void Run();
};

// A queued job with the function that disposes of it.
struct JobEntry_1425f5610 {
    JobEntry_1425f5610(JobEntry_1425f5610&& arOther) : pJob(arOther.pJob), pDeleter(arOther.pDeleter) {
        arOther.pJob = 0;
        arOther.pDeleter = 0;
    }
    ~JobEntry_1425f5610() {
        if (pDeleter)
            pDeleter(pJob);
        pJob = 0;
    }
    JobEntry_1425f5610& operator=(JobEntry_1425f5610&& arOther) {
        std::swap(pDeleter, arOther.pDeleter);
        std::swap(pJob, arOther.pJob);
        if (arOther.pDeleter)
            arOther.pDeleter(arOther.pJob);
        arOther.pJob = 0;
        return *this;
    }
    Job_1425f5610* operator->() const { return pJob; }

    Job_1425f5610* pJob;
    void (*pDeleter)(Job_1425f5610* apJob);
};

typedef std::vector<JobEntry_1425f5610, bnet::_impl::StdAllocator<JobEntry_1425f5610> > JobList_1425f5610;

// Where the jobs come from.
class JobQueue_1425f5610 {
public:
    virtual void Fill();
    virtual void Reserved1();
    virtual JobList_1425f5610& GetJobs();
    virtual void Reserved3();
    virtual bool IsEmpty();
};

struct TerminatedCallback_1425f5610;
void FUN_1425aff40(TerminatedCallback_1425f5610* apCallback);

// The network: errors, jobs and shutdown.
struct Network_1425f5610 {
    void FUN_1425f5610();
    void FUN_1425f5090();   // starts the log
    void FUN_1425f38a0();   // the regular update

    unsigned char acReserved0[0x18];
    ErrorQueue_1425f5610 kErrors;               // 0x18
    unsigned char acReserved150[0x230];
    bnet::_impl::Mutex kErrorMutex;             // 0x380
    unsigned char acReserved3a8[8];
    JobQueue_1425f5610 kJobs;                   // 0x3b0
    unsigned char acReserved3b8[0x1a1f8];
    ErrorListener_1425f5610* pListener;         // 0x1a5b0
    unsigned char acReserved1a5b8[8];
    TerminatedCallback_1425f5610* pTerminated;  // 0x1a5c0
    std::atomic<int> kTerminated;               // 0x1a5c8
    unsigned char acReserved1a5cc[0xf4];
    int iJobTimeLimit;                          // 0x1a6c0
    unsigned char acReserved1a6c4[0x10];
    std::atomic<int> kLogStarted;               // 0x1a6d4
};

// src: reasoned name 0x1425f5610: one pump of the network: hands out queued errors, runs jobs for a while, then updates.
void Network_1425f5610::FUN_1425f5610()
{
    {
        bnet::_impl::MutexLock kLock(&kErrorMutex);
        while (!kErrors.empty()) {
            bnet::BNetErrorInfo kError(std::move(*kErrors.begin()));
            kErrors.FUN_1425f7a20(kErrors.begin());
            if (pListener) {
                pListener->uiLastErrorCode = kError.uiCode;
                pListener->SetError(kError);
                pListener->OnError();
            }
        }
    }
    if (kLogStarted.exchange(1) == 0)
        FUN_1425f5090();
    if (!kJobs.IsEmpty()) {
        const std::chrono::system_clock::time_point kStart = std::chrono::system_clock::now();
        if (kJobs.GetJobs().empty())
            kJobs.Fill();
        JobList_1425f5610& kList = kJobs.GetJobs();
        while (!kList.empty()) {
            JobEntry_1425f5610 kJob(std::move(kList.front()));
            kList.erase(kList.begin());
            kJob->Run();
            if (std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::system_clock::now() - kStart).count() >= iJobTimeLimit)
                break;
        }
    }
    if (kTerminated.fetch_or(0))
        FUN_1425aff40(pTerminated);
    else
        FUN_1425f38a0();
}
}   // namespace f4m_1425f5610
