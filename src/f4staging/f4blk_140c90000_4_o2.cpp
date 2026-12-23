// src/f4staging/f4blk_140c90000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "MemoryManager.h"

// @f4 0x140c94100
namespace f4m_140c94100 {
struct Entry {
    int key;
    void* value;
    void* link;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && !current->link; }

struct EntryIterator {
    Entry* current;
    Entry* limit;

    void SkipEmpty()
    {
        while (IsEmpty(current, limit))
            ++current;
    }

    void Advance()
    {
        do {
            ++current;
        } while (current < limit && !current->link);
    }
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

struct Visitor {
    uint64_t field_00;
};

int FUN_140c99620(Visitor* visitor, int key, void* value);

// Visits each entry that has a link until the callee returns something other than 1.
int FUN_140c94100(EntryTable* table, Visitor* visitor)
{
    Entry* last = 0;
    EntryIterator it = { 0, 0 };
    if (table->entries) {
        it.current = table->entries;
        it.limit = table->entries + table->count;
        it.SkipEmpty();
    }
    if (table->entries)
        last = table->entries + table->count;
    int result = 1;
    while (it.current != last && result == 1) {
        result = FUN_140c99620(visitor, it.current->key, it.current->value);
        it.Advance();
    }
    return result;
}
}   // namespace f4m_140c94100

// @f4 0x140c941a0
namespace f4m_140c941a0 {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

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
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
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

public:
    // Visit every value until the functor stops.
    template <class F>
    __forceinline void ForEachImpl(const F& aFunctor) const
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


// src: reasoned names (only the field at +0x4c is used here)
class BGSSoundCategory
{
public:
    char cFormData[0x4c];
    float fCurrentVolume;
};
namespace TESAudio
{
    namespace
    {
        // src: reasoned names
        struct SnapTransitionData
        {
            float fStartVolume;
            float fTargetVolume;
        };

        // The lambda passed to ForEach: snap each category to its target volume.
        struct SnapToTargetFunctor
        {
            BSContainer::ForEachResult operator()(BGSSoundCategory* const& arpCategory, const SnapTransitionData& arData) const
            {
                arpCategory->fCurrentVolume = arData.fTargetVolume;
                return BSContainer::kContinue;
            }
        };
    }
}

typedef BSTScatterTableBase<BSTScatterTableTraits<BGSSoundCategory*, TESAudio::SnapTransitionData, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSSoundCategory*>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSSoundCategory*, TESAudio::SnapTransitionData, BSTScatterTableDefaultKVStorage> >, 8> > TargetTable;

// BSTScatterTableBase<...>::ForEachImpl<TESAudio::SnapToTargetFunctor>; the functor type cannot be named in a matching symbol
// (lambda or anonymous namespace), so the instantiation is written out here.
// src: PC_PDB_2019 0x140c941a0
void FUN_140c941a0(const TargetTable* apTable, const TESAudio::SnapToTargetFunctor& aFunctor)
{
    apTable->ForEachImpl(aFunctor);
}
}   // namespace f4m_140c941a0

// @f4 0x140c94220
namespace f4m_140c94220 {
void FUN_140c93ce0();

void FUN_140c94220(void)
{
    FUN_140c93ce0();
    return;
}
}   // namespace f4m_140c94220

// @f4 0x140c94230
namespace f4m_140c94230 {
struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{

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
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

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
        bool operator==(const const_iterator& rhs) const { return pEntry == rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

public:
    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

// src: reasoned names (only the field at +0x4c is used here)
class BGSSoundCategory
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40;
    uint32_t unk48;
    float fCurrentVolume;
};
namespace TESAudio
{
    namespace
    {
        // src: reasoned names
        struct SnapTransitionData
        {
            float fVolumeRate;
            float fTargetVolume;
        };

        // The lambda passed to ForEach (captures the elapsed time by reference): step each category's volume.
        struct StepTransitionFunctor
        {
            const float& rfTimeDelta;
        };
    }
}

typedef BSTScatterTableBase<BSTScatterTableTraits<BGSSoundCategory*, TESAudio::SnapTransitionData, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSSoundCategory*>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSSoundCategory*, TESAudio::SnapTransitionData, BSTScatterTableDefaultKVStorage> >, 8> > TargetTable;

// src: PC_PDB_2019 0x140c94230
void FUN_140c94230(const TargetTable* apTable, const TESAudio::StepTransitionFunctor& aFunctor)
{
    TargetTable::const_iterator it = apTable->begin();
    TargetTable::const_iterator itEnd = apTable->end();
    if (it == itEnd) return;
    const float& delta = aFunctor.rfTimeDelta;
    do {
        BGSSoundCategory* category = it->kKey;
        category->fCurrentVolume += it->kValue.fVolumeRate * delta;
        ++it;
    } while (it != itEnd);
}
}   // namespace f4m_140c94230

// @f4 0x140c942b0
namespace f4m_140c942b0 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1,
    };
}

