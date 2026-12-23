// src/f4staging/f4blk_142680000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <memory>
#include <new>
#include <vector>

// @f4 0x14268e020
namespace f4m_14268e020 {
struct CopiedRecord;
typedef std::_Wrap_alloc<std::allocator<CopiedRecord> > RecordAllocator;
extern CopiedRecord *FUN_14268e160(const CopiedRecord *first,
    const CopiedRecord *last, CopiedRecord *destination,
    RecordAllocator &allocator, std::_Nonscalar_ptr_iterator_tag tag);
class UninitializedRangeCopier {
public:
  CopiedRecord *FUN_14268e020(const CopiedRecord *first,
      const CopiedRecord *last, CopiedRecord *destination);
};
// src: reasoned allocator-aware non-scalar range-copy dispatch.
CopiedRecord *UninitializedRangeCopier::FUN_14268e020(
    const CopiedRecord *first, const CopiedRecord *last,
    CopiedRecord *destination) {
  RecordAllocator allocator;
  std::_Nonscalar_ptr_iterator_tag tag;
  return FUN_14268e160(first, last, destination, allocator,
                     tag);
}
}   // namespace f4m_14268e020

// @f4 0x14268e050
namespace f4m_14268e050 {
struct CopiedRecord;
typedef std::_Wrap_alloc<std::allocator<CopiedRecord> > RecordAllocator;
extern CopiedRecord *FUN_14268e1d0(const CopiedRecord *first,
    const CopiedRecord *last, CopiedRecord *destination,
    RecordAllocator &allocator, std::_Nonscalar_ptr_iterator_tag tag);
class UninitializedRangeCopier {
public:
  CopiedRecord *FUN_14268e050(const CopiedRecord *first,
      const CopiedRecord *last, CopiedRecord *destination);
};
// src: reasoned allocator-aware non-scalar range-copy dispatch.
CopiedRecord *UninitializedRangeCopier::FUN_14268e050(
    const CopiedRecord *first, const CopiedRecord *last,
    CopiedRecord *destination) {
  RecordAllocator allocator;
  std::_Nonscalar_ptr_iterator_tag tag;
  return FUN_14268e1d0(first, last, destination, allocator,
                     tag);
}
}   // namespace f4m_14268e050

// @f4 0x14268e080
namespace f4m_14268e080 {
struct CopiedRecord;
typedef std::_Wrap_alloc<std::allocator<CopiedRecord> > RecordAllocator;
extern CopiedRecord *FUN_14268e240(const CopiedRecord *first,
    const CopiedRecord *last, CopiedRecord *destination,
    RecordAllocator &allocator, std::_Nonscalar_ptr_iterator_tag tag);
class UninitializedRangeCopier {
public:
  CopiedRecord *FUN_14268e080(const CopiedRecord *first,
      const CopiedRecord *last, CopiedRecord *destination);
};
// src: reasoned allocator-aware non-scalar range-copy dispatch.
CopiedRecord *UninitializedRangeCopier::FUN_14268e080(
    const CopiedRecord *first, const CopiedRecord *last,
    CopiedRecord *destination) {
  RecordAllocator allocator;
  std::_Nonscalar_ptr_iterator_tag tag;
  return FUN_14268e240(first, last, destination, allocator,
                     tag);
}
}   // namespace f4m_14268e080

// @f4 0x14268e0b0
namespace f4m_14268e0b0 {
void FUN_14268e2a0(uintptr_t a, uintptr_t b, uintptr_t c, uint8_t* d, uint64_t e, uint8_t f);

void FUN_14268e0b0(uintptr_t a, uintptr_t b, uintptr_t c, uintptr_t d)
{
    uint64_t holder;
    uint8_t* p = reinterpret_cast<uint8_t*>(&holder);
    FUN_14268e2a0(b, c, d, p, 0, *p);
}
}   // namespace f4m_14268e0b0

// @f4 0x14268e0f0
namespace f4m_14268e0f0 {
void FUN_14268ec60(void* dst, void* src);
extern "C" void FUN_142621780(void* alloc, void* elem);

struct Elem_14268e0f0 {
    uint8_t unk00[0x4f8];
    __forceinline Elem_14268e0f0(Elem_14268e0f0& o) { FUN_14268ec60(this, &o); }
};

struct Alloc_14268e0f0 {
    void destroy(Elem_14268e0f0* p) { FUN_142621780(this, p); }
};

Elem_14268e0f0* FUN_14268e0f0(Elem_14268e0f0* _First, Elem_14268e0f0* _Last, Elem_14268e0f0* _Dest, Alloc_14268e0f0& _Al) {
    Elem_14268e0f0* _Next = _Dest;
    try {
        for (; _First != _Last; ++_Dest, ++_First) {
            ::new (_Dest) Elem_14268e0f0(*_First);
        }
    } catch (...) {
        for (; _Next != _Dest; ++_Next) {
            _Al.destroy(_Next);
        }
        throw;
    }
    return _Dest;
}
}   // namespace f4m_14268e0f0

