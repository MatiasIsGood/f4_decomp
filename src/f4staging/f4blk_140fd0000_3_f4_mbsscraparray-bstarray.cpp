// src/f4staging/f4blk_140fd0000_3_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <intrin.h>

// @f4 0x140fd3680
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140fd3680 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    explicit BSScrapArray(uint32_t auiCount)
    {
        InitialReserve(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), auiCount, sizeof(T));
    }
    ~BSScrapArray()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
    void push_back(const T& aValue)
    {
        uint32_t uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), capacity, sizeof(T));
        static_cast<T*>(data)[uiIndex] = aValue;
    }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(data)[auiIndex]; }
};

class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();
};

template <uint32_t BufferSize>
class BSTSmallArrayHeapAllocator {
public:
    BSTSmallArrayHeapAllocator()
    {
        uiAllocSize = 0;
        uiUsingInternalBuffer = 1;
    }

    uint32_t uiAllocSize : 31;
    uint32_t uiUsingInternalBuffer : 1;
    union {
        void* pHeap;
        char cBuffer[BufferSize];
    } Data;
};

template <class T, uint32_t N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase {
public:
    BSTSmallArray() {}
    ~BSTSmallArray()
    {
        if (this->uiUsingInternalBuffer || this->Data.pHeap) {
            reinterpret_cast<BSTSmallArrayHeapAllocatorCore*>(this)->Deallocate();
            size = 0;
        }
    }
};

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

namespace BSRandom {
    uint32_t UnsignedInt(uint32_t auiMax);
}

class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

