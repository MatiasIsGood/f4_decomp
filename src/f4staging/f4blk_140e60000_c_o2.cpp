// src/f4staging/f4blk_140e60000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "TESForm.h"
#include "NiRefObject.h"

// @f4 0x140e6c020
namespace f4m_140e6c020 {
typedef void (*StoredCallback1)(uint64_t, uint64_t);
void FUN_141b114b0(uint64_t);

void FUN_140e6c020(int64_t argument1,char argument2)



{

  uint64_t *value1;

  uint64_t value2;

  

  value1 = *(uint64_t **)(argument1 + 8);

  if (value1 != (uint64_t *)0x0) {

    if (*(uint32_t *)(argument1 + 0x18) != 0) {

      value2 = (uint64_t)*(uint32_t *)(argument1 + 0x18);

      do {

        (*reinterpret_cast<const StoredCallback1*>(*value1))((uint64_t)(value1), (uint64_t)(0));

        value1 = value1 + 0xd;

        value2 = value2 - 1;

      } while (value2 != 0);

    }

    if (argument2 != '\0') {

      FUN_141b114b0((uint64_t)(argument1));

    }

    *(uint32_t *)(argument1 + 0x18) = 0;

  }

  return;

}
}   // namespace f4m_140e6c020

// @f4 0x140e6c090
namespace f4m_140e6c090 {
void FUN_141b11be0(void* self);

struct SmallArray_140e6c090
{
    uint32_t flags;         // 0x00: top bit set = storage is inline
    uint32_t pad04;
    void* storage;          // 0x08 (pointer, or inline storage start)
    uint32_t size;          // 0x10
};

void FUN_140e6c090(SmallArray_140e6c090* self, bool release)
{
    void* data = (self->flags & 0x80000000) ? (void*)&self->storage : self->storage;
    if (data)
    {
        if (release)
            FUN_141b11be0(self);
        self->size = 0;
    }
}
}   // namespace f4m_140e6c090

// @f4 0x140e6c0d0
namespace f4m_140e6c0d0 {
extern "C" void FUN_141b41e60(void* str);
extern "C" void FUN_141b138c0(void* q, void* page);

struct Item_140e6c0d0 {
    uint64_t a;
    uint64_t b;
    ~Item_140e6c0d0() {
        FUN_141b41e60(this);
    }
};

struct Page_140e6c0d0 {
    Item_140e6c0d0 items[16];
    Page_140e6c0d0* next;
};

struct ChunkQueue_140e6c0d0 {
    uint64_t unk00;
    Page_140e6c0d0* head;
    Page_140e6c0d0** tailNext;
    Page_140e6c0d0* tail;
    Page_140e6c0d0* freeList;
    Item_140e6c0d0* headPtr;
    Item_140e6c0d0* curItem;
    uint32_t count;

