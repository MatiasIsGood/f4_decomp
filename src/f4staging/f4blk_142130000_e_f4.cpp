// src/f4staging/f4blk_142130000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>

// @f4 0x14213e300
namespace f4m_14213e300 {
// EnterCriticalSection / LeaveCriticalSection import slots
extern "C" void(__stdcall* DAT_142c17538)(CRITICAL_SECTION*);
extern "C" void(__stdcall* DAT_142c17530)(CRITICAL_SECTION*);

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    // stand-in: only the allocation slot (0x50) is reached here
    class MemoryHeap
    {
    public:
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void* Alloc(UPInt size, const void* pinfo);
    };
}

// Scaleform::Memory::pGlobalHeap
extern Scaleform::MemoryHeap* DAT_146577eb0;

namespace Scaleform
{
    class RefCountVImpl
    {
    public:
        virtual ~RefCountVImpl();
        void Release();

        int RefCount;
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}

        Ptr<C>& operator=(C& psrc)
        {
            if (pObject)
                pObject->Release();
            pObject = &psrc;
            return *this;
        }

        C* operator->() const { return pObject; }
        C* GetPtr() const { return pObject; }

        C* pObject;
    };

    class Lock
    {
    public:
        class Locker
        {
        public:
            Locker(Lock* plock) : pLock(plock) { pLock->DoLock(); }
            ~Locker() { pLock->Unlock(); }

            Lock* pLock;
        };

        void DoLock() { DAT_142c17538(&cs); }
        void Unlock() { DAT_142c17530(&cs); }

        CRITICAL_SECTION cs;
    };

    template <class T>
    struct ListNode
    {
        T* pPrev;
        T* pNext;
    };

    template <class T, class B = T>
    class List
    {
    public:
        T* GetRoot() const { return (T*)&Root; }

        void PushBack(T* p)
        {
            p->pPrev = Root.pPrev;
            p->pNext = GetRoot();
            Root.pPrev->pNext = p;
            Root.pPrev = p;
        }

        ListNode<B> Root;
    };

    namespace Render
    {
        class TreeCacheNode;

        namespace ContextImpl
        {
            class Context;
            class EntryChange;
            class EntryData;
            class EntryTable;

            class Entry
            {
            public:
                enum
                {
                    NF_HasRTHandle = 1
                };

                struct PropagateNode
                {
                    void* pPrev;
                    void* pNext;
                };

                Context* GetContext() const;

                void SetHasRTHandle() { pNative = (EntryData*)((UPInt)pNative | NF_HasRTHandle); }

                union
                {
                    Entry* pPrev;
                    EntryChange* pChange;
                };
                union
                {
                    Entry* pNext;
                    UPInt RefCount;
                };
                EntryData* pNative;
                TreeCacheNode* pRenderer;
                Entry* pParent;
                PropagateNode PNode;
            };

            class EntryTable
            {
            public:
                void* unk00;
                void* unk08;
                Context* pContext;
            };

            // stand-in for the entry page header: the table sits at +0x18
            struct EntryPage
            {
                void* unk00;
                void* unk08;
                void* unk10;
                EntryTable* pTable;
            };

            inline Context* Entry::GetContext() const
            {
                return ((EntryPage*)((UPInt)this & ~(UPInt)0xFFF))->pTable->pContext;
            }

            class RTHandle
            {
            public:
                class HandleData : public RefCountVImpl, public ListNode<HandleData>
                {
                public:
                    void* operator new(size_t sz) { return DAT_146577eb0->Alloc(sz, 0); }


                    HandleData(Entry* entry, Context* context);

                    Context* pContext;
                    Entry* pEntry;
                    int State;
                };

                RTHandle(Entry* entry);

                Ptr<HandleData> pData;
            };

            // stand-in: the capture lock holder (refcounted, lock at +0x10)
            class ContextLock
            {
            public:
                virtual ~ContextLock();

                int RefCount;
                Lock LockObject;
            };

            class Context
            {
            public:
                void* unk00;
                void* unk08;
                void* unk10;
                void* unk18;
                void* unk20;
                void* unk28;
                void* unk30;
                void* unk38;
                void* unk40;
                void* unk48;
                void* unk50;
                void* unk58;
                void* unk60;
                void* unk68;
                ContextLock* pCaptureLock;
                void* unk78;
                void* unk80;
                void* unk88;
                void* unk90;
                void* unk98;
                void* unkA0;
                void* unkA8;
                void* unkB0;
                List<RTHandle::HandleData> RTHandleList;
            };

            // src: PC_PDB_2019 0x14213e300
            RTHandle::RTHandle(Entry* entry)
            {
                if (!entry)
                    return;

                Context* context = entry->GetContext();
                pData = *new HandleData(entry, context);

                Lock::Locker lock(&context->pCaptureLock->LockObject);
                entry->SetHasRTHandle();
                context->RTHandleList.PushBack(pData.GetPtr());
            }
        }
    }
}
}   // namespace f4m_14213e300

// @f4 0x14213e5a0
namespace f4m_14213e5a0 {
struct _RTL_CRITICAL_SECTION
{
    void* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned __int64 SpinCount;
};

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* lpCriticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* lpCriticalSection);

