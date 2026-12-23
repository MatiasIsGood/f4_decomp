// src/f4staging/f4blk_142680000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <memory>
#include <utility>
#include <xutility>
#include <algorithm>
#include <xmemory>
#include <vector>

// @f4 0x142687040
namespace f4m_142687040 {
extern "C" void* (*DAT_1465a34b8)(unsigned long long);

// The constructor has no decorated name in the symbol map; putting the
// placeholder address in a namespace makes its mangled name bind to it.
namespace FUN_142685f00 {
struct Obj {
    Obj(void* a1, void* a2, int value, void* a4);
};
}

// FUN_142687040: 116 bytes. Allocate a 0x22668-byte request and construct it.
// src: reasoned -- twin of 0x1426110b0 (identical allocation/EH frame and
// disassembly); the third parameter points to an int read into the ctor's arg.
void* FUN_142687040(void* a1, void* a2, int const* a3, void* a4)
{
    return ::new (DAT_1465a34b8(0x22668)) FUN_142685f00::Obj(a1, a2, *a3, a4);
}
}   // namespace f4m_142687040

// @f4 0x1426870c0
namespace f4m_1426870c0 {
extern void* (*DAT_1465a34b8)(size_t size);

struct Pair16
{
    void* a;
    void* b;
};

class Object_FUN_14263fab0
{
public:
    static void* operator new(size_t, void* p) throw() { return p; }
    static void operator delete(void*, void*) {}
    Object_FUN_14263fab0(void* p1, void* p2, Pair16 p3, void* p4);
    char data[0x22668];
};

Object_FUN_14263fab0* FUN_1426870c0(void* p1, void* p2, const Pair16& p3, void* p4)
{
    void* memory = DAT_1465a34b8(sizeof(Object_FUN_14263fab0));
    return new (memory) Object_FUN_14263fab0(p1, p2, p3, p4);
}
}   // namespace f4m_1426870c0

// @f4 0x142687150
namespace f4m_142687150 {
struct OwnedBlock_142687150
{
    void* data;       
    void* unk08;      
    void* unk10;      
};

extern void (*DAT_1465a34c0)(void*);

void FUN_142687150(OwnedBlock_142687150* block)
{
    if (block != nullptr)
    {
        if (block->data != nullptr)
        {
            DAT_1465a34c0(block->data);
            block->data = nullptr;
            block->unk08 = nullptr;
            block->unk10 = nullptr;
        }
    }
}
}   // namespace f4m_142687150

// @f4 0x1426871a0
namespace f4m_1426871a0 {
struct CharVec_1426871a0 {
    char* first;
    char* last;
    char* end;

    CharVec_1426871a0() : first(0), last(0), end(0) {}
    ~CharVec_1426871a0();
    void clear() { last = first; }
};

template <class T, int N>
class FixedString_1426871a0;

void FUN_1426891b0(FixedString_1426871a0<char, 128>* self, const char* str);

template <class T, int N>
class FixedString_1426871a0 {
public:
    FixedString_1426871a0(const T* str)
        : vec(), length(0) {
        buffer[0] = 0;
        vec.clear();
        FUN_1426891b0(this, str);
    }

    CharVec_1426871a0 vec;
    unsigned long long length;
    T buffer[N];
};

typedef FixedString_1426871a0<char, 128> FixedStringA_1426871a0;

FixedStringA_1426871a0* FUN_1426871a0(void* mem, const char** str)
{
    return new (mem) FixedStringA_1426871a0(*str);
}
}   // namespace f4m_1426871a0

// @f4 0x142687200
namespace f4m_142687200 {
// A bnet fixed-buffer string; its move constructor is FUN_1426885f0.
struct FixedString_142687200;

FixedString_142687200* FUN_1426885f0(FixedString_142687200* a_this, FixedString_142687200& a_source);

struct FixedString_142687200 {
    char* m_begin;
    char* m_end;
    char* m_capacityEnd;
    uint64_t m_size;
    char m_buffer;

    FixedString_142687200(FixedString_142687200&& a_source) { FUN_1426885f0(this, a_source); }
};

// Move-constructs a string into the memory at a_memory; returns it, or null when a_memory is null.
FixedString_142687200* FUN_142687200(void* a_memory, FixedString_142687200&& a_source)
{
    return new (a_memory) FixedString_142687200(static_cast<FixedString_142687200&&>(a_source));
}
}   // namespace f4m_142687200

