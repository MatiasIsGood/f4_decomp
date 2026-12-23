// src/f4staging/f4blk_1426b0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdexcept>

// @f4 0x1426b10b0
namespace f4m_1426b10b0 {
struct Element_1426b10b0 {
    char data[0x4a0];
};
void FUN_1426aa550(Element_1426b10b0* element);

// Destroys the element (when there is one).
inline void Destroy_1426b10b0(Element_1426b10b0* element)
{
    if (element) {
        FUN_1426aa550(element);
    }
}

// Destroys the elements of [first, last).
void FUN_1426b10b0(void* allocator, Element_1426b10b0* first, Element_1426b10b0* last)
{
    for (; first != last; ++first) {
        Destroy_1426b10b0(first);
    }
}
}   // namespace f4m_1426b10b0

// @f4 0x1426b1100
namespace f4m_1426b1100 {
size_t FUN_1426b1100(const uint8_t* const* vec, size_t count)
{
    size_t cap = static_cast<size_t>((vec[2] - vec[0]) / 1264);
    const size_t maxSize = 0x33d91d2a2067b2ULL;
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
}   // namespace f4m_1426b1100

// @f4 0x1426b1160
namespace f4m_1426b1160 {
size_t FUN_1426b1160(const uint8_t* const* vec, size_t count)
{
    size_t cap = static_cast<size_t>((vec[2] - vec[0]) / 376);
    const size_t maxSize = 0xae4c415c9882b9ULL;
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
}   // namespace f4m_1426b1160

// @f4 0x1426b11c0
namespace f4m_1426b11c0 {
size_t FUN_1426b11c0(const uint8_t* const* vec, size_t count)
{
    size_t cap = static_cast<size_t>((vec[2] - vec[0]) / 448);
    const size_t maxSize = 0x92492492492492ULL;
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
}   // namespace f4m_1426b11c0

// @f4 0x1426b1220
namespace f4m_1426b1220 {
size_t FUN_1426b1220(const uint8_t* const* vec, size_t count)
{
    size_t cap = static_cast<size_t>((vec[2] - vec[0]) / 1808);
    const size_t maxSize = 0x243f6f0243f6f0ULL;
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
}   // namespace f4m_1426b1220

// @f4 0x1426b1280
namespace f4m_1426b1280 {
size_t FUN_1426b1280(const uint8_t* const* vec, size_t count)
{
    size_t cap = static_cast<size_t>((vec[2] - vec[0]) / 72);
    const size_t maxSize = 0x38e38e38e38e38eULL;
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
}   // namespace f4m_1426b1280

// @f4 0x1426b12e0
namespace f4m_1426b12e0 {
size_t FUN_1426b12e0(const uint8_t* const* vec, size_t count)
{
    size_t cap = static_cast<size_t>((vec[2] - vec[0]) / 1184);
    const size_t maxSize = 0x3759f22983759fULL;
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
}   // namespace f4m_1426b12e0

// @f4 0x1426b1340
namespace f4m_1426b1340 {
struct LargeRecord
{
    unsigned char storage[49120];
};

struct LargeRecordVector
{
    LargeRecord* first;
    LargeRecord* last;
    LargeRecord* limit;

