// src/f4staging/f4blk_140090000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>
#include "NiRefObject.h"

// @f4 0x1400941b0
namespace f4m_1400941b0 {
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
    kExtraData_PatrolRefInUseData = 0x84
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

// src: PC_PDB_2019 (class name)
class TESForm {
public:
    virtual ~TESForm();

    char pad08[0x14 - 0x08];
    uint32_t uiFormID;  // 14
};

// src: PC_PDB_2019 (class name)
class TESObjectREFR : public TESForm {
};

// src: PC_PDB_2019 (class name).  Reasoned field.
class ExtraPatrolRefInUseData : public BSExtraData {
public:
    explicit ExtraPatrolRefInUseData(TESObjectREFR* apUser);
    virtual ~ExtraPatrolRefInUseData();

    uint32_t uiUserID;  // 18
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
    bool SetPatrolRefInUse(TESObjectREFR* apUser);

    uint64_t uiRefCount;           // 00
    BaseExtraList ExtraData;       // 08
    BSReadWriteLock ExtraRWLock;   // 20
};

// src: PC_PDB_2019 0x1400941b0
bool ExtraDataList::SetPatrolRefInUse(TESObjectREFR* apUser)
{
    ScopedMemoryContext context(94);
    BSAutoLock<BSReadWriteLock, BSAutoWriteLockPolicy> kLock(ExtraRWLock);
    bool bResult = false;
    if (apUser) {
        ExtraPatrolRefInUseData* pExtra = static_cast<ExtraPatrolRefInUseData*>(ExtraData.GetByType(kExtraData_PatrolRefInUseData));
        if (pExtra) {
            if (pExtra->uiUserID == apUser->uiFormID)
                bResult = true;
        } else {
            ExtraData.AddExtra(new ExtraPatrolRefInUseData(apUser));
            bResult = true;
        }
    } else {
        bResult = true;
        if (ExtraData.HasType(kExtraData_PatrolRefInUseData)) {
            BSExtraData* pRemoved = ExtraData.UnlinkExtra(kExtraData_PatrolRefInUseData);
            if (pRemoved)
                delete pRemoved;
        }
    }
    return bResult;
}
}   // namespace f4m_1400941b0

// @f4 0x140094320
namespace f4m_140094320 {
// src: PC_PDB_2019 0x140094320 (function name)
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
    EXTRA_PATROL_REF_IN_USE_DATA = 0x84
};

class TESObjectREFR;

// src: PDB 1.10.155 (members and methods this function uses; the size, 0x8)
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

// src: PDB 1.10.155 (Lock and Unlock with their parameter): the read-lock policy of the shared header's BSAutoLock
template <class T>
struct BSAutoLockReadLockPolicy
{
    static void Lock(T& aLock) { aLock.LockForRead(); }
    static void Unlock(T& aLock) { aLock.UnlockRead(); }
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

// src: PDB 1.10.155 (member, GetCanBeUsedBy; the size, 0x20)
class ExtraPatrolRefInUseData : public BSExtraData
{
public:
    bool GetCanBeUsedBy(const TESObjectREFR* apUser);

    unsigned int User;
};

// src: PDB 1.10.155 (members, HasExtra, GetExtraData and their parameter; the size, 0x18). HasExtra and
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


    BSExtraData* pHead;
    BSExtraData** ppTail;
    unsigned char* pFlags;
};

// src: PDB 1.10.155 (the reference count of the BSIntrusiveRefCounted base, members, GetPatrolRefCanBeUsedBy; the
// size, 0x28)
class ExtraDataList
{
public:
    bool GetPatrolRefCanBeUsedBy(const TESObjectREFR* apUser);

    unsigned int uiRefCount;
    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
};

