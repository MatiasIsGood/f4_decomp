// src/f4staging/f4blk_142140000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSimpleList.h"
#include <type_traits>
#include <Windows.h>

// @f4 0x142140070
namespace f4m_142140070 {
struct ListNode_142140070
{
    ListNode_142140070* prev;   
    ListNode_142140070* next;   
};

struct Container_142140070
{
    char pad00[0x88];
    ListNode_142140070* unk88;   
    char pad90[0x10];
    ListNode_142140070 nodeA0;   
};

void FUN_142140070(ListNode_142140070* node, Container_142140070* container)
{
    if (container->unk88 != node)
    {
        container->unk88 = node;

        ListNode_142140070* next = node->next;
        ListNode_142140070* self = &container->nodeA0;

        self->prev = next;
        self->next = (ListNode_142140070*)&node->next;

        node->next->next = self;
        node->next = self;
    }
}
}   // namespace f4m_142140070

// @f4 0x1421400b0
namespace f4m_1421400b0 {
bool FUN_142141b50(void* self, void** out, void* arg, int flags);
void FUN_142141d20(void* self, void* found, void* arg);

bool FUN_1421400b0(void* self, void* arg, int flags)
{
    void* found = 0;
    bool result = FUN_142141b50(self, &found, arg, flags);
    if (found != 0)
        FUN_142141d20(self, found, arg);
    return result;
}
}   // namespace f4m_1421400b0

// @f4 0x142140390
namespace f4m_142140390 {
namespace Scaleform {

struct AllocInfo;
class MemoryHeap {
public:
    struct HeapDesc;
    struct LimitHandler;
    virtual ~MemoryHeap();
    // These three heap methods precede CreateHeap in the interface.
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual18();
    virtual MemoryHeap* CreateHeap(const char*, const HeapDesc&);
    virtual void SetLimitHandler(LimitHandler*);
    virtual void SetLimit(size_t);
    virtual void AddRef();
    virtual void Release();
    virtual void* Alloc(size_t, const AllocInfo*);
    virtual void* Alloc(size_t, size_t, const AllocInfo*);
};


template<class T> struct ListNode {
    T* pPrev;
    T* pNext;
};
template<class T, class Base> class List {
public:
    Base Root;
};
template<class T, class Accessor> class List2 {
    T Root;
};

namespace Render {
class TreeCacheNode;
namespace ContextImpl {
class Context;
class Snapshot;
class EntryData;
struct EntryPage;
struct EntryChange;
struct EntryListAccessor;

// Member names outside EntryTable are inferred from page and list operations.
class Entry {
    union { EntryChange* pChange; Entry* pPrev; };
    union { size_t RefCount; Entry* pNext; };
    EntryData* pNative;
    TreeCacheNode* pRenderData;
    Entry* pParent;
    struct PropagateNode : ListNode<PropagateNode> {} Propagate;
};

struct EntryPageBase : ListNode<EntryPage> {};
struct SnapshotPage : ListNode<SnapshotPage> {
    EntryPage* pEntryPage;
    SnapshotPage* pOlder;
    SnapshotPage* pNewer;
    EntryData* pData[72]; // One data pointer for each entry in the page.

    static SnapshotPage* Clone(MemoryHeap* heap, SnapshotPage* source)
    {
        SnapshotPage* page = static_cast<SnapshotPage*>(heap->Alloc(sizeof(SnapshotPage), 16, 0));
        if (!page)
            return 0;
        page->pPrev = 0;
        page->pNext = 0;
        page->pEntryPage = source->pEntryPage;
        page->pOlder = source;
        page->pNewer = 0;
        memcpy(page->pData, source->pData, sizeof(page->pData));
        source->pNewer = page;
        return page;
    }
};

struct EntryPage : EntryPageBase {
    unsigned UseCount;
    Snapshot* pSnapshot;
    SnapshotPage* pSnapshotPage;
};

class EntryTable {
    Context* pContext;
    MemoryHeap* pHeap;
    List<EntryPage, EntryPageBase> EntryPages;
    List2<Entry, EntryListAccessor> FreeNodes;
    Snapshot* pActiveSnapshot;
public:
    void NextSnapshot(Snapshot* pnewSnapshot);
};

// src: PC_PDB_2019 0x142140390
void EntryTable::NextSnapshot(Snapshot* pnewSnapshot)
{
    for (EntryPage* page = EntryPages.Root.pNext; page != &EntryPages.Root; page = page->pNext) {
        page->pSnapshotPage = SnapshotPage::Clone(pHeap, page->pSnapshotPage);
        page->pSnapshot = pnewSnapshot;
    }
    pActiveSnapshot = pnewSnapshot;
}

} } }
}   // namespace f4m_142140390

