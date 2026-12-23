// src/f4staging/f4blk_1409d0000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"

// @f4 0x1409d5000
namespace f4m_1409d5000 {
class BSExtraData;
class TBO_InstanceData;
class BGSMod;

class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();
    uint32_t uiWriterThread;
    int32_t iLock;
};

class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock) {
            pLock->UnlockRead();
        }
    }
    BSReadWriteLock* pLock;
};

class BaseExtraList
{
public:
    BSExtraData* GetExtraData(uint8_t aeType) const;
    void* pHead;
    void* pTail;
    void* pFlags;
};

enum { EXTRA_OBJECT_INSTANCE = 0x35 };

class ExtraDataList
{
public:
    TBO_InstanceData* GetInstanceData() const;
    BSExtraData* GetByType(uint8_t aeType)
    {
        BSAutoReadLock lock(&ExtraLock);
        return List.GetExtraData(aeType);
    }
    void* vtable;
    BaseExtraList List;
    BSReadWriteLock ExtraLock;
};

class BGSBipedObjectForm
{
public:
    bool FillsMatchingBipedSlots(BGSBipedObjectForm* apOther);
    void* vtable;
    uint32_t uiSlots;
};

class TESObjectARMOPad
{
public:
    virtual ~TESObjectARMOPad();
    char pad08[0x1E0 - 0x8];
};

class TESObjectARMO : public TESObjectARMOPad, public BGSBipedObjectForm
{
};

struct BGSObjectInstance {
    TESObjectARMO* pObject;
    TBO_InstanceData* pInstanceData;
};

struct Stack {
    void* vtable;
    uint32_t uiRefCount;
    Stack* pNextStack;
    ExtraDataList* pExtra;
};

struct ModVisitInner {
    void*& rModList;
    TBO_InstanceData*& rpInstanceData;
    void*& rResult;
};

struct ModVisitOuter {
    bool& rbFound;
    ModVisitInner& rInner;
};

struct ModVisitor {
    ModVisitOuter& rOuter;
};

// BGSObjectInstanceExtra::ForEachModIndexData<lambda>
void FUN_1409db020(BSExtraData* apInstanceExtra, ModVisitor& arVisitor);

struct EquipStackVisitor {
    BGSObjectInstance*& rpInstance;
    BGSObjectInstance& rIgnoredInstance;
    Stack*& rpIgnoredStack;
    TESObjectARMO*& rpArmor;
    void*& rModList;
    void*& rResult;
};

namespace BSContainer {
enum ForEachResult { FER_STOP = 0, FER_CONTINUE = 1 };
}

BSContainer::ForEachResult FUN_1409d5000(EquipStackVisitor& arSelf, Stack& arStack)
{
    BGSObjectInstance* pInstance = arSelf.rpInstance;
    bool bVisit = true;
    if (pInstance && (pInstance != &arSelf.rIgnoredInstance || arSelf.rpIgnoredStack != &arStack)) {
        TESObjectARMO* pArmor = arSelf.rpArmor;
        bVisit = !pArmor->FillsMatchingBipedSlots(pInstance->pObject);
    }
    if (bVisit) {
        BSExtraData* pInstanceExtra = arStack.pExtra->GetByType(EXTRA_OBJECT_INSTANCE);
        if (pInstanceExtra) {
            TBO_InstanceData* pInstanceData = arStack.pExtra->GetInstanceData();
            bool bFound = false;
            ModVisitInner inner = { arSelf.rModList, pInstanceData, arSelf.rResult };
            ModVisitOuter outer = { bFound, inner };
            ModVisitor visitor = { outer };
            FUN_1409db020(pInstanceExtra, visitor);
        }
    }
    return BSContainer::FER_CONTINUE;
}
}   // namespace f4m_1409d5000

// @f4 0x1409d5320
namespace f4m_1409d5320 {
class TESBoundObject;

namespace BGSMod {
namespace Attachment {
class Mod;
}
}

class BSReadWriteLock {
public:
    void LockForRead();
    void LockForWrite();
    void UnlockRead();
    void UnlockWrite();

