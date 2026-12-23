// src/f4staging/f4blk_141040000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "Actor.h"
#include "BSTArray_inst.h"

// @f4 0x141044c00
namespace f4m_141044c00 {
class ActorValueInfo;
class BGSObjectInstance {
public:
    TESForm* pObject;
    void* spInstanceData;
};
struct ArrayIteratorBase { ~ArrayIteratorBase() {} };
template<class T> struct ArrayIterator : ArrayIteratorBase {
    T* current;
    explicit ArrayIterator(T* value = 0) : current(value) {}
    T& operator*() const { return *current; }
    ArrayIterator& operator++() { ++current; return *this; }
    bool operator!=(const ArrayIterator& rhs) const { return current != rhs.current; }
};
template<class T, class Allocator = BSTArrayHeapAllocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* entries() const { return static_cast<T*>(this->data); }
    ArrayIterator<T> begin() const { T* first = 0; if (size) first = entries(); return ArrayIterator<T>(first); }
    ArrayIterator<T> end() const { return ArrayIterator<T>(!size ? 0 : entries() + size); }
};
class BSReadWriteLock {
    unsigned uiWriterThread;
    volatile unsigned uiLock;
public:
    void LockForRead();
    void UnlockRead();
};
class BaseExtraList {
    void* pHead;
    void** ppTail;
    unsigned char* pFlags;
public:
    bool HasExtra(unsigned char) const;
};
template<class Mutex> struct BSAutoLockReadLockPolicy {
    static void Lock(Mutex& mutex) { mutex.LockForRead(); }
    static void Unlock(Mutex& mutex) { mutex.UnlockRead(); }
};
class ExtraDataList {
    void* referenceState;
    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
public:
    bool HasExtra(unsigned char type) {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> guard(ExtraRWLock);
        return ExtraData.HasExtra(type);
    }
};
class TESRace {
public:
    char formAndComponents[0x180];
    struct RaceData { char movementSettings[0x58]; unsigned uiFlags2; } Data;
};
class BSHandleRefObject : public NiRefObject {
public:
    void Release() {
        long count = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (!(count & 0x3ff)) DeleteThis();
    }
};
class Actor : public TESForm, public BSHandleRefObject {
public:
    char referenceData[0xd0];
    ExtraDataList* spExtraList;
    char actorData[0x310];
    TESRace* pRace;
    bool IsCrippled(const ActorValueInfo*) const;
};
namespace ActorUtils { bool IsConditionDismembered(Actor&, const ActorValueInfo&); }

