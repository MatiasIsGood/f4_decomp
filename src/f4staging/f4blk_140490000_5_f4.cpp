// src/f4staging/f4blk_140490000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <string.h>

// @f4 0x140495050
namespace f4m_140495050 {
// src: PC_PDB_2019 0x140495050


template <class K, class V>
struct BSTScatterTableEntry
{
    K key;
    V value;
    BSTScatterTableEntry* pNext;
};

template <class K, class V>
class BSTHashMap
{
public:
    typedef BSTScatterTableEntry<K, V> Entry;

    class const_iterator
    {
    public:
        explicit const_iterator(const BSTHashMap& arMap)
        {
            Entry* pEntry = 0;
            Entry* pEnd = 0;
            if (arMap.pEntries) {
                pEnd = arMap.pEntries + arMap.uiCapacity;
                pEntry = arMap.pEntries;
                bool bDone = false;
                do {
                    if (pEntry < pEnd && !pEntry->pNext)
                        ++pEntry;
                    else
                        bDone = true;
                } while (!bDone);
            }
            pCurrent = pEntry;
            pLimit = pEnd;
        }
        explicit const_iterator(Entry* apEnd) : pCurrent(apEnd), pLimit(apEnd) {}
        typename V::element_type* GetValue() const
        {
            typename V::element_type* pValue = 0;
            if (pCurrent)
                pValue = pCurrent->value;
            return pValue;
        }
        static __forceinline void Advance(Entry*& arpEntry, Entry* apLimit)
        {
            do {
                ++arpEntry;
            } while (arpEntry < apLimit && !arpEntry->pNext);
        }
        const_iterator& operator++()
        {
            Advance(pCurrent, pLimit);
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }

        Entry* pCurrent;
        Entry* pLimit;
    };

    const_iterator begin() const { return const_iterator(*this); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }

    char pad00[0x0c];
    unsigned int uiCapacity;   // +0x0c
    char pad10[0x18];
    Entry* pEntries;           // +0x28
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        const long lCount = _InterlockedDecrement(&m_uiRefCount);
        if (lCount == 0)
            DeleteThis();
    }

    volatile long m_uiRefCount;
};

template <class T>
class NiPointer
{
public:
    typedef T element_type;
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (apObject)
            apObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject) {
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (apObject)
                apObject->IncRefCount();
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class NiNode;

class NiAVObject : public NiRefObject
{
public:
    char pad10[0x28 - 0x10];
    NiNode* pParent;   // +0x28
};

class NiNode : public NiAVObject
{
public:
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void AttachChild(NiAVObject* apChild, bool abFirstAvail);   // +0x1d0
};

class BSMultiBoundNode : public NiNode
{
};

class BSPortalGraph;

typedef BSTHashMap<unsigned int, NiPointer<BSMultiBoundNode> > MultiboundMap;

class TESWorldSpace
{
public:
    void AttachMultiBoundNodes();

    char pad00[0x160];
    NiPointer<BSPortalGraph> spPortalGraph;   // +0x160
    MultiboundMap* pMultiboundMap;            // +0x168
    void* pRefMultiboundMap;                  // +0x170
    NiPointer<NiNode> spMultiboundNode;       // +0x178
};

struct EntryAdvance
{
    __forceinline EntryAdvance(MultiboundMap::Entry*& arpEntry, MultiboundMap::Entry* apLimit) : rpEntry(arpEntry), pLimit(apLimit) {}
    __forceinline void operator()() const { MultiboundMap::const_iterator::Advance(rpEntry, pLimit); }
    MultiboundMap::Entry*& rpEntry;
    MultiboundMap::Entry* pLimit;
};


void TESWorldSpace::AttachMultiBoundNodes()
{
    if (spMultiboundNode && spPortalGraph) {
        MultiboundMap::const_iterator kIter = pMultiboundMap->begin();
        MultiboundMap::Entry* const pLimit = kIter.pLimit;
        const MultiboundMap::const_iterator kEnd = pMultiboundMap->end();
        while (kIter != kEnd) {
            NiPointer<BSMultiBoundNode> spNode;
            spNode = kIter.GetValue();
            EntryAdvance(kIter.pCurrent, pLimit)();
            if (spNode && !spNode->pParent)
                spMultiboundNode->AttachChild(spNode, true);
        }
    }
}
}   // namespace f4m_140495050

