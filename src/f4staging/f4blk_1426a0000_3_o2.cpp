// src/f4staging/f4blk_1426a0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <utility>
#include <new>
#include <memory>

// @f4 0x1426a3100
namespace f4m_1426a3100 {
// FUN_1426a3100: allocator construct of a (FixedString, vector) pair by move
struct FixedString_1426a9130
{
    FixedString_1426a9130(FixedString_1426a9130&& arOther);
    ~FixedString_1426a9130();
    char data[0x68];
};

struct VectorVal_1426a3100
{
    VectorVal_1426a3100() : pAlloc(0), pFirst(0), pLast(0) {}
    ~VectorVal_1426a3100();
    void* pAlloc;
    void* pFirst;
    void* pLast;
};

struct Vector_1426a3100 : VectorVal_1426a3100
{
    Vector_1426a3100(Vector_1426a3100&& arOther) : pEnd(0)
    {
        FUN_1426aae80(arOther);
    }
    void FUN_1426aae80(Vector_1426a3100& arOther); // _Assign_rv

    void* pEnd;
};

struct Pair_1426a3100
{
    Pair_1426a3100(Pair_1426a3100&& arOther) : first(std::move(arOther.first)), second(std::move(arOther.second)) {}
    FixedString_1426a9130 first;   // +0x00
    Vector_1426a3100 second;       // +0x68
};

struct Allocator_1426a3100
{
    void FUN_1426a3100(void* apUnused, Pair_1426a3100* apWhere, Pair_1426a3100&& arValue);
};

void Allocator_1426a3100::FUN_1426a3100(void* apUnused, Pair_1426a3100* apWhere, Pair_1426a3100&& arValue)
{
    ::new ((void*)apWhere) Pair_1426a3100(std::move(arValue));
}
}   // namespace f4m_1426a3100

// @f4 0x1426a3180
namespace f4m_1426a3180 {
// The element type; its constructor from another element is FUN_1426a98b0.
struct Element_1426a3180;

Element_1426a3180* FUN_1426a98b0(Element_1426a3180* a_this, Element_1426a3180& a_source);

struct Element_1426a3180
{
    void* m_unk00;

    Element_1426a3180(Element_1426a3180&& a_source) { FUN_1426a98b0(this, a_source); }
};

// The element's allocator (stateless, without a construct member of its own).
struct ElementAllocator_1426a3180
{
};

// std::_Alloc_construct's default path for an allocator without construct: a placement new of the element at
// a_where from a_value (nothing when a_where is null). The tag and the allocator are not used.
void FUN_1426a3180(std::_Wrap_int, ElementAllocator_1426a3180&, Element_1426a3180* a_where, Element_1426a3180&& a_value)
{
    ::new (static_cast<void*>(a_where)) Element_1426a3180(std::forward<Element_1426a3180>(a_value));
}
}   // namespace f4m_1426a3180

// @f4 0x1426a31b0
namespace f4m_1426a31b0 {
// The element type; its constructor from another element is FUN_1426a9840.
struct Element_1426a31b0;

Element_1426a31b0* FUN_1426a9840(Element_1426a31b0* a_this, Element_1426a31b0& a_source);

struct Element_1426a31b0
{
    void* m_unk00;

    Element_1426a31b0(Element_1426a31b0&& a_source) { FUN_1426a9840(this, a_source); }
};

// The element's allocator (stateless, without a construct member of its own).
struct ElementAllocator_1426a31b0
{
};

// std::_Alloc_construct's default path for an allocator without construct: a placement new of the element at
// a_where from a_value (nothing when a_where is null). The tag and the allocator are not used.
void FUN_1426a31b0(std::_Wrap_int, ElementAllocator_1426a31b0&, Element_1426a31b0* a_where, Element_1426a31b0&& a_value)
{
    ::new (static_cast<void*>(a_where)) Element_1426a31b0(std::forward<Element_1426a31b0>(a_value));
}
}   // namespace f4m_1426a31b0

