// src/f4staging/f4blk_142600000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <xmemory>
#include <memory>
#include <new>
#include <vector>
#include <stdexcept>
#include <stdint.h>

// @f4 0x14260f140
namespace f4m_14260f140 {
struct SubObject
{
    uint8_t unknown000[8];
    uint64_t unknown238;
    uint8_t unknown240;
};

struct Object
{
    uint8_t unknown000[0x238];
    SubObject sub;
};

struct Root
{
    uint8_t unknown000[0x22648];
    Object* unknown22648;
};

void FUN_14260caf0(SubObject* sub);

void FUN_14260f140(Root* root)
{
    Object* object = root->unknown22648;
    if (object->sub.unknown238 != 0)
        return;
    SubObject* sub = &object->sub;
    sub->unknown238 = 0;
    sub->unknown240 = 0;
    FUN_14260caf0(sub);
}
}   // namespace f4m_14260f140

// @f4 0x14260f210
namespace f4m_14260f210 {
struct Nested {
    uint8_t unknown000[0x18];
    void* unknown018;
};

struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void FUN_1425fbba0(void* target, Nested** field, void* value, void* context, int flags);

void* FUN_14260f210(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown018 = value;
    FUN_1425fbba0(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace f4m_14260f210

// @f4 0x14260f240
namespace f4m_14260f240 {
struct Target
{
    uint8_t unknown000[8];
    uint64_t unknown008;
};

struct Object
{
    uint8_t unknown000[0x22648];
    Target* unknown22648;
};

void FUN_14260f240(Object* object, uint64_t value)
{
    object->unknown22648->unknown008 = value;
}
}   // namespace f4m_14260f240

// @f4 0x14260f3a0
namespace f4m_14260f3a0 {
// Setter for the pointer at +0x22660.
// src: reasoned name unknown; kept as the placeholder.

struct Object14260f3a0 {
    uint8_t unk00[0x22660];
    void* unk22660;

    void FUN_14260f3a0(void* value);
};

void Object14260f3a0::FUN_14260f3a0(void* value)
{
    unk22660 = value;
}
}   // namespace f4m_14260f3a0

// @f4 0x14260f3b0
namespace f4m_14260f3b0 {
namespace bnet {
class BaseHttpRequest;

void FUN_14260f3b0(BaseHttpRequest*)
{
}
}
}   // namespace f4m_14260f3b0

// @f4 0x14260f3c0
namespace f4m_14260f3c0 {
uintptr_t FUN_14260f3c0(uintptr_t rcx, uintptr_t rdx)
{
    return rcx + (rdx + 4) * 8;
}
}   // namespace f4m_14260f3c0

// @f4 0x14260f3d0
namespace f4m_14260f3d0 {
uintptr_t FUN_14260f3d0(uintptr_t rcx, uintptr_t rdx)
{
    return rcx + (rdx + 4) * 8;
}
}   // namespace f4m_14260f3d0

// @f4 0x14260f3e0
namespace f4m_14260f3e0 {
struct Entry_14269be20 {
    char data[0x2040];
};
struct Object_14269be20 {
    char pad00[0x20];
    Entry_14269be20 entries[1];  // 20
};

// Returns entry index of the array at +0x20 (0x2040-byte entries).
Entry_14269be20* FUN_14260f3e0(Object_14269be20* object, size_t index)
{
    return &object->entries[index];
}
}   // namespace f4m_14260f3e0

// @f4 0x14260f3f0
namespace f4m_14260f3f0 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void FUN_14260f3f0(TargetStruct* dest, TargetStruct* src)
{
    dest->unk00 = src->unk00;
    dest->unk08 = src->unk08;
    dest->unk10 = src->unk10;

    src->unk00 = 0;
    src->unk08 = 0;
    src->unk10 = 0;
}
}   // namespace f4m_14260f3f0

// @f4 0x14260f420
namespace f4m_14260f420 {
// Does nothing (an empty override or callback).
void FUN_14260f420()
{
}
}   // namespace f4m_14260f420

// @f4 0x14260f430
namespace f4m_14260f430 {
// Does nothing (an empty override or callback).
void FUN_14260f430()
{
}
}   // namespace f4m_14260f430

// @f4 0x14260f440
namespace f4m_14260f440 {
// Does nothing (an empty override or callback).
void FUN_14260f440()
{
}
}   // namespace f4m_14260f440

// @f4 0x14260f450
namespace f4m_14260f450 {
// Does nothing (an empty override or callback).
void FUN_14260f450()
{
}
}   // namespace f4m_14260f450

// @f4 0x14260f460
namespace f4m_14260f460 {
struct _Vec_14260f460 {
    void* first;
    void* last;
    void* end;
};

struct _Elem_14260f460 {
    _Vec_14260f460 a;
    uint8_t pad18[0x68];
    _Vec_14260f460 b;
    uint8_t pad_tail[0x1fa8];
};

extern "C" {
extern void (* const DAT_1465a34c0)(void*);
}

static __forceinline void ClearVec_14260f460(_Vec_14260f460* v) {
    if (v->first) {
        DAT_1465a34c0(v->first);
        v->first = 0;
        v->last = 0;
        v->end = 0;
    }
}

static __forceinline void DestroyElem_14260f460(_Elem_14260f460* e) {
    if (e) {
        ClearVec_14260f460(&e->b);
        ClearVec_14260f460(&e->a);
    }
}

// Destroys vector pairs across [0x80] stride 0x2040.
// src: reasoned name
void DestroyRange_14260f460(void* unused, _Elem_14260f460* first, _Elem_14260f460* last) {
    for (; first != last; ++first) {
        DestroyElem_14260f460(first);
    }
}
}   // namespace f4m_14260f460

// @f4 0x14260f560
namespace f4m_14260f560 {
size_t FUN_14260f560(const uint8_t* const* vec, size_t count)
{
    size_t cap = static_cast<size_t>((vec[2] - vec[0]) / 8256);
    const size_t maxSize = 0x7f01fc07f01fcULL;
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
}   // namespace f4m_14260f560

// @f4 0x14260f5c0
namespace f4m_14260f5c0 {
struct Buffer
{
    uint16_t* begin;
    uint8_t unknown008[0x8];
    uint16_t* end;
};

uint64_t FUN_14260f5c0(const Buffer* buffer, uint64_t value)
{
    uint64_t capacity = buffer->end - buffer->begin;
    uint64_t half = capacity >> 1;
    uint64_t limit = 0x7fffffffffffffffULL - half;
    if (limit < capacity)
        capacity = 0;
    else
        capacity += half;
    if (capacity < value)
        capacity = value;
    return capacity;
}
}   // namespace f4m_14260f5c0

// @f4 0x14260f600
namespace f4m_14260f600 {
struct Obj {
    unsigned __int64 m_start;
    unsigned __int64 m_end;
};
bool FUN_14260f600(Obj* self, unsigned __int64 v) { bool a = v < self->m_end; bool b = self->m_start <= v; return a && b; }
}   // namespace f4m_14260f600

// @f4 0x14260f620
namespace f4m_14260f620 {
struct Obj {
    unsigned __int64 m_start;
    unsigned __int64 m_end;
};
bool FUN_14260f620(Obj* self, unsigned __int64 v) { bool a = v < self->m_end; bool b = self->m_start <= v; return a && b; }
}   // namespace f4m_14260f620

// @f4 0x14260f640
namespace f4m_14260f640 {
// FUN_14260f640: wraps the given pointer in a handle-sized result (returned through the caller's buffer).
// src: reasoned (name unknown)
struct Result_14260f640 {
    Result_14260f640(void* a_value) : value(a_value) {}

    void* value;  // 00
};

struct Object_14260f640 {
    uint64_t unk00;  // 00

    Result_14260f640 FUN_14260f640(void* a_value);
};

Result_14260f640 Object_14260f640::FUN_14260f640(void* a_value)
{
    return Result_14260f640(a_value);
}
}   // namespace f4m_14260f640

// @f4 0x14260f650
namespace f4m_14260f650 {
// Does nothing (an empty override or callback).
void FUN_14260f650()
{
}
}   // namespace f4m_14260f650

// @f4 0x14260f660
namespace f4m_14260f660 {
// Does nothing (an empty override or callback).
void FUN_14260f660()
{
}
}   // namespace f4m_14260f660

// @f4 0x14260f670
namespace f4m_14260f670 {
// Does nothing (an empty override or callback).
void FUN_14260f670()
{
}
}   // namespace f4m_14260f670

// @f4 0x14260f680
namespace f4m_14260f680 {
// Reallocates a vector of pointers to hold exactly the requested capacity, moving the existing elements into the
// new block through the module's allocation hooks (std::vector::_Reallocate shape).

extern "C" void* (*DAT_1465a34b8)(size_t byteCount); // allocation hook
extern "C" void (*DAT_1465a34c0)(void* block);       // free hook

struct PointerAllocator
{
    void** allocate(size_t count) { return (void**)DAT_1465a34b8(count * sizeof(void*)); }
    void deallocate(void** block, size_t) { DAT_1465a34c0(block); }
};

struct MoveIteratorTag
{
};

inline MoveIteratorTag PointerCategory(void**, void**)
{
    return MoveIteratorTag();
}

// Uninitialized move of [first, last) into dest; returns the end of the destination range.
void** FUN_142609d10(void** first, void** last, void** dest, PointerAllocator& allocator, void** valueType,
                     MoveIteratorTag category);

struct PointerVector
{
    void** first;
    void** last;
    void** end;

    void FUN_14260f680(size_t newCapacity);
};

void PointerVector::FUN_14260f680(size_t newCapacity)
{
    PointerAllocator allocator;
    void** newBlock = allocator.allocate(newCapacity);
    try
    {
        FUN_142609d10(first, last, newBlock, allocator, (void**)0, PointerCategory(first, newBlock));
    }
    catch (...)
    {
        allocator.deallocate(newBlock, newCapacity);
        throw;
    }
    size_t oldSize = last - first;
    if (first != 0)
        allocator.deallocate(first, end - first);
    end = newBlock + newCapacity;
    last = newBlock + oldSize;
    first = newBlock;
}
}   // namespace f4m_14260f680

// @f4 0x14260f710
namespace f4m_14260f710 {
extern "C" {
    extern void* (*DAT_1465a34b8)(unsigned long long);
    extern void (*DAT_1465a34c0)(void*);
}

namespace bnet {

class WideStringPair {
public:
    WideStringPair(WideStringPair&& o);
    ~WideStringPair();
    char pad[0x2040];
};

namespace _impl {
template <class T>
class StdAllocator : public std::allocator<T> {
public:
    StdAllocator() throw() {}
};
}
}

typedef bnet::WideStringPair WSP;
typedef bnet::_impl::StdAllocator<WSP> WSPAlloc;
typedef std::_Wrap_alloc<WSPAlloc> WSPWrap;

struct _Elem_14260f460;
void DestroyRange_14260f460(void* a, _Elem_14260f460* first, _Elem_14260f460* last);

struct Vec {
    WSP* m0;
    WSP* m1;
    WSP* m2;
};

void FUN_14260f710(Vec* v, unsigned __int64 count)
{
    WSP* p = (WSP*)DAT_1465a34b8(count * sizeof(WSP));
    std::_Nonscalar_ptr_iterator_tag tag;
    WSPWrap al;
    try {
        std::_Uninit_move(v->m0, v->m1, p, al, (WSP*)0, tag);
    } catch (...) {
        DAT_1465a34c0(p);
        throw;
    }
    WSP* last = v->m1;
    WSP* first = v->m0;
    long long n = last - first;
    if (first) {
        DestroyRange_14260f460(v, (_Elem_14260f460*)first, (_Elem_14260f460*)last);
        DAT_1465a34c0(v->m0);
    }
    v->m2 = p + count;
    v->m1 = p + n;
    v->m0 = p;
}

template WSP* std::_Uninit_move<WSP*, WSP*, WSPAlloc, WSP>(
    WSP*, WSP*, WSP*, WSPWrap&, WSP*, std::_Nonscalar_ptr_iterator_tag);
}   // namespace f4m_14260f710

// @f4 0x14260f7e0
namespace f4m_14260f7e0 {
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
}

extern void* (*DAT_1465a34b8)(unsigned long long a_size);
extern void (*DAT_1465a34c0)(void* a_ptr);

template <>
inline wchar_t* bnet::_impl::StdAllocator<wchar_t>::allocate(size_t count)
{
    return (wchar_t*)DAT_1465a34b8(count * sizeof(wchar_t));
}
template <>
inline void bnet::_impl::StdAllocator<wchar_t>::deallocate(wchar_t* ptr, size_t)
{
    DAT_1465a34c0(ptr);
}

typedef std::vector<wchar_t, bnet::_impl::StdAllocator<wchar_t> > WideVec;

void FUN_142609cc0(wchar_t* first, size_t count, std::_Wrap_alloc<bnet::_impl::StdAllocator<wchar_t> >& al, wchar_t* val,
                   std::_Nonscalar_ptr_iterator_tag tag);

typedef std::_Wrap_alloc<bnet::_impl::StdAllocator<wchar_t> > WideAlloc;

inline void UninitDefFillN(wchar_t* first, size_t count, WideAlloc& al, wchar_t* val, std::_Scalar_ptr_iterator_tag)
{
    FUN_142609cc0(first, count, al, val, std::_Nonscalar_ptr_iterator_tag());
}

wchar_t* FUN_142609df0(wchar_t* first, wchar_t* last, wchar_t* dest, WideAlloc& al, wchar_t* val,
                      std::_Nonscalar_ptr_iterator_tag tag);

inline wchar_t* _Uninit_move(wchar_t* first, wchar_t* last, wchar_t* dest, WideAlloc& al, wchar_t* val,
                             std::_Scalar_ptr_iterator_tag)
{
    return FUN_142609df0(first, last, dest, al, val, std::_Nonscalar_ptr_iterator_tag());
}

struct WideVector : WideVec
{
    void FUN_14260f7e0(size_t count);
    void FUN_142610b40(size_t _Newsize);

};


void WideVector::FUN_14260f7e0(size_t count)
{
    _Alty _Alval(this->_Getal());
    pointer _Ptr = _Alval.allocate(count);
    try
    {
        _Uninit_move(this->_Myfirst, this->_Mylast, _Ptr, _Alval, std::_Val_type(this->_Myfirst), std::_Ptr_cat(this->_Myfirst, _Ptr));
    }
    catch (...)
    {
        _Alval.deallocate(_Ptr, count);
        throw;
    }
    size_type _Size = size();
    if (this->_Myfirst != 0)
    {
        _Destroy(this->_Myfirst, this->_Mylast);
        _Alval.deallocate(this->_Myfirst, this->_Myend - this->_Myfirst);
    }
    this->_Myend = _Ptr + count;
    this->_Mylast = _Ptr + _Size;
    this->_Myfirst = _Ptr;
}
}   // namespace f4m_14260f7e0

// @f4 0x14260f870
namespace f4m_14260f870 {
// Pointer vector: make room for count more elements (std::vector::_Reserve pattern), growing by half.

void FUN_14260f680(std::vector<void*>* vec, unsigned __int64 newCapacity);

void FUN_14260f870(std::vector<void*>* vec, unsigned __int64 count)
{
    if ((unsigned __int64)(vec->_Myend - vec->_Mylast) < count)
    {
        if (vec->max_size() - vec->size() < count)
            std::_Xlength_error("vector<T> too long");
        unsigned __int64 needed = vec->size() + count;
        unsigned __int64 cap = vec->capacity();
        cap = vec->max_size() - cap / 2 < cap ? 0 : cap + cap / 2;
        if (cap < needed)
            cap = needed;
        FUN_14260f680(vec, cap);
    }
}
}   // namespace f4m_14260f870

// @f4 0x14260f900
namespace f4m_14260f900 {
// std::vector<bnet::HttpHeader<bnet::NetString<48,1,1>,bnet::NetString<4048,1,1>>,bnet::_impl::StdAllocator<bnet::HttpHeader<bnet::NetString<48,1,1>,bnet::NetString<4048,1,1>>>>::_Reserve(unsigned___int64)  // src: modding community (Buffout 4 PDB)
struct bnet_HttpHeader_bnet_NetString_48_1_1_bnet_NetString_4048_1_1_bnet_impl_StdAllocator_bnet_HttpHeader_bnet_NetString_48_1_1_bnet_NetString_4048_1_1_Vector {
    // bnet::HttpHeader<bnet::NetString<48,1,1>,bnet::NetString<4048,1,1>>,bnet::_impl::StdAllocator<bnet::HttpHeader<bnet::NetString<48,1,1>,bnet::NetString<4048,1,1>>>: 8256 bytes (from max_size()).  src: modding community (Buffout 4 PDB)
    struct Item {
        uint8_t bytes[8256];
    };

    size_t size() const { return _Mylast - _Myfirst; }
    size_t max_size() const { return (size_t)-1 / sizeof(Item); }
    size_t _Unused_capacity() const { return _Myend - _Mylast; }
    size_t capacity() const { return _Myend - _Myfirst; }

    void _Reserve(size_t count);
    // std::vector::_Grow_to  // src: modding community (Buffout 4 PDB)
    size_t FUN_14260f560(size_t count) const;
    // std::vector::_Reallocate  // src: modding community (Buffout 4 PDB)
    void FUN_14260f710(size_t count);

    Item* _Myfirst;
    Item* _Mylast;
    Item* _Myend;
};

// Makes room for count more elements, growing the block exponentially.  src: modding community (Buffout 4 PDB)
void bnet_HttpHeader_bnet_NetString_48_1_1_bnet_NetString_4048_1_1_bnet_impl_StdAllocator_bnet_HttpHeader_bnet_NetString_48_1_1_bnet_NetString_4048_1_1_Vector::_Reserve(size_t count)
{
    if (_Unused_capacity() < count) {
        if (max_size() - size() < count)
            std::_Xlength_error("vector<T> too long");
        FUN_14260f710(FUN_14260f560(size() + count));
    }
}
}   // namespace f4m_14260f900

// @f4 0x14260f9a0
namespace f4m_14260f9a0 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element_142933750 {
    char data[0x2];
};
struct Vector_142933750 {
    Element_142933750* first;
    Element_142933750* last;
    Element_142933750* end;
};
void FUN_14260f7e0(Vector_142933750* vector, size_t capacity);

// The capacity to grow to for count elements (half again, at least count).
inline size_t GrowTo_142933750(const Vector_142933750* vector, size_t count)
{
    size_t capacity = vector->end - vector->first;
    capacity = 0x7FFFFFFFFFFFFFFF - capacity / 2 < capacity ? 0 : capacity + capacity / 2;
    if (capacity < count) {
        capacity = count;
    }
    return capacity;
}

// Makes room for count more 0x2-byte elements (reallocation by FUN_14260f7e0).
void FUN_14260f9a0(Vector_142933750* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->last) < count) {
        size_t size = vector->last - vector->first;
        if (0x7FFFFFFFFFFFFFFF - size < count) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_14260f7e0(vector, GrowTo_142933750(vector, size + count));
    }
}
}   // namespace f4m_14260f9a0