    size_t FUN_1426b1340(size_t required) const;
};

size_t LargeRecordVector::FUN_1426b1340(size_t required) const
{
    size_t capacity = limit - first;
    const size_t maxCapacity = size_t(-1) / sizeof(LargeRecord);
    capacity = maxCapacity - capacity / 2 < capacity ? 0 : capacity + capacity / 2;
    if (capacity < required)
        capacity = required;
    return capacity;
}
}   // namespace f4m_1426b1340

// @f4 0x1426b13a0
namespace f4m_1426b13a0 {
struct Element_1426b13a0 {
    char data[0x200];
};
struct Vector_1426b13a0 {
    Element_1426b13a0* first;
    Element_1426b13a0* last;
    Element_1426b13a0* end;
};

// The capacity to grow to for count 512-byte elements (half again, at least count).
size_t FUN_1426b13a0(const Vector_1426b13a0* vector, size_t count)
{
    size_t capacity = vector->end - vector->first;
    capacity = 0x7FFFFFFFFFFFFF - capacity / 2 < capacity ? 0 : capacity + capacity / 2;
    if (capacity < count) {
        capacity = count;
    }
    return capacity;
}
}   // namespace f4m_1426b13a0

// @f4 0x1426b13e0
namespace f4m_1426b13e0 {
struct Element_1426b48f0 {
    char data[0x330];
};
struct Vector_1426b48f0 {
    Element_1426b48f0* first;
    Element_1426b48f0* last;
    Element_1426b48f0* end;
};

// The capacity to grow to for count 0x330-byte elements (half again, at least count).
size_t FUN_1426b13e0(Vector_1426b48f0* vector, size_t count)
{
    size_t capacity = vector->end - vector->first;
    capacity = 0x50505050505050 - capacity / 2 < capacity ? 0 : capacity + capacity / 2;
    if (capacity < count) {
        capacity = count;
    }
    return capacity;
}
}   // namespace f4m_1426b13e0

// @f4 0x1426b1440
namespace f4m_1426b1440 {
struct Obj {
    unsigned __int64 m_start;
    unsigned __int64 m_end;
};
bool FUN_1426b1440(Obj* self, unsigned __int64 v) { bool a = v < self->m_end; bool b = self->m_start <= v; return a && b; }
}   // namespace f4m_1426b1440

// @f4 0x1426b1460
namespace f4m_1426b1460 {
struct Obj {
    unsigned __int64 m_start;
    unsigned __int64 m_end;
};
bool FUN_1426b1460(Obj* self, unsigned __int64 v) { bool a = v < self->m_end; bool b = self->m_start <= v; return a && b; }
}   // namespace f4m_1426b1460

// @f4 0x1426b1480
namespace f4m_1426b1480 {
struct Obj {
    unsigned __int64 m_start;
    unsigned __int64 m_end;
};
bool FUN_1426b1480(Obj* self, unsigned __int64 v) { bool a = v < self->m_end; bool b = self->m_start <= v; return a && b; }
}   // namespace f4m_1426b1480

// @f4 0x1426b14a0
namespace f4m_1426b14a0 {
struct Obj {
    unsigned __int64 m_start;
    unsigned __int64 m_end;
};
bool FUN_1426b14a0(Obj* self, unsigned __int64 v) { bool a = v < self->m_end; bool b = self->m_start <= v; return a && b; }
}   // namespace f4m_1426b14a0

// @f4 0x1426b14c0
namespace f4m_1426b14c0 {
struct Obj {
    unsigned __int64 m_start;
    unsigned __int64 m_end;
};
bool FUN_1426b14c0(Obj* self, unsigned __int64 v) { bool a = v < self->m_end; bool b = self->m_start <= v; return a && b; }
}   // namespace f4m_1426b14c0

// @f4 0x1426b14e0
namespace f4m_1426b14e0 {
struct Obj {
    unsigned __int64 m_start;
    unsigned __int64 m_end;
};
bool FUN_1426b14e0(Obj* self, unsigned __int64 v) { bool a = v < self->m_end; bool b = self->m_start <= v; return a && b; }
}   // namespace f4m_1426b14e0

// @f4 0x1426b1500
namespace f4m_1426b1500 {
// FUN_1426b1500: wraps the given pointer in a handle-sized result (returned through the caller's buffer).
// src: reasoned (name unknown)
struct Result_1426b1500 {
    Result_1426b1500(void* a_value) : value(a_value) {}

    void* value;  // 00
};

struct Object_1426b1500 {
    uint64_t unk00;  // 00

    Result_1426b1500 FUN_1426b1500(void* a_value);
};

Result_1426b1500 Object_1426b1500::FUN_1426b1500(void* a_value)
{
    return Result_1426b1500(a_value);
}
}   // namespace f4m_1426b1500

// @f4 0x1426b1510
namespace f4m_1426b1510 {
// FUN_1426b1510: wraps the given pointer in a handle-sized result (returned through the caller's buffer).
// src: reasoned (name unknown)
struct Result_1426b1510 {
    Result_1426b1510(void* a_value) : value(a_value) {}