// @f4 0x14268e160
namespace f4m_14268e160 {
extern void (*DAT_1465a34c0)(void* p);   // the Bethesda.net free function

// src: unknown helper called by the original cleanup funclet (no name in f4decomp_symbols.json)
void FUN_14268b180(void* alloc, void* value);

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

        void destroy(T* p) { FUN_14268b180(this, p); }
    };

    // src: RTTI (bnet::_impl::FixedString<N, ..., Alloc>, reduced)
    template <unsigned int N>
    class FixedString
    {
    public:
        ~FixedString()
        {
            if (m_begin)
            {
                DAT_1465a34c0(m_begin);
                m_begin = 0;
                m_end = 0;
                m_capacity = 0;
            }
        }

        char* m_begin;      // 00 heap text once it no longer fits m_local
        char* m_end;        // 08
        char* m_capacity;   // 10
        size_t m_length;    // 18
        char m_local[N];    // 20
    };
}
}

// src: placeholder for the 0x14268ed30 copy constructor (its real symbol is bound to that address)
struct FUN_14268ed30
{
    FUN_14268ed30(const FUN_14268ed30& other);

    bnet::_impl::FixedString<40> m_name;     // 000
    bnet::_impl::FixedString<304> m_value;   // 048
};

namespace bnet
{
    class HttpField : public FUN_14268ed30
    {
    };
}

template bnet::HttpField* std::_Uninit_copy<const bnet::HttpField*, bnet::HttpField*, bnet::_impl::StdAllocator<bnet::HttpField> >(
    const bnet::HttpField*, const bnet::HttpField*, bnet::HttpField*, std::_Wrap_alloc<bnet::_impl::StdAllocator<bnet::HttpField> >&,
    std::_Nonscalar_ptr_iterator_tag);
}   // namespace f4m_14268e160

// @f4 0x14268e1d0
namespace f4m_14268e1d0 {
void FUN_14268f020(void* dst, void* src);
extern "C" void FUN_14268b240(void* alloc, void* elem);

struct Elem_14268e1d0 {
    uint8_t unk00[0x298];
    __forceinline Elem_14268e1d0(Elem_14268e1d0& o) { FUN_14268f020(this, &o); }
};

struct Alloc_14268e1d0 {
    void destroy(Elem_14268e1d0* p) { FUN_14268b240(this, p); }
};

Elem_14268e1d0* FUN_14268e1d0(Elem_14268e1d0* _First, Elem_14268e1d0* _Last, Elem_14268e1d0* _Dest, Alloc_14268e1d0& _Al) {
    Elem_14268e1d0* _Next = _Dest;
    try {
        for (; _First != _Last; ++_Dest, ++_First) {
            ::new (_Dest) Elem_14268e1d0(*_First);
        }
    } catch (...) {
        for (; _Next != _Dest; ++_Next) {
            _Al.destroy(_Next);
        }
        throw;
    }
    return _Dest;
}
}   // namespace f4m_14268e1d0

// @f4 0x14268e240
namespace f4m_14268e240 {
// src: Copy constructor symbol and element stride. Record contents are opaque.
class RequestRecord
{
public:
    RequestRecord(const RequestRecord&);
    ~RequestRecord();

private:
    std::aligned_storage<0x710, 8>::type data;
};

void FUN_142622850(RequestRecord* record);

// src: PDB 1.10.155
// std::_Uninit_copy for non-scalar pointers. The copy constructor identifies RequestRecord.
RequestRecord* FUN_14268e240(RequestRecord* first, RequestRecord* last,
    RequestRecord* destination, std::_Wrap_alloc<std::allocator<RequestRecord> >& allocator,
    std::_Nonscalar_ptr_iterator_tag)
{
    RequestRecord* begin = destination;
    try
    {
        // Q14: Advance the constructed range before advancing the source.
        for (; first != last; ++destination, ++first)
            allocator.construct(destination, *first);
    }
    catch (...)
    {
        for (; begin != destination; ++begin)
            if (begin)
                FUN_142622850(begin);
        throw;
    }
    return destination;
}
}   // namespace f4m_14268e240

// @f4 0x14268e2a0
namespace f4m_14268e2a0 {
extern "C" void FUN_14268c030(void*);

namespace FUN_14268ede0 {
struct Elem {
    uint8_t data[0x4bd8];
    Elem(const Elem& other);
    ~Elem() { FUN_14268c030(this); }
};
} // namespace FUN_14268ede0

FUN_14268ede0::Elem* FUN_14268e2a0(
    FUN_14268ede0::Elem* first,
    FUN_14268ede0::Elem* last,
    FUN_14268ede0::Elem* dest) {
    FUN_14268ede0::Elem* next = dest;
    try {
        for (; first != last; ++dest, ++first) {
            ::new (static_cast<void*>(dest)) FUN_14268ede0::Elem(*first);
        }
    } catch (...) {
        for (; next != dest; ++next) {
            if (next) {
                next->~Elem();
            }
        }
        throw;
    }
    return dest;
}
}   // namespace f4m_14268e2a0

