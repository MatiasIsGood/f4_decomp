// src/f4staging/f4blk_140490000_5_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "TESForm.h"
#include <new>
#include "NiPointer.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <string.h>

// @f4 0x1404951e0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1404951e0 {
#define BSTARRAY_SPECIAL_MEMBERS

extern __declspec(thread) unsigned int DAT_146a8c9c0;

class AutoMemContext {
public:
    AutoMemContext(uint32_t context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~AutoMemContext() { DAT_146a8c9c0 = previous; }

    uint32_t previous;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

template <class T>
class NiPointer {
public:
    T* m_pObject;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() {}

    template <class U>
    uint32_t Add(U item);
};

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        entry.first = key;
        entry.second = value;
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        if (entry) {
            value = entry->second;
            return true;
        }
        return false;
    }

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x140499fc0
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor)
{
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (entry->IsEmpty()) {
            entry->Construct(key, value, sentinel);
            --freeCount;
            return true;
        }

        Entry* current = entry;
        do {
            if (Traits::Hasher::Equal(current->GetKey(), key)) {
                functor(current->GetValue());
                current->GetValue() = value;
                return true;
            }
            current = current->GetNext();
        } while (current != sentinel);

        Entry* fresh = GetNewEntry();
        if (fresh) {
            Entry* home = GetEntry(table, Traits::Hasher::Hash(entry->GetKey()));
            if (entry == home) {
                fresh->Construct(key, value, entry->GetNext());
                entry->SetNext(fresh);
            } else {
                while (home->GetNext() != entry)
                    home = home->GetNext();
                fresh->Relocate(*entry);
                home->SetNext(fresh);
                entry->Construct(key, value, sentinel);
            }
            return true;
        }
        return false;
    }
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

__declspec(align(16)) class NiPoint3A : public NiPoint3 {
};

class OBJ_REFR {
public:
    NiPoint3A Angle;
    NiPoint3A Location;
};

class TESObjectREFR : public TESForm {
public:
    bool IsTemporary() const { return (iFormFlags >> 14) & 1; }
    const NiPoint3& GetLocation() const { return data.Location; }

    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    class TESObjectCELL* pParentCell;
    OBJ_REFR data;
};

class TESWorldSpace {
public:
    typedef BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator> PersistentRefArray;

    static bool IsFixedRef(TESObjectREFR* apRef);
    static int GetKeyForWorldCoord(const NiPoint3& arLocation);
    void AddToPersistentRefData(TESObjectREFR* apRef);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    class TESObjectCELL* pPersistentCell;
    class BGSTerrainManager* pTerrainManager;
    class TESClimate* pClimate;
    uint8_t cFlags;
    uint16_t sParentUseFlags;
    uint8_t cWorldFlags;
    int16_t FixedCenterX;
    int16_t FixedCenterY;
    BSTHashMap<unsigned int, PersistentRefArray*, BSTDefaultScatterTable> FixedPersistentRefMap;
    PersistentRefArray MobilePersistentRefs;
};

extern BSSpinLock DAT_1459d97e0;

