// src/f4staging/f4blk_142030000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14203a0b0
namespace f4m_14203a0b0 {
struct CriticalSection
{
    void* debugInfo;
    long lockCount;
    long recursionCount;
    void* owningThread;
    void* lockSemaphore;
    uintptr_t spinCount;
};

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CriticalSection* lock);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CriticalSection* lock);

struct LockScope
{
    CriticalSection* lock;

    void Enter(CriticalSection* section)
    {
        lock = section;
        EnterCriticalSection(lock);
    }

    void Leave()
    {
        LeaveCriticalSection(lock);
    }
};

struct SharedObject;

struct SharedState
{
    unsigned char stateBeforeObject[0x238];
    SharedObject* object;
};

struct LockedState
{
    unsigned char stateBeforeLock[0x98];
    CriticalSection lock;
    uint64_t stateAfterLock;
    SharedState* sharedState;

    SharedObject* FUN_14203a0b0();
};

SharedObject* LockedState::FUN_14203a0b0()
{
    LockScope scope;
    scope.Enter(&lock);
    SharedObject* object = sharedState->object;
    scope.Leave();
    return object;
}
}   // namespace f4m_14203a0b0

// @f4 0x14203a300
namespace f4m_14203a300 {
// Scaleform::MemoryHeapMH::Release()
// src: PC_PDB_2019 0x14203a300 (Scaleform/Kernel/HeapMH/HeapMH_MemoryHeap.cpp)
// Drops a reference under the parent's heap lock and the root lock; the last one destroys the heap, unlinks it
// from the parent's child list and hands it back to the root, then releases the parent.

struct RTL_CRITICAL_SECTION
{
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned __int64 SpinCount;
};

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(RTL_CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(RTL_CRITICAL_SECTION* lpCriticalSection);

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    // src: Scaleform SDK (Lock over a critical section, with a scoped Locker)
    class Lock
    {
    public:
        void DoLock() { EnterCriticalSection(&cs); }
        void Unlock() { LeaveCriticalSection(&cs); }

        class Locker
        {
        public:
            Locker(Lock* lock) : pLock(lock) { pLock->DoLock(); }
            ~Locker() { pLock->Unlock(); }

            Lock* pLock;
        };

        RTL_CRITICAL_SECTION cs;
    };

    // src: Scaleform SDK (MemoryHeap)
    class MemoryHeap
    {
    public:
        // src: Scaleform SDK (MemoryHeap::HeapDesc)
        struct HeapDesc
        {
            unsigned Flags;      // 38
            UPInt MinAlign;      // 40
            UPInt Granularity;   // 48
            UPInt Reserve;       // 50
            UPInt Threshold;     // 58
            UPInt Limit;         // 60
            UPInt HeapId;        // 68
            UPInt Arena;         // 70
        };

        // src: Scaleform SDK (MemoryHeap::HeapInfo)
        struct HeapInfo
        {
            HeapDesc Desc;          // 38
            MemoryHeap* pParent;    // 78
            char* pName;            // 80
        };

        virtual ~MemoryHeap() throw();
        virtual void CreateArena() throw();
        virtual void DestroyArena() throw();
        virtual bool ArenaIsEmpty() throw();
        virtual MemoryHeap* CreateHeap() throw();
        virtual void SetLimitHandler() throw();
        virtual void SetLimit() throw();
        virtual void AddRef() throw();
        virtual void Release() throw();
        virtual void* Alloc(UPInt size, const void* info) throw();
        virtual void* Alloc(UPInt size, UPInt align, const void* info) throw();
        virtual void* Realloc(void* oldPtr, UPInt newSize) throw();
        virtual void Free(void* ptr) throw();
        virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const void* info) throw();
        virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, UPInt align, const void* info) throw();
        virtual MemoryHeap* GetAllocHeap(const void* thisPtr) throw();
        virtual UPInt GetUsableSize(const void* ptr) throw();
        virtual void* AllocSysDirect(UPInt size) throw();
        virtual void FreeSysDirect(void* ptr, UPInt size) throw();
        virtual bool GetStats(void* bag) throw();
        virtual UPInt GetFootprint() const throw();
        virtual UPInt GetTotalFootprint() const throw();
        virtual UPInt GetUsedSpace() const throw();
        virtual UPInt GetTotalUsedSpace() const throw();
        virtual void GetRootStats(void* stats) throw();
        virtual void VisitMem(void* visitor, unsigned flags) throw();
        virtual void VisitRootSegments(void* visitor) throw();
        virtual void VisitHeapSegments(void* visitor) const throw();
        virtual void SetTracer(void* tracer) throw();
        virtual void ultimateCheck() throw();
        virtual void releaseCachedMem() throw();
        virtual bool dumpMemoryLeaks() throw();
        virtual void destroyItself() throw();

