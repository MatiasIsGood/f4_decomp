// src/f4staging/f4blk_142140000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>
#include <string.h>

// @f4 0x142140110
namespace f4m_142140110 {
// src: PC_PDB_2019 0x142140110 (function name, parameter name)
// src: PDB 1.10.155 (class, struct, member and layout of the stand-in types; the gaps are named by offset)
// Written after the Scaleform GFx 4.3 source (RTHandle::NextCapture and Context::nextCapture_LockScope), in our own words.
// The critical section is the system's 40-byte one: only its address is used here.
struct _RTL_CRITICAL_SECTION
{
    void* unknownField000[5];
};
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION*);

namespace Scaleform
{
    // src: PDB 1.10.155 (class, the critical section wrapper)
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
        private:
            Lock* pLock;
        };

        _RTL_CRITICAL_SECTION cs;
    };

    // src: PDB 1.10.155 (class template, the intrusive list node)
    template <class T>
    class ListNode
    {
    public:
        T* pPrev;
        T* pNext;
    };

    // src: PDB 1.10.155 (class template, the intrusive list)
    template <class T>
    class List
    {
    public:
        T* GetFirst() const { return Root.pNext; }
        bool IsNull(const T* p) const { return p == static_cast<const T*>(&Root); }

        ListNode<T> Root;
    };

    // src: PDB 1.10.155 (class template, the smart pointer; only the access used here)
    template <class T>
    class Ptr
    {
    public:
        T* operator->() const { return pObject; }
        operator T*() const { return pObject; }

        T* pObject;
    };

    namespace Render
    {
        namespace ContextImpl
        {
            class Context;
            class RenderNotify;
            class RTHandle;

            // src: PDB 1.10.155 (class)
            class ContextLock
            {
            public:
                virtual void unknown000();

                int unknownField008;
                int unknownField00c;
                Lock LockObject;                    // +0x10
                Context* pContext;                  // +0x38
            };

            // src: PDB 1.10.155 (class)
            class Entry;

            // src: PDB 1.10.155 (struct)
            struct EntryPage
            {
                unsigned char unknownField000[0x28];
                struct SnapshotPage* pDisplaySnapshotPage;      // +0x28
            };

            // src: PDB 1.10.155 (struct)
            struct SnapshotPage : public ListNode<SnapshotPage>
            {
                EntryPage* pEntryPage;              // +0x10
            };

            // src: PDB 1.10.155 (class)
            class Snapshot
            {
            public:
                unsigned char unknownField000[0x18];
                List<SnapshotPage> SnapshotPages;   // +0x18
            };

            // src: PDB 1.10.155 (class, the renderer's notification interface)
            class RenderNotify
            {
            public:
                virtual ~RenderNotify();
                virtual void NewCapture(Context* context, bool hasChanges);
            };

            // src: PDB 1.10.155 (class)
            class ContextCaptureNotify : public ListNode<ContextCaptureNotify>
            {
            public:
                virtual ~ContextCaptureNotify();
                virtual void OnCapture();
                virtual void OnNextCapture(RenderNotify* notify);

                Context* pOwnedContext;
            };

            // src: PDB 1.10.155 (class)
            class Context
            {
            public:
                enum CaptureMode
                {
                    Capture_Regular,
                    Capture_OnceAFrame
                };

                enum SnapshotType
                {
                    SS_Active,
                    SS_Captured,
                    SS_Displaying,
                    SS_Finalizing,
                    SS_Total_States
                };

                Lock* getLock() const { return &pCaptureLock->LockObject; }

                bool nextCapture_LockScope(Snapshot** updateSnapshot, RenderNotify* pnotify, CaptureMode mode)
                {
                    Lock::Locker scopeLock(getLock());

                    if ((mode == Capture_OnceAFrame) && NextCaptureCalledInFrame)
                        return true;

                    if (ShutdownRequested)
                    {
                        clearRTHandleList();
                        shutdownRendering_NoLock();

                        ContextCaptureNotify* notify = CaptureNotifyList.GetFirst();
                        ContextCaptureNotify* notifyNext;
                        while (!CaptureNotifyList.IsNull(notify))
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
                    SnapshotPage* ppage = sspages.GetFirst();
                    while (!sspages.IsNull(ppage))
                    {
                        if (ppage->pEntryPage)
                            ppage->pEntryPage->pDisplaySnapshotPage = ppage;
                        ppage = ppage->pNext;
                    }

                    pSnapshots[SS_Finalizing] = pSnapshots[SS_Displaying];
                    pSnapshots[SS_Displaying] = pSnapshots[SS_Captured];
                    pSnapshots[SS_Captured] = 0;

                    SnapshotFrameIds[SS_Finalizing] = SnapshotFrameIds[SS_Displaying];
                    SnapshotFrameIds[SS_Displaying] = SnapshotFrameIds[SS_Captured];

                    if (pnotify)
                    {
                        *updateSnapshot = pSnapshots[SS_Displaying];
                        pnotify->NewCapture(this, true);
                    }

                    ContextCaptureNotify* notify = CaptureNotifyList.GetFirst();
                    ContextCaptureNotify* notifyNext;
                    while (!CaptureNotifyList.IsNull(notify))
                    {
                        notifyNext = notify->pNext;
                        notify->OnNextCapture(pnotify);
                        notify = notifyNext;
                    }
                    DIChangesRequired = false;
                    return true;
                }

                unsigned char unknownField000[0x70];
                Ptr<ContextLock> pCaptureLock;      // +0x70
                List<ContextCaptureNotify> CaptureNotifyList;   // +0x78
                unsigned char unknownField088[8];
                bool MultiThreadedUse;              // +0x90
                bool NextCaptureCalledInFrame;      // +0x91
                volatile bool CaptureCalled;                 // +0x92
                volatile bool DIChangesRequired;             // +0x93
                volatile bool ShutdownRequested;             // +0x94
                unsigned char unknownField095[0x33];
                Snapshot* pSnapshots[SS_Total_States];          // +0xc8
                unsigned long long SnapshotFrameIds[SS_Total_States];   // +0xe8

            private:
                friend class RTHandle;
                void clearRTHandleList();
                void shutdownRendering_NoLock();
                void nextCapture_NotifyChanges(Snapshot* displaySnaphot, RenderNotify* pnotify);
            };

            // src: PDB 1.10.155 (class)
            class RTHandle
            {
            public:
                enum HandleState
                {
                    State_PreCapture,
                    State_Valid,
                    State_Dead
                };

                struct HandleData : public ListNode<HandleData>
                {
                    int unknownField000[4];
                    Ptr<ContextLock> pContextLock;  // +0x20
                    HandleState State;              // +0x28
                    Entry* pEntry;                  // +0x30
                };

                bool NextCapture(RenderNotify* render);

                Ptr<HandleData> pData;
            };

            bool RTHandle::NextCapture(RenderNotify* render)
            {
                if (!pData)
                    return false;

                Lock* lockObject = &pData->pContextLock->LockObject;
                lockObject->DoLock();

                Context* context = pData->pContextLock->pContext;
                if (!context || (pData->State == State_Dead))
                {
                    lockObject->Unlock();
                    return false;
                }

                Snapshot* displaySnaphot = 0;
                bool result = context->nextCapture_LockScope(&displaySnaphot, render, Context::Capture_OnceAFrame);

                if (!result)
                {
                    pData->pContextLock->pContext = 0;
                    lockObject->Unlock();
                    return false;
                }

                if (pData->State == State_PreCapture)
                    pData->State = State_Valid;
                result = (pData->State == State_Valid);

                lockObject->Unlock();

                if (displaySnaphot)
                    context->nextCapture_NotifyChanges(displaySnaphot, render);

                return result;
            }
        }
    }
}
}   // namespace f4m_142140110

