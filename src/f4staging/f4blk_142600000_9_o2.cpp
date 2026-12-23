// src/f4staging/f4blk_142600000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <algorithm>
#include <cstring>
#include <cstdint>
#include <string.h>
#include <memory>

// @f4 0x142609020
namespace f4m_142609020 {
extern "C" { extern void* const DAT_1465a34b8; }
namespace FUN_14260b5f0 {
struct Obj { Obj(void*, void*, void*, void*, unsigned, void*, void*, void*); };
}
void* FUN_142609020(void* a1, void* a2, void* a3, void* a4,
                    void* a5, void* a6, void* a7, void* a8)
{
    void* mem = ((void* (*)(unsigned long long))DAT_1465a34b8)(0x23628);
    return ::new (mem) FUN_14260b5f0::Obj(a1, *(void**)a2, *(void**)a3, *(void**)a4,
            *(unsigned*)a5, *(void**)a6, *(void**)a7, a8);
}
}   // namespace f4m_142609020

// @f4 0x142609100
namespace f4m_142609100 {
extern void (*DAT_1465a34c0)(void* memory);

// A begin/end/capacity buffer.
struct Buffer
{
    void* begin;
    void* end;
    void* capacityEnd;

    void Release()
    {
        if (begin) {
            DAT_1465a34c0(begin);
            begin = 0;
            end = 0;
            capacityEnd = 0;
        }
    }
};

// Two buffers, at 0x00 and 0x80.
struct BufferPair
{
    Buffer first;
    uint8_t unk18[0x68];
    Buffer second;  // 0x80
};

// Frees both buffers.
void FUN_142609100(BufferPair* pair)
{
    if (pair) {
        pair->second.Release();
        pair->first.Release();
    }
}
}   // namespace f4m_142609100

// @f4 0x1426091b0
namespace f4m_1426091b0 {
void* operator new(size_t, void* p) throw() { return p; }
void operator delete(void*, void*) throw();

namespace bnet {

struct FixedStringW48
{
    uint64_t data[16];

    FixedStringW48(FixedStringW48&& source);
    ~FixedStringW48();
};

struct FixedStringW4048
{
    uint64_t data[16];

    FixedStringW4048(FixedStringW4048&& source);
    ~FixedStringW4048();
};

}

struct FieldA_1426091b0
{
    bnet::FixedStringW48 str;

    FieldA_1426091b0(FieldA_1426091b0&& source)
        : str(static_cast<bnet::FixedStringW48&&>(source.str))
    {
    }
};

struct FieldB_1426091b0
{
    bnet::FixedStringW4048 str;

    FieldB_1426091b0(FieldB_1426091b0&& source)
        : str(static_cast<bnet::FixedStringW4048&&>(source.str))
    {
    }
};

struct Object_1426091b0
{
    FieldA_1426091b0 fieldA;
    FieldB_1426091b0 fieldB;

    Object_1426091b0(Object_1426091b0&& source)
        : fieldA(static_cast<FieldA_1426091b0&&>(source.fieldA)),
          fieldB(static_cast<FieldB_1426091b0&&>(source.fieldB))
    {
    }
};

// src: PDB 1.10.155 bnet::_impl::Memory::PlacementNew<bnet::HttpHeader<...>, bnet::HttpHeader<...>>
Object_1426091b0* FUN_1426091b0(Object_1426091b0* destination, Object_1426091b0* source)
{
    return new (destination) Object_1426091b0(static_cast<Object_1426091b0&&>(*source));
}
}   // namespace f4m_1426091b0

// @f4 0x142609230
namespace f4m_142609230 {
// src: inferred from the pointer and deleter layout, the rollback helper,
// and the PC_PDB_2019 UniquePtr::StaticCast family. Payload type unknown.

namespace OwnerTransfer_142609230 {
struct Payload;
typedef void (*Deleter)(Payload*);

class Owner {
    Payload* m_ptr;
    Deleter m_deleter;
    Owner(const Owner&);
    Owner& operator=(const Owner&);
public:
    Owner() : m_ptr(nullptr), m_deleter(nullptr) {}
    Owner(Owner&& other) : m_ptr(other.Release()), m_deleter(other.m_deleter) {
        other.m_deleter = nullptr;
    }
    ~Owner() {
        if (m_deleter) m_deleter(m_ptr);
        m_ptr = nullptr;
    }
    Payload* Release() {
        Payload* p = m_ptr;
        m_ptr = nullptr;
        return p;
    }
    void Reset(Payload* p, Deleter d) {
        if (m_deleter) m_deleter(m_ptr);
        m_ptr = p;
        m_deleter = d;
    }
};
static_assert(sizeof(Owner) == 16, "ownership pair");
}
using namespace OwnerTransfer_142609230;

Owner FUN_142609230(Owner&& source, Deleter newDeleter) {
    Payload* object = source.Release();
    Owner result;
    result.Reset(object, newDeleter);
    return result;
}
}   // namespace f4m_142609230

