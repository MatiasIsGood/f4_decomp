// src/f4staging/f4blk_140080000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <new>
#include "Setting.h"

// @f4 0x14008a260
namespace f4m_14008a260 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct AllocatorContext
{
    AllocatorContext(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~AllocatorContext() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

void* AllocateDefaultAlignedBytes(size_t size);
void DispatchIfValid(const void* source, void* argument, void* result);

class BSReadWriteLock
{
public:
    void UnlockWrite();

    uint32_t threadID;
    uint32_t lockCount;
};

void FUN_141b109b0(BSReadWriteLock* lock);

struct BSAutoWriteLock
{
    BSAutoWriteLock(BSReadWriteLock* a_lock) : lock(a_lock) { FUN_141b109b0(lock); }
    ~BSAutoWriteLock()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
};

class RefCountedObject
{
public:
    virtual void Destroy(uint32_t flags);

    long refCount;
};

struct ObjectPtr
{
    ObjectPtr() : ptr(0) {}
    ~ObjectPtr()
    {
        RefCountedObject* old = ptr;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            old->Destroy(1);
    }

    RefCountedObject* ptr;
};

class BSExtraData
{
public:
    virtual ~BSExtraData();

    BSExtraData* next;
    uint16_t unk10;
    uint8_t type;
};

class ExtraBA : public BSExtraData
{
public:
    uint64_t unk18;
    void* value;
};

struct PresenceBits
{
    bool HasType(uint32_t extraType) const
    {
        return ((bits[extraType >> 3] >> (extraType & 7)) & 1) != 0;
    }

    uint8_t bits[0x18];
};

class BaseExtraList
{
public:
    BSExtraData* GetByTypeImpl(uint8_t extraType) const
    {
        BSExtraData* found = 0;
        bool present = false;
        if (presence)
            present = presence->HasType(extraType);
        if (present) {
            for (BSExtraData* data = head; data && !found; data = data->next) {
                if (data->type == extraType)
                    found = data;
            }
        }
        return found;
    }

    BSExtraData* head;
    BSExtraData** tail;
    PresenceBits* presence;
};

class ExtraDataList;
ExtraBA* FUN_1400c5c20(void* memory, void* owner, RefCountedObject* object);
void FUN_140080410(BaseExtraList* list, BSExtraData* data);
void FUN_140089dc0(ExtraDataList* list, BSExtraData* source, void* owner, ObjectPtr* object);

class ExtraDataList
{
public:
    void* FUN_14008a260(void* owner, bool notify);

    uint64_t unk00;
    BaseExtraList extraData;
    BSReadWriteLock lock;
};

void* ExtraDataList::FUN_14008a260(void* owner, bool notify)
{
    AllocatorContext context(0x5e);
    BSAutoWriteLock locker(&lock);
    ExtraBA* extra = static_cast<ExtraBA*>(extraData.GetByTypeImpl(0xba));
    if (!extra && owner) {
        BSExtraData* source = extraData.GetByTypeImpl(0x35);
        if (source) {
            ObjectPtr object;
            DispatchIfValid(source, owner, &object);
            if (object.ptr) {
                void* memory = AllocateDefaultAlignedBytes(sizeof(ExtraBA));
                extra = memory ? FUN_1400c5c20(memory, owner, object.ptr) : 0;
                FUN_140080410(&extraData, extra);
            }
            if (notify)
                FUN_140089dc0(this, source, owner, &object);
        }
    }
    return extra ? extra->value : 0;
}
}   // namespace f4m_14008a260

// @f4 0x14008a4c0
namespace f4m_14008a4c0 {
// The engine heap.  src: PC_PDB_2019 (MemoryManager)
class MemoryManager {
public:
    static MemoryManager& Instance();

    // src: PC_PDB_2019 0x141b0efd0
    void* Allocate(size_t size, uint32_t alignment, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

inline MemoryManager& MemoryManager::Instance()
{
    if (DAT_1438cce00 != 2) {
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// A reader/writer lock.  src: PC_PDB_2019
class BSReadWriteLock {
public:
    // src: PC_PDB_2019 0x141b109b0
    void LockForWrite();
    // src: PC_PDB_2019 0x141b10c00
    void UnlockWrite();

    uint32_t threadID;
    uint32_t lockCount;
};

// Write-lock policy of BSAutoLock.  src: PC_PDB_2019 (BSAutoLockWriteLockPolicy<BSReadWriteLock>)
template <class T>
struct BSAutoLockWriteLockPolicy {
    static void Lock(T& lock) { lock.LockForWrite(); }
    static void Unlock(T& lock) { lock.UnlockWrite(); }
};

// Reference-count policy of BSTSmartPointer.  src: PC_PDB_2019
struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* object)
    {
        object->IncRef();
    }

    template <class T>
    static void Release(T* object)
    {
        if (object->DecRef() == 0) {
            object->DeleteThis(1);
        }
    }
};

// A reference-counted pointer.  src: PC_PDB_2019
template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer& operator=(T* other)
    {
        T* old = object;
        if (other != old) {
            if (other) {
                RefCountPolicy::Acquire(other);
            }
            object = other;
            if (old) {
                RefCountPolicy::Release(old);
            }
        }
        return *this;
    }

    T* object;
};

// Instance data of an object; reference counted.  src: PC_PDB_2019 (class name)
class TBO_InstanceData {
public:
    virtual void DeleteThis(uint32_t flags);

