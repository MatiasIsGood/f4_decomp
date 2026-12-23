// src/f4staging/f4blk_1426d0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <xutility>
#include <stdexcept>
#include <new>
#include <vector>

// @f4 0x1426d22d0
namespace f4m_1426d22d0 {
namespace std {
    __declspec(dllimport, noreturn) void _Xlength_error(const char* message);
}

struct VectorItem {
    char storage[0x4f8];
};

struct VectorHost {
    char* first;         // 0x00
    char* last;          // 0x08
    char* storageEnd;    // 0x10
    size_t count;        // 0x18
    VectorItem items[1]; // 0x20
};

void FUN_1426d2720(VectorHost* self, size_t requested);
void FUN_1426d33e0(VectorHost* self, void* item);
void FUN_1426234b0(VectorHost* self);

void FUN_1426d22d0(VectorHost* self, size_t requested)
{
    size_t capacity = (size_t)((self->storageEnd - self->first) / (ptrdiff_t)sizeof(VectorItem));
    if (capacity < requested) {
        if (requested > (size_t)-1 / sizeof(VectorItem)) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_1426d2720(self, requested);
    }
    for (size_t i = 0; i < self->count; ++i) {
        FUN_1426d33e0(self, &self->items[i]);
    }
    FUN_1426234b0(self);
}
}   // namespace f4m_1426d22d0

// @f4 0x1426d2380
namespace f4m_1426d2380 {
extern void (*DAT_1465a34c0)(void* block);

// A heap buffer released through the allocator's free function.
struct Buffer {
    void* data;
    uint64_t size;
    uint64_t capacity;

    void Release()
    {
        if (data) {
            DAT_1465a34c0(data);
            data = 0;
            size = 0;
            capacity = 0;
        }
    }
};

// 408-byte record: two buffers and other data.
struct Record {
    Buffer first;
    uint8_t pad18[0x30];
    Buffer second;
    uint8_t pad60[0x198 - 0x60];
};

struct RecordVector {
    Record* first;
    Record* last;
    Record* end;
};

struct RecordSet;

void FUN_1426d27f0(RecordSet* set, uint64_t count);
void FUN_1426d34b0(RecordSet* set, Record* record);

struct RecordSet {
    RecordVector records;
    uint64_t count;
    Record pending[1];

    void Reserve(uint64_t wanted)
    {
        if ((uint64_t)(records.end - records.first) < wanted) {
            if (0xa0a0a0a0a0a0a0ULL < wanted)
                std::_Xlength_error("vector<T> too long");
            FUN_1426d27f0(this, wanted);
        }
    }
};

// Reserves room for the given number of records, moves every pending record into the vector and then releases the
// pending records' buffers.
void FUN_1426d2380(RecordSet* set, uint64_t wanted)
{
    set->Reserve(wanted);
    for (uint64_t i = 0; i < set->count; ++i)
        FUN_1426d34b0(set, &set->pending[i]);
    for (uint64_t i = 0; i < set->count; ++i) {
        Record* record = &set->pending[i];
        record->second.Release();
        record->first.Release();
    }
}
}   // namespace f4m_1426d2380

// @f4 0x1426d2490
namespace f4m_1426d2490 {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);
}

struct Elem_1426d2490 {
    uint8_t raw[0x298];
};

struct DynArray_1426d2490;
extern void FUN_1426d28c0(DynArray_1426d2490* self, size_t count);
extern void FUN_1426d3590(DynArray_1426d2490* self, const Elem_1426d2490& val);
extern void FUN_14268c940(DynArray_1426d2490* self);

struct DynArray_1426d2490 {
    Elem_1426d2490* m_first;
    Elem_1426d2490* m_last;
    Elem_1426d2490* m_end;
    size_t m_inlineSize;
    Elem_1426d2490 m_inlineBuf[1];

    // src: reasoned name (migrate inline element buffer to dynamic vector storage)
    void MigrateToDynamic(size_t newCap);
};

