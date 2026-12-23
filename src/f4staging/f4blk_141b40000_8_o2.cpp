// src/f4staging/f4blk_141b40000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x141b48000
namespace f4m_141b48000 {
void* FUN_141b4c170();
void FUN_141b4af70(void* context, bool flag);

// src: reasoned; FUN_141b4af70 on the current context (FUN_141b4c170) with the flag. Name unknown.
void FUN_141b48000(bool flag)
{
    FUN_141b4af70(FUN_141b4c170(), flag);
}
}   // namespace f4m_141b48000

// @f4 0x141b48030
namespace f4m_141b48030 {
// src: reasoned; the current context keeps a flag byte at +0x275
struct Context_141b48030 {
    char unk000[0x275];
    unsigned char flag;  // 275
};

void* FUN_141b4c170();

// src: reasoned; the flag byte of the current context. Name unknown.
unsigned char FUN_141b48030()
{
    return static_cast<Context_141b48030*>(FUN_141b4c170())->flag;
}
}   // namespace f4m_141b48030

// @f4 0x141b48050
namespace f4m_141b48050 {
extern "C" __declspec(dllimport) int __stdcall SetEvent(void* event);

void* FUN_141b4c170();

struct Context_141b48050 {
    char unk000[0x118];
    void* event;        // 118
    char unk120[0x155];
    volatile bool waiting;  // 275
};

// src: Windows import (SetEvent); signals the current context event when it is waiting. Name unknown.
void FUN_141b48050()
{
    Context_141b48050* context = static_cast<Context_141b48050*>(FUN_141b4c170());
    if (context->waiting) {
        SetEvent(context->event);
    }
}
}   // namespace f4m_141b48050

// @f4 0x141b48090
namespace f4m_141b48090 {
class BSSystemFileStreamerManager;

BSSystemFileStreamerManager* FUN_141b4c170();
void FUN_141b4d330(BSSystemFileStreamerManager* streamer, bool block);

namespace BSSystemFileStreamer {

// Drops everything the file streamer has cached, waiting for it when asked to block.  src: modding community (CommonLibF4 + Address Library)
void UncacheAll(bool block)
{
    FUN_141b4d330(FUN_141b4c170(), block);
}

}
}   // namespace f4m_141b48090

// @f4 0x141b480c0
namespace f4m_141b480c0 {
extern "C" {
    void* FUN_141b4c170(void* param_rcx);
    void FUN_141b4c6b0(void* param_rcx, void* param_rdx, void* param_r8);
}

void FUN_141b480c0(void* param_rcx, void* param_rdx) {
    void* result_rax = FUN_141b4c170(param_rcx);
    void* arg_r8 = param_rdx;
    void* arg_rdx = param_rcx;
    void* arg_rcx = result_rax;

    FUN_141b4c6b0(arg_rcx, arg_rdx, arg_r8);
}
}   // namespace f4m_141b480c0

// @f4 0x141b48100
namespace f4m_141b48100 {
// src: symbol map (??0BSFixedString@@QEAA@PEBD@Z, ??1BSFixedString@@QEAA@XZ)
class BSFixedString
{
public:
    BSFixedString(const char* string) throw();
    ~BSFixedString() throw();

    const char* data;
};

struct Registry_141b48100;
Registry_141b48100* FUN_141b4c170() throw();
void FUN_141b4c6b0(Registry_141b48100* registry, const char* name, const BSFixedString& key) throw();

void FUN_141b48100(const char* name, const char* key)
{
    FUN_141b4c6b0(FUN_141b4c170(), name, BSFixedString(key));
}
}   // namespace f4m_141b48100

// @f4 0x141b48150
namespace f4m_141b48150 {
template <class T> class BSTSingletonImplicit { public: static T& QInstance(); };

class BSSystemFile;
class BSEventFlag;

namespace BSSystemFileStreamer
{
    struct ID { unsigned int uiID; };

    class Streamer
    {
    public:
        bool RequestAt(const BSSystemFile* apFile, const ID& arID, unsigned __int64 aSize, unsigned __int64 aOffset, unsigned int aPriority, BSEventFlag* apEventFlag);

        char pad[0x275];
        volatile bool bRunning;     // +0x275, cleared by the streamer thread on shutdown
    };

    bool RequestAt(const BSSystemFile* apFile, const ID& arID, unsigned __int64 aSize, unsigned __int64 aOffset, unsigned int aPriority, BSEventFlag* apEventFlag);
}

// src: PC_PDB_2019 0x141b48150
bool BSSystemFileStreamer::RequestAt(const BSSystemFile* apFile, const ID& arID, unsigned __int64 aSize, unsigned __int64 aOffset, unsigned int aPriority, BSEventFlag* apEventFlag)
{
    Streamer& streamer = BSTSingletonImplicit<Streamer>::QInstance();
    if (streamer.bRunning && streamer.RequestAt(apFile, arID, aSize, aOffset, aPriority, apEventFlag))
        return true;
    return false;
}
}   // namespace f4m_141b48150

// @f4 0x141b481e0
namespace f4m_141b481e0 {
class BSEventFlag
{
public:
    void* hEvent;
};

class BSSystemFile
{
public:
    enum ErrorCode
    {
        kErrorNone = 0,      // guess: success
        kErrorDisabled = 6   // guess: returned while the streamer is disabled
    };