    void* value;  // 00
};

struct Object_1426b1510 {
    uint64_t unk00;  // 00

    Result_1426b1510 FUN_1426b1510(void* a_value);
};

Result_1426b1510 Object_1426b1510::FUN_1426b1510(void* a_value)
{
    return Result_1426b1510(a_value);
}
}   // namespace f4m_1426b1510

// @f4 0x1426b1520
namespace f4m_1426b1520 {
// FUN_1426b1520: wraps the given pointer in a handle-sized result (returned through the caller's buffer).
// src: reasoned (name unknown)
struct Result_1426b1520 {
    Result_1426b1520(void* a_value) : value(a_value) {}

    void* value;  // 00
};

struct Object_1426b1520 {
    uint64_t unk00;  // 00

    Result_1426b1520 FUN_1426b1520(void* a_value);
};

Result_1426b1520 Object_1426b1520::FUN_1426b1520(void* a_value)
{
    return Result_1426b1520(a_value);
}
}   // namespace f4m_1426b1520

// @f4 0x1426b1530
namespace f4m_1426b1530 {
// FUN_1426b1530: wraps the given pointer in a handle-sized result (returned through the caller's buffer).
// src: reasoned (name unknown)
struct Result_1426b1530 {
    Result_1426b1530(void* a_value) : value(a_value) {}

    void* value;  // 00
};

struct Object_1426b1530 {
    uint64_t unk00;  // 00

    Result_1426b1530 FUN_1426b1530(void* a_value);
};

Result_1426b1530 Object_1426b1530::FUN_1426b1530(void* a_value)
{
    return Result_1426b1530(a_value);
}
}   // namespace f4m_1426b1530

// @f4 0x1426b1540
namespace f4m_1426b1540 {
// FUN_1426b1540: wraps the given pointer in a handle-sized result (returned through the caller's buffer).
// src: reasoned (name unknown)
struct Result_1426b1540 {
    Result_1426b1540(void* a_value) : value(a_value) {}

    void* value;  // 00
};

struct Object_1426b1540 {
    uint64_t unk00;  // 00

    Result_1426b1540 FUN_1426b1540(void* a_value);
};

Result_1426b1540 Object_1426b1540::FUN_1426b1540(void* a_value)
{
    return Result_1426b1540(a_value);
}
}   // namespace f4m_1426b1540

// @f4 0x1426b1550
namespace f4m_1426b1550 {
// FUN_1426b1550: wraps the given pointer in a handle-sized result (returned through the caller's buffer).
// src: reasoned (name unknown)
struct Result_1426b1550 {
    Result_1426b1550(void* a_value) : value(a_value) {}

    void* value;  // 00
};

struct Object_1426b1550 {
    uint64_t unk00;  // 00

