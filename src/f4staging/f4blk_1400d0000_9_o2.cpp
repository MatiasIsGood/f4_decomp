// src/f4staging/f4blk_1400d0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include "BSTArray.h"
#include <Windows.h>

// @f4 0x1400d9040
namespace f4m_1400d9040 {
extern "C" {
void FUN_141b41e60(uint8_t* entry);
void FUN_1400dc4d0(void* queue, uint8_t recycleBlock);
}

// src: reasoned name from removing the front entry and advancing the block cursor.
void PopFrontEntry(void* queue, uint8_t recycleBlock)
{
    uint8_t* const state = static_cast<uint8_t*>(queue);
    uint8_t*& front = *reinterpret_cast<uint8_t**>(state + 0x28);

    FUN_141b41e60(front);

    uint8_t* block = *reinterpret_cast<uint8_t**>(state);
    front += 0x18;
    if (front >= block + 0x300)
        FUN_1400dc4d0(queue, recycleBlock);

    --*reinterpret_cast<uint32_t*>(state + 0x30);
}
}   // namespace f4m_1400d9040

// @f4 0x1400d9100
namespace f4m_1400d9100 {
void FUN_141b41ca0(void* member);

struct Entry_1400d9100
{
    void* unk00;
    void* unk08;
};

struct Owner_1400d9100
{
    Entry_1400d9100* entries;
};

void FUN_1400d9100(Owner_1400d9100* owner, uint32_t index, uint32_t count)
{
    Entry_1400d9100* entry = &owner->entries[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        if (entry != 0)
        {
            FUN_141b41ca0(&entry->unk00);
            FUN_141b41ca0(&entry->unk08);
        }
        ++entry;
    }
}
}   // namespace f4m_1400d9100

// @f4 0x1400d9150
namespace f4m_1400d9150 {
struct PointerTripleEntry {
  PointerTripleEntry() : first(0), second(0), third(0) {}
  void *first;
  void *second;
  void *third;
};

// src: reasoned construction of a range of empty three-pointer entries.
void ConstructPointerTripleRange(PointerTripleEntry *const *storage,
                                  uint32_t first, uint32_t count) {
  PointerTripleEntry *entry = *storage + first;
  if (count) {
    uint64_t remaining = count;
    do {
      new (entry) PointerTripleEntry();
      ++entry;
    } while (--remaining);
  }
}
}   // namespace f4m_1400d9150

// @f4 0x1400d9190
namespace f4m_1400d9190 {
// FUN_1400d9190: fills a run of slots of an array of object pointers with empty pointers, building each in place. The
// pointer and the array are private stand-ins in own words.

struct ObjectPointer
{
    ObjectPointer() : object(0) {}

    void* object;
};

struct PointerArray
{
    void FUN_1400d9190(uint32_t start, uint32_t count);

    ObjectPointer* entries;
};

void PointerArray::FUN_1400d9190(uint32_t start, uint32_t count)
{
    ObjectPointer* slot = entries + start;
    for (uint32_t i = 0; i < count; ++i)
        new (&slot[i]) ObjectPointer();
}
}   // namespace f4m_1400d9190

// @f4 0x1400d91c0
namespace f4m_1400d91c0 {
// src: reasoned name
void ClearArrayElements16(void* storage, uint32_t first, uint32_t count)
{
    if (*static_cast<uint32_t*>(storage) & 0x80000000u) {
        storage = static_cast<unsigned char*>(storage) + 8;
    } else {
        storage = *reinterpret_cast<void**>(
            static_cast<unsigned char*>(storage) + 8);
    }

    uint64_t* element = reinterpret_cast<uint64_t*>(
        reinterpret_cast<uintptr_t>(storage) + static_cast<uintptr_t>(first) * 16);
    if (count != 0) {
        size_t remaining = count;
        do {
            if (element) {
                element[0] = 0;
                element[1] = 0;
            }
            element += 2;
        } while (--remaining);
    }
}
}   // namespace f4m_1400d91c0

