// src/f4staging/f4blk_1422f0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <new>

// @f4 0x1422f39c0
namespace f4m_1422f39c0 {
extern "C" {
void __declspec(dllimport) EnterCriticalSection(void* lock);
void __declspec(dllimport) LeaveCriticalSection(void* lock);
}

namespace Scaleform {
namespace HeapPT {

// A paged system allocator: the allocation entry is the fifth virtual slot.
struct SysAllocPaged {
    virtual void slot00() {}
    virtual void slot01() {}
    virtual void slot02() {}
    virtual void slot03() {}
    virtual void* Allocate(unsigned __int64 size, unsigned __int64 alignment) { return nullptr; }
};

struct SysAllocWrapper {
    char reserved0[0x140];
    SysAllocPaged* pAllocator;        // +0x140
    char reserved1[8];
    unsigned __int64 granularity;     // +0x150
    unsigned __int64 alignment;       // +0x158
    unsigned __int64 allocatedBytes;  // +0x160
};

struct Starter {
    char reserved[200];
};

struct Bookkeeper {
    char reserved[1624];
};

struct LockSafe {
    char section[40];
};

class ScopedLock {
public:
    explicit ScopedLock(void* p) : pLock(p) { EnterCriticalSection(pLock); }
    ~ScopedLock() { LeaveCriticalSection(pLock); }
    void* pLock;
};

class HeapRoot {
public:
    void* AllocSysDirect(unsigned __int64 size);
private:
    SysAllocWrapper AllocWrapper;                 // +0x000
    Starter AllocStarter;                         // +0x168
    Bookkeeper AllocBookkeeper;                   // +0x230
    LockSafe RootLock;                            // +0x888
    char reserved[2240 - 0x8b0];
};

// src: PC_PDB_2019 0x1422f39c0
void* HeapRoot::AllocSysDirect(unsigned __int64 size)
{
    ScopedLock guard(&RootLock);
    const unsigned __int64 gran = AllocWrapper.granularity;
    const unsigned __int64 bytes = (size + gran - 1) / gran * gran;
    AllocWrapper.allocatedBytes += bytes;
    void* const p = AllocWrapper.pAllocator->Allocate(bytes, AllocWrapper.alignment);
    return p;
}

} // namespace HeapPT
} // namespace Scaleform
}   // namespace f4m_1422f39c0

// @f4 0x1422f3af0
namespace f4m_1422f3af0 {
// src: Scaleform GFx 4.3.28, Src/Kernel/HeapPT/HeapPT_Root.cpp, HeapRoot::ArenaIsEmpty
// src: PC_PDB_2019 0x1422f3af0

typedef size_t UPInt;

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);

namespace Scaleform {

class SysAllocBase {
public:
    virtual ~SysAllocBase() {}
    virtual void vslot1();
    virtual void vslot2();
    virtual void vslot3();
    virtual void vslot4();
    virtual void vslot5();
    virtual void vslot6();
    virtual void vslot7();
    virtual void vslot8();
    virtual void vslot9();
    virtual void vslot10();
    virtual void vslot11();
    virtual UPInt GetUsedSpace() const;
};

namespace HeapPT {

class HeapRoot {
public:
    class Locker {
        void* pLock;
    public:
        Locker(void* lock) : pLock(lock) { EnterCriticalSection(pLock); }
        ~Locker() { LeaveCriticalSection(pLock); }
    };
    SysAllocBase* GetSysAlloc(UPInt arena);
    bool ArenaIsEmpty(UPInt arena);
};

inline SysAllocBase* HeapRoot::GetSysAlloc(UPInt arena)
{
    Locker lock((char*)this + 0x888);
    if (arena)
    {
        return ((SysAllocBase**)*(void**)((char*)this + 0x8b0))[arena - 1];
    }
    return (SysAllocBase*)this;
}

bool HeapRoot::ArenaIsEmpty(UPInt arena)
{
    Locker lock((char*)this + 0x888);
    return GetSysAlloc(arena)->GetUsedSpace() == 0;
}

}  // namespace HeapPT
}  // namespace Scaleform
}   // namespace f4m_1422f3af0