// @f4 0x142140530
namespace f4m_142140530 {
namespace Scaleform {
class MemoryHeap {
  struct Operations {
    void *beforeAlloc[10];
    void *(*Alloc)(MemoryHeap *, size_t, const void *);
    void *Realloc;
    void (*Free)(MemoryHeap *, void *);
  } *operations;

public:
  void *Alloc(size_t size) { return operations->Alloc(this, size, 0); }
  void Free(void *data) { operations->Free(this, data); }
};
extern MemoryHeap *DAT_146577eb0;
namespace Render {
template <class T> class DepthUpdateArrayPOD {
  T *pArray;

public:
  unsigned Size, Capacity;
  MemoryHeap *pHeap;
  T NullValue, StaticArray[32];
  DepthUpdateArrayPOD(MemoryHeap *heap, T empty)
      : pArray(StaticArray), Size(0), Capacity(32), pHeap(heap),
        NullValue(empty) {
    for (unsigned i = 0; i < 32; ++i)
      StaticArray[i] = NullValue;
  }
  ~DepthUpdateArrayPOD() {
    if (pArray != StaticArray)
      DAT_146577eb0->Free(pArray);
  }
  T operator[](unsigned i) const { return pArray[i]; }
  __forceinline void Link(unsigned depth, T *pnext, T value) {
    if (depth >= Capacity) {
      unsigned size = depth + 1, capacity = (size + 31) & ~31u;
      T *array = static_cast<T *>(pHeap->Alloc(sizeof(T) * capacity));
      if (!array)
        return;
      memcpy(array, pArray, sizeof(T) * Size);
      unsigned count = capacity - Size;
      for (unsigned i = 0; i < count; ++i)
        array[Size + i] = NullValue;
      if (pArray != StaticArray)
        DAT_146577eb0->Free(pArray);
      pArray = array;
      Capacity = size;
    }
    *pnext = pArray[depth];
    pArray[depth] = value;
    Size = Size < depth + 1 ? depth + 1 : Size;
  }
};
namespace ContextImpl {
class Entry;
class EntryData {
  struct Operations {
    void *beforePropagateUp[5];
    bool (*PropagateUp)(const EntryData *, Entry *);
  } *operations;

public:
  bool PropagateUp(Entry *entry) const {
    return operations->PropagateUp(this, entry);
  }
};
class Entry {
public:
  void *pChange;
  size_t RefCount;
  EntryData *pNative;
  void *pRenderer;
  Entry *pParent;
  struct PropagateNode {
    PropagateNode *pPrev, *pNext;
    Entry *entry() {
      return reinterpret_cast<Entry *>(reinterpret_cast<char *>(this) -
                                       offsetof(Entry, PNode));
    }
  } PNode;
  EntryData *data() {
    struct SnapshotPage {
      void *state[5];
      EntryData *data[72];
    };
    struct EntryPage {
      void *state[4];
      SnapshotPage *pSnapshot;
      void *links[2];
      Entry Entries[72];
    };
    EntryPage *page =
        reinterpret_cast<EntryPage *>(size_t(this) & ~size_t(4095));
    unsigned index = unsigned(this - page->Entries);
    return page->pSnapshot->data[index];
  }
};
template <class T> struct List {
  T Root;
  T *GetFirst() const { return Root.pNext; }
  bool IsNull(const T *node) const { return node == &Root; }
  void Clear() {
    Root.pPrev = &Root;
    Root.pNext = &Root;
  }
};
class Snapshot {
public:
  char changes[64];
  List<Entry::PropagateNode> PropagateEntrys;
};
class Context {
  MemoryHeap *pHeap;
  char entryTableAndCaptureState[192];
  Snapshot *pSnapshots[4];

public:
  void PropagateChangesUp();
};
// src: PC_PDB_2019 0x142140530
void Context::PropagateChangesUp() {
  Snapshot *snapshot = pSnapshots[0];
  typedef Entry::PropagateNode Node;
  DepthUpdateArrayPOD<Node *> DepthUpdates(pHeap, 0);

  for (Node *p = snapshot->PropagateEntrys.GetFirst();
       !snapshot->PropagateEntrys.IsNull(p);) {
    Node *next = p->pNext;
    unsigned depth = 0;
    for (Entry *parent = p->entry()->pParent; parent; parent = parent->pParent)
      ++depth;
    DepthUpdates.Link(depth, &p->pNext, p);
    p->pPrev = reinterpret_cast<Node *>(1);
    p = next;
  }
  snapshot->PropagateEntrys.Clear();
  for (unsigned depth = DepthUpdates.Size - 1; depth + 1 > 0; --depth) {
    for (Node *p = DepthUpdates[depth]; p;) {
      Entry *entry = p->entry();
      if (entry->data()->PropagateUp(entry)) {
        Entry *parent = entry->pParent;
        if (parent && !parent->PNode.pNext)
          DepthUpdates.Link(depth - 1, &parent->PNode.pNext, &parent->PNode);
      }
      p = p->pNext;
      entry->PNode.pNext = 0;
      entry->PNode.pPrev = 0;
    }
  }
}
} // namespace ContextImpl
} // namespace Render
} // namespace Scaleform
}   // namespace f4m_142140530