// @f4 0x140495410
namespace f4m_140495410 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;

class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }

    uint32_t uiPrevious;
};

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
void FUN_141b0f450(char* apBuffer, unsigned int* apFence);

__forceinline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned int auiData, unsigned int auiSeed);
}

template <class T>
class NiPointer
{
public:
    bool operator==(const T* apObject) const { return pObject == apObject; }

    T* pObject;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray();
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount);

    uint32_t GetSize() const { return size; }
    T& operator[](uint32_t auiIndex) const { return ((T*)data)[auiIndex]; }

    template <class U>
    __forceinline uint32_t GetItemIndex(const U& arItem) const
    {
        uint32_t uiIndex = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && uiIndex == 0xFFFFFFFF; ++i)
        {
            if ((*this)[i] == arItem)
                uiIndex = i;
        }
        return uiIndex;
    }

    template <class U>
    __forceinline void Remove(const U& arItem)
    {
        uint32_t uiIndex = GetItemIndex(arItem);
        if (uiIndex != 0xFFFFFFFF)
            RemoveFast(uiIndex, 1);
    }
};

template <class Key, class T>
struct BSTScatterTableEntry
{
    Key key;
    T value;
    BSTScatterTableEntry* pNext;
};

template <class Key, class T>
class BSTHashMap
{
public:
    typedef BSTScatterTableEntry<Key, T> Entry;

    static unsigned int Hash(Key aKey)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, aKey, 0);
        return uiHash;
    }

    __forceinline Entry* Find(const Key& arKey) const
    {
        unsigned int uiHash = Hash(arKey);
        if (!pEntries)
            return 0;
        Entry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (!pEntry || !pEntry->pNext)
            return 0;
         Entry* pResult = 0;
        do
        {
            if (pEntry->key == arKey)
            {
                pResult = pEntry;
                break;
            }
            pEntry = pEntry->pNext;
        } while (pEntry && pEntry != pSentinel);
        return pResult;
    }

    __forceinline void RemoveAt(const Key& arKey)
    {
        unsigned int uiHash = Hash(arKey);
        if (!pEntries)
            return;
        Entry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (!pEntry->pNext)
            return;
        Entry* pPrevious = 0;
        do
        {
            if (pEntry->key == arKey)
            {
                Entry* pNext = pEntry->pNext;
                if (pNext == pSentinel)
                {
                    if (pPrevious)
                        pPrevious->pNext = pSentinel;
                    pEntry->pNext = 0;
                }
                else
                {
                    pEntry->pNext = 0;
                    memcpy_s(pEntry, sizeof(Entry), pNext, sizeof(Entry));
                    pNext->pNext = 0;
                }
                ++uiFree;
                return;
            }
            pPrevious = pEntry;
            pEntry = pEntry->pNext;
        } while (pEntry != pSentinel);
    }

    uint64_t uiPad0;
    uint32_t uiPad8;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiGood;
    Entry* pSentinel;
    uint64_t uiPad20;
    Entry* pEntries;
};

class TESObjectREFR;
typedef BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator> RefArray;

class TESObjectREFR
{
public:
    bool IsTemporary() const { return (iFormFlags >> 14) & 1; }

    char pad0[0x10];
    uint32_t iFormFlags;
    char pad14[0xd0 - 0x14];
    NiPoint3 location;
};

extern BSSpinLock DAT_1459d97e0;

class TESWorldSpace
{
public:
    static bool IsFixedRef(TESObjectREFR* apRef);
    static int GetKeyForWorldCoord(const NiPoint3& arPoint);