    Result_1426b1550 FUN_1426b1550(void* a_value);
};

Result_1426b1550 Object_1426b1550::FUN_1426b1550(void* a_value)
{
    return Result_1426b1550(a_value);
}
}   // namespace f4m_1426b1550

// @f4 0x1426b1560
namespace f4m_1426b1560 {
// Does nothing (an empty override or callback).
void FUN_1426b1560()
{
}
}   // namespace f4m_1426b1560

// @f4 0x1426b1570
namespace f4m_1426b1570 {
// Does nothing (an empty override or callback).
void FUN_1426b1570()
{
}
}   // namespace f4m_1426b1570

// @f4 0x1426b1580
namespace f4m_1426b1580 {
// Does nothing (an empty override or callback).
void FUN_1426b1580()
{
}
}   // namespace f4m_1426b1580

// @f4 0x1426b1590
namespace f4m_1426b1590 {
// Does nothing (an empty override or callback).
void FUN_1426b1590()
{
}
}   // namespace f4m_1426b1590

// @f4 0x1426b15a0
namespace f4m_1426b15a0 {
// Does nothing (an empty override or callback).
void FUN_1426b15a0()
{
}
}   // namespace f4m_1426b15a0

// @f4 0x1426b15b0
namespace f4m_1426b15b0 {
// Does nothing (an empty override or callback).
void FUN_1426b15b0()
{
}
}   // namespace f4m_1426b15b0

// @f4 0x1426b15c0
namespace f4m_1426b15c0 {
// Does nothing (an empty override or callback).
void FUN_1426b15c0()
{
}
}   // namespace f4m_1426b15c0

// @f4 0x1426b15d0
namespace f4m_1426b15d0 {
// Does nothing (an empty override or callback).
void FUN_1426b15d0()
{
}
}   // namespace f4m_1426b15d0

// @f4 0x1426b15e0
namespace f4m_1426b15e0 {
// Does nothing (an empty override or callback).
void FUN_1426b15e0()
{
}
}   // namespace f4m_1426b15e0

// @f4 0x1426b15f0
namespace f4m_1426b15f0 {
// std::vector<bnet element (0x710 bytes), bnet allocator>::_Reallocate
struct Elem_1426b15f0
{
    char data[0x710];
};
typedef Elem_1426b15f0 StatusEntry;

extern void* (*DAT_1465a34b8)(unsigned __int64 auiSize); // bnet allocate
extern void (*DAT_1465a34c0)(void* apMem);              // bnet free

struct Alloc_1426b15f0
{
    StatusEntry* allocate(unsigned __int64 _Count) { return (StatusEntry*)DAT_1465a34b8(_Count * sizeof(StatusEntry)); }
    void deallocate(StatusEntry* _Ptr, unsigned __int64) { DAT_1465a34c0(_Ptr); }
};
struct NonscalarTag_1426b15f0 {};
inline NonscalarTag_1426b15f0 _Ptr_cat_1426b15f0(StatusEntry*, StatusEntry*)
{
    NonscalarTag_1426b15f0 _Cat;
    return _Cat;
}

class StatusEntryVector;
StatusEntry* FUN_1426a6940(StatusEntry* _First, StatusEntry* _Last, StatusEntry* _Dest, Alloc_1426b15f0& _Al, StatusEntry* _Pval, NonscalarTag_1426b15f0 _Tag); // _Uninitialized_move
inline StatusEntry* _Uninitialized_move_1426b15f0(StatusEntry* _First, StatusEntry* _Last, StatusEntry* _Dest, Alloc_1426b15f0& _Al)
{
    return FUN_1426a6940(_First, _Last, _Dest, _Al, (StatusEntry*)0, _Ptr_cat_1426b15f0(_First, _Dest));
}
void FUN_142621370(StatusEntry* _First, StatusEntry* _Last, Alloc_1426b15f0& _Al, NonscalarTag_1426b15f0 _Tag) throw(); // _Destroy_range
inline void _Destroy_range_1426b15f0(StatusEntry* _First, StatusEntry* _Last, Alloc_1426b15f0& _Al)
{
    FUN_142621370(_First, _Last, _Al, _Ptr_cat_1426b15f0(_First, _Last));
}

class StatusEntryVector
{
public:
    Alloc_1426b15f0 _Getal() const { return Alloc_1426b15f0(); }
    unsigned __int64 size() const { return _Mylast - _Myfirst; }
    StatusEntry* _Umove(StatusEntry* _First, StatusEntry* _Last, StatusEntry* _Ptr)
    {
        return _Uninitialized_move_1426b15f0(_First, _Last, _Ptr, _Getal());
    }
    void _Destroy(StatusEntry* _First, StatusEntry* _Last)
    {
        Alloc_1426b15f0 _Alval(_Getal());
        _Destroy_range_1426b15f0(_First, _Last, _Alval);
    }
    void FUN_1426b15f0(unsigned __int64 _Count); // _Reallocate

