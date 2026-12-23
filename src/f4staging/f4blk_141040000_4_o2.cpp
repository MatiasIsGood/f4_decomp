// src/f4staging/f4blk_141040000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "NiRefObject.h"

// @f4 0x141044620
namespace f4m_141044620 {
// Largest value (virtual slot 6) among the items of list `index` (arrays of item pointers from +0x08, 0x18 bytes
// apiece) that FUN_141044620's owner accepts (FUN_14103ec10); 0 when none qualifies. Real names unknown.

class Item141044620
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual float GetValue();   // slot 6
};

struct List141044620 : BSTArrayHeapAllocator, BSTArrayBase
{
    Item141044620* operator[](uint32_t i) const { return ((Item141044620**)data)[i]; }
};

struct Owner141044620
{
    float GetLargestValue(int32_t index);
    bool FUN_14103ec10(Item141044620* item);

    void* vtable;                 // 00
    List141044620 lists[1];       // 08
};

float Owner141044620::GetLargestValue(int32_t index)
{
    float largest = 0.0f;
    for (uint32_t i = 0; i < lists[index].size; ++i) {
        Item141044620* item = lists[index][i];
        if (FUN_14103ec10(item)) {
            float value = item->GetValue();
            largest = value < largest ? largest : value;
        }
    }
    return largest;
}
}   // namespace f4m_141044620

// @f4 0x1410446b0
namespace f4m_1410446b0 {
struct Slot {
    uint64_t a;
    void** items;
    uint64_t b;
};

struct Manager {
    Slot slots[1];
};

uint8_t FUN_14103ec10(Manager* self, void* item);
float FUN_141044770(Manager* self, void* item);

float FUN_1410446b0(Manager* self, int index)
{
    float best = 0.0f;
    Slot* slot = &self->slots[index];
    for (uint32_t i = 0; i < *(uint32_t*)((uint8_t*)slot + 0x18); i++)
    {
        void* item = slot->items[i];
        if (FUN_14103ec10(self, item))
        {
            float v = FUN_141044770(self, item);
            if (!(best > v))
            {
                best = v;
            }
        }
    }
    return best;
}
}   // namespace f4m_1410446b0

// @f4 0x141044770
namespace f4m_141044770 {
// src: PC_PDB_2019 0x141044770

extern float DAT_143722b08;  // range cap before the optimal-range multiplier
extern float DAT_143722b20;  // extra clearance added to the actor extents

class CombatInventoryItem
{
public:
    virtual ~CombatInventoryItem();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual float GetMinRange() const;      // +0x30
    virtual float GetOptimalRange() const;  // +0x38
};

class CombatInventory
{
public:
    float CalculateModifiedOptimalRange(const CombatInventoryItem* apItem) const;

    char Padding[0x1bc];
    float fActorExtents;           // 0x1bc
    float fActorCollisionExtents;  // 0x1c0
    float fEffectiveDistanceMin;   // 0x1c4
    float fEffectiveDistanceMax;   // 0x1c8
    float fMaximumOffensiveRange;  // 0x1cc
    float fMaximumOptimalOffensiveRange;  // 0x1d0
    float fMinimumRange;           // 0x1d4
    float fOptimalRangeMult;       // 0x1d8
};

float CombatInventory::CalculateModifiedOptimalRange(const CombatInventoryItem* apItem) const
{
    float fOptimalRange = apItem->GetOptimalRange();
    float fCappedRange = fOptimalRange >= DAT_143722b08 ? DAT_143722b08 : fOptimalRange;
    float fModifiedRange = fOptimalRange * fOptimalRangeMult;
    if (!(fModifiedRange > fCappedRange))
        fModifiedRange = fCappedRange;
    float fClearance = (fActorCollisionExtents - fActorExtents) + DAT_143722b20;
    if (fModifiedRange > 0.0f && !(fModifiedRange >= fClearance))
    {
        float fMinRange = apItem->GetMinRange();
        return fClearance >= fMinRange ? fMinRange : fClearance;
    }
    return fModifiedRange;
}
}   // namespace f4m_141044770

// @f4 0x141044ae0
namespace f4m_141044ae0 {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    operator bool() const { return kHandle.uiBits != 0; }

    Handle kHandle;
};

// A reference-counted object that can be reached through a handle (the low 10 bits of the count are references).
// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: Gamebryo (NiPointer)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager;
class Actor;

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) throw();
};

// src: PC_PDB_2019 (TESObjectREFR: its BSHandleRefObject at 0x20)
class TESObjectREFR
{
public:
    void DecRefCount() { kHandleRefObject.DecRefCount(); }

    char cFormData[0x20];
    BSHandleRefObject kHandleRefObject;   // 0x20
};

// The data of the process that runs an actor (its flags at 0x1d8; names assumed).
class MiddleHighProcessData
{
public:
    char cData[0x1d8];
    unsigned int uiFlags;   // 0x1d8