// @f4 0x14268e300
namespace f4m_14268e300 {
struct Tag
{
};
void FUN_14268e0f0(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void FUN_14268e300(void* apA, void* apB, void* apC, void* apD)
{
	Tag kTag;
	FUN_14268e0f0(apA, apB, apC, apD, kTag);
}
}   // namespace f4m_14268e300

// @f4 0x14268e320
namespace f4m_14268e320 {
struct Tag
{
};
void FUN_14268e160(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void FUN_14268e320(void* apA, void* apB, void* apC, void* apD)
{
	Tag kTag;
	FUN_14268e160(apA, apB, apC, apD, kTag);
}
}   // namespace f4m_14268e320

// @f4 0x14268e340
namespace f4m_14268e340 {
struct Tag
{
};
void FUN_14268e1d0(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void FUN_14268e340(void* apA, void* apB, void* apC, void* apD)
{
	Tag kTag;
	FUN_14268e1d0(apA, apB, apC, apD, kTag);
}
}   // namespace f4m_14268e340

// @f4 0x14268e360
namespace f4m_14268e360 {
struct Tag
{
};
void FUN_14268e240(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void FUN_14268e360(void* apA, void* apB, void* apC, void* apD)
{
	Tag kTag;
	FUN_14268e240(apA, apB, apC, apD, kTag);
}
}   // namespace f4m_14268e360

// @f4 0x14268e380
namespace f4m_14268e380 {
// FUN_14268e380: passes its four arguments on to FUN_14268e2a0 with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag_14268e380 {
};

void FUN_14268e2a0(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag_14268e380 a_tag);

void FUN_14268e380(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag_14268e380 tag;
    FUN_14268e2a0(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace f4m_14268e380

// @f4 0x14268e3c0
namespace f4m_14268e3c0 {
// addr: 0x1426d1710
// src: reasoned

struct S_FUN_14268ec60_1426d1710
{
    S_FUN_14268ec60_1426d1710(const S_FUN_14268ec60_1426d1710& other);
};

void FUN_14268e3c0(void* unused, S_FUN_14268ec60_1426d1710* ptr, const S_FUN_14268ec60_1426d1710& val)
{
    ::new (ptr) S_FUN_14268ec60_1426d1710(val);
}
}   // namespace f4m_14268e3c0

// @f4 0x14268e3f0
namespace f4m_14268e3f0 {
// addr: 0x1426d1710
// src: reasoned

struct S_FUN_14268ec60_1426d1710
{
    S_FUN_14268ec60_1426d1710(const S_FUN_14268ec60_1426d1710& other);
};

void FUN_14268e3f0(void* unused, S_FUN_14268ec60_1426d1710* ptr, const S_FUN_14268ec60_1426d1710& val)
{
    ::new (ptr) S_FUN_14268ec60_1426d1710(val);
}
}   // namespace f4m_14268e3f0

// @f4 0x14268e420
namespace f4m_14268e420 {
// src: PC_PDB_2019 0x14268e420 (a std allocator construct<T> instantiation that copy-constructs in place; the PDB gives each one's exact name)
void FUN_14268ed30(void *destination, const void *source);

struct Element {
    char storage[1];
    Element(const Element &other) { FUN_14268ed30(this, &other); }
};

void FUN_14268e420(void *allocator, Element *where, const Element &value)
{
    (void)allocator;
    ::new (static_cast<void *>(where)) Element(value);
}
}   // namespace f4m_14268e420

// @f4 0x14268e450
namespace f4m_14268e450 {
// src: PC_PDB_2019 0x14268e450 (a std allocator construct<T> instantiation that copy-constructs in place; the PDB gives each one's exact name)
void FUN_14268ed30(void *destination, const void *source);

struct Element {
    char storage[1];
    Element(const Element &other) { FUN_14268ed30(this, &other); }
};

void FUN_14268e450(void *allocator, Element *where, const Element &value)
{
    (void)allocator;
    ::new (static_cast<void *>(where)) Element(value);
}
}   // namespace f4m_14268e450

// @f4 0x14268e480
namespace f4m_14268e480 {
// src: PC_PDB_2019 0x14268e480 (a std allocator construct<T> instantiation that copy-constructs in place; the PDB gives each one's exact name)
void FUN_14268ede0(void *destination, const void *source);

struct Element {
    char storage[1];
    Element(const Element &other) { FUN_14268ede0(this, &other); }
};

void FUN_14268e480(void *allocator, Element *where, const Element &value)
{
    (void)allocator;
    ::new (static_cast<void *>(where)) Element(value);
}
}   // namespace f4m_14268e480

// @f4 0x14268e4b0
namespace f4m_14268e4b0 {
// src: PC_PDB_2019 0x14268e4b0 (a std allocator construct<T> instantiation that copy-constructs in place; the PDB gives each one's exact name)
void FUN_14268ede0(void *destination, const void *source);

struct Element {
    char storage[1];
    Element(const Element &other) { FUN_14268ede0(this, &other); }
};

void FUN_14268e4b0(void *allocator, Element *where, const Element &value)
{
    (void)allocator;
    ::new (static_cast<void *>(where)) Element(value);
}
}   // namespace f4m_14268e4b0

// @f4 0x14268e4e0
namespace f4m_14268e4e0 {
class Element_FUN_14268f020
{
public:
    Element_FUN_14268f020(const Element_FUN_14268f020& other);
    char data[0x10];
};

class Allocator_14268e4e0
{
public:
    void FUN_14268e4e0(Element_FUN_14268f020* ptr, const Element_FUN_14268f020& value);
};

void Allocator_14268e4e0::FUN_14268e4e0(Element_FUN_14268f020* ptr, const Element_FUN_14268f020& value)
{
    ::new ((void*)ptr) Element_FUN_14268f020(value);
}
}   // namespace f4m_14268e4e0

// @f4 0x14268e510
namespace f4m_14268e510 {
// src: PC_PDB_2019 0x14268e510 (a std allocator construct<T> instantiation that copy-constructs in place; the PDB gives each one's exact name)
void FUN_14268f020(void *destination, const void *source);

struct Element {
    char storage[1];
    Element(const Element &other) { FUN_14268f020(this, &other); }
};

void FUN_14268e510(void *allocator, Element *where, const Element &value)
{
    (void)allocator;
    ::new (static_cast<void *>(where)) Element(value);
}
}   // namespace f4m_14268e510

// @f4 0x14268e540
namespace f4m_14268e540 {
// src: PC_PDB_2019 0x14268e540 (a std allocator construct<T> instantiation that copy-constructs in place; the PDB gives each one's exact name)
void FUN_14268f600(void *destination, const void *source);

struct Element {
    char storage[1];
    Element(const Element &other) { FUN_14268f600(this, &other); }
};

void FUN_14268e540(void *allocator, Element *where, const Element &value)
{
    (void)allocator;
    ::new (static_cast<void *>(where)) Element(value);
}
}   // namespace f4m_14268e540

// @f4 0x14268e570
namespace f4m_14268e570 {
class Elem_FUN_14268f600
{
public:
    Elem_FUN_14268f600(const Elem_FUN_14268f600& other);
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
    char data[0x710];
};

void FUN_14268e570(void* unused, Elem_FUN_14268f600* dest, const Elem_FUN_14268f600& src)
{
    new ((void*)dest) Elem_FUN_14268f600(src);
}
}   // namespace f4m_14268e570

// @f4 0x14268e690
namespace f4m_14268e690 {
extern void (*DAT_1465a34c0)(void*);
struct StringHeapStorage {
    char* first;
    char* last;
    char* capacityEnd;
    StringHeapStorage() : first(0), last(0), capacityEnd(0) {}
    ~StringHeapStorage() { if (first) DAT_1465a34c0(first); }
};

class InlineString300 {
    StringHeapStorage heap;
    size_t length;
    char local[300];
    size_t heapCapacity() const { return heap.capacityEnd - heap.first; }
    const char* data() const { return heapCapacity() ? heap.first : local; }
    size_t size() const { return length; }
public:
    void FUN_142690f50(const char*, size_t);
    InlineString300(const InlineString300& other);
};

// src: reasoned from inline character capacity and string append
InlineString300::InlineString300(const InlineString300& other) : length(0) {
    local[0] = '\0';
    heap.last = heap.first;
    FUN_142690f50(other.data(), other.size());
}
}   // namespace f4m_14268e690

// @f4 0x14268e6f0
namespace f4m_14268e6f0 {
// bnet-style fixed string (same shape as bnet::_impl::_detail::FixedString, PC_PDB_2019 0x1425dc310):
// std::vector<char> storage + length + inline buffer. Neutral stand-in name: this instantiation's
// Append (FUN_142691140) is not in the symbol map, so the buffer size is unknown.
class FixedString_14268e6f0
{
public:
    FixedString_14268e6f0(const FixedString_14268e6f0& that);

private:
    void FUN_142691140(const char* ptr, size_t len);     // Append
    const char* c_str() const { return m_data.capacity() ? &m_data[0] : m_buffer; }
    size_t length() const { return m_length; }

    std::vector<char> m_data;       // 0x00
    size_t m_length;                // 0x18
    char m_buffer[1];               // 0x20
};

FixedString_14268e6f0::FixedString_14268e6f0(const FixedString_14268e6f0& that) : m_length(0)
{
    m_buffer[0] = 0;
    m_data.clear();
    FUN_142691140(that.c_str(), that.length());
}
}   // namespace f4m_14268e6f0

// @f4 0x14268e750
namespace f4m_14268e750 {
struct CharVector {
    char* pFirst;
    char* pLast;
    char* pEnd;

    CharVector() : pFirst(0), pLast(0), pEnd(0) {}
    ~CharVector();

    void Clear() {
        pLast = pFirst;
    }

    size_t Capacity() const {
        return static_cast<size_t>(pEnd - pFirst);
    }
};

struct FixedString {
    CharVector kHeap;
    size_t uiLength;
    char cInlineBuf[16];

    const char* CStr() const {
        if (kHeap.Capacity() != 0) {
            return kHeap.pFirst;
        }
        return cInlineBuf;
    }

    void FUN_142690f50(const char* apStr, size_t auiLen);
    FixedString(const FixedString& arOther);
};

// src: reasoned name (bnet FixedString copy constructor)
FixedString::FixedString(const FixedString& arOther) : kHeap(), uiLength(0) {
    cInlineBuf[0] = 0;
    kHeap.Clear();
    size_t uiLen = arOther.uiLength;
    FUN_142690f50(arOther.CStr(), uiLen);
}
}   // namespace f4m_14268e750

// @f4 0x14268e7b0
namespace f4m_14268e7b0 {
extern void (*DAT_1465a34c0)(void*);
struct StringHeapStorage {
    char* first;
    char* last;
    char* capacityEnd;
    StringHeapStorage() : first(0), last(0), capacityEnd(0) {}
    ~StringHeapStorage() { if (first) DAT_1465a34c0(first); }
};

class DynFixedString_142691140 {
protected:
    StringHeapStorage heap;
    size_t length;
    char local[1000];
    size_t heapCapacity() const { return heap.capacityEnd - heap.first; }
    const char* data() const { return heapCapacity() ? heap.first : local; }
    size_t size() const { return length; }
public:
    void Append(const char*, size_t);
};

class InlineStringValue1000 : public DynFixedString_142691140 {
public:
    InlineStringValue1000(const InlineStringValue1000& other);
};

// src: reasoned from inline character capacity and string append
InlineStringValue1000::InlineStringValue1000(const InlineStringValue1000& other) {
    length = 0;
    local[0] = '\0';
    heap.last = heap.first;
    Append(other.data(), other.size());
}
}   // namespace f4m_14268e7b0

// @f4 0x14268e810
namespace f4m_14268e810 {
// src: PC_PDB_2019 0x14268e810
struct FixedVectorBase
{
	void* m_p0;
	void* m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl_14268e810 : FixedVectorBase
{
	void* m_p3;

	FixedVectorImpl_14268e810(void* apFirst, void* apLast);
};

void FUN_14268fb70(void* apThis, void* apFirst, void* apLast);

FixedVectorImpl_14268e810::FixedVectorImpl_14268e810(void* apFirst, void* apLast)
{
	m_p3 = 0;
	FUN_14268fb70(this, apFirst, apLast);
}
}   // namespace f4m_14268e810

// @f4 0x14268e850
namespace f4m_14268e850 {
// src: PC_PDB_2019 0x14268e850
struct FixedVectorBase
{
	void* m_p0;
	void* m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl_14268e850 : FixedVectorBase
{
	void* m_p3;

	FixedVectorImpl_14268e850(void* apFirst, void* apLast);
};

void FUN_14268fc30(void* apThis, void* apFirst, void* apLast);

FixedVectorImpl_14268e850::FixedVectorImpl_14268e850(void* apFirst, void* apLast)
{
	m_p3 = 0;
	FUN_14268fc30(this, apFirst, apLast);
}
}   // namespace f4m_14268e850

// @f4 0x14268e890
namespace f4m_14268e890 {
// src: PC_PDB_2019 0x14268e890
struct FixedVectorBase
{
	void* m_p0;
	void* m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl_14268e890 : FixedVectorBase
{
	void* m_p3;

	FixedVectorImpl_14268e890(void* apFirst, void* apLast);
};

void FUN_14268fcf0(void* apThis, void* apFirst, void* apLast);

FixedVectorImpl_14268e890::FixedVectorImpl_14268e890(void* apFirst, void* apLast)
{
	m_p3 = 0;
	FUN_14268fcf0(this, apFirst, apLast);
}
}   // namespace f4m_14268e890

// @f4 0x14268e8d0
namespace f4m_14268e8d0 {
// src: PC_PDB_2019 0x14268e8d0
struct FixedVectorBase
{
	void* m_p0;
	void* m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl_14268e8d0 : FixedVectorBase
{
	void* m_p3;

	FixedVectorImpl_14268e8d0(void* apFirst, void* apLast);
};

void FUN_14268fdb0(void* apThis, void* apFirst, void* apLast);

FixedVectorImpl_14268e8d0::FixedVectorImpl_14268e8d0(void* apFirst, void* apLast)
{
	m_p3 = 0;
	FUN_14268fdb0(this, apFirst, apLast);
}
}   // namespace f4m_14268e8d0

// @f4 0x14268e910
namespace f4m_14268e910 {
// src: PDB 1.10.155

extern "C" const char DAT_143067ba0[];

struct SmallVec_142625850;
void FUN_14260e0f0(SmallVec_142625850* self, size_t cap);
void FUN_142610640(SmallVec_142625850* self, const char* const* val);

struct SmallVec_142625850 {
    const char** begin;
    const char** end;
    const char** cap;
    size_t count;
    const char* inlineBuf[4];

    void PushBack(const char* val) {
        if (begin != end) {
            FUN_142610640(this, &val);
            count = static_cast<size_t>(end - begin);
        } else {
            size_t next = count + 1;
            if (next > 3) {
                FUN_14260e0f0(this, next);
                FUN_142610640(this, &val);
                count = static_cast<size_t>(end - begin);
            } else {
                new (&inlineBuf[next - 1]) const char*(val);
                ++count;
            }
        }
    }
};

struct CbSlot_142625850 {
    uint8_t unk00[0x18];
    ~CbSlot_142625850();
};

struct CbBase_142625850 {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot_142625850 Clone() const;
};

struct Member215d8_142625850;
void FUN_142674c80(Member215d8_142625850* self);
struct Member215d8_142625850 {
    uint8_t unk00[0x1070];
    Member215d8_142625850() { FUN_142674c80(this); }
    ~Member215d8_142625850();
};

struct HttpRequestBase_142625850;
void FUN_14267e320(HttpRequestBase_142625850* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase_142625850 {
    virtual ~HttpRequestBase_142625850();
    uint8_t unk08[0x1158];
    SmallVec_142625850 headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase_142625850(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        FUN_14267e320(this, globalInfo, method, a4, a5, a7);
    }
};

struct HttpRequest_142690e70 { void AddUserAgentHeader(const void* globalInfo); };

namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};
template <int N, int A, int B, class Alloc> class FixedString {};
template <class T, int N, int A, class Alloc> class FixedVector {};
template <class T> class Vector_14268e910 {};
}
class HttpResponseInfo;
class CCS { public: class Wallet { public: class Balance; };
class Catalog { public: class Item; class ListItemsResult; }; };
extern const void* DAT_143069d38;
struct VtStore_142684db0 { VtStore_142684db0(void* self, const void* vt) { *reinterpret_cast<const void**>(self) = vt; } };
template <class T> class UniquePtr {};
template <class T> class Count {};
template <class A, class B> class Callback {};

template <class Cb>
class __declspec(novtable) HttpRequest : public HttpRequestBase_142625850, public VtStore_142684db0 {
public:
    Member215d8_142625850 m_215d8;
    CbSlot_142625850 m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_142625850& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::CCS::Catalog::ListItemsResult, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_142625850& cb, bool a7)
    : HttpRequestBase_142625850(globalInfo, method, a4, a5, a7)
    , VtStore_142684db0(this, &DAT_143069d38)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_142690e70*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(DAT_143067ba0);
}
}   // namespace f4m_14268e910

// @f4 0x14268ea10
namespace f4m_14268ea10 {
struct StringRecord_142611f30 {
    StringRecord_142611f30(const StringRecord_142611f30&);
};
struct RecordState;
// src: reasoned optional string record copy
RecordState* FUN_14268ea10(RecordState* self, const RecordState* other)
{
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(self) + 0xd8) = *reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(other) + 0xd8);
    if (*reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(other) + 0xd8))
        { void* storage = self; new (storage) StringRecord_142611f30(*reinterpret_cast<const StringRecord_142611f30*>(other)); }
    return self;
}
}   // namespace f4m_14268ea10

// @f4 0x14268ea60
namespace f4m_14268ea60 {
struct StringRecord_142611f30 {
    StringRecord_142611f30(const StringRecord_142611f30&);
};
struct RecordState;
// src: reasoned optional string record copy
RecordState* FUN_14268ea60(RecordState* self, const RecordState* other)
{
    *reinterpret_cast<unsigned char*>(reinterpret_cast<char*>(self) + 0xd8) = *reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(other) + 0xd8);
    if (*reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(other) + 0xd8))
        { void* storage = self; new (storage) StringRecord_142611f30(*reinterpret_cast<const StringRecord_142611f30*>(other)); }
    return self;
}
}   // namespace f4m_14268ea60

// @f4 0x14268ec60
namespace f4m_14268ec60 {
// src: reasoned name for the heap storage of a fixed string.
struct FixedStringBuffer
{
    char* begin;
    char* end;
    char* capacityEnd;