    void IncRef() { _InterlockedIncrement(&refCount); }
    uint32_t DecRef() { return _InterlockedDecrement(&refCount); }

    long refCount;  // 08
};

class TESBoundObject;

// src: PC_PDB_2019 (EXTRA_DATA_TYPE; enumerator name reasoned)
enum EXTRA_DATA_TYPE {
    kExtraInstanceData = 0xBA
};

// One entry of an extra data list.  src: RTTI (BSExtraData)
class BSExtraData {
public:
    virtual ~BSExtraData();

    BSExtraData* next;  // 08
    uint16_t unk10;
    uint8_t type;       // 12
};

// src: RTTI (ExtraInstanceData)
class ExtraInstanceData : public BSExtraData {
public:
    // src: PC_PDB_2019 0x1400c5c20
    ExtraInstanceData(const TESBoundObject* baseObject, TBO_InstanceData* instanceData);

    const TESBoundObject* baseObject;              // 18
    BSTSmartPointer<TBO_InstanceData> instanceData;  // 20
};

// Bit set of the extra data types present in a list.  src: PC_PDB_2019 (PresenceBitfield)
class PresenceBitfield {
public:
    bool HasType(uint32_t extraType) const
    {
        return ((bits[extraType >> 3] >> (extraType & 7)) & 1) != 0;
    }

    uint8_t bits[0x18];
};

// src: PC_PDB_2019 (BaseExtraList)
class BaseExtraList {
public:
    BSExtraData* GetByTypeImpl(uint8_t extraType) const
    {
        BSExtraData* found = 0;
        bool present = false;
        if (presence)
            present = presence->HasType(extraType);
        if (present) {
            for (BSExtraData* data = head; data && !found; data = data->next) {
                if (data->type == extraType)
                    found = data;
            }
        }
        return found;
    }

    // src: PC_PDB_2019 0x140080410
    BSExtraData* AddExtra(BSExtraData* extra);

    BSExtraData* head;           // 00
    BSExtraData** tail;          // 08
    PresenceBitfield* presence;  // 10
};

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList {
public:
    // src: PC_PDB_2019 0x14008a4c0
    void SetInstanceData(TBO_InstanceData* apInstanceData, const TESBoundObject* apBaseObject);

    uint64_t unk00;
    BaseExtraList extraData;  // 08
    BSReadWriteLock lock;     // 20
};

// src: PC_PDB_2019 0x14008a4c0
void ExtraDataList::SetInstanceData(TBO_InstanceData* apInstanceData, const TESBoundObject* apBaseObject)
{
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> locker(lock);
    ExtraInstanceData* extra = static_cast<ExtraInstanceData*>(extraData.GetByTypeImpl(kExtraInstanceData));
    if (extra) {
        extra->instanceData = apInstanceData;
        extra->baseObject = apBaseObject;
    } else {
        extraData.AddExtra(new (MemoryManager::Instance().Allocate(sizeof(ExtraInstanceData), 0, false)) ExtraInstanceData(apBaseObject, apInstanceData));
    }
}
}   // namespace f4m_14008a4c0

// @f4 0x14008a960
namespace f4m_14008a960 {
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
    kExtraData_HeadingTarget = 0x45
};


// src: PC_PDB_2019 (class name).  The reference count's low 10 bits count references.
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    volatile long m_uiRefCount;
};

// src: PC_PDB_2019 (class name).  Reasoned layout.
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();

    uint8_t unk08[0x20 - 0x08];
    BSHandleRefObject kHandleRef;

    void DecRefCount() { kHandleRef.DecRefCount(); }
};

// A TESObjectREFR member that refreshes its head tracking (bound in the shared symbol map)
void FUN_1403f4c10(TESObjectREFR* apRef, bool abUpdate);

template <class T>
class NiPointer {
public:
    struct Adopt {
    };

    NiPointer(T* apObject, Adopt) : m_pObject(apObject) {}
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle to a reference (BSPointerHandle<TESObjectREFR>).  src: PC_PDB_2019 (class name)
class ObjectRefHandle {
public:
    ObjectRefHandle(const ObjectRefHandle& arHandle) : uiHandle(arHandle.uiHandle) {}

    uint32_t uiHandle;
};

// BSPointerHandleManagerInterface<TESObjectREFR>::GetSmartPointer (bound; returns the reference with a count taken)
bool FUN_14000ab60(ObjectRefHandle& arHandle, TESObjectREFR*& arpRef);

// src: PC_PDB_2019 (class name)
class BSExtraData {
public:
    BSExtraData() : pNext(nullptr) {}
    virtual ~BSExtraData();

