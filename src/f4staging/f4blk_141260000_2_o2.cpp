// src/f4staging/f4blk_141260000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include <new>
#include <stdarg.h>

// @f4 0x141262000
namespace f4m_141262000 {
uint32_t FUN_141b10d80(char*, void*, uint32_t, uint32_t);
extern char DAT_142c4a948[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_141262000(char* arg0)
{
    struct Local20 {
        char* f0;
        char* f8;
    };
    Local20 out1;
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arg0 + 0x8));
    out1.f8 = arg0;
    out1.f0 = DAT_142c4a948;
    uint32_t result2 = FUN_141b10d80((arg0 + 0x10), &out1, value1, 0x100);
    return result2;
}
}   // namespace f4m_141262000

// @f4 0x141262040
namespace f4m_141262040 {
struct Anonymous_namespace_ConsoleHotkey;  // `anonymous_namespace'::ConsoleHotkey

// BSTArray<`anonymous_namespace'::ConsoleHotkey, BSTArrayHeapAllocator>
struct Anonymous_namespace_ConsoleHotkeyArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Anonymous_namespace_ConsoleHotkeyArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 48  /* sizeof(`anonymous_namespace'::ConsoleHotkey) */);
}
}   // namespace f4m_141262040

// @f4 0x141262080
namespace f4m_141262080 {
struct Anonymous_namespace_ConsoleMacro;  // `anonymous_namespace'::ConsoleMacro

// BSTArray<`anonymous_namespace'::ConsoleMacro, BSTArrayHeapAllocator>
struct Anonymous_namespace_ConsoleMacroArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Anonymous_namespace_ConsoleMacroArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 48  /* sizeof(`anonymous_namespace'::ConsoleMacro) */);
}
}   // namespace f4m_141262080

// @f4 0x141262140
namespace f4m_141262140 {
// `anonymous_namespace'::ConsoleHotkey (48 bytes)
struct Anonymous_namespace_ConsoleHotkey {
    // `anonymous_namespace'::ConsoleHotkey::~ConsoleHotkey  // src: modding community (Buffout 4 PDB)
    void FUN_141261860();

