// src/f4staging/f4blk_141270000_0_f4_mbstarrayheap.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x141270f30
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_141270f30 {
// src: PC_PDB_2019 0x141270f30 (function name and its parameter)
// src: PDB 1.10.155 (class, struct, member, method and layout names of the stand-in types; untouched ranges are gaps named by their offset)
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1400030d0: the engine's global allocation over its memory manager.
inline void* operator new(size_t aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

class BGSConstructibleObject;
class BGSLoadGameBuffer;
class TESBoundObject;

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy)
template <class TLookup>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: PDB 1.10.155 (struct template BSTSetKeyValuePolicy: the item, the destructor, QKey and QValue)
template <class TLookup, class TStored>
struct BSTSetKeyValuePolicy
{
    ~BSTSetKeyValuePolicy() {}

    const TLookup& QKey() const { return Item; }
    const TStored& QValue() const { return Item; }

    TLookup Item;
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultKVStorage: the members, QKey and QValue)
template <class TLookupKey, class TMappedValue>
struct BSTScatterTableDefaultKVStorage
{
    const TLookupKey& QKey() const { return Key; }
    const TMappedValue& QValue() const { return Value; }

private:
    TLookupKey Key;
    TMappedValue Value;
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: the storage policy base, the link, the destructor, QKey and QValue)
template <class TLookup, class TStored, template <class, class> class TStorage>
struct BSTScatterTableEntry : protected TStorage<TLookup, TStored>
{
    ~BSTScatterTableEntry() { pNext = 0; }

    const TLookup& QKey() const { return TStorage<TLookup, TStored>::QKey(); }
    const TStored& QValue() const { return TStorage<TLookup, TStored>::QValue(); }

    BSTScatterTableEntry* pNext;
};

// src: PDB 1.10.155 (struct template BSTScatterTableHeapAllocator: Deallocate)
template <class TEntry>
struct BSTScatterTableHeapAllocator
{
    void Deallocate(TEntry* apBlock) const { MemoryManager::Instance().Deallocate(apBlock, false); }
};

// src: PDB 1.10.155 (struct template BSTScatterTableTraits; the typedef names are ours)
template <class TLookup, class TStored, template <class, class> class TStorage, class THashPolicy, class TAllocator, unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef TLookup LookupType;
    typedef TStored StoredType;
    typedef BSTScatterTableEntry<TLookup, TStored, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel: the bases, the members and the static NoOpFunctor)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::EntryType EntryType;

    // src: PDB 1.10.155 (BSTScatterTableKernel<...>::NoOpFunctor for the constructible-object set, the static member that does nothing; no map name)
    static void FUN_141275430(const typename TTraits::LookupType&, const typename TTraits::StoredType&);
    // src: PDB 1.10.155 (BSTScatterTableKernel<...>::NoOpFunctor for the favorited-components map, the static member that does nothing; no map name)
    static void FUN_141275440(const typename TTraits::LookupType&, const typename TTraits::StoredType&);
    // src: PDB 1.10.155 (BSTScatterTableKernel<...>::NoOpFunctor, the static member that does nothing)
    static void NoOpFunctor(const typename TTraits::LookupType&, const typename TTraits::StoredType&);

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

// src: PDB 1.10.155 (class template BSTScatterTableBase: the bases, the table, ClearImpl and KillTable)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
public:
    typedef typename TTraits::EntryType EntryType;

protected:
    void ClearImpl(bool abFreeMemory) { KillTable(BSTScatterTableKernel<TTraits>::NoOpFunctor, abFreeMemory); }

private:
    template <class TFunctor>
    void KillTable(TFunctor& aFunctor, bool abFreeMemory)
    {
        EntryType* pEntry = pTable;
        if (pEntry)
        {
            unsigned int uiCount = this->uiSize;
            while (uiCount--)
            {
                if (pEntry->pNext)
                {
                    aFunctor(pEntry->QKey(), pEntry->QValue());
                    pEntry->~EntryType();
                }
                ++pEntry;
            }
            if (abFreeMemory)
            {
                this->Deallocate(pTable);
                this->uiSize = 0;
                pTable = 0;
            }
        }
        else
        {
            this->uiSize = 0;
        }
        this->uiFree = this->uiSize;
        this->uiLastFree = this->uiSize;
    }

public:
    EntryType* pTable;
};

// src: PDB 1.10.155 (class template BSTScatterTable: the base)
template <class TLookup, class TStored, template <class, class> class TStorage, template <class> class THashPolicy,
          template <class> class TAllocator, unsigned int CHUNK>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TLookup, TStored, TStorage, THashPolicy<TLookup>,
                                                                             TAllocator<BSTScatterTableEntry<TLookup, TStored, TStorage> >, CHUNK> >
{
};

