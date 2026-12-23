// src/f4staging/f4blk_140c10000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSScrapArray.h"

// @f4 0x140c18010
namespace f4m_140c18010 {
class SortedArray;
class SortedObject;
class EntryOrder;

extern int32_t FUN_140c159e0(const SortedArray* entries, SortedObject* const& entry, const EntryOrder& compare);
extern void FUN_140c1a900(SortedArray* entries, uint32_t index, SortedObject* const& entry);

int32_t FUN_140c18010(SortedArray* entries, SortedObject* const& entry, const EntryOrder& compare)
{
    const int32_t index = FUN_140c159e0(entries, entry, compare);
    if (index != -1)
        FUN_140c1a900(entries, index, entry);
    return index;
}
}   // namespace f4m_140c18010

// @f4 0x140c18050
namespace f4m_140c18050 {
extern void FUN_141b10d00(void*);

// Record whose tail storage is handed to the allocator.
struct Rec140c18050 {
    void* unk00;        // +0x00
    void* unk08;        // +0x08
    uint32_t unk10;     // +0x10
    uint32_t unk14;     // +0x14
    char slot18[1];     // +0x18, storage handed to the allocator
};

Rec140c18050* FUN_140c18050(Rec140c18050* rec)
{
    rec->unk00 = 0;
    rec->unk08 = 0;
    rec->unk10 = 0;
    FUN_141b10d00(rec->slot18);
    return rec;
}
}   // namespace f4m_140c18050

// @f4 0x140c18080
namespace f4m_140c18080 {
extern void FUN_141b10d00(void*);

// Record whose tail storage is handed to the allocator.
struct Rec140c18080 {
    void* unk00;        // +0x00
    void* unk08;        // +0x08
    uint32_t unk10;     // +0x10
    uint32_t unk14;     // +0x14
    char slot18[1];     // +0x18, storage handed to the allocator
};

Rec140c18080* FUN_140c18080(Rec140c18080* rec)
{
    rec->unk00 = 0;
    rec->unk08 = 0;
    rec->unk10 = 0;
    FUN_141b10d00(rec->slot18);
    return rec;
}
}   // namespace f4m_140c18080

// @f4 0x140c180b0
namespace f4m_140c180b0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140c180b0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140c180b0

// @f4 0x140c185d0
namespace f4m_140c185d0 {
void FUN_140c47ac0(char*, void*);
extern char DAT_142d2a650[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* FUN_140c185d0(char* arg0, uint32_t arg1, void* arg2)
{
    FUN_140c47ac0(arg0, arg2);
    *reinterpret_cast<uint32_t*>((arg0 + 0x18)) = arg1;
    *reinterpret_cast<char**>(arg0) = DAT_142d2a650;
    return arg0;
}
}   // namespace f4m_140c185d0

// @f4 0x140c18610
namespace f4m_140c18610 {
// The base record of a Pipboy value binding: vtable, a serial number, two
// one-byte type/flag fields and the name.  src: reasoned name (PipboyValue)
struct PipboyValue {
    void* vfptr;                     // 0x00
    int32_t serial;                  // 0x08
    uint8_t type;                    // 0x0C
    uint8_t flags;                   // 0x0D
    uint16_t pad0E;                  // 0x0E
    const char* name;                // 0x10
};

// A value binding that stores one unsigned integer.  src: RTTI
// (PipboyPrimitiveValue<unsigned int>)
struct PipboyPrimitiveValueUInt {
    PipboyValue base;                // 0x00
    uint32_t value;                  // 0x18
};

extern "C" void* FUN_140c47ac0(void* apSelf, const char* apName);
extern "C" void* DAT_142d2a688[];    // PipboyPrimitiveValue<unsigned int> vtable

// Initialises the value binding and returns it.  src: RTTI
// (PipboyPrimitiveValue<unsigned int>::PipboyPrimitiveValue)
PipboyPrimitiveValueUInt* PipboyPrimitiveValueUInt_Construct(PipboyPrimitiveValueUInt* self, uint32_t value, const char* name)
{
    FUN_140c47ac0(self, name);
    self->base.vfptr = DAT_142d2a688;
    self->value = value;
    return self;
}
}   // namespace f4m_140c18610

// @f4 0x140c18650
namespace f4m_140c18650 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x10];
	float f18;
};

extern void* DAT_142d2a6c0[];
void FUN_140c47ac0(Object*, unsigned __int64);