    static void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
    static void operator delete(void* pvMem);

    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t ucType;
};

// src: PC_PDB_2019 (class name).  Reasoned layout.
class ExtraHeadingTarget : public BSExtraData {
public:
    explicit ExtraHeadingTarget(ObjectRefHandle ahTarget) : uiTarget(ahTarget.uiHandle) { usFlags = 0; ucType = kExtraData_HeadingTarget; }
    virtual ~ExtraHeadingTarget();

    void SetTarget(ObjectRefHandle ahTarget) { uiTarget = ahTarget.uiHandle; }

    uint32_t uiTarget;
};

// ExtraDataList::GetByType (bound in the shared symbol map)
BSExtraData* FUN_1400436a0(class ExtraDataList* apList, uint8_t aeType);

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    BSExtraData* AddExtra(BSExtraData* apExtra);
    bool RemoveExtra(uint8_t aeType);
    void SetHeadTrackTargetExtra(ObjectRefHandle ahRef);
};

// src: PC_PDB_2019 0x14008a960
void ExtraDataList::SetHeadTrackTargetExtra(ObjectRefHandle ahRef)
{
    ScopedMemoryContext context(94);
    TESObjectREFR* pLookup = nullptr;
    FUN_14000ab60(ahRef, pLookup);
    NiPointer<TESObjectREFR> spRef(pLookup, NiPointer<TESObjectREFR>::Adopt());
    if (spRef) {
        ExtraHeadingTarget* pExtra = static_cast<ExtraHeadingTarget*>(FUN_1400436a0(this, kExtraData_HeadingTarget));
        if (pExtra) {
            pExtra->SetTarget(ahRef);
        } else {
            AddExtra(new ExtraHeadingTarget(ahRef));
        }
        FUN_1403f4c10(spRef, true);
    } else {
        RemoveExtra(kExtraData_HeadingTarget);
    }
}
}   // namespace f4m_14008a960

// @f4 0x14008abd0
namespace f4m_14008abd0 {
extern char DAT_1438cc980[];          // the memory manager's storage
extern unsigned int DAT_1438cce00;    // its initialisation fence

// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// src: PC_PDB_2019 (MemoryManager)
class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *(MemoryManager*)DAT_1438cc980;
    }

    void* Allocate(size_t aSize, unsigned int aAlignment, bool abAligned) throw();

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence) throw();
};

// Sets the thread's memory context for a scope.  Reasoned name.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : iHandle(arHandle.iHandle) {}

    uint32_t iHandle;
};

// src: PC_PDB_2019 (BSPointerHandle<T, Handle>)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

class TESObjectREFR;

// src: PC_PDB_2019 (EXTRA_DATA_TYPE)
enum EXTRA_DATA_TYPE
{
    kOriginalReference = 0x20
};

// src: PC_PDB_2019 (BSExtraData)
class BSExtraData
{
public:
    BSExtraData(EXTRA_DATA_TYPE aeType) : pNext(0), usFlags(0), eType((unsigned char)aeType) {}
    virtual ~BSExtraData();

    static void* operator new(size_t aSize) { return MemoryManager::GetSingleton().Allocate(aSize, 0, false); }

    BSExtraData* pNext;         // 08
    unsigned short usFlags;     // 10
    unsigned char eType;        // 12
};

// src: PC_PDB_2019 (ExtraOriginalReference)
class ExtraOriginalReference : public BSExtraData
{
public:
    ExtraOriginalReference(BSPointerHandle<TESObjectREFR> ahRef) : BSExtraData(kOriginalReference), hRef(ahRef) {}
    virtual ~ExtraOriginalReference();

    BSPointerHandle<TESObjectREFR> hRef;   // 18
};

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    void SetOriginalReferenceExtra(BSPointerHandle<TESObjectREFR> ahRef);

    BSExtraData* AddExtra(BSExtraData* apExtra);
};

// src: PC_PDB_2019 (ExtraDataList::GetByType returns struct BSExtraData*; class-key mismatch, so called by address)
BSExtraData* FUN_1400436a0(ExtraDataList* apList, unsigned char aeType);

// src: PC_PDB_2019 0x14008abd0 (Shared/ExtraData/ExtraDataList.cpp)
// Stores the original reference's handle in the list's ExtraOriginalReference, creating the extra data when needed.
void ExtraDataList::SetOriginalReferenceExtra(BSPointerHandle<TESObjectREFR> ahRef)
{
    MemoryContextScope scope(0x5e);
    ExtraOriginalReference* pExtra = (ExtraOriginalReference*)FUN_1400436a0(this, kOriginalReference);
    if (pExtra)
        pExtra->hRef = ahRef;
    else
        AddExtra(new ExtraOriginalReference(ahRef));
}
}   // namespace f4m_14008abd0
