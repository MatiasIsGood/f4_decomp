// src/f4staging/f4blk_1401a0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include <new>

// @f4 0x1401a81b0
namespace f4m_1401a81b0 {
struct BSReadWriteLock {
    uint8_t unk[8];
};

extern void FUN_141b109b0(BSReadWriteLock* lock);
extern void FUN_141b10c00(BSReadWriteLock* lock);

struct ScopedWriteLock {
    BSReadWriteLock* lock;
    ScopedWriteLock(BSReadWriteLock* l) : lock(l) { FUN_141b109b0(lock); }
    ~ScopedWriteLock() { if (lock) FUN_141b10c00(lock); }
};

struct Entry1a81b0 {
    uint8_t unk00[0x10];
    uint16_t flags10;
    uint8_t unk12[0xe];
    uint64_t q20;
    uint64_t q28;
};

struct Sub1a81b0 {
    uint8_t unk00[8];
    uint8_t sub8[0x18];
    BSReadWriteLock lock20;
};

struct Arg1a81b0 {
    uint8_t unk00[0x18];
    Sub1a81b0* p18;
};

struct Obj1a81b0 {
    uint8_t unk00[0x10];
    void* p10;
};

extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern void FUN_141b0f450(void* mm, uint32_t* pId);
extern void* FUN_141b0efd0(void* mm, size_t sz, uint32_t align, uint8_t flag);
extern Entry1a81b0* FUN_1400892e0(Sub1a81b0* sub);
extern Entry1a81b0* FUN_1400aa210(void* mem);
extern void FUN_140080410(void* sub, Entry1a81b0* e);
extern void FUN_1400c0b30(Entry1a81b0* e, void* p10);

// src: PC_PDB_2019 0x1401a81b0
void fn_1401a81b0(Obj1a81b0* self, void* arg2, Arg1a81b0* arg3) {
    Sub1a81b0* sub = arg3->p18;
    Entry1a81b0* e = FUN_1400892e0(sub);
    if (!e) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        void* mem = FUN_141b0efd0(DAT_1438cc980, 0x48, 0, 0);
        e = mem ? FUN_1400aa210(mem) : 0;
        {
            ScopedWriteLock guard(&sub->lock20);
            FUN_140080410(sub->sub8, e);
        }
    }
    if (!e->q20 && !e->q28) {
        e->flags10 |= 1;
        FUN_1400c0b30(e, self->p10);
    }
}
}   // namespace f4m_1401a81b0

// @f4 0x1401a8280
namespace f4m_1401a8280 {
// src: PC_PDB_2019 0x1401a8280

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

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

class BSReadWriteLock {
public:
    void LockForRead();
    void LockForWrite();
    void UnlockRead();
    void UnlockWrite();

    uint32_t uiWriterThread;
    uint32_t uiLockCount;
};

// Holds a read lock for its scope.
class BSAutoReadLock {
public:
    BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

// Holds a write lock for its scope.
class BSAutoWriteLock {
public:
    BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (pLock)
            pLock->UnlockWrite();
    }

    BSReadWriteLock* pLock;
};

enum EXTRA_DATA_TYPE {
    EXTRA_INSTANCE_DATA = 0x35,
    EXTRA_MOD_RANK_DATA = 0xba
};

class BSExtraData {
public:
    BSExtraData(uint8_t aucType) : pNext(0), usFlags(0), ucType(aucType) {}
    virtual ~BSExtraData();

    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t ucType;
};

class TESBoundObject;
class TBO_InstanceData;
class BGSAttachParentArray;

namespace BGSMod {
namespace Attachment {
class Mod;
}
}

class BGSObjectInstanceExtra : public BSExtraData {
public:
    BGSObjectInstanceExtra() : BSExtraData(EXTRA_INSTANCE_DATA), pValues(0) {}
    virtual ~BGSObjectInstanceExtra();

    uint32_t GetNumMods(bool abIncludeInherited) const;
    void AddMod(const BGSMod::Attachment::Mod& arMod, uint8_t aucSlot, uint8_t aucRank, bool abRemoveInvalid);
    bool HasMod(const BGSMod::Attachment::Mod& arMod);
    uint32_t RemoveMod(const BGSMod::Attachment::Mod* apMod, uint8_t aucSlot);
    uint32_t RemoveInvalidMods(const BGSAttachParentArray* apParents);

    void* pValues;
    void* pUnk20;
};

class BaseExtraList {
public:
    BSExtraData* GetExtraData(uint8_t aucType) const;
    BSExtraData* AddExtra(BSExtraData* apExtra);
    bool RemoveExtra(uint8_t aucType);