        // ListNode<MemoryHeap>
        void RemoveNode()
        {
            pPrev->pNext = pNext;
            pNext->pPrev = pPrev;
        }

        MemoryHeap* pPrev;          // 08
        MemoryHeap* pNext;          // 10
        UPInt SelfSize;             // 18
        volatile unsigned RefCount; // 20
        UPInt OwnerThreadId;        // 28
        void* pAutoRelease;         // 30
        HeapInfo Info;              // 38
        MemoryHeap* pChildPrev;     // 88 ChildHeaps root
        MemoryHeap* pChildNext;     // 90
        Lock HeapLock;              // 98
    };

    class MemoryHeapMH;

namespace HeapMH
{
    // src: Scaleform SDK (RootMH, reduced)
    class RootMH
    {
    public:
        Lock* GetLock() { return &RootLock; }
        void DestroyHeap(MemoryHeapMH* heap) throw();

        void* pSysAlloc;    // 00
        Lock RootLock;      // 08
    };
}

    // src: PC_PDB_2019 (MemoryHeapMH)
    class MemoryHeapMH : public MemoryHeap
    {
    public:
        virtual void Release() throw();

        void* pEngine;        // c8
        void* pDebugStorage;  // d0
    };
}

extern Scaleform::HeapMH::RootMH* DAT_14657c2a0;   // Scaleform::HeapMH::GlobalRootMH

namespace Scaleform
{
    void MemoryHeapMH::Release()
    {
        MemoryHeap* parent = Info.pParent;
        if (parent)
        {
            {
                Lock::Locker parentLock(&parent->HeapLock);
                Lock::Locker rootLock(DAT_14657c2a0->GetLock());
                if (--RefCount == 0)
                {
                    destroyItself();
                    RemoveNode();
                    DAT_14657c2a0->DestroyHeap(this);
                }
                else
                {
                    parent = 0;
                }
            }
            if (parent)
                parent->Release();
        }
        else
        {
            Lock::Locker rootLock(DAT_14657c2a0->GetLock());
            --RefCount;
        }
    }
}
}   // namespace f4m_14203a300

// @f4 0x14203a4a0
namespace f4m_14203a4a0 {
// src: Scaleform GFx 4.3.28, Src/Kernel/HeapMH/HeapMH_MemoryHeap.cpp, MemoryHeapMH::SetLimit
// src: PC_PDB_2019 0x14203a4a0
namespace Scaleform {

typedef unsigned __int64 UPInt;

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

class Lock {
public:
    CRITICAL_SECTION cs;
    void DoLock() { EnterCriticalSection(&cs); }
    void Unlock() { LeaveCriticalSection(&cs); }
    class Locker {
    public:
        Lock* pLock;
        inline Locker(Lock* plock) { pLock = plock; pLock->DoLock(); }
        inline ~Locker() { pLock->Unlock(); }
    };
};

namespace HeapMH {

class AllocEngineMH
{
public:
    UPInt SetLimit(UPInt lim)  { return Limit = lim; }
    UPInt GetFootprint() const { return Footprint; }
private:
    char  pad0[0x230];
    UPInt Footprint;
    char  pad1[8];
    UPInt Limit;
};

}

class MemoryHeap
{
public:
    virtual ~MemoryHeap() {}
};

class MemoryHeapMH : public MemoryHeap
{
public:
    virtual void SetLimit(UPInt newLimit);
private:
    char                        pad0[0x58];
    struct { struct { UPInt Limit; } Desc; } Info;
    char                        pad1[0x30];
    Lock                        HeapLock;
    char                        pad2[8];
    HeapMH::AllocEngineMH*      pEngine;
};

void MemoryHeapMH::SetLimit(UPInt newLimit)
{
    Lock::Locker locker(&HeapLock);
    if (newLimit < Info.Desc.Limit)
    {
        if (newLimit < pEngine->GetFootprint())
            newLimit = pEngine->GetFootprint();
    }
    Info.Desc.Limit = pEngine->SetLimit(newLimit);
}

}
}   // namespace f4m_14203a4a0