    unsigned int uiFlags;
    void* hFile;
};


class BSFixedString;
class BSTDefaultScatterTable;

// Only the size (48 bytes) is known here.
template<class Key, class Value, class Table>
class BSTHashMap
{
public:
    unsigned __int64 uiUnknown00;
    unsigned __int64 uiUnknown08;
    unsigned __int64 uiUnknown10;
    unsigned __int64 uiUnknown18;
    unsigned __int64 uiUnknown20;
    unsigned __int64 uiUnknown28;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

// Only the size (8 bytes) is known here.
class BSReadWriteLock
{
public:
    unsigned int uiUnknown00;
    unsigned int uiUnknown04;
};

class BSCriticalSection
{
public:
    CRITICAL_SECTION Section;   // guess: wraps a Windows critical section (40 bytes)
};

template<class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

namespace BSSystemFileStreamer
{
    struct ID
    {
        unsigned int uiID;
    };

    struct Entry;
    struct ControlRequest;
    struct AsyncParams;

    class Streamer : public BSTSingletonImplicit<Streamer>
    {
    public:
        // Thread members: only their size (96 bytes) is known here.
        class ControlThread
        {
        public:
            void* pUnknown00;   // meaning unknown (likely a vtable)
            unsigned __int64 uiUnknown08;
            unsigned __int64 uiUnknown10;
            unsigned __int64 uiUnknown18;
            unsigned __int64 uiUnknown20;
            unsigned __int64 uiUnknown28;
            unsigned __int64 uiUnknown30;
            unsigned __int64 uiUnknown38;
            unsigned __int64 uiUnknown40;
            unsigned __int64 uiUnknown48;
            unsigned __int64 uiUnknown50;
            unsigned __int64 uiUnknown58;
        };

        class PhysicalReadThread
        {
        public:
            void* pUnknown00;   // meaning unknown (likely a vtable)
            unsigned __int64 uiUnknown08;
            unsigned __int64 uiUnknown10;
            unsigned __int64 uiUnknown18;
            unsigned __int64 uiUnknown20;
            unsigned __int64 uiUnknown28;
            unsigned __int64 uiUnknown30;
            unsigned __int64 uiUnknown38;
            unsigned __int64 uiUnknown40;
            unsigned __int64 uiUnknown48;
            unsigned __int64 uiUnknown50;
            unsigned __int64 uiUnknown58;
        };

        bool Request(const BSSystemFile* apFile, const ID& arID, void* apBuffer, unsigned __int64 aSize,
            unsigned __int64 aOffset, unsigned int aPriority, volatile unsigned int* apSignal,
            unsigned int& arSignalCount, unsigned __int64* apRead, bool abCache, BSEventFlag* apEventFlag);
        void WaitOnSignalCount(const volatile unsigned int* apSignal, unsigned int aCount, bool abCache,
            BSEventFlag* apEventFlag);
        bool ReadAt(const BSSystemFile* apFile, const ID& arID, void* apBuffer, unsigned __int64 aSize,
            unsigned __int64 aOffset, AsyncParams& arParams);

        virtual ~Streamer();   // guess: the only virtual is not used here

        BSTHashMap<BSFixedString, unsigned int, BSTDefaultScatterTable> RegisteredPaths;
        BSTArray<unsigned __int64, BSTArrayHeapAllocator> FileVersionA;
        BSReadWriteLock FileVersionProtect;
        ControlThread Control;
        PhysicalReadThread PhysicalRead;
        BSEventFlag ControlHasWork;
        BSEventFlag PhysicalHasWork;
        BSEventFlag ControlEndPhase;
        BSCriticalSection RegisterProtect;
        BSCriticalSection EnableProtect;
        BSCriticalSection SignalWaitLock;
        unsigned __int64 ServicedFromCache;
        unsigned __int64 Misses;
        unsigned __int64 PinHits;            // BSTAtomicValue<unsigned __int64>
        unsigned __int64 PinMisses;          // BSTAtomicValue<unsigned __int64>
        volatile unsigned __int64 uiUncacheRequestID;
        volatile unsigned __int64 uiUncachedHandledID;
        void* pControlRequestQueue;          // lockless queue, not used here
        void* pPhysicalRequestQueue;         // lockless queue, not used here
        void* pCompletedPhysicalQueue;       // lockless queue, not used here
        Entry* Entries;
        Entry** CacheTable;
        Entry* pAlloc;
        Entry* pAllocEnd;
        Entry* pTombstone;
        Entry** ppTombstoneSlot;
        Entry* pOldestEntry;
        Entry* pOldestHot;
        void* pPageMemAddr;
        char* pPageMemAlloc;
        char* pPageMemEnd;
        ControlRequest* pActiveControl;
        ControlRequest* pPrioTree;
        ControlRequest* pLowestPrio;
        ControlRequest* pFileTree;
        unsigned int uiCurrentID;
        unsigned int ThreadEventTls;
        unsigned int HotEntryCount;
        volatile bool bRun;
        volatile bool bEnabled;
        volatile bool bSignaledForWait;
    };

    // Field names are guesses; the layout matches AsyncParams::Reset and AsyncParams::Wait.
    struct AsyncParams
    {
        BSEventFlag* pEventFlag;
        unsigned __int64 uiRead;
        volatile unsigned int uiSignal;
        unsigned int uiPriority;
        unsigned int uiSignalCount;
        bool bCache;