    StatusEntry* _Myfirst;
    StatusEntry* _Mylast;
    StatusEntry* _Myend;
};

void StatusEntryVector::FUN_1426b15f0(unsigned __int64 _Count)
{
    Alloc_1426b15f0 _Al = _Getal();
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
        _Destroy(_Myfirst, _Mylast);
        _Al.deallocate(_Myfirst, _Myend - _Myfirst);
    }
    _Myend = _Ptr + _Count;
    _Mylast = _Ptr + _Size;
    _Myfirst = _Ptr;
}
}   // namespace f4m_1426b15f0

// @f4 0x1426b16d0
namespace f4m_1426b16d0 {
extern void* (*DAT_1465a34b8)(size_t);
extern void (*DAT_1465a34c0)(void*);

struct FixedString_1426a90a0 {
    char* first;
    char* last;
    char* limit;
    size_t length;
    char local[40];
    ~FixedString_1426a90a0() {
        if (first) {
            DAT_1465a34c0(first);
            first = nullptr;
            last = nullptr;
            limit = nullptr;
        }
    }
};
struct StringAllocator {};
struct MoveTag {};
FixedString_1426a90a0* FUN_1426a69a0(FixedString_1426a90a0* first, FixedString_1426a90a0* last,
    FixedString_1426a90a0* destination, StringAllocator& alloc, FixedString_1426a90a0*, MoveTag);

inline FixedString_1426a90a0* MoveRange(FixedString_1426a90a0* begin, FixedString_1426a90a0* end, FixedString_1426a90a0* out) {
    StringAllocator alloc;
    MoveTag tag;
    return FUN_1426a69a0(begin,end,out,alloc,nullptr,tag);
}
struct FixedStringVector {
    FixedString_1426a90a0* first;
    FixedString_1426a90a0* last;
    FixedString_1426a90a0* limit;
    void Reallocate(size_t count);
};
// src: the fixed-string move constructor in the uninitialized move helper
void FixedStringVector::Reallocate(size_t count) {
    typedef FixedString_1426a90a0 String;
    String* replacement = static_cast<String*>(DAT_1465a34b8(count * sizeof(String)));
    try {
        MoveRange(first,last,replacement);
    } catch (...) {
        DAT_1465a34c0(replacement);
        throw;
    }
    size_t previousSize = last - first;
    if (first) {
        String* stop = last;
        for (String* item = first; item != stop; ++item)
            if (item) item->~String();
        DAT_1465a34c0(first);
    }
    limit = replacement + count;
    last = replacement + previousSize;
    first = replacement;
}
}   // namespace f4m_1426b16d0

// @f4 0x1426b17e0
namespace f4m_1426b17e0 {
extern void* (*DAT_1465a34b8)(size_t);
extern void (*DAT_1465a34c0)(void*);


struct Elem_1426a6a00 {
    unsigned long long storage[148];
    void FUN_1426aa550();
    ~Elem_1426a6a00() { FUN_1426aa550(); }
};
typedef Elem_1426a6a00 Element;
static_assert(sizeof(Element) == 0x4a0, "object stride");
struct ElementAllocator {};
struct MoveTag {};
Element* FUN_1426a6a00(Element* first, Element* last,
    Element* destination, ElementAllocator& alloc, Element*, MoveTag);

inline Element* MoveRange(Element* begin, Element* end, Element* out) {
    ElementAllocator alloc;
    MoveTag tag;
    return FUN_1426a6a00(begin, end, out, alloc, nullptr, tag);
}
struct Vector_1426b17e0 {
    Element* first;
    Element* last;
    Element* limit;
    void FUN_1426b17e0(size_t count);
};
// src: the range move and element destruction in this target establish the element stride and cleanup.
void Vector_1426b17e0::FUN_1426b17e0(size_t count) {
    Element* replacement = static_cast<Element*>(DAT_1465a34b8(count * sizeof(Element)));
    try {
        MoveRange(first, last, replacement);
    } catch (...) {
        DAT_1465a34c0(replacement);
        throw;
    }
    size_t previousSize = last - first;
    if (first) {
        Element* stop = last;
        for (Element* item = first; item != stop; ++item)
            if (item) item->~Element();
        DAT_1465a34c0(first);
    }
    limit = replacement + count;
    last = replacement + previousSize;
    first = replacement;
}
}   // namespace f4m_1426b17e0

// @f4 0x1426b18d0
namespace f4m_1426b18d0 {
extern void* (*DAT_1465a34b8)(size_t);
extern void (*DAT_1465a34c0)(void*);


struct Elem_1426a6a60 {
    unsigned long long storage[6140];
    void FUN_142622920();
    ~Elem_1426a6a60() { FUN_142622920(); }
};
typedef Elem_1426a6a60 Element;
static_assert(sizeof(Element) == 0xbfe0, "object stride");
struct ElementAllocator {};
struct MoveTag {};
Element* FUN_1426a6a60(Element* first, Element* last,
    Element* destination, ElementAllocator& alloc, Element*, MoveTag);

inline Element* MoveRange(Element* begin, Element* end, Element* out) {
    ElementAllocator alloc;
    MoveTag tag;
    return FUN_1426a6a60(begin, end, out, alloc, nullptr, tag);
}
struct Vector_1426b18d0 {
    Element* first;
    Element* last;
    Element* limit;
    void FUN_1426b18d0(size_t count);
};
// src: the range move and element destruction in this target establish the element stride and cleanup.
void Vector_1426b18d0::FUN_1426b18d0(size_t count) {
    Element* replacement = static_cast<Element*>(DAT_1465a34b8(count * sizeof(Element)));
    try {
        MoveRange(first, last, replacement);
    } catch (...) {
        DAT_1465a34c0(replacement);
        throw;
    }
    size_t previousSize = last - first;
    if (first) {
        Element* stop = last;
        for (Element* item = first; item != stop; ++item)
            if (item) item->~Element();
        DAT_1465a34c0(first);
    }
    limit = replacement + count;
    last = replacement + previousSize;
    first = replacement;
}
}   // namespace f4m_1426b18d0

// @f4 0x1426b19c0
namespace f4m_1426b19c0 {
extern void* (*DAT_1465a34b8)(size_t);
extern void (*DAT_1465a34c0)(void*);


struct Elem_1426a6ac0 {
    unsigned long long storage[64];
    void FUN_142638a70();
    ~Elem_1426a6ac0() { FUN_142638a70(); }
};
typedef Elem_1426a6ac0 Element;
static_assert(sizeof(Element) == 0x200, "object stride");
struct ElementAllocator {};
struct MoveTag {};
Element* FUN_1426a6ac0(Element* first, Element* last,
    Element* destination, ElementAllocator& alloc, Element*, MoveTag);

inline Element* MoveRange(Element* begin, Element* end, Element* out) {
    ElementAllocator alloc;
    MoveTag tag;
    return FUN_1426a6ac0(begin, end, out, alloc, nullptr, tag);
}
struct Vector_1426b19c0 {
    Element* first;
    Element* last;
    Element* limit;
    void FUN_1426b19c0(size_t count);
};
// src: the range move and element destruction in this target establish the element stride and cleanup.
void Vector_1426b19c0::FUN_1426b19c0(size_t count) {
    Element* replacement = static_cast<Element*>(DAT_1465a34b8(count * sizeof(Element)));
    try {
        MoveRange(first, last, replacement);
    } catch (...) {
        DAT_1465a34c0(replacement);
        throw;
    }
    size_t previousSize = last - first;
    if (first) {
        Element* stop = last;
        for (Element* item = first; item != stop; ++item)
            if (item) item->~Element();
        DAT_1465a34c0(first);
    }
    limit = replacement + count;
    last = replacement + previousSize;
    first = replacement;
}
}   // namespace f4m_1426b19c0

// @f4 0x1426b1a90
namespace f4m_1426b1a90 {
// src: reasoned (VS2012 std::vector<T>::_Reallocate, in this unit)
// Grows the storage of a vector of 0x330-byte elements: moves the elements into a new block from the
// unit's allocation hook, destroys the old ones and frees the old block.

extern void* (*DAT_1465a34b8)(size_t aSize);   // the unit's allocation hook
extern void (*DAT_1465a34c0)(void* apBlock);    // the unit's free hook

// A 0x330-byte element of the vector; destroyed by FUN_142622cb0.
struct Element
{
    char data[0x330];
};

void FUN_142622cb0(Element* apItem);

struct _Nonscalar_ptr_iterator_tag
{
};

// The allocator of the vector, forwarding to the hooks.
struct ElementAllocator
{
    Element* allocate(size_t aCount) { return (Element*)DAT_1465a34b8(aCount * sizeof(Element)); }
    void deallocate(Element* apBlock, size_t) { DAT_1465a34c0(apBlock); }
    void destroy(Element* apItem)
    {
        if (apItem)
            FUN_142622cb0(apItem);
    }
};

inline _Nonscalar_ptr_iterator_tag _Ptr_cat(Element*&, Element*&)
{
    _Nonscalar_ptr_iterator_tag _Cat;
    return _Cat;
}

// std::_Uninit_move<Element*, Element*, ElementAllocator, Element>
Element* FUN_1426a6b70(Element* _First, Element* _Last, Element* _Dest,
                            ElementAllocator& _Al, Element* _Valty, _Nonscalar_ptr_iterator_tag _Tag);

class ElementVector
{
public:
    void _Reallocate(size_t _Count);