namespace TESAudio
{
    // src: PC_PDB_2019 (TESAudio::CategoryDuckingType; values not needed here)
    enum CategoryDuckingType
    {
    };
}

// src: PC_PDB_2019 (BSTScatterTable<CategoryDuckingType, CategoryDuckingType, BSTSetKeyValuePolicy, ...>: the capacity at
// 0x04, the free count at 0x08, the entries at 0x20; entry = key, next)
class DuckingTypeScatterTable
{
public:
    struct Entry
    {
        TESAudio::CategoryDuckingType eKey;   // 0x00
        Entry* pNext;          // 0x08
    };

    class iterator
    {
    public:
        iterator() : pEntry(0), pEnd(0) {}

        void SkipEmpty()
        {
            while (!IsValid())
                ++pEntry;
        }
        bool IsValid() const { return pEntry >= pEnd || pEntry->pNext; }
        bool operator!=(const iterator& arRhs) const { return pEntry != arRhs.pEntry; }
        iterator& operator++()
        {
            do
                ++pEntry;
            while (!IsValid());
            return *this;
        }
        Entry* operator->() const { return pEntry; }

        Entry* pEntry;
        Entry* pEnd;
    };

    iterator begin() const
    {
        iterator it;
        if (pTable)
        {
            it.pEnd = pTable + uiCapacity;
            it.pEntry = pTable;
            it.SkipEmpty();
        }
        return it;
    }
    iterator end() const
    {
        iterator it;
        it.pEntry = pTable ? pTable + uiCapacity : 0;
        return it;
    }

    // Calls the functor on every key until it asks to stop.
    template <class Functor>
    __forceinline void ForEach(const Functor& arFunctor) const
    {
        iterator it = begin();
        iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = arFunctor(it->eKey);
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;   // 0x04
    unsigned int uiFree;       // 0x08
    char cTableData[0x20 - 0xc];
    Entry* pTable;           // 0x20
};

// src: PC_PDB_2019 (BSTSetBase<BSTSetTraits<TESAudio::CategoryDuckingType, BSTScatterTableDefaultHashPolicy,
// BSTScatterTableHeapAllocator>>, 48 bytes: the traits base at 0x00, the scatter table at 0x08)
struct DuckingTypeSet
{
    char cTraits00[0x8];
    DuckingTypeScatterTable kTable;   // 0x08
};

extern unsigned short DAT_145a6b440;
extern unsigned short DAT_145a6b4a8;
extern unsigned short DAT_145a6b510;
extern unsigned short DAT_145a6b578;
extern unsigned short DAT_145a6b5e0;
extern unsigned short DAT_145a6b648;
extern unsigned short DAT_145a6b6b0;
extern unsigned short DAT_145a6b718;
extern unsigned short DAT_145a6b780;
extern unsigned short DAT_145a6b7e8;
extern unsigned short DAT_145a6b850;
extern unsigned short DAT_145a6b8b8;
extern unsigned short DAT_145a6b920;
extern unsigned short DAT_145a6b988;
extern unsigned short DAT_145a6b9f0;
extern unsigned short DAT_145a6ba58;

// The ForEach lambda: raises four counts to the minimums set for each ducking type (the settings are unnamed in the
// symbols).
struct RaiseToMinimums
{
    BSContainer::ForEachResult operator()(TESAudio::CategoryDuckingType aeType) const;

