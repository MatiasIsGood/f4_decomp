// src/f4staging/f4blk_141d60000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <atomic>
#include <intrin.h>
#include <string.h>
#include "BSFixedString.h"
#include <stddef.h>

// @f4 0x141d6b070
namespace f4m_141d6b070 {
class BSFixedString {
public:
    ~BSFixedString();
    void* data;
};

class ChildArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Clear()
    {
        if (data) {
            if (size) {
                size_t count = size;
                BSFixedString* e = static_cast<BSFixedString*>(data);
                for (size_t i = 0; i < count; ++i) {
                    e[i].~BSFixedString();
                }
            }
            Deallocate();
            size = 0;
        }
    }
};

struct Holder {
    uint8_t base[0x18];
    ChildArray entries;
};

void FUN_141b10fc0(void*);
void FUN_141b11250(void*);
void FUN_141b96670(void*);

void FUN_141d6b070(Holder* self)
{
    self->entries.Clear();
    FUN_141b10fc0(&self->entries.size);
    FUN_141b11250(&self->entries);
    FUN_141b96670(self);
}
}   // namespace f4m_141d6b070

// @f4 0x141d6b100
namespace f4m_141d6b100 {
uint64_t FUN_140240a60(uint64_t, uint8_t);
uint64_t FUN_141b10fc0(uint64_t);
uint64_t FUN_141b11250(uint64_t);
uint64_t FUN_141b96670(uint64_t);

uint64_t FUN_141d6b100(uint64_t arg1)
{
    FUN_140240a60((arg1 + 0x18), 1);
    FUN_141b10fc0(arg1 + 0x28);
    FUN_141b11250(arg1 + 0x18);
    return FUN_141b96670(arg1);
}
}   // namespace f4m_141d6b100

// @f4 0x141d6b140
namespace f4m_141d6b140 {
uint64_t FUN_141d6aef0(uint64_t);
class DispatchInterface141d6b140_1e {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t FUN_141d6b140(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x2028);
    if (value1 == 0) {
        return FUN_141d6aef0(arg1 + 0x8);
    }
    const uint32_t atomicValue2 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value1 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue2 != 0) {
        return FUN_141d6aef0(arg1 + 0x8);
    }
    reinterpret_cast<DispatchInterface141d6b140_1e*>(value1)->Invoke();
    return FUN_141d6aef0(arg1 + 0x8);
}
}   // namespace f4m_141d6b140

// @f4 0x141d6b170
namespace f4m_141d6b170 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* FUN_141d6b170(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_141d6b170

// @f4 0x141d6b1c0
namespace f4m_141d6b1c0 {
struct Rec_141d6b1c0
{
    char name[0x80];
    char key[1];
};

bool FUN_141d6b1c0(const Rec_141d6b1c0* a, const Rec_141d6b1c0* b)
{
    bool same = true;
    if (a->key[0] && b->key[0])
        same = _stricmp(a->key, b->key) == 0;
    if (same && strcmp(a->name, b->name) == 0)
        return true;
    return false;
}
}   // namespace f4m_141d6b1c0

// @f4 0x141d6b2c0
namespace f4m_141d6b2c0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object3* m0; // +0x0
    Object2* m8; // +0x8
    uint8_t pad10[0x8];
    void* m18; // +0x18
};