    FixedStringBuffer() : begin(0), end(0), capacityEnd(0)
    {
    }

    ~FixedStringBuffer();

    void Clear()
    {
        end = begin;
    }
};

// src: reasoned name for the common inline and heap storage.
template <size_t Capacity>
struct FixedStringStorage
{
    FixedStringBuffer dynamicBuffer;
    size_t length;
    char buffer[Capacity];

    FixedStringStorage() : length(0)
    {
        buffer[0] = '\0';
        dynamicBuffer.Clear();
    }

    const char* Data() const
    {
        const char* text = dynamicBuffer.begin;
        if (dynamicBuffer.capacityEnd == text)
            text = buffer;
        return text;
    }
};

struct DynFixedString_1426715f0;
void FUN_1426715f0(DynFixedString_1426715f0* string, const char* text, size_t length);

// src: reasoned name for the tag string.
struct DynFixedString_1426715f0 : FixedStringStorage<200>
{
    DynFixedString_1426715f0(const DynFixedString_1426715f0& other)
    {
        FUN_1426715f0(this, other.Data(), other.length);
    }
};

// src: reasoned name for the URL string.
struct DynFixedString_142691140 : FixedStringStorage<1000>
{
    DynFixedString_142691140(const DynFixedString_142691140& other)
    {
        const size_t count = other.length;
        const char* text = other.dynamicBuffer.begin;
        if (other.dynamicBuffer.capacityEnd != text)
            Append(text, count);
        else
            Append(other.buffer, count);
    }