    void PopFrontPage(Page_140e6c0d0* cur, Page_140e6c0d0* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            FUN_141b138c0(this, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Destroys queued string items and optionally frees active and free-list pages.
// src: reasoned name
void ChunkQueue_140e6c0d0::Clear(bool freePages) {
    while (count != 0) {
        curItem->~Item_140e6c0d0();
        Page_140e6c0d0* cur = head;
        ++curItem;
        if (curItem >= &cur->items[16]) {
            PopFrontPage(cur, cur->next, freePages);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next, freePages);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    if (freePages) {
        while (freeList != NULL) {
            Page_140e6c0d0* next = freeList->next;
            FUN_141b138c0(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace f4m_140e6c0d0

// @f4 0x140e6c230
namespace f4m_140e6c230 {
extern "C" void FUN_141b41e60(void* p);
extern "C" void FUN_140e6db20(void* self, uint8_t flag);

struct Cls_140e6c230 {
    uint8_t unk00[8];
    uint64_t unk08;
    uint8_t unk10[0x20];
    uint64_t unk30;
    int32_t unk38;
};

extern "C" void FUN_140e6c230(Cls_140e6c230* self, uint8_t flag)
{
    FUN_141b41e60(reinterpret_cast<void*>(self->unk30));
    uint64_t limit = self->unk08 + 0x100;
    self->unk30 += 0x10;
    if (self->unk30 >= limit) {
        FUN_140e6db20(self, flag);
    }
    --self->unk38;
}
}   // namespace f4m_140e6c230

// @f4 0x140e6c2c0
namespace f4m_140e6c2c0 {
void FUN_1414a5bd0(void* element);

struct ElementArray
{
    uint32_t flags;
    uint8_t unknown004[4];
    void* elements;
};

void FUN_140e6c2c0(ElementArray* object, uint32_t index, uint32_t count)
{
    void** elements;
    if (object->flags & 0x80000000)
        elements = &object->elements;
    else
        elements = (void**)object->elements;
    void** current = elements + index;
    for (uint32_t i = 0; i < count; ++i)
    {
        if (current != NULL)
            FUN_1414a5bd0(current);
        ++current;
    }
}
}   // namespace f4m_140e6c2c0

// @f4 0x140e6c320
namespace f4m_140e6c320 {
void FUN_1402f7b50(void* item, uint32_t zero0, uint32_t zero1);

struct Slot_140e6c320
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t unk18;
    uint32_t pad1C;
    uint64_t unk20;
};

struct SlotTable_140e6c320
{
    Slot_140e6c320* slots;
};

void FUN_140e6c320(SlotTable_140e6c320* table, uint32_t startIndex, uint32_t count)
{
    Slot_140e6c320* slot = &table->slots[startIndex];
    for (uint32_t i = 0; i < count; ++i)
    {
        if (slot != nullptr)
        {
            FUN_1402f7b50(slot, 0, 0);
            slot->unk10 = 0;
            slot->unk18 = -1;
            slot->unk20 = 0;
        }
        ++slot;
    }
}
}   // namespace f4m_140e6c320

// @f4 0x140e6c3b0
namespace f4m_140e6c3b0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140e6c3b0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140e6c3b0

// @f4 0x140e6c410
namespace f4m_140e6c410 {
extern "C" long _InterlockedDecrement(long volatile* value);

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount() {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis();
    }

private:
    long refCount;
};

template <class T> class NiPointer {
public:
    ~NiPointer() {
        if (ptr)
            ptr->DecRefCount();
    }

private:
    T* ptr;
};

class ActorKnowledge : public NiRefObject {};
template <class First, class Second> struct BSTTuple {
    First first;
    Second second;
};

template <class T, class Allocator> class BSTArray;
template <> class BSTArray<BSTTuple<unsigned int, NiPointer<ActorKnowledge> >, BSTArrayHeapAllocator>
    : public BSTArrayHeapAllocator, public BSTArrayBase {
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

// src: PC_PDB_2019 0x140e6c410
void BSTArray<BSTTuple<unsigned int, NiPointer<ActorKnowledge> >, BSTArrayHeapAllocator>::DestructItems(unsigned int aiStartIndex, unsigned int aiCount)
{
    typedef BSTTuple<unsigned int, NiPointer<ActorKnowledge> > Element;
    Element* first = static_cast<Element*>(data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i)
        first[i].~Element();
}
}   // namespace f4m_140e6c410

// @f4 0x140e6c460
namespace f4m_140e6c460 {
void FUN_141b41e60(void* entry);

struct Entry
{
    void* unk00;
    void* unk08;
};

struct Owner
{
    Entry* entries;
};

void FUN_140e6c460(Owner* owner, uint32_t index, uint32_t count)
{
    Entry* entry = &owner->entries[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        FUN_141b41e60(entry);
        ++entry;
    }
}
}   // namespace f4m_140e6c460

// @f4 0x140e6c4b0
namespace f4m_140e6c4b0 {
struct Item_140e6c4b0 {
    virtual void unk00(int flags);
    uint8_t unk08[0x68 - 8];
};

struct Owner_140e6c4b0 {
    uint64_t field00;
    Item_140e6c4b0* items;
};

void FUN_140e6c4b0(Owner_140e6c4b0* owner, uint32_t index, uint32_t count)
{
    Item_140e6c4b0* item = owner->items + index;
    for (uint32_t i = 0; i < count; ++i)
    {
        item->unk00(0);
        ++item;
    }
}
}   // namespace f4m_140e6c4b0

// @f4 0x140e6c500
namespace f4m_140e6c500 {
class DetectionListener;

// src: RTTI (slot 3 of DetectionListener's vtable, shared with 1 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140e6c500(DetectionListener* object)
{
}
}   // namespace f4m_140e6c500

// @f4 0x140e6c510
namespace f4m_140e6c510 {
// Virtual function slot 3 of the standard detection listener (RTTI): raises the
// "detected" bit at +0x48 of the listener it is handed.
// src: RTTI

class StandardDetectionListener
{
public:
    virtual void slot00();
    virtual void slot01();
    virtual void slot02();
    virtual void MarkDetected(void* listener);
};

void StandardDetectionListener::MarkDetected(void* listener)
{
    unsigned int* state = static_cast<unsigned int*>(listener);
    state[0x48 / 4] |= 2;
}
}   // namespace f4m_140e6c510

// @f4 0x140e6c520
namespace f4m_140e6c520 {
// Virtual function slot 3 of the standard detection listener (RTTI): clears the
// "detected" bit at +0x48 of the listener it is handed.
// src: RTTI

class StandardDetectionListener
{
public:
    virtual void slot00();
    virtual void slot01();
    virtual void slot02();
    virtual void ClearDetected(void* listener);
};

void StandardDetectionListener::ClearDetected(void* listener)
{
    unsigned int* state = static_cast<unsigned int*>(listener);
    state[0x48 / 4] &= 0xfffffffd;
}
}   // namespace f4m_140e6c520

// @f4 0x140e6c530
namespace f4m_140e6c530 {
class RefCounted
{
public:
    virtual void unknown000();
    virtual void unknown008();

    long refCount;
    uint8_t unknown00C[0x40];
    int16_t unknown04C;
    int16_t unknown04E;
};

struct Holder
{
    uint8_t unknown000[0x28];
    RefCounted* object;
};

bool FUN_140e61e40(Holder* holder);

int FUN_140e6c530(void* context, Holder* holder)
{
    RefCounted* object = holder->object;
    int result = 3;
    if (object != NULL)
    {
        _InterlockedIncrement(&object->refCount);
        int16_t value = object->unknown04E;
        if (object->unknown04C > value)
            value = object->unknown04C;
        if (value >= 0)
        {
            if (!FUN_140e61e40(holder))
                result = 0;
        }
        if (_InterlockedDecrement(&object->refCount) == 0)
            object->unknown008();
    }
    return result;
}
}   // namespace f4m_140e6c530

// @f4 0x140e6c590
namespace f4m_140e6c590 {
extern void* DAT_145ac64f0;
void FUN_140d5eb10(void*, void*);

void FUN_140e6c590(void* apArg1)
{
    FUN_140d5eb10(DAT_145ac64f0, apArg1);
}
}   // namespace f4m_140e6c590

// @f4 0x140e6c5a0
namespace f4m_140e6c5a0 {
struct Page
{
    unsigned char data[0x100];
    Page* next;
};

struct Position
{
    Position(unsigned char* where, void* owner) : where(where), owner(owner) {}

    unsigned char* where;
    void* owner;
};

struct PagedBuffer
{
    uint8_t unknown000[0x18];
    Page* page;
    uint8_t unknown020[0x8];
    unsigned char* start;

    Position FUN_140e6c5a0() const;
};

Position PagedBuffer::FUN_140e6c5a0() const
{
    unsigned char* where = start;
    if (page && where >= page->data + 0x100 && page->next)
        where = page->next->data;
    return Position(where, 0);
}
}   // namespace f4m_140e6c5a0

// @f4 0x140e6c5e0
namespace f4m_140e6c5e0 {
// Does nothing (an empty override or callback).
void FUN_140e6c5e0()
{
}
}   // namespace f4m_140e6c5e0

// @f4 0x140e6c5f0
namespace f4m_140e6c5f0 {
struct Object_140e6c5f0
{
    bool FUN_140e6c5f0() const;

    uint8_t unk00[0x2A];
    uint16_t unkBits : 12; // 0x2A
    uint16_t flag : 1;    // bit 12
};

// Returns flag bit 12.
bool Object_140e6c5f0::FUN_140e6c5f0() const
{
    return flag;
}
}   // namespace f4m_140e6c5f0

// @f4 0x140e6c600
namespace f4m_140e6c600 {
// FUN_140e6c600: returns the address of entry a_index of the 8-byte array whose data is at +0x00.
// src: reasoned (name unknown)
struct Object_140e6c600 {
    uint64_t* data;  // 00

    uint64_t* FUN_140e6c600(uint32_t a_index);
};

uint64_t* Object_140e6c600::FUN_140e6c600(uint32_t a_index)
{
    return &data[a_index];
}
}   // namespace f4m_140e6c600

// @f4 0x140e6c610
namespace f4m_140e6c610 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_140e6c680(void*);

void FUN_140e6c610(Object* apArg1)
{
    FUN_140e6c680(&apArg1->m8);
}
}   // namespace f4m_140e6c610

// @f4 0x140e6c620
namespace f4m_140e6c620 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_140e6c620(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_140e6c620(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_140e6c620

// @f4 0x140e6c680
namespace f4m_140e6c680 {
extern "C" {
void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool FUN_140e6c680(uint8_t* self, const uint64_t* keyPtr, uint32_t* outVal) {
    uint32_t hash;
    FUN_141b10830(&hash, *keyPtr, 0);
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    uint8_t* found = nullptr;
    if (table != nullptr) {
        uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
        uint8_t* cur = table + static_cast<uint64_t>(hash & (cap - 1)) * 0x18;
        if (cur != nullptr && *reinterpret_cast<void* const*>(cur + 0x10) != nullptr) {
            uint64_t key = *keyPtr;
            do {
                if (*reinterpret_cast<const uint64_t*>(cur) == key) {
                    found = cur;
                    break;
                }
                cur = *reinterpret_cast<uint8_t* const*>(cur + 0x10);
            } while (cur != nullptr && cur != *reinterpret_cast<uint8_t* const*>(self + 0x10));
        }
    }
    bool ok = (found != nullptr);
    if (ok) {
        *outVal = *reinterpret_cast<const uint32_t*>(found + 8);
    }
    return ok;
}
}   // namespace f4m_140e6c680

// @f4 0x140e6c740
namespace f4m_140e6c740 {
// src: RTTI (class key)
class TESRace;

// Two values kept together in the chatter range table.  src: reasoned (8 bytes, copied whole)
struct ChatterRange {
    float minValue;
    float maxValue;
};

// CRC-32 hashes.  src: modding community (Buffout 4 PDB)
struct BSCRC32 {
    // BSCRC32::GenerateCRC(uint&, unsigned __int64, uint)  // src: modding community (Buffout 4 PDB)
    static void FUN_141b10830(uint32_t& crc, uint64_t value, uint32_t start);
};

// One slot of the chatter-range hash table.  src: reasoned (key, value, next: 24 bytes)
struct ChatterRangeEntry {
    const TESRace* key;
    ChatterRange value;
    ChatterRangeEntry* next;
};

// A hash table from race to chatter range.  src: reasoned (the BSTScatterTable layout: capacity at +0x0C, the end
// marker at +0x18, the entries at +0x28)
struct ChatterRangeMap {
    ChatterRangeEntry* Find(const TESRace* const& key) const
    {
        uint32_t hash;
        BSCRC32::FUN_141b10830(hash, reinterpret_cast<uint64_t>(key), 0);
        if (!entries) {
            return 0;
        }
        ChatterRangeEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry || !entry->next) {
            return 0;
        }
        while (entry && entry->key != key) {
            entry = entry->next;
            if (entry && entry == sentinel) {
                return 0;
            }
        }
        return entry;
    }

    uint64_t pad00;
    uint32_t pad08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    ChatterRangeEntry* sentinel;
    uint64_t pad20;
    ChatterRangeEntry* entries;
};

// The chatter range of each race.  src: reasoned (read by GetChatterMaxValue)
extern ChatterRangeMap DAT_143715fc0;

// src: RTTI
class TESRace {
public:
    float GetChatterMaxValue() const;
};

// The largest chatter value of this race, or 0.  src: modding community (Buffout 4 PDB)
float TESRace::GetChatterMaxValue() const
{
    float result = 0.0f;
    ChatterRangeEntry* entry = DAT_143715fc0.Find(this);
    if (entry) {
        ChatterRange values = entry->value;
        result = values.maxValue;
    }
    return result;
}
}   // namespace f4m_140e6c740

// @f4 0x140e6c7d0
namespace f4m_140e6c7d0 {
// src: RTTI (class key)
class TESRace;

// Two values kept together in the chatter range table.  src: reasoned (8 bytes, copied whole)
struct ChatterRange {
    float minValue;
    float maxValue;
};

// CRC-32 hashes.  src: modding community (Buffout 4 PDB)
struct BSCRC32 {
    // BSCRC32::GenerateCRC(uint&, unsigned __int64, uint)  // src: modding community (Buffout 4 PDB)
    static void FUN_141b10830(uint32_t& crc, uint64_t value, uint32_t start);
};

// One slot of the chatter-range hash table.  src: reasoned (key, value, next: 24 bytes)
struct ChatterRangeEntry {
    const TESRace* key;
    ChatterRange value;
    ChatterRangeEntry* next;
};

// A hash table from race to chatter range.  src: reasoned (the BSTScatterTable layout: capacity at +0x0C, the end
// marker at +0x18, the entries at +0x28)
struct ChatterRangeMap {
    ChatterRangeEntry* Find(const TESRace* const& key) const
    {
        uint32_t hash;
        BSCRC32::FUN_141b10830(hash, reinterpret_cast<uint64_t>(key), 0);
        if (!entries) {
            return 0;
        }
        ChatterRangeEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry || !entry->next) {
            return 0;
        }
        while (entry && entry->key != key) {
            entry = entry->next;
            if (entry && entry == sentinel) {
                return 0;
            }
        }
        return entry;
    }

    uint64_t pad00;
    uint32_t pad08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    ChatterRangeEntry* sentinel;
    uint64_t pad20;
    ChatterRangeEntry* entries;
};

// The chatter range of each race.  src: reasoned (read by GetChatterMinValue)
extern ChatterRangeMap DAT_143715fc0;

// src: RTTI
class TESRace {
public:
    float GetChatterMinValue() const;
};

// The smallest chatter value of this race, or 0.  src: modding community (Buffout 4 PDB)
float TESRace::GetChatterMinValue() const
{
    float result = 0.0f;
    ChatterRangeEntry* entry = DAT_143715fc0.Find(this);
    if (entry) {
        ChatterRange values = entry->value;
        result = values.minValue;
    }
    return result;
}
}   // namespace f4m_140e6c7d0

// @f4 0x140e6c910
namespace f4m_140e6c910 {
// The same machine code as BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedString,IBSTCreator<IProcedure>*,256,BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>>,256>>::GetNewEntry(BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>*) (0x140011ca0); the declarations below are named after that copy's types.

// BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure>*>: one slot of the hash table.
struct BSFixedStringIBSTCreatorIProcedureEntry {
    void* key;
    void* value;
    BSFixedStringIBSTCreatorIProcedureEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values IBSTCreator<IProcedure>*: the counts of a hash table.
struct BSFixedStringIBSTCreatorIProcedureEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringIBSTCreatorIProcedureEntry* FUN_140e6c910(BSFixedStringIBSTCreatorIProcedureEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorIProcedureEntry* BSFixedStringIBSTCreatorIProcedureEntryKernel::FUN_140e6c910(BSFixedStringIBSTCreatorIProcedureEntry* entries)
{
    BSFixedStringIBSTCreatorIProcedureEntry* entry = nullptr;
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
}   // namespace f4m_140e6c910

// @f4 0x140e6cb00
namespace f4m_140e6cb00 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void FUN_140e6cb00(uint32_t count);
};

void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::FUN_140e6cb00(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, count, 16);
}
}   // namespace f4m_140e6cb00

// @f4 0x140e6cb40
namespace f4m_140e6cb40 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void FUN_140e6cb40(uint32_t count);
};

void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::FUN_140e6cb40(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, count, 40);
}
}   // namespace f4m_140e6cb40

// @f4 0x140e6cba0
namespace f4m_140e6cba0 {
// addr: 0x140e6cba0
// src: PC_PDB_2019 0x140e6cba0
// src: public symbol name BSTArray<BSTTuple<unsigned int,NiPointer<ActorKnowledge> > >::Insert

// BSTArrayBase::InsertUninitialized
bool FUN_141b10e10(BSTArrayBase* self, const BSTArrayBase::IAllocatorFunctor& allocator, void* items, uint32_t capacity, uint32_t index, uint32_t itemSize);

struct ActorKnowledge_140e6cba0
{
    void* vtable;
    long refCount;
};

struct ActorKnowledgePtr_140e6cba0
{
    ActorKnowledgePtr_140e6cba0(const ActorKnowledgePtr_140e6cba0& rhs)
    {
        ptr = rhs.ptr;
        ActorKnowledge_140e6cba0* p = rhs.ptr;
        if (p)
            _InterlockedIncrement(&p->refCount);
        ptr = p;
    }

    ActorKnowledge_140e6cba0* ptr;
};

struct ActorKnowledgeTuple_140e6cba0
{
    uint32_t first;
    ActorKnowledgePtr_140e6cba0 second;
};

// inline forwarder for the uninitialized-slot insert
inline bool InsertUninit_140e6cba0(BSTArrayBase* self, const BSTArrayBase::IAllocatorFunctor& f, void* d, uint32_t c, uint32_t i, uint32_t sz)
{
    return FUN_141b10e10(self, f, d, c, i, sz);
}

struct ActorKnowledgeArray_140e6cba0
{
    bool FUN_140e6cba0(uint32_t aiIndex, const ActorKnowledgeTuple_140e6cba0& aValue);

    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

bool ActorKnowledgeArray_140e6cba0::FUN_140e6cba0(uint32_t aiIndex, const ActorKnowledgeTuple_140e6cba0& aValue)
{
    bool inserted = InsertUninit_140e6cba0(&base, BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&alloc), alloc.data, alloc.capacity, aiIndex, sizeof(ActorKnowledgeTuple_140e6cba0));
    if (inserted)
        new (&((ActorKnowledgeTuple_140e6cba0*)alloc.data)[aiIndex]) ActorKnowledgeTuple_140e6cba0(aValue);
    return inserted;
}
}   // namespace f4m_140e6cba0

// @f4 0x140e6cc30
namespace f4m_140e6cc30 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_140e6cc30(uint32_t count);
};

void FUN_141b10e10(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::FUN_140e6cc30(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10e10(this, functor, oldData, oldCapacity, count, 16);
}
}   // namespace f4m_140e6cc30

// @f4 0x140e6ccb0
namespace f4m_140e6ccb0 {
// Answers a yes/no question.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual bool Check() = 0;  // vtable +0x50
};

// An object with an optional part at +0x20.  src: reasoned name
struct Owner {
    char unknown000[0x20];
    Part* part;

    bool FUN_140e6ccb0() const;
};

// True when there is a part and it says yes.
bool Owner::FUN_140e6ccb0() const
{
    return part && part->Check();
}
}   // namespace f4m_140e6ccb0

// @f4 0x140e6cd90
namespace f4m_140e6cd90 {
struct QueuedDialogueType;  // QueuedDialogueType

// BSTArray<QueuedDialogueType*, BSTArrayHeapAllocator>
struct QueuedDialogueTypePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void QueuedDialogueTypePtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(QueuedDialogueType*));
}
}   // namespace f4m_140e6cd90

// @f4 0x140e6cdc0
namespace f4m_140e6cdc0 {
struct BSTTupleUintNiPointerActorKnowledge;  // BSTTuple<uint,NiPointer<ActorKnowledge>>

// BSTArray<BSTTuple<uint,NiPointer<ActorKnowledge>>, BSTArrayHeapAllocator>
struct BSTTupleUintNiPointerActorKnowledgeArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTTupleUintNiPointerActorKnowledgeArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 16  /* sizeof(BSTTuple<uint,NiPointer<ActorKnowledge>>) */);
}
}   // namespace f4m_140e6cdc0