// @f4 0x142140e10
namespace f4m_142140e10 {
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION*);

namespace Scaleform {
class Event;

template<class T> struct ListNode {
    T* pPrev;
    T* pNext;
};

template<class T, class B = T> struct List {
    ListNode<B> Root;
    T* GetFirst() const { return Root.pNext; }
    static T* GetNext(T* node) { return node->pNext; }
    bool IsNull(T* node) const { return node == &Root; } // Q14: compare the node to the sentinel.
};

class Lock {
    uint64_t cs[5];
public:
    class Locker {
        Lock* pLock;
    public:
        explicit Locker(Lock* lock) : pLock(lock) { EnterCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION*>(pLock->cs)); }
        ~Locker() { LeaveCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION*>(pLock->cs)); }
    };
};

namespace Render { namespace ContextImpl {
class RenderNotify;
class ContextLock {
    virtual ~ContextLock();
    int RefCount;
public:
    Lock LockObject;
};

class Context {
    char heapAndEntryTable[0x70];
    ContextLock* pCaptureLock;
    char captureListAndFlags[0x20];
    Event* volatile pShutdownEvent; // Render_ContextImpl_Context.h:38
    void shutdownRendering_NoLock();
public:
    bool HasShutdownEvent() const { return pShutdownEvent != 0; }
    void ShutdownRendering(RenderNotify*) {
        Lock::Locker lock(&pCaptureLock->LockObject);
        shutdownRendering_NoLock();
    }
};

class RenderNotify {
    struct ContextNode : ListNode<ContextNode> { Context* pContext; };
    List<ContextNode> ActiveContextSet;
public:
    virtual void ServiceQueues();
};

// src: PC_PDB_2019 0x142140e10
void RenderNotify::ServiceQueues() {
    ContextNode* node = ActiveContextSet.GetFirst();
    while (!ActiveContextSet.IsNull(node)) {
        ContextNode* current = node;
        node = ActiveContextSet.GetNext(node);
        if (current->pContext->HasShutdownEvent())
            current->pContext->ShutdownRendering(this);
    }
}
}}}
}   // namespace f4m_142140e10
