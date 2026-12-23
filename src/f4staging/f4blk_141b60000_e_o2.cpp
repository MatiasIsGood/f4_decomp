// src/f4staging/f4blk_141b60000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include <emmintrin.h>
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <ctype.h>

// @f4 0x141b6e080
namespace f4m_141b6e080 {
namespace BSResource
{
    // src: PC_PDB_2019 0x141b6e080 (BSResource/BSResourceEntryDB.cpp)
    template <class T>
    struct BSTAtomicValue
    {
        T CompareExchange(T aNew, T aOld)
        {
            return _InterlockedCompareExchange((long*)&value, aNew, aOld);
        }

        T value;
    };

    struct EntryBase
    {
        char NameID[0xc];
        BSTAtomicValue<volatile unsigned int> Ctrl;   // 0c
    };

    struct EntryDBBaseUtil
    {
        enum LoadFromQueueAction
        {
            kKeep = 0,
            kRemove = 1
        };

        static LoadFromQueueAction PostLoadEntryFromQueueAction(EntryBase* apEntry);
    };

    // src: PC_PDB_2019 0x141b6e080
    EntryDBBaseUtil::LoadFromQueueAction EntryDBBaseUtil::PostLoadEntryFromQueueAction(EntryBase* apEntry)
    {
        LoadFromQueueAction action = kKeep;
        bool done = false;
        unsigned int ctrl = apEntry->Ctrl.value;
        do
        {
            unsigned int previous;
            unsigned int count = ctrl & 0x7ffffff;
            if (count == 1)
            {
                previous = apEntry->Ctrl.CompareExchange(0x40000000, ctrl);
                if (previous == ctrl)
                {
                    action = kRemove;
                    done = true;
                }
            }
            else
            {
                previous = apEntry->Ctrl.CompareExchange((count - 1) | 0x30000000, ctrl);
                done = previous == ctrl;
            }
            ctrl = previous;
        } while (!done);
        return action;
    }
}
}   // namespace f4m_141b6e080

// @f4 0x141b6e100
namespace f4m_141b6e100 {
template <class T>
struct BSTAtomicValue_141b6dca0
{
    T CompareExchange(T aOld, T aNew)
    {
        return _InterlockedCompareExchange(&value, static_cast<long>(aNew), static_cast<long>(aOld));
    }

    T value;
};

namespace BSResource
{
struct EntryBase
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    BSTAtomicValue_141b6dca0<volatile long> uiCtrl;
};

struct EntryDBBaseUtil
{
    static bool ReleaseEntryAction(EntryBase* apEntry);
};

// src: PC_PDB_2019 0x141b6e100
bool EntryDBBaseUtil::ReleaseEntryAction(EntryBase* apEntry)
{
    unsigned int uiOld = apEntry->uiCtrl.value;
    bool bDone = false;
    bool bResult = false;
    do
    {
        unsigned int uiPrev;
        if (uiOld == 0x30000001u)
        {
            uiPrev = apEntry->uiCtrl.CompareExchange(uiOld, 0x40000000u);
            if (uiPrev == uiOld)
            {
                bDone = true;
                bResult = true;
            }
        }
        else
        {
            uiPrev = apEntry->uiCtrl.CompareExchange(uiOld, uiOld - 1);
            bDone = (uiPrev == uiOld);
        }
        uiOld = uiPrev;
    } while (!bDone);
    return bResult;
}
}
}   // namespace f4m_141b6e100

// @f4 0x141b6e170
namespace f4m_141b6e170 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

template <class T>
struct BSTAtomicValue_141b6dca0
{
    T CompareExchange(T aOld, T aNew)
    {
        return _InterlockedCompareExchange(&value, static_cast<long>(aNew), static_cast<long>(aOld));
    }

    T value;
};

namespace BSResource
{
struct EntryBase
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    BSTAtomicValue_141b6dca0<volatile long> uiCtrl;
};

enum ErrorCode
{
    ERROR_NONE = 0,
    ERROR_ONE = 1,
    ERROR_SIX = 6
};

struct EntryDBBaseUtil
{
    static ErrorCode RequestUserCreateAction(EntryBase* apEntry);
};

