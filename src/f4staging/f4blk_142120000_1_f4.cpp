// src/f4staging/f4blk_142120000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>

// @f4 0x142121140
namespace f4m_142121140 {
struct ListNode { ListNode* prev; ListNode* next; };
struct Item {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void Update();
};
struct ItemBase { void* vt; ListNode node; };
struct Timer { char pad[0x28]; void* arg; char pad2[8]; char clock[8]; void FUN_1422f2250(void*); };
inline Item* ToItem(ListNode* n) { return n ? (Item*)((char*)n - 8) : 0; }
struct Locker {
    CRITICAL_SECTION* cs;
    Locker(CRITICAL_SECTION* c) throw() : cs(c) { EnterCriticalSection(cs); }
    ~Locker() throw() { LeaveCriticalSection(cs); }
};
struct Manager {
    char pad[0x88]; ListNode root; CRITICAL_SECTION cs; void* pad3; Timer* timer;
    void FUN_142121140();
};
void FUN_1422f2250(void*, void*);
void Manager::FUN_142121140() {
    Locker lock(&cs);
    FUN_1422f2250(timer->clock, timer->arg);
    for (Item* p = (Item*)root.next; p != ToItem(&root); p = (Item*)((ItemBase*)p)->node.next) p->Update();
}
}   // namespace f4m_142121140

// @f4 0x142121250
namespace f4m_142121250 {
namespace Scaleform
{
namespace MemoryHeap
{
struct RootStats
{
    uint64_t SysMemFootprint;
    uint64_t SysMemUsedSpace;
    uint64_t PageMapFootprint;
    uint64_t PageMapUsedSpace;
    uint64_t BookkeepingFootprint;
    uint64_t BookkeepingUsedSpace;
    uint64_t DebugInfoFootprint;
    uint64_t DebugInfoUsedSpace;
    uint64_t UserDebugFootprint;
    uint64_t UserDebugUsedSpace;
};
}

namespace HeapPT
{
struct AllocEngine
{
};
}

struct CriticalSection
{
    uint64_t opaque[5];
};

extern "C" __declspec(dllimport) void EnterCriticalSection(CriticalSection* section);
extern "C" __declspec(dllimport) void LeaveCriticalSection(CriticalSection* section);

struct ScopedLock
{
    CriticalSection* section;

    ScopedLock(CriticalSection* s) : section(s) { EnterCriticalSection(section); }
    ~ScopedLock() { LeaveCriticalSection(section); }
};

struct DebugNode
{
    void** vfptr;
    uint64_t marker;
    DebugNode* next;
};

uint64_t FUN_1422f4f70(HeapPT::AllocEngine* engine);
uint64_t FUN_1422f50d0(HeapPT::AllocEngine* engine);

struct MemoryHeapPT
{
    virtual void getUserDebugStats(MemoryHeap::RootStats* stats) const;

    uint64_t pad08[6];
    uint32_t flags;
    uint32_t pad3c;
    uint64_t pad40[8];
    uint64_t endSentinel;
    uint64_t marker;
    DebugNode* head;
    CriticalSection criticalSection;
    uint64_t padC0;
    HeapPT::AllocEngine* engine;
};
}

void Scaleform::MemoryHeapPT::getUserDebugStats(MemoryHeap::RootStats* stats) const // src: PC_PDB_2019 0x142121250
{
    Scaleform::ScopedLock lock(&const_cast<MemoryHeapPT*>(this)->criticalSection);

    if (this->flags & 0x1000)
    {
        stats->UserDebugFootprint += FUN_1422f4f70(this->engine);
        stats->UserDebugUsedSpace += FUN_1422f50d0(this->engine);
    }

    Scaleform::DebugNode* node = this->head;
    uint64_t* endMark = &const_cast<MemoryHeapPT*>(this)->marker;
    while (node != (endMark ? reinterpret_cast<Scaleform::DebugNode*>(endMark - 1) : nullptr))
    {
        typedef void (*AddStatsFn)(Scaleform::DebugNode*, MemoryHeap::RootStats*);
        reinterpret_cast<AddStatsFn>(node->vfptr[34])(node, stats);
        node = node->next;
    }
}
}   // namespace f4m_142121250

// @f4 0x142121370
namespace f4m_142121370 {
// src: Scaleform GFx 4.3.28, Src/Kernel/HeapPT/HeapPT_MemoryHeap.cpp, MemoryHeapPT::releaseCachedMem
// src: PC_PDB_2019 0x142121370
// Scaleform GFx is copyright Autodesk and used under the library's licence; see its LICENSE.

struct CRITICAL_SECTION {
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned __int64 SpinCount;
};
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION*);

namespace Scaleform {

class Lock {
public:
    CRITICAL_SECTION cs;
    void DoLock() { EnterCriticalSection(&cs); }
    void Unlock() { LeaveCriticalSection(&cs); }

    class Locker {
    public:
        Lock* pLock;
        Locker(Lock* plock) : pLock(plock) { pLock->DoLock(); }
        ~Locker() { pLock->Unlock(); }
    };
};

template<class T> struct ListNode {
    T* pPrev;
    T* pNext;
};

template<class T, class B = T> class List {
public:
    ListNode<B> Root;
    T* GetFirst() const { return (T*)Root.pNext; }
    T* GetNext(const T* p) const { return (T*)p->pNext; }
    bool IsNull(const T* p) const { return (p == (const T*)&Root); }
};

class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    virtual ~MemoryHeap() {}
    virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08();
    virtual void v09(); virtual void v10(); virtual void v11(); virtual void v12();
    virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16();
    virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20();
    virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28();
    virtual void v29(); virtual void v30();
    virtual void releaseCachedMem();

    char                  pre[0x70];
    List<MemoryHeap>      ChildHeaps;
    Lock                  HeapLock;
    char                  post[0x8];
};

namespace HeapPT {
class AllocEngine {
public:
    void ReleaseCachedMem();
};
}

class MemoryHeapPT : public MemoryHeap
{
public:
    virtual void releaseCachedMem();
    HeapPT::AllocEngine*  pEngine;
};

void MemoryHeapPT::releaseCachedMem()
{
    Lock::Locker locker(&HeapLock);
    MemoryHeap* heap = ChildHeaps.GetFirst();
    while(!ChildHeaps.IsNull(heap))
    {
        heap->releaseCachedMem();
        heap = heap->pNext;
    }
    pEngine->ReleaseCachedMem();
}

}
}   // namespace f4m_142121370