        AsyncParams(BSEventFlag* apEventFlag, unsigned int aPriority, bool abCache)
            : pEventFlag(apEventFlag), uiRead(0), uiSignal(0), uiPriority(aPriority), uiSignalCount(0), bCache(abCache)
        {
        }

        void Wait() const volatile
        {
            Streamer::QInstance().WaitOnSignalCount(&uiSignal, uiSignalCount, bCache, pEventFlag);
        }
    };

    inline bool Streamer::ReadAt(const BSSystemFile* apFile, const ID& arID, void* apBuffer, unsigned __int64 aSize,
        unsigned __int64 aOffset, AsyncParams& arParams)
    {
        bool bResult = Request(apFile, arID, apBuffer, aSize, aOffset, arParams.uiPriority, &arParams.uiSignal,
            arParams.uiSignalCount, &arParams.uiRead, arParams.bCache, arParams.pEventFlag);
        if (bResult)
        {
            WaitOnSignalCount(&arParams.uiSignal, arParams.uiSignalCount, arParams.bCache, arParams.pEventFlag);
        }
        return bResult;
    }

    BSSystemFile::ErrorCode ReadAt(const BSSystemFile* apFile, const ID& arID, void* apBuffer, unsigned __int64 aSize,
        unsigned __int64 aOffset, unsigned __int64& arRead, unsigned int aPriority, bool abCache,
        BSEventFlag* apEventFlag);
}

// src: PC_PDB_2019 0x141b481e0
BSSystemFile::ErrorCode BSSystemFileStreamer::ReadAt(const BSSystemFile* apFile, const ID& arID, void* apBuffer,
    unsigned __int64 aSize, unsigned __int64 aOffset, unsigned __int64& arRead, unsigned int aPriority, bool abCache,
    BSEventFlag* apEventFlag)
{
    Streamer& streamer = Streamer::QInstance();
    AsyncParams params(apEventFlag ? apEventFlag : (BSEventFlag*)TlsGetValue(streamer.ThreadEventTls), aPriority,
        abCache);
    BSSystemFile::ErrorCode result = BSSystemFile::kErrorDisabled;
    if (streamer.bEnabled && streamer.ReadAt(apFile, arID, apBuffer, aSize, aOffset, params))
    {
        result = BSSystemFile::kErrorNone;
    }
    arRead = params.uiRead;
    params.Wait();
    return result;
}
}   // namespace f4m_141b481e0

// @f4 0x141b48350
namespace f4m_141b48350 {
// src: PC_PDB_2019 0x141b48350

extern "C" void* FUN_141b4c170();
extern "C" bool FUN_141b4c540(void* streamer, const void* file, const uint64_t& id, void* buffer, uint64_t size, uint64_t a5, uint64_t a6);

struct Streamer { uint8_t pad[0x275]; volatile uint8_t flag; };

int32_t ReadAtAsync(const void* file, const uint64_t& id, void* buffer, uint64_t size, uint64_t a5, uint64_t a6) {
    Streamer* s = (Streamer*)FUN_141b4c170();
    int32_t result = 6;
    if (s->flag) {
        if (FUN_141b4c540(s, file, id, buffer, size, a5, a6)) result = 0;
    }
    return result;
}
}   // namespace f4m_141b48350

// @f4 0x141b483f0
namespace f4m_141b483f0 {
// src: PC_PDB_2019 (layout)
class BSSystemFile
{
public:
    enum ErrorCode
    {
        BSSF_ERROR_NONE = 0,
        BSSF_ERROR_GENERIC = 6
    };

    uint32_t uiFlags;
    void* hFile;
};

// src: PC_PDB_2019 (layout)
class BSEventFlag
{
public:
    void* hEvent;
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

namespace BSSystemFileStreamer
{
    // src: PC_PDB_2019 (layout)
    struct ID
    {
        uint32_t uiID;
    };

    class Streamer
    {
    public:
        bool ReadAtAsync(const BSSystemFile* apFile, const ID& arID, void* apBuffer, uint64_t aSize, uint64_t aOffset,
                         uint32_t aPriority, volatile uint32_t* apSignal, uint32_t& arSignalCount, uint64_t* apRead,
                         bool abCache, BSEventFlag* apEventFlag);

        char pad00[0x275];
        volatile bool bEnabled;   // 0x275
    };

    // src: PC_PDB_2019 0x141b483f0
    BSSystemFile::ErrorCode ReadAtAsync(const BSSystemFile* apFile, const ID& arID, void* apBuffer, uint64_t aSize,
                                        uint64_t aOffset, uint32_t aPriority, volatile uint32_t* apSignal,
                                        uint32_t& arSignalCount, BSEventFlag* apEventFlag, bool abCache,
                                        uint64_t* apRead)
    {
        Streamer& streamer = BSTSingletonImplicit<Streamer>::QInstance();
        BSSystemFile::ErrorCode result = BSSystemFile::BSSF_ERROR_GENERIC;
        if (streamer.bEnabled)
        {
            if (streamer.ReadAtAsync(apFile, arID, apBuffer, aSize, aOffset, aPriority, apSignal, arSignalCount, apRead,
                                     abCache, apEventFlag))
                result = BSSystemFile::BSSF_ERROR_NONE;
        }
        return result;
    }
}
}   // namespace f4m_141b483f0

// @f4 0x141b484d0
namespace f4m_141b484d0 {
extern "C" void* FUN_141b4c170();
extern "C" void FUN_141b4eb70(void* self, void* a, uint32_t b, uint8_t c, void* d);

extern "C" void FUN_141b484d0(void* a, uint32_t b, uint8_t c, void* d)
{
    void* p = FUN_141b4c170();
    FUN_141b4eb70(p, a, b, c, d);
}
}   // namespace f4m_141b484d0

// @f4 0x141b48530
namespace f4m_141b48530 {
// src: PC_PDB_2019 0x141b48530

template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

namespace BSSystemFileStreamer {

// The engine's critical section, locked through BSAutoLock.
struct BSCriticalSection {
    CRITICAL_SECTION cs;