// @f4 0x14203a520
namespace f4m_14203a520 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(struct _RTL_CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(struct _RTL_CRITICAL_SECTION* lpCriticalSection);

struct _RTL_CRITICAL_SECTION
{
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned __int64 SpinCount;
};

namespace Scaleform
{
// Scaleform's critical-section lock and its scoped locker.
class Lock
{
public:
    void DoLock() { EnterCriticalSection(&cs); }
    void Unlock() { LeaveCriticalSection(&cs); }

    class Locker
    {
    public:
        Lock* pLock;
        Locker(Lock* plock)
        {
            pLock = plock;
            pLock->DoLock();
        }
        ~Locker() { pLock->Unlock(); }
    };

private:
    _RTL_CRITICAL_SECTION cs;
};

namespace HeapMH
{
class AllocEngineMH
{
public:
    void SetLimitHandler(void* handler) { *(void**)((char*)this + 0x248) = handler; }   // pLimHandler at +0x248
};
}

class MemoryHeap
{
public:
    struct LimitHandler;

    virtual void SetLimitHandler(LimitHandler* handler);
};

// src: PC_PDB_2019 (HeapLock at +0x98, pEngine at +0xc8)
class MemoryHeapMH : public MemoryHeap
{
public:
    virtual void SetLimitHandler(LimitHandler* handler);

private:
    Lock& GetHeapLock() { return *(Lock*)((char*)this + 0x98); }
    HeapMH::AllocEngineMH* GetEngine() const { return *(HeapMH::AllocEngineMH* const*)((const char*)this + 0xc8); }
};

// src: PC_PDB_2019 0x14203a520
void MemoryHeapMH::SetLimitHandler(LimitHandler* handler)
{
    Lock::Locker lock(&GetHeapLock());
    GetEngine()->SetLimitHandler(handler);
}
}
}   // namespace f4m_14203a520

// @f4 0x14203a570
namespace f4m_14203a570 {
// Does nothing (an empty override or callback).
void FUN_14203a570()
{
}
}   // namespace f4m_14203a570

// @f4 0x14203a580
namespace f4m_14203a580 {
extern void (*DAT_142c17530)(void);

void FUN_14203a580(void)
{
    DAT_142c17530();
    return;
}
}   // namespace f4m_14203a580

// @f4 0x14203a590
namespace f4m_14203a590 {
extern void (*DAT_142c17530)(void);

void FUN_14203a590(void)
{
    DAT_142c17530();
    return;
}
}   // namespace f4m_14203a590

// @f4 0x14203a5a0
namespace f4m_14203a5a0 {
// Does nothing (an empty override or callback).
void FUN_14203a5a0()
{
}
}   // namespace f4m_14203a5a0

// @f4 0x14203a5b0
namespace f4m_14203a5b0 {
// Does nothing (an empty override or callback).
void FUN_14203a5b0()
{
}
}   // namespace f4m_14203a5b0

// @f4 0x14203a5c0
namespace f4m_14203a5c0 {
// Does nothing (an empty override or callback).
void FUN_14203a5c0()
{
}
}   // namespace f4m_14203a5c0

// @f4 0x14203a5d0
namespace f4m_14203a5d0 {
void FUN_14211ed40(void* target, void* first, void* second, void* scratch, bool flag);

// Calls FUN_14211ed40 on the object's target (+0xC8) with its fourth and fifth arguments, a scratch buffer and the flag.
void FUN_14203a5d0(const char* object, void* unused1, void* unused2, void* first, void* second, void* unused3, bool flag)
{
    char scratch[0x20];
    FUN_14211ed40(*reinterpret_cast<void* const*>(object + 0xC8), first, second, scratch, flag);
}
}   // namespace f4m_14203a5d0

// @f4 0x14203a610
namespace f4m_14203a610 {
// Forwards a request to the record's handler.  src: traced callee
extern "C" void FUN_14211ee60(void* handler, void* request, void* storage, uint8_t flag);

// The object that owns the handler at +0xc8.  src: reasoned name
struct RequestOwner {
    char pad00[0xc8];
    void* handler;   // +0x0c8
};

// Runs one request through the owner's handler, passing a scratch buffer.
// src: reasoned name
void FUN_14203a610(RequestOwner* self, void* arg2, void* arg3, void* request,
                   void* unused, uint8_t flag)
{
    char storage[0x20];
    FUN_14211ee60(self->handler, request, storage, flag);
}
}   // namespace f4m_14203a610

