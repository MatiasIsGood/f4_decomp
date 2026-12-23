// src/f4staging/f4blk_140610000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x14061e020
namespace f4m_14061e020 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_14061e020(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14061e020

// @f4 0x14061e0c0
namespace f4m_14061e0c0 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// The slot a hash maps to.
inline ScatterEntry24* SlotFor(const ScatterTable24* table, ScatterEntry24* entries, uint32_t hash)
{
    return &entries[hash & (table->capacity - 1)];
}

// src: reasoned name. Looks up key in the chain for hash; returns its entry, or NULL.
ScatterEntry24* FUN_14061e0c0(ScatterTable24* table, ScatterEntry24* entries, uint32_t hash, const uint64_t* key)
{
    ScatterEntry24* result = NULL;
    if (entries) {
        ScatterEntry24* entry = SlotFor(table, entries, hash);
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}
}   // namespace f4m_14061e0c0

// @f4 0x14061e120
namespace f4m_14061e120 {
extern "C" {
void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool FUN_14061e120(uint8_t* self, const uint64_t* keyPtr, uint32_t* outVal) {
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
}   // namespace f4m_14061e120

// @f4 0x14061e1c0
namespace f4m_14061e1c0 {
struct Object;

struct Object
{
    uint8_t pad0[0x70];
    unsigned char m70; // +0x70
};

int FUN_141b42170(void*);

void FUN_14061e1c0(Object* apArg1)
{
    FUN_141b42170(&apArg1->m70);
}
}   // namespace f4m_14061e1c0

// @f4 0x14061e1d0
namespace f4m_14061e1d0 {
enum class ENUM_FORM_ID : int32_t;
template <class Form, ENUM_FORM_ID ID>
class ConcreteFormFactory;
class TESTopic;

const ENUM_FORM_ID kDIAL = static_cast<ENUM_FORM_ID>(0x4E);

// src: RTTI and the modding community form factory interface
ENUM_FORM_ID GetFormID(const ConcreteFormFactory<TESTopic, kDIAL>*)
{
    return kDIAL;
}
}   // namespace f4m_14061e1d0

// @f4 0x14061e1e0
namespace f4m_14061e1e0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_14061e1e0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14061e1e0

// @f4 0x14061e1f0
namespace f4m_14061e1f0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint16_t unk40;
};

unsigned int FUN_14061e1f0(UnkObject* self) {
    return self->unk40;
}
}   // namespace f4m_14061e1f0

// @f4 0x14061e200
namespace f4m_14061e200 {
// Returns the object itself.
void* FUN_14061e200(void* self) { return self; }
}   // namespace f4m_14061e200

// @f4 0x14061e210
namespace f4m_14061e210 {
// Returns the object itself.
void* FUN_14061e210(void* self) { return self; }
}   // namespace f4m_14061e210

// @f4 0x14061e220
namespace f4m_14061e220 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* FUN_14061e220(ScatterTable24* table, ScatterEntry24* entries)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &entries[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace f4m_14061e220

// @f4 0x14061e2b0
namespace f4m_14061e2b0 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void FUN_141b10830(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t FUN_14061e2b0(Context* context, Key** key)
{
    Handle handle;
    FUN_141b10830(&handle, *key, 0);
    return handle.value;
}
}   // namespace f4m_14061e2b0

// @f4 0x14061e340
namespace f4m_14061e340 {
// Array object: the allocator (block pointer and capacity) followed by the element count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

bool FUN_141b10e10(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void* block, uint32_t capacity, uint32_t index, uint32_t itemSize);

bool FUN_14061e340(ItemArray* array, uint32_t index, void* const* value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    bool grown = FUN_141b10e10(&array->base, functor, array->allocator.data, array->allocator.capacity, index, sizeof(void*));
    if (grown) {
        void** element = static_cast<void**>(array->allocator.data) + index;
        if (element != nullptr) {
            *element = *value;
        }
    }
    return grown;
}
}   // namespace f4m_14061e340

// @f4 0x14061e3b0
namespace f4m_14061e3b0 {
uint64_t FUN_141b10e10(uint64_t, uint64_t, uint64_t, uint32_t, uint32_t, uint32_t);

extern unsigned char DAT_142c4a948[];

void FUN_14061e3b0(uint64_t arg1, uint64_t arg2)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x8);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    localState1.value2 = arg1;
    localState1.value1 = reinterpret_cast<uintptr_t>(DAT_142c4a948);
    const uint64_t callResult1 = FUN_141b10e10((arg1 + 16), reinterpret_cast<uintptr_t>(&localState1), value2, value1, 0, 8);
    if (static_cast<uint8_t>(callResult1) == 0) {
        return;
    }
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1);
    if (value6 == 0) {
        return;
    }
    *reinterpret_cast<uint64_t*>(value6) = arg2;
    return;
}
}   // namespace f4m_14061e3b0