    uint8_t bytes[48];
};

// BSTArray<`anonymous_namespace'::ConsoleHotkey, BSTArrayHeapAllocator>
struct Anonymous_namespace_ConsoleHotkeyArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array: destroys every item; frees the block too when freeMemory is set.
void Anonymous_namespace_ConsoleHotkeyArray::Clear(bool freeMemory)
{
    if (data) {
        Anonymous_namespace_ConsoleHotkey* items = static_cast<Anonymous_namespace_ConsoleHotkey*>(data);
        uint32_t count = size;
        for (uint32_t i = 0; i < count; i++) {
            items[i].FUN_141261860();
        }
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141262140

// @f4 0x1412621b0
namespace f4m_1412621b0 {
// `anonymous_namespace'::ConsoleMacro (48 bytes)
struct Anonymous_namespace_ConsoleMacro {
    // `anonymous_namespace'::ConsoleMacro::~ConsoleMacro  // src: modding community (Buffout 4 PDB)
    void FUN_141261930();

    uint8_t bytes[48];
};

// BSTArray<`anonymous_namespace'::ConsoleMacro, BSTArrayHeapAllocator>
struct Anonymous_namespace_ConsoleMacroArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array: destroys every item; frees the block too when freeMemory is set.
void Anonymous_namespace_ConsoleMacroArray::Clear(bool freeMemory)
{
    if (data) {
        Anonymous_namespace_ConsoleMacro* items = static_cast<Anonymous_namespace_ConsoleMacro*>(data);
        uint32_t count = size;
        for (uint32_t i = 0; i < count; i++) {
            items[i].FUN_141261930();
        }
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1412621b0

// @f4 0x141262420
namespace f4m_141262420 {
void FUN_1404e16f0(void* member);

struct Entry_141262420
{
    uint8_t unk00[0x80];
    uint8_t unk80[0x80];
};

struct Owner_141262420
{
    Entry_141262420* entries;
};

void FUN_141262420(Owner_141262420* owner, uint32_t index, uint32_t count)
{
    Entry_141262420* entry = &owner->entries[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        FUN_1404e16f0(&entry->unk80);
        FUN_1404e16f0(&entry->unk00);
        ++entry;
    }
}
}   // namespace f4m_141262420

// @f4 0x141262470
namespace f4m_141262470 {
// The same machine code as BSTArray<BSPathingLocation,BSTArrayHeapAllocator>::DestructItems(uint,uint) (0x140790860); the declarations below are named after that copy's types.

// BSPathingLocation (48 bytes)
struct BSPathingLocation {
    // BSPathingLocation::~BSPathingLocation  // src: modding community (Buffout 4 PDB)
    void FUN_141261860();

    uint8_t bytes[48];
};

// BSTArray<BSPathingLocation, BSTArrayHeapAllocator>
struct BSPathingLocationArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_141262470(uint32_t start, uint32_t count);  // BSTArray::DestructItems  // src: modding community (Buffout 4 PDB)
};

// Runs the destructor of count items from start (the block stays).
void BSPathingLocationArray::FUN_141262470(uint32_t start, uint32_t count)
{
    BSPathingLocation* item = &static_cast<BSPathingLocation*>(data)[start];
    for (uint32_t i = 0; i < count; i++) {
        item->FUN_141261860();
        ++item;
    }
}
}   // namespace f4m_141262470

// @f4 0x1412624b0
namespace f4m_1412624b0 {
// The same machine code as BSTArray<BSPathingLocation,BSTArrayHeapAllocator>::DestructItems(uint,uint) (0x140790860); the declarations below are named after that copy's types.

// BSPathingLocation (48 bytes)
struct BSPathingLocation {
    // BSPathingLocation::~BSPathingLocation  // src: modding community (Buffout 4 PDB)
    void FUN_141261930();

    uint8_t bytes[48];
};

// BSTArray<BSPathingLocation, BSTArrayHeapAllocator>
struct BSPathingLocationArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1412624b0(uint32_t start, uint32_t count);  // BSTArray::DestructItems  // src: modding community (Buffout 4 PDB)
};

// Runs the destructor of count items from start (the block stays).
void BSPathingLocationArray::FUN_1412624b0(uint32_t start, uint32_t count)
{
    BSPathingLocation* item = &static_cast<BSPathingLocation*>(data)[start];
    for (uint32_t i = 0; i < count; i++) {
        item->FUN_141261930();
        ++item;
    }
}
}   // namespace f4m_1412624b0

// @f4 0x141262510
namespace f4m_141262510 {
extern void* DAT_1458e0ae0;
void FUN_141262e90(void*, const char*, void*);

void FUN_141262510(void* apArg1, void* apArg2)
{
    FUN_141262e90(DAT_1458e0ae0, "> %s", apArg2);
}
}   // namespace f4m_141262510

// @f4 0x141262530
namespace f4m_141262530 {
struct Item
{
    uint8_t unknown000[0x30];
};

Item* FUN_141262530(Item** items, uint32_t index)
{
    return &(*items)[index];
}
}   // namespace f4m_141262530

// @f4 0x141262540
namespace f4m_141262540 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_141262540(char* arg0)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arg0 + 0x8));
    uint32_t value2 = value1 == 2 ? 0x10000 : 0;
    uint32_t value3 = *reinterpret_cast<uint32_t*>((arg0 + 0x30));
    uint32_t value4 = value2 | value3;
    return value4;
}
}   // namespace f4m_141262540

// @f4 0x141262560
namespace f4m_141262560 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_141262560(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_141262560

// @f4 0x141262570
namespace f4m_141262570 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void* FUN_141262570(UnkObject* self) {
    return self->unk18;
}
}   // namespace f4m_141262570

// @f4 0x141262580
namespace f4m_141262580 {
// Reasoned: the length of the name at 0x38, 0 without one.
struct FUN_141262580_Object
{
    size_t FUN_141262580() const;

    uint8_t     unk00[0x38];
    const char* name; // 0x38
};

size_t FUN_141262580_Object::FUN_141262580() const
{
    return name ? strlen(name) : 0;
}
}   // namespace f4m_141262580

// @f4 0x1412625a0
namespace f4m_1412625a0 {
extern void* DAT_145adb510;
extern void* DAT_145adb520;
extern int DAT_145adb528;
extern void* DAT_142d85bf8;

void FUN_1412625a0()
{
    if (DAT_145adb510 == 0)
    {
        DAT_145adb528 = -1;
        DAT_145adb520 = &DAT_142d85bf8;
        DAT_145adb510 = &DAT_145adb520;
    }
}
}   // namespace f4m_1412625a0

// @f4 0x1412625e0
namespace f4m_1412625e0 {
extern void* DAT_145adb510;
extern void* DAT_145adb520;
extern int DAT_145adb528;
extern void* DAT_142d85bf8;

void FUN_1412625e0()
{
    if (DAT_145adb510 == 0)
    {
        DAT_145adb528 = -1;
        DAT_145adb520 = &DAT_142d85bf8;
        DAT_145adb510 = &DAT_145adb520;
    }
}
}   // namespace f4m_1412625e0