// @f4 0x1400d9200
namespace f4m_1400d9200 {
struct Entry
{
    void* primaryData;
    uint32_t primaryFlags;
    uint32_t primarySize;
    void* primaryAllocation;
    void* secondaryData;
    uint32_t secondaryFlags;
    uint32_t secondarySize;
    void* secondaryAllocation;
    void* tertiaryData;
    uint32_t tertiaryFlags;
    uint32_t tertiarySize;
    void* tertiaryAllocation;
    void* tertiaryInlineStorage;
    uint32_t state;
    uint32_t entryFlags;
    void* handleStorage;
    void* owner;
    uint16_t index;
    bool active;
};

struct EntryArray
{
    uint32_t storageFlags;
    uint32_t size;
    union
    {
        Entry* heapEntries;
        Entry inlineEntries[1];
    };
};

Entry* FUN_140031300(Entry* entry);

void FUN_1400d9200(EntryArray* array, uint32_t start, uint32_t count)
{
    Entry* entries = array->storageFlags & 0x80000000u ? array->inlineEntries : array->heapEntries;
    Entry* entry = entries + start;
    if (count == 0)
        return;

    for (size_t remaining = count; remaining != 0; --remaining, ++entry)
    {
        if (entry)
            FUN_140031300(entry);
    }
}
}   // namespace f4m_1400d9200

// @f4 0x1400d9260
namespace f4m_1400d9260 {
struct SmallItem;

void FUN_1414a5ba0(SmallItem* item) throw();

// Eight-byte element initialised by FUN_1414a5ba0.
struct SmallItem
{
    SmallItem() { FUN_1414a5ba0(this); }

    uint64_t value;
};

// Items kept inline while the top bit of the header is set, else on the heap.
struct SmallItemArray
{
    uint32_t header;
    uint32_t pad04;
    union
    {
        uint64_t inlineStorage[1];  // 0x08 (raw storage for inline items)
        SmallItem* heapItems;      // 0x08
    };

    SmallItem* data() { return (header & 0x80000000) ? reinterpret_cast<SmallItem*>(inlineStorage) : heapItems; }

    void FUN_1400d9260(uint32_t index, uint32_t count);
};

// Default-constructs count items starting at index.
void SmallItemArray::FUN_1400d9260(uint32_t index, uint32_t count)
{
    SmallItem* item = &data()[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        new (item) SmallItem;
        ++item;
    }
}
}   // namespace f4m_1400d9260

// @f4 0x1400d92c0
namespace f4m_1400d92c0 {
struct Element_1400d92c0
{
    uint32_t flags;         // 0x00
    char pad04[0x14];
    BSTArrayBase base;      // 0x18
    char pad1c[4];
};

void FUN_141b10d00(BSTArrayBase* base);

struct ElementArray_1400d92c0
{
    Element_1400d92c0* data;

    void FUN_1400d92c0(uint32_t index, uint32_t count);
};

void ElementArray_1400d92c0::FUN_1400d92c0(uint32_t index, uint32_t count)
{
    Element_1400d92c0* e = &data[index];
    for (uint32_t i = 0; i < count; ++i, ++e)
    {
        if (e)
        {
            e->flags = 0x80000000;
            FUN_141b10d00(&e->base);
        }
    }
}
}   // namespace f4m_1400d92c0

// @f4 0x1400d9310
namespace f4m_1400d9310 {
// BSFixedString (8 bytes)
struct BSFixedString {
    // BSFixedString::BSFixedString  // src: modding community (Buffout 4 PDB)
    void FUN_141b41ca0();

    uint8_t bytes[8];
};

// BSTArray<BSFixedString, BSTArrayHeapAllocator>
struct BSFixedStringArray : BSTArrayHeapAllocator, BSTArrayBase {
    void ConstructDefaultItems(uint32_t start, uint32_t count);  // BSTArray::ConstructDefaultItems  // src: modding community (Buffout 4 PDB)
};

// Default-constructs count items from start, in place (placement new: the address is tested for null first).
void BSFixedStringArray::ConstructDefaultItems(uint32_t start, uint32_t count)
{
    BSFixedString* item = &static_cast<BSFixedString*>(data)[start];
    for (uint32_t i = 0; i < count; i++) {
        if (item) {
            item->FUN_141b41ca0();
        }
        ++item;
    }
}
}   // namespace f4m_1400d9310

// @f4 0x1400d9390
namespace f4m_1400d9390 {
struct TargetObject
{
    uint8_t unknown000[0x8];
    void* unknown008;
    void* unknown010;
};

void FUN_141b41d70(TargetObject* object, void* context);

extern "C" long _InterlockedIncrement(long* addend);

void FUN_1400d9390(TargetObject* object, void* value, void* context, void** source)
{
    if (object == NULL)
        return;
    FUN_141b41d70(object, context);
    object->unknown008 = *source;
    if (*source != NULL)
        _InterlockedIncrement((long*)*source);
    object->unknown010 = value;
}
}   // namespace f4m_1400d9390