// @f4 0x14061e410
namespace f4m_14061e410 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_14061e410(uint32_t count);
};

void FUN_141b10e10(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::FUN_14061e410(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10e10(this, functor, oldData, oldCapacity, count, 8);
}
}   // namespace f4m_14061e410

// @f4 0x14061e4d0
namespace f4m_14061e4d0 {
// Does nothing (an empty override or callback).
void FUN_14061e4d0()
{
}
}   // namespace f4m_14061e4d0

// @f4 0x14061e4e0
namespace f4m_14061e4e0 {
// Does nothing (an empty override or callback).
void FUN_14061e4e0()
{
}
}   // namespace f4m_14061e4e0

// @f4 0x14061e4f0
namespace f4m_14061e4f0 {
// An object with an embedded member at offset 0x100.
struct Object14061e4f0 {
    uint8_t unk000[0x100];
    uint8_t unk100[8];

    void* FUN_14061e4f0();
};

// Returns the address of the embedded member at 0x100.
void* Object14061e4f0::FUN_14061e4f0()
{
    return unk100;
}
}   // namespace f4m_14061e4f0

// @f4 0x14061e500
namespace f4m_14061e500 {
void* FUN_14061e500(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x100);
}
}   // namespace f4m_14061e500

// @f4 0x14061e510
namespace f4m_14061e510 {
struct Record_14061e510
{
    signed char unk00;
    signed char unk01;
    signed char unk02;
    signed char unk03;
    signed char unk04;
    signed char unk05;
    signed char unk06;
    signed char unk07;
    signed char unk08;
    signed char unk09;
    signed char unk0a;
    signed char unk0b;
    signed char unk0c;
    signed char unk0d;
    signed char unk0e;
    signed char unk0f;
    signed char unk10;
    signed char unk11;
    signed char unk12;
    signed char unk13;
    signed char unk14;
    signed char unk15;
    signed char unk16;
    signed char unk17;
    signed char unk18;
    signed char unk19;
    signed char unk1a;
    signed char unk1b;
    signed char unk1c;
    signed char unk1d;
    signed char unk1e;
    signed char unk1f;
    signed char unk20;
    signed char unk21;
    signed char unk22;
    signed char unk23;
    signed char unk24;
    signed char unk25;
    signed char unk26;
    signed char unk27;
    signed char unk28;
    signed char unk29;
    signed char unk2a;
    signed char unk2b;
    signed char unk2c;
    signed char unk2d;
    signed char unk2e;
    signed char unk2f;
    signed char flags;
};
int FUN_14061e510(const Record_14061e510* record)
{
    return record->flags & 0x1;
}
}   // namespace f4m_14061e510

// @f4 0x14061e520
namespace f4m_14061e520 {
// Reasoned: true while bit 11 of the 16-bit flags at 0x44 is clear.
struct FUN_14061e520_Object
{
    bool FUN_14061e520() const;
    bool IsBit11() const { return bit11 ? true : false; }

    uint8_t  unk00[0x44];
    uint16_t unkLow : 11; // 0x44
    uint16_t bit11 : 1;
    uint16_t unkHigh : 4;
};

bool FUN_14061e520_Object::FUN_14061e520() const
{
    return IsBit11() ? false : true;
}
}   // namespace f4m_14061e520

// @f4 0x14061e530
namespace f4m_14061e530 {
class NiAVObject {
public:
    bool FUN_14061e530();

    void* vtable;
    uint8_t pad8[0x30];
    uint32_t flags;
};

bool NiAVObject::FUN_14061e530()
{
    return flags == 0;
}
}   // namespace f4m_14061e530

// @f4 0x14061e540
namespace f4m_14061e540 {
struct Entry_14061e540
{
    unsigned short first;
    unsigned short second;
};

// src: reasoned - reads the second 16-bit field after the leading entry.
unsigned short GetEntrySecondValue(const Entry_14061e540* entries, unsigned short index)
{
    return entries[static_cast<unsigned __int64>(index) + 1].second;
}
}   // namespace f4m_14061e540