    unsigned short* pCountA;   // 0x00
    unsigned short* pCountB;   // 0x08
    unsigned short* pCountC;   // 0x10
    unsigned short* pCountD;   // 0x18
};

static void RaiseTo(unsigned short* apCount, unsigned short ausMinimum)
{
    *apCount = ausMinimum > *apCount ? ausMinimum : *apCount;
}

// The lambda's body, compiled on its own.
static BSContainer::ForEachResult FUN_140c92410(const RaiseToMinimums* apClosure, TESAudio::CategoryDuckingType aeType)
{
    switch (aeType)
    {
    case 0:
        RaiseTo(apClosure->pCountA, DAT_145a6b440);
        RaiseTo(apClosure->pCountB, DAT_145a6b4a8);
        RaiseTo(apClosure->pCountC, DAT_145a6b510);
        RaiseTo(apClosure->pCountD, DAT_145a6b578);
        return BSContainer::kContinue;
    case 1:
        RaiseTo(apClosure->pCountA, DAT_145a6b5e0);
        RaiseTo(apClosure->pCountB, DAT_145a6b648);
        RaiseTo(apClosure->pCountC, DAT_145a6b6b0);
        RaiseTo(apClosure->pCountD, DAT_145a6b718);
        return BSContainer::kContinue;
    case 2:
    case 4:
        RaiseTo(apClosure->pCountA, DAT_145a6b920);
        RaiseTo(apClosure->pCountB, DAT_145a6b988);
        RaiseTo(apClosure->pCountC, DAT_145a6b9f0);
        RaiseTo(apClosure->pCountD, DAT_145a6ba58);
        return BSContainer::kContinue;
    case 3:
    case 5:
    case 6:
        RaiseTo(apClosure->pCountA, DAT_145a6b780);
        RaiseTo(apClosure->pCountB, DAT_145a6b7e8);
        RaiseTo(apClosure->pCountC, DAT_145a6b850);
        RaiseTo(apClosure->pCountD, DAT_145a6b8b8);
        return BSContainer::kContinue;
    }
    return BSContainer::kContinue;
}

BSContainer::ForEachResult RaiseToMinimums::operator()(TESAudio::CategoryDuckingType aeType) const
{
    return FUN_140c92410(this, aeType);
}

// src: PC_PDB_2019 (BSTSetBase<...CategoryDuckingType...>::SetForEachConstShimFunctor<lambda>: passes each key on to
// the lambda it points at)
struct DuckingTypeSetForEachConstShim
{
    BSContainer::ForEachResult operator()(TESAudio::CategoryDuckingType aeType) const { return (*pFunctor)(aeType); }

    const RaiseToMinimums* pFunctor;
};

// BSTScatterTableBase<...CategoryDuckingType...>::ForEachImpl<SetForEachConstShimFunctor<lambda>>: calls the shim on
// every ducking type in the table (the lambda's type name cannot be spelled, so the function keeps its placeholder
// name).
// src: PC_PDB_2019 0x140c942b0
void FUN_140c942b0(const DuckingTypeScatterTable* apTable, const DuckingTypeSetForEachConstShim& aFunctor)
{
    apTable->ForEach(aFunctor);
}
}   // namespace f4m_140c942b0

// @f4 0x140c94340
namespace f4m_140c94340 {
struct TESObjectREFR;
struct HandleManager;

struct BSHandleRefObject {
    void** m_vtable;
    volatile long m_refCount;
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
    NiPointer() throw() : m_pObject(0) {}
    ~NiPointer() throw() {}
};

extern "C" bool FUN_14000ab60(unsigned int& aHandle, NiPointer<TESObjectREFR>& aOut) throw();
extern "C" void FUN_140412cb0(TESObjectREFR* aRef, unsigned char aMarker, bool aFirst) throw();

static inline void releaseRef(TESObjectREFR* p) throw()
{
    BSHandleRefObject* rc = (BSHandleRefObject*)((char*)p + 0x20);
    long previous = _InterlockedExchangeAdd(&rc->m_refCount, -1);
    if (((previous - 1) & 0x3ff) == 0)
        ((void (*)(BSHandleRefObject*))rc->m_vtable[1])(rc);
}

template <class T>
struct BSTScatterTableEntry {
    unsigned int key;
    unsigned int value;
    BSTScatterTableEntry* next;
};

template <class Entry>
struct BSTScatterTableTraits {
    typedef Entry EntryType;
};

template <class T> struct FWrap { T value; };

struct ParentMarkerFunctor {
    void* m_parent;