// @f4 0x14203a640
namespace f4m_14203a640 {
void FUN_14211ed40(void* target, void* first, void* second, void* scratch, bool flag);

// Calls FUN_14211ed40 on the object's target (+0xC8) with the two arguments, a scratch buffer and the flag.
void FUN_14203a640(const char* object, void* first, void* second, void* unused, bool flag)
{
    char scratch[0x20];
    FUN_14211ed40(*reinterpret_cast<void* const*>(object + 0xC8), first, second, scratch, flag);
}
}   // namespace f4m_14203a640

// @f4 0x14203a670
namespace f4m_14203a670 {
void FUN_14211ee60(void* target, void* argument, void* scratch);

// Calls FUN_14211ee60 on the object's target (+0xC8) with the argument and a scratch buffer on the stack.
void FUN_14203a670(const char* object, void* argument)
{
    char scratch[0x20];
    FUN_14211ee60(*reinterpret_cast<void* const*>(object + 0xC8), argument, scratch);
}
}   // namespace f4m_14203a670

// @f4 0x14203a690
namespace f4m_14203a690 {
// Does nothing (an empty override or callback).
void FUN_14203a690()
{
}
}   // namespace f4m_14203a690

// @f4 0x14203a6a0
namespace f4m_14203a6a0 {
class ListNode;

struct ListLink {
    ListNode* prev;
    ListNode* next;
};

class NodeBase {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v1a();
    virtual void v1b();
    virtual void v1c();
    virtual void Release();
};

class ListNode : public NodeBase, public ListLink {
};

struct NodeManager;
extern NodeManager* DAT_14657c2a0;
struct NodeOwner;
void FUN_14211e6c0(NodeManager* manager, NodeOwner* owner);

struct NodeOwner {
    void FUN_14203a6a0();

    uint8_t unk00[0x88];
    ListLink nodes;
};

// Releases every node, then unregisters.
void NodeOwner::FUN_14203a6a0() {
    ListNode* node = nodes.next;
    ListLink* sentinel = &nodes;
    while (node != static_cast<ListNode*>(sentinel)) {
        ListNode* next = node->next;
        node->Release();
        node = next;
    }
    FUN_14211e6c0(DAT_14657c2a0, this);
}
}   // namespace f4m_14203a6a0

// @f4 0x14203a710
namespace f4m_14203a710 {
// Always false (a trivial override).
bool FUN_14203a710()
{
    return false;
}
}   // namespace f4m_14203a710

// @f4 0x14203a890
namespace f4m_14203a890 {
extern unsigned char DAT_146577430[];
extern void* DAT_14657c2a0;
void* FUN_142039890(void*);
void FUN_14211e3b0(void*, void*);

bool FUN_14203a890(void* apArg1, void* apArg2)
{
    if (DAT_14657c2a0 == 0)
    {
        FUN_14211e3b0(DAT_146577430, apArg1);
    }
    return (FUN_142039890(apArg2) != 0);
}
}   // namespace f4m_14203a890

// @f4 0x14203a8d0
namespace f4m_14203a8d0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform {

namespace HeapMH {

struct NodeMH;

struct PageInfoMH
{
    uint8_t unknown000[0x20];
};

class AllocEngineMH
{
public:
    void* ReallocInNode(NodeMH* node, void* oldPtr, uint64_t newSize, PageInfoMH* pageInfo, bool canMove);
};

}

class MemoryHeapMH
{
public:
    uint8_t unknown000[0xc8];
    Scaleform::HeapMH::AllocEngineMH* allocator;
};

}

void* FUN_14203a8d0(Scaleform::MemoryHeapMH* object, Scaleform::HeapMH::NodeMH* node, void* oldPtr, uint64_t newSize, bool canMove)
{
    Scaleform::HeapMH::PageInfoMH pageInfo;
    return object->allocator->ReallocInNode(node, oldPtr, newSize, &pageInfo, canMove);
}
}   // namespace f4m_14203a8d0

// @f4 0x14203a9e0
namespace f4m_14203a9e0 {
// Empty stub: returns immediately without touching any state.
void FUN_14203a9e0() {
}
}   // namespace f4m_14203a9e0