// @f4 0x14061e550
namespace f4m_14061e550 {
struct UnkObject {
    uint16_t unk00;
    uint16_t unk02;
};

unsigned int FUN_14061e550(UnkObject* self) {
    return self->unk02;
}
}   // namespace f4m_14061e550

// @f4 0x14061e560
namespace f4m_14061e560 {
// An object with a 32-bit set of flags at +0x20.
struct FlagHolder_14061e560
{
	void* unk00;           // 00
	void* unk08;           // 08
	void* unk10;           // 10
	void* unk18;           // 18
	unsigned int m_flags;  // 20

	bool FUN_14061e560(unsigned int a_bit) const;
};

// True when flag number a_bit is set.
bool FlagHolder_14061e560::FUN_14061e560(unsigned int a_bit) const
{
	return (m_flags & (1u << a_bit)) ? true : false;
}
}   // namespace f4m_14061e560

// @f4 0x14061e570
namespace f4m_14061e570 {
// Reasoned: bit 15 of the 16-bit flags at 0x44.
struct FUN_14061e570_Object
{
    bool IsTop() const { return top ? true : false; }
    bool FUN_14061e570() const;

    uint8_t  unk00[0x44];
    uint16_t unkLow : 15; // 0x44
    uint16_t top : 1;
};

bool FUN_14061e570_Object::FUN_14061e570() const
{
    return IsTop();
}
}   // namespace f4m_14061e570

// @f4 0x14061e580
namespace f4m_14061e580 {
// src: reasoned name
struct Object {
    char unknown000[0x28];
    void* data;
    char unknown030[0x16];
    uint16_t count;

    bool FUN_14061e580() const;
};

// True when the object has a count or data.
bool Object::FUN_14061e580() const
{
    return count != 0 || data != 0;
}
}   // namespace f4m_14061e580

// @f4 0x14061e5a0
namespace f4m_14061e5a0 {
// Returns the object itself.
void* FUN_14061e5a0(void* self) { return self; }
}   // namespace f4m_14061e5a0

// @f4 0x14061e5b0
namespace f4m_14061e5b0 {
// Returns the object itself.
void* FUN_14061e5b0(void* self) { return self; }
}   // namespace f4m_14061e5b0

// @f4 0x14061e5c0
namespace f4m_14061e5c0 {
struct Object_14061e5c0
{
    uint16_t value; // 0x00
};

// Returns the 16-bit field at offset 0x0.
uint32_t FUN_14061e5c0(const Object_14061e5c0* object)
{
    return object->value;
}
}   // namespace f4m_14061e5c0

// @f4 0x14061e5d0
namespace f4m_14061e5d0 {
struct UnkObject {
    uint32_t unk00;
    uint8_t unk04;
};

void* FUN_14061e5d0(UnkObject* self) {
    return &self->unk04;
}
}   // namespace f4m_14061e5d0

// @f4 0x14061e5e0
namespace f4m_14061e5e0 {
struct UnkObject {
    uint32_t unk00;
    uint8_t unk04;
};

void* FUN_14061e5e0(UnkObject* self) {
    return &self->unk04;
}
}   // namespace f4m_14061e5e0

// @f4 0x14061e5f0
namespace f4m_14061e5f0 {
struct UnkObject {
    uint16_t unk00;
    uint16_t unk02;
};

unsigned int FUN_14061e5f0(UnkObject* self) {
    return self->unk02;
}
}   // namespace f4m_14061e5f0

// @f4 0x14061e600
namespace f4m_14061e600 {
struct Entry_14061e600
{
    unsigned short first;
    unsigned short second;
};

// src: reasoned - reads the first 16-bit field after the leading entry.
unsigned short GetEntryFirstValue(const Entry_14061e600* entries, unsigned short index)
{
    return entries[static_cast<unsigned __int64>(index) + 1].first;
}
}   // namespace f4m_14061e600

// @f4 0x14061e610
namespace f4m_14061e610 {
struct Object_14061e610
{
    uint8_t unk00[0x38];
    uint32_t value; // 0x38
};

// Returns the 32-bit field at offset 0x38.
uint32_t FUN_14061e610(const Object_14061e610* object)
{
    return object->value;
}
}   // namespace f4m_14061e610

// @f4 0x14061e620
namespace f4m_14061e620 {
extern void* DAT_1437178f4;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1437178f4.
void* FUN_14061e620()
{
    return &DAT_1437178f4;
}
}   // namespace f4m_14061e620