    // src: reasoned name for appending a range of characters.
    void Append(const char* text, size_t count);
};

namespace bnet
{
namespace VCCS
{
// src: PDB 1.10.155
struct AssociatedMedia
{
    int id;
    DynFixedString_1426715f0 tag;
    DynFixedString_142691140 url;

    AssociatedMedia(AssociatedMedia& other);
};

AssociatedMedia::AssociatedMedia(AssociatedMedia& other)
    : id(other.id), tag(other.tag), url(other.url)
{
}
}
}
}   // namespace f4m_14268ec60

// @f4 0x14268ed30
namespace f4m_14268ed30 {
// Bethesda.net client: copy constructor of a record holding two fixed-capacity strings (bnet::_impl::FixedString:
// heap overflow vector, length, local buffer). Each string starts empty and appends the other's text.
// The record type is unknown.

// src: reasoned (bnet fixed string whose Append is FUN_1425ab850)
class DynFixedString_1425ab850
{
public:
    DynFixedString_1425ab850(const DynFixedString_1425ab850& arOther) : m_uiLength(0)
    {
        m_acBuffer[0] = 0;
        m_kHeap.clear();
        FUN_1425ab850(arOther.c_str(), arOther.m_uiLength);
    }
    ~DynFixedString_1425ab850();