// src: PC_PDB_2019 0x1404951e0
void TESWorldSpace::AddToPersistentRefData(TESObjectREFR* apRef)
{
    AutoMemContext context(0x68);

    if (apRef && !apRef->IsTemporary()) {
        DAT_1459d97e0.Lock();
        if (!IsFixedRef(apRef)) {
            MobilePersistentRefs.Add(apRef);
        } else {
            unsigned int ikey = GetKeyForWorldCoord(apRef->GetLocation());
            PersistentRefArray* prefarray;
            if (!FixedPersistentRefMap.GetAt(ikey, prefarray) || !prefarray) {
                prefarray = new PersistentRefArray;
                FixedPersistentRefMap.table.SetAt(ikey, prefarray);
            }
            prefarray->Add(apRef);
        }
        DAT_1459d97e0.Unlock();
    }
}
}   // namespace f4m_1404951e0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140495b00
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140495b00 {
#define BSTARRAY_SPECIAL_MEMBERS

template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    unsigned int DecRefCount()
    {
        unsigned int count = _InterlockedDecrement(&refCount);
        if (!(count & 0x3ff))
            DeleteThis();
        return count;
    }

    long refCount;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray();

    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }

    // Q14: the engine inlines these container members into this function; this stand-in class is smaller than the
    // engine's, so the inlining is requested by hand here and on the three members marked the same way below.
    __forceinline void RemoveFast(uint32_t index, uint32_t count)
    {
        uint32_t tail = size - index - count;
        uint32_t moved = tail < count ? tail : count;
        for (uint32_t i = 0; i < count; ++i)
            static_cast<T*>(this->data)[index + i].~T();
        MoveItems(this->data, index, size - moved, moved, sizeof(T));
        size -= count;
    }
};

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        entry.first = key;
        entry.second = value;
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    ~BSTScatterTableEntry() { next = 0; }
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        if (entry) {
            value = entry->second;
            return true;
        }
        return false;
    }

    struct AlwaysMatchFunctor {
        bool operator()(const Value&) const { return true; }
    };

    template <class F>
    __forceinline bool ConditionalRemoveAt(Entry* table, unsigned int hash, const Key& key, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::ConditionalRemoveAt(Entry* table, unsigned int hash, const Key& key, F& functor)
{
    bool removed = false;
    if (!table)
        return removed;
    Entry* entry = GetEntry(table, hash);
    if (entry->IsEmpty())
        return removed;
    Entry* previous = 0;
    do {
        if (Traits::Hasher::Equal(entry->GetKey(), key)) {
            if (!functor(entry->GetValue()))
                break;
            Entry* next = entry->GetNext();
            if (next == sentinel) {
                if (previous)
                    previous->SetNext(sentinel);
                entry->SetNext(0);
            } else {
                entry->~Entry();
                entry->Relocate(*next);
                next->~Entry();
            }
            ++freeCount;
            removed = true;
            break;
        }
        previous = entry;
        entry = entry->GetNext();
    } while (entry != sentinel);
    return removed;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    __forceinline bool RemoveAt(const typename Kernel::Key& key)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::AlwaysMatchFunctor functor;
        return Kernel::ConditionalRemoveAt(this->entries, hash, key, functor);
    }

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }
    __forceinline bool RemoveAt(const K& key) { return table.RemoveAt(key); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

class TESObjectCELL;

struct OBJ_REFR {
    NiPoint3 Angle;
    float fAnglePad;
    NiPoint3 Location;
    float fLocationPad;
    void* pObjectReference;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    virtual void unk250();
    virtual void unk258();
    virtual void unk260();
    virtual void unk268();
    virtual void unk270();
    virtual void unk278();
    virtual void unk280();
    virtual void unk288();
    virtual void unk290();
    virtual void unk298();
    virtual void unk2A0();
    virtual bool unk2A8();

    TESObjectCELL* GetParentCell() const { return pParentCell; }

    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
};

class TESObjectCELL : public TESForm {
public:
    void GetDataXandY(int& aiX, int& aiY) const;
    void AddReference(TESObjectREFR* apRef, bool abSkipAttach);
    bool IsPointInCellExterior(const NiPoint3& arPoint);
    bool GetFlag13() const { return (iFormFlags >> 13) & 1; }
};

extern BSSpinLock DAT_1459d97e0;

class TESWorldSpace : public TESForm {
public:
    typedef BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator> RefArray;

    void AssignPersistentRefsToCell(TESObjectCELL* apCell);

    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    BSTHashMap<unsigned int, RefArray*, BSTDefaultScatterTable> FixedPersistentRefMap;
    RefArray MobilePersistentRefs;
};

// src: PC_PDB_2019 0x140495b00
void TESWorldSpace::AssignPersistentRefsToCell(TESObjectCELL* apCell)
{
    if (apCell) {
        BSAutoLock<BSSpinLock> lock(DAT_1459d97e0);

        int icellx;
        int icelly;
        apCell->GetDataXandY(icellx, icelly);
        unsigned int uikey = ((short)icellx << 16) | (unsigned short)icelly;

        RefArray* prefarray = 0;
        if (!FixedPersistentRefMap.GetAt(uikey, prefarray) || !prefarray)
            goto mobile_walk;   // Q14: with the block under a positive test the fixed-array part is laid out differently
        {
            unsigned int count = prefarray->size;
            for (unsigned int i = 0; i < count; ++i) {
                NiPointer<TESObjectREFR> spref((*prefarray)[i]);
                if (spref) {
                    if (!spref->unk2A8()) {
                        TESObjectCELL* pcell = spref->GetParentCell();
                        if ((!pcell || !pcell->GetFlag13()) && pcell != apCell)
                            apCell->AddReference(spref, false);
                    }
                } else {
                    prefarray->RemoveFast(i, 1);
                    --i;
                    --count;
                }
            }
            if (!prefarray->size) {
                delete prefarray;
                FixedPersistentRefMap.RemoveAt(uikey);
            }
        }
    mobile_walk:

        unsigned int count = MobilePersistentRefs.size;
        for (unsigned int i = 0; i < count; ++i) {
            NiPointer<TESObjectREFR> spref(MobilePersistentRefs[i]);
            if (spref) {
                TESObjectCELL* pcell = spref->GetParentCell();
                bool btemp = pcell ? pcell->GetFlag13() : false;
                if (pcell != apCell && !btemp && !spref->unk2A8() && apCell->IsPointInCellExterior(spref->data.Location))
                    apCell->AddReference(spref, false);
            } else {
                MobilePersistentRefs.RemoveFast(i, 1);
                --i;
                --count;
            }
        }
    }
}
}   // namespace f4m_140495b00
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