// @f4 0x141262620
namespace f4m_141262620 {
// Inserts one 4-byte element into a heap-allocated BSTArray at the given index.

// Opens a gap of one element at index, growing the block through the functor if needed.
bool FUN_141b10e10(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void* items, uint32_t capacity,
                   uint32_t index, uint32_t itemSize);

// A heap-allocated array of 4-byte elements.
struct BSTArrayInt_141262620 {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    int* Items() { return static_cast<int*>(heap.data); }
};

bool FUN_141262620(BSTArrayInt_141262620* array, uint32_t index, const int* value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->heap);
    bool inserted = FUN_141b10e10(&array->base, functor, array->heap.data, array->heap.capacity, index, sizeof(int));
    if (inserted) {
        new (&array->Items()[index]) int(*value);
    }
    return inserted;
}
}   // namespace f4m_141262620

// @f4 0x141262710
namespace f4m_141262710 {
struct Anonymous_namespace_ConsoleHotkey;  // `anonymous_namespace'::ConsoleHotkey

// BSTArray<`anonymous_namespace'::ConsoleHotkey, BSTArrayHeapAllocator>
struct Anonymous_namespace_ConsoleHotkeyArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void Anonymous_namespace_ConsoleHotkeyArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 48  /* sizeof(`anonymous_namespace'::ConsoleHotkey) */);
}
}   // namespace f4m_141262710

// @f4 0x141262740
namespace f4m_141262740 {
struct Anonymous_namespace_ConsoleMacro;  // `anonymous_namespace'::ConsoleMacro

// BSTArray<`anonymous_namespace'::ConsoleMacro, BSTArrayHeapAllocator>
struct Anonymous_namespace_ConsoleMacroArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void Anonymous_namespace_ConsoleMacroArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 48  /* sizeof(`anonymous_namespace'::ConsoleMacro) */);
}
}   // namespace f4m_141262740

// @f4 0x141262a40
namespace f4m_141262a40 {
extern uint32_t DAT_145adb4f8;
extern void* DAT_145adb4f0;
extern void DAT_142bf0bf0();
void FUN_141b41d40(void** str, const char* text);
int FUN_142936bcc(void (*func)());

// src: STRING "PickNext": returns the lazily constructed cached string.
void** GetPickNextString()
{
    if (!(DAT_145adb4f8 & 1)) {
        DAT_145adb4f8 |= 1;
        FUN_141b41d40(&DAT_145adb4f0, "PickNext");
        FUN_142936bcc(DAT_142bf0bf0);
    }
    return &DAT_145adb4f0;
}
}   // namespace f4m_141262a40

// @f4 0x141262aa0
namespace f4m_141262aa0 {
extern int DAT_145adb508;
extern unsigned char DAT_145adb500[];
void FUN_141b41d40(void*, const char*);
void FUN_142936bcc(void (*)());
void FUN_142bf0c00();

void* FUN_141262aa0()
{
    if ((DAT_145adb508 & 1) == 0)
    {
        DAT_145adb508 = DAT_145adb508 | 1;
        FUN_141b41d40(DAT_145adb500, "PickPrevious");
        FUN_142936bcc(FUN_142bf0c00);
    }
    return DAT_145adb500;
}
}   // namespace f4m_141262aa0

// @f4 0x141262b40
namespace f4m_141262b40 {
// FUN_141262b40: removes a run of 0x30-byte records from an array, keeping the order. When the run is as long as the
// array, every record is destroyed (FUN_141261860) and the size becomes 0; otherwise the run's records are destroyed,
// the records after the run move down over it and the size drops by the run's length. The array uses include/
// BSTArray.h; the record is a private stand-in.

struct Record
{
    void FUN_141261860();   // destroys the record

    uint8_t unknown000[0x30];
};

struct RecordArray
{
    void FUN_141262b40(uint32_t index, uint32_t count);

    Record* data() { return static_cast<Record*>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void RecordArray::FUN_141262b40(uint32_t index, uint32_t count)
{
    uint32_t size = base.size;
    if (count == size)
    {
        Record* records = data();
        if (records)
        {
            for (uint32_t i = 0; i < size; ++i)
                records[i].FUN_141261860();
            base.size = 0;
        }
    }
    else
    {
        Record* records = data() + index;
        for (uint32_t i = 0; i < count; ++i)
            records[i].FUN_141261860();
        base.MoveItems(allocator.data, index, index + count, base.size - index - count, sizeof(Record));
        base.size -= count;
    }
}
}   // namespace f4m_141262b40

// @f4 0x141262c00
namespace f4m_141262c00 {
struct ArrayRecord {
    uint64_t state[6];
};
void FUN_141261930(ArrayRecord*);
void FUN_141b10d10(uint32_t* count, ArrayRecord* entries, uint32_t destination,
                   uint32_t source, uint32_t moveCount, uint32_t stride);

struct RecordArray {
    ArrayRecord* records;
    uint32_t capacity;
    uint32_t allocation;
    uint32_t count;