Object* FUN_140c18650(Object* apThis, float afArg1, unsigned __int64 auiArg2)
{
	FUN_140c47ac0(apThis, auiArg2);
	apThis->f18 = afArg1;
	apThis->pVtable = DAT_142d2a6c0;
	return apThis;
}
}   // namespace f4m_140c18650

// @f4 0x140c18690
namespace f4m_140c18690 {
// The fixed-string primitive value of the Pipboy.  src: RTTI
struct PipboyPrimitiveValue {
    void** vtable;      // +0x00
    char pad08[0x10];
    void* value;        // +0x18  BSFixedStringCS
};

// PipboyPrimitiveValue<BSFixedStringCS> vtable.  src: RTTI
extern "C" void* DAT_142d2a5e0[];

void FUN_140c47ac0(void* self, void* arg);
void* FUN_141b42770(void* dest, const void* source);
void FUN_141b427e0(void* self);

// Builds a fixed-string primitive value from the given string.  src: reasoned name
void* FUN_140c18690(PipboyPrimitiveValue* self, void* source, void* arg)
{
    FUN_140c47ac0(self, arg);
    *(void**)self = DAT_142d2a5e0;
    FUN_141b42770(&self->value, source);
    FUN_141b427e0(source);
    return self;
}
}   // namespace f4m_140c18690

// @f4 0x140c186e0
namespace f4m_140c186e0 {
extern "C" void FUN_140c47ac0(void* self, void* arg);
extern "C" void* DAT_142d2a618;

struct PipboyPrimitiveValue_bool_140c186e0 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t value;
};

extern "C" PipboyPrimitiveValue_bool_140c186e0* FUN_140c186e0(PipboyPrimitiveValue_bool_140c186e0* self, uint8_t value, void* arg)
{
    FUN_140c47ac0(self, arg);
    self->value = value;
    self->vtable = &DAT_142d2a618;
    return self;
}
}   // namespace f4m_140c186e0

// @f4 0x140c18770
namespace f4m_140c18770 {
void FUN_1401a33e0(char*, uint32_t*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* FUN_140c18770(char* arg0, char* arg1)
{
    uint32_t out1;
    *reinterpret_cast<char**>(arg0) = 0;
    uint32_t value1 = *reinterpret_cast<uint32_t*>(arg1);
    out1 = value1;
    FUN_1401a33e0((arg0 + 0x8), &out1);
    return arg0;
}
}   // namespace f4m_140c18770

// @f4 0x140c187b0
namespace f4m_140c187b0 {
struct PipboyInventoryData_StackEntry;  // PipboyInventoryData::StackEntry
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);

// BSTArray<PipboyInventoryData::StackEntry*, BSScrapArrayAllocator>
struct PipboyInventoryData_StackEntryPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void FUN_140c187b0();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void PipboyInventoryData_StackEntryPtrArrayScrap::FUN_140c187b0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
}
}   // namespace f4m_140c187b0

// @f4 0x140c187e0
namespace f4m_140c187e0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_140c187e0();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_140c187e0()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_140c187e0

// @f4 0x140c18840
namespace f4m_140c18840 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140c19c90(void*);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_140c18840(void* apArg1)
{
    FUN_140c19c90(apArg1);
    void* obj = *(void**)apArg1;
    if (obj != nullptr)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, obj, 0);
        *(void**)apArg1 = nullptr;
    }
}
}   // namespace f4m_140c18840

// @f4 0x140c188d0
namespace f4m_140c188d0 {
struct Entry {
    uint64_t field_00;
    void* resource;
};

struct Counts {
    uint32_t count;
    uint32_t field_08;
};

struct Container {
    uint32_t field_00;
    Counts counts;
    uint32_t field_0c;
    uint8_t field_10[16];
    Entry* entries;
};

void FUN_140c1ac10(Entry* entry, Entry* source);
void FUN_141b0f450(void* heap, void* guard);
void FUN_141b0f2e0(void* heap, void* memory, bool flag);
extern char DAT_1438cc980;
extern int DAT_1438cce00;

// Releases every entry's resource, frees the entry block and clears the counts.
void FUN_140c188d0(Container* container)
{
    Entry* entries = container->entries;
    if (entries) {
        Entry* entry = entries;
        uint32_t remaining = container->counts.count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->resource) {
                    FUN_140c1ac10(entry, entry);
                    entry->resource = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        void* block = container->entries;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->entries = 0;
        container->field_0c = 0;
    } else {
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->field_0c = 0;
    }
}
}   // namespace f4m_140c188d0

