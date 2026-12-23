// src/f4staging/f4blk_142140000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x142141350
namespace f4m_142141350 {
namespace Scaleform {
namespace Render {
namespace ContextImpl {
class Context;
class Entry;
class EntryTable;
}
}
}
namespace Scaleform {
namespace Render {
namespace ContextImpl {
class Context {
    friend class Scaleform::Render::ContextImpl::Entry;
private:
    void clearRTHandle(Scaleform::Render::ContextImpl::Entry *);
};
class Entry {
protected:
    void destroyHelper();
};
class EntryTable {
public:
    void FreeEntry(Scaleform::Render::ContextImpl::Entry *);
};
}
}
}

extern int64_t * DAT_146577eb0;

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(uint8_t *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(uint8_t *);

inline bool bit_31(uint32_t f) { return (f >> 31) & 1; }

struct CriticalSectionGuard {
    uint8_t *section;
    CriticalSectionGuard(uint8_t *aSection) : section(aSection) { EnterCriticalSection(section); }
    ~CriticalSectionGuard() { LeaveCriticalSection(section); }
};

// src: PC_PDB_2019 0x142141350
void Scaleform::Render::ContextImpl::Entry::destroyHelper()
{
    uint8_t *self = (uint8_t *)this;
    uint64_t *v1;
    int64_t v2;
    uint64_t *v3;
    int64_t v4;
    int64_t *v5;
    uint64_t v6;

    v3 = *(uint64_t **)self;
    v6 = (uint64_t)self & 0xfffffffffffff000;
    v4 = *(int64_t *)(v6 + 0x18);
    v2 = ((int64_t)(self + (-0x38 - v6)) / 0x38 & 0xffffffffU) * 8 + 0x28;
    v5 = *(int64_t **)(v2 + *(int64_t *)(v6 + 0x20));
    (*(void (**)(int64_t *))(*v5 + 0x18))(v5);
    if (*(int64_t *)(self + 0x28) != 0) {
        *(uint64_t *)(*(int64_t *)(self + 0x28) + 8) = *(uint64_t *)(self + 0x30);
        **(uint64_t **)(self + 0x30) = *(uint64_t *)(self + 0x28);
        *(uint64_t *)(self + 0x30) = 0;
        *(uint64_t *)(self + 0x28) = 0;
    }
    if (v3 != (uint64_t *)0x0) {
        (*(void (**)(int64_t *))(*v5 + 0x20))(v5);
        if (bit_31(*(uint32_t *)(v3 + 1))) {
            if (((uint8_t)self[0x10] & 1) != 0) {
                CriticalSectionGuard guard((uint8_t *)(*(int64_t *)(*(int64_t *)(v4 + 0x10) + 0x70) + 0x10));
                ((Scaleform::Render::ContextImpl::Context *)(*(uint8_t **)(v4 + 0x10)))->clearRTHandle((Scaleform::Render::ContextImpl::Entry *)(self));
            }
            (*(void (**)(int64_t *, int64_t *))(*DAT_146577eb0 + 0x60))(DAT_146577eb0,v5);
            ((Scaleform::Render::ContextImpl::EntryTable *)((uint8_t *)(*(int64_t *)(v4 + 0x10) + 0x10)))->FreeEntry((Scaleform::Render::ContextImpl::Entry *)(self));
        }
        else {
            v5 = (int64_t *)(v4 + 0x50);
            v1 = (uint64_t *)(v2 + *(int64_t *)(v6 + 0x20));
            *v1 = *v1 | 1;
            v2 = *v5;
            *(int64_t **)(self + 8) = v5;
            *(int64_t *)self = v2;
            *(uint8_t **)(*v5 + 8) = self;
            *v5 = (int64_t)self;
        }
        *v3 = 0;
        v3[1] = *(uint64_t *)(v4 + 0x38);
        *(uint64_t **)(v4 + 0x38) = v3;
    }
    else {
        v5 = (int64_t *)(v4 + 0x50);
        v1 = (uint64_t *)(v2 + *(int64_t *)(v6 + 0x20));
        *v1 = *v1 | 1;
        v2 = *v5;
        *(int64_t **)(self + 8) = v5;
        *(int64_t *)self = v2;
        *(uint8_t **)(*v5 + 8) = self;
        *v5 = (int64_t)self;
    }
    return;
}
}   // namespace f4m_142141350

// @f4 0x142141b50
namespace f4m_142141b50 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Context.cpp, Context::nextCapture_LockScope
// src: PC_PDB_2019 0x142141b50
// Note: volatile is copied from the library's own declaration: ShutdownRequested (Render/Render_Context.h:841).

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

typedef unsigned __int64 UPInt;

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
    void PushBack(T* p)
    {
        p->pPrev = Root.pPrev;
        p->pNext = (T*)&Root;
        Root.pPrev->pNext = p;
        Root.pPrev = p;
    }
};