    void _Destroy(Element* _First, Element* _Last)
    {
        ElementAllocator _Al;
        for (; _First != _Last; ++_First)
            _Al.destroy(_First);
    }

    Element* _Myfirst;   // 00
    Element* _Mylast;    // 08
    Element* _Myend;     // 10
};

void ElementVector::_Reallocate(size_t _Count)
{
    ElementAllocator _Al;
    Element* _Ptr = _Al.allocate(_Count);

    try {
        FUN_1426a6b70(_Myfirst, _Mylast, _Ptr, _Al, (Element*)0, _Ptr_cat(_Myfirst, _Ptr));
    } catch (...) {
        _Al.deallocate(_Ptr, _Count);
        throw;
    }

    size_t _Size = _Mylast - _Myfirst;
    if (_Myfirst != 0) {
        _Destroy(_Myfirst, _Mylast);
        _Al.deallocate(_Myfirst, _Myend - _Myfirst);
    }

    _Myend = _Ptr + _Count;
    _Mylast = _Ptr + _Size;
    _Myfirst = _Ptr;
}
}   // namespace f4m_1426b1a90

// @f4 0x1426b1b80
namespace f4m_1426b1b80 {
// std::vector<bnet::VCCS::Price,bnet::_impl::StdAllocator<bnet::VCCS::Price>>::_Reserve(unsigned___int64)  // src: modding community (Buffout 4 PDB)
struct bnet_VCCS_Price_bnet_impl_StdAllocator_bnet_VCCS_Price_Vector {
    // bnet::VCCS::Price,bnet::_impl::StdAllocator<bnet::VCCS::Price>: 1808 bytes (from max_size()).  src: modding community (Buffout 4 PDB)
    struct Item {
        uint8_t bytes[1808];
    };