// src: PC_PDB_2019 0x141b6e170
ErrorCode EntryDBBaseUtil::RequestUserCreateAction(EntryBase* apEntry)
{
    ErrorCode eResult = ERROR_SIX;
    unsigned int uiSpins = 0;
    bool bDone = false;
    unsigned int uiOld = apEntry->uiCtrl.value;
    unsigned int uiPrev = uiOld;
    unsigned int uiState = uiOld & 0x70000000u;
    while (!bDone)
    while (!bDone)
    {
        if (uiState == 0 || uiState == 0x50000000u)
        {
            uiPrev = apEntry->uiCtrl.CompareExchange(uiOld, (uiOld & 0x7FFFFFFu) | 0x20000000u);
            if (uiPrev == uiOld)
            {
                eResult = ERROR_ONE;
                bDone = true;
            }
        }
        else
        {
            switch (uiState)
            {
            case 0x30000000u:
            case 0x40000000u:
                eResult = ERROR_NONE;
            default:
                bDone = true;
                break;
            case 0x70000000u:
                if (uiSpins < 10000)
                {
                    ++uiSpins;
                    Sleep(0);
                }
                else
                {
                    Sleep(1);
                }
                uiPrev = apEntry->uiCtrl.value;
                break;
            }
        }
        uiOld = uiPrev;
        uiState = uiOld & 0x70000000u;
    }
    return eResult;
}
}
}   // namespace f4m_141b6e170

// @f4 0x141b6e240
namespace f4m_141b6e240 {
extern "C" int FUN_141b6e170(void* self);
extern "C" void FUN_140125260(void* self, void* arg);

extern "C" int FUN_141b6e240(void* self, void* arg)
{
    int result = FUN_141b6e170(self);
    if (result == 1) {
        FUN_140125260(reinterpret_cast<uint8_t*>(self) + 0x10, arg);
    }
    return result;
}
}   // namespace f4m_141b6e240

// @f4 0x141b6e290
namespace f4m_141b6e290 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

template <class T>
struct BSTAtomicValue_141b6dca0
{
    T CompareExchange(T aOld, T aNew)
    {
        return _InterlockedCompareExchange(&value, static_cast<long>(aNew), static_cast<long>(aOld));
    }

    T value;
};

namespace BSResource
{
struct EntryBase
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    BSTAtomicValue_141b6dca0<volatile long> uiCtrl;
};

enum RequestAction
{
    REQUEST_NONE = 0,
    REQUEST_ONE = 1
};

struct EntryDBBaseUtil
{
    static RequestAction DemandUserCreateAction(EntryBase* apEntry);
};

// src: PC_PDB_2019 0x141b6e290
RequestAction EntryDBBaseUtil::DemandUserCreateAction(EntryBase* apEntry)
{
    RequestAction eResult = REQUEST_NONE;
    unsigned int uiSpins = 0;
    bool bDone = false;
    unsigned int uiOld = apEntry->uiCtrl.value;
    unsigned int uiPrev = uiOld;
    unsigned int uiState = uiOld & 0x70000000u;
    while (!bDone)
    {
        if (uiState == 0 || uiState == 0x50000000u || uiState == 0x20000000u || uiState == 0x10000000u)
        {
            unsigned int uiExpected = uiOld & 0x7FFFFFFFu;
            uiPrev = apEntry->uiCtrl.CompareExchange(uiExpected, (uiExpected & 0x7FFFFFFu) | 0xA0000000u);
            if (uiPrev == uiExpected)
            {
                eResult = REQUEST_ONE;
                bDone = true;
            }
        }
        else
        {
            switch (uiState)
            {
            case 0x30000000u:
            case 0x40000000u:
                eResult = REQUEST_NONE;
                bDone = true;
                break;
            case 0x70000000u:
                if (uiSpins < 10000)
                {
                    ++uiSpins;
                    Sleep(0);
                }
                else
                {
                    Sleep(1);
                }
                uiPrev = apEntry->uiCtrl.value;
                break;
            }
        }
        uiOld = uiPrev;
        uiState = uiOld & 0x70000000u;
    }
    return eResult;
}
}
}   // namespace f4m_141b6e290

// @f4 0x141b6e370
namespace f4m_141b6e370 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

class BSSafeSleep
{
public:
    BSSafeSleep() : uiCounter(0) {}