    void RemoveFromPersistentRefData(TESObjectREFR* apRef);

    char pad0[0x98];
    BSTHashMap<unsigned int, RefArray*> FixedPersistentRefMap;
    RefArray MobilePersistentRefs;
};

void TESWorldSpace::RemoveFromPersistentRefData(TESObjectREFR* apRef)
{
    MemoryContextScope context(0x68);
    if (apRef && !apRef->IsTemporary())
    {
        BSAutoLock<BSSpinLock> locker(DAT_1459d97e0);
        if (!IsFixedRef(apRef))
        {
            MobilePersistentRefs.Remove(apRef);
        }
        else
        {
            unsigned int uiKey = GetKeyForWorldCoord(apRef->location);
            BSTHashMap<unsigned int, RefArray*>::Entry* pEntry = FixedPersistentRefMap.Find(uiKey);
            RefArray* pArray;
            if (pEntry && (pArray = pEntry->value) != 0)
            {
                pArray->Remove(apRef);
                if (pArray->GetSize() == 0)
                {
                    pArray->~RefArray();
                    GetMemoryManager().Deallocate(pArray, false);
                    FixedPersistentRefMap.RemoveAt(uiKey);
                }
            }
        }
    }
}
}   // namespace f4m_140495410

// @f4 0x1404956d0
namespace f4m_1404956d0 {
// src: PC_PDB_2019 0x1404956d0

extern "C" __declspec(thread) int DAT_146a8c9c0;

struct MemoryContextScope
{
    MemoryContextScope(int aiContext) : iOld(DAT_146a8c9c0) { DAT_146a8c9c0 = aiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = iOld; }
    int iOld;
};

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
    long uiRefCount;
};

class TESForm
{
public:
    virtual ~TESForm();
    char pad08[0x20 - 0x08];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    T* m_pObject;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    static __forceinline void DestructItems(T* apItems, unsigned __int64 auiCount)
    {
        do {
            apItems->~T();
            ++apItems;
        } while (--auiCount);
    }

    __forceinline void clear()
    {
        if (Allocator::data) {
            if (size) {
                DestructItems(static_cast<T*>(Allocator::data), size);
            }
            Allocator::Deallocate();
            size = 0;
        }
    }
};

typedef BSTArray<NiPointer<TESObjectREFR> > RefArray;

namespace BSContainer
{
    template <class K, class V>
    class HashMapDeleter {};
}

struct BSTScatterTableDefaultKVStorage {};
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class K, class V, class S> struct BSTScatterTableEntry {};
template <class E> struct BSTScatterTableHeapAllocator {};
template <class K, class V, class S, class H, class A, unsigned int N> struct BSTScatterTableTraits {};

class TESWorldSpace;

template <class Traits>
class BSTScatterTableBase
{
    friend class TESWorldSpace;

private:
    template <class D>
    void KillTable(D& arDeleter, bool abFlag);

public:
    char pad00[0x28];
};

typedef BSTScatterTableBase<BSTScatterTableTraits<unsigned int, RefArray*, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, RefArray*, BSTScatterTableDefaultKVStorage> >, 8> > RefTable;

struct RefMap
{
    void* pPad00;
    RefTable kTable;   // +0x08
};

extern "C" BSSpinLock DAT_1459d97e0;

class TESWorldSpace
{
public:
    void ClearPersistentRefData();

    char pad00[0x98];
    RefMap FixedPersistentRefMap;   // +0x98
    RefArray MobilePersistentRefs;  // +0xc8
};

void TESWorldSpace::ClearPersistentRefData()
{
    MemoryContextScope kContext(0x68);
    DAT_1459d97e0.Lock();
    MobilePersistentRefs.clear();
    BSContainer::HashMapDeleter<unsigned int, RefArray*> kDeleter;
    FixedPersistentRefMap.kTable.KillTable(kDeleter, true);
    DAT_1459d97e0.Unlock();
}
}   // namespace f4m_1404956d0
