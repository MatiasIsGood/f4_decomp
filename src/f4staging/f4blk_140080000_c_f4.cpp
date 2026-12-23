// src/f4staging/f4blk_140080000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "Setting.h"
#include "BSSimpleList.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x14008c230
namespace f4m_14008c230 {
// src: PC_PDB_2019 0x14008c230

// Files the allocations of a scope under one memory context.
struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }

    uint32_t uiPrevious;
};

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : uiHandle(arOther.uiHandle) {}
    bool operator==(const BSUntypedPointerHandle& arOther) const { return uiHandle == arOther.uiHandle; }
    operator bool() const { return uiHandle != 0; }

    uint32_t uiHandle;
};

class TESObjectREFR;

template <class T, class Handle>
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : Handle(arOther) {}
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

class BSExtraData {
public:
    void* pVtable;
    BSExtraData* pNext;
    uint8_t ucType;
};

class ExtraEnableStateChildren : public BSExtraData {
public:
    ExtraEnableStateChildren();
    static void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }
    static void operator delete(void* pMemory) { MemoryManager::Instance().Deallocate(pMemory, false); }

    BSSimpleList<ObjectRefHandle> kChildren;
};

template <class T>
struct SimpleListNode {
    SimpleListNode(const T& arItem) : m_item(arItem), m_pkNext(0) {}
    static void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }
    static void operator delete(void* pMemory) { MemoryManager::Instance().Deallocate(pMemory, false); }

    T m_item;
    BSSimpleList<T>* m_pkNext;
};

class ExtraDataList {
public:
    BSExtraData* FUN_1400436a0(uint8_t aucType);  // GetByType (the game declares BSExtraData as a struct here)
    BSExtraData* AddExtra(BSExtraData* apExtra);
    void AddEnableStateChild(ObjectRefHandle ahChild);

    uint32_t uiRefCount;
    uint8_t kExtraData[24];
    uint64_t kExtraRWLock;
};

template <class T>
__forceinline bool ListContains(BSSimpleList<T>* apList, const T& arItem)
{
    for (BSSimpleList<T>* pNode = apList; pNode; pNode = pNode->m_pkNext) {
        if (pNode->m_item == arItem)
            return true;
    }
    return false;
}

template <class T>
__forceinline void ListAddHead(BSSimpleList<T>* apList, const T& arItem)
{
    if (!apList->m_item) {
        apList->m_item = arItem;
    } else {
        BSSimpleList<T>* pNew = reinterpret_cast<BSSimpleList<T>*>(new SimpleListNode<T>(apList->m_item));
        pNew->m_pkNext = apList->m_pkNext;
        apList->m_pkNext = pNew;
        apList->m_item = arItem;
    }
}

void ExtraDataList::AddEnableStateChild(ObjectRefHandle ahChild)
{
    MemoryContextScope kScope(94);
    if (ahChild) {
        ExtraEnableStateChildren* pChildren = static_cast<ExtraEnableStateChildren*>(FUN_1400436a0(0x37));
        if (!pChildren) {
            pChildren = new ExtraEnableStateChildren;
            AddExtra(pChildren);
        }
        if (!ListContains((&pChildren->kChildren), ahChild) && ahChild)
            ListAddHead((&pChildren->kChildren), ahChild);
    }
}
}   // namespace f4m_14008c230

// @f4 0x14008c390
namespace f4m_14008c390 {
typedef uint64_t vfunc_t(...);

class BSExtraData;
class BSReadWriteLock;
class BaseExtraList;
class ExtraDataList;
void FUN_14008c390(uint8_t *self,uint8_t *a2);
class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();
};
class BaseExtraList {
public:
    BSExtraData * UnlinkExtra(unsigned char);
};
class ExtraDataList {
public:
    BSExtraData * GetExtraData(unsigned char) const;
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;

void FUN_1400b4530(uint8_t *, uint8_t *, vfunc_t *, uint8_t *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};
void FUN_14008c390(uint8_t *self,uint8_t *a2)
{
    struct { uint8_t *v; } w_this_00;
    uint8_t *v2;

    MemoryContextScope ctx0(0x5e);
    if (*(int *)a2 != 0) {
        v2 = ((uint8_t *)(((ExtraDataList *)(self))->GetExtraData('7')));
        if (v2 != (uint8_t *)0x0) {
            FUN_1400b4530((uint8_t *)(v2 + 0x18),a2, (vfunc_t *)0x0,(uint8_t *)0x0);
            if ((*(int64_t *)(v2 + 0x20) == 0) && (*(int *)(v2 + 0x18) == 0)) {
                w_this_00.v = (uint8_t *)(self + 0x20);
                ((BSReadWriteLock *)(w_this_00.v))->LockForWrite();
                v2 = ((uint8_t *)(((BaseExtraList *)((uint8_t *)(self + 8)))->UnlinkExtra((uint8_t)v2[0x12])));
                if (v2 != (uint8_t *)0x0) {
                    ((void (*)(uint8_t *, uint64_t))((vfunc_t *)**(uint64_t **)v2))(v2,1);
                }
                if (w_this_00.v != (uint8_t *)0x0) {
                    ((BSReadWriteLock *)(w_this_00.v))->UnlockWrite();
                }
            }
        }
        else {
        }
        return;
    }
    return;
}
}   // namespace f4m_14008c390