void DynArray_1426d2490::MigrateToDynamic(size_t newCap) {
    if (static_cast<size_t>(m_end - m_first) < newCap) {
        if (newCap > static_cast<size_t>(0x62b2e43dafcea6ULL)) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_1426d28c0(this, newCap);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        FUN_1426d3590(this, m_inlineBuf[i]);
    }
    FUN_14268c940(this);
}
}   // namespace f4m_1426d2490

// @f4 0x1426d2570
namespace f4m_1426d2570 {
size_t FUN_1426d2570(const uint8_t* const* vec, size_t count)
{
    size_t cap = static_cast<size_t>((vec[2] - vec[0]) / 1272);
    const size_t maxSize = 0x3385a29dc94203ULL;
    if (maxSize - cap / 2 < cap) {
        cap = 0;
    } else {
        cap += cap / 2;
    }
    if (cap < count) {
        cap = count;
    }
    return cap;
}
}   // namespace f4m_1426d2570

// @f4 0x1426d25d0
namespace f4m_1426d25d0 {
struct Element_1426d25d0 {
    char data[0x198];
};
struct Vector_1426d25d0 {
    Element_1426d25d0* first;
    Element_1426d25d0* last;
    Element_1426d25d0* end;
};

// The capacity to grow to for count 0x198-byte elements (half again, at least count).
size_t FUN_1426d25d0(const Vector_1426d25d0* vector, size_t count)
{
    size_t capacity = vector->end - vector->first;
    capacity = 0xA0A0A0A0A0A0A0 - capacity / 2 < capacity ? 0 : capacity + capacity / 2;
    if (capacity < count) {
        capacity = count;
    }
    return capacity;
}
}   // namespace f4m_1426d25d0

// @f4 0x1426d2630
namespace f4m_1426d2630 {
struct Element_1426d2630
{
    char data[0x298];
};

struct Vector_1426d2630
{
    Element_1426d2630* first;   // 0x00
    Element_1426d2630* last;    // 0x08
    Element_1426d2630* end;     // 0x10
};

// Growth policy of a 0x298-byte element vector: capacity grows by half, capped by the maximum size,
// and is at least the requested count.
size_t FUN_1426d2630(const Vector_1426d2630* vector, size_t count)
{
    size_t capacity = vector->end - vector->first;
    capacity = ((size_t)-1 / sizeof(Element_1426d2630)) - capacity / 2 < capacity ? 0 : capacity + capacity / 2;
    if (capacity < count)
        capacity = count;
    return capacity;
}
}   // namespace f4m_1426d2630

// @f4 0x1426d2690
namespace f4m_1426d2690 {
struct Range_1426d2690 {
    uintptr_t begin;
    uintptr_t end;
};

bool FUN_1426d2690(Range_1426d2690* range, uintptr_t address) {
    if (address < range->end && range->begin <= address)
        return true;
    return false;
}
}   // namespace f4m_1426d2690

// @f4 0x1426d26b0
namespace f4m_1426d26b0 {
struct Obj {
    unsigned __int64 m_start;
    unsigned __int64 m_end;
};
bool FUN_1426d26b0(Obj* self, unsigned __int64 v) { bool a = v < self->m_end; bool b = self->m_start <= v; return a && b; }
}   // namespace f4m_1426d26b0

// @f4 0x1426d26d0
namespace f4m_1426d26d0 {
struct Obj {
    unsigned __int64 m_start;
    unsigned __int64 m_end;
};
bool FUN_1426d26d0(Obj* self, unsigned __int64 v) { bool a = v < self->m_end; bool b = self->m_start <= v; return a && b; }
}   // namespace f4m_1426d26d0

// @f4 0x1426d26f0
namespace f4m_1426d26f0 {
// Does nothing (an empty override or callback).
void FUN_1426d26f0()
{
}
}   // namespace f4m_1426d26f0

// @f4 0x1426d2700
namespace f4m_1426d2700 {
// Does nothing (an empty override or callback).
void FUN_1426d2700()
{
}
}   // namespace f4m_1426d2700

// @f4 0x1426d2710
namespace f4m_1426d2710 {
// Does nothing (an empty override or callback).
void FUN_1426d2710()
{
}
}   // namespace f4m_1426d2710

