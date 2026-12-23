#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "OBJ_REFR.h"
#include "NiPoint3.h"
#include <new>

class BGSKeyword;
class TBO_InstanceData;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayAllocatorFunctor<Allocator> Functor;

    explicit BSTArray(uint32_t auiReserve) { InitialReserve(Functor(this), auiReserve, sizeof(T)); }
    ~BSTArray()
    {
        if (this->QBuffer())
        {
            this->Deallocate();
            size = 0;
        }
    }

    // The game's Add for a temporary (its kept copies do not test the new index).
    uint32_t Add(T&& arItem)
    {
        uint32_t uiIndex = AddUninitialized();
        ::new (&static_cast<T*>(this->data)[uiIndex]) T(static_cast<T&&>(arItem));
        return uiIndex;
    }

private:
    uint32_t AddUninitialized()
    {
        Functor functor(this);
        return BSTArrayBase::AddUninitialized(functor, this->capacity, sizeof(T));
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    explicit BSScrapArray(uint32_t auiReserve) : BSTArray<T, BSScrapArrayAllocator>(auiReserve) {}
};

// src: PC_PDB_2019 (NiPointer<T>)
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

    T* m_pObject;
};

// Only what this function uses: the handle reference count at 0x20 and the placement data at 0xc0.
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    bool IsFurniture() const;
    // src: reasoned name (the reference's base object)
    TESBoundObject* GetObjectReference() const { return data.pObjectReference; }

    unsigned char unk030[0x90];
    OBJ_REFR data;   // 0xc0
};

class TES
{
public:
    bool FindClosestReferenceWithKeywordsWithinRadius(const BSScrapArray<BGSKeyword*>& arKeywords, const NiPoint3& arCenter,
                                                      float afRadius, NiPointer<TESObjectREFR>& arClosest) const;
};

extern TES* DAT_145aa4288;             // the TES singleton
extern float DAT_1436da720;            // the search radius (a setting's value)
extern TESObjectREFR* DAT_145aa4388;   // the player

// Slot 1 is the keyword test.  src: PC_PDB_2019 (class name), reasoned member name
class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
};

class TESBoundObject : public TESForm
{
public:
    unsigned char unk020[0xb8];
};

// src: PC_PDB_2019 (WorkbenchData)
struct WorkbenchData
{
    signed char eType;   // the bench type this function switches on
};

// src: reasoned names (bench types, from what each case asks of the player)
enum
{
    WORKBENCH_TYPE_WEAPONS = 2,
    WORKBENCH_TYPE_ARMOR = 7,
    WORKBENCH_TYPE_POWER_ARMOR = 8
};

// Only the members this function reaches are placed.
class TESFurniture : public TESBoundObject, public IKeywordFormBase
{
public:
    bool IsWorkbench(const TESObjectREFR* apRef) const;

    unsigned char unk0e0[0x98];
    WorkbenchData WBData;   // 0x178
};

BGSKeyword* FUN_1401e29d0();   // the power armor keyword (the symbols call it PowerArmor::GetPipboyLightOverrideKeyword)

namespace
{
bool PlayerHasWeapons(TESObjectREFR* apFurniture);
bool ReferenceHasArmor(TESObjectREFR* apRef, bool abFlag, TESObjectREFR* apFurniture);
}

namespace UIUtils
{
bool HasRequiredInventoryForCraftingMenu(TESObjectREFR* apFurniture);
}

// Whether the player has what the bench's menu needs: weapons, armor, or a power armor frame at or near the bench.
// src: PC_PDB_2019 0x1412c0c10
bool UIUtils::HasRequiredInventoryForCraftingMenu(TESObjectREFR* apFurniture)
{
    bool bResult = false;
    if (apFurniture && apFurniture->IsFurniture() &&
        static_cast<TESFurniture*>(apFurniture->data.pObjectReference)->IsWorkbench(apFurniture))
    {
        switch (static_cast<TESFurniture*>(apFurniture->data.pObjectReference)->WBData.eType)
        {
        case 1:
        case 3:
        case 4:
        case 5:
        case 9:
            bResult = true;
            break;
        case WORKBENCH_TYPE_POWER_ARMOR:
        {
            TESFurniture* pFurniture =
                apFurniture->IsFurniture() ? static_cast<TESFurniture*>(apFurniture->GetObjectReference()) : 0;
            if (pFurniture && pFurniture->HasKeyword(FUN_1401e29d0(), 0))
            {
                bResult = true;
            }
            else
            {
                NiPointer<TESObjectREFR> spclosestPowerArmor;
                BSScrapArray<BGSKeyword*> keywordsA(1);
                keywordsA.Add(FUN_1401e29d0());
                bResult = DAT_145aa4288->FindClosestReferenceWithKeywordsWithinRadius(keywordsA, apFurniture->data.Location,
                                                                                    DAT_1436da720, spclosestPowerArmor);
            }
            break;
        }
        case WORKBENCH_TYPE_ARMOR:
            bResult = ReferenceHasArmor(DAT_145aa4388, false, apFurniture);
            break;
        case WORKBENCH_TYPE_WEAPONS:
            bResult = PlayerHasWeapons(apFurniture);
            break;
        }
    }
    return bResult;
}
