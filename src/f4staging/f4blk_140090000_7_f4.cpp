// src/f4staging/f4blk_140090000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include <intrin.h>

// @f4 0x1400971f0
namespace f4m_1400971f0 {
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
    kExtraData_ActorCause = 0x5d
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

// src: PC_PDB_2019 (class name).  Reference count at +0x14.
class ActorCause {
public:
    void IncRefCount() { _InterlockedIncrement(&iRefCount); }
    void DecRefCount();

    char pad00[0x14];
    volatile long iRefCount;  // 14
};

// src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}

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
class ExtraActorCause : public BSExtraData {
public:
    ExtraActorCause() : BSExtraData(kExtraData_ActorCause) {}
    virtual ~ExtraActorCause();

    NiPointer<ActorCause> spActorCause;  // 18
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
    void SetActorCauseExtra(ActorCause* apActorCause);

    uint64_t uiRefCount;           // 00
    BaseExtraList ExtraData;       // 08
    BSReadWriteLock ExtraRWLock;   // 20
};

// src: PC_PDB_2019 0x1400971f0
void ExtraDataList::SetActorCauseExtra(ActorCause* apActorCause)
{
    ScopedMemoryContext context(94);
    BSAutoLock<BSReadWriteLock, BSAutoWriteLockPolicy> kLock(ExtraRWLock);
    if (!apActorCause) {
        if (ExtraData.HasType(kExtraData_ActorCause)) {
            BSExtraData* pRemoved = ExtraData.UnlinkExtra(kExtraData_ActorCause);
            if (pRemoved) {
                delete pRemoved;
            }
        }
    } else {
        ExtraActorCause* pExtra = static_cast<ExtraActorCause*>(ExtraData.GetByType(kExtraData_ActorCause));
        if (!pExtra) {
            pExtra = new ExtraActorCause();
            ExtraData.AddExtra(pExtra);
        }
        pExtra->spActorCause = apActorCause;
    }
}
}   // namespace f4m_1400971f0

// @f4 0x1400974c0
namespace f4m_1400974c0 {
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

// src: PC_PDB_2019 (EXTRA_DATA_TYPE)
enum EXTRA_DATA_TYPE
{
    kAmmo = 0x6a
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

// src: PC_PDB_2019 (ExtraAmmo)
class ExtraAmmo : public BSExtraData
{
public:
    ExtraAmmo(unsigned int auiCount) : BSExtraData(kAmmo), uiCount(auiCount) {}
    virtual ~ExtraAmmo();

    unsigned int uiCount;       // 18
};

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    void SetAmmoCount(unsigned int auiCount);

    BSExtraData* AddExtra(BSExtraData* apExtra);
    bool RemoveExtra(unsigned char aeType);
};

// src: PC_PDB_2019 (ExtraDataList::GetExtraData returns struct BSExtraData*; class-key mismatch, so called by address)
BSExtraData* FUN_1400436a0(ExtraDataList* apList, unsigned char aeType);

// src: PC_PDB_2019 0x1400974c0 (Shared/ExtraData/ExtraDataList.cpp)
void ExtraDataList::SetAmmoCount(unsigned int auiCount)
{
    MemoryContextScope scope(0x5e);
    if (auiCount) {
        ExtraAmmo* pAmmo = (ExtraAmmo*)FUN_1400436a0(this, kAmmo);
        if (pAmmo)
            pAmmo->uiCount = auiCount;
        else
            AddExtra(new ExtraAmmo(auiCount));
    } else {
        RemoveExtra(kAmmo);
    }
}
}   // namespace f4m_1400974c0

// @f4 0x1400975b0
namespace f4m_1400975b0 {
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
    kExtraData_GuardedRefData = 0x78
};

// src: PC_PDB_2019 (class name)
class BSExtraData {
public:
    virtual ~BSExtraData();

    static void* operator new(size_t stSize) { return MemoryManager::GetSingleton().Allocate(stSize, 0, false); }
    static void operator delete(void* pvMem);

    BSExtraData* pNext;  // 08
    uint16_t usFlags;    // 10
    uint8_t ucType;      // 12
};

class Actor;

// src: PC_PDB_2019 (class and member names)
class ExtraGuardedRefData : public BSExtraData {
public:
    ExtraGuardedRefData();
    virtual ~ExtraGuardedRefData();

    void AddGuard(Actor* apActor, unsigned __int64 aiTimestamp, bool abOldStyleGuardPackage);

    char pad18[0x30 - 0x18];
};

// src: PC_PDB_2019 (class and member names)
class BaseExtraList {
public:
    BSExtraData* AddExtra(BSExtraData* apExtra);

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
    void AddGuard(Actor* apActor, unsigned __int64 aiTimestamp, bool abOldStyleGuardPackage);

    uint64_t uiRefCount;           // 00
    BaseExtraList ExtraData;       // 08
    BSReadWriteLock ExtraRWLock;   // 20
};