// @f4 0x1400d9400
namespace f4m_1400d9400 {
class PinnedArrayAllocator;
void FUN_141b11be0(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void FUN_1400d9400();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::FUN_1400d9400()
{
    FUN_141b11be0(allocator);
}
}   // namespace f4m_1400d9400

// @f4 0x1400d9410
namespace f4m_1400d9410 {
class PinnedArrayAllocator;
void FUN_141b11be0(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void FUN_1400d9410();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::FUN_1400d9410()
{
    FUN_141b11be0(allocator);
}
}   // namespace f4m_1400d9410

// @f4 0x1400d9420
namespace f4m_1400d9420 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);


void FUN_1400d9420(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1400d9420

// @f4 0x1400d9460
namespace f4m_1400d9460 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);


void FUN_1400d9460(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1400d9460

// @f4 0x1400d94b0
namespace f4m_1400d94b0 {
struct Object
{
    void* link;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

void FUN_141b0f450(unsigned char* manager, int* counter);
void FUN_141b0f2e0(unsigned char* manager, void* link, void* context);

void FUN_1400d94b0(Object* object)
{
    void* link = object->link;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(DAT_1438cc980, link, NULL);
    object->link = NULL;
}
}   // namespace f4m_1400d94b0

// @f4 0x1400d9500
namespace f4m_1400d9500 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_1400d9500(void* apArg1)
{
    void* lValue = *(void**)apArg1;
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, lValue, 0);
    *(void**)apArg1 = 0;
}
}   // namespace f4m_1400d9500

// @f4 0x1400d95b0
namespace f4m_1400d95b0 {
void FUN_1400d95b0()
{
}
}   // namespace f4m_1400d95b0

// @f4 0x1400d95c0
namespace f4m_1400d95c0 {
// Does nothing (an empty override or callback).
void FUN_1400d95c0()
{
}
}   // namespace f4m_1400d95c0

// @f4 0x1400d95d0
namespace f4m_1400d95d0 {
// Does nothing (an empty override or callback).
void FUN_1400d95d0()
{
}
}   // namespace f4m_1400d95d0

// @f4 0x1400d95e0
namespace f4m_1400d95e0 {
// Does nothing (an empty override or callback).
void FUN_1400d95e0()
{
}
}   // namespace f4m_1400d95e0

// @f4 0x1400d95f0
namespace f4m_1400d95f0 {
// Does nothing (an empty override or callback).
void FUN_1400d95f0()
{
}
}   // namespace f4m_1400d95f0

// @f4 0x1400d9600
namespace f4m_1400d9600 {
// Does nothing (an empty override or callback).
void FUN_1400d9600()
{
}
}   // namespace f4m_1400d9600

// @f4 0x1400d9650
namespace f4m_1400d9650 {
// src: reasoned name. Destroys a run of 0x20-byte BSTSmallArray elements (small-buffer allocator: the top bit of the
// capacity word marks inline storage) held in an outer array: frees each heap block, clears the size and runs the
// BSTArrayBase destructor.

// src: RTTI (BSTSmallArrayHeapAllocator)
struct SmallArrayAllocator
{
    void FUN_141b11be0();                 // Deallocate

    void* GetData() { return (capacityAndFlags & 0x80000000) ? (void*)&inlineData : heapData; }

    uint32_t capacityAndFlags;           // 00
    union {
        void* heapData;                  // 08
        char inlineData[0x10];           // 08
    };
};

void FUN_141b10fc0(BSTArrayBase* base) throw();   // ~BSTArrayBase

struct SmallArray : SmallArrayAllocator
{
    ~SmallArray()
    {
        if (GetData()) {
            FUN_141b11be0();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
    }

    BSTArrayBase base;                   // 18
};

struct SmallArrayArray
{
    void DestroyItems(uint32_t index, uint32_t count);