// Whether the patrol reference may be used by the given reference (in the game's extra data memory context, with the
// list locked for reading): a patrol reference nobody is using may be used by anyone; otherwise its in-use data decides.
// The memory context's other arguments do not reach the code: written false, __FILE__ and __LINE__.
bool ExtraDataList::GetPatrolRefCanBeUsedBy(const TESObjectREFR* apUser)
{
    AutoMemContext memContext(MC_GAME_EXTRADATA, false, __FILE__, __LINE__);
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> listLock(ExtraRWLock);
    ExtraPatrolRefInUseData* pInUseData =
        static_cast<ExtraPatrolRefInUseData*>(ExtraData.GetExtraData(EXTRA_PATROL_REF_IN_USE_DATA));
    if (!pInUseData)
        return true;
    return pInUseData->GetCanBeUsedBy(apUser);
}
}   // namespace f4m_140094320

// @f4 0x140094630
namespace f4m_140094630 {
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
    kExtraData_SeenData = 0x05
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

// src: PC_PDB_2019 (class name)
class SeenData {
public:
    virtual ~SeenData();
};

// src: PC_PDB_2019 (class name).  Reasoned layout.
class ExtraSeenData : public BSExtraData {
public:
    ExtraSeenData();
    virtual ~ExtraSeenData();

    SeenData* pSeenData;  // 18
};

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    BSExtraData* AddExtra(BSExtraData* apExtra);
    bool RemoveExtra(uint8_t aeType);
    void SetSeenData(SeenData* apSeenData);
};

// src: PC_PDB_2019 0x140094630
void ExtraDataList::SetSeenData(SeenData* apSeenData)
{
    ScopedMemoryContext context(94);
    if (apSeenData) {
        ExtraSeenData* pExtra = static_cast<ExtraSeenData*>(FUN_1400436a0(this, kExtraData_SeenData));
        if (pExtra) {
            delete pExtra->pSeenData;
            pExtra->pSeenData = apSeenData;
        } else {
            pExtra = new ExtraSeenData();
            pExtra->pSeenData = apSeenData;
            AddExtra(pExtra);
        }
    } else {
        RemoveExtra(kExtraData_SeenData);
    }
}
}   // namespace f4m_140094630

// @f4 0x140094cc0
namespace f4m_140094cc0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long refCount;   // 0x08
};

struct BSExtraData {
    void* vtable;
    BSExtraData* next;   // 0x08
    uint32_t type;       // 0x10
};

class ExtraCell3D : public BSExtraData {
public:
    ExtraCell3D(NiRefObject* object);

    NiRefObject* object;   // 0x18
};

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);

struct SavedContext {
    uint32_t value;
};

struct ExtraDataList {
    BSExtraData* GetByType(unsigned char type);
    void FUN_140042fa0(BSExtraData* extra);
    void FUN_140043ea0(unsigned char type);
    void FUN_140094cc0(NiRefObject* object);
};

// Sets the cell's 3D on its ExtraCell3D, adding one when missing; a null object removes it.
void ExtraDataList::FUN_140094cc0(NiRefObject* object)
{
    SavedContext saved = { DAT_146a8c9c0 };
    DAT_146a8c9c0 = 0x5e;
    if (object) {
        ExtraCell3D* extra = static_cast<ExtraCell3D*>(GetByType(2));
        if (extra) {
            NiRefObject* old = extra->object;
            if (old != object) {
                _InterlockedIncrement(&object->refCount);
                extra->object = object;
                if (old) {
                    long count = _InterlockedDecrement(&old->refCount);
                    if (count == 0)
                        old->DeleteThis();
                }
            }
        } else {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            void* memory = DAT_1438cc980.Allocate(sizeof(ExtraCell3D), 0, false);
            ExtraCell3D* created = memory ? new (memory) ExtraCell3D(object) : 0;
            FUN_140042fa0(created);
        }
    } else {
        FUN_140043ea0(2);
    }
    DAT_146a8c9c0 = saved.value;
}
}   // namespace f4m_140094cc0