// @f4 0x142609260
namespace f4m_142609260 {
extern const char DAT_142587520[];
void FUN_142609230(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* FUN_142609260(void* self, void* input, const void*, uintptr_t key)
{
    FUN_142609230(self, input, DAT_142587520, key, 0);
    return self;
}
}   // namespace f4m_142609260

// @f4 0x142609290
namespace f4m_142609290 {
// src: reasoned bnet::UniquePtr::StaticCast twin (no PDB entry for this address)

namespace bnet {

class TargetObject;

template <class T>
struct UniquePtr {
    typedef void (*Deleter)(T*);

    UniquePtr() : m_ptr(0), m_deleter(0) {}

    UniquePtr(T* ptr, Deleter deleter) : m_ptr(ptr), m_deleter(deleter) {}

    UniquePtr(UniquePtr&& other) : m_ptr(other.m_ptr), m_deleter(other.m_deleter) {
        other.m_ptr = 0;
        other.m_deleter = 0;
    }

    ~UniquePtr() {
        Reset();
    }

    void Reset() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }

    T* Release() {
        T* ptr = m_ptr;
        m_ptr = 0;
        return ptr;
    }

    void Swap(UniquePtr& other) {
        T* tmpPtr = m_ptr;
        m_ptr = other.m_ptr;
        other.m_ptr = tmpPtr;
        Deleter tmpDel = m_deleter;
        m_deleter = other.m_deleter;
        other.m_deleter = tmpDel;
    }

    T* m_ptr;
    Deleter m_deleter;
};

} // namespace bnet

bnet::UniquePtr<bnet::TargetObject> FUN_142609290(
    bnet::UniquePtr<bnet::TargetObject>&& ptr,
    void (*newDeleter)(bnet::TargetObject*))
{
    bnet::UniquePtr<bnet::TargetObject> tmp(ptr.Release(), newDeleter);
    bnet::UniquePtr<bnet::TargetObject> result;
    result.Swap(tmp);
    return result;
}
}   // namespace f4m_142609290

// @f4 0x1426092c0
namespace f4m_1426092c0 {
struct Request1426092c0;
// The completion callback.
void FUN_142587520(void* result);
// Base constructor: (request, name, callback, context, flags).
void FUN_142609290(Request1426092c0* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request1426092c0 {
    Request1426092c0* FUN_1426092c0(void* name, void* unused, void* context);
};

// Constructor: the base request with FUN_142587520 as its callback.
Request1426092c0* Request1426092c0::FUN_1426092c0(void* name, void* unused, void* context)
{
    FUN_142609290(this, name, FUN_142587520, context, 0);
    return this;
}
}   // namespace f4m_1426092c0

// @f4 0x1426092f0
namespace f4m_1426092f0 {
// src: inferred from the pointer and deleter layout, the rollback helper,
// and the PC_PDB_2019 UniquePtr::StaticCast family. Payload type unknown.

namespace OwnerTransfer_1426092f0 {
struct Payload;
typedef void (*Deleter)(Payload*);

class Owner {
    Payload* m_ptr;
    Deleter m_deleter;
    Owner(const Owner&);
    Owner& operator=(const Owner&);
public:
    Owner() : m_ptr(nullptr), m_deleter(nullptr) {}
    Owner(Owner&& other) : m_ptr(other.Release()), m_deleter(other.m_deleter) {
        other.m_deleter = nullptr;
    }
    ~Owner() {
        if (m_deleter) m_deleter(m_ptr);
        m_ptr = nullptr;
    }
    Payload* Release() {
        Payload* p = m_ptr;
        m_ptr = nullptr;
        return p;
    }
    void Reset(Payload* p, Deleter d) {
        if (m_deleter) m_deleter(m_ptr);
        m_ptr = p;
        m_deleter = d;
    }
};
static_assert(sizeof(Owner) == 16, "ownership pair");
}
using namespace OwnerTransfer_1426092f0;

Owner FUN_1426092f0(Owner&& source, Deleter newDeleter) {
    Payload* object = source.Release();
    Owner result;
    result.Reset(object, newDeleter);
    return result;
}
}   // namespace f4m_1426092f0

// @f4 0x142609320
namespace f4m_142609320 {
struct Request142609320;
// The completion callback.
void FUN_142587520(void* result);
// Base constructor: (request, name, callback, context, flags).
void FUN_1426092f0(Request142609320* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request142609320 {
    Request142609320* FUN_142609320(void* name, void* unused, void* context);
};

// Constructor: the base request with FUN_142587520 as its callback.
Request142609320* Request142609320::FUN_142609320(void* name, void* unused, void* context)
{
    FUN_1426092f0(this, name, FUN_142587520, context, 0);
    return this;
}
}   // namespace f4m_142609320

// @f4 0x142609350
namespace f4m_142609350 {
// bnet::_impl::StringUtil::UTF16toUTF8<bnet::_impl::FixedString<128,1,1,StdAllocator<char> > >
// src: PDB 1.10.155 0x142609350
struct FixedString_142609350 {
    char reserved[8];
    size_t length;
    char data[0x200];