    SmallArray* data;
};

void SmallArrayArray::DestroyItems(uint32_t index, uint32_t count)
{
    SmallArray* item = data + index;
    for (uint32_t i = 0; i < count; ++i) {
        item->~SmallArray();
        ++item;
    }
}
}   // namespace f4m_1400d9650

// @f4 0x1400d97d0
namespace f4m_1400d97d0 {
class MagicCaster;

// src: RTTI slot 8. FinishCastImpl is inferred from the corresponding casting hooks.
extern "C" void FUN_1400d97d0(MagicCaster*)
{
}
}   // namespace f4m_1400d97d0

// @f4 0x1400d97e0
namespace f4m_1400d97e0 {
// An engine object whose flag word is stored at offset 0x108.  The two bits
// touched here are the only state this function changes.
struct FlagHolder {
    char pad[0x108];
    uint64_t flags;

    void setFlags();
};

// Flip the two flags: clear bit 15, set bit 38.
void FlagHolder::setFlags() {
    flags &= ~(1ULL << 15);
    flags |= (1ULL << 38);
}
}   // namespace f4m_1400d97e0

// @f4 0x1400d9800
namespace f4m_1400d9800 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
};


void FUN_1400d9800(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s4();
    return;
}
}   // namespace f4m_1400d9800

// @f4 0x1400d9810
namespace f4m_1400d9810 {
// FUN_1400d9810: returns the address of entry a_index of the 8-byte array whose data is at +0x00.
// src: reasoned (name unknown)
struct Object_1400d9810 {
    uint64_t* data;  // 00

    uint64_t* FUN_1400d9810(uint32_t a_index);
};

uint64_t* Object_1400d9810::FUN_1400d9810(uint32_t a_index)
{
    return &data[a_index];
}
}   // namespace f4m_1400d9810

// @f4 0x1400d9820
namespace f4m_1400d9820 {
// FUN_1400d9820: returns the address of entry a_index of the 8-byte array whose data is at +0x00.
// src: reasoned (name unknown)
struct Object_1400d9820 {
    uint64_t* data;  // 00

    uint64_t* FUN_1400d9820(uint32_t a_index);
};

uint64_t* Object_1400d9820::FUN_1400d9820(uint32_t a_index)
{
    return &data[a_index];
}
}   // namespace f4m_1400d9820

// @f4 0x1400d9830
namespace f4m_1400d9830 {
struct Entry18
{
	void* pA;
	void* pB;
	void* pC;
};

Entry18* FUN_1400d9830(Entry18** apThis, unsigned int auiIndex)
{
	return &(*apThis)[auiIndex];
}
}   // namespace f4m_1400d9830

// @f4 0x1400d9840
namespace f4m_1400d9840 {
struct FUN_1400d9840_Entry
{
    uint8_t data[0xc];
};

// Reasoned: element i (12-byte entries at 0x00).
struct FUN_1400d9840_Array
{
    FUN_1400d9840_Entry* FUN_1400d9840(uint32_t index);
    FUN_1400d9840_Entry* data;
};

FUN_1400d9840_Entry* FUN_1400d9840_Array::FUN_1400d9840(uint32_t index)
{
    return &data[index];
}
}   // namespace f4m_1400d9840

// @f4 0x1400d9850
namespace f4m_1400d9850 {
// src: reasoned name (cursor to the value at an index).

struct ValueArray
{
    int32_t* m_pValues;  // 0x00
};

int32_t* FUN_1400d9850(ValueArray* self, uint32_t index)
{
    return &self->m_pValues[index];
}
}   // namespace f4m_1400d9850

// @f4 0x1400d9860
namespace f4m_1400d9860 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_1400d9b80(void*);

void FUN_1400d9860(Object* apArg1)
{
    FUN_1400d9b80(&apArg1->m8);
}
}   // namespace f4m_1400d9860

// @f4 0x1400d9870
namespace f4m_1400d9870 {
// FUN_1400d9870: looks a pointer key up in a scatter table (hashed by the pointer shifted right by 3); when it is there,
// copies its value out. Returns whether it was found. The table (a BSTScatterTable with an 8-byte header before its
// fields, field names after CommonLibF4) is a private stand-in until include/ has the type.

struct TableKey;

class PointerScatterTable
{
public:
    struct Entry
    {
        TableKey* key;
        void* value;
        Entry* next;
    };

    bool FUN_1400d9870(TableKey* const& key, void*& value) const;

    static uint32_t HashKey(TableKey* key) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(key) >> 3); }

    unsigned char unknown000[0xc];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* sentinel;  // ends every chain
    unsigned char unknown020[8];
    Entry* entries;
};