    void DoSleep()
    {
        if (uiCounter < 10000) {
            ++uiCounter;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }

    unsigned int uiCounter;
};

template <class T>
struct BSTAtomicValue_141b6dca0
{
    T CompareExchange(T aOld, T aNew)
    {
        return _InterlockedCompareExchange(&value, static_cast<long>(aNew), static_cast<long>(aOld));
    }

    T value;
};

namespace BSResource
{
struct EntryBase
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    BSTAtomicValue_141b6dca0<volatile long> uiCtrl;
};
enum TryFailAction
{
    TRYFAIL_NONE = 0,
    TRYFAIL_ONE = 1
};

struct EntryDBBaseUtil
{
    static TryFailAction TryFailEntryAction(EntryBase* apEntry);
};

// src: PC_PDB_2019 0x141b6e370
TryFailAction EntryDBBaseUtil::TryFailEntryAction(EntryBase* apEntry)
{
    BSSafeSleep kSleeper;
    bool bDone = false;
    TryFailAction eResult = TRYFAIL_NONE;
    unsigned int uiOld = apEntry->uiCtrl.value & 0x7FFFFFFFu;
    unsigned int uiPrev = uiOld;
    unsigned int uiState = uiOld & 0x70000000u;
    while (!bDone)
    {
        if (uiOld == 0x30000000u)
        {
            uiPrev = apEntry->uiCtrl.CompareExchange(uiOld, 0x40000000u);
            if (uiPrev == uiOld)
            {
                eResult = TRYFAIL_ONE;
                bDone = true;
            }
        }
        else if (uiState == 0 || uiState == 0x10000000u || uiState == 0x20000000u)
        {
            uiPrev = apEntry->uiCtrl.CompareExchange(uiOld, (uiOld & 0x7FFFFFFu) | 0x50000000u);
            bDone = (uiPrev == uiOld);
            if (!bDone)
            {
                kSleeper.DoSleep();
            }
        }
        else if (uiState == 0x30000000u || uiState == 0x40000000u || uiState == 0x50000000u)
        {
            if (uiState != 0x60000000u)
                bDone = true;
        }
        uiOld = uiPrev & 0x7FFFFFFFu;
        uiState = uiPrev & 0x70000000u;
    }
    return eResult;
}
}
}   // namespace f4m_141b6e370

// @f4 0x141b6e480
namespace f4m_141b6e480 {
extern bool DAT_145c05fe4;
extern DWORD DAT_145c05fe0;
extern void (*DAT_1436d8c38)();

template <class T>
struct BSTAtomicValue
{
    T value;

    unsigned int CompareExchange(T desired, T expected)
    {
        // vccorlib.h:202 declares the destination as long volatile *.
        return _InterlockedCompareExchange(reinterpret_cast<volatile long*>(&value), desired, expected);
    }
};

namespace BSResource
{
    struct FileID
    {
        unsigned int file;
        unsigned int ext;
    };

    struct ID : FileID
    {
        unsigned int dir;
    };

    struct EntryBase
    {
        ID NameID;
        BSTAtomicValue<volatile unsigned int> Ctrl;
    };

    class IEntryDB
    {
    public:
        struct NotifyLoadDone;
        unsigned int FlushLoads(NotifyLoadDone*, unsigned int);
    };

    struct EntryDBBaseUtil
    {
        enum TryFailAction { kDefaultAction, kTransitionAction }; // names inferred
        static TryFailAction ForceWaitAction(EntryBase* apEntry, IEntryDB& arIEntryDB);
    };