// @f4 0x14008c560
namespace f4m_14008c560 {
extern "C" {
    extern __declspec(thread) uint32_t DAT_146a8c9c0;
    extern char DAT_1438cc980[];
    extern uint32_t DAT_1438cce00;
}

struct ScopedContextGuard {
    uint32_t saved;
    ScopedContextGuard(uint32_t ctx) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = ctx; }
    ~ScopedContextGuard() { DAT_146a8c9c0 = saved; }
};

class TESObjectREFR;

template <uint32_t BITS, uint32_t GEN_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : handle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : handle(other.handle) {}
    BSUntypedPointerHandle& operator=(const BSUntypedPointerHandle& other) {
        handle = other.handle;
        return *this;
    }

    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
};

class MemoryManager {
protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);

public:
    void* Allocate(size_t size, unsigned int alignment, bool aligned);

    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
};

class BSExtraData {
public:
    virtual ~BSExtraData() {}

    static void* operator new(size_t size) {
        return MemoryManager::GetSingleton()->Allocate(size, 0, false);
    }

    BSExtraData(uint8_t aType) : next(0), pad10(0), type(aType) {}

    BSExtraData* next;
    uint16_t pad10;
    uint8_t type;
};

class ExtraAttachRef : public BSExtraData {
public:
    ExtraAttachRef() : BSExtraData(0xac), attachRef() {}

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > attachRef;
};

class ExtraDataList {
public:
    BSExtraData* AddExtra(BSExtraData* extra);
    bool RemoveExtra(uint8_t type);

    void SetAttachRef(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef);

    uint8_t pad[40];
};

extern "C" BSExtraData* FUN_1400436a0(ExtraDataList* self, uint8_t type);

// src: PC_PDB_2019 0x14008c560
void ExtraDataList::SetAttachRef(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef) {
    ScopedContextGuard guard(0x5e);

    if (ahRef.handle != 0) {
        ExtraAttachRef* extra = static_cast<ExtraAttachRef*>(FUN_1400436a0(this, 0xac));
        if (!extra) {
            extra = new ExtraAttachRef();
            AddExtra(extra);
        }
        extra->attachRef = ahRef;
    } else {
        RemoveExtra(0xac);
    }
}
}   // namespace f4m_14008c560

// @f4 0x14008c760
namespace f4m_14008c760 {
// The thread's current memory context.
extern __declspec(thread) int DAT_146a8c9c0;

// Switches the thread's memory context for the lifetime of the object.
struct MemoryContextTracker {
    explicit MemoryContextTracker(int context) : savedContext(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextTracker() { DAT_146a8c9c0 = savedContext; }

    int savedContext;
};

class BSExtraData;

class MemoryManager {
    friend class BSExtraData;

public:
    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
};

// The memory manager's storage and its initialisation fence.
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class NiPoint4 {
public:
    NiPoint4& operator=(const NiPoint4& arPt)
    {
        Set(arPt.x, arPt.y, arPt.z, arPt.w);
        return *this;
    }
    void Set(float fX, float fY, float fZ, float fW)
    {
        x = fX;
        y = fY;
        z = fZ;
        w = fW;
    }

    float x;
    float y;
    float z;
    float w;
};

class NiMatrix3 {
public:
    NiPoint4 entry[3];
};

class NiPoint3 {
public:
    NiPoint3& operator=(const NiPoint3& pt)
    {
        x = pt.x;
        y = pt.y;
        z = pt.z;
        return *this;
    }