// @f4 0x14260fa30
namespace f4m_14260fa30 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_14260fa30(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_14260fa30

// @f4 0x14260fa60
namespace f4m_14260fa60 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_14260fa60(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_14260fa60

// @f4 0x14260fa90
namespace f4m_14260fa90 {
extern void (*DAT_1465a34c0)(void* apMemory);
void FUN_14260f460(void* apThis, void* apFirst, void* apLast);

void FUN_14260fa90(void** apThis)
{
	if (apThis[0])
	{
		FUN_14260f460(apThis, apThis[0], apThis[1]);
		DAT_1465a34c0(apThis[0]);
		apThis[0] = 0;
		apThis[1] = 0;
		apThis[2] = 0;
	}
}
}   // namespace f4m_14260fa90

// @f4 0x14260fb20
namespace f4m_14260fb20 {
// FUN_14260fb20: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void FUN_14260fb20()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace f4m_14260fb20

// @f4 0x14260fb40
namespace f4m_14260fb40 {
// FUN_14260fb40: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void FUN_14260fb40()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace f4m_14260fb40

// @f4 0x14260fb60
namespace f4m_14260fb60 {
// FUN_14260fb60: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void FUN_14260fb60()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace f4m_14260fb60

// @f4 0x14260fc00
namespace f4m_14260fc00 {
void FUN_14260caf0(void* apThis);

void* FUN_14260fc00(void* apThis)
{
	FUN_14260caf0(apThis);
	return apThis;
}
}   // namespace f4m_14260fc00

// @f4 0x14260fc20
namespace f4m_14260fc20 {
void FUN_1425fc510(void* apThis);

void* FUN_14260fc20(void* apThis)
{
	FUN_1425fc510(apThis);
	return apThis;
}
}   // namespace f4m_14260fc20

// @f4 0x14260ff60
namespace f4m_14260ff60 {
// FUN_14260ff60: empties a container: when its range is empty FUN_14260d790 runs, otherwise the range goes to
// FUN_14260f460 and is closed; the count goes to 0 either way. The container and its items are
// private stand-ins in own words.

struct Item;

struct Container
{
    void FUN_14260ff60();
    void FUN_14260d790();
    void FUN_14260f460(Item* first, Item* last);

    Item* first;
    Item* last;
    uint8_t unknown010[0x8];
    uint64_t count;
};

void Container::FUN_14260ff60()
{
    if (first == last)
    {
        FUN_14260d790();
    }
    else
    {
        FUN_14260f460(first, last);
        last = first;
    }
    count = 0;
}
}   // namespace f4m_14260ff60

// @f4 0x14260ffd0
namespace f4m_14260ffd0 {
extern "C" {
    void FUN_14260f460(void* param1, void* param2, void* param3);
}

struct TargetObject {
    void* unk_field_0;
    void* unk_field_1;
};

void FUN_14260ffd0(TargetObject* self, void* unk_arg1) {
    void* arg_r8 = self->unk_field_1;
    void* arg_rdx = self->unk_field_0;
    
    FUN_14260f460(self, arg_rdx, arg_r8);
    
    self->unk_field_0 = self->unk_field_0; 
    
    
    
    
    self->unk_field_1 = self->unk_field_0;
}
}   // namespace f4m_14260ffd0
