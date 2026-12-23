// src/f4staging/f4blk_142670000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <memory>
#include <utility>
#include <new>
#include <vector>

// @f4 0x142670020
namespace f4m_142670020 {
// src: reasoned name - moves a range of 4-byte elements onto another buffer and returns the position after them.
unsigned int *FUN_142670020(unsigned int *source, unsigned int *end, unsigned int *target)
{
    size_t count = (size_t)(end - source);
    memmove(target, source, count * sizeof(unsigned int));
    return target + count;
}
}   // namespace f4m_142670020

// @f4 0x142670060
namespace f4m_142670060 {
// src: reasoned name - moves a range of 4-byte elements onto another buffer and returns the position after them.
unsigned int *FUN_142670060(unsigned int *source, unsigned int *end, unsigned int *target)
{
    size_t count = (size_t)(end - source);
    memmove(target, source, count * sizeof(unsigned int));
    return target + count;
}
}   // namespace f4m_142670060

// @f4 0x1426700a0
namespace f4m_1426700a0 {
typedef uint8_t SlotStorage518[0x518];
extern void FUN_142670eb0(SlotStorage518*);

// src: REASONED walks the slot range and calls the per-slot cleanup for each nonnull slot.
void DestroySlotRangeOfStride518(SlotStorage518* begin, SlotStorage518* end) {
    for (; begin != end; ++begin) {
        if (begin) {
            FUN_142670eb0(begin);
        }
    }
}
}   // namespace f4m_1426700a0

// @f4 0x1426700e0
namespace f4m_1426700e0 {
typedef uint8_t SlotStorage518[0x518];
extern void FUN_142670eb0(SlotStorage518*);

// src: REASONED walks the slot range and calls the per-slot cleanup for each nonnull slot.
void DestroySlotRangeOfStride518_1426700e0(SlotStorage518* begin, SlotStorage518* end) {
    for (; begin != end; ++begin) {
        if (begin) {
            FUN_142670eb0(begin);
        }
    }
}
}   // namespace f4m_1426700e0

// @f4 0x142670140
namespace f4m_142670140 {
// The element type; its constructor from another element is FUN_1426707e0.
struct Element_142670140;

Element_142670140* FUN_1426707e0(Element_142670140* a_this, Element_142670140& a_source);

struct Element_142670140
{
    void* m_unk00;

    Element_142670140(Element_142670140&& a_source) { FUN_1426707e0(this, a_source); }
};

// The element's allocator (stateless, without a construct member of its own).
struct ElementAllocator_142670140
{
};

// std::_Alloc_construct's default path for an allocator without construct: a placement new of the element at
// a_where from a_value (nothing when a_where is null). The tag and the allocator are not used.
void FUN_142670140(std::_Wrap_int, ElementAllocator_142670140&, Element_142670140* a_where, Element_142670140&& a_value)
{
    ::new (static_cast<void*>(a_where)) Element_142670140(std::forward<Element_142670140>(a_value));
}
}   // namespace f4m_142670140