// @f4 0x142687240
namespace f4m_142687240 {
namespace bnet {

class BaseTarget_142687240 {};
class DerivedSource_142687240 : public BaseTarget_142687240 {};

template <class T>
class UniquePtr {
public:
    typedef void (*DeleterFn)(T*);
    UniquePtr(T* apPtr, DeleterFn apDeleter) : m_ptr(apPtr), m_deleter(apDeleter) {}
    UniquePtr(UniquePtr&& arOther) : m_ptr(arOther.m_ptr), m_deleter(arOther.m_deleter) { arOther.m_ptr = 0; }
    ~UniquePtr() {
        if (m_deleter) {
            m_deleter(m_ptr);
        }
        m_ptr = 0;
    }
    T* Release() {
        T* p = m_ptr;
        m_ptr = 0;
        m_deleter = 0;
        return p;
    }

protected:
    template <class TargetT, class SourceT>
    static UniquePtr<TargetT> StaticCast(UniquePtr<SourceT>&& ptr, void (*newDeleter)(TargetT*));

public:
    T* m_ptr;
    DeleterFn m_deleter;
};

} // namespace bnet

// Moves ownership from a derived bnet::UniquePtr to a base bnet::UniquePtr with a new deleter.
bnet::UniquePtr<bnet::BaseTarget_142687240> FUN_142687240(
    bnet::UniquePtr<bnet::DerivedSource_142687240>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_142687240*))
{
    bnet::UniquePtr<bnet::DerivedSource_142687240> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_142687240>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_142687240>(static_cast<bnet::BaseTarget_142687240*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_142687240

// @f4 0x142687270
namespace f4m_142687270 {
extern const char DAT_142587520[];
void FUN_142687240(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* FUN_142687270(void* self, void* input, const void*, uintptr_t key)
{
    FUN_142687240(self, input, DAT_142587520, key, 0);
    return self;
}
}   // namespace f4m_142687270

// @f4 0x1426872a0
namespace f4m_1426872a0 {
// src: PDB 1.10.155
namespace bnet {
namespace VCCS {
namespace Wallet {
class PurchaseResult;
}
}
class HttpResponseInfo;
class UgcMtxPurchaseFlow;
template <class Result, class Info> class Callback {};
template <class Base, class Owner> class CallbackBind : public Base {};
template <class T> class UniquePtr;

typedef Callback<UniquePtr<VCCS::Wallet::PurchaseResult>, HttpResponseInfo> PurchaseCallback;
typedef CallbackBind<PurchaseCallback, UgcMtxPurchaseFlow> BoundCallback;

// src: reasoned specialization of UniquePtr<PurchaseCallback>.
// The out-of-line destructor is identified by its function placeholder.
class PurchaseCallbackPtr_dtor_FUN_1425d3b30 {
public:
    PurchaseCallbackPtr_dtor_FUN_1425d3b30(PurchaseCallback* object, void (*destroy)(PurchaseCallback*)) : ptr(object), deleter(destroy) {}
    PurchaseCallback* ptr;
    void (*deleter)(PurchaseCallback*);

    ~PurchaseCallbackPtr_dtor_FUN_1425d3b30();
};
typedef PurchaseCallbackPtr_dtor_FUN_1425d3b30 PurchaseCallbackPtr;

template <>
class UniquePtr<BoundCallback> {
public:
    __forceinline explicit UniquePtr(UniquePtr&& other) : ptr(other.ptr), deleter(other.deleter) { other.ptr = 0; }
    BoundCallback* Release()
    {
        BoundCallback* object = ptr;
        ptr = 0;
        return object;
    }
    BoundCallback* ptr;
    void (*deleter)(BoundCallback*);

    ~UniquePtr() {
        if (ptr)
            deleter(ptr);
    }

    static PurchaseCallbackPtr StaticCast(UniquePtr&& src, void (*deleter)(PurchaseCallback*));
};

// src: PDB 1.10.155
PurchaseCallbackPtr UniquePtr<BoundCallback>::StaticCast(UniquePtr&& src,
                                                        void (*deleter)(PurchaseCallback*)) {
    UniquePtr owner(static_cast<UniquePtr&&>(src));
    return PurchaseCallbackPtr(owner.Release(), deleter);
}
}
}   // namespace f4m_1426872a0

// @f4 0x1426872d0
namespace f4m_1426872d0 {
struct Request1426872d0;
// The completion callback.
void FUN_1425cd280(void* result);
// Base constructor: (request, name, callback, context, flags).
void FUN_1426872a0(Request1426872d0* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request1426872d0 {
    Request1426872d0* FUN_1426872d0(void* name, void* unused, void* context);
};

// Constructor: the base request with FUN_1425cd280 as its callback.
Request1426872d0* Request1426872d0::FUN_1426872d0(void* name, void* unused, void* context)
{
    FUN_1426872a0(this, name, FUN_1425cd280, context, 0);
    return this;
}
}   // namespace f4m_1426872d0

// @f4 0x142687330
namespace f4m_142687330 {
extern "C" void (__fastcall* DAT_1465a34c0)(void* p);

struct _142687330_Item {
    void* a;
    void* b;
    void* c;
    uint8_t tail[0x28];
};

// src: reasoned name
void __fastcall DestroyRange_142687330(_142687330_Item* first, _142687330_Item* last) {
    for (_142687330_Item* it = first; it != last; ++it) {
        if (it && it->a) {
            DAT_1465a34c0(it->a);
            it->a = 0;
            it->b = 0;
            it->c = 0;
        }
    }
}
}   // namespace f4m_142687330

// @f4 0x142687390
namespace f4m_142687390 {
extern "C" void (__fastcall* DAT_1465a34c0)(void* p);

struct _142687390_Item {
    void* a;
    void* b;
    void* c;
    uint8_t tail[0x28];
};

// src: reasoned name
void __fastcall DestroyRange_142687390(_142687390_Item* first, _142687390_Item* last) {
    for (_142687390_Item* it = first; it != last; ++it) {
        if (it && it->a) {
            DAT_1465a34c0(it->a);
            it->a = 0;
            it->b = 0;
            it->c = 0;
        }
    }
}
}   // namespace f4m_142687390

// @f4 0x142687480
namespace f4m_142687480 {
struct ArrayBuffer
{
    void* data;
    uint64_t unknown008;
    uint64_t unknown010;
};

typedef void (*DataReleaser)(void* data);

extern DataReleaser DAT_1465a34c0;

void FUN_142687480(void* object, void* context, ArrayBuffer* buffer)
{
    if (buffer != NULL)
    {
        if (buffer->data != NULL)
        {
            DAT_1465a34c0(buffer->data);
            buffer->data = NULL;
            buffer->unknown008 = 0;
            buffer->unknown010 = 0;
        }
    }
}
}   // namespace f4m_142687480

// @f4 0x1426874b0
namespace f4m_1426874b0 {

extern void FUN_1426891b0(void* object, void* value);

struct TextStorage {
    TextStorage() : first(0), last(0), end(0) {}
    ~TextStorage();

    char* first;
    char* last;
    char* end;
};

struct Text_1426874b0 {
    Text_1426874b0(void* value)
    {
        length = 0;
        local[0] = 0;
        storage.last = storage.first;
        FUN_1426891b0(this, value);
    }

    TextStorage storage;
    size_t length;
    char local[8];
};

void FUN_1426874b0(void* a1, void* a2, void* dest, void* src)
{
    ::new (dest) Text_1426874b0(*(void**)src);
}

}   // namespace f4m_1426874b0

// @f4 0x142687500
namespace f4m_142687500 {
// A bnet fixed-buffer string; its move constructor is FUN_1426885f0.
struct FixedString_142687200;

FixedString_142687200* FUN_1426885f0(FixedString_142687200* a_this, FixedString_142687200& a_source);

struct FixedString_142687200 {
    char* m_begin;
    char* m_end;
    char* m_capacityEnd;
    uint64_t m_size;
    char m_buffer;

    FixedString_142687200(FixedString_142687200&& a_source) { FUN_1426885f0(this, a_source); }
};

// The string's allocator (stateless, without a construct member of its own).
struct StringAllocator_142687500
{
};

// std::_Alloc_construct's default path for an allocator without construct: a placement new of the string at
// a_where, moved from a_value (nothing when a_where is null). The tag and the allocator are not used.
void FUN_142687500(std::_Wrap_int, StringAllocator_142687500&, FixedString_142687200* a_where, FixedString_142687200&& a_value)
{
    ::new (static_cast<void*>(a_where)) FixedString_142687200(std::forward<FixedString_142687200>(a_value));
}
}   // namespace f4m_142687500

// @f4 0x142687530
namespace f4m_142687530 {
// 64-byte element stored by the vector this insert works on.
struct Element64
{
    void* value[8];
};

// Iterator category of the inserted range; it carries no state.
struct ForwardTag
{
};

// Position handed to the insert; it holds the element to insert in front of.
struct ConstIterator
{
    Element64* target;
};

// Allocator handed to the element copy helpers; it carries no state, so its
// temporary is a single byte that nothing writes.
struct ElementAlloc
{
};

extern unsigned __int64 DAT_1465a34b8;
extern unsigned __int64 DAT_1465a34c0;
extern const char DAT_142c67f50[];

struct Element64Vector;

Element64* FUN_142687b50(Element64* first, Element64* last, Element64* dest,
                         ElementAlloc* alloc, void* reserved, ElementAlloc tag);
Element64* FUN_142687a20(char** first, char** last, Element64* dest,
                         ElementAlloc* alloc, ElementAlloc tag);
void FUN_142687890(Element64* first, Element64* mid, Element64* last,
                   __int64* distance, Element64* value);
void FUN_142689ce0(Element64Vector* owner, Element64* first, Element64* last);

struct Element64Vector
{
    Element64* first;
    Element64* last;
    Element64* end;

    unsigned __int64 size() const
    {
        return last - first;
    }

    unsigned __int64 capacity() const
    {
        return end - first;
    }

    unsigned __int64 unused() const
    {
        return end - last;
    }

    unsigned __int64 maxSize() const
    {
        return (unsigned __int64)-1 / sizeof(Element64);
    }

    unsigned __int64 growTo(unsigned __int64 count) const
    {
        unsigned __int64 cap = capacity();

        cap = maxSize() - cap / 2 < cap ? 0 : cap + cap / 2;
        if (cap < count)
            cap = count;
        return cap;
    }

    Element64* allocate(unsigned __int64 count) const
    {
        return (Element64*)((void* (*)(unsigned __int64))DAT_1465a34b8)(count * sizeof(Element64));
    }

    void deallocate(Element64* block) const
    {
        ((void (*)(Element64*))DAT_1465a34c0)(block);
    }

    Element64* moveRange(Element64* from, Element64* to, Element64* dest, ElementAlloc* alloc) const
    {
        return FUN_142687b50(from, to, dest, alloc, 0, *alloc);
    }

    Element64* copyRange(char** from, char** to, Element64* dest, ElementAlloc* alloc) const
    {
        return FUN_142687a20(from, to, dest, alloc, *alloc);
    }

    void FUN_142687530(ConstIterator where, char** from, char** to, ForwardTag tag);
};

// Inserts the pointers of [from, to) in front of where.  The elements they name
// are appended past the end and rotated into place when the spare capacity is
// enough, otherwise a bigger block is built and the old one released.
// src: PDB 1.10.155
void Element64Vector::FUN_142687530(ConstIterator where, char** from, char** to, ForwardTag tag)
{
    unsigned __int64 count = to - from;
    ElementAlloc alloc;

    if (count == 0)
        return;

    if (unused() < count)
    {
        if (maxSize() - size() < count)
            std::_Xlength_error(DAT_142c67f50);

        unsigned __int64 newCapacity = growTo(size() + count);
        Element64* newvec = allocate(newCapacity);
        Element64* pos = newvec;

        try
        {
            pos = moveRange(first, where.target, newvec, &alloc);
            pos = copyRange(from, to, pos, &alloc);
            moveRange(where.target, last, pos, &alloc);
        }
        catch (...)
        {
            FUN_142689ce0(this, newvec, pos);
            deallocate(newvec);
            throw;
        }

        count += size();
        if (first != 0)
        {
            FUN_142689ce0(this, first, last);
            deallocate(first);
        }

        end = newvec + newCapacity;
        last = newvec + count;
        first = newvec;
    }
    else
    {
        copyRange(from, to, last, &alloc);

        Element64* newLast = last + count;
        if (where.target != last && last != newLast)
            FUN_142687890(where.target, last, newLast, 0, 0);
        last += count;
    }
}
}   // namespace f4m_142687530

// @f4 0x142687770
namespace f4m_142687770 {
extern void (*DAT_1465a34c0)(void*);

struct DynamicCharacters {
    char* first;
    char* last;
    char* limit;

    void Release() {
        if (first) {
            DAT_1465a34c0(first);
            first = nullptr;
            last = nullptr;
            limit = nullptr;
        }
    }
    DynamicCharacters& operator=(DynamicCharacters&& source) {
        if (this != &source) {
            Release();
            first = source.first;
            last = source.last;
            limit = source.limit;
            source.first = nullptr;
            source.last = nullptr;
            source.limit = nullptr;
        }
        return *this;
    }
};
struct DynFixedString_142689220 {
    DynamicCharacters heap;
    size_t length;
    char local[32];
    void Append(const char*, size_t);
    size_t Capacity() const { return heap.limit - heap.first; }
    const char* Data() const { return Capacity() ? heap.first : local; }
    void Clear() {
        length = 0;
        local[0] = 0;
        heap.last = heap.first;
    }
    DynFixedString_142689220& operator=(DynFixedString_142689220&& source) {
        Clear();
        if (source.Capacity()) {
            heap = std::move(source.heap);
            length = source.length;
        } else {
            Append(source.Data(), source.length);
        }
        source.Clear();
        return *this;
    }
};
typedef DynFixedString_142689220 String;
static_assert(sizeof(String) == 64, "fixed string stride");

// src: the bound append helper and the forward traversal of consecutive string objects.
String* FUN_142687770(String* first, String* last, String* destination)
{
    for (; first != last; ++first, ++destination)
        *destination = std::move(*first);
    return destination;
}
}   // namespace f4m_142687770

// @f4 0x142687870
namespace f4m_142687870 {
void FUN_142687890(void* apA, void* apB, void* apC, int aiD, void* apE);

void FUN_142687870(void* apA, void* apB, void* apC)
{
	FUN_142687890(apA, apB, apC, 0, 0);
}
}   // namespace f4m_142687870

// @f4 0x142687890
namespace f4m_142687890 {
namespace stub64 {
struct Elem64 { char data[64]; };
}
void FUN_142688160(stub64::Elem64* a, stub64::Elem64* b);
namespace stub64 {
inline void swap(Elem64& a, Elem64& b) { FUN_142688160(&a, &b); }
}

// src: PC_PDB_2019 0x142687890
template void std::_Rotate<stub64::Elem64*, __int64, stub64::Elem64>(stub64::Elem64*, stub64::Elem64*, stub64::Elem64*, __int64*, stub64::Elem64*);
}   // namespace f4m_142687890

// @f4 0x142687970
namespace f4m_142687970 {
struct Element_142687970;

// The vector's allocator (empty, returned by value) and the iterator-category tag (empty, passed by value).
struct ElementAllocator_142687970
{
};

struct NonscalarTag_142687970
{
};

inline NonscalarTag_142687970 PointerCategory_142687970(Element_142687970*, Element_142687970*)
{
	NonscalarTag_142687970 category;
	return category;
}

Element_142687970* FUN_142687a20(Element_142687970* a_first, Element_142687970* a_last, Element_142687970* a_dest,
	ElementAllocator_142687970& a_allocator, NonscalarTag_142687970 a_tag);

// A vector of elements (VC2012 std::vector shape): copies a range into raw storage.
struct ElementVector_142687970
{
	Element_142687970* m_first;
	Element_142687970* m_last;
	Element_142687970* m_end;

	ElementAllocator_142687970 GetAllocator() const { return ElementAllocator_142687970(); }

	Element_142687970* FUN_142687970(Element_142687970* a_first, Element_142687970* a_last, Element_142687970* a_dest);
};

// Copies [a_first, a_last) into the uninitialised storage at a_dest with the vector's allocator (the shape of
// std::vector::_Ucopy) and returns the end of the copy.
Element_142687970* ElementVector_142687970::FUN_142687970(Element_142687970* a_first, Element_142687970* a_last,
	Element_142687970* a_dest)
{
	ElementAllocator_142687970 allocator = GetAllocator();
	return FUN_142687a20(a_first, a_last, a_dest, allocator, PointerCategory_142687970(a_first, a_dest));
}
}   // namespace f4m_142687970

// @f4 0x1426879a0
namespace f4m_1426879a0 {
extern __int64 FUN_142687af0(char** first, char** last, char** dest,
                             void* alloc, char** constructed,
                             std::_Nonscalar_ptr_iterator_tag scalarTag);

// Moves a null-terminated range of pointers to uninitialized storage.
// The wrapped allocator handed along keeps no per-instance state, so its
// temporary starts uninitialized; the scalar path is reported with no
// pre-constructed element.  // src: reasoned
__int64 FUN_1426879a0(__int64 context, char** first, char** last, char** dest)
{
    char wrapState[16];
    return FUN_142687af0(first, last, dest, wrapState, (char**)0,
                         std::_Nonscalar_ptr_iterator_tag());
}
}   // namespace f4m_1426879a0

// @f4 0x1426879d0
namespace f4m_1426879d0 {
struct Tag
{
};
void FUN_142687b50(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void FUN_1426879d0(void* apThis, void* apA, void* apB, void* apC)
{
	Tag kTag;
	FUN_142687b50(apA, apB, apC, &kTag, 0, kTag);
}
}   // namespace f4m_1426879d0

// @f4 0x142687a20
namespace f4m_142687a20 {
namespace bnet
{
    enum LoggerSeverity
    {
        kSeverityError = 4
    };

    class BdkMemoryLogT;

    struct Logger
    {
        template <class T>
        static void Log(LoggerSeverity a_severity, const char* a_tag, ...);
    };
}

struct LoggerState_142687a20
{
    int unk00;
    int unk04;
};

extern void* DAT_1465a22c8;
extern const char DAT_1430383c0[];
extern LoggerState_142687a20 DAT_1438b09d4;
unsigned long long FUN_14259b740(const char* a_text);
extern "C" void FUN_142687f40(void* alloc, void* elem);

struct Vec_142687a20
{
    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;

    Vec_142687a20() : unk00(0), unk08(0), unk10(0) {}
    ~Vec_142687a20();
    void clear() { unk08 = unk00; }
};

struct DynFixedString_142689220
{
    DynFixedString_142689220(const char* a_text) : vec(), len(0)
    {
        unk20 = 0;
        vec.clear();
        if (a_text == 0) {
            if (DAT_1465a22c8 && DAT_1438b09d4.unk00 <= 4 && DAT_1438b09d4.unk04 >= 0)
                bnet::Logger::Log<bnet::BdkMemoryLogT>(bnet::kSeverityError, DAT_1430383c0, "Appending FixedString with nullptr");
        } else {
            Append(a_text, FUN_14259b740(a_text));
        }
    }

    void Append(const char* a_text, unsigned long long a_size);

    Vec_142687a20 vec;
    unsigned long long len;
    unsigned char unk20;
    unsigned char unk21;
    unsigned char unk22;
    unsigned char unk23;
    unsigned int unk24;
    unsigned long long unk28;
    unsigned long long unk30;
    unsigned long long unk38;
};

struct Allocator_142687a20
{
    void destroy(DynFixedString_142689220* a_string) { FUN_142687f40(this, a_string); }
};

DynFixedString_142689220* FUN_142687a20(const char* const* first, const char* const* last, DynFixedString_142689220* output, Allocator_142687a20& a_alloc)
{
    DynFixedString_142689220* next = output;
    try {
        for (; first != last; ++output, ++first)
            new (output) DynFixedString_142689220(*first);
    } catch (...) {
        for (; next != output; ++next)
            a_alloc.destroy(next);
        throw;
    }
    return output;
}
}   // namespace f4m_142687a20

// @f4 0x142687af0
namespace f4m_142687af0 {
// addr: 0x1425e85f0
// src: Fallout copy helper

void* FUN_142687af0(const uint64_t* begin, const uint64_t* end, uint64_t* output)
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
}   // namespace f4m_142687af0

// @f4 0x142687b30
namespace f4m_142687b30 {
struct NonscalarPtrIteratorTag {};

void* FUN_142687af0(void* first, void* last, void* dest, void* allocator, void* category, NonscalarPtrIteratorTag tag);

// src: reasoned name (std::_Uninitialized_copy: forwards to the range copy with its iterator-category arguments)
void* UninitializedCopy_142687b30(void* first, void* last, void* dest, void* allocator)
{
    return FUN_142687af0(first, last, dest, allocator, 0, NonscalarPtrIteratorTag());
}
}   // namespace f4m_142687b30

// @f4 0x142687b50
namespace f4m_142687b50 {
// src: shared symbol map (move constructor)
class FixedStringMove_1426885f0
{
public:
    FixedStringMove_1426885f0(FixedStringMove_1426885f0&& other);

private:
    uint64_t storage[8];
};

typedef FixedStringMove_1426885f0 FixedString;

struct StringRangeAllocator_142687b50;
void FUN_142687f40(StringRangeAllocator_142687b50* allocator, FixedString* value);

inline void ConstructMovedString(FixedString* where, FixedString&& value)
{
    ::new (static_cast<void*>(where)) FixedString(static_cast<FixedString&&>(value));
}

// Move-constructs a range, rolling back the constructed prefix if a move throws.
FixedString* FUN_142687b50(FixedString* first, FixedString* last, FixedString* dest,
                           StringRangeAllocator_142687b50& allocator)
{
    FixedString* next = dest;
    try {
        for (; first != last; ++dest, ++first)
            ConstructMovedString(dest, static_cast<FixedString&&>(*first));
    } catch (...) {
        for (; next != dest; ++next)
            FUN_142687f40(&allocator, next);
        throw;
    }
    return dest;
}
}   // namespace f4m_142687b50

// @f4 0x142687bb0
namespace f4m_142687bb0 {
struct Tag
{
};
void FUN_142687a20(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void FUN_142687bb0(void* apA, void* apB, void* apC, void* apD)
{
	Tag kTag;
	FUN_142687a20(apA, apB, apC, apD, kTag);
}
}   // namespace f4m_142687bb0

// @f4 0x142687bd0
namespace f4m_142687bd0 {
struct NonscalarPtrIteratorTag {};

void* FUN_142687af0(void* first, void* last, void* dest, void* allocator, void* category, NonscalarPtrIteratorTag tag);

// src: reasoned name (std::_Uninitialized_copy: forwards to the range copy with its iterator-category arguments)
void* UninitializedCopy_142687bd0(void* first, void* last, void* dest, void* allocator)
{
    return FUN_142687af0(first, last, dest, allocator, 0, NonscalarPtrIteratorTag());
}
}   // namespace f4m_142687bd0

// @f4 0x142687bf0
namespace f4m_142687bf0 {
// FUN_142687bf0: passes its four arguments on to FUN_142687b50 with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag_142687bf0 {
};

void FUN_142687b50(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag_142687bf0 a_tag);

void FUN_142687bf0(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag_142687bf0 tag;
    FUN_142687b50(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace f4m_142687bf0

// @f4 0x142687c40
namespace f4m_142687c40 {
extern void (*DAT_1465a34c0)(void* apBlock);   // the library's deallocator
extern void* (*DAT_1465a34b8)(size_t auiSize);   // the library's allocator

namespace bnet {

namespace _impl {

// The library's allocator: the deallocator above and its allocator counterpart.
template <class T>
class StdAllocator {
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

    pointer address(reference arValue) const { return &arValue; }
    pointer allocate(size_type auiCount) { return static_cast<pointer>(DAT_1465a34b8(auiCount * sizeof(T))); }
    void deallocate(pointer apBlock, size_type) { DAT_1465a34c0(apBlock); }
    size_type max_size() const { return size_t(-1) / sizeof(T); }
    template <class U, class A> void construct(U* apWhere, A&& arValue) { ::new (static_cast<void*>(apWhere)) U(std::forward<A>(arValue)); }
    template <class U> void destroy(U* apWhere) { apWhere->~U(); }
};

template <class T, class U>
bool operator==(const StdAllocator<T>&, const StdAllocator<U>&) { return true; }
template <class T, class U>
bool operator!=(const StdAllocator<T>&, const StdAllocator<U>&) { return false; }

}  // namespace _impl

enum LoggerSeverity {
    kLoggerSeverity_Error = 4
};

class BdkMemoryLogT;

// The library's logger.
class Logger {
public:
    template <class T>
    static void Log(LoggerSeverity aeSeverity, const char* apCategory, ...);
};

}  // namespace bnet

extern void* DAT_1465a22c8;          // the log sink, when one is set
extern int DAT_1438b09d4;            // the most severe level that is logged
extern int DAT_1438b09d8;            // the logging threshold
extern const char DAT_1430383c0[];   // the library's log category

unsigned __int64 FUN_14259b740(const char* apText);   // std::char_traits<char>::length

// The map's DynFixedString_142689220: a FixedString of 32 characters.
class DynFixedString_142689220 {
public:
    DynFixedString_142689220(const char* apText) : uiLength(0)
    {
        acBuffer[0] = 0;
        Clear();
        Append(apText);
    }
    void Clear()
    {
        uiLength = 0;
        acBuffer[0] = 0;
        kHeap.clear();
    }
    void Append(const char* apText)
    {
        if (!apText) {
            if (DAT_1465a22c8 && DAT_1438b09d4 <= bnet::kLoggerSeverity_Error && DAT_1438b09d8 >= 0)
                bnet::Logger::Log<bnet::BdkMemoryLogT>(bnet::kLoggerSeverity_Error, DAT_1430383c0, "Appending FixedString with nullptr");
        } else {
            Append(apText, FUN_14259b740(apText));
        }
    }
    void Append(const char* apText, unsigned __int64 auiLength);

    std::vector<char, bnet::_impl::StdAllocator<char> > kHeap;
    unsigned __int64 uiLength;
    char acBuffer[0x20];
};

typedef std::vector<DynFixedString_142689220, bnet::_impl::StdAllocator<DynFixedString_142689220> > StringVector_142687c40;

// A FixedVector of four fixed strings: the heap vector, the count and the strings in place.
struct StringArray_142687c40 {
    bool IsUsingStaticBuffer() const { return &*kHeap.begin() == &*kHeap.end(); }

    StringVector_142687c40 kHeap;
    unsigned __int64 uiCount;
    DynFixedString_142689220 acStatic[4];
};

void FUN_142689490(StringArray_142687c40* apArray);                                         // destroys the strings in place
void FUN_14268a1c0(StringVector_142687c40* apHeap);                                         // the heap vector's clear
void FUN_142687530(StringVector_142687c40* apHeap, DynFixedString_142689220* apWhere, const char* const* apFirst,
    const char* const* apLast, std::random_access_iterator_tag);                            // the heap vector's range insert

// src: reasoned name 0x142687c40: FixedVector<FixedString<32>, 4>::assign over a range of C strings.
void FUN_142687c40(StringArray_142687c40* apArray, const char* const* apFirst, const char* const* apLast)
{
    if (apArray->IsUsingStaticBuffer())
        FUN_142689490(apArray);
    else
        FUN_14268a1c0(&apArray->kHeap);
    apArray->uiCount = 0;

    const unsigned __int64 uiCount = apLast - apFirst;
    if (uiCount > (!apArray->kHeap.empty() ? apArray->kHeap.capacity() : 4)) {
        FUN_14268a1c0(&apArray->kHeap);
        FUN_142687530(&apArray->kHeap, &*apArray->kHeap.begin(), apFirst, apLast, std::_Iter_cat(apFirst));
    } else if (uiCount != 0) {
        DynFixedString_142689220* pString = apArray->acStatic;
        unsigned __int64 i = uiCount;
        while (i != 0) {
            std::_Construct(pString, *apFirst);
            ++pString;
            ++apFirst;
            --i;
        }
    }
    apArray->uiCount = uiCount;
}
}   // namespace f4m_142687c40

// @f4 0x142687da0
namespace f4m_142687da0 {
struct Element64;
struct ForwardTag
{
};

struct Element64Vector
{
    Element64* first;
    Element64* last;
    Element64* end;

    void FUN_14268a1c0();
    void FUN_142687530(Element64* where, const void* from, const void* to, ForwardTag tag);
    void FUN_142687da0(const void* from, const void* to);
};

void Element64Vector::FUN_142687da0(const void* from, const void* to)
{
    FUN_14268a1c0();
    ForwardTag tag;
    FUN_142687530(first, from, to, tag);
}
}   // namespace f4m_142687da0

// @f4 0x142687e10
namespace f4m_142687e10 {
namespace bnet
{
namespace _impl
{
template <class T>
struct StdAllocator : public std::allocator<T>
{
    template <class U>
    struct rebind
    {
        typedef StdAllocator<U> other;
    };
};
}
}

class DynFixedString
{
public:
    DynFixedString(const char* str);

    std::vector<char, bnet::_impl::StdAllocator<char> > m_heap;
    size_t m_inlineSize;
    char m_inlineBuf[32];
};

void FUN_1426891b0(void* self, const char* str);

DynFixedString::DynFixedString(const char* str)
    : m_heap()
    , m_inlineSize(0)
{
    m_inlineBuf[0] = 0;
    m_heap.clear();
    FUN_1426891b0(this, str);
}

struct Allocator_142687e10
{
    void construct(DynFixedString* ptr, const char* const& str);
};

// src: REASONED 0x142687e10
void Allocator_142687e10::construct(DynFixedString* ptr, const char* const& str)
{
    ::new ((void*)ptr) DynFixedString(str);
}

void FUN_142687e10(Allocator_142687e10* alloc, DynFixedString* ptr, const char* const& str)
{
    alloc->construct(ptr, str);
}
}   // namespace f4m_142687e10

// @f4 0x142687e60
namespace f4m_142687e60 {
// bnet-style fixed string (same shape as bnet::_impl::_detail::FixedString, PC_PDB_2019 0x1425dc310):
// std::vector<char> storage + length + inline buffer. Neutral stand-in name: this instantiation's
// Append(const char*) (FUN_1426891b0) is not in the symbol map, so the buffer size is unknown.
class FixedString_142687e60
{
public:
    FixedString_142687e60(const char* s) : m_length(0)
    {
        m_buffer[0] = 0;
        m_data.clear();
        FUN_1426891b0(s);
    }

private:
    void FUN_1426891b0(const char* s);     // Append

    std::vector<char> m_data;       // 0x00
    size_t m_length;                // 0x18
    char m_buffer[1];               // 0x20
};

// allocator construct (std allocator interface): placement-new an element from a C string
class Allocator_142687e60
{
public:
    void FUN_142687e60(FixedString_142687e60* p, const char* const& s);
};

void Allocator_142687e60::FUN_142687e60(FixedString_142687e60* p, const char* const& s)
{
    ::new ((void*)p) FixedString_142687e60(s);
}
}   // namespace f4m_142687e60

// @f4 0x142687eb0
namespace f4m_142687eb0 {
// src: PC_PDB_2019 0x142687eb0 (a std allocator construct<T> instantiation that copy-constructs in place; the PDB gives each one's exact name)
void FUN_1426885f0(void *destination, const void *source);

struct Element {
    char storage[1];
    Element(const Element &other) { FUN_1426885f0(this, &other); }
};

void FUN_142687eb0(void *allocator, Element *where, const Element &value)
{
    (void)allocator;
    ::new (static_cast<void *>(where)) Element(value);
}
}   // namespace f4m_142687eb0

// @f4 0x142687ee0
namespace f4m_142687ee0 {
// src: PC_PDB_2019 0x142687ee0 (a std allocator construct<T> instantiation that copy-constructs in place; the PDB gives each one's exact name)
void FUN_1426885f0(void *destination, const void *source);

struct Element {
    char storage[1];
    Element(const Element &other) { FUN_1426885f0(this, &other); }
};

void FUN_142687ee0(void *allocator, Element *where, const Element &value)
{
    (void)allocator;
    ::new (static_cast<void *>(where)) Element(value);
}
}   // namespace f4m_142687ee0

// @f4 0x142687f40
namespace f4m_142687f40 {
extern void* DAT_1465a34c0;

void FUN_142687f40(void* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        void* value = *((void**)((uintptr_t)apArg2));
        if (value != 0)
        {
            typedef void (*FuncType)(void*);
            FuncType func = reinterpret_cast<FuncType>(DAT_1465a34c0);
            func(value);
            *((void**)((uintptr_t)apArg2)) = nullptr;
            *((void**)((uintptr_t)apArg2 + 8)) = nullptr;
            *((void**)((uintptr_t)apArg2 + 0x10)) = nullptr;
        }
    }
}
}   // namespace f4m_142687f40

// @f4 0x142687f70
namespace f4m_142687f70 {
extern void* DAT_1465a34c0;

void FUN_142687f70(void* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        void* value = *((void**)((uintptr_t)apArg2));
        if (value != 0)
        {
            typedef void (*FuncType)(void*);
            FuncType func = reinterpret_cast<FuncType>(DAT_1465a34c0);
            func(value);
            *((void**)((uintptr_t)apArg2)) = nullptr;
            *((void**)((uintptr_t)apArg2 + 8)) = nullptr;
            *((void**)((uintptr_t)apArg2 + 0x10)) = nullptr;
        }
    }
}
}   // namespace f4m_142687f70