// @f4 0x1426d2720
namespace f4m_1426d2720 {
// std::vector<bnet element (0x4f8 bytes), bnet allocator>::_Reallocate
struct Elem_1426d14a0
{
    char data[0x4f8];
};
typedef Elem_1426d14a0 StatusEntry; // element name from the symbol map

extern void* (*DAT_1465a34b8)(unsigned __int64 auiSize); // bnet allocate
extern void (*DAT_1465a34c0)(void* apMem);              // bnet free

struct Alloc_1426d2720
{
    StatusEntry* allocate(unsigned __int64 _Count) { return (StatusEntry*)DAT_1465a34b8(_Count * sizeof(StatusEntry)); }
    void deallocate(StatusEntry* _Ptr, unsigned __int64) { DAT_1465a34c0(_Ptr); }
};
struct NonscalarTag_1426d2720 {};
inline NonscalarTag_1426d2720 _Ptr_cat_1426d2720(StatusEntry*, StatusEntry*)
{
    NonscalarTag_1426d2720 _Cat;
    return _Cat;
}

class StatusEntryVector;
StatusEntry* FUN_1426d14a0(StatusEntry* _First, StatusEntry* _Last, StatusEntry* _Dest, Alloc_1426d2720& _Al, StatusEntry* _Pval, NonscalarTag_1426d2720 _Tag); // _Uninitialized_move
inline StatusEntry* _Uninitialized_move_1426d2720(StatusEntry* _First, StatusEntry* _Last, StatusEntry* _Dest, Alloc_1426d2720& _Al)
{
    return FUN_1426d14a0(_First, _Last, _Dest, _Al, (StatusEntry*)0, _Ptr_cat_1426d2720(_First, _Dest));
}
void FUN_142623d60(StatusEntryVector* apThis, StatusEntry* _First, StatusEntry* _Last) throw(); // _Destroy

class StatusEntryVector
{
public:
    Alloc_1426d2720 _Getal() const { return Alloc_1426d2720(); }
    unsigned __int64 size() const { return _Mylast - _Myfirst; }
    StatusEntry* _Umove(StatusEntry* _First, StatusEntry* _Last, StatusEntry* _Ptr)
    {
        return _Uninitialized_move_1426d2720(_First, _Last, _Ptr, _Getal());
    }
    void FUN_1426d2720(unsigned __int64 _Count); // _Reallocate

    StatusEntry* _Myfirst;
    StatusEntry* _Mylast;
    StatusEntry* _Myend;
};

void StatusEntryVector::FUN_1426d2720(unsigned __int64 _Count)
{
    Alloc_1426d2720 _Al = _Getal();
    StatusEntry* _Ptr = _Al.allocate(_Count);
    try
    {
        _Umove(_Myfirst, _Mylast, _Ptr);
    }
    catch (...)
    {
        _Al.deallocate(_Ptr, _Count);
        throw;
    }
    unsigned __int64 _Size = size();
    if (_Myfirst != 0)
    {
        FUN_142623d60(this, _Myfirst, _Mylast);
        _Al.deallocate(_Myfirst, _Myend - _Myfirst);
    }
    _Myend = _Ptr + _Count;
    _Mylast = _Ptr + _Size;
    _Myfirst = _Ptr;
}
}   // namespace f4m_1426d2720