// @f4 0x1422f3b70
namespace f4m_1422f3b70 {
// src: Scaleform GFx 4.3.28, Src/Kernel/HeapPT/HeapPT_Root.cpp, HeapRoot::CreateArena
// src: PC_PDB_2019 0x1422f3b70

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);
extern "C" void* memset(void*, int, size_t);
extern "C" void* memcpy(void*, const void*, size_t);

inline void* operator new(size_t, void* p) { return p; }
inline void operator delete(void*, void*) {}

namespace Scaleform {

typedef size_t UPInt;

class SysAllocPaged { public: virtual ~SysAllocPaged() {} };

class LockSafe
{
public:
    char cs[40];
    class Locker
    {
    public:
        LockSafe* pLock;
        Locker(LockSafe* p) : pLock(p) { EnterCriticalSection(pLock->cs); }
        ~Locker() { LeaveCriticalSection(pLock->cs); }
    };
};

namespace HeapPT {

class SysAllocWrapper : public SysAllocPaged
{
public:
    SysAllocWrapper(SysAllocPaged* a);
    char pad[0x168 - 8];
};

class Bookkeeper
{
public:
    void* Alloc(UPInt size);
    void Free(void* ptr, UPInt size);
};

class HeapRoot
{
public:
    char pad0[0x230];
    Bookkeeper AllocBookkeeper;
    char pad1[0x888 - 0x230 - sizeof(Bookkeeper)];
    LockSafe RootLock;
    SysAllocPaged** pArenas;
    UPInt NumArenas;
    void CreateArena(UPInt arena, SysAllocPaged* sysAlloc);
};

void HeapRoot::CreateArena(UPInt arena, SysAllocPaged* sysAlloc)
{
    LockSafe::Locker lock(&RootLock);
    if (NumArenas < arena)
    {
        UPInt newNumArenas = (arena + 15) & ~15;
        SysAllocPaged** newArenas = (SysAllocPaged**)AllocBookkeeper.Alloc(newNumArenas * sizeof(void*));
        memset(newArenas, 0, newNumArenas * sizeof(void*));
        if (pArenas)
        {
            memcpy(newArenas, pArenas, NumArenas * sizeof(void*));
            AllocBookkeeper.Free(pArenas, NumArenas * sizeof(void*));
        }
        pArenas = newArenas;
        NumArenas = newNumArenas;
    }
    pArenas[arena-1] = (SysAllocPaged*)AllocBookkeeper.Alloc(sizeof(SysAllocWrapper));
    pArenas[arena-1] = ::new(pArenas[arena-1]) SysAllocWrapper(sysAlloc);
}

}}
}   // namespace f4m_1422f3b70

// @f4 0x1422f3ca0
namespace f4m_1422f3ca0 {
// Creating a heap: one bookkeeper block holds the heap object, its allocation engine and a copy of its name. The
// engine takes its pages from the heap's arena (or the root allocator); a heap whose engine fails is freed again.

struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* section);

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef unsigned char UByte;

class LockSafe
{
public:
    void DoLock() { EnterCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION*>(&cs)); }
    void Unlock() { LeaveCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION*>(&cs)); }

    class Locker
    {
    public:
        Locker(LockSafe* lock) : pLock(lock) { pLock->DoLock(); }
        ~Locker() { pLock->Unlock(); }

        LockSafe* pLock;
    };

    struct CriticalSection
    {
        void* DebugInfo;
        long LockCount;
        long RecursionCount;
        void* OwningThread;
        void* LockSemaphore;
        UPInt SpinCount;
    } cs;
};

class SysAllocPaged
{
public:
    virtual ~SysAllocPaged();
};

class MemoryHeap
{
public:
    struct HeapDesc
    {
        unsigned Flags;
        UPInt MinAlign;
        UPInt Granularity;
        UPInt Reserve;
        UPInt Threshold;
        UPInt Limit;
        UPInt HeapId;
        UPInt Arena;
    };

    struct HeapInfo
    {
        HeapDesc Desc;
        MemoryHeap* pParent;
        char* pName;
    };

