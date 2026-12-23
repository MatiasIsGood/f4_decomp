// src/f4staging/f4blk_140c30000_c_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>

// @f4 0x140c3ca20
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140c3ca20 {
// PipboyPlayerInfoData::FillWeaponData (0x140c3ca20): rebuilds the Pip-Boy's weapon damage array from the damage
// types of the player's equipped weapons (the unarmed weapon's damage when nothing is equipped).
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
}

inline bool operator==(const BSFixedString& arLhs, const BSFixedString& arRhs) { return arLhs.pData == arRhs.pData; }

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey.pData, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableKernel
{
public:
    static void NoOpFunctor(const typename Traits::key_type& arKey, const typename Traits::value_type& arValue);
};

template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

    // Destroy every entry and keep the storage.
    __forceinline void Clear()
    {
        if (pEntries)
        {
            entry_type* pEntry = pEntries;
            unsigned int uiCount = uiCapacity;
            while (uiCount)
            {
                --uiCount;
                if (pEntry->pNext)
                {
                    BSTScatterTableKernel<Traits>::NoOpFunctor(pEntry->kKey, pEntry->kValue);
                    pEntry->pNext = 0;
                    pEntry->kKey.~key_type();
                }
                ++pEntry;
            }
        }
        else
        {
            uiCapacity = 0;
        }
        uiFree = uiCapacity;
        uiGood = uiCapacity;
    }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};

template <class Key, template <class> class HashPolicy>
class BSTSet
{
public:
    char cTableData[0x30];
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++() { ++pItem; return *this; }
        const T& operator*() const { return *pItem; }
        const T* operator->() const { return pItem; }
        const T* pItem;
    };

    BSScrapArray() {}
    ~BSScrapArray()
    {
        if (data)
        {
            BSScrapArrayAllocator::Deallocate();
            size = 0;
        }
    }

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    template <class A, class B>
    void emplace_back(A aFirst, B aSecond)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kFunctor(this);
        const unsigned int uiIndex = AddUninitialized(kFunctor, capacity, sizeof(T));
        if (uiIndex != (unsigned int)-1)
        {
            T* pItem = static_cast<T*>(data) + uiIndex;
            if (pItem)
            {
                pItem->first = aFirst;
                pItem->second = aSecond;
            }
        }
    }
};

class TESForm
{
public:
    char cPad00[0x1a];
    unsigned char cFormType;    // 1a
};

class TESObjectWEAP;
class TESAmmo;

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();
    long lRefCount;     // 08
};

template <class T>
class BGSObjectInstanceT
{
public:
    ~BGSObjectInstanceT()
    {
        TBO_InstanceData* p = pInstanceData;
        if (p && !_InterlockedDecrement(&p->lRefCount))
            delete p;
    }

    T* pObject;
    TBO_InstanceData* pInstanceData;
};

class CombatFormulas
{
public:
    static float GetWeaponDisplayDamage(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, const TESAmmo* apAmmo, float afScale);
};

class BGSInventoryItem
{
public:
    class Stack;

    unsigned int GetEquippedStackID() const;
    const Stack* GetStackAt(unsigned int auiIndex) const;

    TESForm* pObject;       // 00
    Stack* pStackData;      // 08
};

bool HasIndexedStackActivity(const void* apItem, unsigned int auiIndex);

class PipboyInventoryData
{
public:
    enum ITEM_ICON_ID
    {
        ITEM_ICON_ID_NONE = 0
    };
    static ITEM_ICON_ID GetItemIconID(TESForm* apObject, const BGSInventoryItem::Stack* apStack);
};

namespace PipboyInventoryUtils
{
    void FillDamageTypeInfo(const BGSInventoryItem& arItem, const BGSInventoryItem::Stack* apStack, BSScrapArray<BSTTuple<unsigned int, float> >& arInfo);
}

class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

// The visitor ForEach wraps the caller's functor in.
template <class F>
struct InventoryItemVisitor
{
    explicit InventoryItemVisitor(F& arFunctor) : rFunctor(arFunctor) {}
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const
    {
        rFunctor(arItem);
        return BSContainer::kContinue;
    }
    F& rFunctor;
};

struct CollectDamageInfo;

