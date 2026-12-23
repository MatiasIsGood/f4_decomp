// src/f4staging/f4blk_140080000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include "BSSpinLock.h"

// @f4 0x140087090
namespace f4m_140087090 {
class BSExtraData;
class ExtraDataList;
class MemoryManager;
class ExtraDataList {
public:
    BSExtraData * AddExtra(BSExtraData *);
    BSExtraData * GetExtraData(unsigned char) const;
    void SetTimeLeft(float afTimeLeft);
};
class MemoryManager {
    friend class ExtraDataList;
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern __declspec(thread) uint32_t DAT_146a8c9c0;

uint64_t FUN_1400b8830(uint8_t *, float);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x140087090
void ExtraDataList::SetTimeLeft(float afTimeLeft)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t *v3;
    uint8_t *this_00;

    MemoryContextScope ctx0(0x5e);
    v3 = ((uint8_t *)(((ExtraDataList *)(self))->GetExtraData('\'')));
    if (v3 != (uint8_t *)0x0) {
        *(float *)(v3 + 0x18) = afTimeLeft;
    }
    else {
        if (DAT_1438cce00 != 2) {
            MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
        }
        this_00 = ((uint8_t *)(((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Allocate(0x20, 0, false)));
        v3 = (uint8_t *)0x0;
        ((ExtraDataList *)(self))->AddExtra((BSExtraData *)((this_00 != (uint8_t *)0x0 ? (uint8_t *)FUN_1400b8830(this_00,afTimeLeft) : v3)));
    }
    return;
}
}   // namespace f4m_140087090

// @f4 0x140087230
namespace f4m_140087230 {
class BSExtraData;
class ExtraDataList;
class MemoryManager;
enum SOUL_LEVEL {};
class ExtraDataList {
public:
    BSExtraData * AddExtra(BSExtraData *);
    BSExtraData * GetExtraData(unsigned char) const;
    void SetSoul(SOUL_LEVEL aeVal);
};
class MemoryManager {
    friend class ExtraDataList;
public:
    void * Allocate(unsigned __int64, unsigned int, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern __declspec(thread) uint32_t DAT_146a8c9c0;

uint64_t FUN_1400b88d0(uint8_t *, uint32_t);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x140087230
void ExtraDataList::SetSoul(SOUL_LEVEL aeVal)
{
    uint8_t *self = (uint8_t *)this;
    uint32_t a1 = (uint32_t)aeVal;
    uint8_t *v2;
    uint8_t *this_00;

    MemoryContextScope ctx0(0x5e);
    v2 = ((uint8_t *)(((ExtraDataList *)(self))->GetExtraData(0x9c)));
    if (v2 != (uint8_t *)0x0) {
        v2[0x18] = ((uint8_t)(a1));
    }
    else {
        if (DAT_1438cce00 != 2) {
            MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
        }
        this_00 = ((uint8_t *)(((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Allocate(0x20, 0, false)));
        v2 = (uint8_t *)0x0;
        ((ExtraDataList *)(self))->AddExtra((BSExtraData *)((this_00 != (uint8_t *)0x0 ? (uint8_t *)FUN_1400b88d0(this_00,a1) : v2)));
    }
    return;
}
}   // namespace f4m_140087230

// @f4 0x140087740
namespace f4m_140087740 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

struct ScopedMemoryContext_140087740
{
    explicit ScopedMemoryContext_140087740(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_140087740() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

struct BSReadWriteLock
{
    void FUN_141b109b0() throw();   // LockForWrite
    void UnlockWrite() throw();

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoWriteLock_140087740
{
    explicit BSAutoWriteLock_140087740(BSReadWriteLock* lock) throw() : lock(lock) { lock->FUN_141b109b0(); }
    ~BSAutoWriteLock_140087740() throw()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
};

struct Removed_140087740
{
    virtual void* Delete(uint32_t flags);
};

struct BSExtraData
{
    char pad00[0x12];
    uint8_t type;           // 0x12
    char pad13[5];
    char payload[8];        // 0x18
};

class ExtraDataList
{
public:
    BSExtraData* GetByType(uint8_t type) throw();

    char pad00[8];
    char chain[0x18];       // 0x08
    BSReadWriteLock lock;   // 0x20
};

void FUN_141ac8110(void* payload) throw();
void FUN_141ac88c0(void* payload, uint8_t flag) throw();
Removed_140087740* FUN_140080530(void* chain, uint8_t type) throw();

void FUN_140087740(ExtraDataList* list)
{
    ScopedMemoryContext_140087740 scope(0x5e);
    BSExtraData* extra = list->GetByType(0x79);
    if (extra)
    {
        FUN_141ac8110(extra->payload);
        FUN_141ac88c0(extra->payload, 1);
        BSAutoWriteLock_140087740 guard(&list->lock);
        Removed_140087740* removed = FUN_140080530(list->chain, extra->type);
        if (removed)
            removed->Delete(1);
    }
}
}   // namespace f4m_140087740

// @f4 0x140087ab0
namespace f4m_140087ab0 {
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


class TESForm;
class TESWorldSpace;
class TESObjectCELL;

class BSExtraData {
public:
    static void* operator new(size_t auiSize)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager::UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980)->Allocate(auiSize, 0, false);
    }
    static void operator delete(void*) {}

    virtual ~BSExtraData();

    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t ucType;
};

// Where a package starts: a world space or interior cell, a point and a rotation.
class ExtraPackageStartLocation : public BSExtraData {
public:
    ExtraPackageStartLocation(TESWorldSpace* apWorld, TESObjectCELL* apIntCell, const NiPoint3& aPt, float afzrotation);
    virtual ~ExtraPackageStartLocation();

    TESForm* pWorldOrCell;
    NiPoint3 kPos;
    float fZRot;
};

class ExtraDataList {
public:
    enum { kPackageStartLocation = 0x18 };

    BSExtraData* FUN_1400436a0(uint8_t aucType);  // GetByType
    BSExtraData* AddExtra(BSExtraData* apExtra);
    void SetPackageStartLocation(TESWorldSpace* apWorld, TESObjectCELL* apIntCell, const NiPoint3& aPt, float afzrotation);
};

// Sets where the reference's package starts, adding the extra when needed.  src: PC_PDB_2019 0x140087ab0
void ExtraDataList::SetPackageStartLocation(TESWorldSpace* apWorld, TESObjectCELL* apIntCell, const NiPoint3& aPt, float afzrotation)
{
    MemoryContextTracker tracker(0x5e);
    ExtraPackageStartLocation* pExtra = static_cast<ExtraPackageStartLocation*>(FUN_1400436a0(kPackageStartLocation));
    if (!pExtra) {
        AddExtra(new ExtraPackageStartLocation(apWorld, apIntCell, aPt, afzrotation));
    } else {
        pExtra->pWorldOrCell = apWorld ? reinterpret_cast<TESForm*>(apWorld) : reinterpret_cast<TESForm*>(apIntCell);
        pExtra->kPos = aPt;
    }
}
}   // namespace f4m_140087ab0

// @f4 0x140087bd0
namespace f4m_140087bd0 {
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
    kExtraData_ReferenceHandle = 0x1C
};

// src: PC_PDB_2019 (class names)
template <int Bits, int Age>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : uiHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiHandle(arHandle.uiHandle) {}
    BSUntypedPointerHandle& operator=(const BSUntypedPointerHandle& arHandle)
    {
        uiHandle = arHandle.uiHandle;
        return *this;
    }

    bool IsNull() const { return uiHandle == 0; }

    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {};

class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

// Handle validity test (unnamed in the shared symbol map)
bool FUN_1400a2500(ObjectRefHandle ahHandle);

void* AllocateDefaultAlignedBytes(size_t stSize);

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
class ExtraReferenceHandles : public BSExtraData {
public:
    ExtraReferenceHandles() : BSExtraData(kExtraData_ReferenceHandle) {}
    virtual ~ExtraReferenceHandles();

    static void* operator new(size_t stSize) { return AllocateDefaultAlignedBytes(stSize); }

    ObjectRefHandle hOriginalRef;   // 18
    ObjectRefHandle hContainerRef;  // 1C
};

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    BSExtraData* AddExtra(BSExtraData* apExtra);
    void SetReferenceHandles(ObjectRefHandle ahOriginalRef, ObjectRefHandle ahContainerRef);
};

// src: PC_PDB_2019 0x140087bd0
void ExtraDataList::SetReferenceHandles(ObjectRefHandle ahOriginalRef, ObjectRefHandle ahContainerRef)
{
    if (FUN_1400a2500(ahOriginalRef) && FUN_1400a2500(ahContainerRef)) {
        ScopedMemoryContext context(94);
        ExtraReferenceHandles* pExtra =
            static_cast<ExtraReferenceHandles*>(FUN_1400436a0(this, kExtraData_ReferenceHandle));
        if (!pExtra && (!ahOriginalRef.IsNull() || !ahContainerRef.IsNull())) {
            pExtra = new ExtraReferenceHandles();
            AddExtra(pExtra);
        }
        if (pExtra) {
            pExtra->hOriginalRef = ahOriginalRef;
            pExtra->hContainerRef = ahContainerRef;
        }
    }
}
}   // namespace f4m_140087bd0

// @f4 0x140087ed0
namespace f4m_140087ed0 {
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
    kExtraData_Package = 0x19
};

// src: PC_PDB_2019 (class name)
class BSExtraData {
public:
    virtual ~BSExtraData();

