// src/f4staging/f4blk_1425e0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <memory>
#include <windows.h>
#include <intrin.h>
#include <vector>

// @f4 0x1425ef0a0
namespace f4m_1425ef0a0 {
// A pointer together with the function that releases it.
struct OwnedPointer
{
    void* pointer;
    void (*release)(void* pointer);
};

// Releases the held pointer, if a release function is set, and clears it.
void FUN_1425ef0a0(void* unused1, void* unused2, OwnedPointer* owned)
{
    if (owned)
    {
        if (owned->release)
            owned->release(owned->pointer);
        owned->pointer = NULL;
    }
}
}   // namespace f4m_1425ef0a0

// @f4 0x1425ef110
namespace f4m_1425ef110 {
namespace bnet { namespace _impl {

template <class T> class StdAllocator {};

namespace _detail {

template <class C, int N, int A, int B, class Alloc>
class FixedString
{
public:
    FixedString(const FixedString& other)
    {
        length = 0;
        buffer[0] = 0;
        Append(other.buffer, other.length);
    }
private:
    void Append(const C* data, size_t count);
public:
    uint64_t field00;
    size_t length;          // 0x08
    C buffer[N];            // 0x10
};

} } }

typedef bnet::_impl::_detail::FixedString<char, 256, 0, 0, bnet::_impl::StdAllocator<char> > Str_1425ef110;

struct Elem_1425ef110
{
    Elem_1425ef110(const Elem_1425ef110& other) : key(other.key), str(other.str) {}
    uint64_t key;           // 0x00
    Str_1425ef110 str;      // 0x08
};

void FUN_1425ef110(void* unused0, void* unused1, Elem_1425ef110* dest, const Elem_1425ef110* src)
{
    new (dest) Elem_1425ef110(*src);
}
}   // namespace f4m_1425ef110

// @f4 0x1425ef160
namespace f4m_1425ef160 {
namespace bnet { namespace _impl {
template <class T> class StdAllocator { };
namespace _detail {
template <class C, int N, int A, int B, class Al>
class FixedString
{
public:
    FixedString(const FixedString& other) : len(0)
    {
        buf[0] = 0;
        Append(other.buf, other.len);
    }
private:
    void Append(const char* p, unsigned long long n);
    unsigned long long unk00;
    unsigned long long len;
    char buf[N];
};
}
}}

typedef bnet::_impl::_detail::FixedString<char, 256, 0, 0, bnet::_impl::StdAllocator<char> > FS;

struct W
{
    unsigned long long first;
    FS fs;
    W(const W& o) : first(o.first), fs(o.fs) {}
};

void FUN_1425ef160(void* a, void* b, W* dest, const W* src)
{
    new (dest) W(*src);
}
}   // namespace f4m_1425ef160

// @f4 0x1425ef250
namespace f4m_1425ef250 {
struct Element_1425ebb40 {
    void* ptr;
    void (*deleter)(void*);
};

extern "C" Element_1425ebb40* FUN_1425ef250(Element_1425ebb40* first, Element_1425ebb40* last, Element_1425ebb40* dest)
{
    if (first != last) {
        do {
            void (*tmpDeleter)(void*) = dest->deleter;
            dest->deleter = first->deleter;
            first->deleter = tmpDeleter;

            void* tmpPtr = dest->ptr;
            dest->ptr = first->ptr;
            first->ptr = tmpPtr;

            void (*deleter)(void*) = first->deleter;
            if (deleter != nullptr) {
                deleter(first->ptr);
            }
            first->ptr = nullptr;

            first += 1;
            dest += 1;
        } while (first != last);
    }

    return dest;
}
}   // namespace f4m_1425ef250