    void Lock() { ::EnterCriticalSection(&cs); }
    void Unlock() { ::LeaveCriticalSection(&cs); }
};

class Streamer {
public:
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    HANDLE wakeEvent;       // 0x118
    uint64_t unk120;
    HANDLE inactiveEvent;   // 0x128
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    BSCriticalSection lock; // 0x180
};

void WaitInactive(unsigned int aWaitTimeMS)
{
    Streamer& streamer = BSTSingletonImplicit<Streamer>::QInstance();
    BSAutoLock<BSCriticalSection> lock(streamer.lock);
    ::SetEvent(streamer.wakeEvent);
    ::WaitForSingleObjectEx(streamer.inactiveEvent, aWaitTimeMS, FALSE);
}

}
}   // namespace f4m_141b48530

// @f4 0x141b485a0
namespace f4m_141b485a0 {
uint64_t FUN_141b4c170();

uint64_t FUN_141b485a0(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t callResult1 = FUN_141b4c170();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(callResult1 + 0x1a8);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(callResult1 + 0x1b0);
    *reinterpret_cast<uint64_t*>(arg1) = (value2 - value3);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(callResult1 + 0x1b0);
    *reinterpret_cast<uint64_t*>(arg2) = value5;
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(callResult1 + 0x1b8);
    *reinterpret_cast<uint64_t*>(arg3) = value7;
    const uint64_t value9 = *reinterpret_cast<const uint64_t*>(callResult1 + 0x1c0);
    *reinterpret_cast<uint64_t*>(arg4) = value9;
    return value9;
}
}   // namespace f4m_141b485a0

// @f4 0x141b48620
namespace f4m_141b48620 {
struct BSReadWriteLock_141b48620
{
    void FUN_141b10930() throw();     // LockForWrite
    void FUN_141b10bf0() throw();     // UnlockWrite

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoWriteLock_141b48620
{
    explicit BSAutoWriteLock_141b48620(BSReadWriteLock_141b48620* lock) throw() : lock(lock) { lock->FUN_141b10930(); }
    ~BSAutoWriteLock_141b48620() throw()
    {
        if (lock)
            lock->FUN_141b10bf0();
    }

    BSReadWriteLock_141b48620* lock;
};

struct Stats_141b48620
{
    char pad00[0x38];
    volatile int64_t* counters;             // 0x38
    char pad40[0x10];
    BSReadWriteLock_141b48620 lock;         // 0x50
};

struct Counter_141b48620
{
    uint32_t index;

    void FUN_141b48620();
};

Stats_141b48620* FUN_141b4c170();

void Counter_141b48620::FUN_141b48620()
{
    Stats_141b48620* stats = FUN_141b4c170();
    if (index != 0xffffffff)
    {
        BSAutoWriteLock_141b48620 guard(&stats->lock);
        _InterlockedIncrement64(&stats->counters[index]);
    }
}
}   // namespace f4m_141b48620

// @f4 0x141b48680
namespace f4m_141b48680 {
extern "C" void* FUN_141b4c170(void* self);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t index);
extern "C" __declspec(dllimport) int __stdcall TlsSetValue(uint32_t index, void* value);
extern "C" void* DAT_142c175d0;
extern "C" void* DAT_142c174f8;

struct Cls_141b48680 {
    uint8_t unk00[0x26c];
    uint32_t tlsIndex;
};

extern "C" void* FUN_141b48680(Cls_141b48680* self)
{
    Cls_141b48680* obj = static_cast<Cls_141b48680*>(FUN_141b4c170(self));
    void* old = TlsGetValue(obj->tlsIndex);
    TlsSetValue(obj->tlsIndex, self);
    return old;
}
}   // namespace f4m_141b48680

// @f4 0x141b486e0
namespace f4m_141b486e0 {
struct ThreadState;

struct ThreadStateManager
{
    unsigned long TlsIndex() const
    {
        const size_t tlsIndexOffset = 0x26c;
        const char* storage = reinterpret_cast<const char*>(this);
        return *reinterpret_cast<const unsigned long*>(storage + tlsIndexOffset);
    }
};

ThreadStateManager* FUN_141b4c170();
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

ThreadState* FUN_141b486e0()
{
    return static_cast<ThreadState*>(TlsGetValue(FUN_141b4c170()->TlsIndex()));
}
}   // namespace f4m_141b486e0

// @f4 0x141b48700
namespace f4m_141b48700 {
void FUN_141b4c170();

void FUN_141b48700(void)
{
    FUN_141b4c170();
    return;
}
}   // namespace f4m_141b48700

// @f4 0x141b48710
namespace f4m_141b48710 {
// Does nothing (an empty override or callback).
void FUN_141b48710()
{
}
}   // namespace f4m_141b48710

// @f4 0x141b48720
namespace f4m_141b48720 {
class BSEventFlag;

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

namespace BSSystemFileStreamer
{
class Streamer
{
public:
    void WaitOnSignalCount(const volatile uint32_t* apSignal, uint32_t auiCount, bool abCache, BSEventFlag* apEventFlag);
};

struct AsyncParams
{
    BSEventFlag* pEventFlag;                // 0x00
    uint64_t uiRead;                        // 0x08
    volatile uint32_t uiSignal;             // 0x10
    uint32_t uiPriority;                    // 0x14
    uint32_t uiSignalsToWait;               // 0x18
    bool bCache;                            // 0x1c