// src: PDB 1.10.155 (struct template BSTSetTraits; the typedef name is ours)
template <class TLookup, template <class> class THashPolicy, template <class> class TAllocator>
struct BSTSetTraits
{
    typedef BSTScatterTable<TLookup, TLookup, BSTSetKeyValuePolicy, THashPolicy, TAllocator, 8> TableType;
};

// src: PDB 1.10.155 (class template BSTSetBase: the bases and Clear)
template <class TTraits>
class BSTSetBase : public TTraits, protected TTraits::TableType
{
public:
    typedef typename TTraits::TableType::LookupType LookupType;

    void Clear(bool abFreeMemory) { this->ClearImpl(abFreeMemory); }
};

// src: PDB 1.10.155 (class template BSTSet: the base)
template <class TLookup, template <class> class THashPolicy>
class BSTSet : public BSTSetBase<BSTSetTraits<TLookup, THashPolicy, BSTScatterTableHeapAllocator> >
{
};

// The favorite mods set's instance of the kernel's NoOpFunctor has no shared-map name, so this instance's ClearImpl
// names its placeholder (src: PDB 1.10.155 for ClearImpl and NoOpFunctor).
template <>
inline void BSTScatterTableBase<BSTScatterTableTraits<const BGSConstructibleObject*, const BGSConstructibleObject*, BSTSetKeyValuePolicy,
                                                      BSTScatterTableDefaultHashPolicy<const BGSConstructibleObject*>,
                                                      BSTScatterTableHeapAllocator<BSTScatterTableEntry<const BGSConstructibleObject*, const BGSConstructibleObject*, BSTSetKeyValuePolicy> >,
                                                      8> >::ClearImpl(bool abFreeMemory)
{
    KillTable(BSTScatterTableKernel<BSTScatterTableTraits<const BGSConstructibleObject*, const BGSConstructibleObject*, BSTSetKeyValuePolicy,
                                                          BSTScatterTableDefaultHashPolicy<const BGSConstructibleObject*>,
                                                          BSTScatterTableHeapAllocator<BSTScatterTableEntry<const BGSConstructibleObject*, const BGSConstructibleObject*, BSTSetKeyValuePolicy> >,
                                                          8> >::FUN_141275430,
              abFreeMemory);
}

// src: PDB 1.10.155 (struct template BSTDefaultScatterTable: base)
template <class TLookup, class TStored>
struct BSTDefaultScatterTable : public BSTScatterTable<TLookup, TStored, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>
{
};

// src: PDB 1.10.155 (struct template BSTHashMapTraits; the typedef names are ours)
template <class TLookup, class TStored, class TTable>
struct BSTHashMapTraits
{
    typedef TLookup LookupType;
    typedef TStored StoredType;
    typedef TTable TableType;
};

// src: PDB 1.10.155 (class template BSTHashMapBase: the bases and Clear)
template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    void Clear(bool abFreeMemory) { this->ClearImpl(abFreeMemory); }
};

// src: PDB 1.10.155 (class template BSTHashMap: base)
template <class TLookup, class TStored, template <class, class> class TTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TLookup, TStored, TTable<TLookup, TStored> > >
{
};

// The favorited components map's instance of the kernel's NoOpFunctor has no shared-map name, so this instance's ClearImpl
// names its placeholder (src: PDB 1.10.155 for ClearImpl and NoOpFunctor).
template <>
inline void BSTScatterTableBase<BSTScatterTableTraits<const TESBoundObject*, unsigned int, BSTScatterTableDefaultKVStorage,
                                                      BSTScatterTableDefaultHashPolicy<const TESBoundObject*>,
                                                      BSTScatterTableHeapAllocator<BSTScatterTableEntry<const TESBoundObject*, unsigned int, BSTScatterTableDefaultKVStorage> >,
                                                      8> >::ClearImpl(bool abFreeMemory)
{
    KillTable(BSTScatterTableKernel<BSTScatterTableTraits<const TESBoundObject*, unsigned int, BSTScatterTableDefaultKVStorage,
                                                          BSTScatterTableDefaultHashPolicy<const TESBoundObject*>,
                                                          BSTScatterTableHeapAllocator<BSTScatterTableEntry<const TESBoundObject*, unsigned int, BSTScatterTableDefaultKVStorage> >,
                                                          8> >::FUN_141275440,
              abFreeMemory);
}

// src: PDB 1.10.155 (the virtual destructor; the count at 0x30)
class IOTask
{
public:
    virtual ~IOTask();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&iRefCount)); }
    void DecRefCount()
    {
        unsigned int uiCount = _InterlockedDecrement(reinterpret_cast<long*>(&iRefCount));
        if (!uiCount)
            delete this;
    }

private:
    uint8_t unknown008[0x28];
    int iRefCount; // 30
    uint8_t unknown034[0xc];
};