// @f4 0x142140500
namespace f4m_142140500 {
// Empty stub: returns immediately without touching any state.
void FUN_142140500() {
}
}   // namespace f4m_142140500

// @f4 0x142140510
namespace f4m_142140510 {
// Empty stub: returns immediately without touching any state.
void FUN_142140510() {
}
}   // namespace f4m_142140510

// @f4 0x142140520
namespace f4m_142140520 {
// Empty stub: returns immediately without touching any state.
void FUN_142140520() {
}
}   // namespace f4m_142140520

// @f4 0x142140a80
namespace f4m_142140a80 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    Object3* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

struct Object3
{
    uint8_t pad0[0x10];
    Object4* m10; // +0x10
};

struct Object4
{
    uint8_t pad0[0x70];
    Object5* m70; // +0x70
};

struct Object5
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);
void FUN_142141e60(void*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);

void FUN_142140a80(Object* apArg1)
{
    Object2* sub = (Object2*)&apArg1->m8;
    if ((void*)sub->m8 != (void*)sub)
    {
        void* value2;
        Object5* value3;
        do
        {
            value2 = apArg1->m10->m10;
            value3 = apArg1->m10->m10->m70;
            EnterCriticalSection(&apArg1->m10->m10->m70->m10);
            FUN_142141e60(value2);
            LeaveCriticalSection(&value3->m10);
        } while ((void*)sub->m8 != (void*)sub);
    }
}
}   // namespace f4m_142140a80

// @f4 0x142140b20
namespace f4m_142140b20 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* criticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* criticalSection);

namespace Scaleform {

template <class T>
struct ListNode
{
    T* pPrev;
    T* pNext;

    void RemoveNode()
    {
        pPrev->pNext = pNext;
        pNext->pPrev = pPrev;
        pPrev = reinterpret_cast<T*>(~static_cast<uintptr_t>(0));
        pNext = reinterpret_cast<T*>(~static_cast<uintptr_t>(0));
    }
};

struct Lock
{
    uint64_t cs00;
    uint64_t cs08;
    uint64_t cs10;
    uint64_t cs18;
    uint64_t cs20;

    void DoLock() { EnterCriticalSection(&cs00); }
    void Unlock() { LeaveCriticalSection(&cs00); }

    struct Locker
    {
        Lock* pLock;
        Locker(Lock* plock) : pLock(plock) { pLock->DoLock(); }
        ~Locker() { pLock->Unlock(); }
    };
};

namespace Render {
namespace ContextImpl {

class Context;

struct ContextCaptureNotify : public ListNode<ContextCaptureNotify>
{
    virtual ~ContextCaptureNotify() {}
    Context* pOwnedContext;
};

struct ContextLock
{
    uint64_t unk00;
    uint64_t unk08;
    Lock LockObject;
};

class Context
{
public:
    uint64_t pHeap;
    void* CreateThreadId;
    uint64_t table00;
    uint64_t table08;
    uint64_t table10;
    uint64_t table18;
    uint64_t table20;
    uint64_t table28;
    uint64_t table30;
    uint64_t table38;
    uint64_t table40;
    uint64_t table48;
    uint64_t table50;
    uint64_t table58;
    ContextLock* pCaptureLock;

    void RemoveCaptureNotify(ContextCaptureNotify* notify);
};

// src: PC_PDB_2019 0x142140b20
void Context::RemoveCaptureNotify(ContextCaptureNotify* notify)
{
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
}   // namespace f4m_142140b20

// @f4 0x142140ba0
namespace f4m_142140ba0 {
// src: PC_PDB_2019 0x142140ba0

namespace Scaleform
{
    namespace Render
    {
        namespace ContextImpl
        {
            class Entry;
            struct EntryListAccessor;