    enum HeapFlags
    {
        Heap_ThreadUnsafe = 0x0001,
        Heap_FastTinyBlocks = 0x0002,
        Heap_FixedGranularity = 0x0004,
        Heap_NoDebugInfo = 0x0010
    };

    virtual ~MemoryHeap();

    void* pPrev;
    void* pNext;
    UPInt SelfSize;
    volatile unsigned RefCount;
    UPInt OwnerThreadId;
    void* pAutoRelease;
    HeapInfo Info;
    void* ChildHeapsPrev;
    void* ChildHeapsNext;
    LockSafe::CriticalSection HeapLock;
    bool UseLocks;
    bool TrackDebugInfo;
};

namespace HeapPT {
class AllocEngine;
class DebugStorage;
class HeapRoot;
}

class MemoryHeapPT : public MemoryHeap
{
    friend class HeapPT::HeapRoot;

    MemoryHeapPT();

public:
    HeapPT::AllocEngine* pEngine;
    HeapPT::DebugStorage* pDebugStorage;
};

namespace HeapPT {

class AllocEngine
{
public:
    AllocEngine(SysAllocPaged* sysAlloc, MemoryHeapPT* heap, unsigned allocFlags, UPInt minAlignSize, UPInt granularity,
                UPInt reserve, UPInt internalThreshold, UPInt limit);

    bool IsValid() const { return Valid; }

    unsigned char unk000[0x6EA];
    bool Valid;
    unsigned char unk6EB[0x65];
};

class SysAllocWrapper : public SysAllocPaged
{
public:
    unsigned char unk008[0x160];
};

class Starter
{
public:
    unsigned char unk000[0xC8];
};

class Bookkeeper
{
public:
    void* Alloc(UPInt size);
    void Free(void* p, UPInt size);

    unsigned char unk000[0x658];
};

class HeapRoot
{
public:
    MemoryHeapPT* CreateHeap(const char* name, MemoryHeapPT* parent, const MemoryHeap::HeapDesc& desc);

    SysAllocPaged* GetSysAlloc(UPInt arena)
    {
        LockSafe::Locker lock(&RootLock);
        if (arena)
            return pArenas[arena - 1];
        return &AllocWrapper;
    }

    SysAllocWrapper AllocWrapper;
    Starter AllocStarter;
    Bookkeeper AllocBookkeeper;
    LockSafe RootLock;
    SysAllocPaged** pArenas;
    UPInt NumArenas;
};

// src: PC_PDB_2019 0x1422f3ca0
MemoryHeapPT* HeapRoot::CreateHeap(const char* name, MemoryHeapPT* parent, const MemoryHeap::HeapDesc& desc)
{
    {
        LockSafe::Locker lock(&RootLock);
    }

    UPInt nameSize = strlen(name);
    UPInt totalSize = (sizeof(MemoryHeapPT) + sizeof(AllocEngine) + nameSize + 1 + 31) & ~UPInt(31);
    UByte* heapBuf = (UByte*)AllocBookkeeper.Alloc(totalSize);
    if (heapBuf == 0)
        return 0;

    unsigned allocFlags = 0;
    if (desc.Flags & MemoryHeap::Heap_FastTinyBlocks)
        allocFlags |= 0x10;
    if ((desc.Flags & MemoryHeap::Heap_FixedGranularity) == 0)
        allocFlags |= 0x20;

    MemoryHeapPT* heap = ::new (heapBuf) MemoryHeapPT;

    AllocEngine* engine = ::new (heapBuf + sizeof(MemoryHeapPT)) AllocEngine(
        GetSysAlloc(desc.Arena), heap, allocFlags, desc.MinAlign, desc.Granularity, desc.Reserve, desc.Threshold, desc.Limit);

    if (!engine->IsValid())
    {
        AllocBookkeeper.Free(heapBuf, totalSize);
        return 0;
    }

    heap->SelfSize = totalSize;
    heap->RefCount = 1;
    heap->pAutoRelease = 0;
    heap->Info.Desc = desc;
    heap->Info.pParent = parent;
    heap->Info.pName = (char*)heapBuf + sizeof(MemoryHeapPT) + sizeof(AllocEngine);
    heap->UseLocks = (desc.Flags & MemoryHeap::Heap_ThreadUnsafe) == 0;
    heap->TrackDebugInfo = (desc.Flags & MemoryHeap::Heap_NoDebugInfo) == 0;
    heap->pEngine = engine;
    memcpy(heap->Info.pName, name, strlen(name) + 1);
    return heap;
}

}
}
}   // namespace f4m_1422f3ca0

