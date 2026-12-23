// src/f4staging/f4blk_1407f0000_5_o2_mbstarrayheap-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>

// @f4 0x1407f59a0
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1407f59a0 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1407f59a0 (function name and the locals iflags, ftime, pquest)
// src: PDB 1.10.155 (class, struct, member, method and layout names of the stand-in types; untouched ranges are
// gaps named by their offset)

// src: PDB 1.10.155 (namespace BSCRC32: GenerateCRC with its parameters)
namespace BSCRC32
{
void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiValue, unsigned int auiSeed);
}

// src: PDB 1.10.155 (member, the dereference and the increment)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}
    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

    T* pCurrent;
};

// src: PDB 1.10.155 (class BSTArray: QSize, operator[], Remove, SetSize)
template <class T, class TAllocator>
class BSTArray : public TAllocator, public BSTArrayBase
{
public:
    unsigned int QSize() const { return size; }

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
    const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(this->QBuffer())[auiIndex]; }

    __forceinline void Remove(unsigned int aiIndex, unsigned int aiHowMany)
    {
        if (aiHowMany == size)
        {
            if (this->QBuffer())
                size = 0;
        }
        else
        {
            this->MoveItems(static_cast<T*>(this->QBuffer()), aiIndex, aiIndex + aiHowMany,
                            size - aiIndex - aiHowMany, sizeof(T));
            size -= aiHowMany;
        }
    }

    __forceinline bool SetSize(unsigned int auiSize)
    {
        if (auiSize == 0)
        {
            if (this->QBuffer())
                size = 0;
        }
        else if (auiSize != size && auiSize > this->QAllocSize())
        {
            bool bOk;
            if (this->QAllocSize() == 0)
                bOk = this->Allocate(auiSize, sizeof(T));
            else
                bOk = this->Reallocate(auiSize, size, 0, 0, sizeof(T));
            if (!bOk)
                return false;
        }
        size = auiSize;
        return true;
    }
};

// src: PDB 1.10.155 (struct BSTScatterTableDefaultKVStorage)
struct BSTScatterTableDefaultKVStorage
{
};

// src: PDB 1.10.155 (struct BSTScatterTableEntry: the members)
template <class K, class V, class Storage>
struct BSTScatterTableEntry
{
    K key;
    V value;
    BSTScatterTableEntry* pNext;
};

// src: PDB 1.10.155 (struct BSTScatterTableDefaultHashPolicy)
template <class K>
struct BSTScatterTableDefaultHashPolicy
{
    __forceinline static unsigned int Hash(const K& aKey)
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, reinterpret_cast<unsigned __int64>(aKey), 0);
        return uiCRC;
    }
};

// src: PDB 1.10.155 (struct BSTScatterTableHeapAllocator: the members)
template <class E>
struct BSTScatterTableHeapAllocator
{
    uint64_t unknown00;
    E* pEntries;
};