// @f4 0x140e6cdf0
namespace f4m_140e6cdf0 {
// Does nothing (an empty override or callback).
void FUN_140e6cdf0()
{
}
}   // namespace f4m_140e6cdf0

// @f4 0x140e6ce00
namespace f4m_140e6ce00 {
// src: reasoned - address of subobject at 0x100
void* FUN_140e6ce00(void* self)
{
    return (char*)self + 0x100;
}
}   // namespace f4m_140e6ce00

// @f4 0x140e6ce10
namespace f4m_140e6ce10 {
// src: reasoned - address of subobject at 0x100
void* FUN_140e6ce10(void* self)
{
    return (char*)self + 0x100;
}
}   // namespace f4m_140e6ce10

// @f4 0x140e6ce20
namespace f4m_140e6ce20 {
class Actor;
class TESObjectREFR;
class BSHandleRefObject : public NiRefObject {
public:
  void DecRefCount() {
    if ((_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) &
         0x3ff) == 0)
      DeleteThis();
  }
  unsigned int QRefCount() const { return m_uiRefCount; }
};

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  NiPointer(T* object) : m_pObject(object) { if (object) object->IncRefCount(); }
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  unsigned iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectRefHandle;

struct HandleEntry {
  unsigned int iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry DAT_1438cd030[];

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
      NiPointer<T> &spSmartPointerOut) {
    if (aHandle.iBits) {
      unsigned int uiIndex = aHandle.iBits & 0x1fffff;
      unsigned int uiAge = aHandle.iBits & 0x3e00000;
      HandleEntry &rEntry = DAT_1438cd030[uiIndex];
      spSmartPointerOut = static_cast<T *>(rEntry.pObject);
      if (!(rEntry.iHandleEntryBits & 0x4000000) ||
          (rEntry.iHandleEntryBits & 0x3e00000) != uiAge ||
          (spSmartPointerOut->QRefCount() >> 11) != uiIndex) {
        spSmartPointerOut = 0;
      }
    } else
      spSmartPointerOut = 0;
    return spSmartPointerOut.m_pObject != 0;
  }
};

