// src/f4staging/f4blk_140cc0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140cc81e0
namespace f4m_140cc81e0 {
void FUN_140cc8090(uint32_t, uint32_t*, void*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_140cc81e0(char* arg0, void* arg1)
{
    uint32_t out1;
    uint32_t value1 = *reinterpret_cast<uint32_t*>(arg0);
    out1 = value1;
    FUN_140cc8090(0, &out1, arg1);
}
}   // namespace f4m_140cc81e0

// @f4 0x140cc8270
namespace f4m_140cc8270 {
class TESObjectREFR;

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) { this->handle = other.handle; }
    bool operator==(const BSPointerHandle& other) const { return this->handle == other.handle; }
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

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

inline unsigned int HashKey(unsigned int key) { return key; }
inline unsigned int HashKey(const BSPointerHandle<TESObjectREFR>& key) { return key.handle; }

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, HashKey(key), 0);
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

template <class E>
class BSTScatterTableIterator {
public:
    BSTScatterTableIterator(E* apTable, uint32_t size) : entry(0), last(0)
    {
        if (apTable) {
            entry = apTable;
            last = apTable + size;
            Skip();
        }
    }
    explicit BSTScatterTableIterator(E* apEnd) : entry(apEnd), last(apEnd) {}

    bool IsValid() const { return entry >= last || !entry->IsEmpty(); }
    void Skip()
    {
        while (!IsValid())
            ++entry;
    }

    BSTScatterTableIterator& operator++()
    {
        do {
            ++entry;
        } while (entry < last && entry->IsEmpty());
        return *this;
    }
    bool operator!=(const BSTScatterTableIterator& other) const { return entry != other.entry; }
    E* operator->() const { return entry; }

    E* entry;
    E* last;
};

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

    typedef BSTScatterTableIterator<typename Kernel::Entry> iterator;

    iterator begin() const { return iterator(this->entries, this->size); }
    iterator end() const { return iterator(this->entries ? this->entries + this->size : 0); }

    template <class F>
    __forceinline void ForEach(F& functor) const
    {
        iterator it = begin();
        iterator itEnd = end();
        BSContainer::ForEachResult result = BSContainer::kContinue;
        while (it != itEnd && result == BSContainer::kContinue) {
            result = functor(it->first, it->second);
            ++it;
        }
    }

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }
    template <class F>
    __forceinline void ForEach(F& functor) const { table.ForEach(functor); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

struct RADIO_DATA {
    float fFrequency;
    float fUnk04;
    uint32_t unk08;
    bool unk0C;
};

namespace A0xa30a2e76 {
struct ReceiverSlot {
    uint8_t unk00[0x3d];
    bool synced;
};

struct RangeInfo {
    uint8_t unk00[0x38];
    float fStrength;
    bool bDetected;
};

struct ReceiverData {
    RangeInfo* FUN_140cc3b60(ObjectRefHandle ahTransRef, const RADIO_DATA& arRadioData, ObjectRefHandle ahSource, ReceiverSlot* apSlot); // UpdateRangeInfo

    BSTHashMap<ObjectRefHandle, ReceiverSlot*, BSTDefaultScatterTable> map;
};

struct TransmitterData {
    BSTHashMap<uint32_t, ReceiverSlot*, BSTDefaultScatterTable> map;
    uint32_t key;
    ObjectRefHandle hSource;
};
}

namespace {
bool SyncToTransmitter(A0xa30a2e76::ReceiverData& arNewRcvrData, A0xa30a2e76::TransmitterData& arTransData);

// the slot visitor of RadioManager (a lambda capturing by reference)
struct SlotVisitor {
    A0xa30a2e76::ReceiverData*& rpreceiver;

    BSContainer::ForEachResult FUN_140cc84c0(uint32_t auiKey, A0xa30a2e76::ReceiverSlot* apSlot) const;
    BSContainer::ForEachResult operator()(uint32_t auiKey, A0xa30a2e76::ReceiverSlot* apSlot) const { return FUN_140cc84c0(auiKey, apSlot); }
};

// the transmitter visitor of RadioManager (a lambda capturing by reference)
struct TransmitterVisitor {
    A0xa30a2e76::ReceiverData*& rpreceiver;
    float& rfMinStrength;

    BSContainer::ForEachResult FUN_140cc8270(ObjectRefHandle ahTransRef, A0xa30a2e76::TransmitterData* apTransData, const RADIO_DATA& arRadioData) const;
};

// src: PC_PDB_2019 0x140cc8270
BSContainer::ForEachResult TransmitterVisitor::FUN_140cc8270(ObjectRefHandle ahTransRef, A0xa30a2e76::TransmitterData* apTransData, const RADIO_DATA& arRadioData) const
{
    A0xa30a2e76::ReceiverSlot* pslot = 0;
    bool bsynced = rpreceiver->map.GetAt(ahTransRef, pslot) && pslot && pslot->synced;
    A0xa30a2e76::ReceiverData*& self = rpreceiver;
    A0xa30a2e76::RangeInfo* prange = self->FUN_140cc3b60(ObjectRefHandle(ahTransRef), arRadioData, apTransData->hSource, pslot);
    if (bsynced != prange->bDetected) {
        if (!bsynced) {
            SyncToTransmitter(*rpreceiver, *apTransData);
        } else {
            SlotVisitor visitor = { rpreceiver };
            apTransData->map.ForEach(visitor);
            pslot->synced = false;
        }
    }
    float fstrength = 1.0f - prange->fStrength;
    rfMinStrength = !(rfMinStrength >= fstrength) ? rfMinStrength : fstrength;
    return BSContainer::kContinue;
}

}
}   // namespace f4m_140cc8270