bool PointerScatterTable::FUN_1400d9870(TableKey* const& key, void*& value) const
{
    Entry* result = 0;
    if (entries)
    {
        Entry* entry = &entries[HashKey(key) & (capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }

    bool found = result != 0;
    if (found)
        value = result->value;
    return found;
}
}   // namespace f4m_1400d9870

// @f4 0x1400d98d0
namespace f4m_1400d98d0 {
// FUN_1400d98d0: looks a pointer key up in a scatter table (hashed by the pointer shifted right by 3); when it is there,
// copies its value out. Returns whether it was found. The table (a BSTScatterTable with an 8-byte header before its
// fields, field names after CommonLibF4) is a private stand-in until include/ has the type.

struct TableKey;

class PointerScatterTable
{
public:
    struct Entry
    {
        TableKey* key;
        void* value;
        Entry* next;
    };

    bool FUN_1400d98d0(TableKey* const& key, void*& value) const;

    static uint32_t HashKey(TableKey* key) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(key) >> 3); }

    unsigned char unknown000[0xc];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* sentinel;  // ends every chain
    unsigned char unknown020[8];
    Entry* entries;
};

bool PointerScatterTable::FUN_1400d98d0(TableKey* const& key, void*& value) const
{
    Entry* result = 0;
    if (entries)
    {
        Entry* entry = &entries[HashKey(key) & (capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }

    bool found = result != 0;
    if (found)
        value = result->value;
    return found;
}
}   // namespace f4m_1400d98d0

// @f4 0x1400d9930
namespace f4m_1400d9930 {
// FUN_1400d9930: looks a pointer key up in a scatter table (hashed by the pointer shifted right by 3); when it is there,
// copies its value out. Returns whether it was found. The table (a BSTScatterTable with an 8-byte header before its
// fields, field names after CommonLibF4) is a private stand-in until include/ has the type.

struct TableKey;

class PointerScatterTable
{
public:
    struct Entry
    {
        TableKey* key;
        void* value;
        Entry* next;
    };

    bool FUN_1400d9930(TableKey* const& key, void*& value) const;

    static uint32_t HashKey(TableKey* key) { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(key) >> 3); }

    unsigned char unknown000[0xc];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* sentinel;  // ends every chain
    unsigned char unknown020[8];
    Entry* entries;
};

bool PointerScatterTable::FUN_1400d9930(TableKey* const& key, void*& value) const
{
    Entry* result = 0;
    if (entries)
    {
        Entry* entry = &entries[HashKey(key) & (capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }

    bool found = result != 0;
    if (found)
        value = result->value;
    return found;
}
}   // namespace f4m_1400d9930

// @f4 0x1400d9990
namespace f4m_1400d9990 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_1400d9d40(void*);

void FUN_1400d9990(Object* apArg1)
{
    FUN_1400d9d40(&apArg1->m8);
}
}   // namespace f4m_1400d9990

// @f4 0x1400d99a0
namespace f4m_1400d99a0 {
struct HashNode
{
    void* key;
    uint8_t unknown008[8];
    HashNode* next;
};

struct HashTable
{
    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    HashNode* sentinel;
};

struct KeyReference
{
    void* pointer;
};

HashNode* FUN_1400d99a0(HashTable* table, HashNode* buckets, uint32_t hash, KeyReference* key)
{
    HashNode* found = NULL;
    if (buckets != NULL)
    {
        uint32_t bucket = (table->capacity - 1) & hash;
        HashNode* node = &buckets[bucket];
        if (node != NULL && node->next != NULL)
        {
            void* target = key->pointer;
            do
            {
                if (node->key == target)
                {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != NULL && node != table->sentinel);
        }
    }
    return found;
}
}   // namespace f4m_1400d99a0

// @f4 0x1400d9a00
namespace f4m_1400d9a00 {
struct HashNode
{
    void* key;
    uint8_t unknown008[8];
    HashNode* next;
};

struct HashTable
{
    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    HashNode* sentinel;
};

struct KeyReference
{
    void* pointer;
};

HashNode* FUN_1400d9a00(HashTable* table, HashNode* buckets, uint32_t hash, KeyReference* key)
{
    HashNode* found = NULL;
    if (buckets != NULL)
    {
        uint32_t bucket = (table->capacity - 1) & hash;
        HashNode* node = &buckets[bucket];
        if (node != NULL && node->next != NULL)
        {
            void* target = key->pointer;
            do
            {
                if (node->key == target)
                {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != NULL && node != table->sentinel);
        }
    }
    return found;
}
}   // namespace f4m_1400d9a00

// @f4 0x1400d9a60
namespace f4m_1400d9a60 {
struct HashNode
{
    void* key;
    uint8_t unknown008[8];
    HashNode* next;
};

struct HashTable
{
    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    HashNode* sentinel;
};

struct KeyReference
{
    void* pointer;
};

HashNode* FUN_1400d9a60(HashTable* table, HashNode* buckets, uint32_t hash, KeyReference* key)
{
    HashNode* found = NULL;
    if (buckets != NULL)
    {
        uint32_t bucket = (table->capacity - 1) & hash;
        HashNode* node = &buckets[bucket];
        if (node != NULL && node->next != NULL)
        {
            void* target = key->pointer;
            do
            {
                if (node->key == target)
                {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != NULL && node != table->sentinel);
        }
    }
    return found;
}
}   // namespace f4m_1400d9a60

// @f4 0x1400d9ac0
namespace f4m_1400d9ac0 {
struct HashNode
{
    void* key;
    uint8_t unknown008[8];
    HashNode* next;
};

struct HashTable
{
    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    HashNode* sentinel;
};

struct KeyReference
{
    void* pointer;
};

HashNode* FUN_1400d9ac0(HashTable* table, HashNode* buckets, uint32_t hash, KeyReference* key)
{
    HashNode* found = NULL;
    if (buckets != NULL)
    {
        uint32_t bucket = (table->capacity - 1) & hash;
        HashNode* node = &buckets[bucket];
        if (node != NULL && node->next != NULL)
        {
            void* target = key->pointer;
            do
            {
                if (node->key == target)
                {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != NULL && node != table->sentinel);
        }
    }
    return found;
}
}   // namespace f4m_1400d9ac0

// @f4 0x1400d9b20
namespace f4m_1400d9b20 {
// A node of the bucket chain: the key, the value and the next node.
struct HashEntry {
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

// The hash table that owns the bucket array.
struct HashTable {
    uint32_t unk00;
    uint32_t bucketCount;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry* end;
    void* unk18;
    HashEntry* buckets;
};

HashEntry* FUN_1400d9b20(HashTable* table, HashEntry* buckets, uint32_t hash, const uint64_t* key)
{
    HashEntry* result = nullptr;
    if (buckets != nullptr) {
        size_t index = (size_t)(table->bucketCount - 1) & hash;
        HashEntry* item = &buckets[index];
        if (item != nullptr && item->next != nullptr) {
            uint64_t wanted = *key;
            do {
                if (item->key == wanted) {
                    result = item;
                    break;
                }
                item = item->next;
            } while (item != nullptr && item != table->end);
        }
    }
    return result;
}
}   // namespace f4m_1400d9b20

// @f4 0x1400d9b80
namespace f4m_1400d9b80 {
struct InternedString;
struct CacheValue;

void FUN_141b10830(uint32_t* hash, const InternedString* key, uint32_t seed);

struct CacheEntry
{
    const InternedString* key;
    CacheValue* value;
    CacheEntry* next;
};

struct StringCache
{
    uint32_t size;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    CacheEntry* chainEnd;
    void* allocator;
    CacheEntry* entries;

    CacheEntry* Find(const InternedString* const& key, uint32_t hash) const
    {
        CacheEntry* result = 0;
        if (entries)
        {
            const size_t index = static_cast<size_t>(capacity - 1) & hash;
            CacheEntry* entry = entries + index;
            if (entry && entry->next)
            {
                const InternedString* requested = key;
                do
                {
                    if (entry->key == requested)
                    {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != chainEnd);
            }
        }
        return result;
    }
};

bool FUN_1400d9b80(const StringCache* cache, const InternedString* const& key, CacheValue*& value)
{
    uint32_t hash;
    FUN_141b10830(&hash, key, 0);
    CacheEntry* entry = cache->Find(key, hash);
    bool found = entry != 0 ? true : false;
    if (found)
        value = entry->value;
    return found;
}
}   // namespace f4m_1400d9b80

// @f4 0x1400d9d40
namespace f4m_1400d9d40 {
void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);
void FUN_1400d4370(void* dst, const void* src);

struct ScatterEntry {  // src: reasoned
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable {  // src: reasoned
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    ScatterEntry* sentinel;
    uint64_t unk18;
    ScatterEntry* entries;

    bool FUN_1400d9d40(const uint64_t& key, void* outValue) const;  // src: reasoned
};

bool ScatterTable::FUN_1400d9d40(const uint64_t& key, void* outValue) const {
    uint32_t hash;
    FUN_141b10830(&hash, key, 0);

    const ScatterEntry* found = nullptr;
    if (entries) {
        const ScatterEntry* entry = &entries[hash & (capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }

    bool result = (found != nullptr);
    if (result) {
        FUN_1400d4370(outValue, &found->value);
    }
    return result;
}
}   // namespace f4m_1400d9d40

// @f4 0x1400d9de0
namespace f4m_1400d9de0 {
// Returns zero.
int FUN_1400d9de0()
{
    return 0;
}
}   // namespace f4m_1400d9de0

// @f4 0x1400d9df0
namespace f4m_1400d9df0 {
// src: reasoned — elapsed system ticks since the timer's stored starting tick.
uint64_t ElapsedSystemTicks(const void* timer)
{
    return GetTickCount64() - *reinterpret_cast<const uint64_t*>(
        static_cast<const uint8_t*>(timer) + 8);
}
}   // namespace f4m_1400d9df0

// @f4 0x1400d9f10
namespace f4m_1400d9f10 {
// True when the pointer is in any of the object's three pointer arrays (+0x58 first, then +0x40, then +0x70).
// Real name unknown.

template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t GetItemIndex(T* item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (((T**)data)[i] == item)
                index = i;
        }
        return index;
    }
};

struct Item;

struct ThreeArrayOwner
{
    bool FUN_1400d9f10(Item* item);

    char unk00[0x40];
    PointerArray<Item> first;    // 40
    PointerArray<Item> second;   // 58
    PointerArray<Item> third;    // 70
};

bool ThreeArrayOwner::FUN_1400d9f10(Item* item)
{
    return second.GetItemIndex(item) != (uint32_t)-1 || first.GetItemIndex(item) != (uint32_t)-1 || third.GetItemIndex(item) != (uint32_t)-1;
}
}   // namespace f4m_1400d9f10

// @f4 0x1400d9fc0
namespace f4m_1400d9fc0 {
void* FUN_1400d9fc0(void* value)
{
    return value;
}
}   // namespace f4m_1400d9fc0

// @f4 0x1400d9fd0
namespace f4m_1400d9fd0 {
struct Flags
{
	char pad00[0x8];
	unsigned int uiFlags;
};

unsigned int FUN_1400d9fd0(const Flags* apThis)
{
	return (apThis->uiFlags >> 17) & 0xf;
}
}   // namespace f4m_1400d9fd0

// @f4 0x1400d9fe0
namespace f4m_1400d9fe0 {
// Returns zero.
int FUN_1400d9fe0()
{
    return 0;
}
}   // namespace f4m_1400d9fe0

// @f4 0x1400d9ff0
namespace f4m_1400d9ff0 {
// BSTScatterTableEntry<BGSMaterialType*, BSTSmallArray<BSMagicShaderParticles*,5>*>: one slot of the hash table.
struct BGSMaterialTypeBSTSmallArrayBSMagicShaderParticles5Entry {
    void* key;
    void* value;
    BGSMaterialTypeBSTSmallArrayBSMagicShaderParticles5Entry* next;
};

// BSTScatterTableKernel for keys BGSMaterialType* and values BSTSmallArray<BSMagicShaderParticles*,5>*: the counts of a hash table.
struct BGSMaterialTypeBSTSmallArrayBSMagicShaderParticles5EntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BGSMaterialTypeBSTSmallArrayBSMagicShaderParticles5Entry* FUN_1400d9ff0(BGSMaterialTypeBSTSmallArrayBSMagicShaderParticles5Entry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BGSMaterialTypeBSTSmallArrayBSMagicShaderParticles5Entry* BGSMaterialTypeBSTSmallArrayBSMagicShaderParticles5EntryKernel::FUN_1400d9ff0(BGSMaterialTypeBSTSmallArrayBSMagicShaderParticles5Entry* entries)
{
    BGSMaterialTypeBSTSmallArrayBSMagicShaderParticles5Entry* entry = nullptr;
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
}   // namespace f4m_1400d9ff0