class MemoryHeap {
public:
    virtual void* v00();
    virtual void* v01();
    virtual void* v02();
    virtual void* v03();
    virtual void* v04();
    virtual void* v05();
    virtual void* v06();
    virtual void* v07();
    virtual void* v08();
    virtual void* v09();
    virtual void* Alloc(unsigned __int64 size, void* info);
};

class GlobalHeap {
public:
    virtual void* v00();
    virtual void* v01();
    virtual void* v02();
    virtual void* v03();
    virtual void* v04();
    virtual void* v05();
    virtual void* v06();
    virtual void* v07();
    virtual void* v08();
    virtual void* v09();
    virtual void* v0a();
    virtual void* v0b();
    virtual void Free(void* p);
};

namespace Render {
namespace ContextImpl {

class Context;
class Entry;
class EntryData;
struct SnapshotPage;
struct EntryPage;
class Snapshot;
class RenderNotify;

}}}

extern Scaleform::GlobalHeap* DAT_146577eb0;

namespace Scaleform { namespace Render { namespace ContextImpl {

class EntryData {
public:
    virtual void v00();
    virtual void v01();
    virtual void CopyTo(void* pdest) const;
};

class EntryChange;

class Entry {
public:
    EntryChange* pChange;
    UPInt RefCount;
    EntryData* pNative;
    void* pRenderer;
    Entry* pParent;
    void* PNode[2];

    EntryChange* GetChange() const { return pChange; }
    void SetChange(EntryChange* p) { pChange = p; }
    EntryData* GetNative() const { return (EntryData*)(((UPInt)pNative) & ~UPInt(1)); }
};

class EntryChange {
public:
    Entry* pNode;
    unsigned ChangeBits;
    bool IsNewNode() const { return (ChangeBits & 0x80000000u) != 0; }
};

enum { PageEntryCount = 72 };

struct SnapshotPage : public ListNode<SnapshotPage> {
    EntryPage* pEntryPage;
    SnapshotPage* pOlderSnapshotPage;
    SnapshotPage* pNewerSnapshotPage;
    EntryData* pData[PageEntryCount];

    void SetData_KeepDestroyedBit(unsigned index, EntryData* arg)
    { pData[index] = (EntryData*)(((UPInt)arg & ~(UPInt)1) | (((UPInt)pData[index]) & 1)); }
    EntryData* GetCleanData(unsigned index) { return (EntryData*)(((UPInt)pData[index]) & ~(UPInt)1); }
};

struct EntryPage : public ListNode<EntryPage> {
    unsigned UseCount;
    Snapshot* pSnapshot;
    SnapshotPage* pSnapshotPage;
    SnapshotPage* pDisplaySnapshotPage;
    SnapshotPage* pTempPage;
    Entry Entries[PageEntryCount];
};

class EntryRef {
    EntryPage* pPage;
    unsigned Index;
public:
    EntryRef(const Entry* pentry)
    {
        pPage = (EntryPage*)(((UPInt)pentry) & ~(UPInt)(0x1000 - 1));
        Index = unsigned(pentry - &pPage->Entries[0]);
    }
    EntryPage* GetEntryPage() const { return pPage; }
    unsigned GetIndex() const { return Index; }
    SnapshotPage* GetDisplaySnapshotPage() const { return pPage->pDisplaySnapshotPage; }
};

template<class C, int ItemsPerPage> class PagedItemBuffer {
public:
    struct Page {
        Page* pNext;
        unsigned Count;
        C Items[ItemsPerPage];
        Page* GetNextPage() const { return pNext; }
        unsigned GetSize() const { return Count; }
        C& GetItem(unsigned index) { return Items[index]; }
    };
    Page* pPages;
    Page* pLast;
    Page* GetFirstPage() const { return pPages; }
};

typedef PagedItemBuffer<EntryChange, (0x400 - 16) / sizeof(EntryChange)> ChangeBuffer;

class Snapshot : public ListNode<Snapshot> {
public:
    Context* pContext;
    List<SnapshotPage> SnapshotPages;
    ChangeBuffer Changes;
    char rest[0x68];