    // src: PC_PDB_2019 0x141b6e480
    EntryDBBaseUtil::TryFailAction EntryDBBaseUtil::ForceWaitAction(EntryBase* apEntry, IEntryDB& arIEntryDB)
    {
        unsigned int retries = 0;
        bool done = false;
        unsigned int expected = apEntry->Ctrl.value & 0x7FFFFFFF;
        unsigned int state = expected & 0x70000000;
        TryFailAction action = kDefaultAction;
        unsigned int observed = expected;
        do {
            if (expected == 0x30000000) {
                observed = apEntry->Ctrl.CompareExchange(0x40000000, expected);
                if (observed == expected) {
                    action = kTransitionAction;
                    done = true;
                }
            } else if (state == 0x10000000 || state == 0x20000000) {
                if (DAT_145c05fe4 && GetCurrentThreadId() != DAT_145c05fe0) {
                    DAT_1436d8c38();
                    if (retries < 10000) {
                        ++retries;
                        Sleep(0);
                    } else {
                        Sleep(1);
                    }
                } else {
                    arIEntryDB.FlushLoads(0, 7);
                }
                observed = apEntry->Ctrl.value;
            } else if (state == 0) {
                observed = apEntry->Ctrl.CompareExchange((expected & 0x07FFFFFF) | 0x50000000, expected);
                done = observed == expected;
                if (!done) {
                    if (retries < 10000) {
                        ++retries;
                        Sleep(0);
                    } else {
                        Sleep(1);
                    }
                }
            } else if (state == 0x30000000 || state == 0x40000000 ||
                       state == 0x50000000 || state == 0x60000000) {
                if (state != 0x60000000)
                    done = true;
            }
            expected = observed & 0x7FFFFFFF;
            state = observed & 0x70000000;
        } while (!done);
        return action;
    }
}
}   // namespace f4m_141b6e480

// @f4 0x141b6e600
namespace f4m_141b6e600 {
typedef unsigned __int64 ULONGLONG;
typedef unsigned long DWORD;
extern "C" __declspec(dllimport) ULONGLONG __stdcall GetTickCount64();
extern "C" __declspec(dllimport) void __stdcall Sleep(DWORD);

extern bool DAT_145c05fe4;
extern void (*DAT_1436d8c38)();
extern __declspec(thread) bool (*DAT_146a8c9d0)();

template <class T>
struct BSTAtomicValue
{
    T value;
};

namespace BSResource
{
    struct FileID
    {
        unsigned int uiFile;
        unsigned int uiExt;
    };

    struct ID : FileID
    {
        unsigned int uiDir;
    };

    // src: PC_PDB_2019 BSResource::EntryBase::Ctrl
    struct EntryBase
    {
        ID NameID;
        BSTAtomicValue<volatile unsigned int> Ctrl;
    };

    class IEntryDB
    {
    public:
        struct NotifyLoadDone;
        unsigned int FlushLoads(NotifyLoadDone*, unsigned int);
    };

    struct EntryDBBaseUtil
    {
        static bool WaitForEntry(EntryBase* apEntry, bool abFlush, unsigned int auiMaxPriority, IEntryDB& arIEntryDB);
    };

    typedef BSTAtomicValue<volatile unsigned int> EstateValue;

    struct RetryBox
    {
        unsigned int count;
    };

    // src: PC_PDB_2019 0x141b6e600
    bool EntryDBBaseUtil::WaitForEntry(EntryBase* apEntry, bool abFlush, unsigned int auiMaxPriority, IEntryDB& arIEntryDB)
    {
        EstateValue estate;
        estate.value = apEntry->Ctrl.value & 0x70000000;
        RetryBox retryBox;
        retryBox.count = 0;
        ULONGLONG lastTick = GetTickCount64();
        bool keepWaiting = true;
        bool pending = true;
        bool flushed = false;
        do {
            switch (estate.value) {
            case 0:
            case 0x30000000:
            case 0x40000000:
            case 0x50000000:
                pending = false;
                break;
            default:
                if (flushed) {
                    keepWaiting = false;
                } else if (!abFlush && DAT_145c05fe4) {
                    ULONGLONG now = GetTickCount64();
                    if (now - lastTick > 10) {
                        DAT_1436d8c38();
                        lastTick = now;
                    }
                    if (!DAT_146a8c9d0()) {
                        if (retryBox.count < 10000) {
                            ++retryBox.count;
                            Sleep(0);
                        } else {
                            Sleep(1);
                        }
                    }
                } else {
                    arIEntryDB.FlushLoads(0, auiMaxPriority);
                    flushed = true;
                }
                estate.value = apEntry->Ctrl.value & 0x70000000;
                break;
            }
        } while (keepWaiting && pending);
        return !pending;
    }
}
}   // namespace f4m_141b6e600

// @f4 0x141b6e780
namespace f4m_141b6e780 {
// Always false (a trivial override).
bool FUN_141b6e780()
{
    return false;
}
}   // namespace f4m_141b6e780