// @f4 0x1425ef2e0
namespace f4m_1425ef2e0 {
struct BnetFixedString
{
    uint64_t reserved;
    uint64_t length;
    char data[256];
};

struct BNetErrorResult
{
    uint64_t identifier;
    BnetFixedString text;
};

extern void FUN_14257a330(BnetFixedString* destination, const char* text, uint64_t length);

// std::_Move over BNetErrorResult objects // src: PDB 1.10.155
BNetErrorResult* FUN_1425ef2e0(BNetErrorResult* first, BNetErrorResult* last, BNetErrorResult* result)
{
    for (; first != last; ++result, ++first)
    {
        BnetFixedString* source = &first->text;
        BnetFixedString* destination = &result->text;
        result->identifier = first->identifier;
        destination->length = 0;
        destination->data[0] = 0;
        FUN_14257a330(destination, source->data, source->length);
        source->length = 0;
        source->data[0] = 0;
    }
    return result;
}
}   // namespace f4m_1425ef2e0

// @f4 0x1425ef420
namespace f4m_1425ef420 {
struct Obj_1425ef420;

struct RefBase_1425ef420
{
    void* vtable;
    volatile long uses;         // 0x08
};

struct PtrBase_1425ef420
{
    void FUN_1425ef420(const PtrBase_1425ef420& other, bool doThrow);
    void FUN_1425f6cd0(Obj_1425ef420* ptr, RefBase_1425ef420* rep);

    Obj_1425ef420* ptr;
    RefBase_1425ef420* rep;
};

void PtrBase_1425ef420::FUN_1425ef420(const PtrBase_1425ef420& other, bool doThrow)
{
    Obj_1425ef420* otherPtr = other.ptr;
    RefBase_1425ef420* otherRep = other.rep;
    if (otherRep)
    {
        long count = otherRep->uses;
        while (count != 0)
        {
            if (_InterlockedCompareExchange(&otherRep->uses, count + 1, count) == count)
            {
                FUN_1425f6cd0(otherPtr, otherRep);
                return;
            }
            count = otherRep->uses;
        }
    }
    if (doThrow)
        throw std::bad_weak_ptr();
}
}   // namespace f4m_1425ef420

// @f4 0x1425ef4c0
namespace f4m_1425ef4c0 {
extern "C" {
    extern void* (*DAT_1465a34b8)(size_t);
    extern void (*DAT_1465a34c0)(void*);
}

struct _SECURITY_FUNCTION_TABLE_A { unsigned char reserved[0x10]; };

namespace bnet { namespace _impl {
template <class T> struct MemoryDeleter {
    void operator()(T* p) const {
        if (p)
            DAT_1465a34c0(const_cast<void*>(static_cast<const void*>(p)));
    }
};
template <class T> class StdAllocator {
public:
    typedef T value_type;
    StdAllocator() {}
    StdAllocator(const StdAllocator&) {}
    template <class U> StdAllocator(const StdAllocator<U>&) {}
    template <class U> struct rebind { typedef StdAllocator<U> other; };
    T* allocate(size_t n) { return static_cast<T*>(DAT_1465a34b8(n * sizeof(T))); }
    void deallocate(T* p, size_t) { DAT_1465a34c0(p); }
    void destroy(T* p) { p->~T(); }
};
} }

typedef std::shared_ptr<const _SECURITY_FUNCTION_TABLE_A> SPT_1425ef4c0;
typedef bnet::_impl::MemoryDeleter<const _SECURITY_FUNCTION_TABLE_A> DEL_1425ef4c0;
typedef bnet::_impl::StdAllocator<void> ALL_1425ef4c0;
extern "C" void FUN_1425f6c50(void* out, const void* ptr, void* ctrl);

void FUN_1425ef4c0(SPT_1425ef4c0* out, const _SECURITY_FUNCTION_TABLE_A* ptr)
{
    typedef std::_Ref_count_del_alloc<const _SECURITY_FUNCTION_TABLE_A, DEL_1425ef4c0, ALL_1425ef4c0> CB;
    try {
        ALL_1425ef4c0 ax;
        bnet::_impl::StdAllocator<CB> al(ax);
        CB* cb = al.allocate(1);
        ::new (cb) CB(ptr, DEL_1425ef4c0(), al);
        FUN_1425f6c50(out, ptr, cb);
    } catch (...) {
        DEL_1425ef4c0()(ptr);
        throw;
    }
}
}   // namespace f4m_1425ef4c0

