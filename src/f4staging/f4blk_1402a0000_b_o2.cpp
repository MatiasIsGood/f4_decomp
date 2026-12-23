// src/f4staging/f4blk_1402a0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1402ab090
namespace f4m_1402ab090 {
void FUN_1402ab090(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}
}   // namespace f4m_1402ab090

// @f4 0x1402ab0f0
namespace f4m_1402ab0f0 {
void FUN_1402ab0f0(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 24);
        array->elements.size -= count;
    }
}
}   // namespace f4m_1402ab0f0

// @f4 0x1402ab150
namespace f4m_1402ab150 {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator FUN_1402ab150(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    void Clear()
    {
        if (allocator.data) {
            base.size = 0;
        }
    }

    void RemoveAt(uint32_t index)
    {
        if (base.size == 1) {
            Clear();
        } else {
            base.MoveItems(allocator.data, index, index + 1, base.size - index - 1, sizeof(void*));
            --base.size;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::FUN_1402ab150(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    RemoveAt(index);
    if (base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace f4m_1402ab150

// @f4 0x1402ab1f0
namespace f4m_1402ab1f0 {
struct ColorValue {
    uint32_t a; // +0x0
    uint32_t b; // +0x4
    uint32_t c; // +0x8
    uint32_t d; // +0xc
    uint32_t e; // +0x10
    uint32_t f; // +0x14
};

struct VoltIter {
    __int64 volatile ptr; // +0x0
};

struct Iter {
    ColorValue* ptr; // +0x0
    Iter(ColorValue* p) : ptr(p) {}
};

class NodeArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Iter FUN_1402ab1f0(const VoltIter& it);
};

Iter NodeArray::FUN_1402ab1f0(const VoltIter& it)
{
    uint32_t index = (uint32_t)(((__int64)it.ptr - (__int64)data) / (__int64)sizeof(ColorValue));
    if (size == 1) {
        if (data) size = 0;
    } else {
        MoveItems(data, index, index + 1, size - index - 1, sizeof(ColorValue));
        --size;
    }
    return Iter(size == 0 ? 0 : (ColorValue*)data + index);
}
}   // namespace f4m_1402ab1f0

// @f4 0x1402ab2b0
namespace f4m_1402ab2b0 {
// src: REASONED from the item movement and count update.
void EraseArrayElements(uint8_t* fields, uint32_t first) {
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    uint32_t oldCount = entries->size;
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    if (oldCount == 1) {
        if (heap->data) entries->size = 0;
        return;
    }
    entries->MoveItems(heap->data, first, first + 1, oldCount - first - 1, 8);
    --entries->size;
}
}   // namespace f4m_1402ab2b0

// @f4 0x1402ab300
namespace f4m_1402ab300 {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator FUN_1402ab300(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::FUN_1402ab300(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    uint32_t count = base.size - index - 1;
    uint32_t moved = 1;
    if (count < moved) {
        moved = count;
    }
    base.MoveItems(allocator.data, index, base.size - moved, moved, sizeof(void*));
    if (--base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace f4m_1402ab300

// @f4 0x1402ab390
namespace f4m_1402ab390 {
struct BGSCharacterTint_Entry;  // BGSCharacterTint::Entry

// BSTArray<BGSCharacterTint::Entry*, BSTArrayHeapAllocator>
struct BGSCharacterTint_EntryPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1402ab390(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BGSCharacterTint_EntryPtrArray::FUN_1402ab390(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, sizeof(BGSCharacterTint_Entry*));
    size -= count;
}
}   // namespace f4m_1402ab390

// @f4 0x1402ab3f0
namespace f4m_1402ab3f0 {
struct Item_1402ab3f0 {
    uint8_t unk00[0x18];
};

struct Arr_1402ab3f0 {
    Item_1402ab3f0* data;
    uint32_t capacity;
    uint32_t unk0C;
    BSTArrayBase base;
};

Item_1402ab3f0** FUN_1402ab3f0(Arr_1402ab3f0* arr, Item_1402ab3f0** out, Item_1402ab3f0** pos) {
    uint32_t size = arr->base.size;
    intptr_t idx = *pos - arr->data;
    uint32_t moveCount = 1;
    if (size - (uint32_t)idx - 1 < moveCount) {
        moveCount = size - (uint32_t)idx - 1;
    }
    arr->base.MoveItems(arr->data, (uint32_t)idx, size - moveCount, moveCount, sizeof(Item_1402ab3f0));
    arr->base.size--;
    if (arr->base.size == 0) {
        *out = 0;
    } else {
        *out = &arr->data[(uint32_t)idx];
    }
    return out;
}
}   // namespace f4m_1402ab3f0

// @f4 0x1402ab4a0
namespace f4m_1402ab4a0 {
struct BGSCharacterTint_Template_Palette_ColorValue;  // BGSCharacterTint::Template::Palette::ColorValue

// BSTArray<BGSCharacterTint::Template::Palette::ColorValue, BSTArrayHeapAllocator>
struct BGSCharacterTint_Template_Palette_ColorValueArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1402ab4a0(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BGSCharacterTint_Template_Palette_ColorValueArray::FUN_1402ab4a0(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, 24  /* sizeof(BGSCharacterTint::Template::Palette::ColorValue) */);
    size -= count;
}
}   // namespace f4m_1402ab4a0

// @f4 0x1402ab500
namespace f4m_1402ab500 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_1402ab500(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_1402ab500(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 24);
}
}   // namespace f4m_1402ab500

// @f4 0x1402ab550
namespace f4m_1402ab550 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* FUN_1402aac50(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

bool FUN_1402ab550(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = FUN_1402aac50(table, entries);
            uint32_t residentHash;
            FUN_141b10830(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace f4m_1402ab550

// @f4 0x1402ab6a0
namespace f4m_1402ab6a0 {
struct HashMap_1402ab6a0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_1402a9310(HashMap_1402ab6a0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_1402aafc0(HashMap_1402ab6a0* map);

void FUN_1402ab6a0(HashMap_1402ab6a0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1402a9310(map, map->entries, keyHash, key, value, &result))
        FUN_1402aafc0(map);
}
}   // namespace f4m_1402ab6a0

// @f4 0x1402ab750
namespace f4m_1402ab750 {
extern "C" bool FUN_141b10ff0(void *self, unsigned int count, unsigned int elementSize);
extern "C" bool FUN_141b11070(void *self, unsigned int count, unsigned int old, unsigned int a4,
                              unsigned int a5, unsigned int elementSize);
extern "C" void FUN_1402aaa40(void *self, unsigned int old, unsigned int added);

struct VectorStub
{
    void *data;
    unsigned int capacity;
    unsigned int unk0c;
    unsigned int count;

    bool FUN_1402ab750(unsigned int wanted);
};

bool VectorStub::FUN_1402ab750(unsigned int wanted)
{
    bool ok = true;

    if (!wanted) {
        if (this->data)
            this->count = 0;
    } else if (wanted == this->count) {
        ok = true;
    } else {
        unsigned count = this->count;

        if (wanted > this->capacity) {
            ok = this->capacity == 0 ? FUN_141b10ff0(this, wanted, 24) : FUN_141b11070(this, wanted, count, 0, 0, 24);

            if (!ok)
                goto ret;

            count = this->count;
            FUN_1402aaa40(this, count, wanted - count);
        } else if (wanted >= count) {
            FUN_1402aaa40(this, count, wanted - count);
        }
    }

    this->count = wanted;
ret:
    return ok;
}
}   // namespace f4m_1402ab750

// @f4 0x1402abb20
namespace f4m_1402abb20 {
extern "C" void FUN_140d0a110(void* self, uint32_t newCapacity);

struct Buffer_1402abb20 {
    uint64_t unk00;
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

extern "C" void FUN_1402abb20(uint32_t* value, Buffer_1402abb20* buffer)
{
    uint32_t newSize = buffer->size + 4;
    uint32_t val = *value;
    if (newSize > buffer->capacity) {
        FUN_140d0a110(buffer, newSize);
    }
    uint32_t size = buffer->size;
    uint8_t* data = buffer->data;
    *reinterpret_cast<uint32_t*>(data + size) = val;
    buffer->size = newSize;
}
}   // namespace f4m_1402abb20

// @f4 0x1402abb70
namespace f4m_1402abb70 {
class BGSLoadGameBuffer;
void FUN_140d06e20(BGSLoadGameBuffer* buffer, void* destination, uint32_t byteCount, uint32_t elementSize);

// src: save-game callers pass a four-byte field to the buffer's LoadDataEndian routine.
void LoadFourByteField(uint32_t& field, BGSLoadGameBuffer* buffer)
{
    FUN_140d06e20(buffer, &field, sizeof(field), sizeof(field));
}
}   // namespace f4m_1402abb70

// @f4 0x1402abb90
namespace f4m_1402abb90 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_1402abb90(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1402abb90

// @f4 0x1402abbb0
namespace f4m_1402abbb0 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_1402abbb0(void **item);
};

bool HolderStub::FUN_1402abbb0(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_1402abbb0

// @f4 0x1402abbf0
namespace f4m_1402abbf0 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int FUN_1402abbf0(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_1402abbf0

// @f4 0x1402abc20
namespace f4m_1402abc20 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int FUN_1402abc20(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_1402abc20

// @f4 0x1402abc50
namespace f4m_1402abc50 {
struct Object
{
	void** pVtable;
	char pad08[0x40];
	unsigned char uiValue;
};
extern void* DAT_142c6ae18[];
void FUN_140579ee0(Object* apThis);

Object* FUN_1402abc50(Object* apThis)
{
	FUN_140579ee0(apThis);
	apThis->pVtable = DAT_142c6ae18;
	apThis->uiValue = 1;
	return apThis;
}
}   // namespace f4m_1402abc50

// @f4 0x1402abc80
namespace f4m_1402abc80 {
struct Object
{
	void** pVtable;
	char pad08[0x40];
	unsigned char uiValue;
};
extern void* DAT_142c6ae18[];
void FUN_140579f40(Object* apThis);

Object* FUN_1402abc80(Object* apThis)
{
	FUN_140579f40(apThis);
	apThis->pVtable = DAT_142c6ae18;
	apThis->uiValue = 1;
	return apThis;
}
}   // namespace f4m_1402abc80

// @f4 0x1402abcb0
namespace f4m_1402abcb0 {
struct Object
{
	void** pVtable;
	char pad08[0x40];
	unsigned char uiValue;
};
extern void* DAT_142c6ae18[];
void FUN_140579fb0(Object* apThis);

Object* FUN_1402abcb0(Object* apThis)
{
	FUN_140579fb0(apThis);
	apThis->pVtable = DAT_142c6ae18;
	apThis->uiValue = 1;
	return apThis;
}
}   // namespace f4m_1402abcb0

// @f4 0x1402abd00
namespace f4m_1402abd00 {
struct RecordReader;
struct AliasRecord
{
    uint8_t aliasState[0x48];
    uint8_t limit;

    bool FUN_1402abd00(RecordReader* reader);
};

uint32_t FUN_1401316e0(RecordReader* reader);
bool FUN_140131730(RecordReader* reader);
bool FUN_1401317f0(RecordReader* reader, void* destination, uint32_t bytes);
bool FUN_14057b9d0(AliasRecord* alias, RecordReader* reader);

bool AliasRecord::FUN_1402abd00(RecordReader* reader)
{
    bool advanced;
    if (FUN_1401316e0(reader) != 'SCLA')
        goto invalidTag;
    advanced = FUN_140131730(reader);
    if (!advanced)
        goto finished;
    if (FUN_1401316e0(reader) != 'IMLA')
        goto invalidTag;
    FUN_1401317f0(reader, &limit, sizeof(limit));
    advanced = FUN_140131730(reader);
    if (!advanced)
        goto finished;
    if (FUN_1401316e0(reader) == 'TSLA')
        return FUN_14057b9d0(this, reader);

invalidTag:
    advanced = false;
finished:
    return advanced;
}
}   // namespace f4m_1402abd00