// @f4 0x141b6e790
namespace f4m_141b6e790 {
class StandIn {
public:
    void* ptr1;
    void* ptr2;
    void* ptr3;
};

void* FUN_141b6e790(void* rcx, void* rdx, void* r8, void* r9)
{
    StandIn* obj = static_cast<StandIn*>(rcx);
    obj->ptr1 = rdx;
    obj->ptr2 = r8;
    obj->ptr3 = r9;
    return rcx;
}
}   // namespace f4m_141b6e790

// @f4 0x141b6e7b0
namespace f4m_141b6e7b0 {
struct Item_141b6e7b0
{
    virtual void Unknown00();
    virtual bool Accept();              // 0x08
    virtual void Release();             // 0x10
    volatile long state;                // 0x08
    char pad0c[4];
    void* next;                         // 0x10
};

struct List_141b6e7b0
{
    void** tail;
};

struct Collector_141b6e7b0
{
    void* pad00;
    List_141b6e7b0* list;               // 0x08
    uint32_t* count;                    // 0x10

    void FUN_141b6e7b0(Item_141b6e7b0* item);
};

void Collector_141b6e7b0::FUN_141b6e7b0(Item_141b6e7b0* item)
{
    long previous = _InterlockedCompareExchange(&item->state, 1, 0);
    if (previous == 0)
    {
        _mm_mfence();
        if (item->Accept())
        {
            *list->tail = item;
            list->tail = &item->next;
            ++*count;
            _mm_mfence();
            item->state = 0;
        }
        else
        {
            item->state = 0;
            item->Release();
        }
    }
    else if (previous == 2)
    {
        item->Release();
    }
}
}   // namespace f4m_141b6e7b0

// @f4 0x141b6e850
namespace f4m_141b6e850 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueuedTask
{
    void* vtable;
    long state;
    QueuedTask* next;
};

struct TaskQueue
{
    long lock;
    QueuedTask* head;
    QueuedTask** tailLink;

    void Acquire()
    {
        uint32_t yields = 0;
        while (_InterlockedCompareExchange(&lock, 1, 0) != 0)
        {
            if (yields < 10000)
            {
                ++yields;
                Sleep(0);
            }
            else
            {
                Sleep(1);
            }
        }
        _mm_mfence();
    }

    void Release()
    {
        _mm_mfence();
        _InterlockedExchange(&lock, 0);
    }

    bool TryPop(QueuedTask*& task)
    {
        Acquire();
        QueuedTask* first = head;
        bool found;
        if (first)
        {
            task = first;
            head = first->next;
            first->next = 0;
            found = true;
            if (!head)
            {
                tailLink = &head;
            }
        }
        else
        {
            found = false;
        }
        Release();
        return found;
    }
};

struct TaskDispatcher;
void FUN_141b6e7b0(TaskDispatcher* dispatcher, QueuedTask* task);

void FUN_141b6e850(TaskQueue* queues, uint32_t queueIndex, TaskDispatcher* dispatcher)
{
    TaskQueue& queue = queues[queueIndex];
    if (queue.head)
    {
        QueuedTask* task = 0;
        while (queue.TryPop(task))
        {
            FUN_141b6e7b0(dispatcher, task);
        }
    }
}
}   // namespace f4m_141b6e850

// @f4 0x141b6ea30
namespace f4m_141b6ea30 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVIEntryDB@BSResource@@)
namespace BSResource {
    class IEntryDB {
    public:
        virtual ~IEntryDB() {}
    };
}

// src: RTTI (slot 0 of BSResource::IEntryDB's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSResource::IEntryDB* object, unsigned int flags)
{
    object->BSResource::IEntryDB::~IEntryDB();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141b6ea30

// @f4 0x141b6ea80
namespace f4m_141b6ea80 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVPostFlushNotify@IEntryDB@BSResource@@)
namespace BSResource {
    class IEntryDB {
    public:
        class PostFlushNotify {
        public:
            virtual ~PostFlushNotify() {}
        };
    };
}