    void* pHead;
    void* pTail;
    void* pFlags;
};

class ExtraDataList {
public:
    BSExtraData* GetByType(EXTRA_DATA_TYPE aeType) const
    {
        BSAutoReadLock locker(&extraRWLock);
        return baseExtras.GetExtraData(static_cast<uint8_t>(aeType));
    }
    BSExtraData* AddExtra(BSExtraData* apExtra)
    {
        BSAutoWriteLock locker(&extraRWLock);
        return baseExtras.AddExtra(apExtra);
    }
    bool RemoveByType(EXTRA_DATA_TYPE aeType)
    {
        BSAutoWriteLock locker(&extraRWLock);
        return baseExtras.RemoveExtra(static_cast<uint8_t>(aeType));
    }
    TBO_InstanceData* CreateInstanceData(TESBoundObject* apObject, bool abForce);

    void* vtable;
    BaseExtraList baseExtras;
    mutable BSReadWriteLock extraRWLock;
};

class BaseFormComponent;

class TESForm {
public:
    BaseFormComponent* FUN_140154b60(uint32_t auiType) const;   // GetFormComponent
};

class TESBoundObject : public TESForm {
};

template <class T>
class BSTSmartPointer {
public:
    T* get() const { return pPtr; }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

class BGSInventoryItem {
public:
    class Stack {
    public:
        bool IsEquipLocked() const { return (usFlags >> 3) & 1; }

        void* vtable;
        uint32_t uiRefCount;
        BSTSmartPointer<Stack> spNextStack;
        BSTSmartPointer<ExtraDataList> spExtra;
        uint32_t uiCount;
        uint16_t usFlags;
    };

    class StackDataWriteFunctor {
    public:
        virtual ~StackDataWriteFunctor();
        virtual void WriteDataImpl(TESBoundObject& arBaseObj, Stack& arStack) = 0;

        bool bShouldSplitStacks;
    };

    class ModifyModDataFunctor : public StackDataWriteFunctor {
    protected:
        virtual void WriteDataImpl(TESBoundObject& arBaseObj, Stack& arStack);

    public:
        BGSMod::Attachment::Mod* pMod;
        TESBoundObject* pFoundObj;
        bool* pSuccess;
        const uint8_t ucSlotIndex;
        const bool bAttach;
        bool bEquipLocked;
    };
};

void BGSInventoryItem::ModifyModDataFunctor::WriteDataImpl(TESBoundObject& arBaseObj, Stack& arStack)
{
    ExtraDataList* pExtra = arStack.spExtra.get();
    bool bLocked = arStack.IsEquipLocked();
    pFoundObj = &arBaseObj;
    bEquipLocked = bLocked;
    BGSObjectInstanceExtra* pInstanceExtra = static_cast<BGSObjectInstanceExtra*>(pExtra->GetByType(EXTRA_INSTANCE_DATA));
    if (!pInstanceExtra) {
        if (!bAttach)
            return;
        pInstanceExtra = new (MemoryManager::GetSingleton().Allocate(sizeof(BGSObjectInstanceExtra), 0, false)) BGSObjectInstanceExtra();
        pExtra->AddExtra(pInstanceExtra);
        if (!pInstanceExtra)
            return;
    }
    uint32_t uiNumMods = static_cast<uint32_t>(-1);
    if (pMod) {
        if (bAttach) {
            pInstanceExtra->AddMod(*pMod, ucSlotIndex, 1, true);
            if (pSuccess) {
                pInstanceExtra->RemoveInvalidMods(reinterpret_cast<const BGSAttachParentArray*>(arBaseObj.FUN_140154b60('APPA')));
                *pSuccess &= pInstanceExtra->HasMod(*pMod);
            }
        } else {
            uint32_t uiOldNumMods = pSuccess ? pInstanceExtra->GetNumMods(false) : static_cast<uint32_t>(-1);
            uiNumMods = pInstanceExtra->RemoveMod(pMod, ucSlotIndex);
            if (pSuccess)
                *pSuccess &= uiOldNumMods > uiNumMods;
        }
    }
    pExtra->RemoveByType(EXTRA_MOD_RANK_DATA);
    if (!pMod && !bAttach) {
        if (pSuccess)
            *pSuccess = true;
    } else if (uiNumMods != 0) {
        pExtra->CreateInstanceData(&arBaseObj, true);
        return;
    }
    pExtra->RemoveByType(EXTRA_INSTANCE_DATA);
}
}   // namespace f4m_1401a8280