// @f4 0x1426d27f0
namespace f4m_1426d27f0 {
// std::vector<bnet element (0x198 bytes), bnet allocator>::_Reallocate
struct Elem_1426d1510
{
    char data[0x198];
};
typedef Elem_1426d1510 StatusEntry; // element name from the symbol map

extern void* (*DAT_1465a34b8)(unsigned __int64 auiSize); // bnet allocate
extern void (*DAT_1465a34c0)(void* apMem);              // bnet free

struct Alloc_1426d27f0
{
    StatusEntry* allocate(unsigned __int64 _Count) { return (StatusEntry*)DAT_1465a34b8(_Count * sizeof(StatusEntry)); }
    void deallocate(StatusEntry* _Ptr, unsigned __int64) { DAT_1465a34c0(_Ptr); }
};
struct NonscalarTag_1426d27f0 {};
inline NonscalarTag_1426d27f0 _Ptr_cat_1426d27f0(StatusEntry*, StatusEntry*)
{
    NonscalarTag_1426d27f0 _Cat;
    return _Cat;
}

class StatusEntryVector;
StatusEntry* FUN_1426d1510(StatusEntry* _First, StatusEntry* _Last, StatusEntry* _Dest, Alloc_1426d27f0& _Al, StatusEntry* _Pval, NonscalarTag_1426d27f0 _Tag); // _Uninitialized_move
inline StatusEntry* _Uninitialized_move_1426d27f0(StatusEntry* _First, StatusEntry* _Last, StatusEntry* _Dest, Alloc_1426d27f0& _Al)
{
    return FUN_1426d1510(_First, _Last, _Dest, _Al, (StatusEntry*)0, _Ptr_cat_1426d27f0(_First, _Dest));
}
void FUN_14268cd80(StatusEntryVector* apThis, StatusEntry* _First, StatusEntry* _Last) throw(); // _Destroy

class StatusEntryVector
{
public:
    Alloc_1426d27f0 _Getal() const { return Alloc_1426d27f0(); }
    unsigned __int64 size() const { return _Mylast - _Myfirst; }
    StatusEntry* _Umove(StatusEntry* _First, StatusEntry* _Last, StatusEntry* _Ptr)
    {
        return _Uninitialized_move_1426d27f0(_First, _Last, _Ptr, _Getal());
    }
    void FUN_1426d27f0(unsigned __int64 _Count); // _Reallocate

    StatusEntry* _Myfirst;
    StatusEntry* _Mylast;
    StatusEntry* _Myend;
};

void StatusEntryVector::FUN_1426d27f0(unsigned __int64 _Count)
{
    Alloc_1426d27f0 _Al = _Getal();
    StatusEntry* _Ptr = _Al.allocate(_Count);
    try
    {
        _Umove(_Myfirst, _Mylast, _Ptr);
    }
    catch (...)
    {
        _Al.deallocate(_Ptr, _Count);
        throw;
    }
    unsigned __int64 _Size = size();
    if (_Myfirst != 0)
    {
        FUN_14268cd80(this, _Myfirst, _Mylast);
        _Al.deallocate(_Myfirst, _Myend - _Myfirst);
    }
    _Myend = _Ptr + _Count;
    _Mylast = _Ptr + _Size;
    _Myfirst = _Ptr;
}
}   // namespace f4m_1426d27f0

// @f4 0x1426d28c0
namespace f4m_1426d28c0 {
extern void* (*DAT_1465a34b8)(size_t size);
extern void (*DAT_1465a34c0)(void* p);

struct Elem_1426d28c0
{
    char bytes[0x298];
};

struct Alloc_1426d28c0
{
};

struct Vec_1426d28c0
{
    void Reallocate(size_t count);

    Elem_1426d28c0* first;      // 0x00
    Elem_1426d28c0* last;       // 0x08
    Elem_1426d28c0* end;        // 0x10
};

Elem_1426d28c0* FUN_1426d1580(Elem_1426d28c0* first, Elem_1426d28c0* last, Elem_1426d28c0* dest, Alloc_1426d28c0& al, void* zero, Alloc_1426d28c0 alCopy);
void FUN_14268ce10(Vec_1426d28c0* self, Elem_1426d28c0* first, Elem_1426d28c0* last);

void Vec_1426d28c0::Reallocate(size_t count)
{
    Alloc_1426d28c0 al;
    Elem_1426d28c0* mem = (Elem_1426d28c0*)DAT_1465a34b8(count * sizeof(Elem_1426d28c0));
    try
    {
        FUN_1426d1580(first, last, mem, al, 0, al);
    }
    catch (...)
    {
        DAT_1465a34c0(mem);
        throw;
    }
    size_t size = last - first;
    if (first)
    {
        FUN_14268ce10(this, first, last);
        DAT_1465a34c0(first);
    }
    end = mem + count;
    last = mem + size;
    first = mem;
}
}   // namespace f4m_1426d28c0