// @f4 0x14203a9f0
namespace f4m_14203a9f0 {
extern void* DAT_14657c2a0;

bool FUN_14203a3f0();
void FUN_14211e430(void* ptr);

bool FUN_14203a9f0()
{
    bool result = FUN_14203a3f0();
    void* ptr = DAT_14657c2a0;
    if (ptr != 0) {
        FUN_14211e430(ptr);
        DAT_14657c2a0 = 0;
    }
    return result;
}
}   // namespace f4m_14203a9f0

// @f4 0x14203aa30
namespace f4m_14203aa30 {
// Empty stub: returns immediately without touching any state.
void FUN_14203aa30() {
}
}   // namespace f4m_14203aa30

// @f4 0x14203aa40
namespace f4m_14203aa40 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142eb8f08[];

Object* FUN_14203aa40(Object* apArg1)
{
    apArg1->m0 = DAT_142eb8f08;
    return apArg1;
}
}   // namespace f4m_14203aa40

// @f4 0x14203aa50
namespace f4m_14203aa50 {
extern uint8_t DAT_142eae470[];
extern void FUN_14203abe0(uint64_t, uint64_t, uint64_t);
extern uint64_t FUN_1421214a0(uint64_t, uint64_t);

uint64_t * FUN_14203aa50(uint64_t *argument1,int64_t argument2,uint64_t argument3,int64_t argument4, uint64_t argument5,int64_t argument6,uint64_t argument7,int64_t argument8, uint64_t argument9)
{
  uint64_t value1;

  argument1[1] = 0x1000;
  *argument1 = reinterpret_cast<uint64_t>(DAT_142eae470);
  value1 = 0;
  argument1[2] = 0;
  argument1[3] = 0;
  argument1[0x2c] = 0;
  if (argument1 + 4 != (uint64_t *)0x0) {
    value1 = FUN_1421214a0((uint64_t)(argument1 + 4), (uint64_t)(0x1000));
  }
  argument1[3] = value1;
  if (argument2 != 0) {
    FUN_14203abe0((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(argument3));
  }
  if (argument4 != 0) {
    FUN_14203abe0((uint64_t)(argument1), (uint64_t)(argument4), (uint64_t)(argument5));
  }
  if (argument6 != 0) {
    FUN_14203abe0((uint64_t)(argument1), (uint64_t)(argument6), (uint64_t)(argument7));
  }
  if (argument8 != 0) {
    FUN_14203abe0((uint64_t)(argument1), (uint64_t)(argument8), (uint64_t)(argument9));
  }
  return argument1;
}
}   // namespace f4m_14203aa50

// @f4 0x14203ab20
namespace f4m_14203ab20 {
extern void* DAT_142eae470;

void* FUN_1421214a0(void* child);

struct Object_14203ab20 {
    void* vftable;           
    void* unk08;             
    void* unk10;             
    void* unk18;             
    void* unk20;             
    void* unk28;             
    uint8_t unk30[0x130];    
    void* unk160;            
};

Object_14203ab20* FUN_14203ab20(Object_14203ab20* self, void* arg)
{
    self->unk08 = arg;
    self->vftable = &DAT_142eae470;
    void* result = 0;
    uintptr_t child = (uintptr_t)self;
    child += 0x20;
    self->unk10 = 0;
    self->unk18 = 0;
    self->unk160 = 0;
    if (child)
        result = FUN_1421214a0((void*)child);
    self->unk18 = result;
    return self;
}
}   // namespace f4m_14203ab20

// @f4 0x14203ab80
namespace f4m_14203ab80 {
void FUN_140003110(void *object);

extern void *DAT_142c54c78;

struct UnkObject {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
UnkObject *FUN_14203ab80(UnkObject *object, unsigned char flags)
{
    object->vftable = &DAT_142c54c78;
    if (flags & 1)
        FUN_140003110(object);
    return object;
}
}   // namespace f4m_14203ab80

// @f4 0x14203abb0
namespace f4m_14203abb0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142c54c78[];
void FUN_140003110(Object*, unsigned char);

void* FUN_14203abb0(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142c54c78;
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_14203abb0

// @f4 0x14203abe0
namespace f4m_14203abe0 {
namespace Scaleform {

class SysAllocPaged {
public:
    virtual ~SysAllocPaged() {}
};

namespace HeapPT {
    struct TreeSeg {
        unsigned __int64 dummy[4];
        void* Buffer;
        unsigned __int64 Size;
        unsigned __int64 UseCount;
        unsigned __int64 pad;
    };

    class AllocLite {
    public:
        void InitSegment(TreeSeg* seg);
    };
}

class SysAllocStatic : public SysAllocPaged {
public:
    enum { MaxSegments = 4 };

    // src: PC_PDB_2019 0x14203abe0
    void AddMemSegment(void* mem, unsigned __int64 size);

    unsigned __int64 MinSize;
    unsigned __int64 NumSegments;
    HeapPT::AllocLite* pAllocator;
    unsigned __int64 PrivateData[8];
    unsigned __int64 Segments[MaxSegments][8];
    unsigned __int64 TotalSpace;
};

void SysAllocStatic::AddMemSegment(void* mem, unsigned __int64 size)
{
    unsigned __int64 segMem = ((unsigned __int64)mem + MinSize - 1) & ~(MinSize - 1);
    unsigned __int64 segEnd = ((unsigned __int64)mem + size) & ~(MinSize - 1);
    if (NumSegments < MaxSegments)
    {
        HeapPT::TreeSeg* seg = (HeapPT::TreeSeg*)&Segments[NumSegments];
        seg->Buffer = (void*)segMem;
        seg->Size = segEnd - segMem;
        seg->UseCount = 0;
        TotalSpace += seg->Size;
        pAllocator->InitSegment(seg);
        NumSegments++;
    }
}

}
}   // namespace f4m_14203abe0

// @f4 0x14203ac50
namespace f4m_14203ac50 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

void FUN_142121550(void*, void*, void*, void*);

void FUN_14203ac50(Object* apArg1, void* apArg2, void* apArg3)
{
    __int64 tmp;
    FUN_142121550(apArg1->m18, apArg2, apArg3, &tmp);
}
}   // namespace f4m_14203ac50

// @f4 0x14203ac70
namespace f4m_14203ac70 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_14203ac70();
};

int BGSActionData::FUN_14203ac70() {
    return 0;
}
}   // namespace f4m_14203ac70