    uint32_t uiWriterThread;
    uint32_t uiLockState;
};

template <class T>
struct BSAutoLockReadLockPolicy {
    static void Lock(T& arLock) { arLock.LockForRead(); }
    static void Unlock(T& arLock) { arLock.UnlockRead(); }
};

template <class T>
struct BSAutoLockWriteLockPolicy {
    static void Lock(T& arLock) { arLock.LockForWrite(); }
    static void Unlock(T& arLock) { arLock.UnlockWrite(); }
};

class BSExtraData {
public:
    BSExtraData(uint8_t aucType) : pNext(0), usFlags(0), ucType(aucType) {}
    virtual ~BSExtraData();

    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t ucType;
};

class BGSObjectInstanceExtra : public BSExtraData {
public:
    static void* operator new(size_t aSize) {
        return MemoryManager::Instance().Allocate(aSize, 0, false);
    }

    BGSObjectInstanceExtra() : BSExtraData(0x35), pValues(0) {}
    virtual ~BGSObjectInstanceExtra();

    void AddMod(const BGSMod::Attachment::Mod& arMod, uint8_t aucAttachIndex, uint8_t aucRank, bool abRemove);

    void* pValues;
    uint64_t unk20;
};

class BaseExtraList {
public:
    BSExtraData* GetExtraData(uint8_t aucType) const;
    BSExtraData* AddExtra(BSExtraData* apExtra);

    BSExtraData* pHead;
    void* pPresenceBitfield;
    uint64_t unk10;
};

class ExtraDataList {
public:
    static void* operator new(size_t aSize) {
        return MemoryManager::Instance().Allocate(aSize, 0, false);
    }

    ExtraDataList();

    BSExtraData* GetExtraData(uint8_t aucType) {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(m_lock);
        return m_extraData.GetExtraData(aucType);
    }

    BSExtraData* AddExtra(BSExtraData* apExtra) {
        BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> lock(m_lock);
        return m_extraData.AddExtra(apExtra);
    }

    uint64_t refCount;
    BaseExtraList m_extraData;
    BSReadWriteLock m_lock;
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    const BSTSmartPointer& operator=(T* apPtr);

    T* pPtr;
};

struct FindBatteryModFunctor {
    FindBatteryModFunctor(TESBoundObject& arBattery, BGSMod::Attachment::Mod*& arpMod)
        : pBattery(&arBattery), ppMod(&arpMod) {}

    TESBoundObject* pBattery;
    BGSMod::Attachment::Mod** ppMod;
};

class TESDataHandler {
public:
    void FUN_1409da0d0(int aFormType, const FindBatteryModFunctor& aFunctor);
};

extern TESDataHandler* DAT_1458cf080;

static inline BGSMod::Attachment::Mod* FindBatteryMod(TESBoundObject& arBattery) {
    BGSMod::Attachment::Mod* pBatteryMod = 0;
    FindBatteryModFunctor functor(arBattery, pBatteryMod);
    DAT_1458cf080->FUN_1409da0d0(0x8f, functor);
    return pBatteryMod;
}

namespace {

// src: PC_PDB_2019 0x1409d5320
void HandleBatteryAddedToEnteringActor(
    TESBoundObject& arBattery,
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount>& arspNewArmorExtra)
{
    BGSMod::Attachment::Mod* pBatteryMod = FindBatteryMod(arBattery);

    if (pBatteryMod) {
        if (!arspNewArmorExtra.pPtr) {
            arspNewArmorExtra = new ExtraDataList();
        }

        ExtraDataList* pExtra = arspNewArmorExtra.pPtr;
        BGSObjectInstanceExtra* pObjInst =
            static_cast<BGSObjectInstanceExtra*>(pExtra->GetExtraData(0x35));
        if (!pObjInst) {
            pObjInst = new BGSObjectInstanceExtra();
            arspNewArmorExtra.pPtr->AddExtra(pObjInst);
        }

        pObjInst->AddMod(*pBatteryMod, 0, 1, true);
    }
}

} // namespace
}   // namespace f4m_1409d5320