// @f4 0x1426a31f0
namespace f4m_1426a31f0 {
struct Base_FUN_1426a9130
{
    Base_FUN_1426a9130(const Base_FUN_1426a9130& src);
    ~Base_FUN_1426a9130();
    char data[0x68];
};

struct Member_1426a31f0;
void FUN_1426a8e00(Member_1426a31f0* self, const Member_1426a31f0& src);

struct Member_1426a31f0
{
    char data[0x80];
};

struct Elem_1426a31f0 : Base_FUN_1426a9130
{
    Elem_1426a31f0(const Elem_1426a31f0& src) : Base_FUN_1426a9130(src), a68(src.a68)
    {
        Member_1426a31f0* d = &m70;
        const Member_1426a31f0* s = &src.m70;
        FUN_1426a8e00(d, *s);
    }

    int a68;
    char pad6c[4];
    Member_1426a31f0 m70;
};

struct Allocator_1426a31f0
{
    void FUN_1426a31f0(void* unused, Elem_1426a31f0* where, const Elem_1426a31f0& src);
};

void Allocator_1426a31f0::FUN_1426a31f0(void* unused, Elem_1426a31f0* where, const Elem_1426a31f0& src)
{
    new ((void*)where) Elem_1426a31f0(src);
}
}   // namespace f4m_1426a31f0

// @f4 0x1426a3250
namespace f4m_1426a3250 {
// FUN_1426a3250: placement copy-constructs an object into storage the caller
// provides. The copy constructor is out of line at 0x14268f600.
struct _FUN_14268f600
{
    int unk00;

    _FUN_14268f600(const _FUN_14268f600& src);
};

void FUN_1426a3250(void* unused, void* unused2, _FUN_14268f600* dest, const _FUN_14268f600* src)
{
    new (dest) _FUN_14268f600(*src);
}
}   // namespace f4m_1426a3250

// @f4 0x1426a3290
namespace f4m_1426a3290 {
// A bnet fixed-buffer string; its move constructor is FUN_1426a90a0.
struct FixedString_1426a1df0;

FixedString_1426a1df0* FUN_1426a90a0(FixedString_1426a1df0* a_this, FixedString_1426a1df0& a_source);

struct FixedString_1426a1df0 {
    char* m_begin;
    char* m_end;
    char* m_capacityEnd;
    uint64_t m_size;
    char m_buffer;

    FixedString_1426a1df0(FixedString_1426a1df0&& a_source) { FUN_1426a90a0(this, a_source); }
};

// The string's allocator (stateless, without a construct member of its own).
struct StringAllocator_1426a3290
{
};

// std::_Alloc_construct's default path for an allocator without construct: a placement new of the string at
// a_where, moved from a_value (nothing when a_where is null). The tag and the allocator are not used.
void FUN_1426a3290(std::_Wrap_int, StringAllocator_1426a3290&, FixedString_1426a1df0* a_where, FixedString_1426a1df0&& a_value)
{
    ::new (static_cast<void*>(a_where)) FixedString_1426a1df0(std::forward<FixedString_1426a1df0>(a_value));
}
}   // namespace f4m_1426a3290

// @f4 0x1426a32e0
namespace f4m_1426a32e0 {
// The element type; its constructor from another element is FUN_1426a9a50.
struct Element_1426a32e0;

Element_1426a32e0* FUN_1426a9a50(Element_1426a32e0* a_this, Element_1426a32e0& a_source);

struct Element_1426a32e0
{
    void* m_unk00;

    Element_1426a32e0(Element_1426a32e0&& a_source) { FUN_1426a9a50(this, a_source); }
};

// The element's allocator (stateless, without a construct member of its own).
struct ElementAllocator_1426a32e0
{
};

// std::_Alloc_construct's default path for an allocator without construct: a placement new of the element at
// a_where from a_value (nothing when a_where is null). The tag and the allocator are not used.
void FUN_1426a32e0(std::_Wrap_int, ElementAllocator_1426a32e0&, Element_1426a32e0* a_where, Element_1426a32e0&& a_value)
{
    ::new (static_cast<void*>(a_where)) Element_1426a32e0(std::forward<Element_1426a32e0>(a_value));
}
}   // namespace f4m_1426a32e0

