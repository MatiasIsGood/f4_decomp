// src/f4staging/f4blk_140dc0000_0_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "TESForm.h"

// @f4 0x140dc0310
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140dc0310 {
#define BSTARRAY_SPECIAL_MEMBERS

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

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

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }
        const T* operator->() const { return pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    ~BSTArray()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }

    // Visits the elements until the functor stops.
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = functor(*it);
            if (eResult != BSContainer::Continue)
                break;
        }
        return eResult;
    }
};

class TESBoundObject;
class TESObjectCELL;
class ExtraDataList;
class NiPoint3;

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes)
class BGSInventoryItem
{
public:
    struct Stack;

    static BGSInventoryItem& GetScratchItem();

    TESBoundObject* pObject;
    Stack* pStackData;
};

// src: PC_PDB_2019 (BGSInventoryList: its items at 0x58, its lock at 0x78)
class BGSInventoryList
{
public:
    char cEventSource[0x58];
    BSTArray<BGSInventoryItem> data;
    unsigned int uiPad70;
    float fCachedWeight;
    BSReadWriteLock rwLock;
};

// src: PC_PDB_2019 (BGSOutfit, a TESForm)
class BGSOutfit : public TESForm
{
};

class TESContainer;

// src: PC_PDB_2019 (TESObjectREFR: pParentCell at 0xb8, pInventoryList at 0xf8)
class TESObjectREFR : public TESForm
{
public:
    // Collects the items of an outfit found in the inventory, then handles them.  src: PC_PDB_2019
    class HandleOutfitItemsFunctor
    {
    public:
        union SecondData
        {
            unsigned int uiStackIndex;
            void* pData;
        };

        typedef void (*SetSecondDataFunc)(ExtraDataList& arExtraList, unsigned int auiStackIndex, SecondData& arSecondData);

        HandleOutfitItemsFunctor(unsigned int auiOutfitID, TESObjectREFR* apRef, SetSecondDataFunc apSetSecondData)
            : uiCount(0), uiOutfitID(auiOutfitID), pCurrentItem(0), pRef(apRef), pSetSecondData(apSetSecondData)
        {
        }

        virtual void unresolved_vfunc_0();   // slot 0 (+0x0): not named by the facts
        virtual BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem);   // slot 1 (+0x8)

        static void SetSecondDataAsStackIndex(ExtraDataList& arExtraList, unsigned int auiStackIndex, SecondData& arSecondData);
        void HandleCollectedItems();

        BSTArray<void*> kCollectedItems;
        unsigned int uiCount;
        unsigned int uiOutfitID;
        void* pCurrentItem;
        TESObjectREFR* pRef;
        SetSecondDataFunc pSetSecondData;
    };

    char cOBJ_REFR[0xb8 - sizeof(TESForm)];
    TESObjectCELL* pParentCell;
    char cOBJ_REFR2[0xf8 - 0xc0];
    BGSInventoryList* pInventoryList;
};

TESContainer* FUN_1404011f0(const TESObjectREFR* apRef);   // TESObjectREFR::HasContainer

// src: PC_PDB_2019 (Actor)
class Actor : public TESObjectREFR
{
public:
    virtual void AddWornOutfitImpl(BGSOutfit* apOutfit, bool abQueueItem);
};

// Equips the outfit items it finds in the actor's inventory.  src: PC_PDB_2019 (EquipActorOutfitItemsFunctor)
class EquipActorOutfitItemsFunctor : public TESObjectREFR::HandleOutfitItemsFunctor
{
public:
    EquipActorOutfitItemsFunctor(unsigned int auiOutfitID, Actor* apActor, bool abQueueItem)
        : HandleOutfitItemsFunctor(auiOutfitID, apActor, &HandleOutfitItemsFunctor::SetSecondDataAsStackIndex), bQueueItem(abQueueItem)
    {
    }

    virtual BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem);

    bool bQueueItem;
};

// The container lambda: visits the base container's objects through the scratch item.
struct ContainerObjectVisitor
{
    BGSInventoryItem& rScratchItem;
    EquipActorOutfitItemsFunctor& rFunctor;
};

void FUN_140dd6830(TESContainer* apContainer, const ContainerObjectVisitor& arFunctor);   // TESContainer::ForEachContainerObject<lambda>

enum IO_TASK_PRIORITY
{
};

// src: PC_PDB_2019 (TES)
class TES
{
public:
    bool IsCellLoaded(TESObjectCELL* apCell, bool abIgnoreBuffered);
    IO_TASK_PRIORITY GetCellPriority(const TESObjectCELL* apCell, NiPoint3* apPosition);
};

extern TES* DAT_145aa4288;   // the TES singleton

// src: PC_PDB_2019 (TESObjectCELL::CheckRefWants3D)
class TESObjectCELL
{
public:
    static bool CheckRefWants3D(const TESObjectCELL* apCell, const TESObjectREFR* apRef);
};

// src: PC_PDB_2019 (ModelLoader)
class ModelLoader
{
public:
    void QueueReference(TESObjectREFR* apRef, IO_TASK_PRIORITY aePriority, bool abFromLoadGame);
};

extern ModelLoader* DAT_1458cee90;   // ModelLoader::pinstanceS

bool FUN_1400e4680(ModelLoader* apLoader, TESObjectREFR* apRef);   // ModelLoader::IsReferenceQueued
void FUN_1400e41f0(ModelLoader* apLoader, TESObjectREFR* apRef);   // ModelLoader::CancelReference

// Equips the items of a worn outfit the actor carries, and requeues its 3D when asked.
// src: PC_PDB_2019 0x140dc0310
void Actor::AddWornOutfitImpl(BGSOutfit* apOutfit, bool abQueueItem)
{
    if (apOutfit)
    {
        EquipActorOutfitItemsFunctor visit(apOutfit->iFormID, this, abQueueItem);
        BGSInventoryList* pList = pInventoryList;
        if (pList)
        {
            BSAutoReadLock kLock(pList->rwLock);
            pList->data.ForEach(visit);
        }
        else
        {
            TESContainer* pContainer = FUN_1404011f0(this);
            if (pContainer)
            {
                ContainerObjectVisitor kVisitor = { BGSInventoryItem::GetScratchItem(), visit };
                FUN_140dd6830(pContainer, kVisitor);
            }
        }
        visit.HandleCollectedItems();

        TESObjectCELL* pCell;
        if (abQueueItem && (pCell = pParentCell) != 0 && DAT_145aa4288->IsCellLoaded(pCell, false) && TESObjectCELL::CheckRefWants3D(pCell, this))
        {
            if (FUN_1400e4680(DAT_1458cee90, this))
                FUN_1400e41f0(DAT_1458cee90, this);
            ModelLoader* pLoader = DAT_1458cee90;
            pLoader->QueueReference(this, DAT_145aa4288->GetCellPriority(pCell, 0), false);
        }
    }
}
}   // namespace f4m_140dc0310
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
