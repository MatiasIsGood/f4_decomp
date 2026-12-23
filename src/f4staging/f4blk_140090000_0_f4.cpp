// src/f4staging/f4blk_140090000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "BSSpinLock.h"
#include "Setting.h"
#include <intrin.h>
#include "NiRefObject.h"

// @f4 0x1400900d0
namespace f4m_1400900d0 {
class MemoryManager {
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
protected:
    static void UpdateInitState(char* buffer, uint32_t* fence);
public:
    static MemoryManager& GetSingleton();
};

extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton() {
    if (DAT_1438cce00 != 2)
        UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

// The memory context of the calling thread: allocations are tagged with it.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for the lifetime of the scope.
class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }

    uint32_t uiPrevious;
};

// The value of a handle that refers to nothing.
extern uint32_t DAT_1438cce04;

template <uint32_t INDEX_BITS, uint32_t AGE_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : uiHandle(aRhs.uiHandle) {}
    bool IsNull() const { return uiHandle == DAT_1438cce04; }

    uint32_t uiHandle;
};

class TESObjectREFR;

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle(const BSPointerHandle& aRhs) : Handle(aRhs) {}
};

class BSExtraData {
public:
    virtual ~BSExtraData();

    BSExtraData* pNext;
    uint16_t unk10;
    uint8_t type;
};

enum { kAcousticParent = 0xbc };

class ExtraAcousticParent : public BSExtraData {
public:
    ExtraAcousticParent();

    BSPointerHandle<TESObjectREFR> hParentSpace;
};

class BSIntrusiveRefCounted {
public:
    uint32_t refCount;
};

class BaseExtraList {
public:
    BSExtraData* head;
    void* flags;
    void* tail;
};

class BSReadWriteLock {
public:
    uint32_t writerThread;
    uint32_t lockCount;
};

// src: PC_PDB_2019 (40 bytes)
class ExtraDataList : public BSIntrusiveRefCounted {
public:
    BSExtraData* FUN_1400436a0(uint8_t type);
    BSExtraData* GetByType(uint8_t type) { return FUN_1400436a0(type); }
    BSExtraData* AddExtra(BSExtraData* extra);
    bool RemoveExtra(uint8_t type);
    void SetAcousticParent(BSPointerHandle<TESObjectREFR> aParentSpace);

    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
};

// src: PC_PDB_2019 0x1400900d0
void ExtraDataList::SetAcousticParent(BSPointerHandle<TESObjectREFR> aParentSpace)
{
    MemoryContextScope context(0x5e);
    if (!aParentSpace.IsNull()) {
        ExtraAcousticParent* pExtra = static_cast<ExtraAcousticParent*>(GetByType(kAcousticParent));
        if (!pExtra) {
            void* pMemory = MemoryManager::GetSingleton().Allocate(sizeof(ExtraAcousticParent), 0, false);
            pExtra = pMemory ? new (pMemory) ExtraAcousticParent : 0;
            AddExtra(pExtra);
        }
        pExtra->hParentSpace.uiHandle = aParentSpace.uiHandle;
    } else {
        RemoveExtra(kAcousticParent);
    }
}
}   // namespace f4m_1400900d0

// @f4 0x1400901f0
namespace f4m_1400901f0 {
// Files this thread's allocations under a memory context until the end of the scope.
class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = uiPrevious; }

private:
    uint32_t uiPrevious;
};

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

// src: PC_PDB_2019 (class and member names)
class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();
    void LockForWrite();
    void UnlockWrite();

    uint32_t uiWriterThread;
    volatile uint32_t uiLock;
};

template <class T>
struct BSAutoWriteLockPolicy {
    static void Lock(T& lock) { lock.LockForWrite(); }
    static void Unlock(T& lock) { lock.UnlockWrite(); }
};

enum EXTRA_DATA_TYPE {
    kExtraData_EncounterZone = 0x70
};

// src: PC_PDB_2019 (class name)
class BSExtraData {
public:
    explicit BSExtraData(uint8_t aeType) : pNext(nullptr), usFlags(0), ucType(aeType) {}
    virtual ~BSExtraData();

