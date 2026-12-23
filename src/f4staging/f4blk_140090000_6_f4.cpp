// src/f4staging/f4blk_140090000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include "MemoryManager.h"
#include <new>

// @f4 0x1400961b0
namespace f4m_1400961b0 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3& operator=(const NiPoint3& other) {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};
class TESObjectREFR;
class BGSLocation;
class ExtraStartingPosition;

class BSExtraData {
public:
    virtual ~BSExtraData();
    BSExtraData* next;
    unsigned short flags;
    unsigned char type;
};

class ExtraStartingPosition : public BSExtraData {
public:
    NiPoint3 position;
    NiPoint3 angle;
    BGSLocation* location;
};

extern __declspec(thread) unsigned DAT_146a8c9c0;

class ScopedMemoryContext {
public:
    explicit ScopedMemoryContext(unsigned context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext() { DAT_146a8c9c0 = previous; }
private:
    unsigned previous;
};

class ExtraDataList {
public:
    ExtraStartingPosition* SetStartingPositionPtr(TESObjectREFR* apObject);
    const NiPoint3& SetStartingLocation(TESObjectREFR*, const NiPoint3&, const NiPoint3&, BGSLocation*);
};

// src: PC_PDB_2019 0x1400961b0
const NiPoint3& ExtraDataList::SetStartingLocation(TESObjectREFR* apObject, const NiPoint3& arNewLocation,
    const NiPoint3& arNewAngle, BGSLocation* apLocation)
{
    ScopedMemoryContext memoryContext(0x5e);
    ExtraStartingPosition* extra = SetStartingPositionPtr(apObject);

    extra->position = arNewLocation;
    extra->angle = arNewAngle;
    extra->location = apLocation;

    return arNewLocation;
}
}   // namespace f4m_1400961b0

// @f4 0x140096430
namespace f4m_140096430 {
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
    kExtraData_Action = 0x0d
};

enum OBJECT_ACTION {
    OBJECT_ACTION_NONE = 0,
    OBJECT_ACTION_RESET = 1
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

class TESObjectREFR;

// src: PC_PDB_2019 (class name)
class ExtraAction : public BSExtraData {
public:
    explicit ExtraAction(uint8_t aeAction);
    virtual ~ExtraAction();

    uint8_t ucAction;              // 18
    TESObjectREFR* pActionRef;     // 20
};

// ExtraDataList::GetByType
BSExtraData* FUN_1400436a0(class ExtraDataList* apList, uint8_t aeType);

// src: PC_PDB_2019 (class and member names)
class BaseExtraList {
public:
    BSExtraData* UnlinkExtra(uint8_t aeType);

    BSExtraData* pHead;        // 00
    BSExtraData** ppTail;      // 08
    uint8_t* pPresenceBits;    // 10
};

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    BSExtraData* AddExtra(BSExtraData* apExtra);
    void SetActionFlag(OBJECT_ACTION aeType);

    uint64_t uiRefCount;           // 00
    BaseExtraList ExtraData;       // 08
    BSReadWriteLock ExtraRWLock;   // 20
};

// src: PC_PDB_2019 0x140096430
void ExtraDataList::SetActionFlag(OBJECT_ACTION aeType)
{
    ScopedMemoryContext context(94);
    ExtraAction* pExtra = static_cast<ExtraAction*>(FUN_1400436a0(this, kExtraData_Action));
    if (pExtra) {
        if (aeType == OBJECT_ACTION_RESET && !pExtra->pActionRef) {
            BSAutoLock<BSReadWriteLock, BSAutoWriteLockPolicy> kLock(ExtraRWLock);
            BSExtraData* pRemoved = ExtraData.UnlinkExtra(pExtra->ucType);
            if (pRemoved)
                delete pRemoved;
        } else {
            pExtra->ucAction = static_cast<uint8_t>(aeType);
        }
    } else if (aeType != OBJECT_ACTION_RESET) {
        AddExtra(new ExtraAction(static_cast<uint8_t>(aeType)));
    }
}
}   // namespace f4m_140096430

// @f4 0x140096550
namespace f4m_140096550 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state) throw();

struct BSExtraData
{
    uint8_t pad00[0x12];
    uint8_t index;          // 0x12
    uint8_t pad13[5];
    uint8_t flags;          // 0x18
    uint8_t pad19[7];
    void* target;           // 0x20
};

class ExtraAction : public BSExtraData
{
public:
    ExtraAction(uint8_t flags);
    uint8_t pad28[0x10];
};