    void Wait() const volatile;
};

// src: PC_PDB_2019 0x141b48720
void AsyncParams::Wait() const volatile
{
    BSTSingletonImplicit<Streamer>::QInstance().WaitOnSignalCount(&uiSignal, uiSignalsToWait, bCache, pEventFlag);
}
}
}   // namespace f4m_141b48720

// @f4 0x141b48760
namespace f4m_141b48760 {
class BSEventFlag;

namespace BSSystemFileStreamer
{
    class Streamer
    {
    public:
        void WaitOnSignalCount(const volatile unsigned int* apSignal, unsigned int auiCount, bool abCache, BSEventFlag* apEvent);
    };

    struct AsyncParams
    {
        BSEventFlag* pEventFlag;
        unsigned long long uiRead;
        volatile unsigned int uiSignal;
        unsigned int uiPriority;
        unsigned int uiSignalsToWait;
        bool bCache;
        void FUN_141b48760() const volatile;
    };
}

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

void BSSystemFileStreamer::AsyncParams::FUN_141b48760() const volatile
{
    BSTSingletonImplicit<Streamer>::QInstance().WaitOnSignalCount(&uiSignal, uiSignalsToWait, bCache, pEventFlag);
}
}   // namespace f4m_141b48760

// @f4 0x141b487a0
namespace f4m_141b487a0 {
extern "C" __declspec(dllimport) int __stdcall ResetEvent(void* handle);
extern "C" void* DAT_142c17138;

struct Cls_141b487a0 {
    void* unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint8_t unk1c;
};

extern "C" Cls_141b487a0* FUN_141b487a0(Cls_141b487a0* self, uint32_t a2, uint8_t a3)
{
    void* p = self->unk00;
    if (p != nullptr) {
        ResetEvent(*reinterpret_cast<void**>(p));
    }
    self->unk14 = a2;
    self->unk08 = 0;
    self->unk18 = 0;
    self->unk10 = 0;
    self->unk1c = a3;
    return self;
}
}   // namespace f4m_141b487a0

// @f4 0x141b48800
namespace f4m_141b48800 {
// Does nothing (an empty override or callback).
void FUN_141b48800()
{
}
}   // namespace f4m_141b48800

// @f4 0x141b48810
namespace f4m_141b48810 {
void FUN_141b4d3c0(void* streamer);

struct Thread_141b48810 {
    char unk00[0x50];
    void* streamer;  // 50
    volatile bool running;  // 58
};

// src: reasoned; runs FUN_141b4d3c0 on the streamer with the running flag set; returns 0 (a thread body). Name unknown.
unsigned int FUN_141b48810(Thread_141b48810* thread)
{
    if (thread->streamer) {
        thread->running = true;
        FUN_141b4d3c0(thread->streamer);
        thread->running = false;
    }
    return 0;
}
}   // namespace f4m_141b48810

// @f4 0x141b48840
namespace f4m_141b48840 {
void FUN_141b4dc30(void* streamer);

struct Thread_141b48840 {
    char unk00[0x50];
    void* streamer;  // 50
    volatile bool running;  // 58
};

// src: reasoned; runs FUN_141b4dc30 on the streamer with the running flag set; returns 0 (a thread body). Name unknown.
unsigned int FUN_141b48840(Thread_141b48840* thread)
{
    if (thread->streamer) {
        thread->running = true;
        FUN_141b4dc30(thread->streamer);
        thread->running = false;
    }
    return 0;
}
}   // namespace f4m_141b48840

// @f4 0x141b48900
namespace f4m_141b48900 {
struct DrainTask;
void FUN_141b48900(DrainTask* self);

struct BSSystemFileStreamer {
    struct Entry {
        Entry* next;
        Entry* prev;
        uint64_t unk10;
        void* unk18;
        uint64_t unk20[4];
        Entry* link;
        uint32_t unk48;
        int32_t state;
        uint64_t unk50;
        int32_t queued;
    };

    struct RequestQueue {
        Entry* slots[0x2000];
        volatile uint32_t readIndex;
        uint8_t pad[0x7c];
        volatile uint32_t writeIndex;
    };