    static void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
    static void operator delete(void* pvMem);

    BSExtraData* pNext;  // 08
    uint16_t usFlags;    // 10
    uint8_t ucType;      // 12
};

class BGSEncounterZone;

// src: PC_PDB_2019 (class name)
class ExtraEncounterZone : public BSExtraData {
public:
    ExtraEncounterZone();
    virtual ~ExtraEncounterZone();

    BGSEncounterZone* pEncZone;  // 18
};

// src: PC_PDB_2019 (class and member names)
class BaseExtraList {
public:
    BSExtraData* AddExtra(BSExtraData* apExtra);
    BSExtraData* UnlinkExtra(uint8_t aeType);

    bool HasType(uint8_t aeType) const
    {
        if (!pPresenceBits)
            return false;
        return ((pPresenceBits[aeType >> 3] >> (aeType % 8)) & 1) != 0;
    }

    BSExtraData* GetByType(uint8_t aeType) const
    {
        BSExtraData* pFound = nullptr;
        if (HasType(aeType)) {
            for (BSExtraData* pExtra = pHead; pExtra && !pFound; pExtra = pExtra->pNext) {
                if (pExtra->ucType == aeType) {
                    pFound = pExtra;
                }
            }
        }
        return pFound;
    }

    BSExtraData* pHead;        // 00
    BSExtraData** ppTail;      // 08
    uint8_t* pPresenceBits;    // 10
};

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    void SetEncounterZone(BGSEncounterZone* apZone);

    uint64_t uiRefCount;           // 00
    BaseExtraList ExtraData;       // 08
    BSReadWriteLock ExtraRWLock;   // 20
};

// src: PC_PDB_2019 0x1400901f0
void ExtraDataList::SetEncounterZone(BGSEncounterZone* apZone)
{
    BSAutoLock<BSReadWriteLock, BSAutoWriteLockPolicy> kLock(ExtraRWLock);
    ScopedMemoryContext context(94);
    if (apZone) {
        ExtraEncounterZone* pExtra = static_cast<ExtraEncounterZone*>(ExtraData.GetByType(kExtraData_EncounterZone));
        if (pExtra) {
            pExtra->pEncZone = apZone;
        } else {
            pExtra = new ExtraEncounterZone();
            pExtra->pEncZone = apZone;
            ExtraData.AddExtra(pExtra);
        }
    } else if (ExtraData.HasType(kExtraData_EncounterZone)) {
        BSExtraData* pRemoved = ExtraData.UnlinkExtra(kExtraData_EncounterZone);
        if (pRemoved)
            delete pRemoved;
    }
}
}   // namespace f4m_1400901f0

// @f4 0x140090390
namespace f4m_140090390 {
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
    kExtraData_HeadingTarget = 0x45,
    kExtraData_Location = 0x89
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

// A handle to a reference (BSPointerHandle<TESObjectREFR>).  src: PC_PDB_2019 (class name)
class ObjectRefHandle {
public:
    ObjectRefHandle(const ObjectRefHandle& arHandle) : uiHandle(arHandle.uiHandle) {}

    bool operator==(unsigned int auiHandle) const { return uiHandle == auiHandle; }
    operator bool() const { return uiHandle != 0; }

    uint32_t uiHandle;
};

extern unsigned int DAT_1438cce04;  // the null reference handle value

// src: PC_PDB_2019 (class name)
class BSExtraData {
public:
    BSExtraData() : pNext(nullptr) {}
    explicit BSExtraData(uint8_t aeType) : pNext(nullptr), usFlags(0), ucType(aeType) {}
    virtual ~BSExtraData();

    static void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
    static void operator delete(void* pvMem);

    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t ucType;
};

class BGSLocation;

// src: PC_PDB_2019 (class name).  Reasoned layout.
class ExtraLocation : public BSExtraData {
public:
    explicit ExtraLocation(BGSLocation* apLocation);
    virtual ~ExtraLocation();

    BGSLocation* pLocation;  // 18
};

// ExtraDataList::GetByType (bound in the shared symbol map)
BSExtraData* FUN_1400436a0(class ExtraDataList* apList, uint8_t aeType);

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    BSExtraData* AddExtra(BSExtraData* apExtra);
    bool RemoveExtra(uint8_t aeType);
    void SetLocation(BGSLocation* apLoc);
};

