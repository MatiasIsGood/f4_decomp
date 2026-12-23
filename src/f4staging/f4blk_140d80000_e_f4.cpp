// src/f4staging/f4blk_140d80000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSScrapArray.h"

// @f4 0x140d8e290
namespace f4m_140d8e290 {
class TESBoundObject;
class TESObjectWEAP;
class BGSEquipSlot;
class Actor;

enum COMBAT_WEAPON_TYPE {
};

enum WEAPON_TYPE {
};

// Instance data shared between object instances (reference count at +8).
class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();

    long refCount;
};

template <class T>
class BSTSmartPointer {
public:
    ~BSTSmartPointer()
    {
        T* current = pObject;
        if (current && _InterlockedDecrement(&current->refCount) == 0)
            delete current;
    }

    T* pObject;
};

class BGSObjectInstance {
public:
    TESBoundObject* pObject;
    BSTSmartPointer<TBO_InstanceData> spInstanceData;
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance {
};

class TESObjectREFR {
public:
    BGSObjectInstanceT<TESObjectWEAP> GetBestWeapon(COMBAT_WEAPON_TYPE eCombatType, WEAPON_TYPE eType, bool bAmmoCheck, float* pfDamage) const;
    bool WearingObject(TESBoundObject* apObject, uint32_t* apStackID) const;
    uint32_t GetInventoryItemStack(const BGSObjectInstance& arInstance) const;
};

class Actor : public TESObjectREFR {
public:
    void EquipBestWeapon();
};

class ActorEquipManager {
public:
    bool EquipObject(Actor* apActor, const BGSObjectInstance& arObject, uint32_t auiStackID, uint32_t auiNumber, const BGSEquipSlot* apSlot, bool abQueueEquip, bool abForceEquip, bool abPlaySounds, bool abApplyNow, bool abLocked);
};

extern ActorEquipManager* DAT_1459d75c8;

// src: PC_PDB_2019 0x140d8e290
void Actor::EquipBestWeapon()
{
    BGSObjectInstanceT<TESObjectWEAP> bestWeapon = GetBestWeapon(static_cast<COMBAT_WEAPON_TYPE>(7), static_cast<WEAPON_TYPE>(-1), false, 0);
    if (bestWeapon.pObject && !WearingObject(bestWeapon.pObject, 0)) {
        ActorEquipManager* manager = DAT_1459d75c8;
        manager->EquipObject(this, bestWeapon, GetInventoryItemStack(bestWeapon), 1, 0, false, false, true, false, false);
    }
}
}   // namespace f4m_140d8e290

// @f4 0x140d8e370
namespace f4m_140d8e370 {
// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        explicit iterator(T* apItem) : pItem(apItem) {}
        bool operator!=(const iterator& arRhs) const { return pItem != arRhs.pItem; }
        iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        T& operator*() const { return *pItem; }

        T* pItem;
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(data) + size); }
};

// src: PC_PDB_2019 (BSReadWriteLock, 8 bytes)
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

// Scoped read lock.  src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

class Actor;
class TESBoundObject;

// Unequips the item's equipped stacks from the actor.  src: PC_PDB_2019 (UnequipObjectFunctor)
class UnequipObjectFunctor
{
public:
    Actor* pActor;
};

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes)
class BGSInventoryItem
{
public:
    template <class F>
    void Unequip(F& arFunctor);

    TESBoundObject* pObject;
    void* pStackData;
};

// src: PC_PDB_2019 (BGSInventoryList: data at 0x58, rwLock at 0x78)
class BGSInventoryList
{
public:
    char cEventSource[0x58];
    BSTArray<BGSInventoryItem> data;
    char cData[0x8];
    BSReadWriteLock rwLock;
};

// src: PC_PDB_2019 (Actor: pInventoryList at 0xf8)
class Actor
{
public:
    void UnequipAll();

    void* pVTable;
    char cData[0xf0];
    BGSInventoryList* pInventoryList;
};

// Unequips everything the actor has equipped.
// src: PC_PDB_2019 0x140d8e370
void Actor::UnequipAll()
{
    BGSInventoryList* pList = pInventoryList;
    if (pList)
    {
        UnequipObjectFunctor unequipVisitor = { this };
        BSAutoReadLock kLock(pList->rwLock);
        for (BSTArray<BGSInventoryItem>::iterator it = pList->data.begin(), itEnd = pList->data.end(); it != itEnd; ++it)
            (*it).Unequip(unequipVisitor);
    }
}
}   // namespace f4m_140d8e370

