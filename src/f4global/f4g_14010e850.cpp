#define BSSIMPLELIST_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
// src: PC_PDB_2019 0x14010e850 (function name, parameter name, class layouts)
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSimpleList.h"
#include "MemoryManager.h"
#include "Setting.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "ActorValue.h"
#include "BSTEventSource.h"
#include "BSTSingletonSDM.h"
#include <new>

// Q14: nodes of the engine's lists come from the shared memory manager.
void* operator new(unsigned __int64 uiSize)
{
    return MemoryManager::Instance().Allocate(uiSize, 0, false);
}

typedef BSTArray<TESForm*, BSTArrayHeapAllocator> FormArray;

// BSTArray<TESForm *,BSTArrayHeapAllocator>::Add: the template's inline body, which this unit sees
inline unsigned int FUN_1400b09c0(FormArray* apArray, TESForm* const& aValue)
{
    const unsigned int uiIndex = apArray->AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(apArray), apArray->QAllocSize(), sizeof(TESForm*));
    if (uiIndex != 0xFFFFFFFF)
        new (static_cast<TESForm**>(apArray->QBuffer()) + uiIndex) TESForm*(aValue);
    return uiIndex;
}
// BSTArray<TESForm *,BSTArrayHeapAllocator>::Insert: the template's inline body, which this unit sees
inline bool FUN_1401296a0(FormArray* apArray, unsigned int aiIndex, TESForm* const& aValue)
{
    const bool bInserted = apArray->InsertUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(apArray), apArray->QBuffer(), apArray->QAllocSize(), aiIndex, sizeof(TESForm*));
    if (bInserted)
        new (static_cast<TESForm**>(apArray->QBuffer()) + aiIndex) TESForm*(aValue);
    return bInserted;
}

template <class T>
class NiTMallocInterface
{
};

template <class T, class TInterface>
class NiTArray
{
public:
    virtual ~NiTArray();
    void SetSize(unsigned int auiMaxSize);

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

template <class T>
class NiTPrimitiveArray : public NiTArray<T, NiTMallocInterface<T> >
{
};

class TESWorldSpace;
class TESRegion : public TESForm
{
};
class BGSHotloadCompletedEvent;

class TESObjectCELL : public TESForm
{
public:
    void AddReference(TESObjectREFR* apRef, bool abDoNotRegister);

    unsigned short CellFlags() const { return *reinterpret_cast<const unsigned short*>(reinterpret_cast<const char*>(this) + 0x40); } // Q4
};

class TES
{
public:
    TESWorldSpace* GetWorldSpace() const;

    TESObjectCELL* InteriorCell() const { return *reinterpret_cast<TESObjectCELL* const*>(reinterpret_cast<const char*>(this) + 0x58); } // Q4
};

extern TES* DAT_145aa4288; // tes

class BGSAddonNode : public TESForm
{
};

class EffectSetting : public TESForm
{
};

class EffectSettingCollection
{
public:
    static void AddEffect(EffectSetting* apEffect);
};

class ActorValueInfo : public TESForm
{
public:
    int AVType() const { return *reinterpret_cast<const int*>(reinterpret_cast<const char*>(this) + 0x170); } // Q4
};

bool FUN_1403f4ee0(TESObjectREFR* apRef, bool abFlag); // TESObjectREFR::MustRefPersist
void FUN_1403f4e00(TESObjectREFR* apRef, bool abFlag); // TESObjectREFR::SetRefPersists
bool FUN_1403f4c60(TESObjectREFR* apRef); // TESObjectREFR::MustBeVisibleDistant
void FUN_1403f4cc0(TESObjectREFR* apRef, bool abFlag); // TESObjectREFR::SetVisibleDistant

class TESRegionList
{
public:
    virtual ~TESRegionList();

    BSSimpleList<TESRegion*> listRegions;
};

class TESObjectList;

// Files the allocations made while it lives under one memory context of the thread, then puts the old one back.
class MemoryContextScope
{
public:
    explicit MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }

private:
    uint32_t uiPrevious;
};

