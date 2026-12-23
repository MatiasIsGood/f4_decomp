// src/f4staging/f4blk_140dc0000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140dc7390
namespace f4m_140dc7390 {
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
};

class TESBoundObject;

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
    // Finds whether an object in the list is a quest object.
    struct IsQuestObjectFunctor
    {
        IsQuestObjectFunctor(const TESBoundObject* apObject) : pObject(apObject), uiCount(0), bQuestObject(false) {}
        BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem);

        const TESBoundObject* pObject;
        unsigned int uiCount;
        bool bQuestObject;
    };

    char cEventSource[0x58];
    BSTArray<BGSInventoryItem> data;
    unsigned int uiPad70;
    float fCachedWeight;
    BSReadWriteLock rwLock;
};

class TESContainer;

// src: PC_PDB_2019 (TESObjectREFR::pInventoryList at 0xf8)
class Actor
{
public:
    char cTESObjectREFR[0xf8];
    BGSInventoryList* pInventoryList;
};

TESContainer* FUN_1404011f0(Actor* apRef);   // TESObjectREFR::HasContainer

// The container lambda: visits the base container's objects through the scratch item.
struct ContainerObjectVisitor
{
    BGSInventoryItem& rScratchItem;
    BGSInventoryList::IsQuestObjectFunctor& rFunctor;
};

void FUN_140dd6380(TESContainer* apContainer, const ContainerObjectVisitor& arFunctor);   // TESContainer::ForEachContainerObject<lambda>

// src: PC_PDB_2019 (TESObjectWEAP: the weapon data flags at 0x2a8, the instance data flags at 0x110)
class TESObjectWEAP
{
public:
    class InstanceData
    {
    public:
        char cTBO_InstanceData[0x110];
        union
        {
            unsigned int uiFlags;
            struct
            {
                unsigned int uiLowFlags : 17;
                unsigned int bBoundWeapon : 1;
            };
        };
    };

    char cTESBoundObject[0x2a8];
    union
    {
        unsigned int uiFlags;
        struct
        {
            unsigned int uiLowFlags : 17;
            unsigned int bBoundWeapon : 1;
        };
    };
};

template <class T>
struct BGSObjectInstanceT
{
    T* pObject;
    typename T::InstanceData* pInstanceData;
};

// The lambda in Actor.cpp that checks an equipped weapon against the actor's quest items: what it captures, in order.
class lambda_f6f6bef4e601fc8f5ec9f5bc6ca152f9
{
public:
    BSContainer::ForEachResult operator()(const BGSObjectInstanceT<TESObjectWEAP>& arEquippedWeapon) const;

    Actor& rActor;
    bool& rbDropped;
};

// src: PC_PDB_2019 0x140dc7390
BSContainer::ForEachResult lambda_f6f6bef4e601fc8f5ec9f5bc6ca152f9::operator()(const BGSObjectInstanceT<TESObjectWEAP>& arEquippedWeapon) const
{
    const bool bBound = arEquippedWeapon.pInstanceData ? arEquippedWeapon.pInstanceData->bBoundWeapon : arEquippedWeapon.pObject->bBoundWeapon;
    if (!bBound)
    {
        BGSInventoryList::IsQuestObjectFunctor func(reinterpret_cast<const TESBoundObject*>(arEquippedWeapon.pObject));
        BGSInventoryList* pList = rActor.pInventoryList;
        if (pList)
        {
            BSAutoReadLock kLock(pList->rwLock);
            for (BSTArray<BGSInventoryItem>::const_iterator it = pList->data.begin(), itEnd = pList->data.end(); it != itEnd; ++it)
            {
                if (func(*it) != BSContainer::Continue)
                    break;
            }
        }
        else
        {
            TESContainer* pContainer = FUN_1404011f0(&rActor);
            if (pContainer)
            {
                ContainerObjectVisitor kVisitor = { BGSInventoryItem::GetScratchItem(), func };
                FUN_140dd6380(pContainer, kVisitor);
            }
        }
        if (!func.bQuestObject)
            rbDropped = true;
    }
    return rbDropped ? BSContainer::Stop : BSContainer::Continue;
}
}   // namespace f4m_140dc7390