// @f4 0x140d8e400
namespace f4m_140d8e400 {
class ScrapHeap;

class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : scrapHeap(0), data(0), capacity(0) {}
    void Deallocate();

protected:
    ScrapHeap* scrapHeap;
    void* data;
    uint32_t capacity;
};

void FUN_141b10d00(BSTArrayBase* array);
void FUN_141b10fc0(BSTArrayBase* array);

template <class T, class Allocator>
class BSTArray : private Allocator, private BSTArrayBase {
public:
    BSTArray() { FUN_141b10d00(this); }

    ~BSTArray() {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }

    uint32_t GetSize() const { return size; }
    const T& operator[](uint32_t index) const { return static_cast<const T*>(this->data)[index]; }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};

template <class First, class Second>
struct BSTTuple {
    First first;
    Second second;
};

class BGSInventoryList {
public:
    void ProcessShouldEquipItems(BSScrapArray<BSTTuple<uint32_t, uint32_t>>& items);
};

template <uint32_t IndexBits, uint32_t AgeBits>
class BSUntypedPointerHandle {
protected:
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : public Handle {
public:
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
};

class TESObjectREFR {
public:
    BSPointerHandle<TESObjectREFR> GetHandle();

protected:
    unsigned char leadingFields[0xf8];
    BGSInventoryList* inventoryList;
};

namespace InventoryInterface {
class Handle {
public:
    Handle(BSPointerHandle<TESObjectREFR> owner, uint32_t itemId) { ConstructHandle(owner, itemId); }
    ~Handle();

private:
    void ConstructHandle(BSPointerHandle<TESObjectREFR> owner, uint32_t itemId);
    uint32_t id;
};
}

class Actor;
class BGSEquipSlot;

class ActorEquipManager {
public:
    bool ToggleEquipItem(Actor* actor, const InventoryInterface::Handle& item, uint32_t stackId,
                         const BGSEquipSlot* slot, bool equip, bool silent);
};

extern ActorEquipManager* DAT_1459d75c8;

class Actor : public TESObjectREFR {
public:
    void ReEquipAll();
};

void Actor::ReEquipAll() {  // src: reasoned (re-equips inventory entries marked for equipment)
    if (inventoryList) {
        BSScrapArray<BSTTuple<uint32_t, uint32_t>> items;
        inventoryList->ProcessShouldEquipItems(items);
        for (uint32_t index = 0; index < items.GetSize(); ++index) {
            InventoryInterface::Handle item(GetHandle(), items[index].first);
            DAT_1459d75c8->ToggleEquipItem(this, item, items[index].second, 0, true, false);
        }
    }
}
}   // namespace f4m_140d8e400

// @f4 0x140d8e5c0
namespace f4m_140d8e5c0 {
void FUN_141b10d00(BSTArrayBase* apArray);
void FUN_141b10fc0(BSTArrayBase* apArray);
bool FUN_141b10d50(BSTArrayBase* apArray, const BSTArrayBase::IAllocatorFunctor& aFunctor, uint32_t auiCount, uint32_t auiItemSize);


template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(T* apItem) { pItem[0] = apItem; }
        T& operator*() const { return *pItem[0]; }
        iterator& operator++()
        {
            ++pItem[0];
            return *this;
        }
        bool operator!=(const iterator& aRhs) const { return pItem[0] != aRhs.pItem[0]; }

        T* pItem[1];
    };

    BSScrapArray(uint32_t auiCount)
    {
        heap = 0;
        data = 0;
        capacity = 0;
        FUN_141b10d00(this);
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        FUN_141b10d50(this, functor, auiCount, sizeof(T));
    }
    ~BSScrapArray()
    {
        if (data) {
            uint32_t n = size;
            T* pItem = (T*)data;
            for (uint32_t i = 0; i < n; ++i)
                pItem[i].~T();
            BSScrapArrayAllocator::Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }
    iterator begin()
    {
        T* pData = (T*)data;
        if (!size)
            pData = 0;
        return iterator(pData);
    }
    iterator end() { return iterator(!size ? 0 : (T*)data + size); }

};

class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    uint32_t uiWriterThread;
    volatile long iLock;
};

class BSAutoReadLock
{
public:
    BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

class TESForm;
class Actor;
class BGSEquipSlot;
class BGSInventoryItem;

class TBO_InstanceData
{
public:
    virtual void DeleteSelf(uint32_t auiFlags);
    void DeleteThis() { DeleteSelf(1); }