    size_t size() const { return _Mylast - _Myfirst; }
    size_t max_size() const { return (size_t)-1 / sizeof(Item); }
    size_t _Unused_capacity() const { return _Myend - _Mylast; }
    size_t capacity() const { return _Myend - _Myfirst; }

    void _Reserve(size_t count);
    // std::vector::_Grow_to  // src: modding community (Buffout 4 PDB)
    size_t FUN_1426b1220(size_t count) const;
    // std::vector::_Reallocate  // src: modding community (Buffout 4 PDB)
    void FUN_1426b15f0(size_t count);

    Item* _Myfirst;
    Item* _Mylast;
    Item* _Myend;
};

// Makes room for count more elements, growing the block exponentially.  src: modding community (Buffout 4 PDB)
void bnet_VCCS_Price_bnet_impl_StdAllocator_bnet_VCCS_Price_Vector::_Reserve(size_t count)
{
    if (_Unused_capacity() < count) {
        if (max_size() - size() < count)
            std::_Xlength_error("vector<T> too long");
        FUN_1426b15f0(FUN_1426b1220(size() + count));
    }
}
}   // namespace f4m_1426b1b80

// @f4 0x1426b1c20
namespace f4m_1426b1c20 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element_1426b4590 {
    char data[0x48];
};
struct Vector_1426b4590 {
    Element_1426b4590* first;
    Element_1426b4590* last;
    Element_1426b4590* end;
};
size_t FUN_1426b1280(Vector_1426b4590* vector, size_t count);
void FUN_1426b16d0(Vector_1426b4590* vector, size_t capacity);

// Makes room for count more 0x48-byte elements (growth from FUN_1426b1280, reallocation by FUN_1426b16d0).
void FUN_1426b1c20(Vector_1426b4590* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->last) < count) {
        size_t size = vector->last - vector->first;
        if (0x38E38E38E38E38E - size < count) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_1426b16d0(vector, FUN_1426b1280(vector, size + count));
    }
}
}   // namespace f4m_1426b1c20

// @f4 0x1426b1cc0
namespace f4m_1426b1cc0 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element_1426b45e0 {
    char data[0x4a0];
};
struct Vector_1426b45e0 {
    Element_1426b45e0* first;
    Element_1426b45e0* last;
    Element_1426b45e0* end;
};
size_t FUN_1426b12e0(Vector_1426b45e0* vector, size_t count);
void FUN_1426b17e0(Vector_1426b45e0* vector, size_t capacity);

// Makes room for count more 0x4a0-byte elements (growth from FUN_1426b12e0, reallocation by FUN_1426b17e0).
void FUN_1426b1cc0(Vector_1426b45e0* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->last) < count) {
        size_t size = vector->last - vector->first;
        if (0x3759F22983759F - size < count) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_1426b17e0(vector, FUN_1426b12e0(vector, size + count));
    }
}
}   // namespace f4m_1426b1cc0