// src: PC_PDB_2019 0x1400975b0
void ExtraDataList::AddGuard(Actor* apActor, unsigned __int64 aiTimestamp, bool abOldStyleGuardPackage)
{
    ScopedMemoryContext context(94);
    BSAutoLock<BSReadWriteLock, BSAutoWriteLockPolicy> kLock(ExtraRWLock);
    ExtraGuardedRefData* pExtra = static_cast<ExtraGuardedRefData*>(ExtraData.GetByType(kExtraData_GuardedRefData));
    if (!pExtra) {
        pExtra = new ExtraGuardedRefData();
        ExtraData.AddExtra(pExtra);
    }
    pExtra->AddGuard(apActor, aiTimestamp, abOldStyleGuardPackage);
}
}   // namespace f4m_1400975b0

// @f4 0x1400976f0
namespace f4m_1400976f0 {
// src: PC_PDB_2019 0x1400976f0 (function name)
// src: PDB 1.10.155 (class, member, method, parameter and enumerator names, layouts, the lock policy)

// Private stand-ins until include/ has the types.

// src: PDB 1.10.155 (the memory context this function uses, with its literal value)
enum MEM_CONTEXT
{
    MC_GAME_EXTRADATA = 0x5e
};

// etMemContextS (src: PDB 1.10.155), the thread's present memory context; a thread-local the shared map does not name
extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;

// src: PDB 1.10.155 (member, the constructor, the destructor, Enter, Leave and their parameters): the thread's memory
// context is set for the scope and the old one put back at its end; the other arguments do not change the code (brief
// 026's verified form, 0x141c95bc0)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    ~AutoMemContext() { Leave(); }

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        iOldMemContext = DAT_146a8c9c0;
        DAT_146a8c9c0 = memContext;
    }
    void Leave() { DAT_146a8c9c0 = iOldMemContext; }

private:
    MEM_CONTEXT iOldMemContext;
};

// src: PDB 1.10.155 (the enumerator this function uses, with its literal value)
enum EXTRA_DATA_TYPE
{
    EXTRA_GUARDED_REF_DATA = 0x78
};

class Actor;

// src: PDB 1.10.155 (members and methods this function uses; the size, 0x8)
class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

// src: PDB 1.10.155 (Lock and Unlock with their parameter): the write-lock policy of the shared header's BSAutoLock
template <class T>
struct BSAutoLockWriteLockPolicy
{
    static void Lock(T& aLock) { aLock.LockForWrite(); }
    static void Unlock(T& aLock) { aLock.UnlockWrite(); }
};

// src: PDB 1.10.155 (members, the virtual destructor; the size, 0x18)
class BSExtraData
{
public:
    virtual ~BSExtraData();

    BSExtraData* pNext;
    unsigned short usFlags;
    unsigned char cEtype;
};

// src: PDB 1.10.155 (methods; the guard array's bytes stand unread here; the size, 0x30)
class ExtraGuardedRefData : public BSExtraData
{
public:
    void RemoveGuard(Actor* apActor);
    bool IsEmpty() const;

    uint8_t Guards[0x18];
};

// src: PDB 1.10.155 (members, HasExtra, GetExtraData, UnlinkExtra and their parameter; the size, 0x18). HasExtra and
// GetExtraData as the game's own copies show them (0x140080710, 0x140080680): the type's bit in the flag bytes, then
// the first extra data of that type in the list.
class BaseExtraList
{
public:
    bool HasExtra(unsigned char acType) const
    {
        if (pFlags)
        {
            unsigned int uiIndex = acType >> 3;
            if (uiIndex < 27)
                return (pFlags[uiIndex] & (1 << (acType & 7))) != 0;
        }
        return false;
    }

    BSExtraData* GetExtraData(unsigned char acType) const
    {
        BSExtraData* pFound = 0;
        if (HasExtra(acType))
        {
            for (BSExtraData* pExtra = pHead; pExtra && !pFound; pExtra = pExtra->pNext)
            {
                if (pExtra->cEtype == acType)
                    pFound = pExtra;
            }
        }
        return pFound;
    }

    BSExtraData* UnlinkExtra(unsigned char acType);

    BSExtraData* pHead;
    BSExtraData** ppTail;
    unsigned char* pFlags;
};

// src: PDB 1.10.155 (the reference count of the BSIntrusiveRefCounted base, members, RemoveGuard; the size, 0x28)
class ExtraDataList
{
public:
    void RemoveGuard(Actor* apActor);

    unsigned int uiRefCount;
    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
};

// Takes the actor off the reference's guards (in the game's extra data memory context, with the list locked for
// writing); guard data left with no guard is unlinked from the list and deleted. The memory context's other arguments
// do not reach the code: written false, __FILE__ and __LINE__.
void ExtraDataList::RemoveGuard(Actor* apActor)
{
    AutoMemContext memContext(MC_GAME_EXTRADATA, false, __FILE__, __LINE__);
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> listLock(ExtraRWLock);
    ExtraGuardedRefData* pGuardData = static_cast<ExtraGuardedRefData*>(ExtraData.GetExtraData(EXTRA_GUARDED_REF_DATA));
    if (pGuardData)
    {
        pGuardData->RemoveGuard(apActor);
        if (pGuardData->IsEmpty())
            delete ExtraData.UnlinkExtra(pGuardData->cEtype);
    }
}
}   // namespace f4m_1400976f0