class TESDataHandler : public BSTEventSource<BGSHotloadCompletedEvent>, public BSTSingletonSDM<TESDataHandler, BSTSingletonSDMOpStaticBuffer>
{
public:
    bool AddFormToDataHandler(TESForm* pNew);
    void AddAddonNode(BGSAddonNode* apNode);
    TESObjectCELL* GetCellFromWorldCoord(float afX, float afY, TESWorldSpace* apWorld, bool abCreate);

    TESObjectList* pObjectList;
    FormArray pFormArrayA[159];
    TESRegionList* pRegionList;
    NiTPrimitiveArray<TESObjectCELL*> arrayInteriorCells;
};

// src: PC_PDB_2019 0x14010e850
bool TESDataHandler::AddFormToDataHandler(TESForm* pNew)
{
    MemoryContextScope formContext(0x62);
    if (!pNew)
        return false;

    switch (pNew->cFormType)
    {
    case 63:
    {
        MemoryContextScope cellContext(0x67);
        TESObjectCELL* pCell = static_cast<TESObjectCELL*>(pNew);
        if (pCell->CellFlags() & 1)
        {
            NiTPrimitiveArray<TESObjectCELL*>& cells = arrayInteriorCells;
            const unsigned int uiIndex = cells.m_usSize;
            if (uiIndex >= cells.m_usMaxSize)
                cells.SetSize(cells.m_usGrowBy + uiIndex);
            if (uiIndex >= cells.m_usSize)
            {
                cells.m_usSize = static_cast<unsigned short>(uiIndex + 1);
                ++cells.m_usESize;
            }
            else if (!cells.m_pBase[uiIndex])
            {
                ++cells.m_usESize;
            }
            cells.m_pBase[uiIndex] = pCell;
        }
        break;
    }
    case 61:
        pRegionList->listRegions.AddHead(static_cast<TESRegion*>(pNew), 0, 0);
        FUN_1400b09c0(&pFormArrayA[61], pNew);
        break;
    case 74:
    {
        MemoryContextScope cellContext(0x67);
        FUN_1401296a0(&pFormArrayA[74], 0, pNew);
        break;
    }
    case 82:
        FUN_1400b09c0(&pFormArrayA[82], pNew);
        break;
    case 64:
    case 66:
    case 67:
    case 68:
    case 69:
    case 70:
    case 71:
    case 72:
    case 73:
    {
        TESObjectREFR* pRef = dynamic_cast<TESObjectREFR*>(pNew);
        if (!pRef)
            break;
        TESObjectCELL* pCell = pRef->pParentCell;
        if (!pCell)
        {
            pCell = DAT_145aa4288->InteriorCell();
            if (!pCell)
                pCell = GetCellFromWorldCoord(pRef->data.Location.x, pRef->data.Location.y, DAT_145aa4288->GetWorldSpace(), true);
        }
        else if (!(pCell->CellFlags() & 1))
        {
            pCell = GetCellFromWorldCoord(pRef->data.Location.x, pRef->data.Location.y, DAT_145aa4288->GetWorldSpace(), true);
        }
        if (!pCell)
            break;
        pCell->AddReference(pRef, false);
        if (FUN_1403f4ee0(pRef, true))
            FUN_1403f4e00(pRef, true);
        if (FUN_1403f4c60(pRef))
            FUN_1403f4cc0(pRef, true);
        break;
    }
    case 21:
    {
        FUN_1400b09c0(&pFormArrayA[21], pNew);
        EffectSetting* pEffect = dynamic_cast<EffectSetting*>(pNew);
        if (pEffect)
            EffectSettingCollection::AddEffect(pEffect);
        break;
    }
    case 98:
        if (static_cast<ActorValueInfo*>(pNew)->AVType() == 5)
            ActorValue::AddConditionActorValue(static_cast<ActorValueInfo*>(pNew));
        FUN_1400b09c0(&pFormArrayA[98], pNew);
        break;
    case 97:
        AddAddonNode(static_cast<BGSAddonNode*>(pNew));
    default:
        FUN_1400b09c0(&pFormArrayA[pNew->cFormType], pNew);
        break;
    }
    return true;
}
