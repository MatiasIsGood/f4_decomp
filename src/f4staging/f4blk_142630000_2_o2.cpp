// src/f4staging/f4blk_142630000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <type_traits>
#include <utility>
#include <memory>
#include <cstdint>
#include <vector>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <xutility>

// @f4 0x142632010
namespace f4m_142632010 {
extern "C" {
    extern void* DAT_1430551f8;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_142632010 {
    ~Member_142632010() {
        FUN_14260c2a0(this);
    }
};

struct Base_142632010 {
    void* vftable;
    ~Base_142632010() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_142632010 : public Base_142632010 {
    char unk08[0x215d0];
    Member_142632010 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_142632010() {
        vftable = &DAT_1430551f8;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_142632010(HttpRequest_142632010* p, unsigned int flags) {
    p->~HttpRequest_142632010();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_142632010

// @f4 0x1426323d0
namespace f4m_1426323d0 {
// bnet::Url, named after its destructor.
class FUN_14260c320;
typedef FUN_14260c320 Url;

void FUN_142684270(Url* url, const char* text);
void FUN_142684860(Url* url, const char* segment);

class FUN_14260c320
{
public:
    FUN_14260c320(const char* text) { FUN_142684270(this, text); }
    ~FUN_14260c320();

    char* first;
    char* last;
    char* limit;
    uint64_t length;
    char local[4000];
    char delimiters[2];
};

namespace bnet
{
class GlobalInfo;
}

const char* FUN_14264bc40(const bnet::GlobalInfo& info);

namespace bnet
{
// The original function is local to its source file; this namespace stands in for that file.
namespace ListDlcFile
{
// src: PDB 1.10.155 0x1426323d0
Url BuildUrl(const GlobalInfo& info)
{
    Url url("/ugc-static/list/dlc/");
    FUN_142684860(&url, FUN_14264bc40(info));
    return url;
}
}
}
}   // namespace f4m_1426323d0

// @f4 0x142632440
namespace f4m_142632440 {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);

}

extern void (*DAT_1465a34c0)(void* ptr);


struct Elem_142632440 {
    void* ptr;
    void* last;
    void* end;
    uint8_t post[0x28];
};

struct DynArray_142632440;
extern void FUN_142632990(DynArray_142632440* self, size_t count);
extern void FUN_142632dd0(DynArray_142632440* self, const Elem_142632440& val);

struct DynArray_142632440 {
    Elem_142632440* m_first;
    Elem_142632440* m_last;
    Elem_142632440* m_end;
    size_t m_inlineSize;
    Elem_142632440 m_inlineBuf[1];

    // src: reasoned name (migrate inline element buffer to dynamic vector storage)
    void MigrateToDynamic(size_t newCap);
};

void DynArray_142632440::MigrateToDynamic(size_t newCap) {
    if (static_cast<size_t>(m_end - m_first) < newCap) {
        if (newCap > static_cast<size_t>(0x3ffffffffffffffULL)) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_142632990(this, newCap);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        FUN_142632dd0(this, m_inlineBuf[i]);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        if (m_inlineBuf[i].ptr) {
            DAT_1465a34c0(m_inlineBuf[i].ptr);
            m_inlineBuf[i].ptr = 0;
            m_inlineBuf[i].last = 0;
            m_inlineBuf[i].end = 0;
        }
    }
}
}   // namespace f4m_142632440

// @f4 0x142632500
namespace f4m_142632500 {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);
}

struct Elem_142632500 { uint64_t v[2]; };

struct DynArray_142632500;
extern void FUN_142630670(DynArray_142632500* self, size_t count);
extern void FUN_142630710(DynArray_142632500* self, size_t count);

static inline void Construct_142632500(Elem_142632500* dst, const Elem_142632500& src) { new (dst) Elem_142632500(src); }

struct DynArray_142632500 {
    Elem_142632500* m_first;
    Elem_142632500* m_last;
    Elem_142632500* m_end;
    size_t m_inlineSize;
    Elem_142632500 m_inlineBuf[1];

    // src: reasoned name (migrate inline POD buffer to dynamic vector storage)
    void MigrateToDynamic(size_t newCap);
};

void DynArray_142632500::MigrateToDynamic(size_t newCap) {
    if (static_cast<size_t>(m_end - m_first) < newCap) {
        if (newCap > static_cast<size_t>(0xfffffffffffffffULL)) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_142630670(this, newCap);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        const Elem_142632500& val = m_inlineBuf[i];
        if (&val < m_last && m_first <= &val) {
            size_t idx = static_cast<size_t>(&val - m_first);
            if (m_last == m_end) {
                FUN_142630710(this, 1);
            }
            Construct_142632500(m_last, m_first[idx]);
            ++m_last;
        } else {
            if (m_last == m_end) {
                FUN_142630710(this, 1);
            }
            Construct_142632500(m_last, val);
            ++m_last;
        }
    }
}
}   // namespace f4m_142632500

// @f4 0x142632600
namespace f4m_142632600 {
extern void* FUN_14267f480(void* a1);

class DataContainer {
public:
    void* FUN_142632600();
};

void* DataContainer::FUN_142632600()
{
    void* data = *reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(this) + 0x22648);
    if (data != nullptr) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(data) + 0x258);
    }
    return FUN_14267f480(this);
}
}   // namespace f4m_142632600