    void append(const char* pSrc, size_t count)
    {
        size_t available = 0x1FF - length;
        const size_t n = std::min(available, count);
        memcpy(data + length, pSrc, n);
        length += n;
        data[length] = 0;
    }
};

// bnet::_impl::StringUtil::ConvertUTF16toUTF8Code
// src: PDB 1.10.155 0x14259b7f0
extern "C" unsigned short FUN_14259b7f0(const char* pHex);

// src: PDB 1.10.155 0x142609350
size_t FUN_142609350(const char* const pSrc, size_t length, FixedString_142609350* out)
{
    const char* const pEnd = pSrc + length;
    for (const char* p = pSrc; p != pEnd; ++p) {
        if (p[0] == '\\' && (size_t)(pEnd - p) >= 6 && p[1] == 'u') {
            const char* const pHex = p + 2;
            const unsigned short usCode = FUN_14259b7f0(pHex);
            if (usCode < 0x0080) {
                char buffer[2];
                buffer[0] = (char)usCode;
                buffer[1] = 0;
                out->append(buffer, 1);
            } else if (usCode < 0x0800) {
                char buffer[3];
                buffer[0] = (char)(0xC0 | (usCode >> 6));
                buffer[1] = (char)(0x80 | (usCode & 0x3F));
                buffer[2] = 0;
                out->append(buffer, 2);
            } else if (usCode < 0xD800 || usCode >= 0xE000) {
                char buffer[4];
                buffer[0] = (char)(0xE0 | (usCode >> 12));
                buffer[1] = (char)(0x80 | ((usCode >> 6) & 0x3F));
                buffer[2] = (char)(0x80 | (usCode & 0x3F));
                buffer[3] = 0;
                out->append(buffer, 3);
            }
            p = pHex + 3;
        } else {
            out->append(p, 1);
        }
    }
    return (size_t)(pEnd - pSrc);
}
}   // namespace f4m_142609350

// @f4 0x1426095b0
namespace f4m_1426095b0 {
struct _Vec_1426095b0 {
    void* first;
    void* last;
    void* end;
};

struct _Elem_1426095b0 {
    _Vec_1426095b0 a;
    uint8_t pad18[0x68];
    _Vec_1426095b0 b;
    uint8_t pad_tail[0x1fa8];
};

extern "C" {
extern void (* const DAT_1465a34c0)(void*);
}

static __forceinline void ClearVec_1426095b0(_Vec_1426095b0* v) {
    if (v->first) {
        DAT_1465a34c0(v->first);
        v->first = 0;
        v->last = 0;
        v->end = 0;
    }
}

static __forceinline void DestroyElem_1426095b0(_Elem_1426095b0* e) {
    if (e) {
        ClearVec_1426095b0(&e->b);
        ClearVec_1426095b0(&e->a);
    }
}

// Destroys vector pairs across [0x80] stride 0x2040.
// src: reasoned name
void DestroyRange_1426095b0(_Elem_1426095b0* first, _Elem_1426095b0* last) {
    for (; first != last; ++first) {
        DestroyElem_1426095b0(first);
    }
}
}   // namespace f4m_1426095b0

// @f4 0x142609700
namespace f4m_142609700 {
extern void (*DAT_1465a34c0)(void* memory);

struct Buffer
{
    void* begin;
    void* end;
    void* capacityEnd;