class BSReadWriteLock
{
public:
    void FUN_141b109b0() throw();     // LockForWrite
    void UnlockWrite() throw();

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoWriteLock_140096550
{
    explicit BSAutoWriteLock_140096550(BSReadWriteLock* l) throw() : lock(l) { lock->FUN_141b109b0(); }
    ~BSAutoWriteLock_140096550() throw()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
};

struct Deletable_140096550
{
    virtual void* Delete(uint32_t flags);
};

class ExtraDataList
{
public:
    BSExtraData* GetByType(uint8_t type) throw();

    uint8_t pad00[8];
    uint8_t table[0x18];        // 0x08
    BSReadWriteLock lock;       // 0x20
};

Deletable_140096550* FUN_140080530(void* table, uint32_t key) throw();
void FUN_140042fa0(ExtraDataList* list, BSExtraData* extra) throw();

void FUN_140096550(ExtraDataList* list, uint32_t value)
{
    BSExtraData* extra = list->GetByType(0xd);
    if (extra)
    {
        uint32_t combined = extra->flags | value;
        if (combined == 1 && extra->target == 0)
        {
            BSAutoWriteLock_140096550 guard(&list->lock);
            Deletable_140096550* removed = FUN_140080530(list->table, extra->index);
            if (removed)
                removed->Delete(1);
        }
        else
        {
            extra->flags = (uint8_t)combined;
        }
    }
    else if (value != 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x28, 0, false);
        extra = memory ? new (memory) ExtraAction((uint8_t)(value | 1)) : 0;
        FUN_140042fa0(list, extra);
    }
}
}   // namespace f4m_140096550

// @f4 0x140096650
namespace f4m_140096650 {
enum OBJECT_ACTION {};
enum EXTRA_DATA_TYPE { kAction = 13 };

class BSExtraData {
public:
    virtual ~BSExtraData();

    BSExtraData* pNext;
    uint16_t unk10;
    uint8_t type;
};

class ExtraAction : public BSExtraData {
public:
    ExtraAction(uint8_t flags);

    uint8_t cFlags;
    void* pActionRef;
};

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

class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();

    uint32_t writerThread;
    uint32_t lockCount;
};

class BSAutoWriteLock {
public:
    BSAutoWriteLock(BSReadWriteLock* lock) : lock(lock) { lock->LockForWrite(); }
    ~BSAutoWriteLock() { if (lock) lock->UnlockWrite(); }

    BSReadWriteLock* lock;
};

class BaseExtraList {
public:
    BSExtraData* UnlinkExtra(uint8_t type);

    BSExtraData* head;
    void* flags;
    void* tail;
};

class BSIntrusiveRefCounted {
public:
    uint32_t refCount;
};

// src: PC_PDB_2019 (layout from pack)
class ExtraDataList : public BSIntrusiveRefCounted {
public:
    BSExtraData* GetExtraData(uint8_t type) const;
    BSExtraData* AddExtra(BSExtraData* extra);
    void ClearAction(OBJECT_ACTION aeType);

    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
};

// src: PC_PDB_2019 0x140096650
void ExtraDataList::ClearAction(OBJECT_ACTION aeType) {
    ExtraAction* action = static_cast<ExtraAction*>(GetExtraData(kAction));
    if (action) {
        int flags = action->cFlags & ~aeType;
        if (flags == 1 && !action->pActionRef) {
            BSAutoWriteLock guard(&ExtraRWLock);
            BSExtraData* extra = ExtraData.UnlinkExtra(action->type);
            if (extra)
                delete extra;
        } else
            action->cFlags = static_cast<uint8_t>(flags);
    } else if (aeType == 1) {
        void* memory = MemoryManager::GetSingleton().Allocate(sizeof(ExtraAction), 0, false);
        AddExtra(memory ? new (memory) ExtraAction(0) : 0);
    }
}
}   // namespace f4m_140096650

// @f4 0x1400968a0
namespace f4m_1400968a0 {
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
    kExtraData_Action = 0x0d
};

enum OBJECT_ACTION {
    OBJECT_ACTION_NONE = 0,
    OBJECT_ACTION_RESET = 1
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

class TESObjectREFR;

// src: PC_PDB_2019 (class name)
class ExtraAction : public BSExtraData {
public:
    explicit ExtraAction(TESObjectREFR* apActionRef);
    virtual ~ExtraAction();

    uint8_t ucAction;              // 18
    TESObjectREFR* pActionRef;     // 20
};

// ExtraDataList::GetByType
BSExtraData* FUN_1400436a0(class ExtraDataList* apList, uint8_t aeType);

// src: PC_PDB_2019 (class and member names)
class BaseExtraList {
public:
    BSExtraData* UnlinkExtra(uint8_t aeType);