    static void Destroy(ArrayRecord* first, uint32_t length)
    {
        if (length) {
            size_t remaining = length;
            do {
                FUN_141261930(first++);
            } while (--remaining);
        }
    }

    void Clear()
    {
        if (records) {
            Destroy(records, count);
            count = 0;
        }
    }

    void FUN_141262c00(uint32_t index, uint32_t length);
};

void RecordArray::FUN_141262c00(uint32_t index, uint32_t length)
{
    if (length == count) {
        Clear();
    } else {
        Destroy(records + index, length);
        FUN_141b10d10(&count, records, index, index + length, count - index - length,
                      sizeof(ArrayRecord));
        count -= length;
    }
}
}   // namespace f4m_141262c00

// @f4 0x141262cd0
namespace f4m_141262cd0 {
struct Entry
{
    uint8_t unknown000[0x30];
};

struct Container
{
    Entry* entries;
};

void FUN_141b11260(Entry* first, Entry* second, uint8_t* result, uint32_t size);

void FUN_141262cd0(Container* object, uint32_t firstIndex, uint32_t secondIndex)
{
    uint8_t result[0x30];
    Entry* entries = object->entries;
    Entry* secondEntry = &entries[secondIndex];
    FUN_141b11260(&entries[firstIndex], secondEntry, result, 0x30);
}
}   // namespace f4m_141262cd0

// @f4 0x141262d10
namespace f4m_141262d10 {
struct Entry
{
    uint8_t unknown000[0x30];
};

struct Container
{
    Entry* entries;
};

void FUN_141b11260(Entry* first, Entry* second, uint8_t* result, uint32_t size);

void FUN_141262d10(Container* object, uint32_t firstIndex, uint32_t secondIndex)
{
    uint8_t result[0x30];
    Entry* entries = object->entries;
    Entry* secondEntry = &entries[secondIndex];
    FUN_141b11260(&entries[firstIndex], secondEntry, result, 0x30);
}
}   // namespace f4m_141262d10

// @f4 0x141262d50
namespace f4m_141262d50 {
void FUN_141b11260(void* first, void* second, void* temporary, uint32_t itemSize);  // swaps two items through the temporary

// src: reasoned name (one instance of a BSTArray template). Swaps two 0x30-byte items, using a temporary on the
// stack.
void FUN_141262d50(void* first, void* second)
{
    char temporary[0x30];
    FUN_141b11260(first, second, temporary, 0x30);
}
}   // namespace f4m_141262d50

// @f4 0x141262d70
namespace f4m_141262d70 {
void FUN_141b11260(void* first, void* second, void* temporary, uint32_t itemSize);  // swaps two items through the temporary

// src: reasoned name (one instance of a BSTArray template). Swaps two 0x30-byte items, using a temporary on the
// stack.
void FUN_141262d70(void* first, void* second)
{
    char temporary[0x30];
    FUN_141b11260(first, second, temporary, 0x30);
}
}   // namespace f4m_141262d70

// @f4 0x141262e90
namespace f4m_141262e90 {
void FUN_141262ec0(void* target, const char* format, va_list args);

// src: reasoned name (the variadic front end of FUN_141262ec0: it packs its arguments into a va_list and forwards them).
void FUN_141262e90(void* target, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    FUN_141262ec0(target, format, args);
    va_end(args);
}
}   // namespace f4m_141262e90

// @f4 0x141262ec0
namespace f4m_141262ec0 {
extern "C" __declspec(dllimport) int vsprintf(char* buffer, const char* format, va_list arguments);

struct Log;

extern __declspec(thread) int32_t DAT_146a8c9c0;
void FUN_141262f50(Log* log, const char* text);

struct AllocationScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }

    void Leave()
    {
        DAT_146a8c9c0 = previous;
    }
};

void FUN_141262ec0(Log* log, const char* format, va_list arguments)
{
    AllocationScope scope;
    scope.Enter(0x42);
    char message[4096];
    int count = vsprintf(message, format, arguments);
    if (count > 0)
    {
        message[count] = '\n';
        message[count + 1] = '\0';
        FUN_141262f50(log, message);
    }
    scope.Leave();
}
}   // namespace f4m_141262ec0