// @f4 0x1426d2990
namespace f4m_1426d2990 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element_1426d3750 {
    char data[0x4f8];
};
struct Vector_1426d3750 {
    Element_1426d3750* first;
    Element_1426d3750* last;
    Element_1426d3750* end;
};
size_t FUN_1426d2570(Vector_1426d3750* vector, size_t count);
void FUN_1426d2720(Vector_1426d3750* vector, size_t capacity);

// Makes room for count more 0x4f8-byte elements (growth from FUN_1426d2570, reallocation by FUN_1426d2720).
void FUN_1426d2990(Vector_1426d3750* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->last) < count) {
        size_t size = vector->last - vector->first;
        if (0x3385A29DC94203 - size < count) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_1426d2720(vector, FUN_1426d2570(vector, size + count));
    }
}
}   // namespace f4m_1426d2990

// @f4 0x1426d2a30
namespace f4m_1426d2a30 {
struct EntryVectorStorage
{
    char* begin;
    char* end;
    char* storageEnd;
};

size_t FUN_1426d25d0(const EntryVectorStorage* storage, size_t requestedCapacity);
void FUN_1426d27f0(EntryVectorStorage* storage, size_t newCapacity);

void FUN_1426d2a30(EntryVectorStorage* storage, size_t additionalEntries)
{
    const ptrdiff_t entrySize = 408;
    const size_t maxCapacity = static_cast<size_t>(-1) / entrySize;
    const size_t available = (storage->storageEnd - storage->end) / entrySize;
    if (available < additionalEntries)
    {
        const size_t size = (storage->end - storage->begin) / entrySize;
        if (maxCapacity - size < additionalEntries)
            std::_Xlength_error("vector<T> too long");
        const size_t capacity = FUN_1426d25d0(storage, size + additionalEntries);
        FUN_1426d27f0(storage, capacity);
    }
}
}   // namespace f4m_1426d2a30

// @f4 0x1426d2ad0
namespace f4m_1426d2ad0 {
namespace std {
    __declspec(dllimport, noreturn) void __cdecl _Xlength_error(const char* message);
}

// A three-pointer view of the vector's storage.
struct ElementVector {
    char* first;    // +0x00
    char* last;     // +0x08
    char* storageEnd;  // +0x10
};

void* FUN_1426d2630(ElementVector* self, size_t capacity);
void FUN_1426d28c0(ElementVector* self, void* fresh);

// src: reasoned name - MSVC std::vector<T>::_Reallocate shape (0x298-byte elements,
// the "vector<T> too long" length check and a two-step grow helper pair).
void FUN_1426d2ad0(ElementVector* self, size_t count)
{
    ptrdiff_t availableBytes = self->storageEnd - self->last;
    size_t available = (size_t)(availableBytes / (ptrdiff_t)664);
    if (available >= count)
        return;

    ptrdiff_t usedBytes = self->last - self->first;
    size_t used = (size_t)(usedBytes / (ptrdiff_t)664);
    if (0x62b2e43dafcea6ULL - used < count)
        std::_Xlength_error("vector<T> too long");

    void* fresh = FUN_1426d2630(self, used + count);
    FUN_1426d28c0(self, fresh);
}
}   // namespace f4m_1426d2ad0

// @f4 0x1426d2c00
namespace f4m_1426d2c00 {
void FUN_142690f50(void* apThis);

void* FUN_1426d2c00(void* apThis)
{
	FUN_142690f50(apThis);
	return apThis;
}
}   // namespace f4m_1426d2c00

// @f4 0x1426d2c20
namespace f4m_1426d2c20 {
// src: REASONED returns the last slot address using external storage or the buffer embedded in the object.
uintptr_t LastSlotAddressStride4F8(const uintptr_t* fields) {
    const uintptr_t offset = fields[3] * 0x4f8;
    const uintptr_t base = fields[0];
    if (base != fields[1]) {
        return offset - 0x4f8 + base;
    }
    return offset - 0x4d8 + reinterpret_cast<uintptr_t>(fields);
}
}   // namespace f4m_1426d2c20