    void Clear()
    {
        if (begin)
        {
            DAT_1465a34c0(begin);
            begin = 0;
            end = 0;
            capacityEnd = 0;
        }
    }
};

struct Buffers
{
    Buffer primary;

    Buffer& Secondary()
    {
        const size_t secondaryOffset = 0x80;
        return *reinterpret_cast<Buffer*>(reinterpret_cast<char*>(this) + secondaryOffset);
    }
};

void FUN_142609700(void* context, void* event, Buffers* buffers)
{
    if (buffers)
    {
        buffers->Secondary().Clear();
        buffers->primary.Clear();
    }
}
}   // namespace f4m_142609700

// @f4 0x142609760
namespace f4m_142609760 {
// src: reasoned name unknown; kept as the placeholder.
// Copy-constructs a two-part element in place (the element construct step of a container).

struct Half142609760;

void FUN_14260aae0(Half142609760* apDst, const Half142609760* apSrc);   // copies the first half
void FUN_14260ac20(Half142609760* apDst, const Half142609760* apSrc);   // copies the second half

struct Half142609760
{
    uint8_t data[0x80];
};

struct First142609760 : Half142609760
{
    ~First142609760();
    First142609760(const First142609760& other) { FUN_14260aae0(this, &other); }
};

struct Second142609760 : Half142609760
{
    Second142609760(const Second142609760& other) { FUN_14260ac20(this, &other); }
};

struct Pair142609760
{
    First142609760 first;
    Second142609760 second;
};

void FUN_142609760(void* apAlloc, void* apUnused, Pair142609760* apPtr, const Pair142609760& arValue)
{
    ::new ((void*)apPtr) Pair142609760(arValue);
}
}   // namespace f4m_142609760

// @f4 0x142609800
namespace f4m_142609800 {
// src: reasoned - VC11 std::vector<2-byte element>::_Insert(where, first, last, forward_iterator_tag)
typedef unsigned short Elem2;            // src: reasoned (2-byte scalar element)
struct Elem2Alloc { };                 // src: reasoned (stateless StdAllocator)
struct ScalarPtrTag { };                  // src: reasoned
inline ScalarPtrTag PtrCat(Elem2*&, Elem2*&) { ScalarPtrTag cat; return cat; }  // src: reasoned (VC11 _Ptr_cat)
struct Elem2Iter { Elem2* ptr; };   // src: reasoned (vector iterator)
struct Elem2Vector { Elem2* first; Elem2* last; Elem2* end; };
extern void* (*DAT_1465a34b8)(size_t);
extern void (*DAT_1465a34c0)(void*);
Elem2* FUN_142609df0(Elem2* first, Elem2* last, Elem2* dest, Elem2Alloc& al, Elem2* valType, ScalarPtrTag tag);
Elem2* FUN_142609c80(Elem2Iter first, Elem2Iter last, Elem2* dest, Elem2Alloc& al, ScalarPtrTag tag);
void FUN_142609ad0(Elem2* first, Elem2* mid, Elem2* last, long long* dist, Elem2* valType);
inline void Rotate(Elem2* first, Elem2* mid, Elem2* last) { if (first != mid && mid != last) FUN_142609ad0(first, mid, last, 0, 0); }  // src: reasoned (inlined std::rotate)
namespace std { __declspec(noreturn) __declspec(dllimport) void __cdecl _Xlength_error(const char*); }

void FUN_142609800(Elem2Vector* self, Elem2Iter where, Elem2Iter first, Elem2Iter last)
{
  size_t count = last.ptr - first.ptr;
  if (count == 0)
    ;
  else if ((size_t)(self->end - self->last) < count)
  {
    if (0x7fffffffffffffffull - (size_t)(self->last - self->first) < count)
      std::_Xlength_error("vector<T> too long");
    size_t need = (size_t)(self->last - self->first) + count;
    size_t capacity = self->end - self->first;
    capacity = 0x7fffffffffffffffull - capacity / 2 < capacity ? 0 : capacity + capacity / 2;
    if (capacity < need)
      capacity = need;
    Elem2* newvec = (Elem2*)DAT_1465a34b8(capacity * sizeof(Elem2));
    Elem2* ptr = newvec;
    try
    {
      Elem2Alloc al;
      ptr = FUN_142609df0(self->first, where.ptr, newvec, al, 0, ScalarPtrTag());
      ptr = FUN_142609c80(first, last, ptr, al, PtrCat(first.ptr, ptr));
      FUN_142609df0(where.ptr, self->last, ptr, al, 0, ScalarPtrTag());
    }
    catch (...)
    {
      DAT_1465a34c0(newvec);
      throw;
    }
    count += self->last - self->first;
    if (self->first != 0)
      DAT_1465a34c0(self->first);
    self->end = newvec + capacity;
    self->last = newvec + count;
    self->first = newvec;
  }
  else
  {
    Elem2Alloc al;
    FUN_142609c80(first, last, self->last, al, PtrCat(first.ptr, self->last));
    Rotate(where.ptr, self->last, self->last + count);
    self->last += count;
  }
}
}   // namespace f4m_142609800

// @f4 0x1426099f0
namespace f4m_1426099f0 {
uint16_t* FUN_1426099f0(uint16_t* sourceBegin, uint16_t* sourceEnd, uint16_t* destination)
{
    size_t count = sourceEnd - sourceBegin;
    memmove(destination, sourceBegin, count * sizeof(uint16_t));
    return destination + count;
}
}   // namespace f4m_1426099f0

// @f4 0x142609a30
namespace f4m_142609a30 {
uint16_t* FUN_142609a30(uint16_t* sourceBegin, uint16_t* sourceEnd, uint16_t* destination)
{
    size_t count = sourceEnd - sourceBegin;
    memmove(destination, sourceBegin, count * sizeof(uint16_t));
    return destination + count;
}
}   // namespace f4m_142609a30

// @f4 0x142609ab0
namespace f4m_142609ab0 {
void FUN_142609ad0(void* apA, void* apB, void* apC, int aiD, void* apE);

void FUN_142609ab0(void* apA, void* apB, void* apC)
{
	FUN_142609ad0(apA, apB, apC, 0, 0);
}
}   // namespace f4m_142609ab0

// @f4 0x142609b90
namespace f4m_142609b90 {
struct ByteIterator142609b90
{
	const char* m_ptr;
};

struct NonscalarTag142609b90
{
};

struct ByteAllocator142609b90
{
	ByteAllocator142609b90() {}
	ByteAllocator142609b90(const ByteAllocator142609b90&) {}
};

char* FUN_142609c80(ByteIterator142609b90 a_first, ByteIterator142609b90 a_last, char* a_dest, ByteAllocator142609b90& a_allocator, NonscalarTag142609b90 a_tag);

inline NonscalarTag142609b90 PtrCat142609b90(ByteIterator142609b90&, char*&)
{
	NonscalarTag142609b90 tag;
	return tag;
}

inline char* UninitializedCopy142609b90(ByteIterator142609b90 a_first, ByteIterator142609b90 a_last, char* a_dest, ByteAllocator142609b90& a_allocator)
{
	return FUN_142609c80(a_first, a_last, a_dest, a_allocator, PtrCat142609b90(a_first, a_dest));
}

struct ByteVector142609b90
{
	ByteAllocator142609b90 GetAllocator() const { return ByteAllocator142609b90(); }