class NiNode;
class NiAVObject : public NiRefObject {
public:
    virtual const class NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    char objectNetState[0x28 - 0x10];
    NiNode* m_pkParent;
};
class NiNode : public NiAVObject {
public:
    virtual void nodeSlot5();
    virtual void nodeSlot6();
    virtual void nodeSlot7();
    virtual void nodeSlot8();
    virtual void nodeSlot9();
    virtual void nodeSlot10();
    virtual void nodeSlot11();
    virtual void nodeSlot12();
    virtual void nodeSlot13();
    virtual void nodeSlot14();
    virtual void nodeSlot15();
    virtual void nodeSlot16();
    virtual void nodeSlot17();
    virtual void nodeSlot18();
    virtual void nodeSlot19();
    virtual void nodeSlot20();
    virtual void nodeSlot21();
    virtual void nodeSlot22();
    virtual void nodeSlot23();
    virtual void nodeSlot24();
    virtual void nodeSlot25();
    virtual void nodeSlot26();
    virtual void nodeSlot27();
    virtual void nodeSlot28();
    virtual void nodeSlot29();
    virtual void nodeSlot30();
    virtual void nodeSlot31();
    virtual void nodeSlot32();
    virtual void nodeSlot33();
    virtual void nodeSlot34();
    virtual void nodeSlot35();
    virtual void nodeSlot36();
    virtual void nodeSlot37();
    virtual void nodeSlot38();
    virtual void nodeSlot39();
    virtual void nodeSlot40();
    virtual void nodeSlot41();
    virtual void nodeSlot42();
    virtual void nodeSlot43();
    virtual void nodeSlot44();
    virtual void nodeSlot45();
    virtual void nodeSlot46();
    virtual void nodeSlot47();
    virtual void nodeSlot48();
    virtual void nodeSlot49();
    virtual void nodeSlot50();
    virtual void nodeSlot51();
    virtual void nodeSlot52();
    virtual void nodeSlot53();
    virtual void nodeSlot54();
    virtual void nodeSlot55();
    virtual void nodeSlot56();
    virtual void nodeSlot57();
    virtual void nodeSlot58();
    virtual void nodeSlot59();
    virtual void nodeSlot60();
    virtual void DetachChild(NiAVObject*);
};
class BSFaceGenAnimationData {
public:
    void CopyDataForCharGen(BSFaceGenAnimationData*);
};
class BSFaceGenNiNode : public NiNode {
public:
    char nodeAndRotation[0x170 - 0x30];
    BSFaceGenAnimationData* spAnimationData;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    virtual void referenceSlot74();
    virtual void referenceSlot75();
    virtual void referenceSlot76();
    virtual void referenceSlot77();
    virtual void referenceSlot78();
    virtual void referenceSlot79();
    virtual void referenceSlot80();
    virtual void referenceSlot81();
    virtual void referenceSlot82();
    virtual void referenceSlot83();
    virtual void referenceSlot84();
    virtual void referenceSlot85();
    virtual void referenceSlot86();
    virtual void referenceSlot87();
    virtual void referenceSlot88();
    virtual void referenceSlot89();
    virtual void referenceSlot90();
    virtual void referenceSlot91();
    virtual void referenceSlot92();
    virtual void referenceSlot93();
    virtual void referenceSlot94();
    virtual void referenceSlot95();
    virtual void referenceSlot96();
    virtual void referenceSlot97();
    virtual void referenceSlot98();
    virtual void referenceSlot99();
    virtual void referenceSlot100();
    virtual void referenceSlot101();
    virtual void referenceSlot102();
    virtual void referenceSlot103();
    virtual void referenceSlot104();
    virtual void referenceSlot105();
    virtual void referenceSlot106();
    virtual void referenceSlot107();
    virtual void referenceSlot108();
    virtual void referenceSlot109();
    virtual void referenceSlot110();
    virtual void referenceSlot111();
    virtual void referenceSlot112();
    virtual void referenceSlot113();
    virtual void referenceSlot114();
    virtual void referenceSlot115();
    virtual void referenceSlot116();
    virtual void referenceSlot117();
    virtual void referenceSlot118();
    virtual void referenceSlot119();
    virtual void referenceSlot120();
    virtual void referenceSlot121();
    virtual void referenceSlot122();
    virtual void referenceSlot123();
    virtual void referenceSlot124();
    virtual void referenceSlot125();
    virtual void referenceSlot126();
    virtual void referenceSlot127();
    virtual void referenceSlot128();
    virtual BSFaceGenNiNode* GetFaceNodeSkinned();
    virtual void referenceSlot130();
    virtual void referenceSlot131();
    virtual void referenceSlot132();
    virtual void referenceSlot133();
    virtual void referenceSlot134();
    virtual void referenceSlot135();
    virtual void referenceSlot136();
    virtual void referenceSlot137();
    virtual void referenceSlot138();
    virtual void referenceSlot139();
    virtual NiAVObject* Get3D() const;
};
class Actor : public TESObjectREFR {
public:
    char actorState[0x300 - 0x30];
    class AIProcess* pCurrentProcess;
};
class BSFaceGenPendingHeadData {
public:
    virtual void PostProcess();
    char queuedTask[0x60 - 8];
    class TESNPC* pNPC;
    ObjectRefHandle hActor;
    void* hFaceGenGeom;
    BSFaceGenNiNode* spFaceNode;
    bool bChargen, bPrepareForShaders, bCreated, bCustomizationPending, bForceBake, bUpdateBodyTint;
    void Attach(TESObjectREFR*);
};
class HighProcessData {
public:
    char highProcessState[0x26c];
    unsigned uiEyeTrackHandle;
    char animationState[0x59b - 0x270];
    bool bFaceGenLoadPending;
};
class AIProcess {
public:
    class PendingActorHeadData : public BSFaceGenPendingHeadData {
    public:
        unsigned short usUpdateFlags;
        virtual void PostProcess() throw();
    };
    void* pMiddleLow;
    void* pMiddleHigh;
    HighProcessData* pHigh;
    BSFaceGenAnimationData* GetFaceAnimationData(Actor&);
    unsigned short GetAll3DUpdateFlags() const;
    void ClearAll3DUpdateFlags();
    void SetFaceSkinnedNode(BSFaceGenNiNode*);
    void ClearFaceAnimationData();
    void ResetEyeTracking(Actor*);
private:
    void DoUpdate3dModel(Actor*, unsigned short);
};
class NiPoint2;
extern NiPoint2 DAT_145ac7500;
extern const unsigned DAT_142d1076c;
namespace EyeTrackingService { void RemoveEyeTarget(unsigned&, NiPoint2*); }
namespace BSClothUtils { bool RemoveClothFromWorld(NiAVObject&); }