// src: PC_PDB_2019 0x140090390
void ExtraDataList::SetLocation(BGSLocation* apLoc)
{
    ScopedMemoryContext context(94);
    if (apLoc) {
        ExtraLocation* pExtra = static_cast<ExtraLocation*>(FUN_1400436a0(this, kExtraData_Location));
        if (pExtra) {
            pExtra->pLocation = apLoc;
        } else {
            AddExtra(new ExtraLocation(apLoc));
        }
    } else {
        RemoveExtra(kExtraData_Location);
    }
}
}   // namespace f4m_140090390

// @f4 0x1400904a0
namespace f4m_1400904a0 {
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

// NiPoint3::ZERO
extern const NiPoint3 DAT_145c08da0;

class BGSLocation;

class BSExtraData {
public:
    static void* operator new(size_t auiSize)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager::UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980)->Allocate(auiSize, 0, false);
    }
    static void operator delete(void*) {}

    BSExtraData() : pNext(0), usFlags(0), ucType(0) {}
    virtual ~BSExtraData();

    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t ucType;
};

// The editor placement of a reference and the location it was placed in.
class ExtraStartingPosition : public BSExtraData {
public:
    ExtraStartingPosition(BGSLocation* apLoc)
    {
        kPosition = kRotation = DAT_145c08da0;
        pLocation = apLoc;
    }
    virtual ~ExtraStartingPosition();

    NiPoint3 kPosition;
    NiPoint3 kRotation;
    BGSLocation* pLocation;
};

class ExtraDataList {
public:
    enum { kStartingPosition = 0x0e };

    BSExtraData* FUN_1400436a0(uint8_t aucType);  // GetByType
    BSExtraData* AddExtra(BSExtraData* apExtra);
    void SetEditorLocation(BGSLocation* apLoc);
};

// Sets the editor location of the reference, adding the starting-position extra when needed.  src: PC_PDB_2019 0x1400904a0
void ExtraDataList::SetEditorLocation(BGSLocation* apLoc)
{
    MemoryContextTracker tracker(0x5e);
    ExtraStartingPosition* pExtra = static_cast<ExtraStartingPosition*>(FUN_1400436a0(kStartingPosition));
    if (pExtra)
        pExtra->pLocation = apLoc;
    else if (apLoc)
        AddExtra(new ExtraStartingPosition(apLoc));
}
}   // namespace f4m_1400904a0

// @f4 0x140090920
namespace f4m_140090920 {
// src: PDB 1.10.155 (base)
class NiObject : public NiRefObject
{
};

// src: PDB 1.10.155 (base)
class BSMultiBound : public NiObject
{
};

// src: PDB 1.10.155 (member, the constructors, the destructor, the conversion, Acquire, Release and their parameters)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arPtr) : m_pObject(Acquire(arPtr.m_pObject)) {}
    ~NiPointer() { Release(m_pObject); }

    T* Acquire(T* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }

    void Release(T* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155 (members)
class BSExtraData
{
public:
    virtual ~BSExtraData();

    BSExtraData* pNext;      // 08
    uint16_t usFlags;        // 10
    uint8_t cEtype;          // 12
    uint8_t unknown013[0x5];
};

// src: PDB 1.10.155 (member)
class ExtraMultiBound : public BSExtraData
{
public:
    NiPointer<BSMultiBound> spBound;  // 18
};

class ExtraDataList
{
public:
    BSExtraData* GetExtraData(uint8_t acType) const;
    BSMultiBound* GetMultiBound();
};

// src: PC_PDB_2019 0x140090920
BSMultiBound* ExtraDataList::GetMultiBound()
{
    ExtraMultiBound* pExtra = static_cast<ExtraMultiBound*>(GetExtraData(0x5E));
    return pExtra ? pExtra->spBound : NiPointer<BSMultiBound>();
}
}   // namespace f4m_140090920

// @f4 0x1400909d0
namespace f4m_1400909d0 {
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
    kExtraData_MultiBound = 0x5E
};


// src: PC_PDB_2019 (class and member names)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        long count = _InterlockedDecrement(&m_uiRefCount);
        if (count == 0) {
            DeleteThis();
        }
    }

    volatile long m_uiRefCount;
};