template<unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle { public: unsigned value; };
template<class T, class Handle> class BSPointerHandle : public Handle {
public:
    explicit BSPointerHandle(unsigned bits = 0) { this->value = bits; }
    BSPointerHandle(const BSPointerHandle& other) { this->value = other.value; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
extern const ActorHandle DAT_1438cce04;
template<class T> class NiPointer {
public:
    T* ptr;
    void Set(T* value) {
        T* old = ptr;
        if (old != value) {
            if (value) value->IncRefCount();
            ptr = value;
            if (old) old->Release();
        }
    }
    NiPointer() : ptr(0) {}
    ~NiPointer() { if (ptr) ptr->Release(); }
};
struct HandleEntry { unsigned bits; BSHandleRefObject* object; };
extern HandleEntry DAT_1438cd030[];
class HandleManager;
template<class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21,5> >& handle,
                                NiPointer<T>& out) {
        if (handle.value) {
            const unsigned index = handle.value & 0x1fffff;
            const HandleEntry& entry = DAT_1438cd030[index];
            out.Set(static_cast<T*>(entry.object));
            if (!(entry.bits & 0x4000000) || (entry.bits & 0x3e00000) != (handle.value & 0x3e00000)
                || (out.ptr->m_uiRefCount >> 11) != index)
                out.Set(0);
        } else
            out.Set(0);
        return out.ptr != 0;
    }
};
struct ActorSource {
    Actor* direct;
    ActorHandle handle;
    ActorSource(Actor* cached, ActorHandle id) : direct(cached), handle(cached ? DAT_1438cce04 : id) {}
};
struct ActorRef {
    NiPointer<Actor> held;
    Actor* actor;
    explicit ActorRef(const ActorSource& source) {
        if (source.handle.value) {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(source.handle, held);
            actor = held.ptr;
        } else {
            actor = source.direct;
        }
    }
};
class CombatController {
public:
    char controllerData[0x68];
    ActorHandle hAttacker, hTarget;
    char combatState[0x108];
    Actor* spCachedAttacker;
};
class BGSEquipSlot : public TESForm {
public:
    BSTArray<BGSEquipSlot*> ParentSlotA;
    unsigned uiFlags;
    ActorValueInfo* pConditionActorValue;
};
struct EquipSlotData { BGSEquipSlot* pEquipSlot; BSFixedString EquipSlotNode; };
class CombatInventoryItem {
public:
    char referenceState[0x10];
    BGSObjectInstance Item;
    float fScore;
    unsigned Flags;
    struct CombatInventoryItemSlot {
        const BGSEquipSlot* pEquipSlot;
        struct Slots { unsigned short usUsedSlots, usRequiredSlots; } Slot;
    } Slot;
};
struct lambda_559f23a03c6176983d45b17483ca12e3 {
    CombatInventoryItem*& item;
    const BGSObjectInstance* equipment;
};
class CombatInventory {
public:
    CombatController* pCombatController;
    BSTArray<CombatInventoryItem*> InventoryArray[7];
    BSTArray<BGSObjectInstance> PrimaryItemArray;
    BSTArray<TESForm*> SecondaryItemArray;
    const BSTArray<EquipSlotData>* pEquipSlotArray;
    char ItemDataMap[0x30];
    BSTArray<BGSObjectInstance> DefaultEquipmentArray;
    char equipmentState[0xb4];
    unsigned short usAvailableEquipSlots, usDefaultEquipmentSlots;
    int ForEachItem(const lambda_559f23a03c6176983d45b17483ca12e3&) const;
protected:
    void CalculateAvailableEquipSlots();
};
// src: PC_PDB_2019 0x141044c00
void CombatInventory::CalculateAvailableEquipSlots() {
    usAvailableEquipSlots = 0xffff;
    ActorRef spattacker(ActorSource(pCombatController->spCachedAttacker, pCombatController->hAttacker));
    Actor* actor = spattacker.actor;
    bool checkCrippled = !(actor->pRace->Data.uiFlags2 & (1u << 19));
    bool hasDismemberment = actor->spExtraList->HasExtra(0x5c);
    if (checkCrippled || hasDismemberment) {
        for (unsigned i = 0; i < pEquipSlotArray->size; ++i) {
            ActorValueInfo* condition = pEquipSlotArray->entries()[i].pEquipSlot->pConditionActorValue;
            if (condition && (checkCrippled ? actor->IsCrippled(condition) : ActorUtils::IsConditionDismembered(*actor, *condition)))
                usAvailableEquipSlots &= ~(static_cast<unsigned short>(1) << i);
        }
    }
    usDefaultEquipmentSlots = 0;
    auto it = DefaultEquipmentArray.begin();
    auto last = DefaultEquipmentArray.end();
    if (it != last) {
        CombatInventoryItem* item;
        lambda_559f23a03c6176983d45b17483ca12e3 findItem = {item, 0};
        do {
            item = 0;
            findItem.equipment = &*it;
            ForEachItem(findItem);
            usDefaultEquipmentSlots |= item ? item->Slot.Slot.usUsedSlots : 0;
            ++it;
        } while (it != last);
    }
}
}   // namespace f4m_141044c00

// @f4 0x141044e10
namespace f4m_141044e10 {
class CombatInventoryItem;
class TESBoundObject;
class TBO_InstanceData;

class BGSObjectInstance {
public:
    TESBoundObject* pObject;
    TBO_InstanceData* spInstanceData;
    bool operator==(const BGSObjectInstance& rhs) const {
        return pObject == rhs.pObject && spInstanceData == rhs.spInstanceData;
    }
};

struct ArrayIteratorBase { ~ArrayIteratorBase() {} };
template<class T> struct ArrayIterator : ArrayIteratorBase {
    T* current;
    explicit ArrayIterator(T* value = 0) : current(value) {}
    T& operator*() const { return *current; }
    ArrayIterator& operator++() { ++current; return *this; }
    bool operator!=(const ArrayIterator& rhs) const { return current != rhs.current; }
};

typedef BSTArray<BGSObjectInstance, BSTArrayHeapAllocator> ObjectInstanceArray;

static inline BGSObjectInstance* Entries(const ObjectInstanceArray& a) {
    return static_cast<BGSObjectInstance*>(const_cast<void*>(a.data));
}
__forceinline ArrayIterator<BGSObjectInstance> Begin(const ObjectInstanceArray& a) {
    BGSObjectInstance* first = 0;
    if (a.size) first = Entries(a);
    return ArrayIterator<BGSObjectInstance>(first);
}
__forceinline ArrayIterator<BGSObjectInstance> End(const ObjectInstanceArray& a) {
    return ArrayIterator<BGSObjectInstance>(!a.size ? 0 : Entries(a) + a.size);
}
static inline int Find(const ObjectInstanceArray& a, const BGSObjectInstance& value) {
    int index = -1;
    for (unsigned i = 0; i < a.size && index == -1; ++i)
        if (value == Entries(a)[i]) index = i;
    return index;
}

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21,5> > ActorHandle;
extern const ActorHandle DAT_1438cce04;

template<class T> class NiPointer {
public:
    T* ptr;
    NiPointer() : ptr(0) {}
};

class HandleManager;
template<class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21,5> >& arHandle, NiPointer<T>& arOut);
};