// @f4 0x1425ef530
namespace f4m_1425ef530 {
extern const unsigned char DAT_14304cf50[];

void* AllocateDefaultAlignedBytes(size_t size);
void FUN_1425f6cd0(void* obj, void* ptr, void* refCount);
void FUN_140003110(void* ptr);

// Reference-count block installed by _Resetp. // src: PDB 1.10.155
struct RefCount {
    const void* vtable;
    int32_t refs;
    int32_t weak;
    void* ptr;
};

// std::shared_ptr<HINSTANCE__*>::_Resetp<HINSTANCE__*>  // src: PDB 1.10.155
void FUN_1425ef530(void* obj, void* ptr)
{
    try {
        RefCount* refCount = (RefCount*)AllocateDefaultAlignedBytes(0x18);
        if (refCount) {
            refCount->refs = 1;
            refCount->weak = 1;
            refCount->vtable = DAT_14304cf50;
            refCount->ptr = ptr;
        }
        FUN_1425f6cd0(obj, ptr, refCount);
    } catch (...) {
        FUN_140003110(ptr);
        throw;
    }
}
}   // namespace f4m_1425ef530

// @f4 0x1425ef5a0
namespace f4m_1425ef5a0 {
extern "C" {
    extern void* (*DAT_1465a34b8)(size_t);
    extern void (*DAT_1465a34c0)(void*);
}

typedef HINSTANCE__* PINST_1425ef5a0;

namespace bnet { namespace _impl {
template <class T> struct MemoryDeleter {
    void operator()(T* p) const {
        if (p)
            DAT_1465a34c0(const_cast<void*>(static_cast<const void*>(p)));
    }
};
template <class T> class StdAllocator {
public:
    typedef T value_type;
    StdAllocator() {}
    StdAllocator(const StdAllocator&) {}
    template <class U> StdAllocator(const StdAllocator<U>&) {}
    template <class U> struct rebind { typedef StdAllocator<U> other; };
    T* allocate(size_t n) { return static_cast<T*>(DAT_1465a34b8(n * sizeof(T))); }
    void deallocate(T* p, size_t) { DAT_1465a34c0(p); }
    void destroy(T* p) { p->~T(); }
};
} }

typedef bnet::_impl::MemoryDeleter<PINST_1425ef5a0> DEL_1425ef5a0;
typedef bnet::_impl::StdAllocator<void> ALL_1425ef5a0;
extern "C" void FUN_1425f6cd0(void* out, PINST_1425ef5a0* ptr, void* ctrl);

void FUN_1425ef5a0(void* out, PINST_1425ef5a0* ptr)
{
    typedef std::_Ref_count_del_alloc<PINST_1425ef5a0, DEL_1425ef5a0, ALL_1425ef5a0> CB;
    try {
        ALL_1425ef5a0 ax;
        bnet::_impl::StdAllocator<CB> al(ax);
        CB* cb = al.allocate(1);
        ::new (cb) CB(ptr, DEL_1425ef5a0(), al);
        FUN_1425f6cd0(out, ptr, cb);
    } catch (...) {
        DEL_1425ef5a0()(ptr);
        throw;
    }
}
}   // namespace f4m_1425ef5a0

// @f4 0x1425ef610
namespace f4m_1425ef610 {
extern "C" {
    extern void* (*DAT_1465a34b8)(size_t);
    extern void (*DAT_1465a34c0)(void*);
    void FUN_1425f6cd0(void* out, HMODULE* ptr, void* ctrl);
}

namespace DAT_14304cfa0 { extern char vft[]; }

struct ControlBlock_1425ef610 {
    void* vftable;
    long uses;
    long weaks;
    HMODULE* ptr;
    char storage[8];
};

struct ModuleDeleter_1425ef610 {
    void operator()(HMODULE* p) const {
        if (p) {
            FreeLibrary(*p);
            DAT_1465a34c0(p);
        }
    }
};

void FUN_1425ef610(void* out, HMODULE* ptr)
{
    void* ctrl = 0;
    try
    {
        ctrl = (*DAT_1465a34b8)(0x20);
        if (ctrl)
        {
            ControlBlock_1425ef610* block = (ControlBlock_1425ef610*)ctrl;
            block->uses = 1;
            block->weaks = 1;
            block->vftable = DAT_14304cfa0::vft;
            block->ptr = ptr;
        }
        FUN_1425f6cd0(out, ptr, ctrl);
    }
    catch (...)
    {
        ModuleDeleter_1425ef610()(ptr);
        throw;
    }
}
}   // namespace f4m_1425ef610

