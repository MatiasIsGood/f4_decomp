// src/f4staging/f4blk_140ba0000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140bae510
namespace f4m_140bae510 {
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
    char cEventSource[0x58];
    BSTArray<BGSInventoryItem> data;
    unsigned int uiPad70;
    float fCachedWeight;
    BSReadWriteLock rwLock;
};

class TESContainer;
class TESForm;

// src: PC_PDB_2019 (TESObjectREFR::pInventoryList at 0xf8)
class TESObjectREFR
{
public:
    char cTESForm[0xf8];
    BGSInventoryList* pInventoryList;
};

// src: PC_PDB_2019 (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    T* pObject;
};

TESContainer* FUN_1404011f0(TESObjectREFR* apRef);   // TESObjectREFR::HasContainer

class BGSMod;

// The inner lambda in RobotModMenu.cpp that checks one inventory item: what it captures, in order.
class lambda_1b9e47868052b9c79feb97a6bc126f1e
{
public:
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const { return FUN_140bae820(arItem); }
    BSContainer::ForEachResult FUN_140bae820(const BGSInventoryItem& arItem) const;   // operator(), out of line

    const BGSMod* const& rpMod;
    const TESForm*& rpForm;
    bool& rbFound;
    unsigned int& ruiCount;
    unsigned int& ruiIndex;
};

// The container lambda: visits the base container's objects through the scratch item.
struct ContainerObjectVisitor
{
    BGSInventoryItem& rScratchItem;
    lambda_1b9e47868052b9c79feb97a6bc126f1e& rFunctor;
};

void FUN_140bb2ed0(TESContainer* apContainer, const ContainerObjectVisitor& arFunctor);   // TESContainer::ForEachContainerObject<lambda>

// The lambda in RobotModMenu.cpp that searches one container reference: what it captures, in order.
class lambda_5eb303462f2007a2af374d606f1108ad
{
public:
    BSContainer::ForEachResult operator()(const NiPointer<TESObjectREFR>& arspContainerRef) const;

    const BGSMod* pMod;
    const TESForm*& rpForm;
    bool& rbFound;
    unsigned int& ruiCount;
    unsigned int& ruiIndex;
};

// src: PC_PDB_2019 0x140bae510
BSContainer::ForEachResult lambda_5eb303462f2007a2af374d606f1108ad::operator()(const NiPointer<TESObjectREFR>& arspContainerRef) const
{
    if (arspContainerRef)
    {
        TESObjectREFR* pRef = arspContainerRef;
        lambda_1b9e47868052b9c79feb97a6bc126f1e func = { pMod, rpForm, rbFound, ruiCount, ruiIndex };
        BGSInventoryList* pList = pRef->pInventoryList;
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
            TESContainer* pContainer = FUN_1404011f0(pRef);
            if (pContainer)
            {
                ContainerObjectVisitor kVisitor = { BGSInventoryItem::GetScratchItem(), func };
                FUN_140bb2ed0(pContainer, kVisitor);
            }
        }
    }
    return rbFound ? BSContainer::Stop : BSContainer::Continue;
}
}   // namespace f4m_140bae510