// @f4 0x142632620
namespace f4m_142632620 {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* FUN_142632620(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace f4m_142632620

// @f4 0x142632640
namespace f4m_142632640 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* FUN_142632640(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace f4m_142632640

// @f4 0x142632650
namespace f4m_142632650 {
// Answers the block's secondary link.
void* FUN_142632650(void** block)
{
    return block[1];
}
}   // namespace f4m_142632650

// @f4 0x142632660
namespace f4m_142632660 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* FUN_142632660(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace f4m_142632660

// @f4 0x142632670
namespace f4m_142632670 {
void* FUN_142632670(void* value)
{
    return value;
}
}   // namespace f4m_142632670

// @f4 0x142632680
namespace f4m_142632680 {
// Returns its argument unchanged.
void* FUN_142632680(void* object)
{
    return object;
}
}   // namespace f4m_142632680

// @f4 0x142632690
namespace f4m_142632690 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* FUN_142632690(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_142632690

// @f4 0x1426326a0
namespace f4m_1426326a0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

void* FUN_1426326a0(UnkObject* self) {
    return &self->unk30;
}
}   // namespace f4m_1426326a0

// @f4 0x1426326b0
namespace f4m_1426326b0 {
// Always true (a trivial override).
bool FUN_1426326b0()
{
    return true;
}
}   // namespace f4m_1426326b0

// @f4 0x1426326c0
namespace f4m_1426326c0 {
// Always true (a trivial override).
bool FUN_1426326c0()
{
    return true;
}
}   // namespace f4m_1426326c0

// @f4 0x1426326d0
namespace f4m_1426326d0 {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void FUN_14264bd50(void*);

void FUN_1426326d0(Object* apArg1)
{
    FUN_14264bd50(&apArg1->m22658);
}
}   // namespace f4m_1426326d0

// @f4 0x1426326e0
namespace f4m_1426326e0 {
class TESForm {
public:
    bool FUN_1426326e0();

    void* vtable;
    void* unk08;
};

bool TESForm::FUN_1426326e0()
{
    return vtable != unk08;
}
}   // namespace f4m_1426326e0

// @f4 0x1426326f0
namespace f4m_1426326f0 {
void FUN_14260caf0(void* apArg1);

void FUN_1426326f0(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    FUN_14260caf0(apArg1);
}
}   // namespace f4m_1426326f0

// @f4 0x142632720
namespace f4m_142632720 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void FUN_142632720(UnkObject* self, void* value) {
    self->unk28 = value;
}
}   // namespace f4m_142632720

// @f4 0x142632730
namespace f4m_142632730 {
struct Nested {
    uint8_t unknown000[0x28];
    void* unknown028;
};

struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void FUN_142631400(void* target, Nested** field, void* value, void* context, int flags);

void* FUN_142632730(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown028 = value;
    FUN_142631400(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace f4m_142632730

// @f4 0x142632770
namespace f4m_142632770 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void FUN_142632770(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace f4m_142632770

// @f4 0x1426328d0
namespace f4m_1426328d0 {
void FUN_1426328d0(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}
}   // namespace f4m_1426328d0

// @f4 0x1426328e0
namespace f4m_1426328e0 {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void FUN_1425fc200(void*);

void FUN_1426328e0(Object* apArg1)
{
    FUN_1425fc200(&apArg1->m30);
}
}   // namespace f4m_1426328e0

// @f4 0x1426328f0
namespace f4m_1426328f0 {
struct Entry10
{
	void* pA;
	void* pB;
};

Entry10* FUN_1426328f0(Entry10* apThis, __int64 aiIndex)
{
	return &apThis[aiIndex + 2];
}
}   // namespace f4m_1426328f0

// @f4 0x142632900
namespace f4m_142632900 {
// Does nothing (an empty override or callback).
void FUN_142632900()
{
}
}   // namespace f4m_142632900

// @f4 0x142632910
namespace f4m_142632910 {
struct Range
{
    int64_t begin;
    uint8_t unknown008[0x8];
    int64_t end;
};

uint64_t FUN_142632910(const Range* range, uint64_t value)
{
    uint64_t count = (range->end - range->begin) >> 6;
    uint64_t half = count >> 1;
    uint64_t limit = 0x3ffffffffffffffULL - half;
    if (limit < count)
        count = 0;
    else
        count += half;
    if (count < value)
        count = value;
    return count;
}
}   // namespace f4m_142632910

// @f4 0x142632950
namespace f4m_142632950 {
struct Range { uint64_t lo; uint64_t hi; };
// Tests whether v lies in [lo, hi).
bool FUN_142632950(Range* r, uint64_t v)
{
    return v < r->hi && r->lo <= v;
}
}   // namespace f4m_142632950

// @f4 0x142632970
namespace f4m_142632970 {
// FUN_142632970: wraps the given pointer in a handle-sized result (returned through the caller's buffer).
// src: reasoned (name unknown)
struct Result_142632970 {
    Result_142632970(void* a_value) : value(a_value) {}

    void* value;  // 00
};

struct Object_142632970 {
    uint64_t unk00;  // 00

    Result_142632970 FUN_142632970(void* a_value);
};

Result_142632970 Object_142632970::FUN_142632970(void* a_value)
{
    return Result_142632970(a_value);
}
}   // namespace f4m_142632970

// @f4 0x142632980
namespace f4m_142632980 {
// Does nothing (an empty override or callback).
void FUN_142632980()
{
}
}   // namespace f4m_142632980

// @f4 0x142632990
namespace f4m_142632990 {
extern void* (*DAT_1465a34b8)(size_t);
extern void (*DAT_1465a34c0)(void*);

namespace bnet { namespace _impl {
template<class T> class StdAllocator;
namespace _detail {
template<class C, size_t N, bool Grow, bool Terminate, class Alloc>
class FixedString {
public:
    C* first;
    C* last;
    C* limit;
    size_t size;
    C local[N];
    FixedString(FixedString&& source);

    ~FixedString() {
        if (first) {
            DAT_1465a34c0(first);
            first = nullptr;
            last = nullptr;
            limit = nullptr;
        }
    }

};
}
template<size_t N, bool Grow, bool Terminate, class Alloc>
class FixedString : public _detail::FixedString<char,N,Grow,Terminate,Alloc> {
    typedef _detail::FixedString<char,N,Grow,Terminate,Alloc> Base;
public:
    FixedString(FixedString&& other) : Base(std::move(other)) {}
};
}}

// The packet's move helper calls the fixed string constructor with 32 inline chars.
typedef bnet::_impl::FixedString<32,true,true,bnet::_impl::StdAllocator<char> > Element;
static_assert(sizeof(Element) == 64, "string stride");
struct StringAllocator {};
struct MoveTag {};
Element* FUN_1426317b0(Element* first, Element* last,
    Element* destination, StringAllocator& alloc, Element*, MoveTag);

inline Element* MoveRange(Element* begin, Element* end, Element* out) {
    StringAllocator alloc;
    MoveTag tag;
    return FUN_1426317b0(begin,end,out,alloc,nullptr,tag);
}
struct Vector_142632990 {
    Element* first;
    Element* last;
    Element* limit;
    void FUN_142632990(size_t count);
};
// src: the range move and element destruction in this target establish the element stride and cleanup.
void Vector_142632990::FUN_142632990(size_t count) {
    Element* replacement = static_cast<Element*>(DAT_1465a34b8(count * sizeof(Element)));
    try {
        MoveRange(first,last,replacement);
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
}   // namespace f4m_142632990

// @f4 0x142632a70
namespace f4m_142632a70 {
extern "C" void FUN_142632990(void* vec, uint64_t newCap);

struct _142632a70_Elem { uint8_t bytes[64]; };

struct _VectorBuffer_142632a70 {
    _142632a70_Elem* first;
    _142632a70_Elem* last;
    _142632a70_Elem* end;

    void ReserveCapacity_142632a70(uint64_t count);
};

// Ensures vector buffer has space for at least count additional elements.
// src: reasoned name
void _VectorBuffer_142632a70::ReserveCapacity_142632a70(uint64_t count) {
    if ((uint64_t)(end - last) < count) {
        if (0x3ffffffffffffffULL - (uint64_t)(last - first) < count) {
            std::_Xlength_error("vector<T> too long");
        }
        uint64_t needed = (uint64_t)(last - first) + count;
        uint64_t cap = (uint64_t)(end - first);
        if (0x3ffffffffffffffULL - (cap >> 1) < cap) {
            cap = 0;
        } else {
            cap = cap + (cap >> 1);
        }
        if (cap < needed) {
            cap = needed;
        }
        FUN_142632990(this, cap);
    }
}
}   // namespace f4m_142632a70

// @f4 0x142632b10
namespace f4m_142632b10 {
// FUN_142632b10: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void FUN_142632b10()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace f4m_142632b10

// @f4 0x142632b50
namespace f4m_142632b50 {
void FUN_1425bf7b0(void* apThis);

void* FUN_142632b50(void* apThis)
{
	FUN_1425bf7b0(apThis);
	return apThis;
}
}   // namespace f4m_142632b50

// @f4 0x142632bf0
namespace f4m_142632bf0 {
// src: placeholder name FUN_142632bf0 (no PDB entry for this address)
// allocator_traits<...>::construct for a 64-character fixed string: move-construct in place.
void FUN_14261ae50(void *dst, void *src);

struct FixedString64 {
	FixedString64(FixedString64 &other) { FUN_14261ae50(this, &other); }
};

void FUN_142632bf0(void *allocator, FixedString64 *ptr, FixedString64 *value)
{
	::new (static_cast<void *>(ptr)) FixedString64(*value);
}
}   // namespace f4m_142632bf0

// @f4 0x142632c60
namespace f4m_142632c60 {
struct Entry {
    void* object;
    void (*release)(void*);
};

struct IteratorTag {};

struct Iterator : IteratorTag {
    Entry* position;
    Iterator() : position(0) {}
    Iterator(Entry* start) : position(start) {}
};

struct EntryArray {
    Entry* first;
    Entry* last;
    Iterator FUN_142632c60(Iterator from, Iterator to);
};

Entry* FUN_142631630(Entry* from, Entry* to, Entry* dest, IteratorTag tag);
void FUN_142597da0(EntryArray* array, Entry* from, Entry* to);
void FUN_142599b00(EntryArray* array);

// Removes the entries in [from, to) and returns an iterator to the entry now at 'from'.
Iterator EntryArray::FUN_142632c60(Iterator from, Iterator to)
{
    if (from.position == first && to.position == last) {
        FUN_142599b00(this);
        return from;
    }
    if (from.position != to.position) {
        Entry* newLast = FUN_142631630(to.position, last, from.position, from);
        FUN_142597da0(this, newLast, last);
        last = newLast;
        return from;
    }
    return from;
}
}   // namespace f4m_142632c60

// @f4 0x142632d50
namespace f4m_142632d50 {
// A 16-byte item.  src: reasoned name
struct PairItem {
    void* first;
    void* second;
};

// Appends to the heap part of a small vector.  src: reasoned name
void FUN_142630b40(void* vector, const PairItem* item);

// A vector that keeps up to 16 items inline and moves to the heap once they no longer fit.  src: reasoned name
struct SmallPairVector16 {
    PairItem* begin;
    PairItem* end;
    PairItem* capacityEnd;
    size_t count;
    PairItem inlineItems[16];

    void FUN_142632500(size_t needed);
    void FUN_142632d50(const PairItem* item);
};

// Appends an item, inline while there is room, otherwise on the heap.
void SmallPairVector16::FUN_142632d50(const PairItem* item)
{
    if (begin == end) {
        size_t needed = count + 1;
        if (needed > 16) {
            FUN_142632500(needed);
            FUN_142630b40(this, item);
            count = end - begin;
        } else {
            new (&inlineItems[needed - 1]) PairItem(*item);
            ++count;
        }
    } else {
        FUN_142630b40(this, item);
        count = end - begin;
    }
}
}   // namespace f4m_142632d50

// @f4 0x142632dd0
namespace f4m_142632dd0 {
struct Elem_FUN_14261ae50
{
    Elem_FUN_14261ae50(const Elem_FUN_14261ae50& src);
    char data[0x40];
};

inline void Construct_142632dd0(Elem_FUN_14261ae50* where, const Elem_FUN_14261ae50& v)
{
    new ((void*)where) Elem_FUN_14261ae50(v);
}

struct _VectorBuffer_142632a70
{
    void ReserveCapacity_142632a70(size_t n);
    void FUN_142632dd0(const Elem_FUN_14261ae50& v);

    Elem_FUN_14261ae50* first;
    Elem_FUN_14261ae50* last;
    Elem_FUN_14261ae50* end;
};

void _VectorBuffer_142632a70::FUN_142632dd0(const Elem_FUN_14261ae50& v)
{
    if (&v < last && first <= &v)
    {
        size_t offset = (const char*)&v - (const char*)first;
        if (last == end)
            ReserveCapacity_142632a70(1);
        const Elem_FUN_14261ae50* src = (const Elem_FUN_14261ae50*)((char*)first + (offset & ~(size_t)0x3f));
        Construct_142632dd0(last, *src);
    }
    else
    {
        if (last == end)
            ReserveCapacity_142632a70(1);
        Construct_142632dd0(last, v);
    }
    ++last;
}
}   // namespace f4m_142632dd0

// @f4 0x142632e80
namespace f4m_142632e80 {
// 16-byte-element vector block: begin, end, capend (signed so the stride shift is sar).
struct Vec206 {
    int64_t f00;            // +0x00 begin
    int64_t f08;            // +0x08 end
    int64_t f10;            // +0x10 capend
};

extern uint64_t FUN_142630670(void*, uint64_t);

namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);
}

uint64_t FUN_142632e80(Vec206* v, uint64_t n)
{
    uint64_t cap;
    if (v->f00 != v->f08) {
        cap = (uint64_t)((v->f10 - v->f00) >> 4);
    } else {
        cap = 0x10;
    }
    if (n <= cap) {
        return cap;
    }
    uint64_t cap2 = (uint64_t)((v->f10 - v->f00) >> 4);
    if (cap2 >= n) {
        return cap2;
    }
    if (n > 0x0FFFFFFFFFFFFFFFull) {
        std::_Xlength_error("vector<T> too long");
    }
    return FUN_142630670(v, n);
}
}   // namespace f4m_142632e80

// @f4 0x142632ee0
namespace f4m_142632ee0 {
uint64_t FUN_142632990();

extern unsigned char DAT_142c67f50[];

uint64_t FUN_142632ee0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(static_cast<uint64_t>((static_cast<int64_t>((value1 - value2)) >> 6)) >= arg2)) {
        if (!(arg2 <= 0x3ffffffffffffffULL)) {
            std::_Xlength_error(reinterpret_cast<const char*>(reinterpret_cast<uintptr_t>(DAT_142c67f50)));
        }
        return FUN_142632990();
    }
    return static_cast<uint64_t>((static_cast<int64_t>((value1 - value2)) >> 6));
}
}   // namespace f4m_142632ee0

// @f4 0x142632f20
namespace f4m_142632f20 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_142632f20(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142632f20

// @f4 0x142632f60
namespace f4m_142632f60 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_142632f60(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142632f60

// @f4 0x142632fa0
namespace f4m_142632fa0 {
namespace bnet
{
namespace _impl
{
template <class T>
class StdAllocator
{
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;

    template <class U>
    struct rebind
    {
        typedef StdAllocator<U> other;
    };

    StdAllocator() {}
    template <class U>
    StdAllocator(const StdAllocator<U>&) {}

    T* allocate(size_t count);
    void deallocate(T* ptr, size_t count);

    void construct(T* ptr, const T& value) { ::new ((void*)ptr) T(value); }
    void destroy(T* ptr) { ptr->~T(); }
    size_t max_size() const { return (size_t)-1 / sizeof(T); }
};

template <class T, class U>
bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
template <class T, class U>
bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }
}

struct FixedString32
{
    std::vector<char, _impl::StdAllocator<char> > m_dynamicBuffer;
    unsigned __int64 m_length;
    char m_buffer[32];
};
}

typedef std::vector<bnet::FixedString32, bnet::_impl::StdAllocator<bnet::FixedString32> > StringVec;

struct StringVector : StringVec
{
    void FUN_142599b00();
    void FUN_142597da0(bnet::FixedString32* first, bnet::FixedString32* last);
    void FUN_142632990(size_t count);
    void FUN_1426330e0(size_t _Newsize);
};

extern void (*DAT_1465a34c0)(void*);

template <class T>
void bnet::_impl::StdAllocator<T>::deallocate(T* ptr, size_t count)
{
    DAT_1465a34c0(ptr);
}

struct FixedString32Slot
{
    std::vector<char, bnet::_impl::StdAllocator<char> > m_dynamicBuffer;
    unsigned __int64 m_length;
    char m_buffer[32];

    FixedString32Slot() : m_length(0) { m_buffer[0] = 0; m_dynamicBuffer.clear(); }
};

struct FixedStringVector16 : StringVector
{
    unsigned __int64 m_size;
    unsigned char m_buffer[1024];

    void FUN_142632440(size_t count);
    void FUN_142632fa0(size_t _Newsize);
};

void FixedStringVector16::FUN_142632fa0(size_t _Newsize)
{
    if (this->_Myfirst != this->_Mylast)
    {
        FUN_1426330e0(_Newsize);
        m_size = size();
        return;
    }
    if (_Newsize > m_size)
    {
        if (_Newsize > 16)
        {
            FUN_142632440(_Newsize);
            FUN_1426330e0(_Newsize);
            m_size = size();
            return;
        }
        for (size_t i = m_size; i < _Newsize; ++i)
            ::new ((void*)&((FixedString32Slot*)m_buffer)[i]) FixedString32Slot();
    }
    else
    {
        for (size_t i = _Newsize; i < m_size; ++i)
            ((FixedString32Slot*)m_buffer)[i].~FixedString32Slot();
    }
    m_size = _Newsize;
}
}   // namespace f4m_142632fa0