	char* FUN_142609b90(ByteIterator142609b90 a_first, ByteIterator142609b90 a_last, char* a_dest);
};

// Copies [first, last) into raw storage at dest with the vector's allocator, using the non-scalar path.
char* ByteVector142609b90::FUN_142609b90(ByteIterator142609b90 a_first, ByteIterator142609b90 a_last, char* a_dest)
{
	ByteAllocator142609b90 allocator(GetAllocator());
	return UninitializedCopy142609b90(a_first, a_last, a_dest, allocator);
}
}   // namespace f4m_142609b90

// @f4 0x142609bd0
namespace f4m_142609bd0 {
struct NonscalarPtrIteratorTag {};
struct WrappedAllocator {};

void* FUN_142609d10(void* first, void* last, void* dest, WrappedAllocator* allocator, void* category, NonscalarPtrIteratorTag tag);

// A std::vector instantiation (element type not recoverable from the copy).
class Vector_142609bd0
{
public:
    void* Ucopy(void* first, void* last, void* dest);
};

// src: reasoned name (std::vector::_Ucopy: uninitialized copy of [first, last) to dest with the vector's allocator)
void* Vector_142609bd0::Ucopy(void* first, void* last, void* dest)
{
    WrappedAllocator allocator;
    return FUN_142609d10(first, last, dest, &allocator, 0, NonscalarPtrIteratorTag());
}
}   // namespace f4m_142609bd0

// @f4 0x142609c00
namespace f4m_142609c00 {
struct Tag
{
};
void FUN_142609d70(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void FUN_142609c00(void* apThis, void* apA, void* apB, void* apC)
{
	Tag kTag;
	FUN_142609d70(apA, apB, apC, &kTag, 0, kTag);
}
}   // namespace f4m_142609c00

// @f4 0x142609c40
namespace f4m_142609c40 {
struct NonscalarPtrIteratorTag {};
struct WrappedAllocator {};

void* FUN_142609df0(void* first, void* last, void* dest, WrappedAllocator* allocator, void* category, NonscalarPtrIteratorTag tag);

// A std::vector instantiation (element type not recoverable from the copy).
class Vector_142609c40
{
public:
    void* Ucopy(void* first, void* last, void* dest);
};

// src: reasoned name (std::vector::_Ucopy: uninitialized copy of [first, last) to dest with the vector's allocator)
void* Vector_142609c40::Ucopy(void* first, void* last, void* dest)
{
    WrappedAllocator allocator;
    return FUN_142609df0(first, last, dest, &allocator, 0, NonscalarPtrIteratorTag());
}
}   // namespace f4m_142609c40

// @f4 0x142609c80
namespace f4m_142609c80 {
uint16_t* FUN_142609c80(uint16_t* begin, uint16_t* end, uint16_t* out)
{
    try
    {
        for (; begin != end; ++begin)
        {
            if (out)
                *out = *begin;
            ++out;
        }
        return out;
    }
    catch (...)
    {
        if (begin)
            throw;
        throw;
    }
}
}   // namespace f4m_142609c80

// @f4 0x142609cc0
namespace f4m_142609cc0 {
// Zero each word in the buffer while the count remains, tolerating a null pointer.
void FUN_142609cc0(uint16_t* buffer, size_t count)
{
    try {
        for (; count; --count, ++buffer) {
            if (buffer) *buffer = 0;
        }
    } catch (...) {
        throw;
    }
}
}   // namespace f4m_142609cc0

// @f4 0x142609cf0
namespace f4m_142609cf0 {
// The tag that picks the non-scalar form of the fill.
struct NonscalarTag
{
};

void FUN_142609cc0(void* a_first, size_t a_count, void* a_value, void* a_type, NonscalarTag a_tag);

// The short form of the default fill FUN_142609cc0: no value type given, the non-scalar form.
void FUN_142609cf0(void* a_first, size_t a_count, void* a_value)
{
	FUN_142609cc0(a_first, a_count, a_value, 0, NonscalarTag());
}
}   // namespace f4m_142609cf0

// @f4 0x142609d10
namespace f4m_142609d10 {
// addr: 0x1425e85f0
// src: Fallout copy helper

void* FUN_142609d10(const uint64_t* begin, const uint64_t* end, uint64_t* output)
{
    try {
        if (begin != end) {
            do {
                if (output != nullptr) {
                    *output = *begin;
                }
                output++;
                begin++;
            } while (begin != end);
        }
    } catch (...) {
        throw;
    }
    return output;
}
}   // namespace f4m_142609d10

// @f4 0x142609d50
namespace f4m_142609d50 {
struct NonscalarPtrIteratorTag {};

void* FUN_142609d10(void* first, void* last, void* dest, void* allocator, void* category, NonscalarPtrIteratorTag tag);

// src: reasoned name (std::_Uninitialized_copy: forwards to the range copy with its iterator-category arguments)
void* UninitializedCopy_142609d50(void* first, void* last, void* dest, void* allocator)
{
    return FUN_142609d10(first, last, dest, allocator, 0, NonscalarPtrIteratorTag());
}
}   // namespace f4m_142609d50

// @f4 0x142609d70
namespace f4m_142609d70 {
// std::_Uninit_move<T*, T*, _Wrap_alloc<bnet::_impl::StdAllocator<T>>, T> (src: STL <xmemory>, VS2012) for a 0x2040-byte
// Bethesda.net record made of two wide FixedString buffers (layout reasoned from the two member move constructors it
// calls, which empty their source): move-constructs [first, last) into raw storage at dest, as a vector grows.

extern void (*DAT_1465a34c0)(void* p);   // the Bethesda.net free function

namespace bnet
{
namespace _impl
{
    // src: RTTI (bnet::_impl::StdAllocator<T>, reduced)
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
        void deallocate(T* p, size_t) { DAT_1465a34c0(p); }
        void destroy(T* p);
    };