struct Object2
{
    virtual void vf0();
    virtual void vf1(int);
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_141d6b2c0(Object* apArg1, int apArg2)
{
    apArg1->m18 = 0;
    if (apArg1->m8 != 0)
    {
        Object2* value = apArg1->m8;
        long count0 = _InterlockedDecrement((long*)&apArg1->m8->m8);
        if (count0 == 0)
        {
            value->vf1(apArg2);
        }
    }
    if (apArg1->m0 != 0)
    {
        Object3* value2 = apArg1->m0;
        if (_InterlockedDecrement((long*)&apArg1->m0->m8) == 0)
        {
            value2->vf1();
        }
    }
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141d6b2c0

// @f4 0x141d6b350
namespace f4m_141d6b350 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141d6b070(void*, int);

void* FUN_141d6b350(void* apArg1, int apArg2)
{
    FUN_141d6b070(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141d6b350

// @f4 0x141d6b3b0
namespace f4m_141d6b3b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
    uint8_t pad19[0xf];
    unsigned char m28; // +0x28
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_140240a60(void*, unsigned char);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b10fc0(void*);
void* FUN_141b11250(void*);
void* FUN_141b96670(void*);

void* FUN_141d6b3b0(Object* apArg1, int apArg2)
{
    FUN_140240a60(&apArg1->m18, 1);
    FUN_141b10fc0(&apArg1->m28);
    FUN_141b11250(&apArg1->m18);
    FUN_141b96670(apArg1);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141d6b3b0

// @f4 0x141d6b430
namespace f4m_141d6b430 {
// The allocator a scratch array takes its blocks from: block, count and capacity, then two more words.
// src: RTTI (the symbol map names the vtable of BSTArrayAllocatorFunctor<BSScrapArrayAllocator>)
class BSScrapArrayAllocator
{
public:
    void* data;         // 0x00
    uint32_t count;     // 0x08
    uint32_t unk0C;     // 0x0C
    uint32_t capacity;  // 0x10
    uint32_t unk14;     // 0x14
};

// An array of 8-byte items grown on demand; the element count lives in its base.
class ItemArray : public BSScrapArrayAllocator
{
public:
    BSTArrayBase base;  // 0x18
};

// Adds one uninitialised element and returns its index.
uint32_t FUN_141d6b430(ItemArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    return array->base.AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace f4m_141d6b430

// @f4 0x141d6b4f0
namespace f4m_141d6b4f0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_141d6b4f0(bool enable);
};

void NiCamera::FUN_141d6b4f0(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_141d6b4f0

// @f4 0x141d6b550
namespace f4m_141d6b550 {
void FUN_141d6b550(int64_t *argument1,int64_t argument2,int64_t *argument3,int64_t *argument4)

{
  int64_t value1;
  
  if (argument1 != (int64_t *)0x0) {
    *argument1 = *argument3;
    value1 = *argument3;
    if (value1 != 0) {
            _InterlockedIncrement((long *)((int *)(value1 + 8)));
    }
    *argument1 = value1;
    argument1[1] = *argument4;
    value1 = *argument4;
    if (value1 != 0) {
            _InterlockedIncrement((long *)((int *)(value1 + 8)));
    }
    argument1[1] = value1;
    *(int *)(argument1 + 2) = (int)argument4[1];
    argument1[3] = argument2;
  }
  return;
}
}   // namespace f4m_141d6b550

// @f4 0x141d6b590
namespace f4m_141d6b590 {
// Does nothing (an empty override or callback).
void FUN_141d6b590()
{
}
}   // namespace f4m_141d6b590

// @f4 0x141d6b5a0
namespace f4m_141d6b5a0 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};
// Two reference-counted pointers and a value at +0x18; FUN_141d6b5a0 clears the value, then releases the pointers,
// the second first.
struct PointerPairWithValue6b5a0
{
	NiPointer<NiRefObject> m_first;   // 00
	NiPointer<NiRefObject> m_second;  // 08
	void*                  unk10;     // 10
	void*                  m_value;   // 18

	void FUN_141d6b5a0();
};

void PointerPairWithValue6b5a0::FUN_141d6b5a0()
{
	m_value = 0;
	m_second.Release();
	m_first.Release();
}
}   // namespace f4m_141d6b5a0

// @f4 0x141d6b680
namespace f4m_141d6b680 {
class BSFixedString {
public:
    BSFixedString(const char* string);

    const char* data;
};

extern const char DAT_142c4c160[];
extern const char DAT_142c4bb83[];

struct StringBuilder;
void FUN_141b98000(StringBuilder* builder, const char* text);

struct StringBuilder {
    StringBuilder() : data(0), length(0) {}

    void Append(const char* text) { FUN_141b98000(this, text); }
    const char* c_str() const { return data ? data : DAT_142c4bb83; }

    char buffer[0x100];
    char* data;
    uint32_t length;
};

struct ResourcePath {
    BSFixedString FUN_141d6b680(const char* prefix, const char* suffix);

    char directory[0x80];
    char name[0x80];
};

// prefix + directory + suffix + separator + name.
BSFixedString ResourcePath::FUN_141d6b680(const char* prefix, const char* suffix) {
    StringBuilder builder;
    if (prefix) {
        builder.Append(prefix);
    }
    builder.Append(directory);
    if (suffix) {
        builder.Append(suffix);
    }
    builder.Append(DAT_142c4c160);
    builder.Append(name);
    return BSFixedString(builder.c_str());
}
}   // namespace f4m_141d6b680

// @f4 0x141d6b730
namespace f4m_141d6b730 {
struct HashEntry
{
    char field_0[0x18];
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
};

// Finds an unused entry by scanning the table backwards from its free cursor; returns it, or null when none are free.
HashEntry* FUN_141d6b730(HashTable* table, HashEntry* entries)
{
    HashEntry* found = 0;
    uint32_t count = table->freeCount;
    if (count != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeCursor = (table->freeCursor - 1) & mask;
            HashEntry* entry = &entries[table->freeCursor];
            if (!entry->next)
                found = entry;
        } while (!found);
        table->freeCount = count - 1;
    }
    return found;
}
}   // namespace f4m_141d6b730

// @f4 0x141d6b780
namespace f4m_141d6b780 {
// FUN_141d6b780: the first entry in [a_begin, a_end) whose pointer at +0x18 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry_141d6b780 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    void*    value;  // 18
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty_141d6b780(const Entry_141d6b780* a_it, const Entry_141d6b780* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry_141d6b780* FUN_141d6b780(Entry_141d6b780* a_begin, Entry_141d6b780* a_end)
{
    while (IsEmpty_141d6b780(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace f4m_141d6b780

// @f4 0x141d6b7a0
namespace f4m_141d6b7a0 {
extern char DAT_146542b98;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_141d6b7a0() const;
};

const void* BGSProcedureRangeExecState::FUN_141d6b7a0() const
{
    return &DAT_146542b98;
}
}   // namespace f4m_141d6b7a0

// @f4 0x141d6b7b0
namespace f4m_141d6b7b0 {
extern char DAT_146542bb0;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_141d6b7b0() const;
};

const void* BGSProcedureRangeExecState::FUN_141d6b7b0() const
{
    return &DAT_146542bb0;
}
}   // namespace f4m_141d6b7b0

// @f4 0x141d6b7c0
namespace f4m_141d6b7c0 {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
};

extern "C" uint64_t FUN_141d6b7c0(TargetStruct* self, uint64_t base, uint32_t mask)
{
    uint32_t val = self->unk04;
    val -= 1;
    uint64_t result = static_cast<uint64_t>(val & mask);
    result <<= 5;
    result += base;

    return result;
}
}   // namespace f4m_141d6b7c0

// @f4 0x141d6b7e0
namespace f4m_141d6b7e0 {
// Hash-map kernel used by the BSConnectPoint bone parent/child tables
// (BSTScatterTableKernel<...>::HashToEntry) // src: PDB 1.10.155

// One key/value/storage slot pair; entries are 32 bytes apart in the table.
struct BSTScatterTableEntry { // src: PDB 1.10.155
    unsigned int uiSlotStorage[8];
};

// Kernel state: the map's entry capacity sits at offset 4.
struct BSTScatterTableKernel { // src: PDB 1.10.155
    char pad00[4];
    unsigned int uiSize; // src: PDB 1.10.155
};

// Returns the entry that a hash value maps to in the table.
const BSTScatterTableEntry* FUN_141d6b7e0(const BSTScatterTableKernel* aKernel, // src: PDB 1.10.155
                                          const BSTScatterTableEntry* apTable,  // src: PDB 1.10.155
                                          unsigned int auiHashValue)            // src: PDB 1.10.155
{
    return &apTable[auiHashValue & (aKernel->uiSize - 1)];
}
}   // namespace f4m_141d6b7e0

// @f4 0x141d6b800
namespace f4m_141d6b800 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int FUN_141d6b800(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_141d6b800

// @f4 0x141d6b810
namespace f4m_141d6b810 {
struct FixedString;
const char* FUN_141b41fe0(const FixedString* string);

struct SplitName
{
    char category[128];
    char name[128];
};

void FUN_141d6b810(SplitName* output, const FixedString* input)
{
    const char* cursor = FUN_141b41fe0(input) + 2;
    char* category = output->category;
    char* name = output->name;
    const char* categoryEnd = category + sizeof(output->category) - 1;
    const char* nameEnd = name + sizeof(output->name) - 1;
    unsigned field = 0;
    bool keepReading = true;
    do
    {
        const char character = *cursor++;
        switch (field)
        {
        case 0:
            if (character == ',' || character == '|')
                field = 1;
            else
            {
                *category++ = character;
                keepReading = character && category < categoryEnd;
            }
            break;
        case 1:
            *name++ = character;
            keepReading = character && name < nameEnd;
            break;
        default:
            keepReading = false;
            break;
        }
    } while (keepReading);
    *name = '\0';
    *category = '\0';
}
}   // namespace f4m_141d6b810

// @f4 0x141d6b890
namespace f4m_141d6b890 {
// The stack-scrap block of a BSScrapArray.  src: RTTI (class key)
class BSScrapArrayAllocator {
public:
    void* data;
    uint32_t capacity;
    void* scrapHeap;
};

extern uint32_t FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of 8-byte elements: scrap allocator followed by the shared base.
struct BSScrapArray8 {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void Reserve(uint32_t capacity);
};

// src: reasoned name (BSScrapArray::reserve for an 8-byte element)
void BSScrapArray8::Reserve(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, capacity, 8);
}
}   // namespace f4m_141d6b890

// @f4 0x141d6b8d0
namespace f4m_141d6b8d0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void FUN_141d6b8d0(uint32_t count);
};

void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::FUN_141d6b8d0(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, count, 8);
}
}   // namespace f4m_141d6b8d0

// @f4 0x141d6b930
namespace f4m_141d6b930 {
// Always true (a trivial override).
bool FUN_141d6b930()
{
    return true;
}
}   // namespace f4m_141d6b930

// @f4 0x141d6b940
namespace f4m_141d6b940 {
// Always true (a trivial override).
bool FUN_141d6b940()
{
    return true;
}
}   // namespace f4m_141d6b940

// @f4 0x141d6bb30
namespace f4m_141d6bb30 {
// Does nothing (an empty override or callback).
void FUN_141d6bb30()
{
}
}   // namespace f4m_141d6bb30

// @f4 0x141d6bb40
namespace f4m_141d6bb40 {
// Returns its argument unchanged.
void* FUN_141d6bb40(void* object)
{
    return object;
}
}   // namespace f4m_141d6bb40

// @f4 0x141d6bb50
namespace f4m_141d6bb50 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_141d6bbb0(void*);

void FUN_141d6bb50(Object* apArg1)
{
    FUN_141d6bbb0(&apArg1->m8);
}
}   // namespace f4m_141d6bb50

// @f4 0x141d6bb60
namespace f4m_141d6bb60 {
struct NiPointer;

struct BSTScatterTableEntry
{
    NiPointer* key;
    uint8_t pad8[0x10];
    BSTScatterTableEntry* next;
};

struct NiPointer
{
    void* object;
};

struct BSTScatterTableKernel
{
    uint8_t pad0[0x4];
    unsigned int uiSize;
    uint8_t pad8[0x8];
    BSTScatterTableEntry* pTerminator;

    bool QContainsKey(const BSTScatterTableEntry* apTable, unsigned int auiHashValue, const NiPointer& aKey) const;
};

bool BSTScatterTableKernel::QContainsKey(const BSTScatterTableEntry* apTable, uint32_t auiHashValue, const NiPointer& aKey) const
{
    BSTScatterTableEntry* found = 0;
    if (apTable != 0)
    {
        BSTScatterTableEntry* entry;
        auto t1 = (uint8_t*)apTable;
        entry = (BSTScatterTableEntry*)((t1) + ((uint64_t)(uiSize - 1) & (uint64_t)auiHashValue) * 32);
        if (entry)
        {
            if (entry->next)
            {
                void* __restrict keyObject = aKey.object;
                do
                {
                    if (entry->key == (NiPointer*)keyObject)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != pTerminator);
            }
        }
    }
    return found ? true : false;
}
}   // namespace f4m_141d6bb60

// @f4 0x141d6bbb0
namespace f4m_141d6bbb0 {
void FUN_141b10830(uint32_t* result, uint64_t value, uint32_t seed);

// The 32-bit hash of a 64-bit key.
inline uint32_t HashKey(const uint64_t& key)
{
    uint32_t hash;
    FUN_141b10830(&hash, key, 0);
    return hash;
}

// A slot of the table: key, 16 bytes of value and the chain link (null while the slot is free).
struct TableEntry {
    uint64_t key;
    uint64_t unk08;
    uint64_t unk10;
    TableEntry* next;
};

// A scatter table with its slots stored in place.  src: modding community (BSTScatterTable field names)
struct Table {
    bool FUN_141d6bbb0(const uint64_t& key) const;

    // Looks the key up by its hash; null when it is not in the table.
    TableEntry* Find(uint32_t hash, const uint64_t& key) const
    {
        TableEntry* found = 0;
        if (entries) {
            TableEntry* entry = &entries[hash & (capacity - 1)];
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
        return found;
    }

    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    TableEntry* sentinel;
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
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3A0;
    uint64_t unk3A8;
    uint64_t unk3B0;
    uint64_t unk3B8;
    uint64_t unk3C0;
    uint64_t unk3C8;
    uint64_t unk3D0;
    uint64_t unk3D8;
    uint64_t unk3E0;
    uint64_t unk3E8;
    uint64_t unk3F0;
    uint64_t unk3F8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint64_t unk460;
    uint64_t unk468;
    uint64_t unk470;
    uint64_t unk478;
    uint64_t unk480;
    uint64_t unk488;
    uint64_t unk490;
    uint64_t unk498;
    uint64_t unk4A0;
    uint64_t unk4A8;
    uint64_t unk4B0;
    uint64_t unk4B8;
    uint64_t unk4C0;
    uint64_t unk4C8;
    uint64_t unk4D0;
    uint64_t unk4D8;
    uint64_t unk4E0;
    uint64_t unk4E8;
    uint64_t unk4F0;
    uint64_t unk4F8;
    uint64_t unk500;
    uint64_t unk508;
    uint64_t unk510;
    uint64_t unk518;
    uint64_t unk520;
    uint64_t unk528;
    uint64_t unk530;
    uint64_t unk538;
    uint64_t unk540;
    uint64_t unk548;
    uint64_t unk550;
    uint64_t unk558;
    uint64_t unk560;
    uint64_t unk568;
    uint64_t unk570;
    uint64_t unk578;
    uint64_t unk580;
    uint64_t unk588;
    uint64_t unk590;
    uint64_t unk598;
    uint64_t unk5A0;
    uint64_t unk5A8;
    uint64_t unk5B0;
    uint64_t unk5B8;
    uint64_t unk5C0;
    uint64_t unk5C8;
    uint64_t unk5D0;
    uint64_t unk5D8;
    uint64_t unk5E0;
    uint64_t unk5E8;
    uint64_t unk5F0;
    uint64_t unk5F8;
    uint64_t unk600;
    uint64_t unk608;
    uint64_t unk610;
    uint64_t unk618;
    uint64_t unk620;
    uint64_t unk628;
    uint64_t unk630;
    uint64_t unk638;
    uint64_t unk640;
    uint64_t unk648;
    uint64_t unk650;
    uint64_t unk658;
    uint64_t unk660;
    uint64_t unk668;
    uint64_t unk670;
    uint64_t unk678;
    uint64_t unk680;
    uint64_t unk688;
    uint64_t unk690;
    uint64_t unk698;
    uint64_t unk6A0;
    uint64_t unk6A8;
    uint64_t unk6B0;
    uint64_t unk6B8;
    uint64_t unk6C0;
    uint64_t unk6C8;
    uint64_t unk6D0;
    uint64_t unk6D8;
    uint64_t unk6E0;
    uint64_t unk6E8;
    uint64_t unk6F0;
    uint64_t unk6F8;
    uint64_t unk700;
    uint64_t unk708;
    uint64_t unk710;
    uint64_t unk718;
    uint64_t unk720;
    uint64_t unk728;
    uint64_t unk730;
    uint64_t unk738;
    uint64_t unk740;
    uint64_t unk748;
    uint64_t unk750;
    uint64_t unk758;
    uint64_t unk760;
    uint64_t unk768;
    uint64_t unk770;
    uint64_t unk778;
    uint64_t unk780;
    uint64_t unk788;
    uint64_t unk790;
    uint64_t unk798;
    uint64_t unk7A0;
    uint64_t unk7A8;
    uint64_t unk7B0;
    uint64_t unk7B8;
    uint64_t unk7C0;
    uint64_t unk7C8;
    uint64_t unk7D0;
    uint64_t unk7D8;
    uint64_t unk7E0;
    uint64_t unk7E8;
    uint64_t unk7F0;
    uint64_t unk7F8;
    uint64_t unk800;
    uint64_t unk808;
    uint64_t unk810;
    uint64_t unk818;
    uint64_t unk820;
    uint64_t unk828;
    uint64_t unk830;
    uint64_t unk838;
    uint64_t unk840;
    uint64_t unk848;
    uint64_t unk850;
    uint64_t unk858;
    uint64_t unk860;
    uint64_t unk868;
    uint64_t unk870;
    uint64_t unk878;
    uint64_t unk880;
    uint64_t unk888;
    uint64_t unk890;
    uint64_t unk898;
    uint64_t unk8A0;
    uint64_t unk8A8;
    uint64_t unk8B0;
    uint64_t unk8B8;
    uint64_t unk8C0;
    uint64_t unk8C8;
    uint64_t unk8D0;
    uint64_t unk8D8;
    uint64_t unk8E0;
    uint64_t unk8E8;
    uint64_t unk8F0;
    uint64_t unk8F8;
    uint64_t unk900;
    uint64_t unk908;
    uint64_t unk910;
    uint64_t unk918;
    uint64_t unk920;
    uint64_t unk928;
    uint64_t unk930;
    uint64_t unk938;
    uint64_t unk940;
    uint64_t unk948;
    uint64_t unk950;
    uint64_t unk958;
    uint64_t unk960;
    uint64_t unk968;
    uint64_t unk970;
    uint64_t unk978;
    uint64_t unk980;
    uint64_t unk988;
    uint64_t unk990;
    uint64_t unk998;
    uint64_t unk9A0;
    uint64_t unk9A8;
    uint64_t unk9B0;
    uint64_t unk9B8;
    uint64_t unk9C0;
    uint64_t unk9C8;
    uint64_t unk9D0;
    uint64_t unk9D8;
    uint64_t unk9E0;
    uint64_t unk9E8;
    uint64_t unk9F0;
    uint64_t unk9F8;
    uint64_t unkA00;
    uint64_t unkA08;
    uint64_t unkA10;
    uint64_t unkA18;
    uint64_t unkA20;
    uint64_t unkA28;
    uint64_t unkA30;
    uint64_t unkA38;
    uint64_t unkA40;
    uint64_t unkA48;
    uint64_t unkA50;
    uint64_t unkA58;
    uint64_t unkA60;
    uint64_t unkA68;
    uint64_t unkA70;
    uint64_t unkA78;
    uint64_t unkA80;
    uint64_t unkA88;
    uint64_t unkA90;
    uint64_t unkA98;
    uint64_t unkAA0;
    uint64_t unkAA8;
    uint64_t unkAB0;
    uint64_t unkAB8;
    uint64_t unkAC0;
    uint64_t unkAC8;
    uint64_t unkAD0;
    uint64_t unkAD8;
    uint64_t unkAE0;
    uint64_t unkAE8;
    uint64_t unkAF0;
    uint64_t unkAF8;
    uint64_t unkB00;
    uint64_t unkB08;
    uint64_t unkB10;
    uint64_t unkB18;
    uint64_t unkB20;
    uint64_t unkB28;
    uint64_t unkB30;
    uint64_t unkB38;
    uint64_t unkB40;
    uint64_t unkB48;
    uint64_t unkB50;
    uint64_t unkB58;
    uint64_t unkB60;
    uint64_t unkB68;
    uint64_t unkB70;
    uint64_t unkB78;
    uint64_t unkB80;
    uint64_t unkB88;
    uint64_t unkB90;
    uint64_t unkB98;
    uint64_t unkBA0;
    uint64_t unkBA8;
    uint64_t unkBB0;
    uint64_t unkBB8;
    uint64_t unkBC0;
    uint64_t unkBC8;
    uint64_t unkBD0;
    uint64_t unkBD8;
    uint64_t unkBE0;
    uint64_t unkBE8;
    uint64_t unkBF0;
    uint64_t unkBF8;
    uint64_t unkC00;
    uint64_t unkC08;
    uint64_t unkC10;
    uint64_t unkC18;
    uint64_t unkC20;
    uint64_t unkC28;
    uint64_t unkC30;
    uint64_t unkC38;
    uint64_t unkC40;
    uint64_t unkC48;
    uint64_t unkC50;
    uint64_t unkC58;
    uint64_t unkC60;
    uint64_t unkC68;
    uint64_t unkC70;
    uint64_t unkC78;
    uint64_t unkC80;
    uint64_t unkC88;
    uint64_t unkC90;
    uint64_t unkC98;
    uint64_t unkCA0;
    uint64_t unkCA8;
    uint64_t unkCB0;
    uint64_t unkCB8;
    uint64_t unkCC0;
    uint64_t unkCC8;
    uint64_t unkCD0;
    uint64_t unkCD8;
    uint64_t unkCE0;
    uint64_t unkCE8;
    uint64_t unkCF0;
    uint64_t unkCF8;
    uint64_t unkD00;
    uint64_t unkD08;
    uint64_t unkD10;
    uint64_t unkD18;
    uint64_t unkD20;
    uint64_t unkD28;
    uint64_t unkD30;
    uint64_t unkD38;
    uint64_t unkD40;
    uint64_t unkD48;
    uint64_t unkD50;
    uint64_t unkD58;
    uint64_t unkD60;
    uint64_t unkD68;
    uint64_t unkD70;
    uint64_t unkD78;
    uint64_t unkD80;
    uint64_t unkD88;
    uint64_t unkD90;
    uint64_t unkD98;
    uint64_t unkDA0;
    uint64_t unkDA8;
    uint64_t unkDB0;
    uint64_t unkDB8;
    uint64_t unkDC0;
    uint64_t unkDC8;
    uint64_t unkDD0;
    uint64_t unkDD8;
    uint64_t unkDE0;
    uint64_t unkDE8;
    uint64_t unkDF0;
    uint64_t unkDF8;
    uint64_t unkE00;
    uint64_t unkE08;
    uint64_t unkE10;
    uint64_t unkE18;
    uint64_t unkE20;
    uint64_t unkE28;
    uint64_t unkE30;
    uint64_t unkE38;
    uint64_t unkE40;
    uint64_t unkE48;
    uint64_t unkE50;
    uint64_t unkE58;
    uint64_t unkE60;
    uint64_t unkE68;
    uint64_t unkE70;
    uint64_t unkE78;
    uint64_t unkE80;
    uint64_t unkE88;
    uint64_t unkE90;
    uint64_t unkE98;
    uint64_t unkEA0;
    uint64_t unkEA8;
    uint64_t unkEB0;
    uint64_t unkEB8;
    uint64_t unkEC0;
    uint64_t unkEC8;
    uint64_t unkED0;
    uint64_t unkED8;
    uint64_t unkEE0;
    uint64_t unkEE8;
    uint64_t unkEF0;
    uint64_t unkEF8;
    uint64_t unkF00;
    uint64_t unkF08;
    uint64_t unkF10;
    uint64_t unkF18;
    uint64_t unkF20;
    uint64_t unkF28;
    uint64_t unkF30;
    uint64_t unkF38;
    uint64_t unkF40;
    uint64_t unkF48;
    uint64_t unkF50;
    uint64_t unkF58;
    uint64_t unkF60;
    uint64_t unkF68;
    uint64_t unkF70;
    uint64_t unkF78;
    uint64_t unkF80;
    uint64_t unkF88;
    uint64_t unkF90;
    uint64_t unkF98;
    uint64_t unkFA0;
    uint64_t unkFA8;
    uint64_t unkFB0;
    uint64_t unkFB8;
    uint64_t unkFC0;
    uint64_t unkFC8;
    uint64_t unkFD0;
    uint64_t unkFD8;
    uint64_t unkFE0;
    uint64_t unkFE8;
    uint64_t unkFF0;
    uint64_t unkFF8;
    uint64_t unk1000;
    uint64_t unk1008;
    uint64_t unk1010;
    uint64_t unk1018;
    uint64_t unk1020;
    uint64_t unk1028;
    uint64_t unk1030;
    uint64_t unk1038;
    uint64_t unk1040;
    uint64_t unk1048;
    uint64_t unk1050;
    uint64_t unk1058;
    uint64_t unk1060;
    uint64_t unk1068;
    uint64_t unk1070;
    uint64_t unk1078;
    uint64_t unk1080;
    uint64_t unk1088;
    uint64_t unk1090;
    uint64_t unk1098;
    uint64_t unk10A0;
    uint64_t unk10A8;
    uint64_t unk10B0;
    uint64_t unk10B8;
    uint64_t unk10C0;
    uint64_t unk10C8;
    uint64_t unk10D0;
    uint64_t unk10D8;
    uint64_t unk10E0;
    uint64_t unk10E8;
    uint64_t unk10F0;
    uint64_t unk10F8;
    uint64_t unk1100;
    uint64_t unk1108;
    uint64_t unk1110;
    uint64_t unk1118;
    uint64_t unk1120;
    uint64_t unk1128;
    uint64_t unk1130;
    uint64_t unk1138;
    uint64_t unk1140;
    uint64_t unk1148;
    uint64_t unk1150;
    uint64_t unk1158;
    uint64_t unk1160;
    uint64_t unk1168;
    uint64_t unk1170;
    uint64_t unk1178;
    uint64_t unk1180;
    uint64_t unk1188;
    uint64_t unk1190;
    uint64_t unk1198;
    uint64_t unk11A0;
    uint64_t unk11A8;
    uint64_t unk11B0;
    uint64_t unk11B8;
    uint64_t unk11C0;
    uint64_t unk11C8;
    uint64_t unk11D0;
    uint64_t unk11D8;
    uint64_t unk11E0;
    uint64_t unk11E8;
    uint64_t unk11F0;
    uint64_t unk11F8;
    uint64_t unk1200;
    uint64_t unk1208;
    uint64_t unk1210;
    uint64_t unk1218;
    uint64_t unk1220;
    uint64_t unk1228;
    uint64_t unk1230;
    uint64_t unk1238;
    uint64_t unk1240;
    uint64_t unk1248;
    uint64_t unk1250;
    uint64_t unk1258;
    uint64_t unk1260;
    uint64_t unk1268;
    uint64_t unk1270;
    uint64_t unk1278;
    uint64_t unk1280;
    uint64_t unk1288;
    uint64_t unk1290;
    uint64_t unk1298;
    uint64_t unk12A0;
    uint64_t unk12A8;
    uint64_t unk12B0;
    uint64_t unk12B8;
    uint64_t unk12C0;
    uint64_t unk12C8;
    uint64_t unk12D0;
    uint64_t unk12D8;
    uint64_t unk12E0;
    uint64_t unk12E8;
    uint64_t unk12F0;
    uint64_t unk12F8;
    uint64_t unk1300;
    uint64_t unk1308;
    uint64_t unk1310;
    uint64_t unk1318;
    uint64_t unk1320;
    uint64_t unk1328;
    uint64_t unk1330;
    uint64_t unk1338;
    uint64_t unk1340;
    uint64_t unk1348;
    uint64_t unk1350;
    uint64_t unk1358;
    uint64_t unk1360;
    uint64_t unk1368;
    uint64_t unk1370;
    uint64_t unk1378;
    uint64_t unk1380;
    uint64_t unk1388;
    uint64_t unk1390;
    uint64_t unk1398;
    uint64_t unk13A0;
    uint64_t unk13A8;
    uint64_t unk13B0;
    uint64_t unk13B8;
    uint64_t unk13C0;
    uint64_t unk13C8;
    uint64_t unk13D0;
    uint64_t unk13D8;
    uint64_t unk13E0;
    uint64_t unk13E8;
    uint64_t unk13F0;
    uint64_t unk13F8;
    uint64_t unk1400;
    uint64_t unk1408;
    uint64_t unk1410;
    uint64_t unk1418;
    uint64_t unk1420;
    uint64_t unk1428;
    uint64_t unk1430;
    uint64_t unk1438;
    uint64_t unk1440;
    uint64_t unk1448;
    uint64_t unk1450;
    uint64_t unk1458;
    uint64_t unk1460;
    uint64_t unk1468;
    uint64_t unk1470;
    uint64_t unk1478;
    uint64_t unk1480;
    uint64_t unk1488;
    uint64_t unk1490;
    uint64_t unk1498;
    uint64_t unk14A0;
    uint64_t unk14A8;
    uint64_t unk14B0;
    uint64_t unk14B8;
    uint64_t unk14C0;
    uint64_t unk14C8;
    uint64_t unk14D0;
    uint64_t unk14D8;
    uint64_t unk14E0;
    uint64_t unk14E8;
    uint64_t unk14F0;
    uint64_t unk14F8;
    uint64_t unk1500;
    uint64_t unk1508;
    uint64_t unk1510;
    uint64_t unk1518;
    uint64_t unk1520;
    uint64_t unk1528;
    uint64_t unk1530;
    uint64_t unk1538;
    uint64_t unk1540;
    uint64_t unk1548;
    uint64_t unk1550;
    uint64_t unk1558;
    uint64_t unk1560;
    uint64_t unk1568;
    uint64_t unk1570;
    uint64_t unk1578;
    uint64_t unk1580;
    uint64_t unk1588;
    uint64_t unk1590;
    uint64_t unk1598;
    uint64_t unk15A0;
    uint64_t unk15A8;
    uint64_t unk15B0;
    uint64_t unk15B8;
    uint64_t unk15C0;
    uint64_t unk15C8;
    uint64_t unk15D0;
    uint64_t unk15D8;
    uint64_t unk15E0;
    uint64_t unk15E8;
    uint64_t unk15F0;
    uint64_t unk15F8;
    uint64_t unk1600;
    uint64_t unk1608;
    uint64_t unk1610;
    uint64_t unk1618;
    uint64_t unk1620;
    uint64_t unk1628;
    uint64_t unk1630;
    uint64_t unk1638;
    uint64_t unk1640;
    uint64_t unk1648;
    uint64_t unk1650;
    uint64_t unk1658;
    uint64_t unk1660;
    uint64_t unk1668;
    uint64_t unk1670;
    uint64_t unk1678;
    uint64_t unk1680;
    uint64_t unk1688;
    uint64_t unk1690;
    uint64_t unk1698;
    uint64_t unk16A0;
    uint64_t unk16A8;
    uint64_t unk16B0;
    uint64_t unk16B8;
    uint64_t unk16C0;
    uint64_t unk16C8;
    uint64_t unk16D0;
    uint64_t unk16D8;
    uint64_t unk16E0;
    uint64_t unk16E8;
    uint64_t unk16F0;
    uint64_t unk16F8;
    uint64_t unk1700;
    uint64_t unk1708;
    uint64_t unk1710;
    uint64_t unk1718;
    uint64_t unk1720;
    uint64_t unk1728;
    uint64_t unk1730;
    uint64_t unk1738;
    uint64_t unk1740;
    uint64_t unk1748;
    uint64_t unk1750;
    uint64_t unk1758;
    uint64_t unk1760;
    uint64_t unk1768;
    uint64_t unk1770;
    uint64_t unk1778;
    uint64_t unk1780;
    uint64_t unk1788;
    uint64_t unk1790;
    uint64_t unk1798;
    uint64_t unk17A0;
    uint64_t unk17A8;
    uint64_t unk17B0;
    uint64_t unk17B8;
    uint64_t unk17C0;
    uint64_t unk17C8;
    uint64_t unk17D0;
    uint64_t unk17D8;
    uint64_t unk17E0;
    uint64_t unk17E8;
    uint64_t unk17F0;
    uint64_t unk17F8;
    uint64_t unk1800;
    uint64_t unk1808;
    uint64_t unk1810;
    uint64_t unk1818;
    uint64_t unk1820;
    uint64_t unk1828;
    uint64_t unk1830;
    uint64_t unk1838;
    uint64_t unk1840;
    uint64_t unk1848;
    uint64_t unk1850;
    uint64_t unk1858;
    uint64_t unk1860;
    uint64_t unk1868;
    uint64_t unk1870;
    uint64_t unk1878;
    uint64_t unk1880;
    uint64_t unk1888;
    uint64_t unk1890;
    uint64_t unk1898;
    uint64_t unk18A0;
    uint64_t unk18A8;
    uint64_t unk18B0;
    uint64_t unk18B8;
    uint64_t unk18C0;
    uint64_t unk18C8;
    uint64_t unk18D0;
    uint64_t unk18D8;
    uint64_t unk18E0;
    uint64_t unk18E8;
    uint64_t unk18F0;
    uint64_t unk18F8;
    uint64_t unk1900;
    uint64_t unk1908;
    uint64_t unk1910;
    uint64_t unk1918;
    uint64_t unk1920;
    uint64_t unk1928;
    uint64_t unk1930;
    uint64_t unk1938;
    uint64_t unk1940;
    uint64_t unk1948;
    uint64_t unk1950;
    uint64_t unk1958;
    uint64_t unk1960;
    uint64_t unk1968;
    uint64_t unk1970;
    uint64_t unk1978;
    uint64_t unk1980;
    uint64_t unk1988;
    uint64_t unk1990;
    uint64_t unk1998;
    uint64_t unk19A0;
    uint64_t unk19A8;
    uint64_t unk19B0;
    uint64_t unk19B8;
    uint64_t unk19C0;
    uint64_t unk19C8;
    uint64_t unk19D0;
    uint64_t unk19D8;
    uint64_t unk19E0;
    uint64_t unk19E8;
    uint64_t unk19F0;
    uint64_t unk19F8;
    uint64_t unk1A00;
    uint64_t unk1A08;
    uint64_t unk1A10;
    uint64_t unk1A18;
    uint64_t unk1A20;
    uint64_t unk1A28;
    uint64_t unk1A30;
    uint64_t unk1A38;
    uint64_t unk1A40;
    uint64_t unk1A48;
    uint64_t unk1A50;
    uint64_t unk1A58;
    uint64_t unk1A60;
    uint64_t unk1A68;
    uint64_t unk1A70;
    uint64_t unk1A78;
    uint64_t unk1A80;
    uint64_t unk1A88;
    uint64_t unk1A90;
    uint64_t unk1A98;
    uint64_t unk1AA0;
    uint64_t unk1AA8;
    uint64_t unk1AB0;
    uint64_t unk1AB8;
    uint64_t unk1AC0;
    uint64_t unk1AC8;
    uint64_t unk1AD0;
    uint64_t unk1AD8;
    uint64_t unk1AE0;
    uint64_t unk1AE8;
    uint64_t unk1AF0;
    uint64_t unk1AF8;
    uint64_t unk1B00;
    uint64_t unk1B08;
    uint64_t unk1B10;
    uint64_t unk1B18;
    uint64_t unk1B20;
    uint64_t unk1B28;
    uint64_t unk1B30;
    uint64_t unk1B38;
    uint64_t unk1B40;
    uint64_t unk1B48;
    uint64_t unk1B50;
    uint64_t unk1B58;
    uint64_t unk1B60;
    uint64_t unk1B68;
    uint64_t unk1B70;
    uint64_t unk1B78;
    uint64_t unk1B80;
    uint64_t unk1B88;
    uint64_t unk1B90;
    uint64_t unk1B98;
    uint64_t unk1BA0;
    uint64_t unk1BA8;
    uint64_t unk1BB0;
    uint64_t unk1BB8;
    uint64_t unk1BC0;
    uint64_t unk1BC8;
    uint64_t unk1BD0;
    uint64_t unk1BD8;
    uint64_t unk1BE0;
    uint64_t unk1BE8;
    uint64_t unk1BF0;
    uint64_t unk1BF8;
    uint64_t unk1C00;
    uint64_t unk1C08;
    uint64_t unk1C10;
    uint64_t unk1C18;
    uint64_t unk1C20;
    uint64_t unk1C28;
    uint64_t unk1C30;
    uint64_t unk1C38;
    uint64_t unk1C40;
    uint64_t unk1C48;
    uint64_t unk1C50;
    uint64_t unk1C58;
    uint64_t unk1C60;
    uint64_t unk1C68;
    uint64_t unk1C70;
    uint64_t unk1C78;
    uint64_t unk1C80;
    uint64_t unk1C88;
    uint64_t unk1C90;
    uint64_t unk1C98;
    uint64_t unk1CA0;
    uint64_t unk1CA8;
    uint64_t unk1CB0;
    uint64_t unk1CB8;
    uint64_t unk1CC0;
    uint64_t unk1CC8;
    uint64_t unk1CD0;
    uint64_t unk1CD8;
    uint64_t unk1CE0;
    uint64_t unk1CE8;
    uint64_t unk1CF0;
    uint64_t unk1CF8;
    uint64_t unk1D00;
    uint64_t unk1D08;
    uint64_t unk1D10;
    uint64_t unk1D18;
    uint64_t unk1D20;
    uint64_t unk1D28;
    uint64_t unk1D30;
    uint64_t unk1D38;
    uint64_t unk1D40;
    uint64_t unk1D48;
    uint64_t unk1D50;
    uint64_t unk1D58;
    uint64_t unk1D60;
    uint64_t unk1D68;
    uint64_t unk1D70;
    uint64_t unk1D78;
    uint64_t unk1D80;
    uint64_t unk1D88;
    uint64_t unk1D90;
    uint64_t unk1D98;
    uint64_t unk1DA0;
    uint64_t unk1DA8;
    uint64_t unk1DB0;
    uint64_t unk1DB8;
    uint64_t unk1DC0;
    uint64_t unk1DC8;
    uint64_t unk1DD0;
    uint64_t unk1DD8;
    uint64_t unk1DE0;
    uint64_t unk1DE8;
    uint64_t unk1DF0;
    uint64_t unk1DF8;
    uint64_t unk1E00;
    uint64_t unk1E08;
    uint64_t unk1E10;
    uint64_t unk1E18;
    uint64_t unk1E20;
    uint64_t unk1E28;
    uint64_t unk1E30;
    uint64_t unk1E38;
    uint64_t unk1E40;
    uint64_t unk1E48;
    uint64_t unk1E50;
    uint64_t unk1E58;
    uint64_t unk1E60;
    uint64_t unk1E68;
    uint64_t unk1E70;
    uint64_t unk1E78;
    uint64_t unk1E80;
    uint64_t unk1E88;
    uint64_t unk1E90;
    uint64_t unk1E98;
    uint64_t unk1EA0;
    uint64_t unk1EA8;
    uint64_t unk1EB0;
    uint64_t unk1EB8;
    uint64_t unk1EC0;
    uint64_t unk1EC8;
    uint64_t unk1ED0;
    uint64_t unk1ED8;
    uint64_t unk1EE0;
    uint64_t unk1EE8;
    uint64_t unk1EF0;
    uint64_t unk1EF8;
    uint64_t unk1F00;
    uint64_t unk1F08;
    uint64_t unk1F10;
    uint64_t unk1F18;
    uint64_t unk1F20;
    uint64_t unk1F28;
    uint64_t unk1F30;
    uint64_t unk1F38;
    uint64_t unk1F40;
    uint64_t unk1F48;
    uint64_t unk1F50;
    uint64_t unk1F58;
    uint64_t unk1F60;
    uint64_t unk1F68;
    uint64_t unk1F70;
    uint64_t unk1F78;
    uint64_t unk1F80;
    uint64_t unk1F88;
    uint64_t unk1F90;
    uint64_t unk1F98;
    uint64_t unk1FA0;
    uint64_t unk1FA8;
    uint64_t unk1FB0;
    uint64_t unk1FB8;
    uint64_t unk1FC0;
    uint64_t unk1FC8;
    uint64_t unk1FD0;
    uint64_t unk1FD8;
    uint64_t unk1FE0;
    uint64_t unk1FE8;
    uint64_t unk1FF0;
    uint64_t unk1FF8;
    uint64_t unk2000;
    uint64_t unk2008;
    uint64_t unk2010;
    TableEntry* entries;
};

// Whether the key is in the table.
bool Table::FUN_141d6bbb0(const uint64_t& key) const
{
    return Find(HashKey(key), key) ? true : false;
}
}   // namespace f4m_141d6bbb0

// @f4 0x141d6bcc0
namespace f4m_141d6bcc0 {
extern void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);
extern void FUN_141d6bf10(void* table, void* entries, uint32_t hash, void* entry);

void FUN_141d6bcc0(void* self)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t oldCap = *reinterpret_cast<uint32_t*>(base + 0x4);
    uint8_t* oldEntries = *reinterpret_cast<uint8_t**>(base + 0x2018);
    uint32_t newCap = (oldCap != 0) ? (oldCap * 2) : 0x100;
    uint8_t* newEntries = base + 0x18;
    *reinterpret_cast<uint32_t*>(base + 0x4) = newCap;
    *reinterpret_cast<uint32_t*>(base + 0x8) = newCap;
    *reinterpret_cast<uint8_t**>(base + 0x2018) = newEntries;
    *reinterpret_cast<uint32_t*>(base + 0xc) = newCap;
    if (newEntries != nullptr && newCap != 0) {
        uint8_t* p = newEntries + 0x18;
        uint32_t n = newCap;
        do {
            *reinterpret_cast<void**>(p) = nullptr;
            p += 0x20;
            --n;
        } while (n != 0);
    }
    if (oldEntries != nullptr && oldCap != 0) {
        uint32_t n = oldCap;
        do {
            --n;
            if (*reinterpret_cast<void**>(oldEntries + 0x18) != nullptr) {
                uint32_t hash;
                FUN_141b10830(&hash, *reinterpret_cast<uint64_t*>(oldEntries), 0);
                FUN_141d6bf10(self, *reinterpret_cast<void**>(base + 0x2018), hash, oldEntries);
            }
            oldEntries += 0x20;
        } while (n != 0);
    }
}
}   // namespace f4m_141d6bcc0

// @f4 0x141d6bd70
namespace f4m_141d6bd70 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;  // thread memory context
extern char DAT_1438cc980;
extern int DAT_1438cce00;

struct ScopedMemoryContext {
  explicit ScopedMemoryContext(unsigned int context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
  ~ScopedMemoryContext() throw() { DAT_146a8c9c0 = saved; }
  unsigned int saved;
};

void FUN_141b0f450(void *manager, int *state) throw();

class MemoryManager {
public:
  void *Allocate(size_t size, unsigned int alignment, bool aligned) throw();
};

static __forceinline void *MemoryManagerAllocate(size_t size) throw() {
  if (DAT_1438cce00 != 2)
    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
  return ((MemoryManager *)&DAT_1438cc980)->Allocate(size, 0, false);
}

extern const void *DAT_142c5cd88[];  // BSConnectPoint::ChildOrigin vftable

class NiRefObject {
public:
  typedef void (*DeleteThisFn)(NiRefObject *);
  void DeleteThis() throw() { ((DeleteThisFn)((void **)vfptr)[1])(this); }
  void IncRefCount() throw() { _InterlockedIncrement(&m_uiRefCount); }
  void DecRefCount() throw() {
    unsigned int uiCount = _InterlockedDecrement(&m_uiRefCount);
    if (uiCount == 0)
      DeleteThis();
  }
  ~NiRefObject() throw();
  const void *const *vfptr;
  volatile long m_uiRefCount;
};

template <class T> class NiPointer {
public:
  NiPointer &operator=(T *pObject) throw() {
    T *pOld = m_pObject;
    if (pOld != pObject) {
      if (pObject)
        pObject->IncRefCount();
      m_pObject = pObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const throw() { return m_pObject; }
  T *operator->() const throw() { return m_pObject; }
  T *m_pObject;
};

class NiExtraData : public NiRefObject {
public:
  NiExtraData(const BSFixedString &kName) throw();
  BSFixedString m_kName;
};

class NiObjectNET : public NiRefObject {
public:
  bool AddExtraData(NiExtraData *pkExtra) throw();
};

class NiNode : public NiObjectNET {};

extern BSFixedString DAT_146542bd8;

namespace BSConnectPoint {

class ChildOrigin : public NiExtraData {
public:
  ChildOrigin() throw() : NiExtraData(DAT_146542bd8) {
    vfptr = DAT_142c5cd88;
    bIsBoneRef = true;
    pOrigin = 0;
    uiID = 0;
    ucIndex = 0;
    bKeptBones = false;
  }
  static void *operator new(size_t size) throw() { return MemoryManagerAllocate(size); }
  static void operator delete(void *) throw();

  __forceinline void SetOrigin(NiNode *apOrigin) throw() {
    if (apOrigin)
      apOrigin->IncRefCount();
    NiNode *pOld = pOrigin;
    if (!bIsBoneRef && pOld)
      pOld->DecRefCount();
    bIsBoneRef = false;
    pOrigin = apOrigin;
  }

  bool bIsBoneRef;
  NiNode *pOrigin;
  unsigned int uiID;
  unsigned char ucIndex;
  bool bKeptBones;
};

class SkinAttach {
public:
  char KillMap[0x2028];
  NiPointer<ChildOrigin> spOriginData;

  void SaveOriginData(NiObjectNET *apObject, NiNode *apOrigin, unsigned int auiID, unsigned char aucIndex,
                      bool abKeptBones);
};

// src: PC_PDB_2019 0x141d6bd70
void SkinAttach::SaveOriginData(NiObjectNET *apObject, NiNode *apOrigin, unsigned int auiID,
                                unsigned char aucIndex, bool abKeptBones) {
  if (!spOriginData) {
    ScopedMemoryContext kContext(0x3c);
    spOriginData = new ChildOrigin;
    spOriginData->SetOrigin(apOrigin);
    spOriginData->uiID = auiID;
    spOriginData->ucIndex = aucIndex;
    spOriginData->bKeptBones = abKeptBones;
  }
  apObject->AddExtraData(spOriginData);
}

}  // namespace BSConnectPoint
}   // namespace f4m_141d6bd70

// @f4 0x141d6bf10
namespace f4m_141d6bf10 {
struct SetEntry
{
    uint64_t key;
    uint64_t data[2];
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool FUN_141d6bf10(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    FUN_141b10830(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace f4m_141d6bf10