// src: PDB 1.10.155 (struct BSTScatterTableTraits)
template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits
{
    typedef K Key;
    typedef V Value;
    typedef HashPolicy Hasher;
    typedef Allocator AllocatorType;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

// src: PDB 1.10.155 (class BSTScatterTableKernel: members, SetAt with its parameters, NoOpPreviousValueFunctor)
template <class Traits>
class BSTScatterTableKernel
{
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor
    {
    };

    template <class F>
    bool SetAt(Entry* apEntries, unsigned int auiHash, const Key& aKey, const Value& aValue, F& aFunctor);

    __forceinline Entry* Find(Entry* apEntries, unsigned int auiHash, const Key& aKey) const
    {
        Entry* pFound = 0;
        if (apEntries)
        {
            Entry* pEntry = &apEntries[auiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->key == aKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }

    uint32_t unknown00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    Entry* pSentinel;
};


template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* apEntries, unsigned int auiHash, const Key& aKey, const Value& aValue,
                                         F& aFunctor)
{
    if (!apEntries)
        return false;
    Entry* pEntry = &apEntries[auiHash & (uiSize - 1)];
    if (!pEntry->pNext)
    {
        pEntry->key = aKey;
        pEntry->value = aValue;
        pEntry->pNext = pSentinel;
        --uiFree;
        return true;
    }
    Entry* pCurrent = pEntry;
    do
    {
        if (pCurrent->key == aKey)
        {
            pCurrent->value = aValue;
            return true;
        }
        pCurrent = pCurrent->pNext;
    } while (pCurrent != pSentinel);
    if (!uiFree)
        return false;
    Entry* pFresh = 0;
    while (!pFresh)
    {
        uiLastFree = (uiLastFree - 1) & (uiSize - 1);
        if (!apEntries[uiLastFree].pNext)
            pFresh = &apEntries[uiLastFree];
    }
    --uiFree;
    unsigned int uiHomeHash;
    BSCRC32::GenerateCRC(uiHomeHash, reinterpret_cast<unsigned __int64>(pEntry->key), 0);
    Entry* pHome = &apEntries[uiHomeHash & (uiSize - 1)];
    if (pEntry == pHome)
    {
        pFresh->key = aKey;
        pFresh->value = aValue;
        pFresh->pNext = pEntry->pNext;
        pEntry->pNext = pFresh;
    }
    else
    {
        while (pHome->pNext != pEntry)
            pHome = pHome->pNext;
        memcpy_s(pFresh, sizeof(Entry), pEntry, sizeof(Entry));
        pHome->pNext = pFresh;
        pEntry->key = aKey;
        pEntry->value = aValue;
        pEntry->pNext = pSentinel;
    }
    return true;
}

// src: PDB 1.10.155 (class BSTScatterTableBase: bases, Rehash, GetAt, SetAt, RemoveAt)
template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;
    typedef typename Kernel::Key Key;
    typedef typename Kernel::Value Value;
    typedef typename Kernel::Entry Entry;

    __forceinline bool GetAt(const Key& aKey, Value& aValue) const
    {
        unsigned int uiHash = Traits::Hasher::Hash(aKey);
        Entry* pEntry = Kernel::Find(this->pEntries, uiHash, aKey);
        bool bFound = pEntry != 0;
        if (bFound)
            aValue = pEntry->value;
        return bFound;
    }

    __forceinline void SetAt(const Key& aKey, const Value& aValue)
    {
        unsigned int uiHash = Traits::Hasher::Hash(aKey);
        typename Kernel::NoOpPreviousValueFunctor kFunctor;
        while (!Kernel::SetAt(this->pEntries, uiHash, aKey, aValue, kFunctor))
            Rehash();
    }

    __forceinline bool RemoveAt(const Key& aKey)
    {
        unsigned int uiHash = Traits::Hasher::Hash(aKey);
        Entry* pEntries = this->pEntries;
        bool bRemoved = false;
        if (pEntries)
        {
            Entry* pEntry = &pEntries[uiHash & (this->uiSize - 1)];
            if (pEntry->pNext)
            {
                Entry* pPrev = 0;
                do
                {
                    if (pEntry->key == aKey)
                    {
                        Entry* pNext = pEntry->pNext;
                        bRemoved = true;
                        if (pNext == this->pSentinel)
                        {
                            if (pPrev)
                                pPrev->pNext = this->pSentinel;
                            pEntry->pNext = 0;
                        }
                        else
                        {
                            pEntry->pNext = 0;
                            memcpy_s(pEntry, sizeof(Entry), pNext, sizeof(Entry));
                            pNext->pNext = 0;
                        }
                        ++this->uiFree;
                    }
                    else
                    {
                        pPrev = pEntry;
                        pEntry = pEntry->pNext;
                    }
                } while (!bRemoved && pEntry != this->pSentinel);
            }
        }
        return bRemoved;
    }

private:
    void Rehash();
};

// src: PDB 1.10.155 (class BSTHashMap over the default scatter table; the size, 0x30)
template <class K, class V>
class BSTHashMap
{
public:
    typedef BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> Entry;
    typedef BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage,
                                                      BSTScatterTableDefaultHashPolicy<K>,
                                                      BSTScatterTableHeapAllocator<Entry>, 8> >
        Table;

    __forceinline bool GetAt(const K& aKey, V& aValue) const { return kTable.GetAt(aKey, aValue); }
    __forceinline void SetAt(const K& aKey, const V& aValue) { kTable.SetAt(aKey, aValue); }
    __forceinline bool RemoveAt(const K& aKey) { return kTable.RemoveAt(aKey); }

    uint64_t unknown00;
    Table kTable;
};

// src: PDB 1.10.155 (the virtual destructor, the virtual functions up to InitItemImpl, the members and the
// non-virtual methods with their parameters; a private stand-in)
class TESForm
{
public:
    virtual ~TESForm();
    virtual void unknownVirtual008(void);
    virtual void unknown010(void);
    virtual void unknown018(void);
    virtual void unknown020(void);
    virtual void unknown028(void);
    virtual void unknown030(void);
    virtual void unknown038(void);
    virtual void unknown040(void);
    virtual void unknown048(void);
    virtual void unknown050(void);
    virtual void unknown058(void);
    virtual void unknown060(void);
    virtual void unknown068(void);
    virtual void unknown070(void);
    virtual void unknown078(void);
    virtual void unknown080(void);
    virtual void unknown088(void);
    virtual void unknown090(void);
    virtual void unknown098(void);
    virtual void unknown0a0(void);
    virtual void unknown0a8(void);
    virtual void InitItemImpl();   // slot 22 (+0xb0)

    // src: PC_PDB_2019 0x140152c90 (GetFormByNumericID with its parameter)
    static TESForm* GetFormByNumericID(unsigned int auiFormID);

    bool GetInitialized() const { return ((iFormFlags >> 3) & 1) != 0; }

    // src: PC_PDB_2019 0x140153d70 (SetInitialized with its parameter)
    void SetInitialized(bool abInitialized);

    uint8_t unknown008[0x8];
    unsigned int iFormFlags;           // 0x10
    unsigned int iFormID;              // 0x14
    unsigned short sInGameFormFlags;   // 0x18
    unsigned char cFormType;           // 0x1a
    uint8_t unknown01B[0x5];
};

// src: PDB 1.10.155 (base and the member; the size, 0x28)
class BGSStoryManagerTreeForm : public TESForm
{
public:
    unsigned int iLastVisitorID;
    uint8_t unknown024[0x4];
};

// src: PDB 1.10.155 (base; the size, 0x2f0)
class TESQuest : public BGSStoryManagerTreeForm
{
public:
    uint8_t unknown028[0x2c8];
};

// src: PDB 1.10.155 (base, InitItemImpl; the size, 0x48)
class BGSStoryManagerNodeBase : public BGSStoryManagerTreeForm
{
public:
    // src: PC_PDB_2019 0x1407f20b0
    virtual void InitItemImpl();

    uint8_t unknown028[0x20];
};

// src: PDB 1.10.155 (base, the members at their offsets; the size, 0xe0)
class BGSStoryManagerQuestNode : public BGSStoryManagerNodeBase
{
public:
    virtual void InitItemImpl();

    // src: PC_PDB_2019 0x1407f52c0 (SetQuestHoursUntilReset with its parameters)
    void SetQuestHoursUntilReset(TESQuest* apQuest, float afHours);

    BSTArray<TESQuest*, BSTArrayHeapAllocator> Children;              // 48
    BSTHashMap<TESQuest*, unsigned int> PerQuestFlags;                // 60
    BSTHashMap<TESQuest*, float> PerQuestHoursUntilReset;             // 90
    unsigned int uiNumQuestsToStart;                                  // c0
    BSTArray<float, BSTArrayHeapAllocator> ChildrenLastRunA;          // c8
};

// Hours-to-seconds scale factor used when initializing per-quest reset intervals.
extern float DAT_142c67c3c;

// src: PC_PDB_2019 0x1407f59a0
void BGSStoryManagerQuestNode::InitItemImpl()
{
    if (GetInitialized())
        return;

    BGSStoryManagerNodeBase::InitItemImpl();

    unsigned int uiCount = Children.QSize();
    for (unsigned int i = 0; i < uiCount; ++i)
    {
        unsigned int uiFormID = static_cast<unsigned int>(reinterpret_cast<unsigned __int64>(Children[i]));
        TESQuest* pquest = dynamic_cast<TESQuest*>(GetFormByNumericID(uiFormID));
        Children[i] = pquest;
        TESQuest* pNewKey = pquest;
        TESQuest* pOldKey = reinterpret_cast<TESQuest*>(static_cast<unsigned __int64>(uiFormID));

        unsigned int iflags;
        if (PerQuestFlags.GetAt(pOldKey, iflags))
        {
            if (pquest)
                PerQuestFlags.SetAt(pNewKey, iflags);
            PerQuestFlags.RemoveAt(pOldKey);
        }

        float ftime;
        if (PerQuestHoursUntilReset.GetAt(pOldKey, ftime))
        {
            if (pquest)
                PerQuestHoursUntilReset.SetAt(pNewKey, ftime);
            PerQuestHoursUntilReset.RemoveAt(pOldKey);
        }
    }

    for (unsigned int i = 0; i < Children.QSize(); ++i)
    {
        bool bDuplicate = false;
        TESQuest* pChild = Children[i];
        if (pChild)
        {
            for (unsigned int j = 1; j <= i; ++j)
            {
                if (pChild == Children[j - 1])
                    bDuplicate = true;
            }
        }
        if (!pChild || bDuplicate)
        {
            Children.Remove(i, 1);
            --i;
        }
    }

    ChildrenLastRunA.SetSize(Children.QSize());
    for (unsigned int i = 0; i < Children.QSize(); ++i)
        ChildrenLastRunA[i] = 0.0f;

    unsigned int uiChild = 0;
    if (uiChild < Children.QSize())
    {
        const float fFactor = DAT_142c67c3c;
        do
        {
            float ftime;
            if (PerQuestHoursUntilReset.GetAt(Children[uiChild], ftime) && ftime > 0.0f)
                SetQuestHoursUntilReset(Children[uiChild], ftime * fFactor);
        } while (++uiChild < Children.QSize());
    }

    SetInitialized(true);
}
}   // namespace f4m_1407f59a0
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