// @f4 0x1426d2c50
namespace f4m_1426d2c50 {
// src: REASONED returns the last slot address using external storage or the buffer embedded in the object.
uintptr_t LastSlotAddressStride298(const uintptr_t* fields) {
    const uintptr_t offset = fields[3] * 0x298;
    const uintptr_t base = fields[0];
    if (base != fields[1]) {
        return offset - 0x298 + base;
    }
    return offset - 0x278 + reinterpret_cast<uintptr_t>(fields);
}
}   // namespace f4m_1426d2c50

// @f4 0x1426d2c80
namespace f4m_1426d2c80 {
struct Object_1426d2c80 {
    char pad00[8];
    char* member;  // 08
};

// Returns the object that holds the member at +8 (the member sits 0x4f8 bytes into it).
void* FUN_1426d2c80(Object_1426d2c80* object)
{
    return object->member - 0x4F8;
}
}   // namespace f4m_1426d2c80

// @f4 0x1426d2c90
namespace f4m_1426d2c90 {
struct Object_1426d2c90 {
    char pad00[8];
    char* member;  // 08
};

// Returns the object that holds the member at +8 (the member sits 0x298 bytes into it).
void* FUN_1426d2c90(Object_1426d2c90* object)
{
    return object->member - 0x298;
}
}   // namespace f4m_1426d2c90

// @f4 0x1426d2ca0
namespace f4m_1426d2ca0 {
struct Object_1426d2ca0 {
    char pad00[8];
    char* member;  // 08
};

// Returns the object that holds the member at +8 (the member sits 0x710 bytes into it).
void* FUN_1426d2ca0(Object_1426d2ca0* object)
{
    return object->member - 0x710;
}
}   // namespace f4m_1426d2ca0

// @f4 0x1426d2cb0
namespace f4m_1426d2cb0 {
struct Range
{
    uint8_t* begin;
    uint8_t* end;
    uint8_t* current;
};

uint64_t FUN_1426d2cb0(Range* object)
{
    uint8_t* begin = object->begin;
    if (begin != object->end)
        return (object->current - begin) / 1272;
    return 1;
}
}   // namespace f4m_1426d2cb0

// @f4 0x1426d2cf0
namespace f4m_1426d2cf0 {
struct Entry_1426d2cf0 {
    char data[0x198];
};
struct Object_1426d2cf0 {
    Entry_1426d2cf0* begin;     // 00
    Entry_1426d2cf0* end;       // 08
    Entry_1426d2cf0* capacity;  // 10
};

// The capacity in entries, or 5 when the array is empty.
size_t FUN_1426d2cf0(Object_1426d2cf0* object)
{
    Entry_1426d2cf0* begin = object->begin;
    if (begin != object->end) {
        return object->capacity - begin;
    }
    return 5;
}
}   // namespace f4m_1426d2cf0

// @f4 0x1426d2d30
namespace f4m_1426d2d30 {
struct Entry_1426d2d30 {
    char data[0x298];
};
struct Object_1426d2d30 {
    Entry_1426d2d30* begin;     // 00
    Entry_1426d2d30* end;       // 08
    Entry_1426d2d30* capacity;  // 10
};

// The capacity in entries, or 1 when the array is empty.
size_t FUN_1426d2d30(Object_1426d2d30* object)
{
    Entry_1426d2d30* begin = object->begin;
    if (begin != object->end) {
        return object->capacity - begin;
    }
    return 1;
}
}   // namespace f4m_1426d2d30

// @f4 0x1426d2d70
namespace f4m_1426d2d70 {
// addr: 0x1426d1710
// src: reasoned

struct S_FUN_14268ec60_1426d1710
{
    S_FUN_14268ec60_1426d1710(const S_FUN_14268ec60_1426d1710& other);
};

void FUN_1426d2d70(void* unused, S_FUN_14268ec60_1426d1710* ptr, const S_FUN_14268ec60_1426d1710& val)
{
    ::new (ptr) S_FUN_14268ec60_1426d1710(val);
}
}   // namespace f4m_1426d2d70