// @f4 0x1426a3320
namespace f4m_1426a3320 {
// The element type; its constructor from another element is FUN_1426a9c30.
struct Element_1426a3320;

Element_1426a3320* FUN_1426a9c30(Element_1426a3320* a_this, Element_1426a3320& a_source);

struct Element_1426a3320
{
    void* m_unk00;

    Element_1426a3320(Element_1426a3320&& a_source) { FUN_1426a9c30(this, a_source); }
};

// The element's allocator (stateless, without a construct member of its own).
struct ElementAllocator_1426a3320
{
};

// std::_Alloc_construct's default path for an allocator without construct: a placement new of the element at
// a_where from a_value (nothing when a_where is null). The tag and the allocator are not used.
void FUN_1426a3320(std::_Wrap_int, ElementAllocator_1426a3320&, Element_1426a3320* a_where, Element_1426a3320&& a_value)
{
    ::new (static_cast<void*>(a_where)) Element_1426a3320(std::forward<Element_1426a3320>(a_value));
}
}   // namespace f4m_1426a3320

// @f4 0x1426a3360
namespace f4m_1426a3360 {
// src: placeholder name FUN_1426a3360 (no PDB entry for this address)
// Construct one element in place (placement new, so the slot is null-tested).
void FUN_1426aa010(void *dst, void *src);

struct Element {
	Element(Element &other) { FUN_1426aa010(this, &other); }
};

void FUN_1426a3360(void *allocator, void *unused, Element *ptr, Element *value)
{
	::new (static_cast<void *>(ptr)) Element(*value);
}
}   // namespace f4m_1426a3360

// @f4 0x1426a33a0
namespace f4m_1426a33a0 {
// src: placeholder name FUN_1426a33a0 (no PDB entry for this address)
// Construct one element in place (placement new, so the slot is null-tested).
void FUN_1426aa150(void *dst, void *src);

struct Element {
	Element(Element &other) { FUN_1426aa150(this, &other); }
};

void FUN_1426a33a0(void *allocator, void *unused, Element *ptr, Element *value)
{
	::new (static_cast<void *>(ptr)) Element(*value);
}
}   // namespace f4m_1426a33a0