// @f4 0x14061e630
namespace f4m_14061e630 {
extern void* DAT_1437178f0;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1437178f0.
void* FUN_14061e630()
{
    return &DAT_1437178f0;
}
}   // namespace f4m_14061e630

// @f4 0x14061e640
namespace f4m_14061e640 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14061e640(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14061e640

// @f4 0x14061e650
namespace f4m_14061e650 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14061e650(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14061e650

// @f4 0x14061e660
namespace f4m_14061e660 {
void FUN_141b12d20();

void FUN_14061e660(void)
{
    FUN_141b12d20();
    return;
}
}   // namespace f4m_14061e660

// @f4 0x14061e670
namespace f4m_14061e670 {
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

// BSTScatterTable<uint64_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void FUN_14061ebb0(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void FUN_14061e670();
};

void BSTScatterTable::FUN_14061e670() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        FUN_141b0efd0(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                FUN_141b10830(&hash, entry->key, 0);
                FUN_14061ebb0(this, entries, hash, entry);
            }
            ++entry;
        }
        FUN_141b0f2e0(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_14061e670

// @f4 0x14061e780
namespace f4m_14061e780 {
struct ListNode {
    void* item;
    ListNode* next;
};

void FUN_14061d340(ListNode* node);
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, bool flag);
extern char DAT_1438cc980;
extern int DAT_1438cce00;

typedef void (*NodeCallback)(ListNode* node, void* context);

// Removes the first node holding the given item from a singly linked list whose head node is embedded.
void FUN_14061e780(ListNode* list, void** itemPointer, NodeCallback callback, void* context)
{
    void* item = *itemPointer;
    if (item == 0)
        return;
    ListNode* second = list->next;
    if (second == 0 && list->item == 0)
        return;
    ListNode* previous = list;
    ListNode* node = list;
    do {
        if (node->item == item)
            break;
        previous = node;
        node = node->next;
    } while (node);
    if (node == 0)
        return;
    if (node == list) {
        if (second) {
            list->next = second->next;
            list->item = second->item;
            second->next = 0;
            if (callback) {
                callback(second, context);
                return;
            }
            FUN_14061d340(second);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, second, false);
        } else {
            list->item = 0;
        }    } else {
        previous->next = node->next;
        node->next = 0;
        if (callback) {
            callback(node, context);
            return;
        }
        FUN_14061d340(node);
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, node, false);
    }
}
}   // namespace f4m_14061e780