namespace Scaleform {

typedef unsigned __int64 UPInt;

class MemoryHeap;

class RefCountVImpl
{
public:
    virtual ~RefCountVImpl();

    void Release();

    volatile int RefCount;
};

class Lock
{
public:
    void DoLock() { EnterCriticalSection(&cs); }
    void Unlock() { LeaveCriticalSection(&cs); }

    class Locker
    {
    public:
        Locker(Lock* plock) : pLock(plock) { pLock->DoLock(); }
        ~Locker() { pLock->Unlock(); }

        Lock* pLock;
    };

    _RTL_CRITICAL_SECTION cs;
};

template <class C>
class Ptr
{
public:
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

    C* operator->() const { return pObject; }

    C* pObject;
};

template <class T>
struct ListNode
{
    void RemoveNode()
    {
        pPrev->pNext = pNext;
        pNext->pPrev = pPrev;
        pPrev = (T*)(UPInt)-1;
        pNext = (T*)(UPInt)-1;
    }

    T* pPrev;
    T* pNext;
};

template <class T, class B = T>
class List
{
public:
    typedef T ValueType;

    const ValueType* GetFirst() const { return Root.pNext; }
    ValueType* GetFirst() { return Root.pNext; }

    bool IsEmpty() const { return Root.pNext == (const ValueType*)&Root; }
    bool IsNull(const ValueType* p) const { return p == (const ValueType*)&Root; }

    static ValueType* GetNext(ValueType* p) { return p->pNext; }

    void PushBack(ValueType* p)
    {
        p->pPrev = Root.pPrev;
        p->pNext = (ValueType*)&Root;
        Root.pPrev->pNext = p;
        Root.pPrev = p;
    }

    ListNode<B> Root;
};

namespace Render {
namespace ContextImpl {

class Context;

class ContextLock : public RefCountVImpl
{
public:
    Lock LockObject;
};

class ContextCaptureNotify : public ListNode<ContextCaptureNotify>
{
public:
    virtual ~ContextCaptureNotify();

    Context* pOwnedContext;
};

struct SnapshotPage : public ListNode<SnapshotPage>
{
};

struct EntryPage : public ListNode<EntryPage>
{
    UPInt UseCount;
    void* pFreeEntries;
    SnapshotPage* pSnapshotPage;
};

class Snapshot
{
public:
    MemoryHeap* pHeap;
    Context* pContext;
    UPInt FrameId;
    List<SnapshotPage> SnapshotPages;
};

class EntryTable
{
public:
    Context* pContext;
    MemoryHeap* pHeap;
    List<EntryPage> EntryPages;
    List<EntryPage> FreePages;
    UPInt EntryPageCount;
    UPInt FreeEntryCount;
    void* pFreeEntries;
    void* pFreeEntriesTail;
    UPInt SnapshotPageCount;
    UPInt Reserved;
};

class RenderNotify
{
public:
    struct ContextNode : public ListNode<ContextNode>
    {
        Context* pContext;
    };
};

struct HandleData : public ListNode<HandleData>
{
};

class Event;

enum SnapshotType
{
    SS_Active,
    SS_Captured,
    SS_Displaying,
    SS_Finalized,
    SS_Count
};

class Context
{
public:
    ~Context();

    void Shutdown(bool waitFor);

private:
    void destroySnapshot(Snapshot* p);

public:
    MemoryHeap* pHeap;
    void* CreateThreadId;
    EntryTable Table;
    Ptr<ContextLock> pCaptureLock;
    List<ContextCaptureNotify> CaptureNotifyList;
    RenderNotify* pRenderer;
    bool MultiThreadedUse;
    bool NextCaptureCalledInFrame;
    volatile bool CaptureCalled;
    volatile bool DIChangesRequired;
    volatile bool ShutdownRequested;
    Event* pShutdownEvent;
    RenderNotify::ContextNode RenderNode;
    List<HandleData> RTHandleList;
    Snapshot* pSnapshots[SS_Count];
    UPInt SnapshotFrameIds[SS_Count];
    UPInt FinalizedFrameId;
};

// src: PC_PDB_2019 0x14213e5a0
Context::~Context()
{
    Shutdown(true);

    destroySnapshot(pSnapshots[SS_Finalized]);
    destroySnapshot(pSnapshots[SS_Displaying]);
    destroySnapshot(pSnapshots[SS_Captured]);

    if (Snapshot* activeSnapshot = pSnapshots[SS_Active])
    {
        // Hand every page's snapshot data back to the active snapshot so it is freed with it.
        List<SnapshotPage>& snapshotPages = activeSnapshot->SnapshotPages;
        EntryPage* page = Table.EntryPages.GetFirst();
        while (!Table.EntryPages.IsNull(page))
        {
            snapshotPages.PushBack(page->pSnapshotPage);
            page = page->pNext;
        }
        destroySnapshot(pSnapshots[SS_Active]);
    }

    // Detach every capture listener still registered with this context.
    while (!CaptureNotifyList.IsEmpty())
    {
        ContextCaptureNotify* notify = CaptureNotifyList.GetFirst();
        Lock::Locker lock(&pCaptureLock->LockObject);
        if (notify->pOwnedContext == this)
        {
            notify->RemoveNode();
            notify->pOwnedContext = 0;
        }
    }
}

}
}
}
}   // namespace f4m_14213e5a0