// @f4 0x1426a33d0
namespace f4m_1426a33d0 {
// src: reasoned - VC11 std::vector<bnet::_impl::element (48 bytes)>::_Insert(where, first, last, forward_iterator_tag)
struct FixedString64 { char data[48]; };  // src: reasoned (element stride 48)
struct FixedStringAlloc { };              // src: reasoned (stateless StdAllocator)
struct NonscalarPtrTag { };               // src: reasoned
inline NonscalarPtrTag PtrCat(FixedString64*&, FixedString64*&) { NonscalarPtrTag cat; return cat; }  // src: reasoned (VC11 _Ptr_cat)
inline FixedString64* ValType(FixedString64*) { return 0; }  // src: reasoned (VC11 _Val_type)
struct FixedStringIter { FixedString64* ptr; };  // src: reasoned (vector iterator)
struct FixedStringVector { FixedString64* first; FixedString64* last; FixedString64* end; };
extern void* (*DAT_1465a34b8)(size_t);
extern void (*DAT_1465a34c0)(void*);

size_t FUN_14263c0a0(FixedStringVector* self, size_t count);
FixedString64* FUN_14263af20(FixedString64* first, FixedString64* last, FixedString64* dest, FixedStringAlloc& al, FixedString64* valType, NonscalarPtrTag tag);
FixedString64* FUN_1426a62e0(FixedStringIter first, FixedStringIter last, FixedString64* dest, FixedStringAlloc& al, NonscalarPtrTag tag);
void FUN_1426a80b0(FixedString64* first, FixedString64* mid, FixedString64* last);
void FUN_142597d30(FixedStringVector* self, FixedString64* first, FixedString64* last);
namespace std { __declspec(noreturn) __declspec(dllimport) void __cdecl _Xlength_error(const char*); }

void FUN_1426a33d0(FixedStringVector* self, FixedStringIter where, FixedStringIter first, FixedStringIter last)
{
  size_t count = last.ptr - first.ptr;
  if (count == 0)
    ;
  else if ((size_t)(self->end - self->last) < count)
  {
    if (0x555555555555555ull - (size_t)(self->last - self->first) < count)
      std::_Xlength_error("vector<T> too long");
    size_t capacity = FUN_14263c0a0(self, (size_t)(self->last - self->first) + count);
    FixedString64* newvec = (FixedString64*)DAT_1465a34b8(capacity * sizeof(FixedString64));
    FixedString64* ptr = newvec;
    try
    {
      FixedStringAlloc al;
      ptr = FUN_14263af20(self->first, where.ptr, newvec, al, ValType(self->first), PtrCat(self->first, newvec));
      ptr = FUN_1426a62e0(first, last, ptr, al, PtrCat(first.ptr, ptr));
      FUN_14263af20(where.ptr, self->last, ptr, al, ValType(where.ptr), PtrCat(where.ptr, ptr));
    }
    catch (...)
    {
      FUN_142597d30(self, newvec, ptr);
      DAT_1465a34c0(newvec);
      throw;
    }
    count += self->last - self->first;
    if (self->first != 0)
    {
      FUN_142597d30(self, self->first, self->last);
      DAT_1465a34c0(self->first);
    }
    self->end = newvec + capacity;
    self->last = newvec + count;
    self->first = newvec;
  }
  else
  {
    FixedStringAlloc al;
    FUN_1426a62e0(first, last, self->last, al, PtrCat(first.ptr, self->last));
    FUN_1426a80b0(where.ptr, self->last, self->last + count);
    self->last += count;
  }
}
}   // namespace f4m_1426a33d0

// @f4 0x1426a35f0
namespace f4m_1426a35f0 {
// src: reasoned - VC11 std::vector<bnet::_impl::FixedString<64,1,1,StdAllocator<char>>>::_Insert(where, first, last, forward_iterator_tag)
struct FixedString64 { char data[96]; };  // src: reasoned (element stride 96)
struct FixedStringAlloc { };              // src: reasoned (stateless StdAllocator)
struct NonscalarPtrTag { };               // src: reasoned
inline NonscalarPtrTag PtrCat(FixedString64*&, FixedString64*&) { NonscalarPtrTag cat; return cat; }  // src: reasoned (VC11 _Ptr_cat)
inline FixedString64* ValType(FixedString64*) { return 0; }  // src: reasoned (VC11 _Val_type)
struct FixedStringIter { FixedString64* ptr; };  // src: reasoned (vector iterator)
struct FixedStringVector { FixedString64* first; FixedString64* last; FixedString64* end; };
extern void* (*DAT_1465a34b8)(size_t);
extern void (*DAT_1465a34c0)(void*);

size_t FUN_142598660(FixedStringVector* self, size_t count);
FixedString64* FUN_14258a7e0(FixedString64* first, FixedString64* last, FixedString64* dest, FixedStringAlloc& al, FixedString64* valType, NonscalarPtrTag tag);
FixedString64* FUN_1426a6360(FixedStringIter first, FixedStringIter last, FixedString64* dest, FixedStringAlloc& al, NonscalarPtrTag tag);
void FUN_1426a8120(FixedString64* first, FixedString64* mid, FixedString64* last);
void FUN_142597e10(FixedStringVector* self, FixedString64* first, FixedString64* last);
namespace std { __declspec(noreturn) __declspec(dllimport) void __cdecl _Xlength_error(const char*); }

void FUN_1426a35f0(FixedStringVector* self, FixedStringIter where, FixedStringIter first, FixedStringIter last)
{
  size_t count = last.ptr - first.ptr;
  if (count == 0)
    ;
  else if ((size_t)(self->end - self->last) < count)
  {
    if (0x2aaaaaaaaaaaaaaull - (size_t)(self->last - self->first) < count)
      std::_Xlength_error("vector<T> too long");
    size_t capacity = FUN_142598660(self, (size_t)(self->last - self->first) + count);
    FixedString64* newvec = (FixedString64*)DAT_1465a34b8(capacity * sizeof(FixedString64));
    FixedString64* ptr = newvec;
    try
    {
      FixedStringAlloc al;
      ptr = FUN_14258a7e0(self->first, where.ptr, newvec, al, ValType(self->first), PtrCat(self->first, newvec));
      ptr = FUN_1426a6360(first, last, ptr, al, PtrCat(first.ptr, ptr));
      FUN_14258a7e0(where.ptr, self->last, ptr, al, ValType(where.ptr), PtrCat(where.ptr, ptr));
    }
    catch (...)
    {
      FUN_142597e10(self, newvec, ptr);
      DAT_1465a34c0(newvec);
      throw;
    }
    count += self->last - self->first;
    if (self->first != 0)
    {
      FUN_142597e10(self, self->first, self->last);
      DAT_1465a34c0(self->first);
    }
    self->end = newvec + capacity;
    self->last = newvec + count;
    self->first = newvec;
  }
  else
  {
    FixedStringAlloc al;
    FUN_1426a6360(first, last, self->last, al, PtrCat(first.ptr, self->last));
    FUN_1426a8120(where.ptr, self->last, self->last + count);
    self->last += count;
  }
}
}   // namespace f4m_1426a35f0

