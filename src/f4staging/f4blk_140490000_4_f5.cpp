// src/f4staging/f4blk_140490000_4_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSimpleList.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "TESForm.h"
#include <math.h>

// @f4 0x140494440
namespace f4m_140494440 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;

class AutoMemContext {
public:
    AutoMemContext(uint32_t context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~AutoMemContext() { DAT_146a8c9c0 = previous; }

    uint32_t previous;
};

template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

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

// @f4-second-body 0x140499e50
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
    void SetAt(const K& key, const V& value) { table.SetAt(key, value); }
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

class TESBoundObject;
class TESObjectCELL;

template <unsigned int T_BITS, unsigned int T_AGE_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() {}

    unsigned int iHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) : kHandle(other.kHandle) {}

    Handle kHandle;
};

struct OBJ_REFR {
    NiPoint3 Angle;
    float fAnglePad;
    NiPoint3 Location;
    float fLocationPad;
    TESBoundObject* pObjectReference;
};

class TESObjectREFR : public TESForm {
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();
    const NiPoint3& GetMultiBoundHalfExtent();
    TESBoundObject* GetObjectReference() const { return data.pObjectReference; }
    const NiPoint3& GetLocation() const { return data.Location; }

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
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    OBJ_REFR data;
};

class MultiBoundMarkerData {
public:
    static bool MultiBoundIntersectsCell(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef, int aiX, int aiY);
};

extern TESBoundObject* DAT_1459d6ef0;
extern TESBoundObject* DAT_1459d6f00;

class RefList : public BSSimpleList<TESObjectREFR*> {
public:
    RefList()
    {
        m_item = 0;
        m_pkNext = 0;
    }
    explicit RefList(TESObjectREFR* const& item)
    {
        m_item = item;
        m_pkNext = 0;
    }

    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    __forceinline void AddHead(TESObjectREFR* item)
    {
        if (m_item) {
            RefList* node = new RefList(m_item);
            node->m_pkNext = m_pkNext;
            m_pkNext = node;
            m_item = item;
        } else {
            m_item = item;
        }
    }
};

inline int Floor(float value)
{
    float whole = static_cast<float>(static_cast<int>(value));
    if (value - whole >= 0.0f)
        return static_cast<int>(whole);
    whole -= 1.0f;
    return static_cast<int>(whole);
}

class TESWorldSpace : public TESForm {
public:
    void AddMultiBoundRef(TESObjectREFR* apRef);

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
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    BSTHashMap<unsigned int, BSSimpleList<TESObjectREFR*>*, BSTDefaultScatterTable> OverlappedMultiboundMap;
};

// src: PC_PDB_2019 0x140494440
void TESWorldSpace::AddMultiBoundRef(TESObjectREFR* apRef)
{
    AutoMemContext context(0x68);

    if (apRef && (apRef->GetObjectReference() == DAT_1459d6ef0 || apRef->GetObjectReference() == DAT_1459d6f00)) {
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef = apRef->GetHandle();
        const NiPoint3& halfextent = apRef->GetMultiBoundHalfExtent();
        float fradius = sqrtf(halfextent.x * halfextent.x + halfextent.y * halfextent.y + halfextent.z * halfextent.z);
        const NiPoint3& location = apRef->GetLocation();

        short sminx = static_cast<short>(Floor(location.x - fradius) >> 12);
        short sminy = static_cast<short>(Floor(location.y - fradius) >> 12);
        short smaxx = static_cast<short>(Floor(location.x + fradius) >> 12);
        short smaxy = static_cast<short>(Floor(location.y + fradius) >> 12);
        short scellx = static_cast<short>(Floor(location.x) >> 12);
        short scelly = static_cast<short>(Floor(location.y) >> 12);

        for (short sx = sminx; sx <= smaxx; ++sx) {
            for (short sy = sminy; sy <= smaxy; ++sy) {
                if ((sx != scellx || sy != scelly) && MultiBoundMarkerData::MultiBoundIntersectsCell(ahRef, sx, sy)) {
                    unsigned int ikey = (sx << 16) | static_cast<unsigned short>(sy);
                    BSSimpleList<TESObjectREFR*>* preflist = 0;
                    if (!OverlappedMultiboundMap.GetAt(ikey, preflist) || !preflist) {
                        preflist = new RefList;
                        OverlappedMultiboundMap.SetAt(ikey, preflist);
                    }
                    static_cast<RefList*>(preflist)->AddHead(apRef);
                }
            }
        }
    }
}
}   // namespace f4m_140494440