// @f4 0x140cc8440
namespace f4m_140cc8440 {
// src: PC_PDB_2019 0x140cc8440 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_145a6ce70[];
void FUN_140cc9280(uint8_t*, uint8_t*);
void FUN_140cd4640(uint8_t*, uint8_t*);

uint32_t FUN_140cc8440(uint8_t* a0, uint64_t a1, uint64_t a2, uint64_t a3)
{
    uint8_t* a2_in = (uint8_t*)a2;
    uint64_t l28[4];
    uint8_t h8;
    uint64_t t0;
    a2 = (uint64_t)a2_in;
    *(uint64_t*)((uint8_t*)l28) = *(uint64_t*)(a0);
    *(uint64_t*)((uint8_t*)l28 + 0x8) = (uint64_t)(uint8_t*)&h8;
    h8 = (uint8_t)0x0;
    *(uint64_t*)((uint8_t*)l28 + 0x10) = (uint64_t)(uint8_t*)&a2;
    FUN_140cc9280((a2_in + 0x8), ((uint8_t*)l28));
    t0 = a2;
    if (*(uint32_t*)((uint8_t*)t0 + 0xc) - *(uint32_t*)((uint8_t*)t0 + 0x10) == 0) {
        *(uint8_t*)((uint8_t*)(uint8_t*)a3) = (uint8_t)0x1;
        FUN_140cd4640(DAT_145a6ce70, (uint8_t*)t0);
    }
    return 1;
}
}   // namespace f4m_140cc8440

// @f4 0x140cc84c0
namespace f4m_140cc84c0 {
// A script handle: an id and two small tag bytes.  src: reasoned name
struct Handle
{
    int32_t m_iId;      // +0x00
    uint8_t m_ucKind;   // +0x04
    uint8_t m_ucFlags;  // +0x05
};

// The two handles a lookup can fill.  src: reasoned name
struct HandlePair
{
    Handle m_auHandles[2];
};

// The header of the table the lookup reads.  src: reasoned name
struct LookupMap
{
    uint32_t m_uiPad00;
    uint32_t m_uiCount;   // +0x04
    uint64_t m_uiPad08;
    void*    m_pEnd;      // +0x10
    uint64_t m_uiPad18;
    void*    m_pBuckets;  // +0x20
};

// The lookup context, whose map starts at +0x08.  src: reasoned name
struct LookupSource
{
    uint8_t   m_auGap00[0x08];
    LookupMap m_map;         // +0x08
};

// An object that carries the lookup key at +0x38.  src: reasoned name
struct KeyedObject
{
    uint8_t  m_auGap00[0x38];
    uint32_t m_uiKey;        // +0x38
};

extern "C" bool FUN_140cc9000(LookupMap* pMap, void* pBuckets, uint32_t uiHash,
                              const uint32_t* pKey, HandlePair** ppHandles);
extern "C" uint16_t FUN_14082fa80();
extern "C" bool FUN_141ac81f0(Handle* pHandle);
extern "C" bool FUN_141ac8a60(Handle* pHandle, uint16_t usKind);
extern "C" bool FUN_141ac88c0(Handle* pHandle, uint8_t ucFlags);
extern "C" void FUN_141b107a0(uint32_t* pOut, uint32_t uiKey, uint32_t uiSeed);

// Resolves the object's key and releases whatever handles the lookup returned.
// src: reasoned name
int FUN_140cc84c0(void** ppOuter, uint32_t uiUnused, LookupSource* pSource)
{
    void* pInner = *(void**)ppOuter;

    HandlePair handles = { { { -1, 0, 0 }, { -1, 0, 0 } } };

    KeyedObject* pObject = *(KeyedObject**)pInner;
    uint32_t uiKey = pObject->m_uiKey;

    LookupMap* pMap = &pSource->m_map;
    uint32_t uiHash;
    FUN_141b107a0(&uiHash, uiKey, 0);

    const uint32_t* pKey = &pObject->m_uiKey;
    HandlePair* pHandles = &handles;
    if (!FUN_140cc9000(pMap, pMap->m_pBuckets, uiHash, pKey, &pHandles))
        return 1;

    uint16_t usKind = FUN_14082fa80();

    if (FUN_141ac81f0(&handles.m_auHandles[1]))
    {
        if (usKind != 0)
            FUN_141ac8a60(&handles.m_auHandles[1], usKind);
        else
            FUN_141ac88c0(&handles.m_auHandles[1], 0);
    }

    if (FUN_141ac81f0(&handles.m_auHandles[0]))
    {
        if (usKind != 0)
            FUN_141ac8a60(&handles.m_auHandles[0], usKind);
        else
            FUN_141ac88c0(&handles.m_auHandles[0], 0);
    }

    return 1;
}
}   // namespace f4m_140cc84c0