    void operator()(unsigned int const& aKey, unsigned int const&) const throw()
    {
        unsigned int key = aKey;
        void* parent = m_parent;
        NiPointer<TESObjectREFR> sp;
        FUN_14000ab60(key, sp);
        FWrap<TESObjectREFR*> ref = { sp.m_pObject };
        if (ref.value) {
            void* vtable = *(void**)parent;
            unsigned char marker = *(unsigned char*)vtable;
            FUN_140412cb0(ref.value, marker, false);
            releaseRef(ref.value);
        }
    }
};

template <class Traits>
class BSTScatterTableBase {
public:
    typedef typename Traits::EntryType Entry;
    unsigned char pad0[4];
    unsigned int uiSize;
    unsigned char pad1[0x18];
    Entry* pTable;

    template <class F>
    void ForEachImpl(F const& aFunctor) const
    {
        Entry* p = 0;
        Entry* end1 = 0;
        if (pTable) {
            end1 = pTable + uiSize;
            p = pTable;
            bool done = false;
            do {
                if (p >= end1) { done = true; break; }
                if (p->next != 0) { done = true; break; }
                p += 1;
            } while (!done);
        }
        Entry* end2 = pTable ? pTable + uiSize : 0;
        if (p != end2) {
            do {
                aFunctor(p->key, p->value);
                do { p += 1; } while (p < end1 && p->next == 0);
            } while (p != end2);
        }
    }
};

typedef BSTScatterTableEntry<ParentMarkerFunctor> TargetEntry;
typedef BSTScatterTableTraits<TargetEntry> TargetTraits;

// src: PC_PDB_2019 0x140c94340
template void BSTScatterTableBase<TargetTraits>::ForEachImpl<ParentMarkerFunctor>(
    ParentMarkerFunctor const& aFunctor) const;
}   // namespace f4m_140c94340

// @f4 0x140c94430
namespace f4m_140c94430 {
// src: PC_PDB_2019 0x140c94430
// Iterates occupied TESObjectREFR pointer handles in a set and disables parented audio markers.

struct BSHandleRefObject
{
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    volatile long uiRefCount;

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

struct TESObjectREFR
{
    uint64_t pad00;
    uint64_t pad08;
    uint64_t pad10;
    uint64_t pad18;
    BSHandleRefObject refCountObj;
};

struct ObjectRefHandle
{
    uint32_t uiHandle;
};

struct ObjectRefPtr
{
    TESObjectREFR* ptr;

    ObjectRefPtr() : ptr(0) {}
};

extern bool FUN_14000ab60(ObjectRefHandle& handle, ObjectRefPtr& outPtr);
extern void FUN_140412cb0(TESObjectREFR& refr, bool enable, bool stop);

struct ObjectRefHolder
{
    TESObjectREFR* ptr;

    void Release()
    {
        if (ptr)
            ptr->refCountObj.DecRefCount();
    }
};

struct AudioMarkerFunctor
{
    void operator()(ObjectRefHandle handle) const
    {
        ObjectRefPtr refPtr;
        FUN_14000ab60(handle, refPtr);
        ObjectRefHolder holder = { refPtr.ptr };
        if (holder.ptr)
        {
            FUN_140412cb0(*holder.ptr, false, true);
            holder.Release();
        }
    }
};

struct RefHandleSetEntry
{
    ObjectRefHandle key;
    RefHandleSetEntry* next;
};

struct RefHandleScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    RefHandleSetEntry* sentinel;
    uint64_t pad18;
    RefHandleSetEntry* entries;

    struct Iterator
    {
        RefHandleSetEntry* current;
        RefHandleSetEntry* end;

        Iterator() : current(0), end(0) {}

        void Start(RefHandleSetEntry* first, RefHandleSetEntry* last)
        {
            current = first;
            end = last;
            bool found = false;
            while (!found && current < end)
            {
                if (current->next)
                    found = true;
                else
                    ++current;
            }
        }