struct ActorSource {
    Actor* direct;
    ActorHandle handle;
    ActorSource(Actor* apCached, ActorHandle ahHandle) {
        handle = apCached ? DAT_1438cce04 : ahHandle;
        direct = apCached;
    }
};

// the TESObjectREFR virtual slots up to the one called here (the kit header does not emit them)
class TESObjectREFRVirtuals : public TESForm {
public:
    virtual void v74(); virtual void v75(); virtual void v76(); virtual void v77(); virtual void v78(); virtual void v79();
    virtual void v80(); virtual void v81(); virtual void v82(); virtual void v83(); virtual void v84();
    virtual void v85(); virtual void v86(); virtual void v87(); virtual void v88(); virtual void v89();
    virtual void v90(); virtual void v91(); virtual void v92(); virtual void v93(); virtual void v94();
    virtual void v95(); virtual void v96(); virtual void v97(); virtual void v98(); virtual void v99();
    virtual void v100(); virtual void v101(); virtual void v102(); virtual void v103(); virtual void v104();
    virtual void v105(); virtual void v106(); virtual void v107(); virtual void v108(); virtual void v109();
    virtual void v110(); virtual void v111(); virtual void v112(); virtual void v113();
    virtual void SetEquipStateLocked(TESBoundObject* apObject, bool abLock);
};

class CombatController {
public:
    char controllerData[0x68];
    ActorHandle hAttacker, hTarget;
    char combatState[0x108];
    Actor* spCachedAttacker;
};

// The attacker looked up from the controller: the cached pointer, else the handle resolved. The reference taken by
// the lookup is released at once and only the raw pointer is kept.
struct ActorRef {
    NiPointer<Actor> held;
    Actor* actor;
    __forceinline explicit ActorRef(const CombatController& arController) {
        ActorSource source(arController.spCachedAttacker, arController.hAttacker);
        if (source.handle.iBits) {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(source.handle, held);
            actor = held.ptr;
            if (held.ptr) held.ptr->DecRefCount();
        } else {
            actor = source.direct;
        }
    }
};

class CombatEquipment {
public:
    char equipmentData[0x30];
    bool AddItem(CombatInventoryItem* apItem);
};

struct lambda_559f23a03c6176983d45b17483ca12e3 {
    CombatInventoryItem*& item;
    const BGSObjectInstance* equipment;
};

class CombatInventory {
public:
    CombatController* pCombatController;
    char InventoryArray[0xa8];
    ObjectInstanceArray PrimaryItemArray;
    char SecondaryItemArray[0x18];
    const void* pEquipSlotArray;
    char ItemDataMap[0x30];
    ObjectInstanceArray DefaultEquipmentArray;
    CombatEquipment DesiredEquipment;
    CombatEquipment CurrentEquipment;
    int ForEachItem(const lambda_559f23a03c6176983d45b17483ca12e3&) const;
protected:
    void SetupDefaultEquipment();
};

// src: PC_PDB_2019 0x141044e10
void CombatInventory::SetupDefaultEquipment() {
    auto it = Begin(DefaultEquipmentArray);
    auto last = End(DefaultEquipmentArray);
    if (it != last) {
        CombatInventoryItem* item;
        lambda_559f23a03c6176983d45b17483ca12e3 findItem = {item, 0};
        do {
            item = 0;
            findItem.equipment = &*it;
            ForEachItem(findItem);
            if (CombatInventoryItem* found = item) {
                DesiredEquipment.AddItem(found);
                CurrentEquipment.AddItem(found);
            } else if (Find(PrimaryItemArray, *it) != -1) {
                ActorRef attacker(*pCombatController);
                reinterpret_cast<TESObjectREFRVirtuals*>(attacker.actor)
                    ->SetEquipStateLocked((*it).pObject, false);
            }
            ++it;
        } while (it != last);
    }
}
}   // namespace f4m_141044e10