// src: RTTI (slot 0 of BSResource::IEntryDB::PostFlushNotify's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSResource::IEntryDB::PostFlushNotify* object, unsigned int flags)
{
    object->BSResource::IEntryDB::PostFlushNotify::~PostFlushNotify();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141b6ea80

// @f4 0x141b6ead0
namespace f4m_141b6ead0 {
// Resource entry database interface; only the queried virtual slot is modelled.
class BSResourceEntryDB {
public:
    virtual void Unused00();
    virtual void Unused08();
    virtual void Unused10();
    virtual int Query(void* key, unsigned int mode, long long* found, char flag, long long value);
};

int FUN_141b6ead0(BSResourceEntryDB* db, void* key, unsigned int mode, char flag, long long value)
{
    long long found = 0;
    if (key)
        return db->Query(key, mode, &found, flag, value);
    return 2;
}
}   // namespace f4m_141b6ead0

// @f4 0x141b6eb10
namespace f4m_141b6eb10 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

// A lock word that is 1 while held.
struct SimpleLock {
    // Takes the lock, giving up the processor between tries: without sleeping for the first 10000 tries, then
    // one millisecond at a time.
    void Lock()
    {
        uint32_t attempts = 0;
        while (_InterlockedCompareExchange(&state, 1, 0) != 0) {
            if (attempts < 10000) {
                ++attempts;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }

    void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange(&state, 0);
    }

    long state;
};

// A node of the list; the link to the next node comes first.
struct ListNode {
    ListNode* next;
};

// A locked list that nodes are appended to.
struct LockedList {
    void FUN_141b6eb10(ListNode* first, ListNode** lastLink);

    SimpleLock lock;
    uint64_t unk08;
    ListNode** tailLink;
};

// Appends a chain of nodes: first is its first node and lastLink the link field of its last one.
void LockedList::FUN_141b6eb10(ListNode* first, ListNode** lastLink)
{
    if (first) {
        lock.Lock();
        *tailLink = first;
        tailLink = lastLink;
        lock.Unlock();
    }
}
}   // namespace f4m_141b6eb10

// @f4 0x141b6ebd0
namespace f4m_141b6ebd0 {
// src: PC_PDB_2019 0x141b6ebd0 (BSResource/BSResourceEntryDB.cpp)
// EntryBucketQueue::MergeBucketsFromToAbsolute: for each of the auiFrom - auiTo buckets after the first, takes its whole
// entry list under the bucket's lock and joins it onto the queue of bucket auiTo.

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// src: PC_PDB_2019 (BSNonReentrantSpinLock)
class BSNonReentrantSpinLock
{
public:
    void Lock()
    {
        unsigned int uiSpinCount = 0;
        while (_InterlockedCompareExchange(&iLock, 1, 0) != 0)
        {
            if (uiSpinCount < 10000)
            {
                ++uiSpinCount;
                Sleep(0);
            }
            else
            {
                Sleep(1);
            }
        }
        _mm_mfence();
    }

    void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange(&iLock, 0);
    }

    volatile long iLock;   // 00
};

namespace BSResource
{
    // src: PC_PDB_2019 (BSResource::IEntryDB)
    class IEntryDB
    {
    public:
        class PostFlushNotify;
    };

    // src: PC_PDB_2019 (BSResource::EntryQueue<T>): a locked singly linked list with a tail pointer
    template <class T>
    class EntryQueue
    {
    public:
        void Join(T* apHead, T** appTail);

        BSNonReentrantSpinLock QueueLock;   // 00
        T* pHead;                           // 08
        T** ppTail;                         // 10
    };

    // src: PC_PDB_2019 (BSResource::EntryBucketQueue<T, N>)
    template <class T, unsigned int N>
    struct EntryBucketQueue
    {
        void MergeBucketsFromToAbsolute(unsigned int auiFrom, unsigned int auiTo);

        EntryQueue<T> Buckets[N];      // 00
        volatile unsigned int uiStep;  // c0
    };

    // src: PC_PDB_2019 0x141b6ebd0
    template <class T, unsigned int N>
    void EntryBucketQueue<T, N>::MergeBucketsFromToAbsolute(unsigned int auiFrom, unsigned int auiTo)
    {
        if (auiFrom > auiTo)
        {
            unsigned int uiCount = auiFrom - auiTo;
            EntryQueue<T>& kDest = Buckets[auiTo];
            unsigned int uiIndex = 0;
            while (uiCount)
            {
                ++uiIndex;
                --uiCount;
                T* pHead = 0;
                T** ppTail = 0;
                bool bTaken = false;
                {
                    BSNonReentrantSpinLock* pLock = &Buckets[uiIndex].QueueLock;
                    pLock->Lock();
                    if (Buckets[uiIndex].pHead)
                    {
                        ppTail = Buckets[uiIndex].ppTail;
                        pHead = Buckets[uiIndex].pHead;
                        Buckets[uiIndex].pHead = 0;
                        Buckets[uiIndex].ppTail = &Buckets[uiIndex].pHead;
                        bTaken = true;
                    }
                    if (pLock)
                        pLock->Unlock();
                }
                if (bTaken)
                    kDest.Join(pHead, ppTail);
            }
        }
    }

    template void EntryBucketQueue<IEntryDB::PostFlushNotify, 8>::MergeBucketsFromToAbsolute(unsigned int auiFrom, unsigned int auiTo);
}
}   // namespace f4m_141b6ebd0