        void Advance()
        {
            do
                ++current;
            while (current < end && !current->next);
        }
    };

    void FUN_140c94430(const AudioMarkerFunctor& aFunctor) const;
};

void RefHandleScatterTable::FUN_140c94430(const AudioMarkerFunctor& aFunctor) const
{
    Iterator it;
    if (entries)
        it.Start(entries, entries + capacity);
    RefHandleSetEntry* stop = entries ? (entries + capacity) : 0;
    for (; it.current != stop; it.Advance())
        aFunctor(it.current->key);
}
}   // namespace f4m_140c94430

// @f4 0x140c94510
namespace f4m_140c94510 {
// Pauses or unpauses every sound category kept in a hash table.

class BSISoundCategory;

// src: PC_PDB_2019 0x141aee0e0
class BSSoundCategoryHandle {
public:
    BSSoundCategoryHandle(BSISoundCategory* category);
    void Pause(bool immediate, uint16_t fadeMs);
    void Unpause(bool immediate, uint16_t fadeMs);

    BSISoundCategory* category;
};

// The form part that comes before the sound category interface.  src: reasoned name
class SoundCategoryFormPart_140c94510 {
public:
    virtual ~SoundCategoryFormPart_140c94510();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

class BSISoundCategory {
public:
    virtual ~BSISoundCategory();
};

// src: RTTI
class BGSSoundCategory : public SoundCategoryFormPart_140c94510, public BSISoundCategory {
};

// One slot of the table; `next` is null while the slot is free.
struct Entry_140c94510 {
    BGSSoundCategory* value;
    Entry_140c94510* next;
};

// Walks the used slots of the table.
struct Iterator_140c94510 {
    Iterator_140c94510(Entry_140c94510* first, uint32_t count) : current(0), end(0)
    {
        if (first) {
            current = first;
            end = first + count;
            SkipFree();
        }
    }

    bool OnFreeSlot() const { return current < end && !current->next; }
    void SkipFree()
    {
        while (OnFreeSlot()) {
            ++current;
        }
    }
    Iterator_140c94510& operator++()
    {
        do {
            ++current;
        } while (OnFreeSlot());
        return *this;
    }

    Entry_140c94510* current;
    Entry_140c94510* end;
};

class CategoryTable_140c94510 {
public:
    Iterator_140c94510 begin() { return Iterator_140c94510(entries, capacity); }
    Entry_140c94510* end() { return entries ? entries + capacity : 0; }

    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    uint64_t unk10;
    uint64_t unk18;
    Entry_140c94510* entries;
};

// What the walk applies: the pause flag it reads.  src: reasoned name
struct PauseVisitor_140c94510 {
    static void Apply(BSISoundCategory* category, const bool* pause)
    {
        bool shouldPause = *pause;
        if (category) {
            BSSoundCategoryHandle handle(category);
            if (shouldPause) {
                handle.Pause(true, 0);
            } else {
                handle.Unpause(true, 0);
            }
        }
    }

    void operator()(BGSSoundCategory* form) const { const bool* p = pause; Apply(form, p); }