// @f4 0x140cc8870
namespace f4m_140cc8870 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140cc8870(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140cc8870

// @f4 0x140cc88f0
namespace f4m_140cc88f0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140cc88f0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140cc88f0

// @f4 0x140cc8970
namespace f4m_140cc8970 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140cc8970(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140cc8970

// @f4 0x140cc8a00
namespace f4m_140cc8a00 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140cc8a00(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140cc8a00

// @f4 0x140cc8a20
namespace f4m_140cc8a20 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* apManager, void* apArg);

bool FUN_140cc8a20(void* apArg)
{
	FUN_140004050(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140cc8a20

// @f4 0x140cc8a70
namespace f4m_140cc8a70 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140cc8a70(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140cc8a70

// @f4 0x140cc8ac0
namespace f4m_140cc8ac0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140cc8ac0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140cc8ac0

// @f4 0x140cc8b40
namespace f4m_140cc8b40 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140cc8b40(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140cc8b40

// @f4 0x140cc8b90
namespace f4m_140cc8b90 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140cc8b90(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140cc8b90

// @f4 0x140cc8d40
namespace f4m_140cc8d40 {
// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void FUN_141b107a0(Handle* handle, uint32_t id, int flags);

// The handle for the id.
uint32_t FUN_140cc8d40(const uint32_t* id, int flags)
{
    Handle handle;
    FUN_141b107a0(&handle, *id, flags);
    return handle.value;
}
}   // namespace f4m_140cc8d40

// @f4 0x140cc8d60
namespace f4m_140cc8d60 {
void FUN_141b107a0(int* apOut, int aiA, int aiB);

int FUN_140cc8d60(int* apThis, int aiValue, void* apUnused)
{
	int iResult;
	FUN_141b107a0(&iResult, *apThis, aiValue);
	return iResult;
}
}   // namespace f4m_140cc8d60

// @f4 0x140cc8e60
namespace f4m_140cc8e60 {
struct ScatterTableEntry140cc8e60
{
    uint32_t key;
    uint64_t value;
    ScatterTableEntry140cc8e60* next;
};

struct ScatterTable140cc8e60
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry140cc8e60* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, hands the value out, unlinks it)
bool ScatterTable_Remove_140cc8e60(ScatterTable140cc8e60* table, ScatterTableEntry140cc8e60* entries, uint32_t hash, const uint32_t* key, uint64_t** value)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry140cc8e60* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry140cc8e60* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    **value = entry->value;
                    ScatterTableEntry140cc8e60* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_140cc8e60

// @f4 0x140cc8f30
namespace f4m_140cc8f30 {
struct ScatterTableEntry140cc8f30
{
    uint32_t key;
    uint64_t value;
    ScatterTableEntry140cc8f30* next;
};

struct ScatterTable140cc8f30
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry140cc8f30* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, hands the value out, unlinks it)
bool ScatterTable_Remove_140cc8f30(ScatterTable140cc8f30* table, ScatterTableEntry140cc8f30* entries, uint32_t hash, const uint32_t* key, uint64_t** value)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry140cc8f30* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry140cc8f30* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    **value = entry->value;
                    ScatterTableEntry140cc8f30* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_140cc8f30