template <class T>
class BSTInventoryArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    // ForEach, instantiated for FillWeaponData's functor
    BSContainer::ForEachResult FUN_140c3dfe0(InventoryItemVisitor<CollectDamageInfo>& arFunctor) const;
};

class BGSInventoryList
{
public:
    template <class F>
    void ForEachItem(F& arFunctor) const
    {
        InventoryItemVisitor<F> kVisit(arFunctor);
        BSAutoReadLock kLock(const_cast<BSReadWriteLock*>(&kRWLock));
        Items.FUN_140c3dfe0(kVisit);
    }

    char cPad00[0x58];
    BSTInventoryArray<BGSInventoryItem> Items;  // 58
    char cPad70[0x78 - 0x70];
    BSReadWriteLock kRWLock;                    // 78
};

class Actor
{
public:
    BGSObjectInstanceT<TESObjectWEAP> GetUnarmedWeapon() const;

    char cPad00[0xf8];
    BGSInventoryList* pInventoryList;   // f8
};

class PlayerCharacter : public Actor
{
};
extern PlayerCharacter* DAT_145aa4388;

extern const float DAT_142c48d60;

class PipboyValue
{
public:
    static void* operator new(unsigned __int64 auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMem);

    PipboyValue(PipboyValue* apParent);
    virtual ~PipboyValue();
    virtual void ClearDirtyToGame();

    unsigned int uiID;
    bool bDirtyToGame;
    PipboyValue* pParent;
};

template <class T>
class PipboyPrimitiveValue : public PipboyValue
{
public:
    PipboyPrimitiveValue(T aValue, PipboyValue* apParent) : PipboyValue(apParent), Value(aValue) {}
    virtual ~PipboyPrimitiveValue();
    virtual void ClearDirtyToGame();

    T Value;    // 18
};

class PipboyPlayerInfoData;

class PipboyArray : public PipboyValue
{
    friend class PipboyPlayerInfoData;

public:
    void Clear();

private:
    void AddElement(PipboyValue* apElement);
};

class PipboyObject : public PipboyValue
{
    friend class PipboyPlayerInfoData;

public:
    PipboyObject(PipboyValue* apParent);

    template <class T>
    T* GetMember(const BSFixedString& arName)
    {
        PipboyValue* pValue = 0;
        MemberMap.GetValue(arName, pValue);
        return static_cast<T*>(pValue);
    }

    BSTHashMap<BSFixedString, PipboyValue*, BSTDefaultScatterTable> MemberMap;
    char cPad48[0x98 - 0x48];   // the added-member set and the rest

private:
    void AddMember(const BSFixedString& arName, PipboyValue* apValue);
};

class PipboyDataGroup
{
public:
    virtual ~PipboyDataGroup();
    void FUN_140c05110();     // LockDataGroup
    void FUN_140c05130();     // UnlockDataGroup
};

extern BSFixedString DAT_145a69a08;     // the weapon damage array
extern BSFixedString DAT_145a69a20;     // the damage type
extern BSFixedString DAT_145a69a28;     // the damage value

class PipboyPlayerInfoData : public PipboyDataGroup
{
public:
    void FillWeaponData();

    char cPad008[0x100 - 0x08];
    PipboyObject* pPlayerInfoObject;    // 100
};

// Collects the damage types of each equipped weapon.
struct CollectDamageInfo
{
    explicit CollectDamageInfo(BSScrapArray<BSTTuple<unsigned int, float> >& arInfo) : rInfo(arInfo) {}
    void operator()(const BGSInventoryItem& arItem) const
    {
        if (HasIndexedStackActivity(&arItem, 0))
        {
            const BGSInventoryItem::Stack* pStack = arItem.GetStackAt(arItem.GetEquippedStackID());
            const PipboyInventoryData::ITEM_ICON_ID eIcon = PipboyInventoryData::GetItemIconID(arItem.pObject, pStack);
            if ((unsigned int)(eIcon - 0x1e) > 0xa && arItem.pObject->cFormType == 0x2b)
                PipboyInventoryUtils::FillDamageTypeInfo(arItem, pStack, rInfo);
        }
    }
    BSScrapArray<BSTTuple<unsigned int, float> >& rInfo;
};