// @f4 0x141b6ed00
namespace f4m_141b6ed00 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct Node_141b6ed00
{
    char pad00[0x10];
    Node_141b6ed00* next;       // 0x10
};

struct Queue_141b6ed00
{
    bool FUN_141b6ed00(Node_141b6ed00** out);

    volatile long lock;         // 0x00
    char pad04[4];
    Node_141b6ed00* head;       // 0x08
    Node_141b6ed00** tail;      // 0x10
};

bool Queue_141b6ed00::FUN_141b6ed00(Node_141b6ed00** out)
{
    uint32_t spins = 0;
    while (_InterlockedCompareExchange(&lock, 1, 0) != 0)
    {
        if (spins < 10000)
        {
            ++spins;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }
    _mm_mfence();
    bool result;
    Node_141b6ed00* node = head;
    if (node)
    {
        *out = node;
        head = node->next;
        node->next = 0;
        result = true;
        if (!head)
            tail = &head;
    }
    else
    {
        result = false;
    }
    _mm_mfence();
    _InterlockedExchange(&lock, 0);
    return result;
}
}   // namespace f4m_141b6ed00

// @f4 0x141b6eda0
namespace f4m_141b6eda0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct PostFlushNotify;  // src: PDB 1.10.155

// One lock-protected queue.  src: PDB 1.10.155
struct EntryQueue {
    volatile long lock;
    uint32_t reserved;
    PostFlushNotify* pHead;
    PostFlushNotify** ppTail;
};

// src: PDB 1.10.155 BSResource::EntryQueue<BSResource::IEntryDB::PostFlushNotify>::PopAll
__int64 __fastcall FUN_141b6eda0(EntryQueue* queue, PostFlushNotify** arpHead, PostFlushNotify*** arppTail)
{
    unsigned int spin = 0;
    unsigned char tookEntry = 0;

    while (_InterlockedCompareExchange(&queue->lock, 1L, 0L) != 0L)
    {
        if (spin < 10000)
        {
            ++spin;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }
    _mm_mfence();

    PostFlushNotify* head = queue->pHead;
    PostFlushNotify** headSlot = &queue->pHead;
    if (head != nullptr)
    {
        *arpHead = head;
        tookEntry = 1;
        *arppTail = queue->ppTail;
        *headSlot = nullptr;
        queue->ppTail = headSlot;
    }
    _mm_mfence();
    _InterlockedExchange(&queue->lock, 0L);
    return tookEntry;
}
}   // namespace f4m_141b6eda0