// @f4 0x140c18a30
namespace f4m_140c18a30 {
class BSFixedStringCS;

struct BSFixedStringCS_140c18a30
{
    void FUN_141b427e0(); // destructor

    const char* data;
};

// src: RTTI
class PipboyValue
{
public:
    PipboyValue() {}
    virtual ~PipboyValue() {}

    uint8_t unk08[0x10];
};

void FUN_140c47af0(PipboyValue* value); // base class destructor

// src: RTTI
template <class T>
class PipboyPrimitiveValue : public PipboyValue
{
public:
    PipboyPrimitiveValue() {}
    virtual ~PipboyPrimitiveValue() {}

    void FUN_140c18a30();

    BSFixedStringCS_140c18a30 value; // 0x18
};

// Destructor: releases the string and runs the base destructor.
template <>
void PipboyPrimitiveValue<BSFixedStringCS>::FUN_140c18a30()
{
    // A destructor first reinstalls its own vtable; the trivial constructor does exactly that.
    this->PipboyPrimitiveValue::PipboyPrimitiveValue();
    value.FUN_141b427e0();
    FUN_140c47af0(this);
}
}   // namespace f4m_140c18a30

// @f4 0x140c18a90
namespace f4m_140c18a90 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140c19c90(void*);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_140c18a90(void* apArg1)
{
    FUN_140c19c90(apArg1);
    void* obj = *(void**)apArg1;
    if (obj != nullptr)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, obj, 0);
        *(void**)apArg1 = nullptr;
    }
}
}   // namespace f4m_140c18a90

// @f4 0x140c18b10
namespace f4m_140c18b10 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_140c18b10(char* arg0, uint32_t arg1)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arg0 + 0x18));
    if (value1 != arg1) {
        char* value2 = *reinterpret_cast<char**>(arg0);
        *reinterpret_cast<uint32_t*>((arg0 + 0x18)) = arg1;
        (*reinterpret_cast<void (***)(char*)>(arg0))[5](arg0);
    }
    return arg0;
}
}   // namespace f4m_140c18b10

// @f4 0x140c18b30
namespace f4m_140c18b30 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_140c18b30(char* arg0, uint32_t arg1)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arg0 + 0x18));
    if (value1 != arg1) {
        char* value2 = *reinterpret_cast<char**>(arg0);
        *reinterpret_cast<uint32_t*>((arg0 + 0x18)) = arg1;
        (*reinterpret_cast<void (***)(char*)>(arg0))[5](arg0);
    }
    return arg0;
}
}   // namespace f4m_140c18b30

// @f4 0x140c18b80
namespace f4m_140c18b80 {
void FUN_141b42850(char*);
void FUN_141b427e0(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_140c18b80(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg1);
    char* value2 = *reinterpret_cast<char**>((arg0 + 0x18));
    if (value2 != value1) {
        FUN_141b42850((arg0 + 0x18));
        char* value4 = *reinterpret_cast<char**>(arg0);
        (*reinterpret_cast<void (***)(char*)>(arg0))[5](arg0);
    }
    FUN_141b427e0(arg1);
    return arg0;
}
}   // namespace f4m_140c18b80

// @f4 0x140c18bc0
namespace f4m_140c18bc0 {
// An option object that rebuilds itself when its setting changes; slot 5 applies the change.
class Option
{
public:
    virtual ~Option();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void OnChanged();

    uint8_t unk08[0x10];
    bool enabled;  // 0x18

    Option& FUN_140c18bc0(bool value);
};

// Sets the flag, notifying the object only when the value actually changes.
Option& Option::FUN_140c18bc0(bool value)
{
    if (enabled != value)
    {
        enabled = value;
        OnChanged();
    }
    return *this;
}
}   // namespace f4m_140c18bc0

// @f4 0x140c18db0
namespace f4m_140c18db0 {
struct Owner;
void FUN_140c105b0(Owner* owner, uint32_t value);

// Hands each value to the captured owner; always continues.
int FUN_140c18db0(Owner*** capture, const uint32_t* value)
{
    FUN_140c105b0(**capture, *value);
    return 1;
}
}   // namespace f4m_140c18db0