// src: PDB 1.10.155 (base, the size, 0x60)
class QueuedFile : public IOTask
{
public:
    virtual ~QueuedFile();
};

// src: PDB 1.10.155 (members, the constructors, the destructor, the conversion, the dereference, Acquire and Release)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    NiPointer(const NiPointer& arPtr) : m_pObject(Acquire(arPtr.m_pObject)) {}
    ~NiPointer() { Release(m_pObject); }

    NiPointer& operator=(T* apObject)
    {
        T* pOldObject = m_pObject;
        if (pOldObject != apObject)
        {
            m_pObject = Acquire(apObject);
            Release(pOldObject);
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* Acquire(T* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }

    void Release(T* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

    T* m_pObject;
};

namespace DeferredDeleter
{
    // src: PDB 1.10.155 (DeferredDeleter::Add, the NiPointer<QueuedFile> overload: its name and its parameter's type, the PDB gives no parameter name; no map name)
    void FUN_140d243d0(const NiPointer<QueuedFile>&);
}

// src: PDB 1.10.155 (class template BSTArrayConstIterator: the destructor, the comparison, the dereference and the increment)
template <class T>
class BSTArrayConstIterator
{
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;

public:
    ~BSTArrayConstIterator() {}

    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    const T& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

protected:
    BSTArrayConstIterator(const T* apItem) : pCurrent(apItem) {}

    const T* pCurrent;
};

// src: PDB 1.10.155 (class template BSTArrayIterator: the base, the protected constructor the array uses, the
// destructor, the dereference and the increment)
template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;

protected:
    BSTArrayIterator(T* apItem) : BSTArrayConstIterator<T>(apItem) {}

public:
    ~BSTArrayIterator() {}

    T& operator*() const { return *const_cast<T*>(this->pCurrent); }
    BSTArrayIterator& operator++()
    {
        ++this->pCurrent;
        return *this;
    }
};

// src: PDB 1.10.155 (class template BSTArray over the kit's allocator and base: begin, end and operator[])
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + size); }
    BSTArrayConstIterator<T> begin() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer())); }
    BSTArrayConstIterator<T> end() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer()) + size); }

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
};

// src: PDB 1.10.155 (class BSTSmallArrayHeapAllocatorCore: the two counts' bit fields, the buffer union, Initialize, QAllocSize and QBuffer)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Initialize()
    {
        uiAllocSize = 0;
        uiUsingInternalBuffer = 1;
    }

    unsigned int QAllocSize() const { return uiAllocSize; }

    void* QBuffer() { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }
    const void* QBuffer() const { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

// src: PDB 1.10.155 (class template BSTSmallArrayHeapAllocator: the buffer union, QAllocSize and QBuffer)
template <unsigned int BufferBytes>
class BSTSmallArrayHeapAllocator
{
public:
    BSTSmallArrayHeapAllocator() { ExtendedBuffer.Core.Initialize(); }

    unsigned int QAllocSize() const { return ExtendedBuffer.Core.QAllocSize(); }
    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }
    const void* QBuffer() const { return ExtendedBuffer.Core.QBuffer(); }

    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        uint8_t unknown000[BufferBytes + 0x8];
    } ExtendedBuffer;
};

// src: PDB 1.10.155 (class template BSTSmallArray: its base)
template <class T, unsigned int ItemCount>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * ItemCount> >
{
public:
    BSTSmallArray() {}
};

// src: PDB 1.10.155 (class FavoritesManager: the members at their offsets)
class FavoritesManager
{
public:
    void Revert(BGSLoadGameBuffer*);

    uint8_t unknown000[0x90];
    TESBoundObject* StoredFavTypes[12];                                  // 90
    NiPointer<QueuedFile> spBufferedFavGeometryA[12];                    // f0
    BSTSet<const BGSConstructibleObject*, BSTScatterTableDefaultHashPolicy> FavoriteModsA; // 150
    BSTHashMap<const TESBoundObject*, unsigned int, BSTDefaultScatterTable> FavoritedComponents; // 180
    BSTSmallArray<int, 12> WeaponLoadedAmmo;                             // 1b0
};

void FavoritesManager::Revert(BGSLoadGameBuffer*)
{
    FavoriteModsA.Clear(false);
    FavoritedComponents.Clear(false);
    memset(StoredFavTypes, 0, sizeof(StoredFavTypes));
    for (unsigned int uiIndex = 0; uiIndex < 12; ++uiIndex)
    {
        DeferredDeleter::FUN_140d243d0(spBufferedFavGeometryA[uiIndex]);
        spBufferedFavGeometryA[uiIndex] = 0;
    }
    for (BSTArrayIterator<int> iter = WeaponLoadedAmmo.begin(), iterEnd = WeaponLoadedAmmo.end(); iter != iterEnd; ++iter)
        *iter = -1;
}
}   // namespace f4m_141270f30
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