    Snapshot(Context* context, MemoryHeap* pheap);
    ~Snapshot();
    void Merge(Snapshot* psnapshot);

    static void* operator new(UPInt size, MemoryHeap* pheap)
    { return pheap->Alloc(size, 0); }
    static void operator delete(void* p, MemoryHeap*) { }
    static void operator delete(void* p) { DAT_146577eb0->Free(p); }
};

class EntryTable {
public:
    Context* pContext;
    MemoryHeap* pHeap;
    List<EntryPage> EntryPages;
    char FreeNodes[0x38];
    Snapshot* pActiveSnapshot;

    void GetActiveSnapshotPages(List<SnapshotPage>* plist)
    {
        EntryPage* ppage = EntryPages.GetFirst();
        while (!EntryPages.IsNull(ppage))
        {
            plist->PushBack(ppage->pSnapshotPage);
            ppage = (EntryPage*)ppage->pNext;
        }
    }
    void NextSnapshot(Snapshot* pnewSnapshot);
};

class ContextLock {
public:
    char refcount[0x10];
    Lock LockObject;
    Context* pContext;
};

class ContextCaptureNotify : public ListNode<ContextCaptureNotify> {
public:
    virtual ~ContextCaptureNotify();
    virtual void OnCapture();
    virtual void OnNextCapture(RenderNotify* notify);
};

class RenderNotify {
public:
    virtual ~RenderNotify();
    virtual void NewCapture(Context* context, bool hasChanges);
};

class Context {
public:
    enum { SS_Active, SS_Captured, SS_Displaying, SS_Finalizing, SS_Total_States };

    MemoryHeap* pHeap;
    void* CreateThreadId;
    EntryTable Table;
    ContextLock* pCaptureLock;
    List<ContextCaptureNotify> CaptureNotifyList;
    RenderNotify* pRenderer;
    bool MultiThreadedUse;
    bool NextCaptureCalledInFrame;
    bool CaptureCalled;
    bool DIChangesRequired;
    volatile bool ShutdownRequested;
    char pad[0x33];
    Snapshot* pSnapshots[SS_Total_States];
    unsigned __int64 SnapshotFrameIds[SS_Total_States];

    enum CaptureMode { Capture_Immediate, Capture_OnceAFrame };

private:
    Lock* getLock() const { return &pCaptureLock->LockObject; }
    void clearRTHandleList();
    void shutdownRendering_NoLock();
public:
    bool nextCapture_LockScope(Snapshot** updateSnapshot, RenderNotify* pnotify, CaptureMode mode);
};

bool Context::nextCapture_LockScope(Snapshot** updateSnapshot,
                                    RenderNotify* pnotify, CaptureMode mode)
{
    Lock::Locker scopeLock(getLock());

    if ((mode == Capture_OnceAFrame) && NextCaptureCalledInFrame)
        return true;

    if (ShutdownRequested)
    {
        clearRTHandleList();
        shutdownRendering_NoLock();

        ContextCaptureNotify* notify = CaptureNotifyList.GetFirst(), *notifyNext;
        while(!CaptureNotifyList.IsNull(notify))
        {
            notifyNext = notify->pNext;
            notify->OnNextCapture(pnotify);
            notify = notifyNext;
        }
        DIChangesRequired = false;

        return false;
    }

    if (pnotify && (mode == Capture_OnceAFrame))
        NextCaptureCalledInFrame = true;

    if (!pSnapshots[SS_Captured])
    {
        if (pnotify)
            pnotify->NewCapture(this, false);
        return true;
    }

    List<SnapshotPage>& sspages = pSnapshots[SS_Captured]->SnapshotPages;
    SnapshotPage*         ppage = sspages.GetFirst();
    while(!sspages.IsNull(ppage))
    {
        if (ppage->pEntryPage)
            ppage->pEntryPage->pDisplaySnapshotPage = ppage;
        ppage = sspages.GetNext(ppage);
    }

    pSnapshots[SS_Finalizing] = pSnapshots[SS_Displaying];
    pSnapshots[SS_Displaying] = pSnapshots[SS_Captured];
    pSnapshots[SS_Captured]   = 0;

    SnapshotFrameIds[SS_Finalizing] = SnapshotFrameIds[SS_Displaying];
    SnapshotFrameIds[SS_Displaying] = SnapshotFrameIds[SS_Captured];

    if (pnotify)
    {
        *updateSnapshot = pSnapshots[SS_Displaying];
        pnotify->NewCapture(this, true);
    }

    ContextCaptureNotify* notify = CaptureNotifyList.GetFirst(), *notifyNext;
    while(!CaptureNotifyList.IsNull(notify))
    {
        notifyNext = notify->pNext;
        notify->OnNextCapture(pnotify);
        notify = notifyNext;
    }
    DIChangesRequired = false;

    return true;
}

}}}
}   // namespace f4m_142141b50