// @f4 0x14203ac80
namespace f4m_14203ac80 {
// src: Scaleform GFx 4.3.28, Src/Kernel/HeapPT/HeapPT_SysAllocStatic.cpp, SysAllocStatic::Free
// src: PC_PDB_2019 0x14203ac80

namespace Scaleform {

typedef uint64_t UPInt;
typedef uint8_t UByte;

namespace HeapPT {

struct TreeSeg
{
    TreeSeg*    AddrParent;
    TreeSeg*    AddrChild[2];
    void*       Headers;
    UByte*      Buffer;
    UPInt       Size;
    UPInt       UseCount;
    uint16_t    AlignShift;
    uint16_t    HeadBytes;
};

class AllocLite
{
public:
    void Free(TreeSeg* seg, void* ptr, UPInt size, UPInt alignSize);
};

} // HeapPT

class SysAllocStatic
{
public:
    virtual ~SysAllocStatic();
    virtual bool Free(void* ptr, UPInt size, UPInt alignment);

    UPInt               MinSize;
    UPInt               NumSegments;
    HeapPT::AllocLite*  pAllocator;
    UPInt               PrivateData[8];
    UPInt               Segments[4][8];
    UPInt               TotalSpace;
};

extern "C" void FUN_142121910(HeapPT::AllocLite* allocator, HeapPT::TreeSeg* seg, void* ptr, UPInt size, UPInt alignSize);

bool SysAllocStatic::Free(void* ptr, UPInt size, UPInt alignment)
{
    UPInt i;
    for (i = 0; i < NumSegments; ++i)
    {
        HeapPT::TreeSeg* seg = (HeapPT::TreeSeg*)Segments[i];
        if ((UByte*)ptr >= seg->Buffer &&
            (UByte*)ptr <  seg->Buffer + seg->Size)
        {
            FUN_142121910(pAllocator, seg, ptr, size, alignment);
            return true;
        }
    }
    return false;
}

} // Scaleform
}   // namespace f4m_14203ac80

// @f4 0x14203ad00
namespace f4m_14203ad00 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool FUN_14203ad00()
{
    return false;
}
}   // namespace f4m_14203ad00

// @f4 0x14203ad10
namespace f4m_14203ad10 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_14203ad10();
};

int BGSActionData::FUN_14203ad10() {
    return 0;
}
}   // namespace f4m_14203ad10

