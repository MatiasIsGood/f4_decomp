// src/f4staging/f4blk_140080000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x1400863c0
namespace f4m_1400863c0 {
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
    kExtraData_Teleport = 0x2b
};

// src: PC_PDB_2019 (class name)
class DoorTeleportData {
public:
    ~DoorTeleportData();

    static void operator delete(void* pvMem) { MemoryManager::GetSingleton().Deallocate(pvMem, false); }
};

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

// src: PC_PDB_2019 (class name).  Reasoned field.
class ExtraTeleport : public BSExtraData {
public:
    explicit ExtraTeleport(DoorTeleportData* apTeleport);
    virtual ~ExtraTeleport();

    DoorTeleportData* pTeleportData;  // 18
};

// ExtraDataList::GetByType (bound in the shared symbol map)
BSExtraData* FUN_1400436a0(class ExtraDataList* apList, uint8_t aeType);

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    BSExtraData* AddExtra(BSExtraData* apExtra);
    bool RemoveExtra(uint8_t aeType);
    ExtraTeleport* SetTeleportPtr(DoorTeleportData* apTeleport);
};

// src: PC_PDB_2019 0x1400863c0
ExtraTeleport* ExtraDataList::SetTeleportPtr(DoorTeleportData* apTeleport)
{
    ScopedMemoryContext context(94);
    ExtraTeleport* pExtra = nullptr;
    if (apTeleport) {
        pExtra = static_cast<ExtraTeleport*>(FUN_1400436a0(this, kExtraData_Teleport));
        if (!pExtra) {
            pExtra = new ExtraTeleport(apTeleport);
            AddExtra(pExtra);
        } else if (pExtra->pTeleportData != apTeleport) {
            delete pExtra->pTeleportData;
            pExtra->pTeleportData = apTeleport;
        }
    } else {
        RemoveExtra(kExtraData_Teleport);
    }
    return pExtra;
}
}   // namespace f4m_1400863c0

// @f4 0x140086500
namespace f4m_140086500 {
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
    kExtraData_MapMarker = 0x2c
};

// src: PC_PDB_2019 (class name)
class MapMarkerData {
public:
    ~MapMarkerData();

    static void operator delete(void* pvMem) { MemoryManager::GetSingleton().Deallocate(pvMem, false); }
};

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

// src: PC_PDB_2019 (class name).  Reasoned field.
class ExtraMapMarker : public BSExtraData {
public:
    explicit ExtraMapMarker(MapMarkerData* apMapData);
    virtual ~ExtraMapMarker();

    MapMarkerData* pMapData;  // 18
};

// ExtraDataList::GetByType (bound in the shared symbol map)
BSExtraData* FUN_1400436a0(class ExtraDataList* apList, uint8_t aeType);

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    BSExtraData* AddExtra(BSExtraData* apExtra);
    bool RemoveExtra(uint8_t aeType);
    ExtraMapMarker* SetMapMarkerPtr(MapMarkerData* apMapData);
};

// src: PC_PDB_2019 0x140086500
ExtraMapMarker* ExtraDataList::SetMapMarkerPtr(MapMarkerData* apMapData)
{
    ScopedMemoryContext context(94);
    ExtraMapMarker* pExtra = nullptr;
    if (apMapData) {
        pExtra = static_cast<ExtraMapMarker*>(FUN_1400436a0(this, kExtraData_MapMarker));
        if (pExtra) {
            if (apMapData != pExtra->pMapData) {
                delete pExtra->pMapData;
                pExtra->pMapData = apMapData;
            }
        } else {
            pExtra = new ExtraMapMarker(apMapData);
            AddExtra(pExtra);
        }
    } else {
        RemoveExtra(kExtraData_MapMarker);
    }
    return pExtra;
}
}   // namespace f4m_140086500

// @f4 0x140086640
namespace f4m_140086640 {
// The thread's memory context (declared the same way in Setting.h): allocations are filed under its current value.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Files the allocations of its scope under a memory context and restores the previous one at scope exit (the
// game wraps these context switches in a scope object; the name is reasoned).
class MemoryContextScope
{
public:
    explicit MemoryContextScope(uint32_t auiContext) : uiPreviousContext(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPreviousContext; }

private:
    uint32_t uiPreviousContext;
};

// One piece of extra data on a reference.
class BSExtraData
{
public:
    explicit BSExtraData(unsigned char aeType) : pNext(0), usFlags(0), eType(aeType) {}
    virtual ~BSExtraData();

    // Extra data comes from the engine heap.
    static void* operator new(size_t stSize) { return MemoryManager::Instance().Allocate(stSize, 0, false); }
    static void operator delete(void* pvMem) { MemoryManager::Instance().Deallocate(pvMem, false); }