// @f4 0x1425ef680
namespace f4m_1425ef680 {
class Control_1425ef680
{
public:
    virtual void v00();
    virtual void Dispose();                 // 0x08

    uint32_t pad08;
    volatile long refCount;                 // 0x0c
};

struct SharedPtr_1425ef680
{
    void* object;                           // 0x00
    Control_1425ef680* control;             // 0x08

    void FUN_1425ef680(const SharedPtr_1425ef680& other);
};

void SharedPtr_1425ef680::FUN_1425ef680(const SharedPtr_1425ef680& other)
{
    void* newObject = other.object;
    Control_1425ef680* newControl = other.control;
    if (newControl)
        _InterlockedIncrement(&newControl->refCount);
    Control_1425ef680* old = control;
    if (old && _InterlockedDecrement(&old->refCount) == 0)
        old->Dispose();
    object = newObject;
    control = newControl;
}
}   // namespace f4m_1425ef680

// @f4 0x1425ef6d0
namespace f4m_1425ef6d0 {
typedef void (*FUN_VTABLE_DTOR_1425ef6d0)(void*);

struct RefCounted_1425ef6d0 {
    void** vtable;
    uint32_t unk08;
    volatile long refCount;
};

struct Holder_1425ef6d0 {
    void* ptr;
    RefCounted_1425ef6d0* ref;
};

extern "C" void FUN_1425ef6d0(Holder_1425ef6d0* self, void* ptr, RefCounted_1425ef6d0* ref)
{
    if (ref != nullptr) {
        _InterlockedIncrement(&ref->refCount);
    }
    RefCounted_1425ef6d0* old = self->ref;
    if (old != nullptr) {
        if (_InterlockedDecrement(&old->refCount) == 0) {
            FUN_VTABLE_DTOR_1425ef6d0 dtor =
                reinterpret_cast<FUN_VTABLE_DTOR_1425ef6d0>(old->vtable[1]);
            dtor(old);
        }
    }
    self->ref = ref;
    self->ptr = ptr;
}
}   // namespace f4m_1425ef6d0

// @f4 0x1425ef7c0
namespace f4m_1425ef7c0 {
// The result block the callee fills in; this caller does not read it.
struct Resultef7c0
{
	void* m_first;   // 00
	void* m_second;  // 08
};

// An empty tag passed by value.
struct Tagef7c0
{
};

int FUN_1425ef930(void* a_first, void* a_second, void* a_third, Resultef7c0* a_result, Tagef7c0 a_tag);

// Drops its first argument and calls FUN_1425ef930 with the other three, a local result block and a tag.
int FUN_1425ef7c0(void* a_context, void* a_first, void* a_second, void* a_third)
{
	Resultef7c0 result;
	return FUN_1425ef930(a_first, a_second, a_third, &result, Tagef7c0());
}
}   // namespace f4m_1425ef7c0

// @f4 0x1425ef7f0
namespace f4m_1425ef7f0 {
// The result block the callee fills in; this caller does not read it.
struct Resultef7f0
{
	void* m_first;   // 00
	void* m_second;  // 08
};

// An empty tag passed by value.
struct Tagef7f0
{
};

int FUN_1425ef990(void* a_first, void* a_second, void* a_third, Resultef7f0* a_result, Tagef7f0 a_tag);

// Drops its first argument and calls FUN_1425ef990 with the other three, a local result block and a tag.
int FUN_1425ef7f0(void* a_context, void* a_first, void* a_second, void* a_third)
{
	Resultef7f0 result;
	return FUN_1425ef990(a_first, a_second, a_third, &result, Tagef7f0());
}
}   // namespace f4m_1425ef7f0