            template <class T, class Accessor>
            class List2;

            // One link of an intrusive list: its neighbours and the payload that
            // follows them.
            struct ListLink
            {
                ListLink* pNext;        // +0x00
                ListLink* pPrev;        // +0x08
                char m_pad0[0x28];      // +0x10
            };

            class EntryPage
            {
            public:
                void RemoveEntriesFromList(List2<Entry, EntryListAccessor>* plist);

            private:
                char m_pad0[0x38];       // +0x00
                ListLink m_lists[72];    // +0x38
            };
        }
    }
}

void Scaleform::Render::ContextImpl::EntryPage::RemoveEntriesFromList(
    Scaleform::Render::ContextImpl::List2<Scaleform::Render::ContextImpl::Entry,
                                          Scaleform::Render::ContextImpl::EntryListAccessor>* plist)
{
    for (unsigned int i = 0; i < 72; ++i)
    {
        ListLink* pLink = &m_lists[i];
        pLink->pNext->pPrev = pLink->pPrev;
        pLink->pPrev->pNext = pLink->pNext;
    }
}
}   // namespace f4m_142140ba0

// @f4 0x142140c90
namespace f4m_142140c90 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x28];
    Object2* m28; // +0x28
    Object3* m30; // +0x30
};

struct Object2
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

struct Object3
{
    void* m0; // +0x0
};


int FUN_142140c90(void* apArg1, Object* apArg2)
{
    apArg2->m28->m8 = apArg2->m30;
    apArg2->m30->m0 = apArg2->m28;
    apArg2->m30 = 0;
    apArg2->m28 = 0;
    return 0;
}
}   // namespace f4m_142140c90

// @f4 0x142140cc0
namespace f4m_142140cc0 {
void FUN_142140cc0(int64_t *argument1)
{
  *(int64_t *)(*argument1 + 8) = argument1[1];
  *(int64_t *)argument1[1] = *argument1;
  *argument1 = -1;
  argument1[1] = -1;
  return;
}
}   // namespace f4m_142140cc0

// @f4 0x142140cf0
namespace f4m_142140cf0 {
void FUN_142140cf0(int64_t *argument1)
{
  *(int64_t *)(*argument1 + 8) = argument1[1];
  *(int64_t *)argument1[1] = *argument1;
  *argument1 = -1;
  argument1[1] = -1;
  return;
}
}   // namespace f4m_142140cf0

// @f4 0x142140d20
namespace f4m_142140d20 {
void FUN_142140d20(int64_t *argument1)
{
  *(int64_t *)(*argument1 + 0x18) = argument1[1];
  *(int64_t *)(argument1[1] + 0x10) = *argument1;
  *argument1 = -1;
  argument1[1] = -1;
  return;
}
}   // namespace f4m_142140d20

// @f4 0x142140d50
namespace f4m_142140d50 {
void FUN_142140d50(int64_t *argument1)
{
  *(int64_t *)(*argument1 + 8) = argument1[1];
  *(int64_t *)argument1[1] = *argument1;
  *argument1 = -1;
  argument1[1] = -1;
  return;
}
}   // namespace f4m_142140d50

// @f4 0x142140d80
namespace f4m_142140d80 {
void FUN_142140d80(int64_t *argument1)
{
  *(int64_t *)(*argument1 + 8) = argument1[1];
  *(int64_t *)argument1[1] = *argument1;
  *argument1 = -1;
  argument1[1] = -1;
  return;
}
}   // namespace f4m_142140d80

// @f4 0x142140db0
namespace f4m_142140db0 {
void FUN_142140db0(int64_t *argument1)
{
  *(int64_t *)(*argument1 + 8) = argument1[1];
  *(int64_t *)argument1[1] = *argument1;
  *argument1 = -1;
  argument1[1] = -1;
  return;
}
}   // namespace f4m_142140db0

// @f4 0x142140de0
namespace f4m_142140de0 {
void FUN_142140de0(int64_t *argument1)
{
  *(int64_t *)(*argument1 + 0x10) = argument1[1];
  *(int64_t *)(argument1[1] + 8) = *argument1;
  *argument1 = -1;
  argument1[1] = -1;
  return;
}
}   // namespace f4m_142140de0