    BSExtraData*   pNext;     // 0x08
    unsigned short usFlags;   // 0x10
    unsigned char  eType;     // 0x12
};

// A reference's radio settings (layout from the 2019 PC symbols).
struct RADIO_DATA
{
    // Q14: the game clears the flag together with the three unused bytes after it (one 8-byte store with the float
    // before it), so the last four bytes are cleared as a whole here.
    RADIO_DATA() : fRadioStation(0.0f), fMinWeakSignalRange(0.0f), fMaxWeakSignalRange(0.0f) { uiIgnoreDistanceCheckAndPad = 0; }
    void Copy(RADIO_DATA* apSource);

    float fRadioStation;          // 0x0
    float fMinWeakSignalRange;    // 0x4
    float fMaxWeakSignalRange;    // 0x8
    union
    {
        bool bIgnoreDistanceCheck;                  // 0xC
        unsigned int uiIgnoreDistanceCheckAndPad;   // 0xC, the flag and its padding
    };
};

class ExtraRadioData : public BSExtraData
{
public:
    enum { EXTRA_RADIO_DATA = 0x64 };

    ExtraRadioData() : BSExtraData(EXTRA_RADIO_DATA) {}
    virtual ~ExtraRadioData();

    RADIO_DATA Data;   // 0x18
};

class ExtraDataList;

// ExtraDataList::GetByType. The shared map binds that name with BSExtraData as a struct, the other members with it as
// a class, so this one call goes through its address.
BSExtraData* FUN_1400436a0(ExtraDataList* apList, unsigned char aeType);

class ExtraDataList
{
public:
    enum { MEMORY_CONTEXT_EXTRA_DATA = 0x5E };

    BSExtraData* AddExtra(BSExtraData* apExtra);
    bool RemoveExtra(unsigned char aeType);
    void SetRadioData(RADIO_DATA* apData);
};

// src: PC_PDB_2019 0x140086640
void ExtraDataList::SetRadioData(RADIO_DATA* apData)
{
    MemoryContextScope memoryContext(MEMORY_CONTEXT_EXTRA_DATA);
    if (apData)
    {
        ExtraRadioData* pExtra = static_cast<ExtraRadioData*>(FUN_1400436a0(this, ExtraRadioData::EXTRA_RADIO_DATA));
        if (!pExtra)
        {
            pExtra = new ExtraRadioData;
            AddExtra(pExtra);
        }
        pExtra->Data.Copy(apData);
    }
    else
    {
        RemoveExtra(ExtraRadioData::EXTRA_RADIO_DATA);
    }
}
}   // namespace f4m_140086640

// @f4 0x140086740
namespace f4m_140086740 {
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

// Set while the thread is loading a save game.
extern __declspec(thread) bool DAT_146a8c6f9;

class TESForm;

// The form's virtual function table (only the slot used here is named).
struct TESFormVTable {
    void* earlierEntries[51];
    void* (*GetCreatedData)(TESForm* apThis);
};

class TESForm {
public:
    bool IsCreated() const;
    void* GetCreatedData() { return vtable->GetCreatedData(this); }

    TESFormVTable* vtable;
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

// The owner of a reference.
class ExtraOwnership : public BSExtraData {
public:
    ExtraOwnership() : BSExtraData(0x21), kData() {}
    virtual ~ExtraOwnership();

    void SetOwner(TESForm* apOwner);

    struct Data { Data() : pOwner(0), iRequiredRank(0), bNoCrime(false) {} TESForm* pOwner; int iRequiredRank; bool bNoCrime; };
    Data kData;
};

class ExtraDataList {
public:
    enum { kOwnership = 0x21 };

    BSExtraData* FUN_1400436a0(uint8_t aucType);  // GetByType
    BSExtraData* AddExtra(BSExtraData* apExtra);
    bool RemoveExtra(uint8_t aucType);
    void SetOwnership(TESForm* apOwner, bool abNoCrime);
};

// Sets the owner of the reference, or removes the ownership extra for no owner.  src: PC_PDB_2019 0x140086740
void ExtraDataList::SetOwnership(TESForm* apOwner, bool abNoCrime)
{
    if (!DAT_146a8c6f9 && apOwner && apOwner->IsCreated() && !apOwner->GetCreatedData())
        return;

    MemoryContextTracker tracker(0x5e);
    if (apOwner) {
        ExtraOwnership* pExtra = static_cast<ExtraOwnership*>(FUN_1400436a0(kOwnership));
        if (!pExtra) {
            pExtra = new ExtraOwnership();
            AddExtra(pExtra);
        }
        pExtra->SetOwner(apOwner);
        pExtra->kData.bNoCrime = abNoCrime;
    } else {
        RemoveExtra(kOwnership);
    }
}
}   // namespace f4m_140086740

// @f4 0x140086b90
namespace f4m_140086b90 {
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
    kExtraData_ShouldWear = 0x96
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

// src: PC_PDB_2019 (class name)
class ExtraShouldWear : public BSExtraData {
public:
    ExtraShouldWear();
    virtual ~ExtraShouldWear();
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
    void SetShouldWear(bool abShould);
    BSExtraData* AddExtra(BSExtraData* apExtra);
    bool RemoveExtra(uint8_t aeType);