    struct Streamer {
        uint8_t unk[0x1e8];
        RequestQueue* queue;
        uint8_t unk1f0[0x38];
        Entry* head;
        uint8_t unk230[0x40];
        int32_t waiting;
    private:
        friend void FUN_141b48900(DrainTask* self);
        bool UpdateEntryFileVersion(Entry* entry);
        unsigned int ServiceRequestsFromCache(Entry* entry);
    };
};

struct DrainTask {
    BSSystemFileStreamer::Streamer* streamer;
    int* pending;
    uint64_t unk10;
    BSSystemFileStreamer::Entry*** out;
};

static BSSystemFileStreamer::Entry* PopRequest(BSSystemFileStreamer::RequestQueue* q)
{
    uint32_t writeIndex = q->writeIndex;
    if (q->readIndex == writeIndex) {
        return 0;
    }
    BSSystemFileStreamer::Entry* e = q->slots[q->readIndex];
    q->readIndex = (q->readIndex + 1) & 0x1FFF;
    _mm_mfence();
    return e;
}

// src: PC_PDB_2019 0x141b48900
void FUN_141b48900(DrainTask* self)
{
    BSSystemFileStreamer::Entry* entry = PopRequest(self->streamer->queue);
    while (entry) {
        --*self->pending;
        if (self->streamer->UpdateEntryFileVersion(entry)) {
            **self->out = entry;
            *self->out = &entry->link;
            entry->link = 0;
            entry->state = 1;
        } else {
            BSSystemFileStreamer::Streamer* s = self->streamer;
            BSSystemFileStreamer::Entry* head = s->head;
            s->waiting++;
            if (head) {
                entry->prev = head;
                entry->next = s->head->next;
                s->head->next->prev = entry;
                s->head->next = entry;
                if (!entry->unk18) {
                    s->head = entry;
                }
            } else {
                entry->prev = entry;
                entry->next = entry;
                s->head = entry;
            }
            entry->queued = 1;
            self->streamer->ServiceRequestsFromCache(entry);
        }
        entry = PopRequest(self->streamer->queue);
    }
}
}   // namespace f4m_141b48900

// @f4 0x141b48a80
namespace f4m_141b48a80 {
// Node in the linked hierarchy walked by this routine. Field offsets are taken
// from the accesses performed here; the untouched bytes are named stand-ins.
struct FunNode {
    int unk00, unk04, unk08, unk0C;
    int unk10, unk14, unk18, unk1C;
    FunNode* parent;        // 0x20
    FunNode* firstChild;    // 0x28
    int unk30, unk34;
    FunNode* nextTagged;    // 0x38, low bit is a tag
};

// Returns the deepest child below this node's first child, or, when there is
// no first child, the node in the tagged sibling chain whose back-pointer
// matches the node ahead of it.
FunNode* FUN_141b48a80(FunNode* a) {
    FunNode* result = 0;
    if (a) {
        if (a->firstChild) {
            FunNode* p = a->firstChild;
            FunNode* n = p->parent;
            if (n) {
                FunNode* prev;
                do {
                    prev = n;
                    n = n->parent;
                } while (n);
                return prev;
            }
            return p;
        }

        FunNode* n = reinterpret_cast<FunNode*>(reinterpret_cast<uintptr_t>(a->nextTagged) & ~static_cast<uintptr_t>(1));
        if (n) {
            FunNode* cur = a;
            do {
                if (result) break;
                if (n->parent == cur) {
                    result = n;
                } else {
                    cur = n;
                    n = reinterpret_cast<FunNode*>(reinterpret_cast<uintptr_t>(n->nextTagged) & ~static_cast<uintptr_t>(1));
                }
            } while (n);
        }
    }
    return result;
}
}   // namespace f4m_141b48a80

// @f4 0x141b48af0
namespace f4m_141b48af0 {
// Tree node layout as used by this function: left child, right child, an unused slot, and the parent
// pointer with the color flag packed into its low bit.
struct BSTreeNode {
    BSTreeNode* left;
    BSTreeNode* right;
    uintptr_t reserved10;
    uintptr_t parentAndColor;
};

BSTreeNode* FUN_141b48af0(BSTreeNode* node) {
    BSTreeNode* found = nullptr;
    if (node) {
        BSTreeNode* sub = node->right;
        if (sub) {
            BSTreeNode* cur = sub->left;
            if (cur) {
                BSTreeNode* prev;
                do {
                    prev = cur;
                    cur = cur->left;
                } while (cur);
                return prev;
            }
            return sub;
        }
        BSTreeNode* child = node;
        BSTreeNode* parent = reinterpret_cast<BSTreeNode*>(node->parentAndColor & ~static_cast<uintptr_t>(1));
        while (parent && !found) {
            if (parent->left == child) {
                found = parent;
            } else {
                child = parent;
                parent = reinterpret_cast<BSTreeNode*>(parent->parentAndColor & ~static_cast<uintptr_t>(1));
            }
        }
    }
    return found;
}
}   // namespace f4m_141b48af0

// @f4 0x141b48b60
namespace f4m_141b48b60 {
struct Slot {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Slot* data;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b41e60(Slot* slot);
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Runs a callback over each occupied slot, optionally frees the storage, then syncs the counters.
void FUN_141b48b60(Container* container, void (*callback)(Slot*, void**), bool release)
{
    Slot* slot = container->data;
    if (slot) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (slot->field_10) {
                    callback(slot, &slot->field_08);
                    slot->field_10 = 0;
                    FUN_141b41e60(slot);
                }
                ++slot;
            } while (remaining != 0);
        }
        if (release) {
            void* memory = container->data;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
            container->count = 0;
            container->data = 0;
        }
    } else {
        container->count = 0;
    }
    container->field_08 = container->count;
    container->field_0c = container->count;
}
}   // namespace f4m_141b48b60