// @f4 0x140097c70
namespace f4m_140097c70 {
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
    kExtraData_UniqueID = 0x9F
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

// ExtraDataList::GetByType (bound in the shared symbol map)
BSExtraData* FUN_1400436a0(class ExtraDataList* apList, uint8_t aeType);

// src: PC_PDB_2019 (class name).  Reasoned layout.
class ExtraUniqueID : public BSExtraData {
public:
    ExtraUniqueID() : BSExtraData(kExtraData_UniqueID), usID(0), uiOwnerFormID(0) {}
    virtual ~ExtraUniqueID();

    uint16_t usID;           // 18
    uint32_t uiOwnerFormID;  // 1C
};

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    BSExtraData* AddExtra(BSExtraData* apExtra);
    bool RemoveExtra(uint8_t aeType);
    void SetUniqueID(uint16_t ausID, uint32_t auiOwnerFormID);
};

// src: PC_PDB_2019 0x140097c70
void ExtraDataList::SetUniqueID(uint16_t ausID, uint32_t auiOwnerFormID)
{
    ScopedMemoryContext context(94);
    if (ausID == 0 && auiOwnerFormID == 0) {
        RemoveExtra(kExtraData_UniqueID);
    } else {
        ExtraUniqueID* pExtra = static_cast<ExtraUniqueID*>(FUN_1400436a0(this, kExtraData_UniqueID));
        if (!pExtra) {
            pExtra = new ExtraUniqueID();
            AddExtra(pExtra);
        }
        pExtra->usID = ausID;
        pExtra->uiOwnerFormID = auiOwnerFormID;
    }
}
}   // namespace f4m_140097c70

// @f4 0x140097d80
namespace f4m_140097d80 {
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
    kExtraData_Horse = 0x7b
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
class ExtraHorse : public BSExtraData {
public:
    explicit ExtraHorse(ObjectRefHandle ahRef) : BSExtraData(kExtraData_Horse), hHorse(ahRef) {}
    virtual ~ExtraHorse();

    void SetHorseRef(ObjectRefHandle ahRef) { hHorse.uiHandle = ahRef.uiHandle; }

    ObjectRefHandle hHorse;
};

// ExtraDataList::GetByType (bound in the shared symbol map)
BSExtraData* FUN_1400436a0(class ExtraDataList* apList, uint8_t aeType);

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    BSExtraData* AddExtra(BSExtraData* apExtra);
    bool RemoveExtra(uint8_t aeType);
    void SetHorse(ObjectRefHandle ahRef);
};

// src: PC_PDB_2019 0x140097d80
void ExtraDataList::SetHorse(ObjectRefHandle ahRef)
{
    ScopedMemoryContext context(94);
    if (ahRef == DAT_1438cce04) {
        RemoveExtra(kExtraData_Horse);
    } else {
        ExtraHorse* pExtra =
            static_cast<ExtraHorse*>(FUN_1400436a0(this, kExtraData_Horse));
        if (!pExtra) {
            BSExtraData* pNew = new ExtraHorse(ahRef);
            AddExtra(pNew);
        } else {
            pExtra->SetHorseRef(ahRef);
        }
    }
}
}   // namespace f4m_140097d80

// @f4 0x140097ec0
namespace f4m_140097ec0 {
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
    kExtraData_ForcedLandingMarker = 0xa4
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
class ExtraForcedLandingMarker : public BSExtraData {
public:
    explicit ExtraForcedLandingMarker(ObjectRefHandle ahRef) : BSExtraData(kExtraData_ForcedLandingMarker), hMarker(ahRef) {}
    virtual ~ExtraForcedLandingMarker();

    void SetMarker(ObjectRefHandle ahRef) { hMarker.uiHandle = ahRef.uiHandle; }

    ObjectRefHandle hMarker;
};

// ExtraDataList::GetByType (bound in the shared symbol map)
BSExtraData* FUN_1400436a0(class ExtraDataList* apList, uint8_t aeType);

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    BSExtraData* AddExtra(BSExtraData* apExtra);
    bool RemoveExtra(uint8_t aeType);
    void SetForcedLandingMarker(ObjectRefHandle ahRef);
};

// src: PC_PDB_2019 0x140097ec0
void ExtraDataList::SetForcedLandingMarker(ObjectRefHandle ahRef)
{
    ScopedMemoryContext context(94);
    if (ahRef == DAT_1438cce04) {
        RemoveExtra(kExtraData_ForcedLandingMarker);
    } else {
        ExtraForcedLandingMarker* pExtra =
            static_cast<ExtraForcedLandingMarker*>(FUN_1400436a0(this, kExtraData_ForcedLandingMarker));
        if (!pExtra) {
            BSExtraData* pNew = new ExtraForcedLandingMarker(ahRef);
            AddExtra(pNew);
        } else {
            pExtra->SetMarker(ahRef);
        }
    }
}
}   // namespace f4m_140097ec0