    volatile long uiRefCount;
};

template <class T>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        if (pObject)
            Release(pObject);
    }
    static void Release(T* apObject)
    {
        if (!_InterlockedDecrement(&apObject->uiRefCount))
            apObject->DeleteThis();
    }


    T* pObject;
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(const BGSObjectInstance& aRhs);

    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData> spInstanceData;
};

typedef BSScrapArray<BGSObjectInstance> UnequipArray;

struct CollectWornFunctor
{
    UnequipArray* pUnequipA;
};

struct InventoryItemFunctor
{
    CollectWornFunctor* pFunctor;
};

class BGSInventoryItemArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    void FUN_140dd2c20(InventoryItemFunctor& arFunctor);
};

class BGSInventoryList
{
public:
    template <class F>
    void ForEachItem(F& arFunctor)
    {
        InventoryItemFunctor functor = { &arFunctor };
        BSAutoReadLock lock(&rwLock);
        data.FUN_140dd2c20(functor);
    }

    char pad00[0x58];
    BGSInventoryItemArray data;
    char pad70[8];
    BSReadWriteLock rwLock;
};

struct CheckEquippedFunctor
{
    bool* pbUnequipItem;
};

class AIProcess
{
public:
    void FUN_140dd8200(CheckEquippedFunctor& arFunctor);
    void ClearEquippedItems(Actor* apActor);
};

class ActorEquipManager
{
public:
    bool UnequipObject(Actor* apActor, const BGSObjectInstance& arObject, uint32_t auiNumber, const BGSEquipSlot* apSlot, uint32_t auiStackID,
                       bool abQueueEquip, bool abForceEquip, bool abPlaySounds, bool abApplyNow, const BGSEquipSlot* apSlotBeingReplaced);
};

extern ActorEquipManager* DAT_1459d75c8;

class TESObjectREFR
{
public:
    virtual void RemoveAllObjectsWorn();

    template <class F>
    void ForEachInventoryItem(F& arFunctor)
    {
        BGSInventoryList* pList = pInventoryList;
        if (pList)
            pList->ForEachItem(arFunctor);
    }

    char pad08[0xf8 - 8];
    BGSInventoryList* pInventoryList;
};

class Actor : public TESObjectREFR
{
public:
    virtual void RemoveAllObjectsWorn();
    void HandleItemEquip(bool abUnequip);

    char pad100[0x300 - 0x100];
    AIProcess* pCurrentProcess;
};

// src: PC_PDB_2019 0x140d8e5c0
void Actor::RemoveAllObjectsWorn()
{
    if (pInventoryList) {
        UnequipArray unequipA(32);
        CollectWornFunctor collect = { &unequipA };
        ForEachInventoryItem(collect);
        for (BGSObjectInstance instance : unequipA)
            DAT_1459d75c8->UnequipObject(this, instance, 1, 0, (uint32_t)-1, false, false, true, false, 0);
    }
    TESObjectREFR::RemoveAllObjectsWorn();
    AIProcess* pProcess = pCurrentProcess;
    if (pProcess) {
        bool bunequipItem = false;
        CheckEquippedFunctor check = { &bunequipItem };
        pProcess->FUN_140dd8200(check);
        pProcess->ClearEquippedItems(this);
        if (bunequipItem)
            HandleItemEquip(true);
    }
}
}   // namespace f4m_140d8e5c0

// @f4 0x140d8e7d0
namespace f4m_140d8e7d0 {
class Actor;
class BGSEquipSlot;
class LOADED_REF_DATA;
class NiAVObject;
class TESAmmo;
class TESObjectREFR;

enum ENUM_FORM_ID { kArmor = 0x1d, kLight = 0x22, kWeapon = 0x2b, kAmmo = 0x2c };
enum RESET_3D_FLAGS { kModel = 1 };

class TESForm {
public:
    ENUM_FORM_ID GetFormType() const { return static_cast<ENUM_FORM_ID>(formType); }

private:
    char beforeFormType[0x1a];
    uint8_t formType;
    char formPadding[5];
};

class TESBoundObject : public TESForm {};
class TESObjectWEAP : public TESBoundObject {};

class BSIntrusiveRefCounted {
protected:
    long DecRefCount() const { return _InterlockedDecrement(&refCount); }

private:
    mutable volatile long refCount;
};

class TBO_InstanceData : public BSIntrusiveRefCounted {
public:
    virtual ~TBO_InstanceData();

private:
    friend class BGSObjectInstance;
};

class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm* object, TBO_InstanceData* instanceData);
    ~BGSObjectInstance()
    {
        TBO_InstanceData* data = instanceData;
        if (data && data->DecRefCount() == 0)
            delete data;
    }

    TESForm* GetObject() const { return object; }
    TBO_InstanceData* GetInstanceData() const { return instanceData; }