// @f4 0x1426a3810
namespace f4m_1426a3810 {
// src: reasoned - VC11 std::vector<bnet::_impl::FixedString<128,1,1,StdAllocator<char>>>::_Insert(where, first, last, forward_iterator_tag)
struct FixedString64 { char data[160]; };  // src: reasoned (element stride 160)
struct FixedStringAlloc { };              // src: reasoned (stateless StdAllocator)
struct NonscalarPtrTag { };               // src: reasoned
inline NonscalarPtrTag PtrCat(FixedString64*&, FixedString64*&) { NonscalarPtrTag cat; return cat; }  // src: reasoned (VC11 _Ptr_cat)
inline FixedString64* ValType(FixedString64*) { return 0; }  // src: reasoned (VC11 _Val_type)
struct FixedStringIter { FixedString64* ptr; };  // src: reasoned (vector iterator)
struct FixedStringVector { FixedString64* first; FixedString64* last; FixedString64* end; };
extern void* (*DAT_1465a34b8)(size_t);
extern void (*DAT_1465a34c0)(void*);

size_t FUN_1426365b0(FixedStringVector* self, size_t count);
FixedString64* FUN_142635470(FixedString64* first, FixedString64* last, FixedString64* dest, FixedStringAlloc& al, FixedString64* valType, NonscalarPtrTag tag);
FixedString64* FUN_1426a63e0(FixedStringIter first, FixedStringIter last, FixedString64* dest, FixedStringAlloc& al, NonscalarPtrTag tag);
void FUN_1426a8190(FixedString64* first, FixedString64* mid, FixedString64* last);
void FUN_142597e80(FixedStringVector* self, FixedString64* first, FixedString64* last);
namespace std { __declspec(noreturn) __declspec(dllimport) void __cdecl _Xlength_error(const char*); }

void FUN_1426a3810(FixedStringVector* self, FixedStringIter where, FixedStringIter first, FixedStringIter last)
{
  size_t count = last.ptr - first.ptr;
  if (count == 0)
    ;
  else if ((size_t)(self->end - self->last) < count)
  {
    if (0x199999999999999ull - (size_t)(self->last - self->first) < count)
      std::_Xlength_error("vector<T> too long");
    size_t capacity = FUN_1426365b0(self, (size_t)(self->last - self->first) + count);
    FixedString64* newvec = (FixedString64*)DAT_1465a34b8(capacity * sizeof(FixedString64));
    FixedString64* ptr = newvec;
    try
    {
      FixedStringAlloc al;
      ptr = FUN_142635470(self->first, where.ptr, newvec, al, ValType(self->first), PtrCat(self->first, newvec));
      ptr = FUN_1426a63e0(first, last, ptr, al, PtrCat(first.ptr, ptr));
      FUN_142635470(where.ptr, self->last, ptr, al, ValType(where.ptr), PtrCat(where.ptr, ptr));
    }
    catch (...)
    {
      FUN_142597e80(self, newvec, ptr);
      DAT_1465a34c0(newvec);
      throw;
    }
    count += self->last - self->first;
    if (self->first != 0)
    {
      FUN_142597e80(self, self->first, self->last);
      DAT_1465a34c0(self->first);
    }
    self->end = newvec + capacity;
    self->last = newvec + count;
    self->first = newvec;
  }
  else
  {
    FixedStringAlloc al;
    FUN_1426a63e0(first, last, self->last, al, PtrCat(first.ptr, self->last));
    FUN_1426a8190(where.ptr, self->last, self->last + count);
    self->last += count;
  }
}
}   // namespace f4m_1426a3810