// Intrusive reference-counted pointer.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    NiPointer& operator=(T* pkObject)
    {
        T* pkOld = m_pObject;
        if (pkOld != pkObject) {
            if (pkObject) {
                pkObject->IncRefCount();
            }
            m_pObject = pkObject;
            if (pkOld) {
                pkOld->DecRefCount();
            }
        }
        return *this;
    }

    T* m_pObject;
};

class BSMultiBound : public NiRefObject {};

// src: PC_PDB_2019 (class name)
class BSExtraData {
public:
    explicit BSExtraData(uint8_t aeType) : pNext(nullptr), usFlags(0), ucType(aeType) {}
    virtual ~BSExtraData();

    static void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
    static void operator delete(void* pvMem);

    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t ucType;
};

// ExtraDataList::GetByType (bound in the shared symbol map)
BSExtraData* FUN_1400436a0(class ExtraDataList* apList, uint8_t aeType);

// src: PC_PDB_2019 (class name).  Reasoned layout.
class ExtraMultiBound : public BSExtraData {
public:
    ExtraMultiBound();
    virtual ~ExtraMultiBound();

    NiPointer<BSMultiBound> spMultiBound;  // 18
};

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    BSExtraData* AddExtra(BSExtraData* apExtra);
    bool RemoveExtra(uint8_t aeType);
    void SetMultiBound(BSMultiBound* apMultiBound);
};

// src: PC_PDB_2019 0x1400909d0
void ExtraDataList::SetMultiBound(BSMultiBound* apMultiBound)
{
    ScopedMemoryContext context(94);
    if (apMultiBound) {
        ExtraMultiBound* pExtra = static_cast<ExtraMultiBound*>(FUN_1400436a0(this, kExtraData_MultiBound));
        if (pExtra) {
            pExtra->spMultiBound = apMultiBound;
        } else {
            pExtra = new ExtraMultiBound();
            pExtra->spMultiBound = apMultiBound;
            AddExtra(pExtra);
        }
    } else {
        RemoveExtra(kExtraData_MultiBound);
    }
}
}   // namespace f4m_1400909d0

// @f4 0x140090b40
namespace f4m_140090b40 {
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
    kExtraData_OcclusionShape = 0x6d
};

// src: PC_PDB_2019 (class name)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        long count = _InterlockedDecrement(&m_uiRefCount);
        if (count == 0) {
            DeleteThis();
        }
    }

    volatile long m_uiRefCount;
};

// src: PC_PDB_2019 (class name)
class BSOcclusionShape : public NiRefObject {};

// src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* m_pObject;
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
class ExtraOcclusionShape : public BSExtraData {
public:
    ExtraOcclusionShape();
    virtual ~ExtraOcclusionShape();

    NiPointer<BSOcclusionShape> spData;
};

// ExtraDataList::GetByType (bound in the shared symbol map)
BSExtraData* FUN_1400436a0(class ExtraDataList* apList, uint8_t aeType);

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    BSExtraData* AddExtra(BSExtraData* apExtra);
    bool RemoveExtra(uint8_t aeType);
    void SetOcclusionShape(BSOcclusionShape* apPlane);
};

// src: PC_PDB_2019 0x140090b40
void ExtraDataList::SetOcclusionShape(BSOcclusionShape* apPlane)
{
    ScopedMemoryContext context(94);
    if (apPlane) {
        ExtraOcclusionShape* pExtra = static_cast<ExtraOcclusionShape*>(FUN_1400436a0(this, kExtraData_OcclusionShape));
        if (pExtra) {
            pExtra->spData = apPlane;
        } else {
            ExtraOcclusionShape* pNew = new ExtraOcclusionShape();
            pNew->spData = apPlane;
            AddExtra(pNew);
        }
    } else {
        RemoveExtra(kExtraData_OcclusionShape);
    }
}
}   // namespace f4m_140090b40