// @f4 0x1425ef820
namespace f4m_1425ef820 {
struct NonscalarPtrIteratorTag {};
struct WrappedAllocator {};

void* FUN_1425ef9f0(void* first, void* last, void* dest, WrappedAllocator* allocator, void* category, NonscalarPtrIteratorTag tag);

// A std::vector instantiation (element type not recoverable from the copy).
class Vector_1425ef820
{
public:
    void* Ucopy(void* first, void* last, void* dest);
};

// src: reasoned name (std::vector::_Ucopy: uninitialized copy of [first, last) to dest with the vector's allocator)
void* Vector_1425ef820::Ucopy(void* first, void* last, void* dest)
{
    WrappedAllocator allocator;
    return FUN_1425ef9f0(first, last, dest, &allocator, 0, NonscalarPtrIteratorTag());
}
}   // namespace f4m_1425ef820

// @f4 0x1425ef850
namespace f4m_1425ef850 {
struct Tag
{
};
void FUN_1425efa50(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void FUN_1425ef850(void* apThis, void* apA, void* apB, void* apC)
{
	Tag kTag;
	FUN_1425efa50(apA, apB, apC, &kTag, 0, kTag);
}
}   // namespace f4m_1425ef850

// @f4 0x1425ef890
namespace f4m_1425ef890 {
struct Tag
{
};
void FUN_1425efab0(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void FUN_1425ef890(void* apThis, void* apA, void* apB, void* apC)
{
	Tag kTag;
	FUN_1425efab0(apA, apB, apC, &kTag, 0, kTag);
}
}   // namespace f4m_1425ef890

// @f4 0x1425ef8d0
namespace f4m_1425ef8d0 {
struct NonscalarPtrIteratorTag {};
struct WrappedAllocator {};

void* FUN_1425efb50(void* first, void* last, void* dest, WrappedAllocator* allocator, void* category, NonscalarPtrIteratorTag tag);

// A std::vector instantiation (element type not recoverable from the copy).
class Vector_1425ef8d0
{
public:
    void* Ucopy(void* first, void* last, void* dest);
};

// src: reasoned name (std::vector::_Ucopy: uninitialized copy of [first, last) to dest with the vector's allocator)
void* Vector_1425ef8d0::Ucopy(void* first, void* last, void* dest)
{
    WrappedAllocator allocator;
    return FUN_1425efb50(first, last, dest, &allocator, 0, NonscalarPtrIteratorTag());
}
}   // namespace f4m_1425ef8d0

// @f4 0x1425ef930
namespace f4m_1425ef930 {
unsigned int* FUN_1425ef930(const unsigned int* first, const unsigned int* last, unsigned int* dest)
{
    unsigned int* start = dest;
    try
    {
        for (; first != last; ++dest, ++first)
            ::new ((void*)dest) unsigned int(*first);
    }
    catch (...)
    {
        throw;
    }
    return dest;
}
}   // namespace f4m_1425ef930

// @f4 0x1425ef970
namespace f4m_1425ef970 {
struct Tag
{
};
void FUN_1425ef930(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void FUN_1425ef970(void* apA, void* apB, void* apC, void* apD)
{
	FUN_1425ef930(apA, apB, apC, apD, Tag());
}
}   // namespace f4m_1425ef970

// @f4 0x1425ef990
namespace f4m_1425ef990 {
// addr: 0x1425e85f0
// src: Fallout copy helper

void* FUN_1425ef990(const uint64_t* begin, const uint64_t* end, uint64_t* output)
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
}   // namespace f4m_1425ef990

// @f4 0x1425ef9d0
namespace f4m_1425ef9d0 {
struct Tag
{
};
void FUN_1425ef990(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void FUN_1425ef9d0(void* apA, void* apB, void* apC, void* apD)
{
	FUN_1425ef990(apA, apB, apC, apD, Tag());
}
}   // namespace f4m_1425ef9d0

// @f4 0x1425ef9f0
namespace f4m_1425ef9f0 {
// addr: 0x1425e85f0
// src: Fallout copy helper

void* FUN_1425ef9f0(const uint64_t* begin, const uint64_t* end, uint64_t* output)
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
}   // namespace f4m_1425ef9f0

// @f4 0x1425efa30
namespace f4m_1425efa30 {
struct NonscalarPtrIteratorTag {};

void* FUN_1425ef9f0(void* first, void* last, void* dest, void* allocator, void* category, NonscalarPtrIteratorTag tag);

// src: reasoned name (std::_Uninitialized_copy: forwards to the range copy with its iterator-category arguments)
void* UninitializedCopy_1425efa30(void* first, void* last, void* dest, void* allocator)
{
    return FUN_1425ef9f0(first, last, dest, allocator, 0, NonscalarPtrIteratorTag());
}
}   // namespace f4m_1425efa30

// @f4 0x1425efa50
namespace f4m_1425efa50 {
struct MoveElement_1425efa50 {
    void* value;
    void (*release)(void*);
};

MoveElement_1425efa50* FUN_1425efa50(MoveElement_1425efa50* first, MoveElement_1425efa50* last, MoveElement_1425efa50* dest)
{
    MoveElement_1425efa50* constructed = dest;
    try {
        while (first != last) {
            if (dest != nullptr) {
                dest->value = first->value;
                dest->release = first->release;
                first->value = nullptr;
                first->release = nullptr;
            }
            ++dest;
            ++first;
        }
    } catch (...) {
        for (MoveElement_1425efa50* item = constructed; item != dest; ++item) {
            if (item != nullptr) {
                if (item->release != nullptr)
                    item->release(item->value);
                item->value = nullptr;
            }
        }
        throw;
    }
    return dest;
}
}   // namespace f4m_1425efa50

// @f4 0x1425efab0
namespace f4m_1425efab0 {
namespace bnet {
namespace _impl {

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