    bool* pause;
};
void FUN_140c94510(CategoryTable_140c94510* table, PauseVisitor_140c94510* visitor)
{
    Iterator_140c94510 it = table->begin();
    Entry_140c94510* last = table->end();
    for (; it.current != last; ++it) {
        (*visitor)(it.current->value);
    }
}
}   // namespace f4m_140c94510

// @f4 0x140c946a0
namespace f4m_140c946a0 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool FUN_140c946a0(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace f4m_140c946a0

// @f4 0x140c94710
namespace f4m_140c94710 {
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool FUN_140c94710(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::FUN_140c94710(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
    Node* found = 0;
    if (buckets) {
        Node* nd = &buckets[(capacity - 1) & hash];
        if (nd && nd->next) {
            do {
                if (nd->key == *key) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->val;
    }
    return ok;
}
}   // namespace f4m_140c94710

// @f4 0x140c94780
namespace f4m_140c94780 {
extern "C" void FUN_140c98ea0(void* dst, void* src);
struct Entry {
    uint32_t key;
    uint32_t pad4;
    uint64_t val;
    Entry* next;
};
struct Table {
    uint32_t pad0;
    uint32_t cap;
    void* pad8;
    Entry* sentinel;
};
bool FUN_140c94780(Table* t, Entry* entries, uint32_t hash, uint32_t* keyPtr, void* outVal) {
    Entry* found = 0;
    if (entries) {
        Entry* e = &entries[hash & (t->cap - 1)];
        if (e && e->next) {
            uint32_t k = *keyPtr;
            do {
                if (e->key == k) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != t->sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        FUN_140c98ea0(outVal, &found->val);
    }
    return ok;
}
}   // namespace f4m_140c94780

// @f4 0x140c947f0
namespace f4m_140c947f0 {
extern "C" void FUN_140c98f90(void* dst, void* src);
struct Entry {
    uint32_t key;
    uint32_t pad4;
    uint64_t val;
    Entry* next;
};
struct Table {
    uint32_t pad0;
    uint32_t cap;
    void* pad8;
    Entry* sentinel;
};
bool FUN_140c947f0(Table* t, Entry* entries, uint32_t hash, uint32_t* keyPtr, void* outVal) {
    Entry* found = 0;
    if (entries) {
        Entry* e = &entries[hash & (t->cap - 1)];
        if (e && e->next) {
            uint32_t k = *keyPtr;
            do {
                if (e->key == k) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != t->sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        FUN_140c98f90(outVal, &found->val);
    }
    return ok;
}
}   // namespace f4m_140c947f0

// @f4 0x140c948c0
namespace f4m_140c948c0 {
struct Found_140c948c0 {
    void* unk00;
    void* unk08;
    uint32_t unk10;
    uint32_t key;      
};

struct Wrapper_140c948c0 {
    Found_140c948c0* inner;
};

struct Table_140c948c0 {
    Wrapper_140c948c0** entries;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t count;
};

bool FUN_140c948c0(Table_140c948c0* table, uint32_t* key)
{
    int found = -1;
    uint32_t i = 0;
    while (i < table->count) {
        if (found != -1)
            break;
        Found_140c948c0* item = table->entries[i]->inner;
        if (item->key == *key)
            found = (int)i;
        ++i;
    }
    return found != -1;
}
}   // namespace f4m_140c948c0

// @f4 0x140c94930
namespace f4m_140c94930 {
struct BSTEventSinkMenuModeCounterChangedEvent;  // BSTEventSink<MenuModeCounterChangedEvent>

// BSTArray<BSTEventSink<MenuModeCounterChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMenuModeCounterChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<MenuModeCounterChangedEvent>*, BSTEventSink<MenuModeCounterChangedEvent>*>: tells whether two items are the same.
struct BSTEventSinkMenuModeCounterChangedEventEqualFunctor {
    bool operator()(const BSTEventSinkMenuModeCounterChangedEvent* a, const BSTEventSinkMenuModeCounterChangedEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkMenuModeCounterChangedEventPtrArray& array, BSTEventSinkMenuModeCounterChangedEvent*& key, BSTEventSinkMenuModeCounterChangedEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkMenuModeCounterChangedEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140c94930

// @f4 0x140c94990
namespace f4m_140c94990 {
struct BSTEventSinkMenuModeCounterChangedEvent;  // BSTEventSink<MenuModeCounterChangedEvent>

// BSTArray<BSTEventSink<MenuModeCounterChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMenuModeCounterChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkMenuModeCounterChangedEventPtrArray& array, BSTEventSinkMenuModeCounterChangedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkMenuModeCounterChangedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140c94990

// @f4 0x140c949f0
namespace f4m_140c949f0 {
struct FUN_140c949f0_Entry {
    uint64_t key;
    uint64_t value;
    FUN_140c949f0_Entry* next;
};

struct FUN_140c949f0_Table {
    uint32_t reserved;
    uint32_t capacity;
    uint32_t count;
    uint32_t freeCount;
    uint8_t pad[0x10];
    FUN_140c949f0_Entry* entries;
};

void FUN_141b0f450(void* pool, void* flag);
void FUN_141b0f2e0(void* pool, void* block, int alignment);

extern int DAT_1438cce00;
extern char DAT_1438cc980;

// Runs the callback on every used entry, empties the table and optionally releases its storage.
void FUN_140c949f0(FUN_140c949f0_Table* table, void (*callback)(FUN_140c949f0_Entry*, uint64_t*), bool release)
{
    FUN_140c949f0_Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->capacity;
        if (remaining) {
            do {
                --remaining;
                if (entry->next) {
                    callback(entry, &entry->value);
                    entry->next = 0;
                }
                ++entry;
            } while (remaining);
        }
        if (release) {
            FUN_140c949f0_Entry* storage = table->entries;
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, storage, 0);
            table->capacity = 0;
            table->entries = 0;
        }
    } else {
        table->capacity = 0;
    }
    table->count = table->capacity;
    table->freeCount = table->capacity;
}
}   // namespace f4m_140c949f0

// @f4 0x140c94ab0
namespace f4m_140c94ab0 {
struct Entry {
    void* field_00;
    void* payload;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

extern uint32_t DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Runs a callback on every occupied entry, clears it, and optionally frees the storage.
void FUN_140c94ab0(EntryTable* table, void (*callback)(Entry*, Entry*), bool freeStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->payload) {
                    callback(entry, entry);
                    entry->payload = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            void* memory = table->entries;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_140c94ab0

// @f4 0x140c94b70
namespace f4m_140c94b70 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void FUN_141b0f450(PoolAllocator* allocator, int* state);
void FUN_141b0f2e0(PoolAllocator* allocator, void* block, int flags);

void FUN_140c94b70(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_140c94b70

// @f4 0x140c94c30
namespace f4m_140c94c30 {
extern "C" void FUN_141b14580(void* alloc, void* ptr);
struct Entry {
    uint64_t key;
    uint64_t val;
    Entry* next;
};
struct Map {
    uint32_t u0;
    uint32_t cap;
    uint32_t freeCount;
    uint32_t cursor;
    uint64_t u10;
    void* alloc;
    Entry* entries;
};
typedef void (*DestroyFn)(void*, void*);
void FUN_140c94c30(Map* m, DestroyFn fn, bool freeMem) {
    Entry* e = m->entries;
    if (e) {
        uint32_t n = m->cap;
        while (n) {
            --n;
            if (e->next) {
                fn(&e->key, &e->val);
                e->next = 0;
            }
            ++e;
        }
        if (freeMem) {
            FUN_141b14580(m->alloc, m->entries);
            m->cap = 0;
            m->entries = 0;
        }
    } else {
        m->cap = 0;
    }
    m->freeCount = m->cap;
    m->cursor = m->cap;
}
}   // namespace f4m_140c94c30

// @f4 0x140c94cd0
namespace f4m_140c94cd0 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void FUN_141b0f450(PoolAllocator* allocator, int* state);
void FUN_141b0f2e0(PoolAllocator* allocator, void* block, int flags);

void FUN_140c94cd0(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_140c94cd0

// @f4 0x140c94d90
namespace f4m_140c94d90 {
// BSTScatterTableBase<BSTScatterTableTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,
//     BSTSmartPointer<ChildMarkerSet,BSTSmartPointerIntrusiveRefCount>, ...>, 8>::KillTable
// src: PDB 1.10.155

// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,...>, BSTSmartPointer<ChildMarkerSet,...>,
//     BSTScatterTableDefaultKVStorage> // src: PDB 1.10.155
struct KillTableEntry
{
    uint32_t     key;      // +0: BSPointerHandle stores as 32-bit handle
    void        *value;    // +8: BSTSmartPointer pPtr
    KillTableEntry *pNext; // +0x10
};

// The scatter table base for this instantiation. // src: PDB 1.10.155
struct KillTableScatterTable
{
    char                   pad_0;    // +0
    unsigned int           uiSize;   // +4
    unsigned int           uiFree;   // +8
    unsigned int           uiLastFree; // +0xC
    char                   pad_10[0x10]; // +0x10
    KillTableEntry        *pTable;  // +0x20
};

typedef void (__fastcall *KillTableFunctor)(uint32_t *key, void *const *value);

// MemoryManager globals // src: PDB 1.10.155
extern unsigned char DAT_1438cc980[]; // MemoryManager::Instance
extern unsigned      DAT_1438cce00;   // MemoryManager::Instance::uiinitFence

void __fastcall FUN_140c2c9e0(void *pObj); // ChildMarkerSet destructor // src: PDB 1.10.155
void __fastcall FUN_141b0f2e0(unsigned char *pInstance, void *pMemory, bool aFree); // MemoryManager::Deallocate // src: PDB 1.10.155
void __fastcall FUN_141b0f450(unsigned char *pInstance, void *pInitFence); // MemoryManager::UpdateInitState // src: PDB 1.10.155

void __fastcall FUN_140c94d90(KillTableScatterTable *pThis, KillTableFunctor functor, bool abFreeMemory)
{
    KillTableEntry *pTable = pThis->pTable;
    if (pTable != nullptr)
    {
        unsigned int i = pThis->uiSize;
        for (; i != 0; ++pTable)
        {
            --i;
            if (pTable->pNext != nullptr)
            {
                uint32_t key = pTable->key;
                functor(&key, &pTable->value);
                void *pPtr = pTable->value;
                pTable->pNext = nullptr;
                if (pPtr != nullptr && _InterlockedDecrement((long *)pPtr) == 0)
                {
                    FUN_140c2c9e0((char *)pPtr + 0x10);
                    if (DAT_1438cce00 != 2)
                    {
                        FUN_141b0f450(DAT_1438cc980, (char *)&DAT_1438cce00);
                    }
                    FUN_141b0f2e0(DAT_1438cc980, pPtr, false);
                }
            }
        }
        if (abFreeMemory)
        {
            KillTableEntry *pOldTable = pThis->pTable;
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450(DAT_1438cc980, (char *)&DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, pOldTable, false);
            pThis->uiSize = 0;
            pThis->pTable = nullptr;
        }
    }
    else
    {
        pThis->uiSize = 0;
    }
    unsigned int uiSize = pThis->uiSize;
    pThis->uiFree = uiSize;
    pThis->uiLastFree = uiSize;
}
}   // namespace f4m_140c94d90

// @f4 0x140c94ea0
namespace f4m_140c94ea0 {
extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_141b0f450(void* heap, void* initState);
void FUN_141ac8a60(int* handle, uint16_t timeout);

struct Counted {
    int refCount;
    int handle;
};

struct Entry {
    uint32_t key;
    uint32_t pad04;
    Counted* value;
    uint64_t used;
};

typedef void (*EntryCallback)(uint32_t* key, Counted** value);

struct Table {
    uint32_t pad00;
    uint32_t count;
    uint32_t savedCount;
    uint32_t savedCount2;
    uint8_t pad10[0x10];
    Entry* entries;
};

uint32_t FUN_140c94ea0(Table* t, EntryCallback callback, bool freeStorage)
{
    Entry* e = t->entries;
    if (e) {
        uint32_t n = t->count;
        if (n) {
            do {
                --n;
                if (e->used) {
                    uint32_t key = e->key;
                    callback(&key, &e->value);
                    Counted* obj = e->value;
                    e->used = 0;
                    if (obj) {
                        if (_InterlockedDecrement((long*)&obj->refCount) == 0) {
                            if (obj->handle != -1)
                                FUN_141ac8a60(&obj->handle, 500);
                            if (DAT_1438cce00 != 2)
                                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                            DAT_1438cc980.Deallocate(obj, false);
                        }
                    }
                }
                ++e;
            } while (n);
        }
        if (freeStorage) {
            Entry* block = t->entries;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(block, false);
            t->count = 0;
            t->entries = 0;
        }
    } else {
        t->count = 0;
    }
    uint32_t c = t->count;
    t->savedCount = c;
    t->savedCount2 = c;
    return c;
}
}   // namespace f4m_140c94ea0

// @f4 0x140c94fc0
namespace f4m_140c94fc0 {
struct Entry {
    void* field_00;
    void* payload;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

extern uint32_t DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Runs a callback on every occupied entry, clears it, and optionally frees the storage.
void FUN_140c94fc0(EntryTable* table, void (*callback)(Entry*, Entry*), bool freeStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->payload) {
                    callback(entry, entry);
                    entry->payload = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            void* memory = table->entries;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_140c94fc0