template <class T>
class NiPointer {
public:
    NiPointer& operator=(T* apObject)
    {
        if (pObject != apObject) {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = pObject;
            pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    T* pObject;
};

class BSPointerHandle {
public:
    BSPointerHandle() : uiHandle(0) {}
    BSPointerHandle(const BSPointerHandle& arHandle) : uiHandle(arHandle.uiHandle) {}
    uint32_t uiHandle;
};

class TESBoundObject;
class TESObjectCELL;
class TESAmmo;
class TESContainer;
class TESObjectREFR;

class BGSInventoryItem {
public:
    static BGSInventoryItem& GetScratchItem();

    TESBoundObject* pObject;
    void* pStackData;
};

struct InventoryItemArray {
    BGSInventoryItem* pItems;
    uint32_t uiCapacity;
    uint32_t uiSize;
    uint8_t unk10[0x8];
};

struct BGSInventoryList {
    uint8_t unk00[0x58];
    InventoryItemArray data;
    uint8_t unk70[0x8];
    BSReadWriteLock rwLock;
};

struct RemoveItemData {
    RemoveItemData(TESBoundObject* apObject, int aiCount, int aeReason = 0)
        : pObject(apObject), iCount(aiCount), eReason(aeReason), pOtherContainer(0), pDropLoc(0), pRotate(0)
    {
    }

    BSTSmallArray<uint32_t, 4> stackData;
    TESBoundObject* pObject;
    int iCount;
    int eReason;
    TESObjectREFR* pOtherContainer;
    const NiPoint3* pDropLoc;
    const NiPoint3* pRotate;
};

class TESForm {
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00a();
    virtual void Unk00b();
    virtual void Unk00c();
    virtual void Unk00d();
    virtual void Unk00e();
    virtual void Unk00f();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk01a();
    virtual void Unk01b();
    virtual void Unk01c();
    virtual void Unk01d();
    virtual void Unk01e();
    virtual void Unk01f();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk02a();
    virtual void Unk02b();
    virtual void Unk02c();
    virtual void Unk02d();
    virtual void Unk02e();
    virtual void Unk02f();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk03a();
    virtual void Unk03b();
    virtual void Unk03c();
    virtual void Unk03d();
    virtual void Unk03e();
    virtual void Unk03f();
    virtual void Unk040();
    virtual void Unk041();
    virtual void Unk042();
    virtual void Unk043();
    virtual void Unk044();
    virtual void Unk045();
    virtual void Unk046();
    virtual void Unk047();
    virtual void Unk048();
    virtual void Unk049();
    virtual void Unk04a();
    virtual void Unk04b();
    virtual void Unk04c();
    virtual void Unk04d();
    virtual void Unk04e();
    virtual void Unk04f();
    virtual void Unk050();
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();
    virtual void Unk057();
    virtual void Unk058();
    virtual void Unk059();
    virtual void Unk05a();
    virtual void Unk05b();
    virtual void Unk05c();
    virtual void Unk05d();
    virtual void Unk05e();
    virtual void Unk05f();
    virtual void Unk060();
    virtual void Unk061();
    virtual void Unk062();
    virtual void Unk063();
    virtual void Unk064();
    virtual void Unk065();
    virtual void Unk066();
    virtual void Unk067();
    virtual void Unk068();
    virtual void Unk069();
    virtual void Unk06a();
    virtual void Unk06b();
    virtual void Unk06c();
    virtual BSPointerHandle RemoveItem(const RemoveItemData& arData);   // +0x368
    virtual void Unk06e();
    virtual void Unk06f();
    virtual void Unk070();
    virtual void Unk071();
    virtual void Unk072();
    virtual void Unk073();
    virtual void Unk074();
    virtual void Unk075();
    virtual void Unk076();
    virtual void Unk077();
    virtual void Unk078();
    virtual void Unk079();
    virtual void Unk07a();
    virtual void Unk07b();
    virtual void Unk07c();
    virtual void Unk07d();
    virtual void Unk07e();
    virtual void Unk07f();
    virtual void Unk080();
    virtual void Unk081();
    virtual void Unk082();
    virtual void Unk083();
    virtual void Unk084();
    virtual void Unk085();
    virtual void Unk086();
    virtual void Unk087();
    virtual void Unk088();
    virtual void Unk089();
    virtual void Unk08a();
    virtual void Unk08b();
    virtual void Unk08c();
    virtual void Unk08d();
    virtual void Unk08e();
    virtual void Unk08f();
    virtual void Unk090();
    virtual void Unk091();
    virtual void Unk092();
    virtual void Unk093();
    virtual void Unk094();
    virtual void Unk095();
    virtual void Unk096();
    virtual void Unk097();
    virtual void Unk098();
    virtual void Unk099();
    virtual void Unk09a();
    virtual void Unk09b();
    virtual void Unk09c();
    virtual void Unk09d();
    virtual void Unk09e();
    virtual void Unk09f();
    virtual void Unk0a0();
    virtual void Unk0a1();
    virtual void Unk0a2();
    virtual void Unk0a3();
    virtual void Unk0a4();
    virtual void Unk0a5();
    virtual void Unk0a6();
    virtual void Unk0a7();
    virtual void Unk0a8();
    virtual void Unk0a9();
    virtual void Unk0aa();
    virtual void Unk0ab();
    virtual void Unk0ac();
    virtual void Unk0ad();
    virtual void Unk0ae();
    virtual void Unk0af();
    virtual void InitHavok();   // +0x580
    virtual void Unk0b1();
    virtual void Unk0b2();
    virtual void Unk0b3();
    virtual void Unk0b4();
    virtual void Unk0b5();
    virtual void Unk0b6();
    virtual void Unk0b7();
    virtual void Unk0b8();
    virtual void Unk0b9();
    virtual void Unk0ba();
    virtual void Unk0bb();
    virtual void Unk0bc();
    virtual void Unk0bd();
    virtual void Unk0be();
    virtual void SetParentCell(TESObjectCELL* apCell);   // +0x5f8
    uint8_t unk08[0x18];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    uint32_t GetInventoryItemCount() const;
    const BGSInventoryItem* GetInventoryItemAt(uint32_t auiIndex) const;

    uint8_t unk30[0xc8];
    BGSInventoryList* pInventoryList;
};

class BSMagicShaderParticles {
public:
    BSMagicShaderParticles();
    uint8_t unk00[0x13];
    bool bEnabled;
    uint8_t unk14[0xc];
};

inline TESBoundObject* GetItemObject(const BGSInventoryItem* apItem)
{
    return apItem ? apItem->pObject : 0;
}

struct ProcessLists_140fd3680 {
    uint8_t unk000[0xd80];
    TESObjectREFR* pAmmoContainer;
};

extern ProcessLists_140fd3680* DAT_145aa4388;
extern TESAmmo* DAT_1458e3258;

bool FUN_14000ac90(const BSPointerHandle& arHandle, NiPointer<TESObjectREFR>& arSmartPointer);
TESContainer* FUN_1404011f0(TESObjectREFR* apRef);
bool FUN_140fdbd10(InventoryItemArray* apItems, void* apFunctor);
bool FUN_140fdbeb0(TESContainer* apContainer, void* apFunctor);

// Collects the indices of the inventory items of one form type.
struct CollectMiscItems {
    CollectMiscItems(uint32_t& arFormType, BSScrapArray<uint32_t>& arIndices, uint32_t& arItemIndex)
        : rFormType(arFormType), rIndices(arIndices), rItemIndex(arItemIndex)
    {
    }
    bool operator()(BGSInventoryItem& arItem) const;

    uint32_t& rFormType;
    BSScrapArray<uint32_t>& rIndices;
    uint32_t& rItemIndex;
};

// Passes each container object through the scratch inventory item.
struct VisitContainerObject {
    VisitContainerObject(BGSInventoryItem& arScratch, CollectMiscItems& arCollect) : rScratch(arScratch), rCollect(arCollect) {}
    bool operator()(TESBoundObject* apObject) const;

    BGSInventoryItem& rScratch;
    CollectMiscItems& rCollect;
};

class ProjectileLaunchData {
public:
    NiPoint3 Origin;
    NiPoint3 ContactNormal;
    void* pProjectileBase;
    TESObjectREFR* pShooter;
    void* pShooterCombatController;
    void* FromWeapon[2];
    TESAmmo* pFromAmmo;
    uint32_t EquipIndex;
    float fZAngle;
    float fXAngle;
    float fYAngle;
    TESObjectREFR* pHomingTarget;
    TESObjectCELL* pParentCell;
};

class Projectile : public TESObjectREFR {
protected:
    TESBoundObject* HandleAmmoRefLaunch(const ProjectileLaunchData& arData);
public:
    uint8_t unk100[0x78];
    NiPointer<TESObjectREFR> spDroppedRefr;
    uint8_t unk180[0x78];
    BSMagicShaderParticles* pParticles;
};

// src: PC_PDB_2019 0x140fd3680 (Game/Ai/Combat/Projectile.cpp)
TESBoundObject* Projectile::HandleAmmoRefLaunch(const ProjectileLaunchData& arData)
{
    TESBoundObject* pAmmoObject = 0;
    TESObjectREFR* pContainerRef = DAT_145aa4388->pAmmoContainer;
    if (pContainerRef && arData.pFromAmmo) {
        BSScrapArray<uint32_t> miscItemIndices(pContainerRef->GetInventoryItemCount());
        BGSInventoryList* pList = pContainerRef->pInventoryList;
        uint32_t eformType = (arData.pFromAmmo == DAT_1458e3258) ? 0x23 : 0x30;
        uint32_t uiitemIndex = 0;
        CollectMiscItems collect(eformType, miscItemIndices, uiitemIndex);
        if (pList) {
            BSAutoReadLock locker(&pList->rwLock);
            FUN_140fdbd10(&pList->data, &collect);
        } else {
            TESContainer* pContainer = FUN_1404011f0(pContainerRef);
            if (pContainer) {
                BGSInventoryItem& scratch = BGSInventoryItem::GetScratchItem();
                VisitContainerObject visit(scratch, collect);
                FUN_140fdbeb0(pContainer, &visit);
            }
        }
        if (miscItemIndices.size) {
            BSAutoWriteLock locker(&pContainerRef->pInventoryList->rwLock);
            const BGSInventoryItem* pItem = pContainerRef->GetInventoryItemAt(miscItemIndices[BSRandom::UnsignedInt(miscItemIndices.size)]);
            TESBoundObject* pObject = 0;
            if (pItem)
                pObject = pItem->pObject;
            pAmmoObject = pObject;
            if (pAmmoObject) {
                if (arData.pFromAmmo == DAT_1458e3258) {
                    pContainerRef->SetParentCell(arData.pParentCell);
                    NiPoint3 dropPos;
                    dropPos.x = arData.Origin.x;
                    dropPos.y = arData.Origin.y;
                    dropPos.z = arData.Origin.z;
                    RemoveItemData removeData(pAmmoObject, 1, 3);
                    removeData.pDropLoc = &dropPos;
                    spDroppedRefr = 0;
                    FUN_14000ac90(pContainerRef->RemoveItem(removeData), spDroppedRefr);
                    if (spDroppedRefr) {
                        spDroppedRefr->InitHavok();
                        pParticles = new BSMagicShaderParticles();
                        pParticles->bEnabled = false;
                    }
                    pContainerRef->SetParentCell(0);
                } else {
                    RemoveItemData removeData(pAmmoObject, 1);
                    pContainerRef->RemoveItem(removeData);
                }
            }
        }
    }
    return pAmmoObject;
}
}   // namespace f4m_140fd3680
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