// @f4 0x142140ea0
namespace f4m_142140ea0 {
// Empty stub: returns immediately without touching any state.
void FUN_142140ea0() {
}
}   // namespace f4m_142140ea0

// @f4 0x142140eb0
namespace f4m_142140eb0 {
namespace Scaleform {
namespace Render {
namespace ContextImpl {

struct EntryChange;

class Entry {
public:
    EntryChange* pChange;

    void SetChange(EntryChange* p);
};

// src: PC_PDB_2019 0x142140eb0
void Entry::SetChange(EntryChange* p) {
    pChange = p;
}

}  // namespace ContextImpl
}  // namespace Render
}  // namespace Scaleform
}   // namespace f4m_142140eb0

// @f4 0x142140ec0
namespace f4m_142140ec0 {
void FUN_142140ec0(int64_t *argument1,uint64_t argument2)
{
  uint64_t *value1;
  uint32_t value2;
  int64_t value3;

  value2 = *(uint32_t *)(argument1 + 1);
  value3 = *(int64_t *)(*argument1 + 0x20);
  value1 = (uint64_t *)(value3 + 0x28 + (uint64_t)value2 * 8);
  *value1 = *value1 & 1;
  value1 = (uint64_t *)(value3 + 0x28 + (uint64_t)value2 * 8);
  *value1 = *value1 | argument2;
  return;
}
}   // namespace f4m_142140ec0

// @f4 0x142140ee0
namespace f4m_142140ee0 {
struct FlagsArray_142140ee0
{
    uint64_t unk00;   
    uint64_t unk08;   
    uint64_t unk10;   
    uint64_t unk18;   
    uint64_t unk20;   
    uint64_t flags[1]; 
};

void FUN_142140ee0(FlagsArray_142140ee0* obj, uint32_t index, uint64_t value)
{
    obj->flags[index] &= 1;
    obj->flags[index] |= value;
}
}   // namespace f4m_142140ee0

// @f4 0x142140ef0
namespace f4m_142140ef0 {
// Store the next-entry link on the given list node.
void FUN_142140ef0(BSSimpleList<void*>* self, BSSimpleList<void*>* what) {
    self->m_pkNext = what;
}
}   // namespace f4m_142140ef0

// @f4 0x142140f00
namespace f4m_142140f00 {
// An entry in the context's doubly linked list. The list link occupies the
// first two pointer-sized words, with the forward link at offset 8.
struct FUN_Entry {
    void* pPrev;
    void* pNext;
    void* pNative;
    void* pRenderer;
    void* pParent;
    void* pChange;
    void* PNode;
};

// Point the entry's forward link at the supplied entry.
void FUN_142140f00(FUN_Entry* self, FUN_Entry* what)
{
    self->pNext = what;
}
}   // namespace f4m_142140f00

// @f4 0x142140f10
namespace f4m_142140f10 {
// src: PC_PDB_2019 0x142140f10
namespace Scaleform { namespace Render { namespace ContextImpl { class Entry; } } }
namespace Scaleform {
namespace Render {
namespace ContextImpl {
class EntryListAccessor {
public:
    static void SetPrev(class Scaleform::Render::ContextImpl::Entry *, class Scaleform::Render::ContextImpl::Entry *);
};
}
}
}

void Scaleform::Render::ContextImpl::EntryListAccessor::SetPrev(class Scaleform::Render::ContextImpl::Entry * arg0, class Scaleform::Render::ContextImpl::Entry * arg1)
{
    *reinterpret_cast<class Scaleform::Render::ContextImpl::Entry **>(const_cast<char*>(reinterpret_cast<const char*>(arg0))) = arg1;
}
}   // namespace f4m_142140f10

// @f4 0x142140f20
namespace f4m_142140f20 {
struct Obj_142140f20
{
    __int64 f;
};

void FUN_142140f20(Obj_142140f20* p, __int64 v)
{
    p->f = v;
}
}   // namespace f4m_142140f20