// @f4 0x142670180
namespace f4m_142670180 {
struct Tag
{
};
void FUN_1426701c0(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void FUN_142670180(void* apThis, void* apA, void* apB, void* apC)
{
	Tag kTag;
	FUN_1426701c0(apA, apB, apC, &kTag, 0, kTag);
}
}   // namespace f4m_142670180

// @f4 0x1426701c0
namespace f4m_1426701c0 {
// src: PDB 1.10.155

struct Elem_1426701c0 {
    uint8_t unk00[0x518];
    __forceinline Elem_1426701c0(Elem_1426701c0& o);
    ~Elem_1426701c0();
};
void FUN_1426707e0(Elem_1426701c0* dst, Elem_1426701c0* src);
inline Elem_1426701c0::Elem_1426701c0(Elem_1426701c0& o) { FUN_1426707e0(this, &o); }

// src: exception rollback destroys a constructed element only when its slot is non-null.
void DestroyElement_FUN_142670eb0(Elem_1426701c0* element);

struct Alloc_1426701c0 {
    void destroy(Elem_1426701c0* p) { if (p) DestroyElement_FUN_142670eb0(p); }
};

Elem_1426701c0* UninitMove_1426701c0(Elem_1426701c0* _First, Elem_1426701c0* _Last, Elem_1426701c0* _Dest, Alloc_1426701c0& _Al) {
    Elem_1426701c0* _Next = _Dest;
    try {
        for (; _First != _Last; ++_Dest, ++_First) {
            ::new (_Dest) Elem_1426701c0(*_First);
        }
    } catch (...) {
        for (; _Next != _Dest; ++_Next) {
            _Al.destroy(_Next);
        }
        throw;
    }
    return _Dest;
}
}   // namespace f4m_1426701c0

// @f4 0x142670220
namespace f4m_142670220 {
// FUN_142670220: passes its four arguments on to FUN_1426701c0 with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag_142670220 {
};

void FUN_1426701c0(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag_142670220 a_tag);

void FUN_142670220(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag_142670220 tag;
    FUN_1426701c0(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace f4m_142670220

// @f4 0x142670260
namespace f4m_142670260 {
// src: placeholder name FUN_142670260 (no PDB entry for this address)
// allocator_traits<...>::construct for a 64-character fixed string: move-construct in place.
void FUN_1426707e0(void *dst, void *src);

struct FixedString64 {
	FixedString64(FixedString64 &other) { FUN_1426707e0(this, &other); }
};

void FUN_142670260(void *allocator, FixedString64 *ptr, FixedString64 *value)
{
	::new (static_cast<void *>(ptr)) FixedString64(*value);
}
}   // namespace f4m_142670260

// @f4 0x142670290
namespace f4m_142670290 {
// src: PC_PDB_2019 0x142670290 (a std allocator construct<T> instantiation that copy-constructs in place; the PDB gives each one's exact name)
void FUN_1426707e0(void *destination, const void *source);

struct Element {
    char storage[1];
    Element(const Element &other) { FUN_1426707e0(this, &other); }
};

void FUN_142670290(void *allocator, Element *where, const Element &value)
{
    (void)allocator;
    ::new (static_cast<void *>(where)) Element(value);
}
}   // namespace f4m_142670290

// @f4 0x142670310
namespace f4m_142670310 {
// Copy constructor (append function FUN_14263ebe0 unnamed) of a bnet dynamic string (unnamed in the symbol map): clears, then appends the source text.
class DynFixedString_14263ebe0
{
public:
    DynFixedString_14263ebe0(const DynFixedString_14263ebe0& other);
    const char* c_str() const { return m_heap.capacity() == 0 ? m_inline : &m_heap[0]; }
    void FUN_14263ebe0(const char* text, unsigned __int64 length);
    std::vector<char> m_heap;
    volatile unsigned __int64 m_length;
    char m_inline[16];
};

DynFixedString_14263ebe0::DynFixedString_14263ebe0(const DynFixedString_14263ebe0& other) : m_length(0)
{
    m_inline[0] = 0;
    m_heap.clear();
    unsigned __int64 length = other.m_length;
    FUN_14263ebe0(other.c_str(), length);
}
}   // namespace f4m_142670310

// @f4 0x1426703b0
namespace f4m_1426703b0 {
// Copy constructor (append function FUN_1426715f0 unnamed) of a bnet dynamic string (unnamed in the symbol map): clears, then appends the source text.
class DynFixedString_1426715f0
{
public:
    DynFixedString_1426715f0(const DynFixedString_1426715f0& other);
    const char* c_str() const { return m_heap.capacity() == 0 ? m_inline : &m_heap[0]; }
    void FUN_1426715f0(const char* text, unsigned __int64 length);
    std::vector<char> m_heap;
    volatile unsigned __int64 m_length;
    char m_inline[16];
};

DynFixedString_1426715f0::DynFixedString_1426715f0(const DynFixedString_1426715f0& other) : m_length(0)
{
    m_inline[0] = 0;
    m_heap.clear();
    unsigned __int64 length = other.m_length;
    FUN_1426715f0(other.c_str(), length);
}
}   // namespace f4m_1426703b0

// @f4 0x142670430
namespace f4m_142670430 {
// bnet-style fixed string (same shape as bnet::_impl::_detail::FixedString, PC_PDB_2019 0x1425dc310):
// std::vector<char> storage + length + inline buffer. Neutral stand-in name: this instantiation's
// Append (FUN_14263ebe0) is not in the symbol map, so the buffer size is unknown.
class FixedString_142670430
{
public:
    FixedString_142670430(const FixedString_142670430& that);

private:
    void FUN_14263ebe0(const char* ptr, size_t len);     // Append
    const char* c_str() const { return m_data.capacity() ? &m_data[0] : m_buffer; }
    size_t length() const { return m_length; }

    std::vector<char> m_data;       // 0x00
    size_t m_length;                // 0x18
    char m_buffer[1];               // 0x20
};

FixedString_142670430::FixedString_142670430(const FixedString_142670430& that) : m_length(0)
{
    m_buffer[0] = 0;
    m_data.clear();
    FUN_14263ebe0(that.c_str(), that.length());
}
}   // namespace f4m_142670430

// @f4 0x1426704d0
namespace f4m_1426704d0 {
extern void (*DAT_1465a34c0)(void*);
struct StringHeapStorage {
    char* first;
    char* last;
    char* capacityEnd;
    StringHeapStorage() : first(0), last(0), capacityEnd(0) {}
    ~StringHeapStorage() { if (first) DAT_1465a34c0(first); }
};

class InlineString200 {
    StringHeapStorage heap;
    size_t length;
    char local[200];
    size_t heapCapacity() const { return heap.capacityEnd - heap.first; }
    const char* data() const { return heapCapacity() ? heap.first : local; }
    size_t size() const { return length; }
public:
    void FUN_1426715f0(const char*, size_t);
    InlineString200(const InlineString200& other);
};

// src: reasoned from inline character capacity and string append
InlineString200::InlineString200(const InlineString200& other) : length(0) {
    local[0] = '\0';
    heap.last = heap.first;
    FUN_1426715f0(other.data(), other.size());
}
}   // namespace f4m_1426704d0

// @f4 0x142670550
namespace f4m_142670550 {
// src: PC_PDB_2019 0x142670550
struct UnwindBase
{
	~UnwindBase();
};

struct FixedVectorImpl_142670550 : UnwindBase
{
	void* m_p0;
	void* m_p1;
	void* m_p2;
	void* m_p3;

	FixedVectorImpl_142670550(void* apFirst, void* apLast);
};

void FUN_142671080(void* apThis, void* apFirst, void* apLast);

FixedVectorImpl_142670550::FixedVectorImpl_142670550(void* apFirst, void* apLast)
{
	m_p0 = 0;
	m_p1 = 0;
	m_p2 = 0;
	m_p3 = 0;
	FUN_142671080(this, apFirst, apLast);
}
}   // namespace f4m_142670550

// @f4 0x1426705b0
namespace f4m_1426705b0 {
// src: PC_PDB_2019 0x1426705b0
struct UnwindBase
{
	~UnwindBase();
};

struct FixedVectorImpl_1426705b0 : UnwindBase
{
	void* m_p0;
	void* m_p1;
	void* m_p2;
	void* m_p3;

	FixedVectorImpl_1426705b0(void* apFirst, void* apLast);
};

void FUN_142671100(void* apThis, void* apFirst, void* apLast);

FixedVectorImpl_1426705b0::FixedVectorImpl_1426705b0(void* apFirst, void* apLast)
{
	m_p0 = 0;
	m_p1 = 0;
	m_p2 = 0;
	m_p3 = 0;
	FUN_142671100(this, apFirst, apLast);
}
}   // namespace f4m_1426705b0

// @f4 0x142670610
namespace f4m_142670610 {
// src: PDB 1.10.155

extern "C" const char DAT_143067ba0[];

struct SmallVec_142670610;
void FUN_14260e0f0(SmallVec_142670610* self, size_t cap);
void FUN_142610640(SmallVec_142670610* self, const char* const* val);

struct SmallVec_142670610 {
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

struct CbSlot_142670610 {
    uint8_t unk00[0x18];
    ~CbSlot_142670610();
};

struct CbBase_142670610 {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot_142670610 Clone() const;
};

struct Member215d8_142670610;
void FUN_142674c80(Member215d8_142670610* self);
struct Member215d8_142670610 {
    uint8_t unk00[0x1070];
    Member215d8_142670610() { FUN_142674c80(this); }
    ~Member215d8_142670610();
};

struct HttpRequestBase_142670610;
void FUN_14267e320(HttpRequestBase_142670610* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase_142670610 {
    virtual ~HttpRequestBase_142670610();
    uint8_t unk08[0x1158];
    SmallVec_142670610 headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase_142670610(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        FUN_14267e320(this, globalInfo, method, a4, a5, a7);
    }
};

struct HttpRequest_142671510 { void AddUserAgentHeader(const void* globalInfo); };

namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};
template <int N, int A, int B, class Alloc> class FixedString {};
template <class T, int N, int A, class Alloc> class FixedVector {};
template <class T> class Vector {};
}
class HttpResponseInfo;
template <class T> class UniquePtr {};
template <class T> class Count {};
template <class A, class B> class Callback {};
namespace Entitlements { class Item; }
template <class Cb>
class HttpRequest : public HttpRequestBase_142670610 {
public:
    Member215d8_142670610 m_215d8;
    CbSlot_142670610 m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_142670610& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::_impl::Vector<bnet::Entitlements::Item> >, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_142670610& cb, bool a7)
    : HttpRequestBase_142670610(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_142671510*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(DAT_143067ba0);
}
}   // namespace f4m_142670610

// @f4 0x1426707e0
namespace f4m_1426707e0 {
void FUN_14257a230(void*, const void*, void*);
void FUN_1425949a0(void*, const void*, void*);
void FUN_1426715f0(void*, const void*, void*);
void FUN_142612520(void*, const void*, void*);
void FUN_14263ebe0(void*, const void*, void*);
void FUN_1425ab850(void*, const void*, void*);
void FUN_142671080(void*, const void*);
void FUN_142671100(void*, const void*);

struct FixedStr256
{
    void* m0;
    void* m8;
    char buf[0x100];

    FixedStr256(const FixedStr256& other)
    {
        m8 = 0;
        buf[0] = 0;
        FUN_14257a230(this, other.buf, other.m8);
    }
};

struct DynBase
{
    void* volatile m0;
    void* volatile m8;
    void* m10;
    void* m18;

    DynBase()
    {
        m0 = 0;
        m8 = 0;
        m10 = 0;
        m18 = 0;
    }

    ~DynBase()
    {
        if (m0 != m10)
            ((void(*)(void*))m0)(m8);
    }
};

template <int N, void (*AppendFn)(void*, const void*, void*)>
struct DynStr : DynBase
{
    char buf[N];

    DynStr(const DynStr& other)
    {
        buf[0] = 0;
        m8 = m0;
        const char* p = (const char*)other.m0;
        if (other.m10 == p)
            p = other.buf;
        AppendFn(this, p, other.m18);
    }
};

template <int N, void (*AssignFn)(void*, const void*)>
struct DynVec : DynBase
{
    uint8_t buf[N];

    DynVec(const DynVec& other)
    {
        AssignFn(this, &other);
    }
};

struct FUN_1426707e0
{
    int m0;
    int m4;
    int m8;
    int mc;
    FixedStr256 s1;
    DynStr<0x38, FUN_1425949a0> s2;
    DynStr<0xc8, FUN_1426715f0> s3;
    DynStr<0x50, FUN_142612520> s4;
    int m2d0;
    int m2d4;
    int m2d8;
    int m2dc;
    int m2e0;
    DynStr<0x28, FUN_14263ebe0> s5;
    uint8_t m330;
    uint8_t m331;
    uint8_t m332;
    void* m338;
    DynStr<0x28, FUN_1425ab850> s6;
    FixedStr256 s7;
    DynVec<0x20, FUN_142671080> v1;
    DynVec<0x20, FUN_142671100> v2;

    FUN_1426707e0(const FUN_1426707e0& other);
};

FUN_1426707e0::FUN_1426707e0(const FUN_1426707e0& other)
    : m0(other.m0)
    , m4(other.m4)
    , m8(other.m8)
    , mc(other.mc)
    , s1(other.s1)
    , s2(other.s2)
    , s3(other.s3)
    , s4(other.s4)
    , m2d0(other.m2d0)
    , m2d4(other.m2d4)
    , m2d8(other.m2d8)
    , m2dc(other.m2dc)
    , m2e0(other.m2e0)
    , s5(other.s5)
    , m330(other.m330)
    , m331(other.m331)
    , m332(other.m332)
    , m338(other.m338)
    , s6(other.s6)
    , s7(other.s7)
    , v1(other.v1)
    , v2(other.v2)
{
}
}   // namespace f4m_1426707e0

// @f4 0x142670aa0
namespace f4m_142670aa0 {
// src: reasoned
struct RangeBuf {
    volatile uint64_t pBegin, pCur; uint64_t pEnd, pCap;
    volatile uint8_t bFlag;
    void Init() { pBegin = 0; pCur = 0; pEnd = 0; pCap = 0; bFlag = 0; pCur = pBegin; }
};
// src: reasoned
struct Small {
    uint64_t v; uint8_t f;
    void Init() { v = 0; f = 0; }
};
// src: reasoned
struct Quad {
    uint64_t a, b, c, d;
    void Init() { a = 0; b = 0; c = 0; d = 0; }
};
struct Holder {
    char pad0[0x18];
    Small s0;
    char pad1[0x120 - 0x18 - sizeof(Small)];
    RangeBuf r0;
    char pad2[0x178 - 0x120 - sizeof(RangeBuf)];
    RangeBuf r1;
    char pad3[0x260 - 0x178 - sizeof(RangeBuf)];
    RangeBuf r2;
    char pad4[0x2e8 - 0x260 - sizeof(RangeBuf)];
    RangeBuf r3;
    char pad5[0x340 - 0x2e8 - sizeof(RangeBuf)];
    RangeBuf r4;
    char pad6[0x390 - 0x340 - sizeof(RangeBuf)];
    Small s1;
    char pad7[0x498 - 0x390 - sizeof(Small)];
    Quad q0;
    char pad8[0x4d8 - 0x498 - sizeof(Quad)];
    Quad q1;
};

Holder* FUN_142670aa0(Holder* self) {
    self->s0.Init();
    self->r0.Init();
    self->r1.Init();
    self->r2.Init();
    self->r3.Init();
    self->r4.Init();
    self->s1.Init();
    self->q0.Init();
    self->q1.Init();
    return self;
}
}   // namespace f4m_142670aa0

// @f4 0x142670cd0
namespace f4m_142670cd0 {
struct ArrayBuffer
{
    void* data;
    void* end;
    void* capacity;
    uint64_t size;
};

typedef void (*DataReleaser)(void* data);

extern DataReleaser DAT_1465a34c0;

void FUN_142670cd0(ArrayBuffer* buffer)
{
    void* data = buffer->data;
    if (data != buffer->end)
        buffer->end = data;
    buffer->size = 0;
    if (data != NULL)
    {
        DAT_1465a34c0(data);
        buffer->data = NULL;
        buffer->end = NULL;
        buffer->capacity = NULL;
    }
}
}   // namespace f4m_142670cd0

// @f4 0x142670d20
namespace f4m_142670d20 {
struct ArrayBuffer
{
    void* data;
    void* end;
    void* capacity;
    uint64_t size;
};

typedef void (*DataReleaser)(void* data);

extern DataReleaser DAT_1465a34c0;

void FUN_142670d20(ArrayBuffer* buffer)
{
    void* data = buffer->data;
    if (data != buffer->end)
        buffer->end = data;
    buffer->size = 0;
    if (data != NULL)
    {
        DAT_1465a34c0(data);
        buffer->data = NULL;
        buffer->end = NULL;
        buffer->capacity = NULL;
    }
}
}   // namespace f4m_142670d20

// @f4 0x142670d70
namespace f4m_142670d70 {
extern "C" {
    extern void* DAT_14305fca8;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_142670d70 {
    ~Member_142670d70() {
        FUN_14260c2a0(this);
    }
};

struct Base_142670d70 {
    void* vftable;
    ~Base_142670d70() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_142670d70 : public Base_142670d70 {
    char unk08[0x215d0];
    Member_142670d70 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_142670d70();
};

// src: PDB 1.10.155
HttpRequest_142670d70::~HttpRequest_142670d70() {
    vftable = &DAT_14305fca8;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_142670d70

// @f4 0x142670dd0
namespace f4m_142670dd0 {
extern void (*DAT_1465a34c0)(void*);

struct Elem_142670dd0 {
    uint64_t raw[0x518 / 8];
};

struct Vec_142670dd0 {
    Elem_142670dd0* first;
    Elem_142670dd0* last;
    Elem_142670dd0* end;

    void FUN_142670dd0();
};

void FUN_142670eb0(Elem_142670dd0* p);

// src: reasoned name (destroy and free element range)
void Vec_142670dd0::FUN_142670dd0() {
    Elem_142670dd0* p = first;
    if (p) {
        for (Elem_142670dd0* q = last; p != q; ++p) {
            if (p) {
                FUN_142670eb0(p);
            }
        }
        DAT_1465a34c0(first);
        first = 0;
        last = 0;
        end = 0;
    }
}
}   // namespace f4m_142670dd0

// @f4 0x142670e40
namespace f4m_142670e40 {
extern void (*DAT_1465a34c0)(void*);

struct Elem_142670e40 {
    uint64_t raw[0x518 / 8];
};

struct Vec_142670e40 {
    Elem_142670e40* first;
    Elem_142670e40* last;
    Elem_142670e40* end;

    void FUN_142670e40();
};

void FUN_142670eb0(Elem_142670e40* p);

// src: reasoned name (destroy and free element range)
void Vec_142670e40::FUN_142670e40() {
    Elem_142670e40* p = first;
    if (p) {
        for (Elem_142670e40* q = last; p != q; ++p) {
            if (p) {
                FUN_142670eb0(p);
            }
        }
        DAT_1465a34c0(first);
        first = 0;
        last = 0;
        end = 0;
    }
}
}   // namespace f4m_142670e40

// @f4 0x142670eb0
namespace f4m_142670eb0 {
extern "C" void (*DAT_1465a34c0)(void*);

void FUN_142670eb0(void* arg)
{
    char* self = (char*)arg;
    try {
        void* p = *(void**)(self + 0x4d8);
        if (p != *(void**)(self + 0x4e0))
            *(void**)(self + 0x4e0) = p;
        *(void**)(self + 0x4f0) = 0;
        if (p) {
            DAT_1465a34c0(p);
            *(void**)(self + 0x4d8) = 0;
            *(void**)(self + 0x4e0) = 0;
            *(void**)(self + 0x4e8) = 0;
        }

        p = *(void**)(self + 0x498);
        if (p != *(void**)(self + 0x4a0))
            *(void**)(self + 0x4a0) = p;
        *(void**)(self + 0x4b0) = 0;
        if (p) {
            DAT_1465a34c0(p);
            *(void**)(self + 0x498) = 0;
            *(void**)(self + 0x4a0) = 0;
            *(void**)(self + 0x4a8) = 0;
        }

        p = *(void**)(self + 0x340);
        if (p) {
            DAT_1465a34c0(p);
            *(void**)(self + 0x340) = 0;
            *(void**)(self + 0x348) = 0;
            *(void**)(self + 0x350) = 0;
        }

        p = *(void**)(self + 0x2e8);
        if (p) {
            DAT_1465a34c0(p);
            *(void**)(self + 0x2e8) = 0;
            *(void**)(self + 0x2f0) = 0;
            *(void**)(self + 0x2f8) = 0;
        }

        p = *(void**)(self + 0x260);
        if (p) {
            DAT_1465a34c0(p);
            *(void**)(self + 0x260) = 0;
            *(void**)(self + 0x268) = 0;
            *(void**)(self + 0x270) = 0;
        }

        p = *(void**)(self + 0x178);
        if (p) {
            DAT_1465a34c0(p);
            *(void**)(self + 0x178) = 0;
            *(void**)(self + 0x180) = 0;
            *(void**)(self + 0x188) = 0;
        }

        p = *(void**)(self + 0x120);
        if (p) {
            DAT_1465a34c0(p);
            *(void**)(self + 0x120) = 0;
            *(void**)(self + 0x128) = 0;
            *(void**)(self + 0x130) = 0;
        }
    } catch (...) {
        if (self) DAT_1465a34c0(self);
    }
}
}   // namespace f4m_142670eb0