// @f4 0x140090c80
namespace f4m_140090c80 {
// src: PDB 1.10.155 (base)
class NiObject : public NiRefObject
{
};

// src: PDB 1.10.155 (base)
class BSOcclusionShape : public NiObject
{
};

// src: PDB 1.10.155 (base)
class BSOcclusionPlane : public BSOcclusionShape
{
};

// src: PDB 1.10.155 (base)
class BSPortal : public BSOcclusionPlane
{
};

// src: PDB 1.10.155 (member, the constructors, the destructor, the conversion, Acquire, Release and their parameters)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arPtr) : m_pObject(Acquire(arPtr.m_pObject)) {}
    ~NiPointer() { Release(m_pObject); }

    T* Acquire(T* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }

    void Release(T* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155 (members)
class BSExtraData
{
public:
    virtual ~BSExtraData();

    BSExtraData* pNext;      // 08
    uint16_t usFlags;        // 10
    uint8_t cEtype;          // 12
    uint8_t unknown013[0x5];
};

// src: PDB 1.10.155 (member)
class ExtraPortal : public BSExtraData
{
public:
    NiPointer<BSPortal> spPortal;  // 18
};

class ExtraDataList
{
public:
    BSExtraData* GetExtraData(uint8_t acType) const;
    BSPortal* GetPortal();
};

// src: PC_PDB_2019 0x140090c80
BSPortal* ExtraDataList::GetPortal()
{
    ExtraPortal* pExtra = static_cast<ExtraPortal*>(GetExtraData(0x74));
    return pExtra ? pExtra->spPortal : NiPointer<BSPortal>();
}
}   // namespace f4m_140090c80

// @f4 0x140090d30
namespace f4m_140090d30 {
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
    kExtraData_Portal = 0x74
};


// src: PC_PDB_2019 (class and member names)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        long count = _InterlockedDecrement(&m_uiRefCount);
        if (count == 0) {
            DeleteThis();
        }
    }

    volatile long m_uiRefCount;
};

// Intrusive reference-counted pointer.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    NiPointer& operator=(T* pkObject)
    {
        T* pkOld = m_pObject;
        if (pkOld != pkObject) {
            if (pkObject) {
                pkObject->IncRefCount();
            }
            m_pObject = pkObject;
            if (pkOld) {
                pkOld->DecRefCount();
            }
        }
        return *this;
    }

    T* m_pObject;
};

class BSPortal : public NiRefObject {};

// src: PC_PDB_2019 (class name)
class BSExtraData {
public:
    explicit BSExtraData(uint8_t aeType) : pNext(nullptr), usFlags(0), ucType(aeType) {}
    virtual ~BSExtraData();

    static void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
    static void operator delete(void* pvMem);

    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t ucType;
};

// ExtraDataList::GetByType (bound in the shared symbol map)
BSExtraData* FUN_1400436a0(class ExtraDataList* apList, uint8_t aeType);

// src: PC_PDB_2019 (class name).  Reasoned layout.
class ExtraPortal : public BSExtraData {
public:
    ExtraPortal();
    virtual ~ExtraPortal();

    NiPointer<BSPortal> spPortal;  // 18
};

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    BSExtraData* AddExtra(BSExtraData* apExtra);
    bool RemoveExtra(uint8_t aeType);
    void SetPortal(BSPortal* apPortal);
};

// src: PC_PDB_2019 0x140090d30
void ExtraDataList::SetPortal(BSPortal* apPortal)
{
    ScopedMemoryContext context(94);
    if (apPortal) {
        ExtraPortal* pExtra = static_cast<ExtraPortal*>(FUN_1400436a0(this, kExtraData_Portal));
        if (pExtra) {
            pExtra->spPortal = apPortal;
        } else {
            pExtra = new ExtraPortal();
            pExtra->spPortal = apPortal;
            AddExtra(pExtra);
        }
    } else {
        RemoveExtra(kExtraData_Portal);
    }
}
}   // namespace f4m_140090d30

// @f4 0x140090e70
namespace f4m_140090e70 {
// An object shared through a reference count; the second virtual function destroys it.
class CountedObject {
public:
    virtual void Unk00() throw();
    virtual void DeleteThis() throw();