// @f4 0x1426a3a30
namespace f4m_1426a3a30 {
// src: reasoned - VC11 std::vector<bnet::_impl::element (1264 bytes)>::_Insert(where, first, last, forward_iterator_tag)
struct FixedString64 { char data[1264]; };  // src: reasoned (element stride 1264)
struct FixedStringAlloc { };              // src: reasoned (stateless StdAllocator)
struct NonscalarPtrTag { };               // src: reasoned
inline NonscalarPtrTag PtrCat(FixedString64*&, FixedString64*&) { NonscalarPtrTag cat; return cat; }  // src: reasoned (VC11 _Ptr_cat)
inline FixedString64* ValType(FixedString64*) { return 0; }  // src: reasoned (VC11 _Val_type)
struct FixedStringIter { FixedString64* ptr; };  // src: reasoned (vector iterator)
struct FixedStringVector { FixedString64* first; FixedString64* last; FixedString64* end; };
extern void* (*DAT_1465a34b8)(size_t);
extern void (*DAT_1465a34c0)(void*);

size_t FUN_1426b1100(FixedStringVector* self, size_t count);
FixedString64* FUN_1426a6770(FixedString64* first, FixedString64* last, FixedString64* dest, FixedStringAlloc& al, FixedString64* valType, NonscalarPtrTag tag);
FixedString64* FUN_1426a6460(FixedStringIter first, FixedStringIter last, FixedString64* dest, FixedStringAlloc& al, NonscalarPtrTag tag);
void FUN_1426a8200(FixedString64* first, FixedString64* mid, FixedString64* last);
void FUN_142621120(FixedString64* first, FixedString64* last, FixedStringAlloc& al, NonscalarPtrTag tag);
namespace std { __declspec(noreturn) __declspec(dllimport) void __cdecl _Xlength_error(const char*); }

void FUN_1426a3a30(FixedStringVector* self, FixedStringIter where, FixedStringIter first, FixedStringIter last)
{
  size_t count = last.ptr - first.ptr;
  if (count == 0)
    ;
  else if ((size_t)(self->end - self->last) < count)
  {
    if (0x33d91d2a2067b2ull - (size_t)(self->last - self->first) < count)
      std::_Xlength_error("vector<T> too long");
    size_t capacity = FUN_1426b1100(self, (size_t)(self->last - self->first) + count);
    FixedString64* newvec = (FixedString64*)DAT_1465a34b8(capacity * sizeof(FixedString64));
    FixedString64* ptr = newvec;
    FixedStringAlloc al;
    try
    {
      ptr = FUN_1426a6770(self->first, where.ptr, newvec, al, ValType(self->first), PtrCat(self->first, newvec));
      ptr = FUN_1426a6460(first, last, ptr, al, PtrCat(first.ptr, ptr));
      FUN_1426a6770(where.ptr, self->last, ptr, al, ValType(where.ptr), PtrCat(where.ptr, ptr));
    }
    catch (...)
    {
      FUN_142621120(newvec, ptr, al, PtrCat(newvec, ptr));
      DAT_1465a34c0(newvec);
      throw;
    }
    count += self->last - self->first;
    if (self->first != 0)
    {
      FUN_142621120(self->first, self->last, al, PtrCat(self->first, self->last));
      DAT_1465a34c0(self->first);
    }
    self->end = newvec + capacity;
    self->last = newvec + count;
    self->first = newvec;
  }
  else
  {
    FixedStringAlloc al;
    FUN_1426a6460(first, last, self->last, al, PtrCat(first.ptr, self->last));
    FUN_1426a8200(where.ptr, self->last, self->last + count);
    self->last += count;
  }
}
}   // namespace f4m_1426a3a30