    const char* c_str() const { return m_kHeap.capacity() != 0 ? &m_kHeap[0] : m_acBuffer; }

    void FUN_1425ab850(const char* apText, size_t auiLength);   // Append

    std::vector<char> m_kHeap;      // 00
    uint64_t m_uiLength;            // 18
    char m_acBuffer[0x28];          // 20
};

// src: reasoned (bnet fixed string whose Append is FUN_142690f50)
class DynFixedString_142690f50
{
public:
    DynFixedString_142690f50(const DynFixedString_142690f50& arOther) : m_uiLength(0)
    {
        m_acBuffer[0] = 0;
        m_kHeap.clear();
        size_t uiLength = arOther.m_uiLength;
        FUN_142690f50(arOther.c_str(), uiLength);
    }
    ~DynFixedString_142690f50();

    const char* c_str() const { return m_kHeap.capacity() != 0 ? &m_kHeap[0] : m_acBuffer; }

    void FUN_142690f50(const char* apText, size_t auiLength);   // Append

    std::vector<char> m_kHeap;      // 00
    uint64_t m_uiLength;            // 18
    char m_acBuffer[0x28];          // 20
};

// src: reasoned (the record; its copy constructor is the target, 0x14268ed30)
struct StringPair_14268ed30
{
    StringPair_14268ed30(const StringPair_14268ed30& arOther);