    // src: RTTI (bnet::_impl::FixedString<N, ..., Alloc>, wide, reduced)
    template <unsigned int N>
    class FixedWString
    {
    public:
        FixedWString(FixedWString&& other);

        ~FixedWString()
        {
            if (m_begin)
            {
                DAT_1465a34c0(m_begin);
                m_begin = 0;
                m_end = 0;
                m_capacity = 0;
            }
        }

        wchar_t* m_begin;      // 00 heap text once it no longer fits m_local
        wchar_t* m_end;        // 08
        wchar_t* m_capacity;   // 10
        size_t m_length;       // 18
        wchar_t m_local[N];    // 20
    };
}
}

// The two buffers' move constructors (not inlined in the game).
void FUN_14260aae0(bnet::_impl::FixedWString<48>* self, bnet::_impl::FixedWString<48>* other);
void FUN_14260ac20(bnet::_impl::FixedWString<4048>* self, bnet::_impl::FixedWString<4048>* other);

namespace bnet
{
namespace _impl
{
    template <>
    inline FixedWString<48>::FixedWString(FixedWString&& other)
    {
        FUN_14260aae0(this, &other);
    }

    template <>
    inline FixedWString<4048>::FixedWString(FixedWString&& other)
    {
        FUN_14260ac20(this, &other);
    }
}

