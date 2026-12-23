// src/f4staging/f4blk_1402e0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <intrin.h>
#include <string.h>
#include "BSSpinLock.h"
#include <new>
#include "TESForm.h"

// @f4 0x1402e4030
namespace f4m_1402e4030 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSAddonNode factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSAddonNodeFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x61);
}
}   // namespace f4m_1402e4030

// @f4 0x1402e4040
namespace f4m_1402e4040 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1402e4040(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1402e4040

// @f4 0x1402e4050
namespace f4m_1402e4050 {
// An object with a 16-bit field at offset 0xC0.
struct Object1402e4050 {
    uint8_t unk000[0xC0];
    uint16_t unkC0;

    uint16_t FUN_1402e4050();
};

// Returns the 16-bit field at 0xC0.
uint16_t Object1402e4050::FUN_1402e4050()
{
    return unkC0;
}
}   // namespace f4m_1402e4050

// @f4 0x1402e4060
namespace f4m_1402e4060 {
// A global singleton pointer.
extern void* DAT_14609a030;

// Returns the singleton stored at DAT_14609a030.
void* FUN_1402e4060()
{
    return DAT_14609a030;
}
}   // namespace f4m_1402e4060

// @f4 0x1402e4070
namespace f4m_1402e4070 {
// BSTScatterTableEntry<BGSAddonNodeSoundHandleExtra*, BSTSmartPointer<`anonymous_namespace'::AddonLoopingSoundEntry,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BGSAddonNodeSoundHandleExtraBSTSmartPointerAnonymous_namespace_AddonLoopingSoundEntryBSTSmartPointerIntrusiveRefCountEntry {
    void* key;
    void* value;
    BGSAddonNodeSoundHandleExtraBSTSmartPointerAnonymous_namespace_AddonLoopingSoundEntryBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys BGSAddonNodeSoundHandleExtra* and values BSTSmartPointer<`anonymous_namespace'::AddonLoopingSoundEntry,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct BGSAddonNodeSoundHandleExtraBSTSmartPointerAnonymous_namespace_AddonLoopingSoundEntryBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BGSAddonNodeSoundHandleExtraBSTSmartPointerAnonymous_namespace_AddonLoopingSoundEntryBSTSmartPointerIntrusiveRefCountEntry* FUN_1402e4070(BGSAddonNodeSoundHandleExtraBSTSmartPointerAnonymous_namespace_AddonLoopingSoundEntryBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BGSAddonNodeSoundHandleExtraBSTSmartPointerAnonymous_namespace_AddonLoopingSoundEntryBSTSmartPointerIntrusiveRefCountEntry* BGSAddonNodeSoundHandleExtraBSTSmartPointerAnonymous_namespace_AddonLoopingSoundEntryBSTSmartPointerIntrusiveRefCountEntryKernel::FUN_1402e4070(BGSAddonNodeSoundHandleExtraBSTSmartPointerAnonymous_namespace_AddonLoopingSoundEntryBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    BGSAddonNodeSoundHandleExtraBSTSmartPointerAnonymous_namespace_AddonLoopingSoundEntryBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_1402e4070

// @f4 0x1402e40d0
namespace f4m_1402e40d0 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSAddonNode factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSAddonNodeFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x6);
}
}   // namespace f4m_1402e40d0

// @f4 0x1402e40e0
namespace f4m_1402e40e0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1402e40e0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1402e40e0

// @f4 0x1402e40f0
namespace f4m_1402e40f0 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: BGSAddonNode factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetBGSAddonNodeFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x29);
}
}   // namespace f4m_1402e40f0

// @f4 0x1402e4100
namespace f4m_1402e4100 {
// addr: 0x140cd2190
// src: reasoned name

struct Node140cd2190 {
    char pad[0x10];
    void* field10;
};

Node140cd2190* FUN_1402e4100(Node140cd2190* cur, Node140cd2190* end)
{
    auto keepGoing = [](Node140cd2190* c, Node140cd2190* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(cur, end))
        cur = (Node140cd2190*)((char*)cur + 0x18);
    return cur;
}
}   // namespace f4m_1402e4100

// @f4 0x1402e4120
namespace f4m_1402e4120 {
// Returns the first field of the object it is given.
void* FUN_1402e4120(void* const* object)
{
    return *object;
}
}   // namespace f4m_1402e4120

// @f4 0x1402e4130
namespace f4m_1402e4130 {
struct NiRTTI;
extern const NiRTTI DAT_1458e2e98;

class BGSAddonNodeSoundHandleExtra {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BGSAddonNodeSoundHandleExtra::GetRTTI() const
{
    return &DAT_1458e2e98;
}
}   // namespace f4m_1402e4130

// @f4 0x1402e4140
namespace f4m_1402e4140 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void FUN_141b10830(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t FUN_1402e4140(Context* context, Key** key)
{
    Handle handle;
    FUN_141b10830(&handle, *key, 0);
    return handle.value;
}
}   // namespace f4m_1402e4140

// @f4 0x1402e41b0
namespace f4m_1402e41b0 {
// Reserve the first block through the allocator functor.
bool FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray1402e41b0 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool FUN_1402e41b0(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray1402e41b0::FUN_1402e41b0(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return FUN_141b10d50(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_1402e41b0

// @f4 0x1402e41f0
namespace f4m_1402e41f0 {
struct DispatchView1402e41f0 { const void* dispatch; void* receiver; };
extern const char DAT_142c49db8[];
void FUN_141b10d50(void* storage, const DispatchView1402e41f0* view, uint32_t index, uint32_t width);

void FUN_1402e41f0(void* self, uint32_t index)
{
    DispatchView1402e41f0 view = { DAT_142c49db8, self };
    FUN_141b10d50(static_cast<unsigned char*>(self) + 0x18, &view, index, 0x10);
}
}   // namespace f4m_1402e41f0

// @f4 0x1402e4250
namespace f4m_1402e4250 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_1402e4250()
{
}
}   // namespace f4m_1402e4250

// @f4 0x1402e4270
namespace f4m_1402e4270 {
struct HashEntry
{
    unsigned long long key;     // 00
    unsigned long long value;   // 08
    HashEntry* next;            // 10
};

struct HashTableHeader_1402e4270
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool FUN_1402e4270(HashTableHeader_1402e4270* table, HashEntry* entries, unsigned int hash, const unsigned long long* key)
{
    HashEntry* found = 0;
    if (entries) {
        HashEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry) {
                    break;
                }
            } while (entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace f4m_1402e4270

// @f4 0x1402e42e0
namespace f4m_1402e42e0 {
// src: PDB 1.10.155
struct BGSAddonNodeSoundHandleExtra;

// One bucket of the open-addressed scatter table; the chain link lives at 0x10.
struct ScatterTableEntry
{
    BGSAddonNodeSoundHandleExtra* Key;  // 0x00
    void* pValue;                       // 0x08
    ScatterTableEntry* pNext;           // 0x10
};

// src: PDB 1.10.155 (BSTScatterTableKernel layout)
struct ScatterTable
{
    unsigned int uiGap0;                // 0x00
    unsigned int uiSize;                // 0x04
    unsigned int uiFree;                // 0x08
    unsigned int uiLastFree;            // 0x0c
    ScatterTableEntry* pTerminator;     // 0x10
    unsigned __int64 uiGap18;           // 0x18
    ScatterTableEntry* pTable;          // 0x20
};

extern void FUN_141b10830(unsigned int* aResult, unsigned __int64 aData, unsigned int aSeed);

// src: PDB 1.10.155
bool FUN_1402e42e0(ScatterTable* this_, BGSAddonNodeSoundHandleExtra* const& aKey)
{
    unsigned int hash;
    FUN_141b10830(&hash, (unsigned __int64)aKey, 0);

    ScatterTableEntry* found = nullptr;
    ScatterTableEntry* table = this_->pTable;
    if (table != nullptr)
    {
        ScatterTableEntry* entry = &table[hash & (this_->uiSize - 1)];
        if (entry != nullptr && entry->pNext != nullptr)
        {
            do
            {
                if (entry->Key == aKey)
                {
                    found = entry;
                    break;
                }
                entry = entry->pNext;
                if (entry == nullptr)
                {
                    break;
                }
            } while (entry != this_->pTerminator);
        }
    }
    return found ? true : false;
}
}   // namespace f4m_1402e42e0

// @f4 0x1402e43f0
namespace f4m_1402e43f0 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void FUN_141b0f2e0(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// src: reasoned
struct SecondaryFormPairMapTag;

// BSTScatterTable  // src: modding community
template <typename Key, typename Value, typename Tag>
struct BSTScatterTable {
    // src: reasoned
    struct Entry {
        Key key;
        Value value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const Entry* sentinel;
    uint64_t allocatorTag;
    Entry* entries;

    // src: reasoned
    void Grow();
};

// src: reasoned
typedef BSTScatterTable<uint64_t, uint64_t, SecondaryFormPairMapTag> SecondaryFormPairScatterTable;

// src: reasoned
extern "C" void FUN_1402e4630(
    SecondaryFormPairScatterTable* table,
    SecondaryFormPairScatterTable::Entry* entries,
    uint32_t hash,
    SecondaryFormPairScatterTable::Entry* sourceEntry);

// BSTScatterTable<uint64_t, uint64_t, SecondaryFormPairMapTag>::Grow  // src: reasoned
template <>
void BSTScatterTable<uint64_t, uint64_t, SecondaryFormPairMapTag>::Grow() {
    uint32_t oldCapacity = capacity;
    Entry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    Entry* newEntries = static_cast<Entry*>(
        FUN_141b0efd0(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(Entry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        Entry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        Entry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                FUN_141b10830(&hash, entry->key, 0);
                FUN_1402e4630(this, entries, hash, entry);
            }
            ++entry;
        }
        FUN_141b0f2e0(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_1402e43f0

// @f4 0x1402e4500
namespace f4m_1402e4500 {
struct Object;
class Type1_8;

struct Object
{
	volatile long u0;
	char pad04[0x4];
	Type1_8* p8;
};

class Type1_8
{

public:
	virtual void V0();
	virtual void V1();
	volatile long u8;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_141b0f450(void*, void*);

void FUN_1402e4500(Object* apThis)
{
	if (apThis)
	{
	if (!_InterlockedDecrement(&apThis->u0))
	{
	Type1_8* v0 = apThis->p8;
	if (v0)
	{
	if (!_InterlockedDecrement(&v0->u8))
	{
	v0->V1();
	}
	}
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate(apThis, false);
	}
	}
}
}   // namespace f4m_1402e4500

// @f4 0x1402e4560
namespace f4m_1402e4560 {
// The header of a chained hash table: the bucket mask, the live entry count, the
// end-of-chain sentinel and the bucket array itself.  src: reasoned name (the
// neighbouring find, grow and remove routines use the same layout).
struct HashContainer {
    uint32_t unk00;
    uint32_t bucketMask;
    uint32_t count;
    uint32_t unk0C;
    void* chainEnd;
    uint64_t unk18;
    void* buckets;
};

// An object whose chained hash table begins eight bytes in.
struct HashContainerOwner {
    void* unk00;
    HashContainer table;
};

// A machine word of scratch whose low half receives the 32-bit bucket hash.
union HashWord {
    uint64_t word;
    uint32_t hash;
};

// Hashes a 64-bit key with the given seed into a 32-bit bucket hash.
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);

// Finds the key in the given bucket array, or inserts it, and reports whether it
// was already present.  src: reasoned name (the same table layout as the find path).
bool FUN_1402e28b0(HashContainer* table, void* buckets, uint32_t hash, const uint64_t* key,
                   uint32_t* slot);

// Reports whether the key is already stored in the owner's hash table.
bool FUN_1402e4560(HashContainerOwner* self, uint64_t* key)
{
    HashContainer* table = &self->table;
    HashWord hashWord;
    uint32_t slot;
    FUN_141b10830(&hashWord.hash, *key, 0);
    return FUN_1402e28b0(table, table->buckets, hashWord.hash, key, &slot);
}
}   // namespace f4m_1402e4560

// @f4 0x1402e45b0
namespace f4m_1402e45b0 {
uintptr_t FUN_1402e28b0(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t FUN_1402e45b0(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return FUN_1402e28b0(self, a, b, c, scratch);
}
}   // namespace f4m_1402e45b0

// @f4 0x1402e45d0
namespace f4m_1402e45d0 {
struct HashedNameTable
{
    void* header[4];
    void* buckets;
};

extern void FUN_141b10830(unsigned* hashOut, const char* name, int flags);
extern void FUN_1402e28b0(HashedNameTable* table, void* buckets, unsigned hash, const char** name, bool* inserted);

// src: reasoned name, twin of 0x140610a00 (hashes the string, then inserts it into the table's buckets)
void InsertHashedName_1402e45d0(HashedNameTable* table, const char** name)
{
    unsigned hash;
    FUN_141b10830(&hash, *name, 0);
    bool inserted;
    FUN_1402e28b0(table, table->buckets, hash, name, &inserted);
}
}   // namespace f4m_1402e45d0

// @f4 0x1402e4630
namespace f4m_1402e4630 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
class BSTScatterTable {
public:
    // src: modding community
    struct Entry {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    Entry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertNoGrow instantiation; exact owner unverified
    bool FUN_1402e4630(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
// src: reasoned
BSTScatterTable::Entry* FUN_1402e4070(BSTScatterTable* table, BSTScatterTable::Entry* entries);
// src: reasoned
void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::FUN_1402e4630(Entry* entries, uint32_t hash, const Entry* entry) {
    bool result = false;
    if (entries) {
        Entry* bucket = &entries[hash & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            Entry* freeSlot = FUN_1402e4070(this, entries);
            uint32_t existingHash;
            FUN_141b10830(&existingHash, bucket->key, 0);
            Entry* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(Entry), entry, sizeof(Entry));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(Entry), bucket, sizeof(Entry));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace f4m_1402e4630

// @f4 0x1402e4780
namespace f4m_1402e4780 {
struct HashMap_1402e4780
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_1402e2dd0(HashMap_1402e4780* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_1402e43f0(HashMap_1402e4780* map);

void FUN_1402e4780(HashMap_1402e4780* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1402e2dd0(map, map->entries, keyHash, key, value, &result))
        FUN_1402e43f0(map);
}
}   // namespace f4m_1402e4780

// @f4 0x1402e4880
namespace f4m_1402e4880 {
// A sixteen-byte element in the array.
struct Item16 {
    uint64_t v0;
    uint64_t v1;
};

// Container with a spin lock word ahead of the element storage.
struct Array16 {
    BSSpinLock lock;
    Item16* data;
};

// Exchanges two elements through a caller-supplied scratch buffer.
extern "C" void FUN_141b11260(void* a, void* b, void* scratch, uint32_t itemSize);

// Swaps the two elements addressed by the given indices.  src: reasoned from
// the 16-byte stride, the spin-lock container layout and the swap helper call.
void SwapElements16(Array16* self, uint32_t i, uint32_t j) {
    Item16 scratch;
    FUN_141b11260(&self->data[i], &self->data[j], &scratch, sizeof(Item16));
}
}   // namespace f4m_1402e4880

// @f4 0x1402e48c0
namespace f4m_1402e48c0 {
struct Arg;

// The helper's scratch space.  src: reasoned name
struct Scratch {
    void* value;
    void* extra;
};

void FUN_141b11260(Arg* a, Arg* b, Scratch* scratch, uint32_t count);

// Forwards both arguments with scratch space and a fixed count.
void FUN_1402e48c0(Arg* a, Arg* b)
{
    Scratch scratch;
    FUN_141b11260(a, b, &scratch, 16);
}
}   // namespace f4m_1402e48c0

// @f4 0x1402e4940
namespace f4m_1402e4940 {
// A game object loaded from the data files.  src: PC_PDB_2019 (class name); layout src: modding community
// (CommonLibF4: the form type at +1A)
class TESForm {
public:
    // src: PC_PDB_2019 (bound name)
    TESForm();
    virtual ~TESForm();
    // src: PC_PDB_2019 (bound name)
    void SetInitialized(bool initialized);
    uint8_t pad08[0x12];
    uint8_t formType;   // +1A
    uint8_t pad1B[5];
};
// A form with bounds.  src: PC_PDB_2019 (class name)
class TESBoundObject : public TESForm {
public:
    // src: PC_PDB_2019 (bound name)
    TESBoundObject();
    virtual ~TESBoundObject();
    uint8_t pad20[0x48];
};
// A form with bounds and animations.  src: PC_PDB_2019 (class name)
class TESBoundAnimObject : public TESBoundObject {
public:
    // src: PC_PDB_2019 (bound name)
    TESBoundAnimObject();
    virtual ~TESBoundAnimObject();
};
// The base of the forms' parts.  src: PC_PDB_2019 (class name)
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};
// A string from the string tables.  src: PC_PDB_2019 (class name)
class BGSLocalizedString {
public:
    // src: PC_PDB_2019 (bound name)
    BGSLocalizedString();
    ~BGSLocalizedString();
    const char* data;
};
// A form's name.  src: PC_PDB_2019 (class name and field name)
class TESFullName : public BaseFormComponent {
public:
    virtual ~TESFullName();
    BGSLocalizedString fullName;   // +08
};
// A form's model with material swaps.  src: PC_PDB_2019 (class name)
class BGSModelMaterialSwap : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSModelMaterialSwap();
    virtual ~BGSModelMaterialSwap();
    uint8_t pad08[0x38];
};
// A form that spells can target.  src: PC_PDB_2019 (class name)
class TESMagicTargetForm {
};
// A form that can be destroyed.  src: PC_PDB_2019 (class name)
class BGSDestructibleObjectForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSDestructibleObjectForm();
    virtual ~BGSDestructibleObjectForm();
    void* data;
};
// A form that opens and closes.  src: PC_PDB_2019 (class name)
class BGSOpenCloseForm {
public:
    virtual ~BGSOpenCloseForm();
};
// The keyword lookups of a form.  src: PC_PDB_2019 (class name)
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
};
// A form with keywords.  src: PC_PDB_2019 (class name)
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {
public:
    // src: PC_PDB_2019 (bound name)
    BGSKeywordForm();
    virtual ~BGSKeywordForm();
    uint8_t pad10[0x10];
};
// A form's property sheet.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class BGSPropertySheet : public BaseFormComponent {
public:
    BGSPropertySheet() : properties(0) {}
    virtual ~BGSPropertySheet();
    void* properties;   // +08
};
// A form's forced location reference type.  src: PC_PDB_2019 (class name)
class BGSForcedLocRefType : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSForcedLocRefType();
    virtual ~BGSForcedLocRefType();
    void* forcedType;
};
// A form's terminal.  src: PC_PDB_2019 (class name)
class BGSNativeTerminalForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSNativeTerminalForm();
    virtual ~BGSNativeTerminalForm();
    void* terminal;
};

// A form the navmesh can be cut by.  src: PC_PDB_2019 (class name); layout src: reasoned (one pointer, cleared)
class BGSNavmeshableObject {
public:
    BGSNavmeshableObject() : data(0) {}
    void* data;
};

// How a weapon's aim moves and recovers.  src: PC_PDB_2019 (class name, field name)
class BGSAimModel : public TESForm {
public:
    // src: PC_PDB_2019 (bound name)
    BGSAimModel();
    virtual ~BGSAimModel();
    // The aim model's values.  src: PC_PDB_2019 (struct name); field names src: modding community (CommonLibF4)
    struct Data {
        float aimModelMinConeDegrees;
        float aimModelMaxConeDegrees;
        float aimModelConeIncreasePerShot;
        float aimModelConeDecreasePerSec;
        uint32_t aimModelConeDecreaseDelayMs;
        float aimModelConeSneakMultiplier;
        float aimModelRecoilDiminishSpringForce;
        float aimModelRecoilDiminishSightsMult;
        float aimModelRecoilMaxDegPerShot;
        float aimModelRecoilMinDegPerShot;
        float aimModelRecoilHipMult;
        uint32_t aimModelRecoilShotsForRunaway;
        float aimModelRecoilArcDeg;
        float aimModelRecoilArcRotateDeg;
        float aimModelConeIronSightsMultiplier;
        float aimModelBaseStability;
        Data() : aimModelMinConeDegrees(2.0f), aimModelMaxConeDegrees(8.0f), aimModelConeIncreasePerShot(0.3f), aimModelConeDecreasePerSec(2.0f), aimModelConeDecreaseDelayMs(60), aimModelConeSneakMultiplier(0.8f), aimModelRecoilDiminishSpringForce(125.0f), aimModelRecoilDiminishSightsMult(1.0f), aimModelRecoilMaxDegPerShot(2.0f),
                 aimModelRecoilMinDegPerShot(0.25f), aimModelRecoilHipMult(1.0f), aimModelRecoilShotsForRunaway(10), aimModelRecoilArcDeg(60.0f), aimModelRecoilArcRotateDeg(0.0f), aimModelConeIronSightsMultiplier(0.0f), aimModelBaseStability(1.0f) {}
    } AimModelData;
};

BGSAimModel::BGSAimModel()
{
    formType = 0x8d;
}
}   // namespace f4m_1402e4940

// @f4 0x1402e49e0
namespace f4m_1402e49e0 {
// Table of the form's virtual functions.
extern const void* DAT_142c6e918[];

// src: PDB 1.10.155
struct TESForm
{
    void* __vftable;          // 0x00
    char pad_08[0x12];        // 0x08
    unsigned char cFormType;  // 0x1a
    char pad_1b[5];           // 0x1b
};

extern "C" void FUN_140151e30(TESForm* apForm);

// src: PDB 1.10.155
struct BGSAimModel : TESForm
{
    struct Data
    {
        float fAimModelMinConeDegrees;               // 0x00
        float fAimModelMaxConeDegrees;               // 0x04
        float fAimModelConeIncreasePerShot;          // 0x08
        float fAimModelConeDecreasePerSec;           // 0x0c
        unsigned int uAimModelConeDecreaseDelayMs;   // 0x10
        float fAimModelConeSneakMultiplier;          // 0x14
        float fAimModelRecoilDiminishSpringForce;    // 0x18
        float fAimModelRecoilDiminishSightsMult;     // 0x1c
        float fAimModelRecoilMaxDegPerShot;          // 0x20
        float fAimModelRecoilMinDegPerShot;          // 0x24
        float fAimModelRecoilHipMult;                // 0x28
        unsigned int uAimModelRecoilShotsForRunaway; // 0x2c
        float fAimModelRecoilArcDeg;                 // 0x30
        float fAimModelRecoilArcRotateDeg;           // 0x34
        float fAimModelConeIronSightsMultiplier;     // 0x38
        float fAimModelBaseStability;                // 0x3c
    };

    Data AimModelData; // 0x20

    BGSAimModel(const BGSAimModel* arCopy);
};

// Copy constructor: takes the base form, own vtable and the aim data of the source.
// src: PDB 1.10.155
BGSAimModel::BGSAimModel(const BGSAimModel* arCopy)
{
    FUN_140151e30(this);
    __vftable = (void*)DAT_142c6e918;
    AimModelData = arCopy->AimModelData;
    cFormType = 0x92;
}
}   // namespace f4m_1402e49e0

// @f4 0x1402e4a80
namespace f4m_1402e4a80 {
// The recoil arc angle and its rotation share one eight-byte slot.  // src: PDB 1.10.155
union RecoilArcPair
{
    unsigned __int64 bits;
    struct
    {
        float fAimModelRecoilArcDeg;
        float fAimModelRecoilArcRotateDeg;
    };
};

// Layout of BGSAimModel::Data.  // src: PDB 1.10.155
struct AimModelData
{
    float fAimModelMinConeDegrees;               // 0x00
    float fAimModelMaxConeDegrees;               // 0x04
    float fAimModelConeIncreasePerShot;          // 0x08
    float fAimModelConeDecreasePerSec;           // 0x0c
    unsigned int uAimModelConeDecreaseDelayMs;   // 0x10
    float fAimModelConeSneakMultiplier;          // 0x14
    float fAimModelRecoilDiminishSpringForce;    // 0x18
    float fAimModelRecoilDiminishSightsMult;     // 0x1c
    float fAimModelRecoilMaxDegPerShot;          // 0x20
    float fAimModelRecoilMinDegPerShot;          // 0x24
    float fAimModelRecoilHipMult;                // 0x28
    unsigned int uAimModelRecoilShotsForRunaway; // 0x2c
    RecoilArcPair recoilArc;                     // 0x30
    float fAimModelConeIronSightsMultiplier;     // 0x38
    float fAimModelBaseStability;                // 0x3c
};

// The TESForm base occupies the first 0x20 bytes.  // src: PDB 1.10.155
struct BGSAimModel
{
    char base[0x20];
    AimModelData AimModelData;
};

// BGSAimModel::InitializeData  // src: PDB 1.10.155
void FUN_1402e4a80(BGSAimModel* aimModel)
{
    AimModelData* data = &aimModel->AimModelData;
    if (data != nullptr)
    {
        data->fAimModelMinConeDegrees = 2.0f;
        data->fAimModelMaxConeDegrees = 8.0f;
        data->fAimModelConeIncreasePerShot = 0.3f;
        data->fAimModelConeDecreasePerSec = 2.0f;
        data->uAimModelConeDecreaseDelayMs = 60;
        memset(&data->fAimModelConeIronSightsMultiplier, 0, sizeof(float));
        data->fAimModelConeSneakMultiplier = 0.8f;
        data->fAimModelRecoilDiminishSpringForce = 125.0f;
        data->fAimModelRecoilDiminishSightsMult = 1.0f;
        data->fAimModelRecoilMaxDegPerShot = 2.0f;
        data->fAimModelRecoilMinDegPerShot = 0.25f;
        data->fAimModelRecoilHipMult = 1.0f;
        data->uAimModelRecoilShotsForRunaway = 10;
        data->recoilArc.bits = 0x42700000ull; // 60 degrees, no rotation
        data->fAimModelBaseStability = 1.0f;
    }
}
}   // namespace f4m_1402e4a80

// @f4 0x1402e4b00
namespace f4m_1402e4b00 {
// Resets an aim model form's data to the defaults its data constructor sets (cone, recoil and stability values).
// Names from the PDB (src: PDB 1.10.155): BGSAimModel with ClearData and AimModelData, BGSAimModel::Data with its
// members and its own constructor; class names also from RTTI. The types are private stand-ins until include/ has them.

// src: RTTI
class TESForm
{
public:
    virtual ~TESForm();

    uint8_t unknown008[0x18];
};

// src: RTTI; members from PDB 1.10.155
class BGSAimModel : public TESForm
{
public:
    struct Data
    {
        Data() :
            fAimModelMinConeDegrees(2.0f),
            fAimModelMaxConeDegrees(8.0f),
            fAimModelConeIncreasePerShot(0.3f),
            fAimModelConeDecreasePerSec(2.0f),
            uAimModelConeDecreaseDelayMs(60),
            fAimModelConeSneakMultiplier(0.8f),
            fAimModelRecoilDiminishSpringForce(125.0f),
            fAimModelRecoilDiminishSightsMult(1.0f),
            fAimModelRecoilMaxDegPerShot(2.0f),
            fAimModelRecoilMinDegPerShot(0.25f),
            fAimModelRecoilHipMult(1.0f),
            uAimModelRecoilShotsForRunaway(10),
            fAimModelRecoilArcDeg(60.0f),
            fAimModelRecoilArcRotateDeg(0.0f),
            fAimModelConeIronSightsMultiplier(0.0f),
            fAimModelBaseStability(1.0f)
        {
        }

        float    fAimModelMinConeDegrees;
        float    fAimModelMaxConeDegrees;
        float    fAimModelConeIncreasePerShot;
        float    fAimModelConeDecreasePerSec;
        uint32_t uAimModelConeDecreaseDelayMs;
        float    fAimModelConeSneakMultiplier;
        float    fAimModelRecoilDiminishSpringForce;
        float    fAimModelRecoilDiminishSightsMult;
        float    fAimModelRecoilMaxDegPerShot;
        float    fAimModelRecoilMinDegPerShot;
        float    fAimModelRecoilHipMult;
        uint32_t uAimModelRecoilShotsForRunaway;
        float    fAimModelRecoilArcDeg;
        float    fAimModelRecoilArcRotateDeg;
        float    fAimModelConeIronSightsMultiplier;
        float    fAimModelBaseStability;
    };

    virtual void ClearData();

    Data AimModelData;   // 20
};

void BGSAimModel::ClearData()
{
    new (&AimModelData) Data();
}
}   // namespace f4m_1402e4b00

// @f4 0x1402e4b80
namespace f4m_1402e4b80 {
enum ChunkID
{
    CHUNK_OBND = 0x444E424F,
    CHUNK_EDID = 0x44494445,
    CHUNK_VMAD = 0x44414D56,
    CHUNK_DATA = 0x41544144,
    CHUNK_OBTE = 0x4554424F,
    CHUNK_OBLT = 0x544C424F,
    CHUNK_OBML = 0x4C4D424F,
    CHUNK_MODL = 0x4C444F4D,
    CHUNK_MODT = 0x54444F4D,
    CHUNK_STCP = 0x50435453,
    CHUNK_PTRN = 0x4E525450,
    CHUNK_DNAM = 0x4D414E44,
    CHUNK_ANAM = 0x4D414E41,
    CHUNK_PNAM = 0x4D414E50,
    CHUNK_MNAM = 0x4D414E4D,
    CHUNK_CNAM = 0x4D414E43,
    CHUNK_BNAM = 0x4D414E42,
    CHUNK_FNAM = 0x4D414E46,
    CHUNK_HNAM = 0x4D414E48,
};

class TESFile
{
public:
    uint8_t FUN_1401312a0();                                      // form type of the current record
    ChunkID FUN_1401316e0();                                      // type of the current chunk
    bool NextChunk();
    void FUN_140131a50(char* buffer);                             // reads the chunk as a string
    bool FUN_1401317f0(void* buffer, uint32_t size);             // reads the current chunk

    uint8_t pad000[0x2b0];
    uint16_t m_formVersion; // 2b0
    uint8_t pad2b2[0x2b8 - 0x2b2];
    uint32_t m_chunkSize;   // 2b8
};

class BGSObjectTemplate
{
public:
    void FUN_140051400(TESFile* file);                            // loads an object template chunk
};

struct ScrapBuffer
{
    void FUN_141b0ecc0(size_t size, size_t alignment);       // constructor: allocates the buffer
    void FUN_141b0ed40();                                         // destructor: frees it

    char* m_data;
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;  // memory context of this thread

struct FormTypeScope
{
    FormTypeScope(uint32_t type) : m_saved(DAT_146a8c9c0) { DAT_146a8c9c0 = type; }
    void Restore() { DAT_146a8c9c0 = m_saved; }
    uint32_t m_saved;
};

class TESForm
{
public:
    virtual ~TESForm();
    virtual void vf001();
    virtual void vf002();
    virtual void vf003();
    virtual void vf004();
    virtual void vf005();
    virtual void vf006();
    virtual void vf007();
    virtual void ClearData();                                     // slot 8
    virtual bool Load(TESFile* file);                             // slot 9
    virtual void vf00a();
    virtual void vf00b();
    virtual void vf00c();
    virtual void vf00d();
    virtual void vf00e();
    virtual void vf00f();
    virtual void vf010();
    virtual void vf011();
    virtual void vf012();
    virtual void vf013();
    virtual void vf014();
    virtual void vf015();
    virtual void vf016();
    virtual void vf017();
    virtual void vf018();
    virtual void vf019();
    virtual void vf01a();
    virtual void vf01b();
    virtual void vf01c();
    virtual void vf01d();
    virtual void vf01e();
    virtual void vf01f();
    virtual void vf020();
    virtual void vf021();
    virtual void vf022();
    virtual void vf023();
    virtual void vf024();
    virtual void vf025();
    virtual void vf026();
    virtual void vf027();
    virtual void vf028();
    virtual void vf029();
    virtual void vf02a();
    virtual void LoadBoundData(TESFile* file);
    virtual void vf02c();
    virtual void LoadPreviewTransform(TESFile* file);
    virtual void vf02e();
    virtual void vf02f();
    virtual void vf030();
    virtual void vf031();
    virtual void vf032();
    virtual void vf033();
    virtual void vf034();
    virtual void vf035();
    virtual void vf036();
    virtual void vf037();
    virtual void vf038();
    virtual void vf039();
    virtual void vf03a();
    virtual bool SetFormEditorID(const char* editorID);
    virtual void vf03c();
    virtual void vf03d();
    virtual void vf03e();
    virtual void vf03f();
    virtual void vf040();
    virtual void vf041();
    virtual void vf042();
    virtual void vf043();
    virtual BGSObjectTemplate* GetObjectTemplate();

    void FUN_140154520(TESFile* file);                            // loads the record header
    void FUN_140153d70(bool initialized);                         // sets the initialized flag (0x8)
    void FUN_140154230(TESFile* file);                            // loads VMAD
    void FUN_1401544d0(TESFile* file);                            // loads STCP
    void FUN_1401523a0(TESFile* file, void* data, uint32_t size); // copies the chunk into data
    TESFile* GetFile(int32_t index);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);

    uint8_t pad08[0x14 - 0x08];
    uint32_t m_formID;      // 14
    uint8_t pad18[0x1a - 0x18];
    uint8_t m_formType;     // 1a
    uint8_t pad1b[0x20 - 0x1b];
};

TESForm* FUN_140152c90(uint32_t formID);                           // looks a form up by its form ID

// src: PC_PDB_2019
class BGSAimModel : public TESForm
{
public:
    // src: PC_PDB_2019 (size only)
    struct Data
    {
        uint8_t pad[0x40];
    };

    virtual bool Load(TESFile* file);

    Data AimModelData;                      // 20 DNAM
};

// src: PC_PDB_2019 (BGSAimModel::Load)
bool BGSAimModel::Load(TESFile* file)
{
    FUN_140154520(file);
    FUN_140153d70(false);
    ChunkID chunk = file->FUN_1401316e0();
    while (chunk) {
        switch (chunk) {
        case CHUNK_OBND:
            LoadBoundData(file);
            break;
        case CHUNK_EDID: {
            FormTypeScope scope(0x62);
            ScrapBuffer buffer;
            buffer.FUN_141b0ecc0(file->m_chunkSize, 8);
            char* editorID = buffer.m_data;
            file->FUN_1401317f0(editorID, file->m_chunkSize);
            SetFormEditorID(editorID);
            buffer.FUN_141b0ed40();
            scope.Restore();
            break;
        }
        case CHUNK_VMAD:
            FUN_140154230(file);
            break;
        case CHUNK_DNAM:
            file->FUN_1401317f0(&AimModelData, sizeof(AimModelData));
            break;
        case CHUNK_OBTE:
        case CHUNK_OBLT:
        case CHUNK_OBML: {
            BGSObjectTemplate* objectTemplate = GetObjectTemplate();
            if (objectTemplate)
                objectTemplate->FUN_140051400(file);
            break;
        }
        case CHUNK_STCP:
            FUN_1401544d0(file);
            break;
        case CHUNK_PTRN:
            LoadPreviewTransform(file);
            break;
        }
        if (!file->NextChunk())
            break;
        chunk = file->FUN_1401316e0();
    }
    return true;
}
}   // namespace f4m_1402e4b80

// @f4 0x1402e4d50
namespace f4m_1402e4d50 {
// Virtual slot 54: copies the aim model data from another aim model form, then hands the form to FUN_140154610.

class BGSAimModel : public TESForm  // src: RTTI
{
public:
	struct Data
	{
		float coneOfFireMinAngle;         // 00
		float coneOfFireMaxAngle;         // 04
		float coneOfFireIncreasePerShot;  // 08
		float coneOfFireDecreasePerSec;   // 0C
		uint32_t coneOfFireDecreaseDelay; // 10
		float coneOfFireSneakMult;        // 14
		float recoilDiminishSpringForce;  // 18
		float recoilDiminishSightsMult;   // 1C
		float recoilMaxPerShot;           // 20
		float recoilMinPerShot;           // 24
		float recoilHipMult;              // 28
		uint32_t runawayRecoilShots;      // 2C
		float recoilArc;                  // 30
		float recoilArcRotate;            // 34
		float coneOfFireIronSightsMult;   // 38
		float baseStability;              // 3C
	};

	void FUN_140154610(TESForm* a_source);
	void FUN_1402e4d50(TESForm* a_source);

	Data data;  // 20
};

void BGSAimModel::FUN_1402e4d50(TESForm* a_source)
{
	BGSAimModel* source = static_cast<BGSAimModel*>(a_source);
	if (source) {
		data = source->data;
		FUN_140154610(source);
	}
}
}   // namespace f4m_1402e4d50

// @f4 0x1402e4dd0
namespace f4m_1402e4dd0 {
struct TuningParameters_1402e4dd0 {
    float unk00;
    float unk04;
    float unk08;
    float unk0c;
    int unk10;
    float unk14;
    float unk18;
    float unk1c;
    float unk20;
    float unk24;
    float unk28;
    int unk2c;
    float unk30;
    float unk34;
    uint32_t unk38;
    float unk3c;
};

TuningParameters_1402e4dd0* FUN_1402e4dd0(TuningParameters_1402e4dd0* params)
{
    params->unk00 = 2.0f;
    params->unk04 = 8.0f;
    params->unk08 = 0.3f;
    params->unk0c = 2.0f;
    params->unk10 = 60;
    params->unk14 = 0.8f;
    params->unk18 = 125.0f;
    params->unk1c = 1.0f;
    params->unk20 = 2.0f;
    params->unk24 = 0.25f;
    params->unk28 = 1.0f;
    params->unk2c = 10;
    params->unk30 = 60.0f;
    params->unk34 = 0.0f;
    params->unk38 = 0;
    params->unk3c = 1.0f;
    return params;
}
}   // namespace f4m_1402e4dd0

// @f4 0x1402e4e50
namespace f4m_1402e4e50 {
struct Copy64
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
};

Copy64* FUN_1402e4e50(Copy64* dst, const Copy64* src)
{
    *dst = *src;
    return dst;
}
}   // namespace f4m_1402e4e50

// @f4 0x1402e4ec0
namespace f4m_1402e4ec0 {
// A 4x4 block of floats copied member by member.
struct Matrix4 {
    float m00, m01, m02, m03;
    float m10, m11, m12, m13;
    float m20, m21, m22, m23;
    float m30, m31, m32, m33;

    Matrix4* FUN_1402e4ec0(const Matrix4& other);
};

// Copies every element from other and returns this.
Matrix4* Matrix4::FUN_1402e4ec0(const Matrix4& other)
{
    m00 = other.m00;
    m01 = other.m01;
    m02 = other.m02;
    m03 = other.m03;
    m10 = other.m10;
    m11 = other.m11;
    m12 = other.m12;
    m13 = other.m13;
    m20 = other.m20;
    m21 = other.m21;
    m22 = other.m22;
    m23 = other.m23;
    m30 = other.m30;
    m31 = other.m31;
    m32 = other.m32;
    m33 = other.m33;
    return this;
}
}   // namespace f4m_1402e4ec0

// @f4 0x1402e4f30
namespace f4m_1402e4f30 {
void FUN_1401317f0(void*, void*, int);

void FUN_1402e4f30(void* apArg1, void* apArg2)
{
    FUN_1401317f0(apArg1, apArg2, 0x40);
}
}   // namespace f4m_1402e4f30

// @f4 0x1402e4f40
namespace f4m_1402e4f40 {
class TESForm;
class BGSAimModel;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151bd0(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151c30(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void FUN_140151af0(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSAimModel, 141>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    FUN_140151bd0(141, this);
}
}   // namespace f4m_1402e4f40

// @f4 0x1402e4fb0
namespace f4m_1402e4fb0 {
class TESForm;
class BGSAimModel;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151bd0(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151c30(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void FUN_140151af0(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSAimModel, 141>::~ConcreteFormFactory()
{
    FUN_140151c30(141);
    FUN_140151af0(this);
}
}   // namespace f4m_1402e4fb0