    float x;
    float y;
    float z;
};


class NiTransform {
public:
    NiTransform() : m_fScale(1.0f) {}

    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class BSExtraData {
public:
    static void* operator new(size_t auiSize)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager::UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980)->Allocate(auiSize, 0, false);
    }
    static void operator delete(void*) {}

    explicit BSExtraData(uint8_t aucType) : pNext(0), usFlags(0), ucType(aucType) {}
    virtual ~BSExtraData();

    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t ucType;
};

// The references attached to this one, and the attach node's initial transform.
class ExtraAttachRefChildren : public BSExtraData {
public:
    struct Data {
        Data() : uiChildCount(0), pAttachNode(0) { kInitialTransform.m_fScale = -1.0f; }

        void* pChildren;
        NiTransform kInitialTransform;
        uint32_t uiChildCount;
        void* pAttachNode;
    };

    ExtraAttachRefChildren() : BSExtraData(0xad), kData() {}
    virtual ~ExtraAttachRefChildren();

    Data kData;
};

class ExtraDataList {
public:
    enum { kAttachRefChildren = 0xad };

    BSExtraData* FUN_1400436a0(uint8_t aucType);  // GetByType
    BSExtraData* AddExtra(BSExtraData* apExtra);
    void SetAttachNodeInitialTransform(const NiTransform& arTrans);
};

// Records the attach node's initial transform, adding the attach-children extra when needed.  src: PC_PDB_2019 0x14008c760
void ExtraDataList::SetAttachNodeInitialTransform(const NiTransform& arTrans)
{
    MemoryContextTracker tracker(0x5e);
    ExtraAttachRefChildren* pExtra = static_cast<ExtraAttachRefChildren*>(FUN_1400436a0(kAttachRefChildren));
    if (!pExtra) {
        pExtra = new ExtraAttachRefChildren();
        AddExtra(pExtra);
    }
    pExtra->kData.kInitialTransform = arTrans;
}
}   // namespace f4m_14008c760

// @f4 0x14008cb10
namespace f4m_14008cb10 {
extern char DAT_1438cc980[];          // MemoryManager cbuffer
extern unsigned int DAT_1438cce00;    // MemoryManager uiinitFence

// src: PC_PDB_2019 (member names)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t size, unsigned int alignment, bool alignedBlock);
    void Deallocate(void* pBlock, bool alignedBlock);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

// Files this thread's allocations under a memory context until the end of the scope.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = uiPrevious; }

private:
    uint32_t uiPrevious;
};

enum EXTRA_DATA_TYPE {
    kExtraData_ItemDropper = 0x38
};

// src: PC_PDB_2019 (class name).  The reference count's upper bits hold the object's handle index.
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();

    volatile uint32_t m_uiRefCount;
};

// One slot of the reference handle table: in-use flag (bit 26), age (bits 21-25), then the object.  Reasoned layout.
struct HandleEntry {
    uint32_t uiBits;
    uint32_t pad04;
    BSHandleRefObject* pObject;
};

extern HandleEntry DAT_1438cd030[];   // BSPointerHandleManager<TESObjectREFR>'s handle table

// A handle to a reference (BSPointerHandle<TESObjectREFR>).  src: PC_PDB_2019 (class name)
class ObjectRefHandle {
public:
    ObjectRefHandle(const ObjectRefHandle& arHandle) : uiHandle(arHandle.uiHandle) {}

    // Whether the handle still names a live object (BSPointerHandleManagerInterface::IsValid).
    bool IsValid() const
    {
        const uint32_t uiIndex = uiHandle & 0x1fffff;
        const HandleEntry& kEntry = DAT_1438cd030[uiIndex];
        bool bValid = false;
        if ((kEntry.uiBits & (1 << 26)) && ((kEntry.uiBits ^ uiHandle) & 0x3e00000) == 0) {
            bValid = (kEntry.pObject->m_uiRefCount >> 11) == uiIndex;
        }
        return bValid;
    }

    uint32_t uiHandle;
};

// src: PC_PDB_2019 (class name)
class BSExtraData {
public:
    virtual ~BSExtraData();

    static void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
    static void operator delete(void* pvMem);

    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t ucType;
};

// src: PC_PDB_2019 (class name and constructor).  Reasoned field.
class ExtraItemDropper : public BSExtraData {
public:
    ExtraItemDropper();
    virtual ~ExtraItemDropper();

    uint32_t hDropper;
};