// src: PC_PDB_2019 0x140c3ca20
void PipboyPlayerInfoData::FillWeaponData()
{
    BSScrapArray<BSTTuple<unsigned int, float> > kDamageInfo;
    CollectDamageInfo kCollect(kDamageInfo);
    BGSInventoryList* pInventory = DAT_145aa4388->pInventoryList;
    if (pInventory)
        pInventory->ForEachItem(kCollect);
    if (kDamageInfo.size == 0)
    {
        kDamageInfo.emplace_back(1u, CombatFormulas::GetWeaponDisplayDamage(DAT_145aa4388->GetUnarmedWeapon(), 0, DAT_142c48d60));
    }

    FUN_140c05110();
    PipboyArray* pArray = pPlayerInfoObject->GetMember<PipboyArray>(DAT_145a69a08);
    pArray->Clear();
    for (BSScrapArray<BSTTuple<unsigned int, float> >::const_iterator it = kDamageInfo.begin(), itEnd = kDamageInfo.end(); it != itEnd; ++it)
    {
        const unsigned int uiType = it->first;
        const float fValue = it->second;
        PipboyObject* pEntry = new PipboyObject(pArray);
        pArray->AddElement(pEntry);
        pEntry->AddMember(DAT_145a69a20, new PipboyPrimitiveValue<unsigned int>(uiType, pEntry));
        pEntry->AddMember(DAT_145a69a28, new PipboyPrimitiveValue<float>(fValue, pEntry));
    }
    FUN_140c05130();
}
}   // namespace f4m_140c3ca20
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140c3cda0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140c3cda0 {
// PipboyPlayerInfoData::FillArmorData (0x140c3cda0): rebuilds the Pip-Boy armor resistance arrays: the player's total
// value of each damage resistance, and the resistances each body slot's equipped armor gives.
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
}

inline bool operator==(const BSFixedString& arLhs, const BSFixedString& arRhs) { return arLhs.pData == arRhs.pData; }

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey.pData, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableKernel
{
public:
    static void NoOpFunctor(const typename Traits::key_type& arKey, const typename Traits::value_type& arValue);
};

template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

    // Destroy every entry and keep the storage.
    __forceinline void Clear()
    {
        if (pEntries)
        {
            entry_type* pEntry = pEntries;
            unsigned int uiCount = uiCapacity;
            while (uiCount)
            {
                --uiCount;
                if (pEntry->pNext)
                {
                    BSTScatterTableKernel<Traits>::NoOpFunctor(pEntry->kKey, pEntry->kValue);
                    pEntry->pNext = 0;
                    pEntry->kKey.~key_type();
                }
                ++pEntry;
            }
        }
        else
        {
            uiCapacity = 0;
        }
        uiFree = uiCapacity;
        uiGood = uiCapacity;
    }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};

template <class Key, template <class> class HashPolicy>
class BSTSet
{
public:
    char cTableData[0x30];
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++() { ++pItem; return *this; }
        const T& operator*() const { return *pItem; }
        const T* operator->() const { return pItem; }
        const T* pItem;
    };

    BSScrapArray() {}
    ~BSScrapArray()
    {
        if (data)
        {
            BSScrapArrayAllocator::Deallocate();
            size = 0;
        }
    }

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    template <class A, class B>
    void emplace_back(A aFirst, B aSecond)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kFunctor(this);
        const unsigned int uiIndex = AddUninitialized(kFunctor, capacity, sizeof(T));
        if (uiIndex != (unsigned int)-1)
        {
            T* pItem = static_cast<T*>(data) + uiIndex;
            if (pItem)
            {
                pItem->first = aFirst;
                pItem->second = aSecond;
            }
        }
    }
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++() { ++pItem; return *this; }
        const T& operator*() const { return *pItem; }
        const T* operator->() const { return pItem; }
        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }
};

class TESForm
{
public:
    char cPad00[0x1a];
    unsigned char cFormType;    // 1a
};

class BGSInventoryItem
{
public:
    class Stack;

    TESForm* pObject;       // 00
    Stack* pStackData;      // 08
};

bool HasIndexedStackActivity(const void* apItem, unsigned int auiIndex);

class ActorValueInfo
{
public:
    char cPad000[0x16c];
    unsigned int uiFlags;       // 16c
    unsigned int eType;         // 170
};