private:
    TESForm* object;
    TBO_InstanceData* instanceData;
};

template <class T> class BGSObjectInstanceT : public BGSObjectInstance {
public:
    BGSObjectInstanceT(T* object, TBO_InstanceData* data) : BGSObjectInstance(object, data) {}
};

class BGSEquipIndex {
public:
    explicit BGSEquipIndex(uint32_t index) : index(index) {}

private:
    uint32_t index;
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public Handle {
public:
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
};

class AIProcess {
public:
    void SetCurrentAmmo(BGSEquipIndex, TESAmmo*);
    void Set3DUpdateFlag(RESET_3D_FLAGS);
};

class TaskQueueInterface {
public:
    void QueueRemoveWeapon(Actor*, TESObjectWEAP*, BGSEquipIndex);
};

extern "C" TaskQueueInterface* DAT_145ac64f0;

namespace SendUIMessage {
void SendInventoryUpdateMessage(const BSPointerHandle<TESObjectREFR>&, const TESBoundObject*);
}

class TESObjectREFR {
public:
    BGSEquipIndex GetEquipIndex(const BGSEquipSlot*) const;
    void RemoveAmmo(BGSEquipIndex);
    BSPointerHandle<TESObjectREFR> GetHandle();
    virtual NiAVObject* Get3D() const;
    virtual void PostRemoveWornObject(const BGSObjectInstance&, const BGSEquipSlot*);

protected:
    char beforeLoadedData[0xf0 - sizeof(void*)];
    LOADED_REF_DATA* pLoadedData;
};

class Actor : public TESObjectREFR {
public:
    virtual void PostRemoveWornObject(const BGSObjectInstance&, const BGSEquipSlot*);
    void InitLightingPropertyPtr(NiAVObject*);

protected:
    void RemoveTorch(BGSEquipIndex);

private:
    void RemoveWeapon(const BGSObjectInstanceT<TESObjectWEAP>& weapon, BGSEquipIndex index, bool replacing)
    {
        const VTable* vtable = *reinterpret_cast<const VTable* const*>(this);
        vtable->removeWeapon(this, weapon, index, replacing);
    }

    struct VTable {
        void* beforeRemoveWeapon[0x530 / sizeof(void*)];
        void (*removeWeapon)(Actor*, const BGSObjectInstanceT<TESObjectWEAP>&, BGSEquipIndex, bool);
    };

    char beforeCurrentProcess[0x300 - sizeof(TESObjectREFR)];
    AIProcess* pCurrentProcess;
};

// src: PC_PDB_2019 0x140d8e7d0
void Actor::PostRemoveWornObject(const BGSObjectInstance& worn, const BGSEquipSlot* slot)
{
    if (pCurrentProcess) {
        const BGSEquipIndex index = GetEquipIndex(slot);
        TESForm* object = worn.GetObject();
        switch (object->GetFormType()) {
        case kArmor:
            if (pCurrentProcess)
                pCurrentProcess->Set3DUpdateFlag(kModel);
            break;
        case kLight:
            RemoveTorch(index);
            break;
        case kWeapon:
            if (pLoadedData)
                DAT_145ac64f0->QueueRemoveWeapon(this, static_cast<TESObjectWEAP*>(object), index);
            else {
                BGSObjectInstanceT<TESObjectWEAP> weapon(static_cast<TESObjectWEAP*>(object), worn.GetInstanceData());
                RemoveWeapon(weapon, index, false);
            }
            break;
        case kAmmo:
            RemoveAmmo(index);
            if (pCurrentProcess)
                pCurrentProcess->SetCurrentAmmo(index, 0);
            break;
        }
    }
    NiAVObject* object3D = TESObjectREFR::Get3D();
    InitLightingPropertyPtr(object3D);
    const TESBoundObject* object = static_cast<TESBoundObject*>(worn.GetObject());
    SendUIMessage::SendInventoryUpdateMessage(GetHandle(), object);
    return TESObjectREFR::PostRemoveWornObject(worn, slot);
}
}   // namespace f4m_140d8e7d0