// @f4 0x142141f90
namespace f4m_142141f90 {
// src: PC_PDB_2019 0x142141f90 Scaleform::Render::Renderer2D::Renderer2D(HAL*) (symbols file); stand-in class keeps the FUN_ name

extern const void* const DAT_142d274a0[];   // Scaleform::RefCountImplCore vftable
extern const void* const DAT_142ebb660[];   // Renderer2D vftable

// Scaleform::AllocInfo (release build: stat id only)
struct AllocInfo142141f90
{
    unsigned StatId;
    AllocInfo142141f90(unsigned statId) : StatId(statId) {}
};

// Scaleform::MemoryHeap; AllocAutoHeap is vftable slot 14
class MemoryHeap142141f90
{
public:
    virtual void Slot00() = 0;
    virtual void Slot01() = 0;
    virtual void Slot02() = 0;
    virtual void Slot03() = 0;
    virtual void Slot04() = 0;
    virtual void Slot05() = 0;
    virtual void Slot06() = 0;
    virtual void Slot07() = 0;
    virtual void Slot08() = 0;
    virtual void Slot09() = 0;
    virtual void Slot0A() = 0;
    virtual void Slot0B() = 0;
    virtual void Free(void* ptr) = 0;
    virtual void Slot0D() = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, size_t size, const AllocInfo142141f90* info) = 0;
};

extern MemoryHeap142141f90* DAT_146577eb0;   // Scaleform::Memory::pGlobalHeap

namespace Scaleform { namespace Render {

class HAL;

class Renderer2DImpl
{
public:
    Renderer2DImpl(HAL* hal);
    // auto-heap new: allocates from the heap that owns addr (StatRender_Mem)
    void* operator new(size_t sz, const void* addr)
    {
        AllocInfo142141f90 info(0x41);
        return DAT_146577eb0->AllocAutoHeap(addr, sz, &info);
    }
    void operator delete(void* p, const void*) { DAT_146577eb0->Free(p); }
    void operator delete(void* p) { DAT_146577eb0->Free(p); }
private:
    uint8_t Data[0xe68];
};

}}

// Scaleform::RefCountImplCore with its vftable pointer spelled out
struct RefCountImplCore142141f90
{
    const void* vt;
    volatile int RefCount;
    RefCountImplCore142141f90() : vt(DAT_142d274a0), RefCount(1) {}
    ~RefCountImplCore142141f90();
};

// Scaleform::Render::Renderer2D
class FUN_142141f90 : public RefCountImplCore142141f90
{
public:
    FUN_142141f90(Scaleform::Render::HAL* hal);
private:
    Scaleform::Render::Renderer2DImpl* pImpl;
};

FUN_142141f90::FUN_142141f90(Scaleform::Render::HAL* hal)
{
    vt = DAT_142ebb660;
    pImpl = new (this) Scaleform::Render::Renderer2DImpl(hal);
}
}   // namespace f4m_142141f90
