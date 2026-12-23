// src/f4staging/f4blk_140420000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1404283a0
namespace f4m_1404283a0 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

class TESBoundObject;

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

// src: PC_PDB_2019 (BaseExtraList, 24 bytes)
class BaseExtraList
{
public:
    bool HasExtra(unsigned char aucType) const;

    void* pHead;
    void* pTail;
    unsigned char* pFlags;
};

// src: PC_PDB_2019 (ExtraOutfitItem: the outfit's form id at 0x18)
class ExtraOutfitItem
{
public:
    char cBSExtraData[0x18];
    unsigned int iOutfitID;
};

// src: PC_PDB_2019 (ExtraDataList, 40 bytes)
class ExtraDataList
{
public:
    // Whether the list holds extra data of the type.
    bool HasType(unsigned char aucType) const
    {
        BSAutoReadLock kLock(ExtraRWLock);
        return ExtraData.HasExtra(aucType);
    }

    ExtraOutfitItem* FUN_14008b230() const;   // ExtraDataList::GetOutfitItem

    unsigned int uiRefCount;
    unsigned int uiPad04;
    BaseExtraList ExtraData;
    mutable BSReadWriteLock ExtraRWLock;
};

// src: PC_PDB_2019 (BGSOutfit: form id at 0x14)
class BGSOutfit
{
public:
    char cData[0x14];
    unsigned int iFormID;
};

// Whether the list's outfit item names the outfit.
inline bool IsItemOfOutfit(const ExtraDataList& arList, const BGSOutfit& arOutfit)
{
    const unsigned int iOutfitID = arOutfit.iFormID;
    return arList.FUN_14008b230()->iOutfitID == iOutfitID;
}

// Looks for the extra data list of an item that belongs to the outfit.  src: PC_PDB_2019 (FindOutfitFunctor, 24 bytes)
struct FindOutfitFunctor
{
    BSContainer::ForEachResult operator()(const ExtraDataList& arList);

    const BGSOutfit& rOutfit;
    TESBoundObject* pTargetObj;
    bool bFound;
};

// Stops at the first list whose outfit item names the outfit.
// src: PC_PDB_2019 0x1404283a0
BSContainer::ForEachResult FindOutfitFunctor::operator()(const ExtraDataList& arList)
{
    bFound = arList.HasType(0x8e) && IsItemOfOutfit(arList, rOutfit);
    return bFound ? BSContainer::Stop : BSContainer::Continue;
}
}   // namespace f4m_1404283a0

// @f4 0x140428930
namespace f4m_140428930 {
// src: PC_PDB_2019 0x140428930
// BSContainer::ForEachResult InventoryScoringFunctor::operator()(const BGSInventoryItem& arItem)
// (Shared/TESForms/World/TESObjectREFR.cpp): gathers the item's instance data from its stacks, then scores each
// instance for the user; the visit result decides whether the inventory walk goes on.

namespace BSContainer {
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

// BSTArrayBase constructor / destructor (not declared by the shared header yet).
void FUN_141b10d00(BSTArrayBase* base);
void FUN_141b10fc0(BSTArrayBase* base);

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    BSTSmallArrayHeapAllocator()
    {
        uiCapacity = 0;
        bLocal = 1;
    }

    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArray() { FUN_141b10d00(this); }
    ~BSTArray()
    {
        if (this->GetBuffer()) {
            unsigned int count = this->size;
            T* items = (T*)this->GetBuffer();
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            this->Deallocate();
            this->size = 0;
        }
        FUN_141b10fc0(this);
    }
};

class TBO_InstanceData;
class TESForm;
class TESBoundObject;
class InventoryScoringFunctor;

typedef BSTArray<TBO_InstanceData*, BSTSmallArrayHeapAllocator<512> > InstanceDataArray140428930;

// The lambda that collects each stack's instance data.
struct CollectLambda140428930
{
    InstanceDataArray140428930* pInstances;
};

// The lambda that scores each collected instance.
struct ScoreLambda140428930
{
    InventoryScoringFunctor* pFunctor;
    const class BGSInventoryItem* pItem;
};

// BSTArray<TBO_InstanceData*, BSTSmallArrayHeapAllocator<512> >::ForEach<lambda>
BSContainer::ForEachResult FUN_14041c2b0(InstanceDataArray140428930* apArray, ScoreLambda140428930& arFunctor);

// src: PC_PDB_2019 (BGSInventoryItem)
class BGSInventoryItem
{
public:
    void FUN_140421390(CollectLambda140428930& arFunctor) const;   // ForEachStack<lambda>

    TESBoundObject* pObject;   // 00
    void* spStackData;         // 08
};

// src: PC_PDB_2019 (InventoryScoringFunctor)
class InventoryScoringFunctor
{
public:
    virtual BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem);

    const TESForm* pUser;                 // 08
    void* BestCandidate[2];               // 10 BGSObjectInstance
    unsigned int uiBestCandidateCount;    // 20
    float fBestScore;                     // 24
};

BSContainer::ForEachResult InventoryScoringFunctor::operator()(const BGSInventoryItem& arItem)
{
    InstanceDataArray140428930 instances;
    CollectLambda140428930 collect = { &instances };
    arItem.FUN_140421390(collect);
    ScoreLambda140428930 score = { this, &arItem };
    return FUN_14041c2b0(&instances, score);
}
}   // namespace f4m_140428930