// ExtraDataList::GetByType (bound in the shared symbol map)
BSExtraData* FUN_1400436a0(class ExtraDataList* apList, uint8_t aeType);

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    BSExtraData* AddExtra(BSExtraData* apExtra);
    bool RemoveExtra(uint8_t aeType);
    void SetItemDropper(ObjectRefHandle ahDropper);
};

// src: PC_PDB_2019 0x14008cb10
void ExtraDataList::SetItemDropper(ObjectRefHandle ahDropper)
{
    ScopedMemoryContext context(94);
    if (ahDropper.IsValid()) {
        ExtraItemDropper* pExtra = static_cast<ExtraItemDropper*>(FUN_1400436a0(this, kExtraData_ItemDropper));
        if (!pExtra) {
            pExtra = new ExtraItemDropper();
            AddExtra(pExtra);
        }
        pExtra->hDropper = ahDropper.uiHandle;
    } else {
        RemoveExtra(kExtraData_ItemDropper);
    }
}
}   // namespace f4m_14008cb10

// @f4 0x14008cdf0
namespace f4m_14008cdf0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct BSIntrusiveRefCounted {
    uint64_t refCount;
};

struct BSHandleRefObject {
    void** vtable;
    volatile long refCount;
};

class TESObjectREFR {
public:
    char pad0[0x20];
    BSHandleRefObject refObject;
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
    NiPointer() throw() : m_pObject(0) {}
    ~NiPointer() throw()
    {
        if (m_pObject) {
            BSHandleRefObject* ref = &m_pObject->refObject;
            long old = _InterlockedExchangeAdd(&ref->refCount, -1);
            if (((old - 1) & 0x3ff) == 0)
                ((void (*)(BSHandleRefObject*))ref->vtable[1])(ref);
        }
    }
};

template <unsigned int IndexBits, unsigned int GenerationBits>
class BSUntypedPointerHandle {
public:
    unsigned int m_handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle(BSPointerHandle const&);
};

class HandleManager;

template <class T, class M = HandleManager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(
        BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
        NiPointer<T>& aOut) throw();
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > DroppedItemHandle;

extern "C" void FUN_1400b4530(
    BSSimpleList<DroppedItemHandle>* list,
    DroppedItemHandle const& item,
    void (*callback)(BSSimpleList<DroppedItemHandle>*, void*),
    void* arg) throw();

class BSExtraData {
public:
    virtual ~BSExtraData() throw();
    BSExtraData* next;
    uint16_t flags;
    uint8_t type;
    uint8_t pad13[5];
};

class ExtraDroppedItemList : public BSExtraData {
public:
    BSSimpleList<DroppedItemHandle> DroppedItemList;
};

class BaseExtraList {
public:
    BSExtraData* UnlinkExtra(uint8_t aeType) throw();
    BSExtraData* pData;
    char pad[0x10];
};

class BSReadWriteLock {
public:
    void LockForWrite() throw();
    void UnlockWrite() throw();
    uint32_t threadID;
    uint32_t lockCount;
};

template <class T>
struct BSAutoLockWriteLockPolicy {
    static void Lock(T& lock) { lock.LockForWrite(); }
    static void Unlock(T& lock) { lock.UnlockWrite(); }
};

class ExtraDataList : public BSIntrusiveRefCounted {
public:
    BSExtraData* GetExtraData(uint8_t aeType) const throw();
    void RemoveDroppedItem(DroppedItemHandle ahItem);

    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
};

struct AutoAllocContext {
    uint32_t prev;
    explicit AutoAllocContext(uint32_t ctx) : prev(DAT_146a8c9c0) { DAT_146a8c9c0 = ctx; }
    ~AutoAllocContext() { DAT_146a8c9c0 = prev; }
};

// src: PC_PDB_2019 0x14008cdf0
void ExtraDataList::RemoveDroppedItem(DroppedItemHandle ahItem)
{
    AutoAllocContext ctx(0x5e);
    {
        NiPointer<TESObjectREFR> item;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahItem, item);
        if (!item.m_pObject)
            return;
    }
    ExtraDroppedItemList* extra = static_cast<ExtraDroppedItemList*>(GetExtraData(0x39));
    if (extra) {
        FUN_1400b4530(&extra->DroppedItemList, ahItem, 0, 0);
        if (extra->DroppedItemList.m_pkNext == 0 && extra->DroppedItemList.m_item.m_handle == 0) {
            BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> lock(ExtraRWLock);
            delete ExtraData.UnlinkExtra(extra->type);
        }
    }
}
}   // namespace f4m_14008cdf0