// @f4 0x142140f30
namespace f4m_142140f30 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    __int64 m18; // +0x18
};


void FUN_142140f30(Object* apArg1)
{
    apArg1->m18 = 0xbad;
}
}   // namespace f4m_142140f30

// @f4 0x142140f40
#pragma push_macro("WIN32_LEAN_AND_MEAN")
namespace f4m_142140f40 {
#define WIN32_LEAN_AND_MEAN

namespace Scaleform {

// src: PC_PDB_2019 for type names. Field names describe their inferred roles.
class MemoryHeap;
class AcquireInterface {
public:
    virtual ~AcquireInterface();
};

class RefCountImpl {
public:
    virtual ~RefCountImpl();

private:
    int RefCount;
};

class Waitable : public RefCountImpl {
public:
    virtual ~Waitable();

private:
    struct HandlerArray;
    HandlerArray* pHandlers;
};

class Mutex : public Waitable, public AcquireInterface {
private:
    class AlreadyLockedAcquireInterface : public AcquireInterface {
        Mutex* pMutex;
    };

    class MutexImpl;
    MutexImpl* pImpl;
    AlreadyLockedAcquireInterface AlreadyLocked;
};

class WaitCondition {
    class WaitConditionImpl;
    WaitConditionImpl* pImpl;
};

class Event : public Waitable {
public:
    Event(bool initialState, bool multiWait);
    virtual ~Event();
    bool Wait(unsigned delay = INFINITE);

private:
    Mutex StateMutex;
    WaitCondition StateWaitCondition;
    bool State;
    bool Temporary;
};

// Placement construction and destruction of the event.
extern void FUN_14203b1e0(Event* event, bool initialState, bool multiWait);
extern void FUN_14203b650(Event* event);

// src: PC_PDB_2019 List and ListNode names, circular intrusive list links.
template <class T>
struct ListNode {
    T* pPrev;
    T* pNext;

    void RemoveNode() {
        pPrev->pNext = pNext;
        pNext->pPrev = pPrev;
        pPrev = reinterpret_cast<T*>(~uintptr_t(0));
        pNext = reinterpret_cast<T*>(~uintptr_t(0));
    }
};

template <class T, class B = T>
class List {
public:
    T* GetFirst() const { return Root.pNext; }
    static T* GetNext(const T* node) { return node->pNext; }
    bool IsNull(const T* node) const { return node == static_cast<const T*>(&Root); }
    bool IsEmpty() const {
        const T* end = static_cast<const T*>(&Root);
        return Root.pNext == end;
    }

private:
    ListNode<B> Root;
};

namespace Render {

// src: PC_PDB_2019 ThreadCommand and ThreadCommandQueue names.
class ThreadCommand {
public:
    virtual ~ThreadCommand();
    virtual void Execute();
};

class ThreadCommandQueue {
public:
    virtual ~ThreadCommandQueue();
    virtual bool PushThreadCommand(ThreadCommand* command);
};

namespace ContextImpl {

// src: PC_PDB_2019 type names. The supporting field names are inferred from their roles.
class Context;
class Snapshot;
class RenderNotify;
struct EntryPage;

class Entry {
public:
    void clearHasRTHandle() { RenderDataAndFlags &= ~uintptr_t(1); }

private:
    void* pNative;
    Entry* pParent;
    uintptr_t RenderDataAndFlags;
};

class EntryTable {
    MemoryHeap* pHeap;
    Context* pContext;
    Snapshot* pActiveSnapshot;
    List<EntryPage> Pages;
    List<EntryPage> FreePages;
    List<Entry> FreeEntries;
    List<Entry> DestroyedEntries;
    size_t EntryCount;
};

class ContextCaptureNotify : public ListNode<ContextCaptureNotify> {
public:
    virtual ~ContextCaptureNotify();
    virtual void OnCapture();
    virtual void OnNextCapture(RenderNotify* renderer);
    virtual void OnShutdown(bool waitFlag);
};

class ContextLock : public RefCountImpl {
public:
    virtual ~ContextLock();

    void Lock() { EnterCriticalSection(&CaptureLock); }
    void Unlock() { LeaveCriticalSection(&CaptureLock); }

private:
    CRITICAL_SECTION CaptureLock;

public:
    Context* pContext;
};

class RenderNotify {
public:
    virtual ~RenderNotify();