    bool GetIgnoreKnockdown() const { return (uiFlags >> 7) & 1; }
};

// src: PC_PDB_2019 (Actor: its life state in bits 17-20 at 0x130, process data at 0x418)
class Actor : public TESObjectREFR
{
public:
    bool IsKnockedDown() const throw();
    bool IsInvisible() const throw();

    bool IsDead() const { return (uiActorFlags & 0x1e0000) == 0xe0000; }

    char cData30[0x130 - 0x30];
    unsigned int uiActorFlags;               // 0x130
    char cData134[0x418 - 0x134];
    MiddleHighProcessData* pProcessData;     // 0x418
};

extern const BSPointerHandle<Actor> DAT_1438cce04;   // the invalid actor handle

// A target given either directly or by its handle.
struct CombatTargetRef
{
    CombatTargetRef(Actor* apActor, BSPointerHandle<Actor> ahActor) : pActor(apActor), hActor(apActor ? DAT_1438cce04 : ahActor) {}

    Actor* pActor;                      // 0x00
    BSPointerHandle<Actor> hActor;      // 0x08
};

// The actor a target reference names, held while in use.
class CombatActorPtr
{
public:
    explicit CombatActorPtr(const CombatTargetRef& arTarget)
    {
        if (arTarget.hActor)
        {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(arTarget.hActor, spActor);
            pActor = spActor;
        }
        else
        {
            pActor = arTarget.pActor;
        }
    }
    operator Actor*() const { return pActor; }
    Actor* operator->() const { return pActor; }

    NiPointer<Actor> spActor;           // 0x00
    Actor* pActor;                      // 0x08
};

// src: PC_PDB_2019 (CombatController, 400 bytes: hAttacker 0x68, spCachedAttacker 0x178)
class CombatController
{
public:
    // The attacker: the cached one when there is one, else the attacker handle.
    CombatTargetRef GetAttackerRef() const { return CombatTargetRef(spCachedAttacker, hAttacker); }

    char cData00[0x68];
    BSPointerHandle<Actor> hAttacker;           // 0x68
    char cData6C[0x178 - 0x6c];
    NiPointer<Actor> spCachedAttacker;          // 0x178
};

// src: PC_PDB_2019 (CombatInventoryItem: its category in bits 4-7 at 0x24)
class CombatInventoryItem
{
public:
    enum CATEGORY
    {
        CATEGORY_0 = 0
    };

    char cData[0x24];
    unsigned int uiFlags0 : 4;     // 0x24
    unsigned int eCategory : 4;
};

// src: PC_PDB_2019 (CombatInventory, 504 bytes: pCombatController 0x00, DesiredEquipment 0x130, uiItemRestrictions 0x1e0)
class CombatInventory
{
public:
    CombatInventoryItem* GetItem(CombatInventoryItem::CATEGORY aeCategory, unsigned int auiIndex) const throw();

protected:
    void SetupItemRestrictions();

public:
    CombatController* pCombatController;      // 0x00
    char cData08[0x1e0 - 0x08];
    unsigned int uiItemRestrictions;          // 0x1e0
};

// Works out which kinds of items the attacker may not use now: none at all when dead, some when knocked down, others
// when invisible.
// src: PC_PDB_2019 0x141044ae0
void CombatInventory::SetupItemRestrictions()
{
    uiItemRestrictions = 0;
    CombatActorPtr spAttacker(pCombatController->GetAttackerRef());
    if (spAttacker->IsDead())
    {
        uiItemRestrictions = 0xffffffff;
    }
    else if (spAttacker->IsKnockedDown() && !spAttacker->pProcessData->GetIgnoreKnockdown())
    {
        uiItemRestrictions |= 0xa;
    }
    else if (spAttacker->IsInvisible())
    {
        CombatInventoryItem* pItem = GetItem(CombatInventoryItem::CATEGORY_0, 0);
        if (pItem && pItem->eCategory == 1)
            uiItemRestrictions |= 0x1d4;
    }
}
}   // namespace f4m_141044ae0

// @f4 0x141044fe0
namespace f4m_141044fe0 {
struct Item_141044fe0
{
    uint8_t unk00[0x24];
    int32_t flags; // 0x24, bits 4-7 select a slot
};

struct Object_141044fe0;
bool FUN_141045050(Object_141044fe0* object, Item_141044fe0* item);

struct Object_141044fe0
{
    bool FUN_141044fe0(Item_141044fe0* item);

    uint8_t  unk000[0x1e0];
    uint32_t blocked; // 0x1e0
};

bool Object_141044fe0::FUN_141044fe0(Item_141044fe0* item)
{
    return !((blocked & (1 << ((item->flags >> 4) & 0xf))) > 0) && FUN_141045050(this, item);
}
}   // namespace f4m_141044fe0