    DynFixedString_1425ab850 kFirst;     // 00
    DynFixedString_142690f50 kSecond;    // 48
};

StringPair_14268ed30::StringPair_14268ed30(const StringPair_14268ed30& arOther) :
    kFirst(arOther.kFirst),
    kSecond(arOther.kSecond)
{
}
}   // namespace f4m_14268ed30

// @f4 0x14268ede0
namespace f4m_14268ede0 {
namespace bnet
{
    template <int N> struct FixedStringT;
    template <class T, int STORAGE> struct FixedVecT;
}

void FUN_142612520(bnet::FixedStringT<0x50>* apThis, const char* apStr, uint64_t auiLen);   // FixedString::Append
void FUN_1425949a0(bnet::FixedStringT<0x38>* apThis, const char* apStr, uint64_t auiLen);   // FixedString<char,50>::Append
void FUN_142690f50(bnet::FixedStringT<0x130>* apThis, const char* apStr, uint64_t auiLen);  // FixedString::Append
void FUN_1425ab850(bnet::FixedStringT<0x28>* apThis, const char* apStr, uint64_t auiLen);   // FixedString::Append
void FUN_1426715f0(bnet::FixedStringT<0xc8>* apThis, const char* apStr, uint64_t auiLen);   // FixedString::Append

namespace bnet
{
    template <int N> __forceinline void AppendT(FixedStringT<N>* apThis, const char* apStr, uint64_t auiLen);
    template <> __forceinline void AppendT<0x50>(FixedStringT<0x50>* p, const char* s, uint64_t n) { FUN_142612520(p, s, n); }
    template <> __forceinline void AppendT<0x38>(FixedStringT<0x38>* p, const char* s, uint64_t n) { FUN_1425949a0(p, s, n); }
    template <> __forceinline void AppendT<0x130>(FixedStringT<0x130>* p, const char* s, uint64_t n) { FUN_142690f50(p, s, n); }
    template <> __forceinline void AppendT<0x28>(FixedStringT<0x28>* p, const char* s, uint64_t n) { FUN_1425ab850(p, s, n); }
    template <> __forceinline void AppendT<0xc8>(FixedStringT<0xc8>* p, const char* s, uint64_t n) { FUN_1426715f0(p, s, n); }