    struct ContextNode : ListNode<ContextNode> {
        Context* pContext;
    };

private:
    friend class Context;
    List<ContextNode> ActiveContexts;
    ThreadCommandQueue* pCommandQueue;
    ThreadCommand ServiceCommand;
};

class RTHandle {
public:
    struct HandleData : RefCountImpl, ListNode<HandleData> {
        virtual ~HandleData();

        enum HandleState {
            PreCapture,
            Valid,
            Dead
        };

        ContextLock* pContextLock;
        HandleState State;
        Entry* pEntry;
    };
};

class CaptureLockScope {
public:
    explicit CaptureLockScope(ContextLock* lock) : pLock(lock) { pLock->Lock(); }
    ~CaptureLockScope() { pLock->Unlock(); }

private:
    ContextLock* pLock;
};

// src: PC_PDB_2019 Context layout and member names.
class Context {
public:
    void Shutdown(bool waitFlag);

private:
    void handleFinalizingSnaphot();
    void shutdownRendering_NoLock();

    void clearRTHandleList() {
        while (!RTHandleList.IsEmpty()) {
            RTHandle::HandleData* handle = RTHandleList.GetFirst();
            handle->RemoveNode();
            Entry* entry = handle->pEntry;
            handle->State = RTHandle::HandleData::Dead;
            if (entry)
                entry->clearHasRTHandle();
            handle->pEntry = nullptr;
        }
    }

    MemoryHeap* pHeap;
    void* CreateThreadId;
    EntryTable Table;
    ContextLock* pCaptureLock;
    List<ContextCaptureNotify> CaptureNotifyList;
    RenderNotify* pRenderer;
    bool MultiThreadedUse;
    bool NextCaptureCalledInFrame;
    volatile bool CaptureCalled;
    volatile bool DIChangesRequired;
    volatile bool ShutdownRequested;
    Event* volatile pShutdownEvent;
    RenderNotify::ContextNode RenderNode;
    List<RTHandle::HandleData> RTHandleList;
    Snapshot* pSnapshots[4];
    uint64_t SnapshotFrameIds[4];
    uint64_t FinalizedFrameId;
};

// src: PC_PDB_2019 0x142140f40
void Context::Shutdown(bool waitFlag) {
    for (ContextCaptureNotify* notify = CaptureNotifyList.GetFirst();
         !CaptureNotifyList.IsNull(notify);) {
        ContextCaptureNotify* next = CaptureNotifyList.GetNext(notify);
        notify->OnShutdown(waitFlag);
        notify = next;
    }
    DIChangesRequired = false;

    for (;;) {
        bool wait = false;
        {
            ContextLock* lock = pCaptureLock;
            lock->Lock();
            handleFinalizingSnaphot();
            ShutdownRequested = true;
            if (waitFlag) {
                if (pRenderer != nullptr) {
                    if (MultiThreadedUse != false)
                        wait = true;
                    else
                        shutdownRendering_NoLock();
                }
                if (!wait) {
                    clearRTHandleList();
                    pCaptureLock->pContext = nullptr;
                }
            }
            lock->Unlock();
        }

        if (!wait)
            return;

        std::aligned_storage<sizeof(Event), __alignof(Event)>::type eventStorage;
        Event* waitEvent = reinterpret_cast<Event*>(&eventStorage);
        FUN_14203b1e0(waitEvent, false, false);
        {
            ContextLock* lock = pCaptureLock;
            lock->Lock();
            if (pRenderer != nullptr) {
                pShutdownEvent = waitEvent;
                if (pRenderer->pCommandQueue)
                    pRenderer->pCommandQueue->PushThreadCommand(&pRenderer->ServiceCommand);
            } else {
                wait = false;
            }
            lock->Unlock();
        }
        if (wait)
            waitEvent->Wait();
        FUN_14203b650(waitEvent);
    }
}

} // namespace ContextImpl
} // namespace Render
} // namespace Scaleform
}   // namespace f4m_142140f40
#pragma pop_macro("WIN32_LEAN_AND_MEAN")