// @f4 0x1426a3c50
namespace f4m_1426a3c50 {
// src: reasoned - VC11 std::vector<bnet::_impl::element (376 bytes)>::_Insert(where, first, last, forward_iterator_tag)
struct FixedString64 { char data[376]; };  // src: reasoned (element stride 376)
struct FixedStringAlloc { };              // src: reasoned (stateless StdAllocator)
struct NonscalarPtrTag { };               // src: reasoned
inline NonscalarPtrTag PtrCat(FixedString64*&, FixedString64*&) { NonscalarPtrTag cat; return cat; }  // src: reasoned (VC11 _Ptr_cat)
inline FixedString64* ValType(FixedString64*) { return 0; }  // src: reasoned (VC11 _Val_type)
struct FixedStringIter { FixedString64* ptr; };  // src: reasoned (vector iterator)
struct FixedStringVector { FixedString64* first; FixedString64* last; FixedString64* end; };
extern void* (*DAT_1465a34b8)(size_t);
extern void (*DAT_1465a34c0)(void*);

size_t FUN_1426b1160(FixedStringVector* self, size_t count);
FixedString64* FUN_1426a6810(FixedString64* first, FixedString64* last, FixedString64* dest, FixedStringAlloc& al, FixedString64* valType, NonscalarPtrTag tag);
FixedString64* FUN_1426a6500(FixedStringIter first, FixedStringIter last, FixedString64* dest, FixedStringAlloc& al, NonscalarPtrTag tag);
void FUN_1426a8270(FixedString64* first, FixedString64* mid, FixedString64* last);
void FUN_142623e20(FixedStringVector* self, FixedString64* first, FixedString64* last);
namespace std { __declspec(noreturn) __declspec(dllimport) void __cdecl _Xlength_error(const char*); }

void FUN_1426a3c50(FixedStringVector* self, FixedStringIter where, FixedStringIter first, FixedStringIter last)
{
  size_t count = last.ptr - first.ptr;
  if (count == 0)
    ;
  else if ((size_t)(self->end - self->last) < count)
  {
    if (0xae4c415c9882b9ull - (size_t)(self->last - self->first) < count)
      std::_Xlength_error("vector<T> too long");
    size_t capacity = FUN_1426b1160(self, (size_t)(self->last - self->first) + count);
    FixedString64* newvec = (FixedString64*)DAT_1465a34b8(capacity * sizeof(FixedString64));
    FixedString64* ptr = newvec;
    try
    {
      FixedStringAlloc al;
      ptr = FUN_1426a6810(self->first, where.ptr, newvec, al, ValType(self->first), PtrCat(self->first, newvec));
      ptr = FUN_1426a6500(first, last, ptr, al, PtrCat(first.ptr, ptr));
      FUN_1426a6810(where.ptr, self->last, ptr, al, ValType(where.ptr), PtrCat(where.ptr, ptr));
    }
    catch (...)
    {
      FUN_142623e20(self, newvec, ptr);
      DAT_1465a34c0(newvec);
      throw;
    }
    count += self->last - self->first;
    if (self->first != 0)
    {
      FUN_142623e20(self, self->first, self->last);
      DAT_1465a34c0(self->first);
    }
    self->end = newvec + capacity;
    self->last = newvec + count;
    self->first = newvec;
  }
  else
  {
    FixedStringAlloc al;
    FUN_1426a6500(first, last, self->last, al, PtrCat(first.ptr, self->last));
    FUN_1426a8270(where.ptr, self->last, self->last + count);
    self->last += count;
  }
}
}   // namespace f4m_1426a3c50