// @f4 0x14203ad20
namespace f4m_14203ad20 {
struct Slot_14203ad20
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

struct Container_14203ad20
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t count;      
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    Slot_14203ad20 slots[1];  
};

uint64_t FUN_14203ad20(Container_14203ad20* container)
{
    uint64_t result = ~0ULL;
    uint64_t count = container->count;
    if (count != 0)
    {
        Slot_14203ad20* slot = container->slots;
        do
        {
            if (slot->unk00 < result)
                result = slot->unk00;
            slot = (Slot_14203ad20*)((uint8_t*)slot + 0x40);
        } while (--count);
    }
    return result;
}
}   // namespace f4m_14203ad20

// @f4 0x14203ad60
namespace f4m_14203ad60 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_14203ad60();
};

int BGSActionData::FUN_14203ad60() {
    return 0;
}
}   // namespace f4m_14203ad60

// @f4 0x14203ad70
namespace f4m_14203ad70 {
struct Object;

struct Object
{
    uint8_t pad0[0x160];
    void* m160; // +0x160
};


void* FUN_14203ad70(Object* apArg1)
{
    return apArg1->m160;
}
}   // namespace f4m_14203ad70

// @f4 0x14203ad80
namespace f4m_14203ad80 {
// src: PC_PDB_2019 0x14203ad80
//
// Returns the number of free bytes in the allocator's block granule.

namespace Scaleform {
    namespace HeapPT {
        class AllocLite {
        public:
            unsigned __int64 MinShift;     // +0x00
            unsigned __int64 MinSize;      // +0x08
            unsigned __int64 MinMask;      // +0x10
            void* SizeTree;                // +0x18
            void* AddrTree;                // +0x20
            unsigned __int64 FreeBlocks;   // +0x28

            unsigned __int64 GetFreeBytes() const;
        };
    }
}

unsigned __int64 Scaleform::HeapPT::AllocLite::GetFreeBytes() const
{
    return FreeBlocks << MinShift;
}
}   // namespace f4m_14203ad80

// @f4 0x14203ad90
namespace f4m_14203ad90 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x18];
    Object2* m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

struct Object3
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    uint8_t pad18[0x10];
    unsigned char m28; // +0x28
};


int FUN_14203ad90(Object* apArg1, Object3* apArg2)
{
    void* value = apArg1->m18->m8;
    apArg2->m28 = 1;
    apArg2->m8 = 0;
    apArg2->m10 = 0;
    apArg2->m0 = value;
    return 0;
}
}   // namespace f4m_14203ad90

// @f4 0x14203adb0
namespace f4m_14203adb0 {
class EnchantmentItem;

// src: RTTI ?$ConcreteFormFactory@VEnchantmentItem@@$0BI@ ($0BI@ = 0x18 = 24).
// The factory is polymorphic, so the vtable pointer occupies offset 0 and the
// form it hands out lives in the pointer at offset 8.
template <class T, int FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory();
    virtual void *FUN_14203adb0();

    void *form;
};

void *ConcreteFormFactory<EnchantmentItem, 24>::FUN_14203adb0()
{
    return form;
}
}   // namespace f4m_14203adb0

// @f4 0x14203adc0
namespace f4m_14203adc0 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_14203adc0();
};

int BGSActionData::FUN_14203adc0() {
    return 0;
}
}   // namespace f4m_14203adc0

// @f4 0x14203add0
namespace f4m_14203add0 {
// src: PC_PDB_2019 0x14203add0
namespace Scaleform
{

namespace HeapPT
{
// One aligned block of system memory the static allocator hands out.
struct TreeSeg
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 Size;      // 0x28
    unsigned __int64 unk30;
    unsigned __int64 unk38;
};
} // namespace HeapPT

class SysAllocStatic
{
public:
    virtual unsigned __int64 GetSize() const;

private:
    unsigned __int64       MinSize;          // 0x08
    unsigned __int64       NumSegments;      // 0x10
    void*                  pAllocator;       // 0x18
    unsigned __int64       PrivateData[8];   // 0x20
    HeapPT::TreeSeg        Segments[4];      // 0x60
    unsigned __int64       TotalSpace;       // 0x160
};

// Total size of the memory the active segments cover.
unsigned __int64 SysAllocStatic::GetSize() const
{
    unsigned __int64 i;
    unsigned __int64 s = 0;

    for (i = 0; i < NumSegments; ++i)
    {
        s += Segments[i].Size;
    }
    return s;
}

} // namespace Scaleform
}   // namespace f4m_14203add0