    static __forceinline void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
    static void operator delete(void* pvMem);

    BSExtraData* pNext;  // 08
    uint16_t usFlags;    // 10
    uint8_t ucType;      // 12
};

class TESObjectREFR;

// src: PC_PDB_2019 (class name)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : uiHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiHandle(arHandle.uiHandle) {}
    BSUntypedPointerHandle& operator=(const BSUntypedPointerHandle& arHandle)
    {
        uiHandle = arHandle.uiHandle;
        return *this;
    }

    unsigned int uiHandle;
};

// src: PC_PDB_2019 (class name)
template <class T, class Handle>
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arHandle) : Handle(arHandle) {}
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

// src: PC_PDB_2019 (class name).  Reasoned: the package's target, as the ref handle it was set with.
class PackageTag {
public:
    explicit PackageTag(const ObjectRefHandle& ahRef) : hRef(ahRef) {}

    ObjectRefHandle hRef;  // 00
};

// src: PC_PDB_2019 (struct name).  Reasoned fields.
struct PACKAGE_DATA {
    uint32_t iPackFlags;     // 00
    uint8_t cPackageType;    // 04
};

// src: PC_PDB_2019 (class and member names)
class TESPackage {
public:
    bool GetIsCreated();
    bool IsNeverToRun();

    char pad00[0x20];
    PACKAGE_DATA PackData;  // 20
};

// src: PC_PDB_2019 (class name).  Reasoned fields.
class ExtraPackage : public BSExtraData {
public:
    ExtraPackage(TESPackage* apPack, int aiIndex, const PackageTag* apTag, bool abComplete, bool abActivated, bool abDoneOnce);
    virtual ~ExtraPackage();