    void IncRef() throw() { _InterlockedIncrement(&refCount); }
    void DecRef() throw()
    {
        long count = _InterlockedDecrement(&refCount);
        if (IsZero(count)) {
            DeleteThis();
        }
    }

    volatile long refCount;

private:
    static bool IsZero(const long& count) throw() { return count == 0; }
};

// Holds one reference to a counted object.
struct CountedPointer {
    CountedPointer() throw() : object(0) {}
    CountedPointer(CountedObject* pointer) throw()
    {
        if (pointer) {
            pointer->IncRef();
        }
        object = pointer;
    }
    ~CountedPointer() throw()
    {
        if (object) {
            object->DecRef();
        }
    }
    operator CountedObject*() const throw() { return object; }

    CountedObject* object;
};

// An extra record that refers to a counted object.
struct ObjectExtra {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    CountedObject* object;
};

struct ExtraList;
ObjectExtra* FUN_1400436a0(ExtraList* list, uint8_t type) throw();

// The object of the list's extra of type 0x75, or null when the list has no such extra.
CountedObject* FUN_140090e70(ExtraList* list)
{
    ObjectExtra* extra = FUN_1400436a0(list, 0x75);
    return extra ? CountedPointer(extra->object) : CountedPointer();
}
}   // namespace f4m_140090e70

// @f4 0x140090f20
namespace f4m_140090f20 {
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
    kExtraData_HeadingTarget = 0x45,
    kExtraData_Room = 0x75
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

// A handle to a reference (BSPointerHandle<TESObjectREFR>).  src: PC_PDB_2019 (class name)
class ObjectRefHandle {
public:
    ObjectRefHandle(const ObjectRefHandle& arHandle) : uiHandle(arHandle.uiHandle) {}

    bool operator==(unsigned int auiHandle) const { return uiHandle == auiHandle; }
    operator bool() const { return uiHandle != 0; }

    uint32_t uiHandle;
};

extern unsigned int DAT_1438cce04;  // the null reference handle value

// src: PC_PDB_2019 (class name)
class BSExtraData {
public:
    BSExtraData() : pNext(nullptr) {}
    explicit BSExtraData(uint8_t aeType) : pNext(nullptr), usFlags(0), ucType(aeType) {}
    virtual ~BSExtraData();

    static void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
    static void operator delete(void* pvMem);

    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t ucType;
};

// src: PC_PDB_2019 (class name)
class BSMultiBoundRoom {
public:
    virtual ~BSMultiBoundRoom();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        long count = _InterlockedDecrement(&m_uiRefCount);
        if (count == 0)
            DeleteThis();
    }

    volatile long m_uiRefCount;  // 08
};

template <class T>
class NiPointer {
public:
    NiPointer& operator=(T* pObject)
    {
        T* pOld = m_pObject;
        if (pOld != pObject) {
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

// src: PC_PDB_2019 (class name).  Reasoned layout.
class ExtraRoom : public BSExtraData {
public:
    ExtraRoom();
    virtual ~ExtraRoom();

    NiPointer<BSMultiBoundRoom> spRoom;  // 18
};

// ExtraDataList::GetByType (bound in the shared symbol map)
BSExtraData* FUN_1400436a0(class ExtraDataList* apList, uint8_t aeType);

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    BSExtraData* AddExtra(BSExtraData* apExtra);
    bool RemoveExtra(uint8_t aeType);
    void SetRoom(BSMultiBoundRoom* apRoom);
};

// src: PC_PDB_2019 0x140090f20
void ExtraDataList::SetRoom(BSMultiBoundRoom* apRoom)
{
    ScopedMemoryContext context(94);
    if (apRoom) {
        ExtraRoom* pExtra = static_cast<ExtraRoom*>(FUN_1400436a0(this, kExtraData_Room));
        if (pExtra) {
            pExtra->spRoom = apRoom;
        } else {
            pExtra = new ExtraRoom();
            pExtra->spRoom = apRoom;
            AddExtra(pExtra);
        }
    } else {
        RemoveExtra(kExtraData_Room);
    }
}
}   // namespace f4m_140090f20