// @f4 0x14203ae40
namespace f4m_14203ae40 {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int FUN_14203ae40();
};

int BGSActionData::FUN_14203ae40() {
    return 0;
}
}   // namespace f4m_14203ae40

// @f4 0x14203ae50
namespace f4m_14203ae50 {
struct UnkInner_14203ae50
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct UnkObject_14203ae50
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    UnkInner_14203ae50* unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
};

uint64_t FUN_14203ae50(UnkObject_14203ae50* obj)
{
    UnkInner_14203ae50* inner = obj->unk18;
    uint64_t shift = inner->unk00;
    uint64_t amount = inner->unk28;
    return obj->unk160 - (amount << shift);
}
}   // namespace f4m_14203ae50

// @f4 0x14203ae70
namespace f4m_14203ae70 {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool FUN_14203ae70()
{
    return false;
}
}   // namespace f4m_14203ae70

// @f4 0x14203ae80
namespace f4m_14203ae80 {
namespace Scaleform
{
namespace HeapPT
{
struct TreeSeg;

class AllocLite
{
public:
    enum ReallocResult { Realloc_Failed, Realloc_Ok, Realloc_Moved };
    ReallocResult ReallocInPlace(TreeSeg* seg, void* oldPtr, unsigned __int64 oldSize, unsigned __int64 newSize, unsigned __int64 alignment);
};
}

class SysAllocPaged
{
public:
    virtual void Slot0();
};

class SysAllocStatic : public SysAllocPaged
{
public:
    struct Segment
    {
        char TreeSegHdr[0x20];
        unsigned __int64 Start;
        unsigned __int64 Size;
        char Extra[0x10];
    };

    virtual bool ReallocInPlace(void* oldPtr, unsigned __int64 oldSize, unsigned __int64 newSize, unsigned __int64 alignment);

    unsigned __int64 MinSize;           // 0x08
    unsigned __int64 NumSegments;       // 0x10
    HeapPT::AllocLite* pAllocator;      // 0x18
    unsigned __int64 PrivateData[8];    // 0x20
    Segment Segments[4];                // 0x60
    unsigned __int64 TotalSpace;        // 0x160
};

// src: PC_PDB_2019 0x14203ae80
bool SysAllocStatic::ReallocInPlace(void* oldPtr, unsigned __int64 oldSize, unsigned __int64 newSize, unsigned __int64 alignment)
{
    for (unsigned __int64 i = 0; i < NumSegments; ++i)
    {
        Segment& seg = Segments[i];
        if ((unsigned __int64)oldPtr >= seg.Start && (unsigned __int64)oldPtr < seg.Start + seg.Size)
            return pAllocator->ReallocInPlace((HeapPT::TreeSeg*)&seg, oldPtr, oldSize, newSize, alignment) < HeapPT::AllocLite::Realloc_Moved;
    }
    return false;
}
}
}   // namespace f4m_14203ae80

// @f4 0x14203af20
namespace f4m_14203af20 {
// Empty stub: returns immediately without touching any state.
void FUN_14203af20() {
}
}   // namespace f4m_14203af20

// @f4 0x14203af30
namespace f4m_14203af30 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

void FUN_142122230(void*, void*, int);

void FUN_14203af30(Object* apArg1, void* apArg2)
{
    FUN_142122230(apArg1->m18, apArg2, 1);
}
}   // namespace f4m_14203af30

// @f4 0x14203af40
namespace f4m_14203af40 {
// Empty stub: returns immediately without touching any state.
void FUN_14203af40() {
}
}   // namespace f4m_14203af40

// @f4 0x14203af50
namespace f4m_14203af50 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};

void FUN_14203d280(Object*, void*, void*);

void* FUN_14203af50(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    FUN_14203d280(apArg1, apArg2->m0, apArg2->m8);
    return apArg1;
}
}   // namespace f4m_14203af50

// @f4 0x14203afa0
namespace f4m_14203afa0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};

struct Object2
{
    void* m0; // +0x0
    void* m8; // +0x8
};

void FUN_14203d280(Object*, void*, void*);

void* FUN_14203afa0(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    FUN_14203d280(apArg1, apArg2->m0, apArg2->m8);
    return apArg1;
}
}   // namespace f4m_14203afa0