// The actor values that are damage resistances.
struct IsDamageResistance
{
    IsDamageResistance() {}
    bool operator()(const ActorValueInfo* apInfo) const { return apInfo->eType == 4; }
};

// The actor values the interface hides.
struct IsHiddenValue
{
    IsHiddenValue() {}
    bool operator()(const ActorValueInfo* apInfo) const { return ((apInfo->uiFlags >> 1) & 1) != 0; }
};

class TESDataHandler
{
public:
    char cPad000[0x998];
    BSTArray<ActorValueInfo*> ActorValues;   // 998
};
extern TESDataHandler* DAT_1458cf080;

class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

class BGSInventoryList
{
public:
    // Visits the items with an active stack until the functor stops.
    template <class F>
    __forceinline void ForEachActiveItem(F& arFunctor) const
    {
        BSAutoReadLock kLock(const_cast<BSReadWriteLock*>(&kRWLock));
        for (BSTArray<BGSInventoryItem>::const_iterator it = Items.begin(), itEnd = Items.end(); it != itEnd; ++it)
        {
            if (HasIndexedStackActivity(&*it, 0))
            {
                if (arFunctor(*it) != BSContainer::kContinue)
                    break;
            }
        }
    }

    char cPad00[0x58];
    BSTArray<BGSInventoryItem> Items;   // 58
    char cPad70[0x78 - 0x70];
    BSReadWriteLock kRWLock;            // 78
};

class Actor
{
public:
    char cPad00[0xf8];
    BGSInventoryList* pInventoryList;   // f8
};

class PlayerCharacter : public Actor
{
};
extern PlayerCharacter* DAT_145aa4388;

class PipboyValue
{
public:
    static void* operator new(unsigned __int64 auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMem);

    PipboyValue(PipboyValue* apParent);
    virtual ~PipboyValue();
    virtual void ClearDirtyToGame();

    unsigned int uiID;
    bool bDirtyToGame;
    PipboyValue* pParent;
};

template <class T>
class PipboyPrimitiveValue : public PipboyValue
{
public:
    PipboyPrimitiveValue(T aValue, PipboyValue* apParent) : PipboyValue(apParent), Value(aValue) {}
    virtual ~PipboyPrimitiveValue();
    virtual void ClearDirtyToGame();

    T Value;    // 18
};

class PipboyPlayerInfoData;

class PipboyArray : public PipboyValue
{
    friend class PipboyPlayerInfoData;

public:
    PipboyArray(PipboyValue* apParent);
    void Clear();

    char cPad18[0x80 - 0x18];

private:
    void AddElement(PipboyValue* apElement);
};

class PipboyObject : public PipboyValue
{
    friend class PipboyPlayerInfoData;

public:
    PipboyObject(PipboyValue* apParent);

    template <class T>
    T* GetMember(const BSFixedString& arName)
    {
        PipboyValue* pValue = 0;
        MemberMap.GetValue(arName, pValue);
        return static_cast<T*>(pValue);
    }

    BSTHashMap<BSFixedString, PipboyValue*, BSTDefaultScatterTable> MemberMap;
    char cPad48[0x98 - 0x48];   // the added-member set and the rest

private:
    void AddMember(const BSFixedString& arName, PipboyValue* apValue);
};

class PipboyDataGroup
{
public:
    virtual ~PipboyDataGroup();
    void FUN_140c05110();     // LockDataGroup
    void FUN_140c05130();     // UnlockDataGroup
};

extern BSFixedString DAT_145a69a10;     // the total resistances array
extern BSFixedString DAT_145a69a18;     // the per-slot resistances array
extern BSFixedString DAT_145a69a20;     // the damage type
extern BSFixedString DAT_145a69a28;     // the damage value

typedef BSScrapArray<BSTTuple<unsigned int, float> > ResistInfoArray;

// The guard of FillArmorData's two function-local filters (the statics have no state, so only the guard bits remain).
extern unsigned int DAT_145a69a60;

class PipboyPlayerInfoData : public PipboyDataGroup
{
private:
    void FillArmorData();

public:
    char cPad008[0x100 - 0x08];
    PipboyObject* pPlayerInfoObject;    // 100
};