// @f4 0x141b6ee80
namespace f4m_141b6ee80 {
struct FreeNode_141b6ee80 {
    FreeNode_141b6ee80* next;
};

struct FreeList_141b6ee80 {
    BSSpinLock lock;
    uint32_t unk08;
    uint32_t unk0c;
    void** tail;
};

void FUN_141b6ee80(FreeList_141b6ee80* list, void* item)
{
    if (item == 0)
        return;

    uint32_t spinCount = 0;
    while (_InterlockedCompareExchange((long*)&list->lock.owningThread, 1, 0) != 0) {
        if (spinCount < 10000) {
            ++spinCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
    _mm_mfence();

    *(void**)list->tail = item;
    list->tail = (void**)((char*)item + 0x10);

    _mm_mfence();
    _InterlockedExchange((long*)&list->lock.owningThread, 0);
}
}   // namespace f4m_141b6ee80

// @f4 0x141b6ef50
namespace f4m_141b6ef50 {
// Builds the path-normalising table: lower case, '/' to '\\'.
char* FUN_141b6ef50(char* table) {
    char* entry = table;
    for (int32_t i = 0; static_cast<size_t>(i) < 256; ++i, ++entry) {
        if (i != '/') {
            if (i >= 'A' && i <= 'Z') {
                *entry = static_cast<char>(tolower(i));
            } else {
                *entry = static_cast<char>(i);
            }
        } else {
            *entry = '\\';
        }
    }
    return table;
}
}   // namespace f4m_141b6ef50

// @f4 0x141b6efb0
namespace f4m_141b6efb0 {
// A pair of 32-bit values at +0x0 and +0x4.
struct IntPair_141b6efb0
{
	int m_first;   // 00
	int m_second;  // 04

	IntPair_141b6efb0* FUN_141b6efb0(int a_first, int a_second);
};

// Sets both values and returns the pair.
IntPair_141b6efb0* IntPair_141b6efb0::FUN_141b6efb0(int a_first, int a_second)
{
	m_first = a_first;
	m_second = a_second;
	return this;
}
}   // namespace f4m_141b6efb0

// @f4 0x141b6efc0
namespace f4m_141b6efc0 {
// src: PC_PDB_2019 BSTSingletonImplicit<BSResource::RemapTable>::QInstance
template <class T>
class BSTSingletonImplicit
{
public:
	static T& QInstance();
};

// src: PC_PDB_2019 0x141b10450 BSCRC32::GetCRCTable
namespace BSCRC32
{
	void GetCRCTable(const unsigned int* __restrict& apCRCTable);
}

namespace BSResource
{
	// src: PC_PDB_2019 BSResource::RemapTable
	class RemapTable : public BSTSingletonImplicit<RemapTable>
	{
	public:
		RemapTable();

		char TableA[256];
	};

	// src: PC_PDB_2019 BSResource::FileID
	struct FileID
	{
		FileID(const char* apPath);

		unsigned int uiFile;
		unsigned int uiExt;
	};
}

// src: PC_PDB_2019 0x141b6efc0
BSResource::FileID::FileID(const char* apPath)
	: uiFile(0)
	, uiExt(0)
{
	const RemapTable& kTable = BSTSingletonImplicit<RemapTable>::QInstance();  // src: reasoned (remap table reference)
	const char* pCur = apPath;  // src: reasoned (scan position); Q14: own scan pointer copy, picks the register order
	const char* pStart = apPath;  // src: reasoned (start of the not yet hashed part)
	const unsigned int* __restrict puiCRCTable = 0;  // src: reasoned (CRC table pointer)
	unsigned int uiCRC = 0;  // src: reasoned (running file name CRC)
	unsigned int uiExtension = 0;  // src: reasoned (packed extension chars)
	BSCRC32::GetCRCTable(puiCRCTable);
	for (int iChar = *pCur; iChar; iChar = *++pCur)  // src: reasoned (current char)
	{
		if (iChar == '.')
		{
			while (pStart < pCur)
			{
				const int iRemap = kTable.TableA[*pStart++];  // src: reasoned (remapped char)
				uiCRC = (uiCRC >> 8) ^ puiCRCTable[(iRemap ^ uiCRC) & 0xFF];
			}
		}
	}
	uiFile = uiCRC;
	if (pStart < pCur)
	{
		const int iDot = *pStart++;  // src: reasoned (char after the file name)
		if (iDot == '.')
		{
			if (pStart < pCur)
			{
				uiExtension = kTable.TableA[*pStart++];
				if (pStart < pCur)
				{
					uiExtension |= kTable.TableA[*pStart++] << 8;
					if (pStart < pCur)
					{
						uiExtension |= kTable.TableA[*pStart++] << 16;
						if (pStart < pCur)
						{
							uiExtension |= kTable.TableA[*pStart] << 24;
						}
					}
				}
			}
		}
		uiExt = uiExtension;
	}
}
}   // namespace f4m_141b6efc0