// @f4 0x1422f3ee0
namespace f4m_1422f3ee0 {
extern "C" {
void __declspec(dllimport) EnterCriticalSection(void* lock);
void __declspec(dllimport) LeaveCriticalSection(void* lock);
}

namespace Scaleform {
namespace HeapPT {

struct SysAllocPaged {
    virtual void Release(void* arg);
};

struct Bookkeeper {
    void Free(void* p, size_t n);
    char reserved[0x658];
};

struct LockSafe {
    char reserved[0x28];
};

struct CriticalGuard {
    void* lock;

    explicit CriticalGuard(void* l) : lock(l) { EnterCriticalSection(lock); }
    ~CriticalGuard() { LeaveCriticalSection(lock); }
};

struct HeapRoot {
    char reserved0[0x168];
    char reserved1[0xC8];
    Bookkeeper AllocBookkeeper;
    LockSafe RootLock;
    SysAllocPaged** pArenas;
    uint64_t NumArenas;

    bool ArenaIsEmpty(size_t index);
    void DestroyAllArenas();
};

// src: PC_PDB_2019 0x1422f3ee0
void HeapRoot::DestroyAllArenas()
{
    CriticalGuard guard(&RootLock);
    if (pArenas) {
        for (size_t i = NumArenas; i != 0; --i) {
            if (pArenas[i - 1]) {
                EnterCriticalSection(&RootLock);
                if (ArenaIsEmpty(i)) {
                    pArenas[i - 1]->Release(0);
                    AllocBookkeeper.Free(pArenas[i - 1], 0x168);
                    pArenas[i - 1] = 0;
                }
                LeaveCriticalSection(&RootLock);
            }
        }
        AllocBookkeeper.Free(pArenas, NumArenas * 8);
        pArenas = 0;
        NumArenas = 0;
    }
}

} // namespace HeapPT
} // namespace Scaleform
}   // namespace f4m_1422f3ee0

// @f4 0x1422f3ff0
namespace f4m_1422f3ff0 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* apSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* apSection);

namespace Scaleform {

class LockSafe
{
public:
    void DoLock() { EnterCriticalSection(this); }
    void Unlock() { LeaveCriticalSection(this); }
    char cs[0x28];

    struct Locker
    {
        explicit Locker(LockSafe* pLock) throw() : pLock(pLock) { pLock->DoLock(); }
        ~Locker() throw() { pLock->Unlock(); }
        LockSafe* pLock;
    };
};

class SysAllocPaged
{
public:
    virtual void Dtor(int flags);
};

namespace HeapPT {

class Bookkeeper
{
public:
    void Free(void* ptr, unsigned __int64 size);
    char data[1624];
};

class HeapRoot
{
public:
    int DestroyArena(unsigned __int64 arena);
    bool ArenaIsEmpty(unsigned __int64 arena);

    char pad000[0x230];
    Bookkeeper AllocBookkeeper;         // 0x230
    LockSafe RootLock;                  // 0x888
    SysAllocPaged** pArenas;            // 0x8b0
    unsigned __int64 NumArenas;         // 0x8b8
};

// src: PC_PDB_2019 0x1422f3ff0
int HeapRoot::DestroyArena(unsigned __int64 arena)
{
    LockSafe::Locker locker(&RootLock);
    int result;
    if (ArenaIsEmpty(arena))
    {
        pArenas[arena - 1]->Dtor(0);
        AllocBookkeeper.Free(pArenas[arena - 1], 0x168);
        pArenas[arena - 1] = 0;
        result = 0;
    }
    else
    {
        result = *(int*)0;
    }
    return result;
}

}}
}   // namespace f4m_1422f3ff0