// @f4 0x14061e8b0
namespace f4m_14061e8b0 {
struct UnkTable_14061e8b0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_14061e8b0
{
    uint64_t unk00;
    UnkTable_14061e8b0 table;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
void FUN_14061c950(UnkTable_14061e8b0* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void FUN_14061e8b0(UnkOwner_14061e8b0* owner, uint64_t* key)
{
    UnkTable_14061e8b0* table = &owner->table;
    uint32_t hash;
    bool result;
    FUN_141b10830(&hash, *key, 0);
    FUN_14061c950(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_14061e8b0

// @f4 0x14061e900
namespace f4m_14061e900 {
uintptr_t FUN_14061c950(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t FUN_14061e900(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return FUN_14061c950(self, a, b, c, scratch);
}
}   // namespace f4m_14061e900

// @f4 0x14061e920
namespace f4m_14061e920 {
struct ListNode
{
    void* item;
    ListNode* next;
};

struct ItemList
{
    void* current;
    ListNode* head;
};

typedef void (*NodeCallback)(ListNode* node, void* context);

void* FUN_14061d900(ListNode* node, unsigned int flags);  // the node's deleting destructor

// Unlinks every node, handing each to the callback or deleting it, and leaves the list empty.
void FUN_14061e920(ItemList* list, NodeCallback callback, void* context)
{
    while (list->head != NULL)
    {
        ListNode* next = list->head->next;
        list->head->next = NULL;
        if (callback != NULL)
            callback(list->head, context);
        else if (list->head != NULL)
            FUN_14061d900(list->head, 1);
        list->head = next;
    }
    list->current = NULL;
}
}   // namespace f4m_14061e920

// @f4 0x14061e9b0
namespace f4m_14061e9b0 {
extern "C" void FUN_14061d340(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct Node_14028c3f0 {
    Node_14028c3f0* next;
    Node_14028c3f0* prev;
};

struct List_14028c3f0 {
    Node_14028c3f0* head;
    Node_14028c3f0* tail;
};

extern "C" void FUN_14061e9b0(List_14028c3f0* self, void (*callback)(void*, void*), void* arg)
{
    Node_14028c3f0* node = self->tail;
    if (node != nullptr) {
        self->tail = node->prev;
        self->head = node->next;
        node->prev = nullptr;
        if (callback != nullptr) {
            callback(node, arg);
            return;
        }
        FUN_14061d340(node);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, node, false);
        return;
    }
    self->head = nullptr;
}
}   // namespace f4m_14061e9b0

// @f4 0x14061ea30
namespace f4m_14061ea30 {
struct QueueNode
{
	uint8_t unk00[0x100];
	QueueNode* next;
};

struct NodeQueue
{
	void* unk00;
	QueueNode* head;
	QueueNode** tailLink;
	QueueNode* tail;
	QueueNode* freeList;
	QueueNode* unk28;
	QueueNode* cursor;
};

void FUN_141b138c0(NodeQueue* queue, QueueNode* node);

// Removes the head node; frees it, or keeps it on the free list for reuse.
void FUN_14061ea30(NodeQueue* queue, bool release)
{
	QueueNode* node = queue->head;
	QueueNode* next = node->next;
	if (node == queue->tail)
	{
		queue->tailLink = &queue->head;
		queue->unk28 = NULL;
		queue->cursor = NULL;
		queue->tail = NULL;
	}
	else
	{
		queue->cursor = next;
	}
	if (release)
	{
		FUN_141b138c0(queue, node);
		queue->head = next;
	}
	else
	{
		node->next = queue->freeList;
		QueueNode* reused = queue->head;
		queue->head = next;
		queue->freeList = reused;
	}
}
}   // namespace f4m_14061ea30

// @f4 0x14061eab0
namespace f4m_14061eab0 {
struct HashMap_14061eab0
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void FUN_141b10830(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool FUN_14061c950(HashMap_14061eab0* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool FUN_14061eab0(HashMap_14061eab0* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	FUN_141b10830(&hash, *a_key, 0);
	return FUN_14061c950(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_14061eab0

// @f4 0x14061eb00
namespace f4m_14061eb00 {
struct PoolBlock_14061eb00
{
    void* items[32];
    PoolBlock_14061eb00* next;
};

struct BlockPool_14061eb00
{
    uint64_t unk00;
    uint64_t unk08;
    PoolBlock_14061eb00** tailLink;
    PoolBlock_14061eb00* current;
    PoolBlock_14061eb00* freeList;
    void** cursor;
    PoolBlock_14061eb00* first;
    uint32_t count;
};

void* FUN_141b138a0(BlockPool_14061eb00* pool, size_t size);

void** FUN_14061eb00(BlockPool_14061eb00* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 32) {
        PoolBlock_14061eb00* block = pool->freeList;
        if (block) {
            pool->freeList = block->next;
        } else {
            block = (PoolBlock_14061eb00*)FUN_141b138a0(pool, sizeof(PoolBlock_14061eb00));
        }
        if (block) {
            block->next = 0;
            *pool->tailLink = block;
            pool->tailLink = &block->next;
        }
        pool->current = block;
        pool->cursor = block->items;
        if (!pool->first) {
            pool->first = block;
        }
    }
    void** slot = pool->cursor;
    ++pool->count;
    pool->cursor = slot + 1;
    return slot;
}
}   // namespace f4m_14061eb00

// @f4 0x14061ebb0
namespace f4m_14061ebb0 {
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

extern HashEntry* FUN_14061e220(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

bool FUN_14061ebb0(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = FUN_14061e220(table, entries);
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
}   // namespace f4m_14061ebb0

// @f4 0x14061ed00
namespace f4m_14061ed00 {
struct HashMap_14061ed00
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_14061cd10(HashMap_14061ed00* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_14061e670(HashMap_14061ed00* map);

void FUN_14061ed00(HashMap_14061ed00* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_14061cd10(map, map->entries, keyHash, key, value, &result))
        FUN_14061e670(map);
}
}   // namespace f4m_14061ed00

// @f4 0x14061ee60
namespace f4m_14061ee60 {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* FUN_14061ee60(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_14061ee60

// @f4 0x14061ef80
namespace f4m_14061ef80 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_14061ef80(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14061ef80

// @f4 0x14061efd0
namespace f4m_14061efd0 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void FUN_14000e040(DispatchSink* sink, Record* record);

bool FUN_14061efd0(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_14061efd0