// @f4 0x141b48c20
namespace f4m_141b48c20 {
struct TaggedRBNode_141b48c20 {
    TaggedRBNode_141b48c20** rootPtr;
    uint64_t entryField0;
    uint64_t entryField1;
    uint64_t entryField2;
    TaggedRBNode_141b48c20* left;
    TaggedRBNode_141b48c20* right;
    uint64_t entryField3;
    uintptr_t parentAndColor;

    TaggedRBNode_141b48c20* GetParent() const {
        return reinterpret_cast<TaggedRBNode_141b48c20*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
    void SetParent(TaggedRBNode_141b48c20* p) {
        parentAndColor &= static_cast<uintptr_t>(1);
        parentAndColor |= reinterpret_cast<uintptr_t>(p);
    }
    bool IsBlack() const {
        return (parentAndColor & 1) != 0;
    }
    bool IsRed() const {
        return (~parentAndColor & 1) != 0;
    }
    void SetBlack(bool b) {
        if (b) {
            parentAndColor |= 1;
        } else {
            parentAndColor &= ~static_cast<uintptr_t>(1);
        }
    }
    void SetBlackMasked(bool b) {
        uintptr_t v = parentAndColor;
        if (b) {
            v |= 1;
        } else {
            v &= ~static_cast<uintptr_t>(1);
        }
        parentAndColor = v;
    }
};

extern void FUN_141b497d0(TaggedRBNode_141b48c20*& root, TaggedRBNode_141b48c20* node);
extern void FUN_141b49700(TaggedRBNode_141b48c20*& root, TaggedRBNode_141b48c20* node);

static inline void RotateInline(TaggedRBNode_141b48c20*& root, TaggedRBNode_141b48c20* node) {
    TaggedRBNode_141b48c20* y = node->right;
    TaggedRBNode_141b48c20* p = node->GetParent();
    TaggedRBNode_141b48c20* yl = y->left;
    y->left = node;
    node->SetParent(y);
    node->right = yl;
    if (yl != 0) {
        yl->SetParent(node);
    }
    if (p == 0) {
        root = y;
    } else if (p->left == node) {
        p->left = y;
    } else {
        p->right = y;
    }
    y->SetParent(p);
}

// src: reasoned name (intrusive red-black tree delete fixup, left case)
bool FixupTaggedRBDeleteLeft_141b48c20(TaggedRBNode_141b48c20*& root, TaggedRBNode_141b48c20*& x, TaggedRBNode_141b48c20*& xParent) {
    TaggedRBNode_141b48c20* w = xParent->right;
    if (w->IsRed()) {
        w->parentAndColor |= 1;
        xParent->parentAndColor &= ~static_cast<uintptr_t>(1);
        RotateInline(root, xParent);
        w = xParent->right;
    }
    TaggedRBNode_141b48c20* wl = w->left;
    TaggedRBNode_141b48c20* wr = w->right;
    bool done = false;
    if ((wl == 0 || wl->IsBlack()) && (wr == 0 || wr->IsBlack())) {
        w->parentAndColor &= ~static_cast<uintptr_t>(1);
        x = xParent;
        xParent = xParent->GetParent();
    } else {
        if (wr == 0 || wr->IsBlack()) {
            wl->parentAndColor |= 1;
            w->parentAndColor &= ~static_cast<uintptr_t>(1);
            FUN_141b497d0(root, w);
            w = xParent->right;
        }
        w->SetBlackMasked(xParent->IsBlack());
        xParent->parentAndColor |= 1;
        if (w->right != 0) {
            w->right->parentAndColor |= 1;
        }
        FUN_141b49700(root, xParent);
        done = true;
    }
    return done;
}
}   // namespace f4m_141b48c20

// @f4 0x141b48d60
namespace f4m_141b48d60 {
struct TaggedRBNode_141b48d60 {
    TaggedRBNode_141b48d60* left;
    TaggedRBNode_141b48d60* right;
    uint64_t entryField2;
    uintptr_t parentAndColor;

