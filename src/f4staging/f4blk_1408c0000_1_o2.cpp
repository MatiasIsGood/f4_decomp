// src/f4staging/f4blk_1408c0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1408c1790
namespace f4m_1408c1790 {
template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned __int64 value, unsigned int seed);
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
        BSCRC32::GenerateCRC(hash, *reinterpret_cast<const unsigned __int64*>(&key), 0);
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
        bool found = entry != 0;
        if (found)
            value = entry->second;
        return found;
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

// @f4-second-body 0x1408c2b90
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

extern uint32_t DAT_1438cce04;

class TESForm {
public:
    virtual ~TESForm();
    static TESForm* GetFormByNumericID(uint32_t auiFormID);
    uint8_t unk08[0x18];
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    bool IsHandleValid() const { return (m_uiRefCount & 0x3ff) != 0; }
    uint32_t GetHandleIndex() const { return m_uiRefCount >> 11; }
    uint32_t m_uiRefCount;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {};

struct HandleEntry {
    uint32_t m_flags;
    BSHandleRefObject* m_pointer;
};
extern HandleEntry DAT_1438cd030[];

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t m_handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    BSPointerHandle() { m_handle.m_handle = DAT_1438cce04; }
    BSPointerHandle(const BSPointerHandle& other) : m_handle(other.m_handle) {}
    BSPointerHandle& operator=(const BSPointerHandle& other) { m_handle = other.m_handle; return *this; }
    bool IsValid() const {
        const uint32_t index = m_handle.m_handle & 0x1fffff;
        const HandleEntry& entry = DAT_1438cd030[index];
        if ((entry.m_flags & 0x4000000) && !((entry.m_flags ^ m_handle.m_handle) & 0x3e00000))
            return entry.m_pointer->GetHandleIndex() == index;
        return false;
    }
    Handle m_handle;
};

class HandleManager;
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T> CreateHandle(T* apPointer);
    static BSPointerHandle<T> GetHandle(T* apPointer) {
        if (!apPointer || apPointer->IsHandleValid())
            return CreateHandle(apPointer);
        return BSPointerHandle<T>();
    }
};

typedef BSPointerHandle<Actor> ActorHandle;

class BGSLoadGameBuffer {
public:
    uint32_t LoadVariableSizedValue();
    bool LoadFormID(uint32_t& arFormID);
    void LoadDataEndian(void* apData, uint32_t auiSize, uint32_t auiElementSize);
};

inline ActorHandle LoadActorHandle(BGSLoadGameBuffer* apBuffer)
{
    uint32_t uiformID = 0;
    apBuffer->LoadFormID(uiformID);
    Actor* pactor = dynamic_cast<Actor*>(TESForm::GetFormByNumericID(uiformID));
    return BSPointerHandleManagerInterface<Actor, HandleManager>::GetHandle(pactor);
}

class CombatPosition {
public:
    float fX;
    float fY;
    float fZ;
    float fTime;
};

class CombatPositionMap {
public:
    class Key {
    public:
        Key() : uiIndex(0) {}
        bool operator==(const Key& o) const { return hActor.m_handle.m_handle == o.hActor.m_handle.m_handle && uiIndex == o.uiIndex; }
        ActorHandle hActor;
        uint32_t uiIndex;
    };

    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    uint64_t unk00;
    BSTHashMap<Key, CombatPosition, BSTDefaultScatterTable> Map;
    uint64_t Lock;
};

// src: PC_PDB_2019 0x1408c1790
void CombatPositionMap::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    uint32_t uicount = apLoadGameBuffer->LoadVariableSizedValue();
    for (uint32_t i = 0; i < uicount; ++i) {
        Key positionKey;
        positionKey.hActor = LoadActorHandle(apLoadGameBuffer);
        apLoadGameBuffer->LoadDataEndian(&positionKey.uiIndex, sizeof(positionKey.uiIndex), sizeof(positionKey.uiIndex));
        CombatPosition position;
        apLoadGameBuffer->LoadDataEndian(&position.fX, sizeof(float) * 3, sizeof(float));
        apLoadGameBuffer->LoadDataEndian(&position.fTime, sizeof(position.fTime), sizeof(position.fTime));
        if (positionKey.hActor.IsValid())
            Map.SetAt(positionKey, position);
    }
}
}   // namespace f4m_1408c1790

// @f4 0x1408c1a30
namespace f4m_1408c1a30 {
extern float DAT_142c4b1a0;  // the scale

float FUN_140d86590(void* object);  // the measured value

// src: reasoned name (the first parameter is the unused owner). Returns the object's value scaled by DAT_142c4b1a0.
float FUN_1408c1a30(void* owner, void* object)
{
    return FUN_140d86590(object) * DAT_142c4b1a0;
}
}   // namespace f4m_1408c1a30

// @f4 0x1408c1c80
namespace f4m_1408c1c80 {
extern float DAT_143720168;
extern "C" float FUN_140d864d0(void* target);

float FUN_1408c1c80(void*, void* target)
{
    float value = FUN_140d864d0(target);
    return DAT_143720168 + value;
}
}   // namespace f4m_1408c1c80

// @f4 0x1408c1cd0
namespace f4m_1408c1cd0 {
uint8_t FUN_140dff960(void*, void*);

bool FUN_1408c1cd0(void*, void* object, void* object2)
{
    if (object2 != 0) {
        if (object2 != object) {
            if (FUN_140dff960(object, object2) == 0) {
                return true;
            }
        }
    }
    return false;
}
}   // namespace f4m_1408c1cd0