    uint64_t uiRefCount;           // 00
    BaseExtraList ExtraData;       // 08
    BSReadWriteLock ExtraRWLock;   // 20
};

// src: PC_PDB_2019 0x140086b90
void ExtraDataList::SetShouldWear(bool abShould)
{
    ScopedMemoryContext context(94);
    if (abShould) {
        if (!ExtraData.HasType(kExtraData_ShouldWear))
            AddExtra(new ExtraShouldWear());
    } else {
        RemoveExtra(kExtraData_ShouldWear);
    }
}
}   // namespace f4m_140086b90

// @f4 0x140086c90
namespace f4m_140086c90 {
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
    kExtraData_Ghost = 0x1f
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

// src: PC_PDB_2019 (class name).  Reasoned layout.
class ExtraGhost : public BSExtraData {
public:
    explicit ExtraGhost(bool abGhost);
    virtual ~ExtraGhost();

    bool bGhost;  // 18
};

// ExtraDataList::GetByType (bound in the shared symbol map)
BSExtraData* FUN_1400436a0(class ExtraDataList* apList, uint8_t aeType);

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    BSExtraData* AddExtra(BSExtraData* apExtra);
    bool RemoveExtra(uint8_t aeType);
    void SetGhost(bool abGhost);
};

// src: PC_PDB_2019 0x140086c90
void ExtraDataList::SetGhost(bool abGhost)
{
    ScopedMemoryContext context(94);
    ExtraGhost* pExtra = static_cast<ExtraGhost*>(FUN_1400436a0(this, kExtraData_Ghost));
    if (!pExtra) {
        AddExtra(new ExtraGhost(abGhost));
    } else {
        pExtra->bGhost = abGhost;
    }
}
}   // namespace f4m_140086c90

// @f4 0x140086d60
namespace f4m_140086d60 {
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
    kExtraData_CannotWear = 0x3d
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

// src: PC_PDB_2019 (class name)
class ExtraCannotWear : public BSExtraData {
public:
    ExtraCannotWear();
    virtual ~ExtraCannotWear();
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
    void SetCanNotWear(bool abCantWear);
    BSExtraData* AddExtra(BSExtraData* apExtra);
    bool RemoveExtra(uint8_t aeType);

    uint64_t uiRefCount;           // 00
    BaseExtraList ExtraData;       // 08
    BSReadWriteLock ExtraRWLock;   // 20
};

// src: PC_PDB_2019 0x140086d60
void ExtraDataList::SetCanNotWear(bool abCantWear)
{
    ScopedMemoryContext context(94);
    if (abCantWear) {
        if (!ExtraData.HasType(kExtraData_CannotWear))
            AddExtra(new ExtraCannotWear());
    } else {
        RemoveExtra(kExtraData_CannotWear);
    }
}
}   // namespace f4m_140086d60

// @f4 0x140086fb0
namespace f4m_140086fb0 {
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

    void* Allocate(size_t aSize, unsigned int aAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
};

// Sets the thread's memory context for a scope.  Reasoned name.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

// src: PC_PDB_2019 (BSExtraData)
class BSExtraData
{
public:
    virtual ~BSExtraData();

    static void* operator new(size_t aSize) { return MemoryManager::GetSingleton().Allocate(aSize, 0, false); }
};

// src: PC_PDB_2019 (ExtraCount)
class ExtraCount : public BSExtraData
{
public:
    ExtraCount(short aiCount) throw();

    char unk08[0x10];   // 08 (BSExtraData fields)
    short iCount;       // 18
};

// src: PC_PDB_2019 (EXTRA_DATA_TYPE)
enum EXTRA_DATA_TYPE
{
    kCount = 0x24
};

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    void SetCount(short aiCount);

    BSExtraData* AddExtra(BSExtraData* apExtra);
    bool RemoveExtra(unsigned char aeType);
};

// src: PC_PDB_2019 (ExtraDataList::GetByType returns struct BSExtraData*; class-key mismatch, so called by address)
BSExtraData* FUN_1400436a0(ExtraDataList* apList, unsigned char aeType);

// src: PC_PDB_2019 0x140086fb0
void ExtraDataList::SetCount(short aiCount)
{
    MemoryContextScope scope(0x5e);
    if ((unsigned short)aiCount > 1) {
        ExtraCount* pCount = (ExtraCount*)FUN_1400436a0(this, kCount);
        if (pCount)
            pCount->iCount = aiCount;
        else
            AddExtra(new ExtraCount(aiCount));
    } else {
        RemoveExtra(kCount);
    }
}
}   // namespace f4m_140086fb0
