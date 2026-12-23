// src/f4staging/f4blk_142130000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14213f0f0
namespace f4m_14213f0f0 {
// Note: volatile is copied from the library's own declaration: ShutdownRequested (Render/Render_Context.h:841).
// src: Scaleform GFx 4.3.28, Src/Render/Render_Context.cpp, Context::Capture
// src: PC_PDB_2019 0x14213f0f0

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

    Lock* getLock() const { return &pCaptureLock->LockObject; }
    void PropagateChangesUp();
    void FUN_1421419e0();
    bool Capture();
};

bool Context::Capture()
{
    PropagateChangesUp();

    if (ShutdownRequested)
        return false;

    Lock::Locker scopeLock(getLock());

    FUN_1421419e0();

    Snapshot* pactiveSnapshot = pSnapshots[SS_Active];

    Table.GetActiveSnapshotPages(&pactiveSnapshot->SnapshotPages);

    if (pSnapshots[SS_Captured])
    {
        pactiveSnapshot->Merge(pSnapshots[SS_Captured]);
        delete pSnapshots[SS_Captured];
    }
    pSnapshots[SS_Captured] = pactiveSnapshot;
    SnapshotFrameIds[SS_Captured] = SnapshotFrameIds[SS_Active];

    ChangeBuffer::Page* pcbPage = pactiveSnapshot->Changes.GetFirstPage();
    while (pcbPage)
    {
        unsigned iitem;
        for (iitem = 0; iitem < pcbPage->GetSize(); iitem++)
        {
            EntryChange& change = pcbPage->GetItem(iitem);
            if (change.pNode)
                change.pNode->SetChange(0);
        }
        pcbPage = pcbPage->pNext;
    }

    Snapshot* pnextSnapshot = new (pHeap) Snapshot(this, pHeap);
    Table.NextSnapshot(pnextSnapshot);
    pSnapshots[SS_Active] = pnextSnapshot;
    SnapshotFrameIds[SS_Active]++;

    Snapshot* pd = pSnapshots[SS_Displaying];
    if (pd)
    {
        ChangeBuffer::Page* pcbPage = pd->Changes.GetFirstPage();
        while (pcbPage)
        {
            unsigned iitem;
            for (iitem = 0; iitem < pcbPage->GetSize(); iitem++)
            {
                EntryChange& change = pcbPage->GetItem(iitem);
                Entry* pentry = change.pNode;
                if (!pentry || (change.IsNewNode()))
                    continue;
                EntryRef entryRef(pentry);
                unsigned index = entryRef.GetIndex();

                SnapshotPage* pnewSSPage = entryRef.GetDisplaySnapshotPage()->pNewerSnapshotPage;

                EntryData* pdata = pnewSSPage->GetCleanData(index);
                if (entryRef.GetDisplaySnapshotPage()->pData[index] == pdata)
                {
                    pdata->CopyTo(pentry->GetNative());
                    pnewSSPage->SetData_KeepDestroyedBit(index, pentry->pNative);
                }
            }
            pcbPage = pcbPage->pNext;
        }
    }

    CaptureCalled = true;

    ContextCaptureNotify* notify = CaptureNotifyList.GetFirst();
    while (!CaptureNotifyList.IsNull(notify))
    {
        notify->OnCapture();
        notify = notify->pNext;
    }

    return true;
}

}}}
}   // namespace f4m_14213f0f0

// @f4 0x14213f760
namespace f4m_14213f760 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Context.cpp, EntryTable::FreeEntryPage
// src: PC_PDB_2019 0x14213f760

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
    void RemoveNode()
    {
        pPrev->pNext = pNext;
        pNext->pPrev = pPrev;
        pPrev = reinterpret_cast<T*>(~UPInt(0));
        pNext = reinterpret_cast<T*>(~UPInt(0));
    }
};

template<class T, class B = T> class List {
public:
    ListNode<B> Root;
};

class MemoryHeap;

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
class Snapshot;
struct EntryPage;
struct EntryListAccessor;

}}}

extern Scaleform::GlobalHeap* DAT_146577eb0;

namespace Scaleform { namespace Render { namespace ContextImpl {

class Entry {
public:
    Entry* pPrev;
    Entry* pNext;
    void* pNative;
    void* pRenderer;
    Entry* pParent;
    void* PNode[2];
};

template<class C, class A> class List2 {
public:
    C Root;
};

typedef List2<Entry, EntryListAccessor> EntryList;

enum { PageEntryCount = 72 };

struct SnapshotPage : public ListNode<SnapshotPage> {
    EntryPage* pEntryPage;
    SnapshotPage* pOlderSnapshotPage;
    SnapshotPage* pNewerSnapshotPage;
    void* pData[PageEntryCount];

    void Free()
    {
        if (pNewerSnapshotPage)
            pNewerSnapshotPage->pOlderSnapshotPage = pOlderSnapshotPage;
        if (pOlderSnapshotPage)
            pOlderSnapshotPage->pNewerSnapshotPage = pNewerSnapshotPage;
        DAT_146577eb0->Free(this);
    }
    void ClearEntryPagePointers()
    {
        SnapshotPage* p = this;
        while (p->pNewerSnapshotPage)
            p = p->pNewerSnapshotPage;
        do {
            p->pEntryPage = 0;
            p = p->pOlderSnapshotPage;
        } while (p);
    }
};

struct EntryPageBase : public ListNode<EntryPageBase> {
    unsigned UseCount;
    Snapshot* pSnapshot;
    SnapshotPage* pSnapshotPage;
    SnapshotPage* pDisplaySnapshotPage;
    SnapshotPage* pTempPage;
};

struct EntryPage : public EntryPageBase {
    Entry Entries[PageEntryCount];
    void RemoveEntriesFromList(EntryList* plist);
};

struct CaptureLock {
    char pad[0x10];
    Lock LockObject;
};

class Context {
public:
    char pad[0x70];
    CaptureLock* pCaptureLock;
    Lock* getLock() const { return &pCaptureLock->LockObject; }
};

class EntryTable {
    Context* pContext;
    MemoryHeap* pHeap;
    List<EntryPage, EntryPageBase> EntryPages;
    EntryList FreeNodes;
    Snapshot* pActiveSnapshot;
    void FreeEntryPage(EntryPage* ppage);
};

void EntryTable::FreeEntryPage(EntryPage* ppage)
{
    Lock::Locker lock(pContext->getLock());

    ppage->RemoveNode();
    ppage->RemoveEntriesFromList(&FreeNodes);

    ppage->pSnapshotPage->ClearEntryPagePointers();
    if (ppage->pSnapshotPage->pNext)
        ppage->pSnapshotPage->RemoveNode();
    ppage->pSnapshotPage->Free();
    DAT_146577eb0->Free(ppage);
}

}}}
}   // namespace f4m_14213f760