// @f4 0x1426a3e70
namespace f4m_1426a3e70 {
// src: reasoned - VC11 std::vector<bnet::_impl::element (448 bytes)>::_Insert(where, first, last, forward_iterator_tag)
struct FixedString64 { char data[448]; };  // src: reasoned (element stride 448)
struct FixedStringAlloc { };              // src: reasoned (stateless StdAllocator)
struct NonscalarPtrTag { };               // src: reasoned
inline NonscalarPtrTag PtrCat(FixedString64*&, FixedString64*&) { NonscalarPtrTag cat; return cat; }  // src: reasoned (VC11 _Ptr_cat)
inline FixedString64* ValType(FixedString64*) { return 0; }  // src: reasoned (VC11 _Val_type)
struct FixedStringIter { FixedString64* ptr; };  // src: reasoned (vector iterator)
struct FixedStringVector { FixedString64* first; FixedString64* last; FixedString64* end; };
extern void* (*DAT_1465a34b8)(size_t);
extern void (*DAT_1465a34c0)(void*);

size_t FUN_1426b11c0(FixedStringVector* self, size_t count);
FixedString64* FUN_1426a68c0(FixedString64* first, FixedString64* last, FixedString64* dest, FixedStringAlloc& al, FixedString64* valType, NonscalarPtrTag tag);
FixedString64* FUN_1426a65c0(FixedStringIter first, FixedStringIter last, FixedString64* dest, FixedStringAlloc& al, NonscalarPtrTag tag);
void FUN_1426a82e0(FixedString64* first, FixedString64* mid, FixedString64* last);
void FUN_142623e80(FixedStringVector* self, FixedString64* first, FixedString64* last);
namespace std { __declspec(noreturn) __declspec(dllimport) void __cdecl _Xlength_error(const char*); }

void FUN_1426a3e70(FixedStringVector* self, FixedStringIter where, FixedStringIter first, FixedStringIter last)
{
  size_t count = last.ptr - first.ptr;
  if (count == 0)
    ;
  else if ((size_t)(self->end - self->last) < count)
  {
    if (0x92492492492492ull - (size_t)(self->last - self->first) < count)
      std::_Xlength_error("vector<T> too long");
    size_t capacity = FUN_1426b11c0(self, (size_t)(self->last - self->first) + count);
    FixedString64* newvec = (FixedString64*)DAT_1465a34b8(capacity * sizeof(FixedString64));
    FixedString64* ptr = newvec;
    try
    {
      FixedStringAlloc al;
      ptr = FUN_1426a68c0(self->first, where.ptr, newvec, al, ValType(self->first), PtrCat(self->first, newvec));
      ptr = FUN_1426a65c0(first, last, ptr, al, PtrCat(first.ptr, ptr));
      FUN_1426a68c0(where.ptr, self->last, ptr, al, ValType(where.ptr), PtrCat(where.ptr, ptr));
    }
    catch (...)
    {
      FUN_142623e80(self, newvec, ptr);
      DAT_1465a34c0(newvec);
      throw;
    }
    count += self->last - self->first;
    if (self->first != 0)
    {
      FUN_142623e80(self, self->first, self->last);
      DAT_1465a34c0(self->first);
    }
    self->end = newvec + capacity;
    self->last = newvec + count;
    self->first = newvec;
  }
  else
  {
    FixedStringAlloc al;
    FUN_1426a65c0(first, last, self->last, al, PtrCat(first.ptr, self->last));
    FUN_1426a82e0(where.ptr, self->last, self->last + count);
    self->last += count;
  }
}
}   // namespace f4m_1426a3e70