    struct FixedStringFields
    {
        char* pBegin;        // 00
        char* pEnd;          // 08
        char* pCapacity;     // 10
        uint64_t uiLength;   // 18
    };

    struct FixedStringBase : public FixedStringFields
    {
        FixedStringBase() { FixedStringFields kZero = { 0, 0, 0, 0 }; *static_cast<FixedStringFields*>(this) = kZero; }
        ~FixedStringBase();
    };

    template <int N>
    struct FixedStringT : public FixedStringBase
    {
        FixedStringT(const FixedStringT& arOther)
        {
            cBuffer[0] = 0;
            pEnd = pBegin;
            const char* pData = arOther.pBegin;
            if (arOther.pCapacity == pData)
                pData = arOther.cBuffer;
            AppendT<N>(this, pData, arOther.uiLength);
        }
        ~FixedStringT();

        char cBuffer[N];     // 20
    };

    struct FixedVecBase
    {
        FixedVecBase() : pBegin(0), pEnd(0), pCapacity(0), pAlloc(0) {}
        ~FixedVecBase();

        void* pBegin;      // 00
        void* pEnd;        // 08
        void* pCapacity;   // 10
        void* pAlloc;      // 18
    };

    template <class T, int STORAGE>
    struct FixedVecT : public FixedVecBase
    {
        FixedVecT(const FixedVecT& arOther)
        {
            T::Assign(this, arOther);
        }
        ~FixedVecT();

        uint8_t aInlineStorage[STORAGE];   // 20: the fixed element storage
    };
}

struct VecA; struct VecB; struct VecC; struct VecD;
bnet::FixedVecT<VecA, 0x3b08 - 0x288>& FUN_14268fdb0(bnet::FixedVecT<VecA, 0x3b08 - 0x288>* apThis, const bnet::FixedVecT<VecA, 0x3b08 - 0x288>& arOther);
bnet::FixedVecT<VecB, 0x3ea8 - 0x3c10>& FUN_14268fcf0(bnet::FixedVecT<VecB, 0x3ea8 - 0x3c10>* apThis, const bnet::FixedVecT<VecB, 0x3ea8 - 0x3c10>& arOther);
bnet::FixedVecT<VecC, 0x43c0 - 0x3ec8>& FUN_14268fb70(bnet::FixedVecT<VecC, 0x43c0 - 0x3ec8>* apThis, const bnet::FixedVecT<VecC, 0x43c0 - 0x3ec8>& arOther);
bnet::FixedVecT<VecD, 8>& FUN_14268fc30(bnet::FixedVecT<VecD, 8>* apThis, const bnet::FixedVecT<VecD, 8>& arOther);
struct VecA { static __forceinline void Assign(bnet::FixedVecT<VecA, 0x3b08 - 0x288>* p, const bnet::FixedVecT<VecA, 0x3b08 - 0x288>& o) { FUN_14268fdb0(p, o); } };
struct VecB { static __forceinline void Assign(bnet::FixedVecT<VecB, 0x3ea8 - 0x3c10>* p, const bnet::FixedVecT<VecB, 0x3ea8 - 0x3c10>& o) { FUN_14268fcf0(p, o); } };
struct VecC { static __forceinline void Assign(bnet::FixedVecT<VecC, 0x43c0 - 0x3ec8>* p, const bnet::FixedVecT<VecC, 0x43c0 - 0x3ec8>& o) { FUN_14268fb70(p, o); } };
struct VecD { static __forceinline void Assign(bnet::FixedVecT<VecD, 8>* p, const bnet::FixedVecT<VecD, 8>& o) { FUN_14268fc30(p, o); } };

struct FUN_14268ede0
{
    FUN_14268ede0(const FUN_14268ede0& arOther);

    int iValue;                                  // 0000
    bnet::FixedStringT<0x50> kStr08;             // 0008
    bnet::FixedStringT<0x38> kStr78;             // 0078
    bnet::FixedStringT<0x130> kStrD0;            // 00d0
    bnet::FixedStringT<0x28> kStr220;            // 0220
    bnet::FixedVecT<VecA, 0x3b08 - 0x288> kVec268;   // 0268
    bnet::FixedStringT<0xc8> kStr3b08;           // 3b08
    bnet::FixedVecT<VecB, 0x3ea8 - 0x3c10> kVec3bf0;              // 3bf0
    bnet::FixedVecT<VecC, 0x43c0 - 0x3ec8> kVec3ea8;              // 3ea8
    bnet::FixedVecT<VecD, 8> kVec43c0;              // 43c0
};

FUN_14268ede0::FUN_14268ede0(const FUN_14268ede0& arOther)
    : iValue(arOther.iValue), kStr08(arOther.kStr08), kStr78(arOther.kStr78), kStrD0(arOther.kStrD0), kStr220(arOther.kStr220),
      kVec268(arOther.kVec268), kStr3b08(arOther.kStr3b08), kVec3bf0(arOther.kVec3bf0), kVec3ea8(arOther.kVec3ea8), kVec43c0(arOther.kVec43c0)
{
}
}   // namespace f4m_14268ede0