    // A name/value pair of wide strings (reasoned name).
    class WideStringPair
    {
    public:
        WideStringPair(WideStringPair&& other)
            : m_name(static_cast<_impl::FixedWString<48>&&>(other.m_name)),
              m_value(static_cast<_impl::FixedWString<4048>&&>(other.m_value))
        {
        }

        _impl::FixedWString<48> m_name;      // 0000
        _impl::FixedWString<4048> m_value;   // 0080
    };
}

// The allocator's destroy for this record: runs the destructor, freeing the value buffer, then the name (not inlined in
// the game). The catch handler of the move loop calls it for every record already built.
void FUN_14260a120(bnet::_impl::StdAllocator<bnet::WideStringPair>* self, bnet::WideStringPair* p);

namespace bnet
{
namespace _impl
{
    template <>
    inline void StdAllocator<WideStringPair>::destroy(WideStringPair* p)
    {
        FUN_14260a120(this, p);
    }
}
}

template bnet::WideStringPair* std::_Uninit_move<bnet::WideStringPair*, bnet::WideStringPair*,
    bnet::_impl::StdAllocator<bnet::WideStringPair>, bnet::WideStringPair>(
    bnet::WideStringPair*, bnet::WideStringPair*, bnet::WideStringPair*,
    std::_Wrap_alloc<bnet::_impl::StdAllocator<bnet::WideStringPair> >&, bnet::WideStringPair*,
    std::_Nonscalar_ptr_iterator_tag);
}   // namespace f4m_142609d70

// @f4 0x142609df0
namespace f4m_142609df0 {
unsigned short* FUN_142609df0(unsigned short* first, unsigned short* last, unsigned short* dest)
{
    unsigned short* next = dest;
    try {
        for (; first != last; ++next, ++first)
            ::new ((void*)next) unsigned short(*first);
    } catch (...) {
        throw;
    }
    return next;
}
}   // namespace f4m_142609df0

// @f4 0x142609e30
namespace f4m_142609e30 {
struct NonscalarPtrIteratorTag {};

void* FUN_142609df0(void* first, void* last, void* dest, void* allocator, void* category, NonscalarPtrIteratorTag tag);

// src: reasoned name (std::_Uninitialized_copy: forwards to the range copy with its iterator-category arguments)
void* UninitializedCopy_142609e30(void* first, void* last, void* dest, void* allocator)
{
    return FUN_142609df0(first, last, dest, allocator, 0, NonscalarPtrIteratorTag());
}
}   // namespace f4m_142609e30

// @f4 0x142609e50
namespace f4m_142609e50 {
struct Tag
{
};
void FUN_142609c80(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void FUN_142609e50(void* apA, void* apB, void* apC, void* apD)
{
	Tag kTag;
	FUN_142609c80(apA, apB, apC, apD, kTag);
}
}   // namespace f4m_142609e50

// @f4 0x142609e70
namespace f4m_142609e70 {
struct Tag
{
};
void FUN_142609cc0(void* apA, void* apB, void* apC, int aiD, Tag aTag);

void FUN_142609e70(void* apA, void* apB, void* apC)
{
	FUN_142609cc0(apA, apB, apC, 0, Tag());
}
}   // namespace f4m_142609e70

// @f4 0x142609e90
namespace f4m_142609e90 {
struct NonscalarPtrIteratorTag {};

void* FUN_142609d10(void* first, void* last, void* dest, void* allocator, void* category, NonscalarPtrIteratorTag tag);

// src: reasoned name (std::_Uninitialized_copy: forwards to the range copy with its iterator-category arguments)
void* UninitializedCopy_142609e90(void* first, void* last, void* dest, void* allocator)
{
    return FUN_142609d10(first, last, dest, allocator, 0, NonscalarPtrIteratorTag());
}
}   // namespace f4m_142609e90

// @f4 0x142609eb0
namespace f4m_142609eb0 {
// FUN_142609eb0: passes its four arguments on to FUN_142609d70 with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag_142609eb0 {
};

void FUN_142609d70(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag_142609eb0 a_tag);

void FUN_142609eb0(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag_142609eb0 tag;
    FUN_142609d70(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace f4m_142609eb0

// @f4 0x142609ed0
namespace f4m_142609ed0 {
struct NonscalarPtrIteratorTag {};

void* FUN_142609df0(void* first, void* last, void* dest, void* allocator, void* category, NonscalarPtrIteratorTag tag);

// src: reasoned name (std::_Uninitialized_copy: forwards to the range copy with its iterator-category arguments)
void* UninitializedCopy_142609ed0(void* first, void* last, void* dest, void* allocator)
{
    return FUN_142609df0(first, last, dest, allocator, 0, NonscalarPtrIteratorTag());
}
}   // namespace f4m_142609ed0

// @f4 0x142609f60
#pragma push_macro("PRE")
namespace f4m_142609f60 {
// src: PDB 1.10.155 0x142609f60 std::vector<wchar_t,bnet::_impl::StdAllocator<wchar_t> >::assign<move_iterator>
struct Vec
{
    void* begin;
    void* finish;
    void* end;
};
struct FwdTag
{
};
struct Iter
{
    void* ptr;
};
extern "C" void FUN_142609800(Vec*, void*, Iter, Iter, FwdTag);
#define PRE unsigned __int64 raw = *(unsigned __int64*)&first; FwdTag tag = (FwdTag&)raw;
struct Holder { void* p; };
void FUN_142609f60(Vec* self, Iter first, Iter last)
{
    PRE
    Holder h; h.p = self->begin;
    self->finish = h.p;
    FUN_142609800(self, h.p, first, last, tag);
}
}   // namespace f4m_142609f60
#pragma pop_macro("PRE")

// @f4 0x142609ff0
namespace f4m_142609ff0 {
// std::allocator-style construct: copy-constructs a bnet value in place.
void FUN_14260aae0(void* self, const void* other); // copy-constructs the base part
void FUN_14260ac20(void* self, const void* other);  // copy-constructs the member

struct Base_142610040
{
    char data[0x80];
    Base_142610040(const Base_142610040& other) { FUN_14260aae0(this, &other); }
    ~Base_142610040();
};

struct Member_142610040
{
    void* data[2];
    Member_142610040(const Member_142610040& other) { FUN_14260ac20(this, &other); }
    ~Member_142610040();
};

struct Value_142610040 : Base_142610040
{
    Member_142610040 member;
    Value_142610040(const Value_142610040& other) : Base_142610040(other), member(other.member)
    {
    }
};

struct Allocator_142610040
{
    void FUN_142609ff0(Value_142610040* p, const Value_142610040& value);
};

void Allocator_142610040::FUN_142609ff0(Value_142610040* p, const Value_142610040& value)
{
    ::new ((void*)p) Value_142610040(value);
}
}   // namespace f4m_142609ff0