// @f4 0x1426d2da0
namespace f4m_1426d2da0 {
// src: placeholder name FUN_1426d2da0 (no PDB entry for this address)
// allocator_traits<...>::construct for a 64-character fixed string: move-construct in place.
void FUN_14268ed30(void *dst, void *src);

struct FixedString64 {
	FixedString64(FixedString64 &other) { FUN_14268ed30(this, &other); }
};

void FUN_1426d2da0(void *allocator, FixedString64 *ptr, FixedString64 *value)
{
	::new (static_cast<void *>(ptr)) FixedString64(*value);
}
}   // namespace f4m_1426d2da0

// @f4 0x1426d2dd0
namespace f4m_1426d2dd0 {
// src: placeholder name FUN_1426d2dd0 (no PDB entry for this address)
// allocator_traits<...>::construct for a 64-character fixed string: move-construct in place.
void FUN_14268f020(void *dst, void *src);

struct FixedString64 {
	FixedString64(FixedString64 &other) { FUN_14268f020(this, &other); }
};

void FUN_1426d2dd0(void *allocator, FixedString64 *ptr, FixedString64 *value)
{
	::new (static_cast<void *>(ptr)) FixedString64(*value);
}
}   // namespace f4m_1426d2dd0

// @f4 0x1426d2f30
namespace f4m_1426d2f30 {
struct Object_1426d2f30
{
    uint8_t* begin;         
    uint8_t* end;           
    uint64_t unk10;         
    uint64_t count;         
};

void FUN_1426d3170(Object_1426d2f30* buffer);
void FUN_1426d22d0(Object_1426d2f30* buffer, uint64_t value);
uint8_t* FUN_1426d0f20(uint8_t* slot);

uint8_t* FUN_1426d2f30(Object_1426d2f30* buffer)
{
    if (buffer->begin != buffer->end)
    {
        FUN_1426d3170(buffer);
        buffer->count = (buffer->end - buffer->begin) / 0x4f8;
        return buffer->end - 0x4f8;
    }

    const uint64_t next = buffer->count + 1;
    if (next > 1)
    {
        FUN_1426d22d0(buffer, next);
        FUN_1426d3170(buffer);
        buffer->count = (buffer->end - buffer->begin) / 0x4f8;
        return buffer->end - 0x4f8;
    }

    uint8_t* slot = FUN_1426d0f20(reinterpret_cast<uint8_t*>(buffer) - 0x4d8 + next * 0x4f8);
    ++buffer->count;
    return slot;
}
}   // namespace f4m_1426d2f30

// @f4 0x1426d2fe0
namespace f4m_1426d2fe0 {
struct Cursor {
    Cursor() : data(), field_18(0), flag(0) {}

    std::vector<uint8_t> data;
    void* field_18;
    uint8_t flag;
};

struct Element {
    Element()
    {
        cursor.data.clear();
        limit = 0x7fffffff;
        active = 0;
    }

    void* field_00;
    Cursor cursor;
    uint8_t field_30[0x240];
    int32_t limit;
    uint8_t field_274[0x1c];
    uint8_t active;
    uint8_t field_291[7];
};

struct ElementList {
    Element* begin;
    Element* end;
    void* field_10;
    size_t count;
    Element inlineElements[1];
};

void FUN_1426d2490(ElementList* list, size_t capacity);
void FUN_1426d3200(ElementList* list);

// Appends a default-constructed element, using the inline storage while the list is empty and holds nothing yet.
Element* FUN_1426d2fe0(ElementList* list)
{
    if (list->begin != list->end) {
        FUN_1426d3200(list);
        list->count = list->end - list->begin;
        return list->end - 1;
    }
    size_t newCount = list->count + 1;
    if (newCount > 1) {
        FUN_1426d2490(list, newCount);
        FUN_1426d3200(list);
        list->count = list->end - list->begin;
        return list->end - 1;
    }
    Element* element = new (&list->inlineElements[newCount - 1]) Element;
    ++list->count;
    return element;
}
}   // namespace f4m_1426d2fe0