// @f4 0x140094dc0
namespace f4m_140094dc0 {
// src: PDB 1.10.155 (base)
class NiObject : public NiRefObject
{
};

// src: PDB 1.10.155 (base)
class NiObjectNET : public NiObject
{
};

// src: PDB 1.10.155 (base)
class NiAVObject : public NiObjectNET
{
};

// src: PDB 1.10.155 (base)
class NiNode : public NiAVObject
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
class ExtraCell3D : public BSExtraData
{
public:
    NiPointer<NiNode> spCellNode;  // 18
};

class ExtraDataList
{
public:
    BSExtraData* GetExtraData(uint8_t acType) const;
    NiNode* GetCell3D();
};

// src: PC_PDB_2019 0x140094dc0
NiNode* ExtraDataList::GetCell3D()
{
    ExtraCell3D* pExtra = static_cast<ExtraCell3D*>(GetExtraData(2));
    return pExtra ? pExtra->spCellNode : NiPointer<NiNode>();
}
}   // namespace f4m_140094dc0

// @f4 0x140094e80
namespace f4m_140094e80 {
extern __declspec(thread) int DAT_146a8c9c0;
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

struct bhkWorld
{
    virtual void Unk00();
    virtual void DeleteThis();
    volatile long refCount;
};

struct ExtraHavok
{
    uint8_t type;
    uint8_t pad1[0x17];
    bhkWorld* world;
    void* pad20;
};

struct AutoMemContext
{
    int saved;
    AutoMemContext(int ctx)
    {
        saved = DAT_146a8c9c0;
        DAT_146a8c9c0 = ctx;
    }
    ~AutoMemContext()
    {
        DAT_146a8c9c0 = saved;
    }
};

struct ExtraDataList
{
    void* vtbl;
    void FUN_140094e80(bhkWorld* apWorld);
};

void FUN_141b0f450(void*, void*);
void* FUN_141b0efd0(void*, int, int, int);
ExtraHavok* FUN_14007f0e0(void* memory, bhkWorld* apWorld);
ExtraHavok* FUN_1400436a0(ExtraDataList* list, uint8_t type);
uint8_t FUN_140043ea0(ExtraDataList* list, uint8_t type);
void* FUN_140042fa0(ExtraDataList* list, ExtraHavok* extra);

void ExtraDataList::FUN_140094e80(bhkWorld* apWorld)
{
    AutoMemContext ctx(0x5e);
    if (apWorld)
    {
        ExtraHavok* extra = FUN_1400436a0(this, 1);
        if (extra)
        {
            bhkWorld* old = extra->world;
            if (old != apWorld)
            {
                _InterlockedIncrement(&apWorld->refCount);
                extra->world = apWorld;
                if (old)
                {
                    long count0 = _InterlockedDecrement(&old->refCount);
                    if (count0 == 0)
                        old->DeleteThis();
                }
            }
        }
        else
        {
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            void* memory = FUN_141b0efd0(DAT_1438cc980, sizeof(ExtraHavok), 0, 0);
            ExtraHavok* created = memory ? FUN_14007f0e0(memory, apWorld) : 0;
            FUN_140042fa0(this, created);
        }
    }
    else
    {
        FUN_140043ea0(this, 1);
    }
}
}   // namespace f4m_140094e80

// @f4 0x140094f80
namespace f4m_140094f80 {
// src: PDB 1.10.155 (base)
class NiObject : public NiRefObject
{
};

// src: PDB 1.10.155 (base)
class bhkWorld : public NiObject
{
};

// src: PDB 1.10.155 (base)
class CellHfCollision : public NiRefObject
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

// src: PDB 1.10.155 (members)
class ExtraHavok : public BSExtraData
{
public:
    NiPointer<bhkWorld> spWorld;                    // 18
    NiPointer<CellHfCollision> spCellHfCollision;   // 20
};

class ExtraDataList
{
public:
    BSExtraData* GetExtraData(uint8_t acType) const;
    bhkWorld* GetbhkWorld() const;
};

// src: PC_PDB_2019 0x140094f80
bhkWorld* ExtraDataList::GetbhkWorld() const
{
    ExtraHavok* pExtra = static_cast<ExtraHavok*>(GetExtraData(1));
    return pExtra ? pExtra->spWorld : NiPointer<bhkWorld>();
}
}   // namespace f4m_140094f80