// Spreads each equipped armor's resistances over the body slots it covers.
struct CollectSlotResistances
{
    explicit CollectSlotResistances(ResistInfoArray (&arSlots)[9]) : rSlots(arSlots) {}
    __forceinline BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const { return FUN_140c3d600(arItem); }
    BSContainer::ForEachResult FUN_140c3d600(const BGSInventoryItem& arItem) const;

    ResistInfoArray (&rSlots)[9];
};

// Adds the player's value of each damage resistance to the totals.
struct CollectTotalResistances
{
    explicit CollectTotalResistances(ResistInfoArray& arTotals) : rTotals(arTotals) {}
    __forceinline BSContainer::ForEachResult operator()(const ActorValueInfo* apInfo) const { return FUN_140c3d700(apInfo); }
    BSContainer::ForEachResult FUN_140c3d700(const ActorValueInfo* apInfo) const;

    ResistInfoArray& rTotals;
};

// Walks the actor values the first filter accepts and the second rejects, until the functor stops.
template <class Filter1, class Filter2, class F>
__forceinline void ForEachActorValue(const Filter1& arFilter1, const Filter2& arFilter2, F& arFunctor)
{
    const BSTArray<ActorValueInfo*>& rValues = DAT_1458cf080->ActorValues;
    for (BSTArray<ActorValueInfo*>::const_iterator it = rValues.begin(), itEnd = rValues.end(); it != itEnd; ++it)
    {
        const ActorValueInfo* pInfo = *it;
        if (pInfo && arFilter1(pInfo) && !arFilter2(pInfo))
        {
            if (arFunctor(pInfo) == BSContainer::kStop)
                break;
        }
    }
}

// src: PC_PDB_2019 0x140c3cda0
void PipboyPlayerInfoData::FillArmorData()
{
    ResistInfoArray kTotals;
    ResistInfoArray kSlots[9];
    {
        CollectSlotResistances kCollectSlots(kSlots);
        BGSInventoryList* pInventory = DAT_145aa4388->pInventoryList;
        if (pInventory)
            pInventory->ForEachActiveItem(kCollectSlots);
    }
    {
        if (!(DAT_145a69a60 & 1))
            DAT_145a69a60 |= 1;     // static const IsDamageResistance
        if (!(DAT_145a69a60 & 2))
            DAT_145a69a60 |= 2;     // static const IsHiddenValue
        const IsDamageResistance kIsResistance;
        const IsHiddenValue kIsHidden;
        CollectTotalResistances kCollectTotals(kTotals);
        ForEachActorValue(kIsResistance, kIsHidden, kCollectTotals);
    }

    FUN_140c05110();
    PipboyArray* pTotalArray = pPlayerInfoObject->GetMember<PipboyArray>(DAT_145a69a10);
    PipboyArray* pSlotArray = pPlayerInfoObject->GetMember<PipboyArray>(DAT_145a69a18);
    pTotalArray->Clear();
    pSlotArray->Clear();
    for (ResistInfoArray::const_iterator it = kTotals.begin(), itEnd = kTotals.end(); it != itEnd; ++it)
    {
        const unsigned int uiType = it->first;
        const float fValue = it->second;
        PipboyObject* pEntry = new PipboyObject(pTotalArray);
        pTotalArray->AddElement(pEntry);
        pEntry->AddMember(DAT_145a69a20, new PipboyPrimitiveValue<unsigned int>(uiType, pEntry));
        pEntry->AddMember(DAT_145a69a28, new PipboyPrimitiveValue<float>(fValue, pEntry));
    }
    for (unsigned int i = 0; i < 9; ++i)
    {
        PipboyArray* pSlot = new PipboyArray(pSlotArray);
        pSlotArray->AddElement(pSlot);
        for (ResistInfoArray::const_iterator it = kSlots[i].begin(), itEnd = kSlots[i].end(); it != itEnd; ++it)
        {
            PipboyObject* pEntry = new PipboyObject(pSlot);
            pSlot->AddElement(pEntry);
            pEntry->AddMember(DAT_145a69a20, new PipboyPrimitiveValue<unsigned int>(it->first, pEntry));
            pEntry->AddMember(DAT_145a69a28, new PipboyPrimitiveValue<float>(it->second, pEntry));
        }
    }
    FUN_140c05130();
}
}   // namespace f4m_140c3cda0
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