// src: PC_PDB_2019 0x140e6ce20
void AIProcess::PendingActorHeadData::PostProcess() throw() {
    ObjectRefHandle actorHandle = hActor;
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(actorHandle, spref);
    Actor* actor = 0;
    if (spref) actor = spref->cFormType == 0x41 ? static_cast<Actor*>(spref.m_pObject) : 0;
    if (actor && actor->pCurrentProcess) {
        AIProcess* process = actor->pCurrentProcess;
        if (spFaceNode) {
            BSFaceGenAnimationData* anim = spFaceNode->spAnimationData;
            if (anim) anim->CopyDataForCharGen(process->GetFaceAnimationData(*actor));
        }
        usUpdateFlags |= process->GetAll3DUpdateFlags();
        usUpdateFlags &= ~0xc;
        process->ClearAll3DUpdateFlags();
        process->DoUpdate3dModel(actor, usUpdateFlags & 0x20);
        if (process->pHigh && process->pHigh->uiEyeTrackHandle != DAT_142d1076c) {
            EyeTrackingService::RemoveEyeTarget(process->pHigh->uiEyeTrackHandle, &DAT_145ac7500);
            process->pHigh->uiEyeTrackHandle = DAT_142d1076c;
        }
        NiPointer<NiAVObject> root = actor->Get3D();
        if (root && root->IsNode()) {
            BSFaceGenNiNode* face = actor->GetFaceNodeSkinned();
            if (face && face->m_pkParent) {
                process->SetFaceSkinnedNode(0);
                BSClothUtils::RemoveClothFromWorld(*face);
                face->m_pkParent->DetachChild(face);
            }
        }
        process->ClearFaceAnimationData();
        Attach(spref);
        process->ResetEyeTracking(actor);
        process->DoUpdate3dModel(actor, usUpdateFlags & 0x113);
        if (process->pHigh)
            process->pHigh->bFaceGenLoadPending = false;
    }
}
}   // namespace f4m_140e6ce20