    BSExtraData* pHead;        // 00
    BSExtraData** ppTail;      // 08
    uint8_t* pPresenceBits;    // 10
};

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    BSExtraData* AddExtra(BSExtraData* apExtra);
    void SetActionRef(TESObjectREFR* apRefIn);

    uint64_t uiRefCount;           // 00
    BaseExtraList ExtraData;       // 08
    BSReadWriteLock ExtraRWLock;   // 20
};

// src: PC_PDB_2019 0x1400968a0
void ExtraDataList::SetActionRef(TESObjectREFR* apRefIn)
{
    ScopedMemoryContext context(94);
    ExtraAction* pExtra = static_cast<ExtraAction*>(FUN_1400436a0(this, kExtraData_Action));
    if (pExtra) {
        if (pExtra->ucAction == OBJECT_ACTION_RESET && !apRefIn) {
            BSAutoLock<BSReadWriteLock, BSAutoWriteLockPolicy> kLock(ExtraRWLock);
            BSExtraData* pRemoved = ExtraData.UnlinkExtra(pExtra->ucType);
            if (pRemoved)
                delete pRemoved;
        } else {
            pExtra->pActionRef = apRefIn;
        }
    } else if (apRefIn) {
        AddExtra(new ExtraAction(apRefIn));
    }
}
}   // namespace f4m_1400968a0

// @f4 0x1400969c0
namespace f4m_1400969c0 {
extern char DAT_1438cc980[];          // the memory manager's storage
extern unsigned int DAT_1438cce00;    // its initialisation fence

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

// src: PC_PDB_2019 (BSReadWriteLock)
class BSReadWriteLock
{
public:
    void LockForWrite() throw();
    void UnlockWrite() throw();

    uint32_t uiWriterThread;   // 00
    uint32_t uiLockCount;      // 04
};

// src: PC_PDB_2019 (BSAutoWriteLock)
class BSAutoWriteLock
{
public:
    BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (pLock)
            pLock->UnlockWrite();
    }

    BSReadWriteLock* pLock;
};

class TESObjectREFR;

// src: PC_PDB_2019 (BSExtraData, reduced)
class BSExtraData
{
public:
    virtual ~BSExtraData();

    static void* operator new(size_t aSize) { return MemoryManager::GetSingleton().Allocate(aSize, 0, false); }
    static void operator delete(void* apMemory);

    BSExtraData* pNext;         // 08
    uint16_t usFlags;           // 10
    uint8_t eType;              // 12
};

// src: PC_PDB_2019 (OBJECT_ACTION)
enum OBJECT_ACTION
{
    OBJECT_ACTION_NONE = 0,
    OBJECT_ACTION_ACTIVATE = 1
};

// src: PC_PDB_2019 (ExtraAction)
class ExtraAction : public BSExtraData
{
public:
    enum { EXTRATYPE = 0xd };

    ExtraAction(unsigned char aucAction, TESObjectREFR* apRef) throw();

    unsigned char ucAction;       // 18
    TESObjectREFR* pActionRef;    // 20
};

// src: PC_PDB_2019 (BaseExtraList, reduced)
class BaseExtraList
{
public:
    BSExtraData* UnlinkExtra(unsigned char aeType) throw();

    BSExtraData* pHead;           // 00
    BSExtraData** ppTail;         // 08
    uint8_t* pPresenceFlags;      // 10
};

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    BSExtraData* AddExtra(BSExtraData* apExtra) throw();
    // ExtraDataList::GetByType (bound with a struct-keyed BSExtraData)
    BSExtraData* FUN_1400436a0(unsigned char aeType) throw();

    void SetActionAndRef(OBJECT_ACTION aeType, TESObjectREFR* apRefIn);

    uint32_t uiRefCount;          // 00
    BaseExtraList ExtraData;      // 08
    BSReadWriteLock ExtraRWLock;  // 20
};

// src: PC_PDB_2019 0x1400969c0
void ExtraDataList::SetActionAndRef(OBJECT_ACTION aeType, TESObjectREFR* apRefIn)
{
    ExtraAction* pExtra = static_cast<ExtraAction*>(FUN_1400436a0(ExtraAction::EXTRATYPE));
    if (pExtra)
    {
        int iAction = pExtra->ucAction | aeType;
        if (iAction == OBJECT_ACTION_ACTIVATE && !apRefIn)
        {
            BSAutoWriteLock locker(&ExtraRWLock);
            delete ExtraData.UnlinkExtra(pExtra->eType);
        }
        else
        {
            pExtra->ucAction = (unsigned char)iAction;
            pExtra->pActionRef = apRefIn;
        }
    }
    else if (aeType != OBJECT_ACTION_ACTIVATE || apRefIn)
    {
        AddExtra(new ExtraAction((unsigned char)(aeType | OBJECT_ACTION_ACTIVATE), apRefIn));
    }
}
}   // namespace f4m_1400969c0