    template <class U> struct rebind { typedef StdAllocator<U> other; };

    StdAllocator() {}
    template <class U> StdAllocator(const StdAllocator<U>&) {}

    pointer allocate(size_type n);
    void deallocate(pointer p, size_type n);
    size_type max_size() const { return (size_t)-1 / sizeof(T); }
};

namespace _detail {

// FixedString<char,256,0,0>: inline-buffer-only variant (layout as in work/0x1425ef2e0 / 0x142579b60).
template <class C, int N, int A, int B, class Alloc>
class FixedString
{
public:
    FixedString(FixedString&& that) : m_length(0)
    {
        m_buffer[0] = 0;
        Append(that.m_buffer, that.m_length);
        that.m_length = 0;
        that.m_buffer[0] = 0;
    }

private:
    void Append(const C* ptr, size_t len);

    uint64_t m_unknown00;   // 0x00 (not touched here)
    size_t m_length;        // 0x08
    C m_buffer[N];          // 0x10
};

}
}
}

typedef bnet::_impl::_detail::FixedString<char, 256, 0, 0, bnet::_impl::StdAllocator<char> > Str_1425efab0;

struct Elem_1425efab0
{
    Elem_1425efab0(Elem_1425efab0&& that) : key(that.key), str(std::move(that.str)) {}