    TESPackage* pPackage;      // 18
    int iIndex;                // 20
    ObjectRefHandle hTarget;   // 24
    bool bComplete;            // 28
    bool bActivated;           // 29
    bool bDoneOnce;            // 2A
};

// ExtraDataList::GetByType
BSExtraData* FUN_1400436a0(class ExtraDataList* apList, uint8_t aeType);

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    BSExtraData* AddExtra(BSExtraData* apExtra);
    bool RemoveExtra(uint8_t aeType);
    void SetPackageExtra(TESPackage* apPack, int aiIndex, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef,
                         bool abcomplete, bool abactivated, bool abDoneOnce);
};

// src: PC_PDB_2019 0x140087ed0
void ExtraDataList::SetPackageExtra(TESPackage* apPack, int aiIndex, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef,
                                    bool abcomplete, bool abactivated, bool abDoneOnce)
{
    ScopedMemoryContext context(94);
    if (apPack) {
        if ((!apPack->GetIsCreated() || apPack->PackData.cPackageType == 1) && !apPack->IsNeverToRun() &&
            (uint8_t)(apPack->PackData.cPackageType - 0x17) > 1) {
            ExtraPackage* pExtra = static_cast<ExtraPackage*>(FUN_1400436a0(this, kExtraData_Package));
            if (pExtra) {
                pExtra->pPackage = apPack;
                pExtra->iIndex = aiIndex;
                pExtra->hTarget = ahRef;
                pExtra->bComplete = abcomplete;
                pExtra->bActivated = abactivated;
                pExtra->bDoneOnce = abDoneOnce;
            } else {
                AddExtra(new ExtraPackage(apPack, aiIndex, &PackageTag(ahRef), abcomplete, abactivated, abDoneOnce));
            }
        }
    } else {
        RemoveExtra(kExtraData_Package);
    }
}
}   // namespace f4m_140087ed0