// @f4 0x140096c10
namespace f4m_140096c10 {
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

struct BSExtraData;

class ExtraDataList {
public:
    void AddFactionChangesExtra();
    BSExtraData* GetByType(unsigned char type);
};

extern "C" {
BSExtraData* FUN_140042fa0(ExtraDataList* list, BSExtraData* extra);
void FUN_141b0f450(char* buffer, unsigned int* fence);
void* FUN_1400bd3d0(void* object);
}


struct ContextGuard {
    uint32_t saved;
    ContextGuard() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = 94; }
    ~ContextGuard() { DAT_146a8c9c0 = saved; }
};

// src: PC_PDB_2019 0x140096c10
// Adds an ExtraFactionChanges record when this list does not already carry one.
void ExtraDataList::AddFactionChangesExtra()
{
    ContextGuard guard;

    if (!GetByType(0x5B)) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);

        BSExtraData* extra = reinterpret_cast<BSExtraData*>(DAT_1438cc980.Allocate(0x40, 0, false));
        if (extra)
            extra = reinterpret_cast<BSExtraData*>(FUN_1400bd3d0(extra));
        FUN_140042fa0(this, extra);
    }
}
}   // namespace f4m_140096c10

// @f4 0x140096dd0
namespace f4m_140096dd0 {
class TESFaction;

// The thread's memory context (declared the same way in Setting.h): allocations are filed under its current value.
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// The memory contexts allocations are filed under. Only the one this function uses is listed; its enumerator name
// is reasoned.
enum MEM_CONTEXT
{
    MEM_CONTEXT_EXTRA_DATA = 0x5E
};

// Files the allocations of its scope under a memory context and restores the previous one at scope exit.
// src: shared symbol map ??0AutoMemContext@@QEAA@W4MEM_CONTEXT@@_NPEBDH@Z (the constructor, which the game inlines
// here). Its last three parameters leave no code in this build, so their defaults are reasoned.
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT aeContext, bool = false, const char* = 0, int = 0) : uiPreviousContext(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = aeContext;
    }
    ~AutoMemContext() { DAT_146a8c9c0 = uiPreviousContext; }

private:
    uint32_t uiPreviousContext;
};

// One piece of extra data on a reference.
class BSExtraData
{
public:
    virtual ~BSExtraData();

    // Extra data comes from the engine heap.
    static void* operator new(size_t stSize) { return MemoryManager::Instance().Allocate(stSize, 0, false); }
    static void operator delete(void* pvMem) { MemoryManager::Instance().Deallocate(pvMem, false); }

    BSExtraData*   pNext;     // 0x08
    unsigned short usFlags;   // 0x10
    unsigned char  eType;     // 0x12
};

// A reference's own changes to its factions. Only the crime-faction override is used here; the member names are
// reasoned.
class ExtraFactionChanges : public BSExtraData
{
public:
    ExtraFactionChanges();

    bool        bRemoveCrimeFaction;   // 0x18: the reference has no crime faction, whatever its base form says
    void*       unk20;                 // 0x20
    void*       unk28;                 // 0x28
    void*       unk30;                 // 0x30
    TESFaction* pCrimeFaction;         // 0x38
};

class ExtraDataList;

// ExtraDataList::GetByType. The shared map binds that name with BSExtraData as a struct, the other members with it as
// a class, so this one call goes through its address.
BSExtraData* FUN_1400436a0(ExtraDataList* apList, unsigned char aeType);

class ExtraDataList
{
public:
    enum { EXTRA_FACTION_CHANGES = 0x5B };

    BSExtraData* AddExtra(BSExtraData* apExtra);
    void AddCrimeFaction(TESFaction* apFaction);
};

// src: PC_PDB_2019 0x140096dd0
void ExtraDataList::AddCrimeFaction(TESFaction* apFaction)
{
    AutoMemContext memContext(MEM_CONTEXT_EXTRA_DATA);
    ExtraFactionChanges* pExtra = static_cast<ExtraFactionChanges*>(FUN_1400436a0(this, EXTRA_FACTION_CHANGES));
    if (!pExtra)
    {
        pExtra = new ExtraFactionChanges;
        AddExtra(pExtra);
    }
    if (!apFaction)
        pExtra->bRemoveCrimeFaction = true;
    pExtra->pCrimeFaction = apFaction;
}
}   // namespace f4m_140096dd0