// @f4 0x1426b1d60
namespace f4m_1426b1d60 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element_1426b4630 {
    char data[0xbfe0];
};
struct Vector_1426b4630 {
    Element_1426b4630* first;
    Element_1426b4630* last;
    Element_1426b4630* end;
};
size_t FUN_1426b1340(Vector_1426b4630* vector, size_t count);
void FUN_1426b18d0(Vector_1426b4630* vector, size_t capacity);

// Makes room for count more 0xbfe0-byte elements (growth from FUN_1426b1340, reallocation by FUN_1426b18d0).
void FUN_1426b1d60(Vector_1426b4630* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->last) < count) {
        size_t size = vector->last - vector->first;
        if (0x1558E42606566 - size < count) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_1426b18d0(vector, FUN_1426b1340(vector, size + count));
    }
}
}   // namespace f4m_1426b1d60

// @f4 0x1426b1e00
namespace f4m_1426b1e00 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element_1426b48b0 {
    char data[0x200];
};
struct Vector_1426b48b0 {
    Element_1426b48b0* first;
    Element_1426b48b0* last;
    Element_1426b48b0* end;
};
void FUN_1426b19c0(Vector_1426b48b0* vector, size_t capacity);

// The capacity to grow to for count elements (half again, at least count).
inline size_t GrowTo_1426b1e00(const Vector_1426b48b0* vector, size_t count)
{
    size_t capacity = vector->end - vector->first;
    capacity = 0x7FFFFFFFFFFFFF - capacity / 2 < capacity ? 0 : capacity + capacity / 2;
    if (capacity < count) {
        capacity = count;
    }
    return capacity;
}

// Makes room for count more 0x200-byte elements (reallocation by FUN_1426b19c0).
void FUN_1426b1e00(Vector_1426b48b0* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->last) < count) {
        size_t size = vector->last - vector->first;
        if (0x7FFFFFFFFFFFFF - size < count) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_1426b19c0(vector, GrowTo_1426b1e00(vector, size + count));
    }
}
}   // namespace f4m_1426b1e00

// @f4 0x1426b1e90
namespace f4m_1426b1e90 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element_1426b48f0 {
    char data[0x330];
};
struct Vector_1426b48f0 {
    Element_1426b48f0* first;
    Element_1426b48f0* last;
    Element_1426b48f0* end;
};
size_t FUN_1426b13e0(Vector_1426b48f0* vector, size_t count);
void FUN_1426b1a90(Vector_1426b48f0* vector, size_t capacity);

// Makes room for count more 0x330-byte elements (growth from FUN_1426b13e0, reallocation by FUN_1426b1a90).
void FUN_1426b1e90(Vector_1426b48f0* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->last) < count) {
        size_t size = vector->last - vector->first;
        if (0x50505050505050 - size < count) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_1426b1a90(vector, FUN_1426b13e0(vector, size + count));
    }
}
}   // namespace f4m_1426b1e90