    TaggedRBNode_141b48d60* GetParent() const {
        return reinterpret_cast<TaggedRBNode_141b48d60*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
    void SetParent(TaggedRBNode_141b48d60* p) {
        parentAndColor &= static_cast<uintptr_t>(1);
        parentAndColor |= reinterpret_cast<uintptr_t>(p);
    }
    bool IsBlack() const {
        return (parentAndColor & 1) != 0;
    }
    bool IsRed() const {
        return (~parentAndColor & 1) != 0;
    }
    void SetBlackMasked(bool b) {
        uintptr_t v = parentAndColor;
        if (b) {
            v |= 1;
        } else {
            v &= ~static_cast<uintptr_t>(1);
        }
        parentAndColor = v;
    }
};

extern void FUN_141b49840(TaggedRBNode_141b48d60*& root, TaggedRBNode_141b48d60* node);

static inline void RotateInline(TaggedRBNode_141b48d60*& root, TaggedRBNode_141b48d60* node) {
    TaggedRBNode_141b48d60* y = node->right;
    TaggedRBNode_141b48d60* p = node->GetParent();
    TaggedRBNode_141b48d60* yl = y->left;
    y->left = node;
    node->SetParent(y);
    node->right = yl;
    if (yl != 0) {
        yl->SetParent(node);
    }
    if (p == 0) {
        root = y;
    } else if (p->left == node) {
        p->left = y;
    } else {
        p->right = y;
    }
    y->SetParent(p);
}

// src: reasoned name (intrusive red-black tree delete fixup, left case)
bool FixupTaggedRBDeleteLeft_141b48d60(TaggedRBNode_141b48d60*& root, TaggedRBNode_141b48d60*& x, TaggedRBNode_141b48d60*& xParent) {
    TaggedRBNode_141b48d60* w = xParent->right;
    if (w->IsRed()) {
        w->parentAndColor |= 1;
        xParent->parentAndColor &= ~static_cast<uintptr_t>(1);
        RotateInline(root, xParent);
        w = xParent->right;
    }
    TaggedRBNode_141b48d60* wl = w->left;
    TaggedRBNode_141b48d60* wr = w->right;
    bool done = false;
    if ((wl == 0 || wl->IsBlack()) && (wr == 0 || wr->IsBlack())) {
        w->parentAndColor &= ~static_cast<uintptr_t>(1);
        x = xParent;
        xParent = xParent->GetParent();
    } else {
        if (wr == 0 || wr->IsBlack()) {
            wl->parentAndColor |= 1;
            w->parentAndColor &= ~static_cast<uintptr_t>(1);
            FUN_141b49840(root, w);
            w = xParent->right;
        }
        w->SetBlackMasked(xParent->IsBlack());
        xParent->parentAndColor |= 1;
        if (w->right != 0) {
            w->right->parentAndColor |= 1;
        }
        RotateInline(root, xParent);
        done = true;
    }
    return done;
}
}   // namespace f4m_141b48d60

// @f4 0x141b48f10
namespace f4m_141b48f10 {
struct TaggedRBNode_141b48f10 {
    TaggedRBNode_141b48f10** rootPtr;
    uint64_t entryField0;
    uint64_t entryField1;
    uint64_t entryField2;
    TaggedRBNode_141b48f10* left;
    TaggedRBNode_141b48f10* right;
    uint64_t entryField3;
    uintptr_t parentAndColor;

    TaggedRBNode_141b48f10* GetParent() const {
        return reinterpret_cast<TaggedRBNode_141b48f10*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
    void SetParent(TaggedRBNode_141b48f10* p) {
        parentAndColor &= static_cast<uintptr_t>(1);
        parentAndColor |= reinterpret_cast<uintptr_t>(p);
    }
    bool IsBlack() const {
        return (parentAndColor & 1) != 0;
    }
    bool IsRed() const {
        return (~parentAndColor & 1) != 0;
    }
    void SetBlack(bool b) {
        if (b) {
            parentAndColor |= 1;
        } else {
            parentAndColor &= ~static_cast<uintptr_t>(1);
        }
    }
    void SetBlackMasked(bool b) {
        uintptr_t v = parentAndColor;
        if (b) {
            v |= 1;
        } else {
            v &= ~static_cast<uintptr_t>(1);
        }
        parentAndColor = v;
    }
};

extern void FUN_141b49700(TaggedRBNode_141b48f10*& root, TaggedRBNode_141b48f10* node);
extern void FUN_141b497d0(TaggedRBNode_141b48f10*& root, TaggedRBNode_141b48f10* node);

static inline void RotateInline(TaggedRBNode_141b48f10*& root, TaggedRBNode_141b48f10* node) {
    TaggedRBNode_141b48f10* y = node->left;
    TaggedRBNode_141b48f10* p = node->GetParent();
    TaggedRBNode_141b48f10* yl = y->right;
    y->right = node;
    node->SetParent(y);
    node->left = yl;
    if (yl != 0) {
        yl->SetParent(node);
    }
    if (p == 0) {
        root = y;
    } else if (p->right == node) {
        p->right = y;
    } else {
        p->left = y;
    }
    y->SetParent(p);
}

// src: reasoned name (intrusive red-black tree delete fixup, right case)
bool FixupTaggedRBDeleteRight_141b48f10(TaggedRBNode_141b48f10*& root, TaggedRBNode_141b48f10*& x, TaggedRBNode_141b48f10*& xParent) {
    TaggedRBNode_141b48f10* w = xParent->left;
    if (w->IsRed()) {
        w->parentAndColor |= 1;
        xParent->parentAndColor &= ~static_cast<uintptr_t>(1);
        RotateInline(root, xParent);
        w = xParent->left;
    }
    TaggedRBNode_141b48f10* wl = w->right;
    TaggedRBNode_141b48f10* wr = w->left;
    bool done = false;
    if ((wl == 0 || wl->IsBlack()) && (wr == 0 || wr->IsBlack())) {
        w->parentAndColor &= ~static_cast<uintptr_t>(1);
        x = xParent;
        xParent = xParent->GetParent();
    } else {
        if (wr == 0 || wr->IsBlack()) {
            wl->parentAndColor |= 1;
            w->parentAndColor &= ~static_cast<uintptr_t>(1);
            FUN_141b49700(root, w);
            w = xParent->left;
        }
        w->SetBlackMasked(xParent->IsBlack());
        xParent->parentAndColor |= 1;
        if (w->left != 0) {
            w->left->parentAndColor |= 1;
        }
        FUN_141b497d0(root, xParent);
        done = true;
    }
    return done;
}
}   // namespace f4m_141b48f10