    uint64_t key;           // 0x00
    Str_1425efab0 str;      // 0x08
};

typedef std::_Wrap_alloc<bnet::_impl::StdAllocator<Elem_1425efab0> > Alloc_1425efab0;

// std::_Uninit_move<Elem*, Elem*, StdAllocator<Elem>, Elem>(..., _Nonscalar_ptr_iterator_tag):
// verbatim VS2012 <xmemory> body.
Elem_1425efab0* FUN_1425efab0(Elem_1425efab0* _First, Elem_1425efab0* _Last, Elem_1425efab0* _Dest, Alloc_1425efab0& _Al)
{
    Elem_1425efab0* _Next = _Dest;

    try
    {
        for (; _First != _Last; ++_Dest, ++_First)
            _Al.construct(_Dest, (Elem_1425efab0&&)*_First);
    }
    catch (...)
    {
        for (; _Next != _Dest; ++_Next)
            _Al.destroy(_Next);
        throw;
    }
    return _Dest;
}
}   // namespace f4m_1425efab0

// @f4 0x1425efb50
namespace f4m_1425efb50 {
// addr: 0x1425e85f0
// src: Fallout copy helper

void* FUN_1425efb50(const uint64_t* begin, const uint64_t* end, uint64_t* output)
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
}   // namespace f4m_1425efb50

// @f4 0x1425efb90
namespace f4m_1425efb90 {
struct Entry;
struct EntryAllocator;
struct ElementwiseCopy {};

Entry** FUN_1425efb50(Entry* const* first, Entry* const* last, Entry** destination,
                      EntryAllocator& allocator, Entry** iteratorTag, ElementwiseCopy category);

Entry** FUN_1425efb90(Entry* const* first, Entry* const* last, Entry** destination,
                      EntryAllocator& allocator)
{
    return FUN_1425efb50(first, last, destination, allocator, 0, ElementwiseCopy());
}
}   // namespace f4m_1425efb90

// @f4 0x1425efbb0
namespace f4m_1425efbb0 {
struct Tag
{
};
void FUN_1425ef930(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void FUN_1425efbb0(void* apA, void* apB, void* apC, void* apD)
{
	FUN_1425ef930(apA, apB, apC, apD, Tag());
}
}   // namespace f4m_1425efbb0

// @f4 0x1425efbd0
namespace f4m_1425efbd0 {
struct Tag
{
};
void FUN_1425ef990(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void FUN_1425efbd0(void* apA, void* apB, void* apC, void* apD)
{
	FUN_1425ef990(apA, apB, apC, apD, Tag());
}
}   // namespace f4m_1425efbd0

// @f4 0x1425efbf0
namespace f4m_1425efbf0 {
struct NonscalarPtrIteratorTag {};

void* FUN_1425ef9f0(void* first, void* last, void* dest, void* allocator, void* category, NonscalarPtrIteratorTag tag);

// src: reasoned name (std::_Uninitialized_copy: forwards to the range copy with its iterator-category arguments)
void* UninitializedCopy_1425efbf0(void* first, void* last, void* dest, void* allocator)
{
    return FUN_1425ef9f0(first, last, dest, allocator, 0, NonscalarPtrIteratorTag());
}
}   // namespace f4m_1425efbf0

// @f4 0x1425efc10
namespace f4m_1425efc10 {
// FUN_1425efc10: passes its four arguments on to FUN_1425efa50 with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag_1425efc10 {
};

void FUN_1425efa50(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag_1425efc10 a_tag);

void FUN_1425efc10(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag_1425efc10 tag;
    FUN_1425efa50(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace f4m_1425efc10

// @f4 0x1425efc30
namespace f4m_1425efc30 {
// FUN_1425efc30: passes its four arguments on to FUN_1425efab0 with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag_1425efc30 {
};

void FUN_1425efab0(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag_1425efc30 a_tag);

void FUN_1425efc30(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag_1425efc30 tag;
    FUN_1425efab0(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace f4m_1425efc30

// @f4 0x1425efc50
namespace f4m_1425efc50 {
struct NonscalarPtrIteratorTag {};

void* FUN_1425efb50(void* first, void* last, void* dest, void* allocator, void* category, NonscalarPtrIteratorTag tag);

// src: reasoned name (std::_Uninitialized_copy: forwards to the range copy with its iterator-category arguments)
void* UninitializedCopy_1425efc50(void* first, void* last, void* dest, void* allocator)
{
    return FUN_1425efb50(first, last, dest, allocator, 0, NonscalarPtrIteratorTag());
}
}   // namespace f4m_1425efc50

// @f4 0x1425efdc0
namespace f4m_1425efdc0 {
void FUN_14257a330(void* self, const char* text, size_t count);

struct FixedString256_1425efdc0 {
    unsigned __int64 m_head;
    unsigned __int64 m_length;
    char m_buffer[256];

    FixedString256_1425efdc0(const FixedString256_1425efdc0& other) : m_length(0) {
        m_buffer[0] = 0;
        FUN_14257a330(this, other.m_buffer, other.m_length);
    }
};

struct NamedValue_1425efdc0 {
    unsigned __int64 m_id;
    FixedString256_1425efdc0 m_name;
};

void FUN_1425efdc0(void*, NamedValue_1425efdc0* dest, const NamedValue_1425efdc0* src) {
    ::new (static_cast<void*>(dest)) NamedValue_1425efdc0(*src);
}
}   // namespace f4m_1425efdc0

// @f4 0x1425efe10
namespace f4m_1425efe10 {
namespace bnet { namespace _impl {
template <class T> class StdAllocator { };
namespace _detail {
template <class C, int N, int A, int B, class Al>
class FixedString
{
public:
    FixedString(const FixedString& other) : len(0)
    {
        buf[0] = 0;
        Append(other.buf, other.len);
    }
private:
    void Append(const char* p, unsigned long long n);
    unsigned long long unk00;
    unsigned long long len;
    char buf[N];
};
}
}}

typedef bnet::_impl::_detail::FixedString<char, 256, 0, 0, bnet::_impl::StdAllocator<char> > FS;

struct W
{
    unsigned long long first;
    FS fs;
    W(const W& o) : first(o.first), fs(o.fs) {}
};

void FUN_1425efe10(void* a, W* dest, const W* src)
{
    new (dest) W(*src);
}
}   // namespace f4m_1425efe10

// @f4 0x1425efe60
namespace f4m_1425efe60 {
struct Str_1425efe60 {
    Str_1425efe60(const Str_1425efe60& other);
    void* unknown00;
    size_t length;      // 0x08
    char buffer[1];     // 0x10
};

void FUN_14257a330(Str_1425efe60* dest, const char* source, size_t length);

Str_1425efe60::Str_1425efe60(const Str_1425efe60& other)
{
    length = 0;
    buffer[0] = 0;
    FUN_14257a330(this, other.buffer, other.length);
}

struct Pair_1425efe60 {
    Pair_1425efe60(const Pair_1425efe60& other) : key(other.key), str(other.str) {}
    uint64_t key;
    Str_1425efe60 str;
};

struct Alloc_1425efe60 {
    void FUN_1425efe60(Pair_1425efe60* p, const Pair_1425efe60& v);
};

void Alloc_1425efe60::FUN_1425efe60(Pair_1425efe60* p, const Pair_1425efe60& v)
{
    ::new((void*)p) Pair_1425efe60(v);
}
}   // namespace f4m_1425efe60

// @f4 0x1425efeb0
namespace f4m_1425efeb0 {
namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};
namespace _detail {

template <class C, int N, int A, int B, class Alloc>
class FixedString
{
public:
    FixedString(const FixedString& other);

private:
    void Append(const C* text, size_t count);

public:
    void* pad0;
    size_t length;
    C buffer[N];
};

}
}
}

typedef bnet::_impl::_detail::FixedString<char, 256, 0, 0, bnet::_impl::StdAllocator<char> > String_1425efeb0;

struct Entry_1425efeb0
{
    Entry_1425efeb0(const Entry_1425efeb0& other) : key(other.key), text(other.text) {}
    uint64_t key;
    String_1425efeb0 text;
};

template <class C, int N, int A, int B, class Alloc>
bnet::_impl::_detail::FixedString<C, N, A, B, Alloc>::FixedString(const FixedString& other)
{
    length = 0;
    buffer[0] = 0;
    Append(other.buffer, other.length);
}

void FUN_1425efeb0(void* allocator, Entry_1425efeb0* where, const Entry_1425efeb0& src)
{
    ::new (where) Entry_1425efeb0(src);
}
}   // namespace f4m_1425efeb0

// @f4 0x1425effb0
namespace f4m_1425effb0 {
// A held resource and the routine that releases it.
struct ReleasableResource
{
	void* m_data;
	void (*m_release)(void* a_data);
};

struct ResourceOwner
{
	void FUN_1425effb0(ReleasableResource* a_resource);
};

// Releases the resource through its own routine, when it has one, and clears it.
void ResourceOwner::FUN_1425effb0(ReleasableResource* a_resource)
{
	if (a_resource)
	{
		if (a_resource->m_release)
			a_resource->m_release(a_resource->m_data);
		a_resource->m_data = 0;
	}
}
}   // namespace f4m_1425effb0

// @f4 0x1425effe0
namespace f4m_1425effe0 {
struct CleanupObject
{
    void* pointer;
    void (*release)(void*);
};

void FUN_1425effe0(void* context, CleanupObject* object)
{
    if (object == NULL)
        return;
    void (*release)(void*) = object->release;
    if (release != NULL)
        release(object->pointer);
    object->pointer = NULL;
}
}   // namespace f4m_1425effe0
