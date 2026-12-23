// src/f4staging/f4blk_142690000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <xmemory>
#include <vector>
#include <intrin.h>

// @f4 0x14269a030
namespace f4m_14269a030 {
struct Tag
{
};
void FUN_14269a0e0(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void FUN_14269a030(void* apThis, void* apA, void* apB, void* apC)
{
	Tag kTag;
	FUN_14269a0e0(apA, apB, apC, &kTag, 0, kTag);
}
}   // namespace f4m_14269a030

// @f4 0x14269a070
namespace f4m_14269a070 {
struct NamedCountEntry;
void FUN_14269a260(void* apThis, NamedCountEntry* apItem);

namespace bnet
{
namespace _impl
{

template <class T>
class StdAllocator
{
public:
    template <class U>
    void construct(U* apItem)
    {
        ::new (static_cast<void*>(apItem)) U();
    }
    void destroy(T* apItem)
    {
        FUN_14269a260(this, apItem);
    }
};

namespace _detail
{

// The heap block a FixedString moves to once its text outgrows the local buffer.
template <class CharT>
struct HeapCharVector
{
    HeapCharVector() : pFirst(0), pLast(0), pEnd(0) {}
    ~HeapCharVector();

    void Clear() { pLast = pFirst; }

    CharT* pFirst;
    CharT* pLast;
    CharT* pEnd;
};

// A string that keeps short text in its own buffer and moves to the heap when it grows.
template <class CharT, size_t LocalSize, bool abGrow, bool abTerminate, class Allocator>
class FixedString
{
public:
    FixedString() : m_heap(), m_length(0)
    {
        m_local[0] = 0;
        m_heap.Clear();
    }

private:
    HeapCharVector<CharT> m_heap;
    size_t m_length;
    CharT m_local[LocalSize];
};

}
}
}

typedef bnet::_impl::_detail::FixedString<char, 64, true, true, bnet::_impl::StdAllocator<char> > NameString;

// A named entry with two counters ahead of its name.
struct NamedCountEntry
{
    NamedCountEntry() : uiCount(0), uiTotal(0), kName() {}
    ~NamedCountEntry();

    uint64_t uiCount;
    uint64_t uiTotal;
    NameString kName;
};

// src: reasoned name; the standard library's default-construct-n over raw storage (std::_Uninit_def_fill_n shape)
// Default-constructs aCount entries in raw storage, destroying the ones already built if a constructor throws.
void FUN_14269a070(NamedCountEntry* apFirst, size_t aCount, bnet::_impl::StdAllocator<NamedCountEntry>& arAllocator)
{
    NamedCountEntry* pNext = apFirst;
    try
    {
        for (; 0 < aCount; --aCount, ++apFirst)
            arAllocator.construct(apFirst);
    }
    catch (...)
    {
        for (; pNext != apFirst; ++pNext)
            arAllocator.destroy(pNext);
        throw;
    }
}
}   // namespace f4m_14269a070

// @f4 0x14269a0e0
namespace f4m_14269a0e0 {
// Destroys one element through the allocator.
void FUN_14269a260(void* allocator, void* element);

namespace bnet {
namespace _impl {
template <class T>
class StdAllocator : public std::allocator<T> {
public:
    StdAllocator() throw() {}
    void destroy(T* p) { FUN_14269a260(this, p); }
};

namespace _detail {
template <class Char, int N1, int N2, int N3, class Alloc>
class FixedString {
public:
    char pad[0x60];
    FixedString(FixedString&&);
    ~FixedString();
};
}

template <int N1, int N2, int N3, class Alloc>
class FixedString : public _detail::FixedString<char, N1, N2, N3, Alloc> {
public:
    FixedString(FixedString&& o) : _detail::FixedString<char, N1, N2, N3, Alloc>((_detail::FixedString<char, N1, N2, N3, Alloc>&&)o) {}
};
}

typedef _impl::FixedString<64, 1, 1, _impl::StdAllocator<char> > FixedString64;

class CdpChunk {
public:
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    FixedString64 unk10;
    CdpChunk(CdpChunk&& o) : unk00(o.unk00), unk08(o.unk08), unk10((FixedString64&&)o.unk10) {}
    ~CdpChunk() {}
};
}

typedef bnet::CdpChunk TargetElement;
typedef bnet::_impl::StdAllocator<TargetElement> TargetAlloc;

// src: PDB 1.10.155 0x14269a0e0

template TargetElement* std::_Uninit_move<TargetElement*, TargetElement*, TargetAlloc, TargetElement>(
    TargetElement*, TargetElement*, TargetElement*, std::_Wrap_alloc<TargetAlloc>&, TargetElement*, std::_Nonscalar_ptr_iterator_tag);
}   // namespace f4m_14269a0e0

// @f4 0x14269a150
namespace f4m_14269a150 {
struct Tag
{
};
void FUN_14269a070(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void FUN_14269a150(void* apA, void* apB, void* apC)
{
	Tag kTag;
	FUN_14269a070(apA, apB, apC, 0, kTag);
}
}   // namespace f4m_14269a150

// @f4 0x14269a170
namespace f4m_14269a170 {
// FUN_14269a170: passes its four arguments on to FUN_14269a0e0 with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag_14269a170 {
};

void FUN_14269a0e0(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag_14269a170 a_tag);

void FUN_14269a170(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag_14269a170 tag;
    FUN_14269a0e0(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace f4m_14269a170

// @f4 0x14269a1e0
namespace f4m_14269a1e0 {
class Field
{
public:
    void* m_a;
    void* m_b;
    void* m_c;
    void* m_d;
    char m_buf[64];
    Field() { }
    Field(Field&& other);
};

void FUN_14258dec0(void* dst, void* src);

class Obj
{
public:
    void* m_f0;
    void* m_f1;
    Field m_field;
    Obj(Obj&& other, Obj* target)
    {
        if (target)
        {
            m_f0 = other.m_f0;
            m_f1 = other.m_f1;
            void* d = &m_field;
            void* s = &other.m_field;
            FUN_14258dec0(d, s);
        }
    }
};

// src: PC_PDB_2019 0x14269a1e0
void FUN_14269a1e0(void* self, Obj* dst, Obj& src)
{
    new (dst) Obj(static_cast<Obj&&>(src), dst);
}
}   // namespace f4m_14269a1e0

// @f4 0x14269a220
namespace f4m_14269a220 {
class Field
{
public:
    void* m_a;
    void* m_b;
    void* m_c;
    void* m_d;
    char m_buf[64];
    Field() { }
    Field(Field&& other);
};

void FUN_14258dec0(void* dst, void* src);

class Obj
{
public:
    void* m_f0;
    void* m_f1;
    Field m_field;
    Obj(Obj&& other, Obj* target)
    {
        if (target)
        {
            m_f0 = other.m_f0;
            m_f1 = other.m_f1;
            void* d = &m_field;
            void* s = &other.m_field;
            FUN_14258dec0(d, s);
        }
    }
};

// src: PC_PDB_2019 0x14269a220
void FUN_14269a220(void* self, Obj* dst, Obj& src)
{
    new (dst) Obj(static_cast<Obj&&>(src), dst);
}
}   // namespace f4m_14269a220

// @f4 0x14269a260
namespace f4m_14269a260 {
extern void (*DAT_1465a34c0)(void* block);
struct Object_14269a260 {
    char pad00[0x10];
    void* first;  // 10
    void* last;   // 18
    void* end;    // 20
};

// Frees the object's block at +0x10 through the function at 0x1465a34c0 and clears it.
void FUN_14269a260(void* self, Object_14269a260* object)
{
    if (object) {
        if (object->first) {
            DAT_1465a34c0(object->first);
            object->first = 0;
            object->last = 0;
            object->end = 0;
        }
    }
}
}   // namespace f4m_14269a260

// @f4 0x14269a2a0
namespace f4m_14269a2a0 {
extern void (*DAT_1465a34c0)(void* block);
struct Object_14269a2a0 {
    char pad00[0x10];
    void* first;  // 10
    void* last;   // 18
    void* end;    // 20
};

// Frees the object's block at +0x10 through the function at 0x1465a34c0 and clears it.
void FUN_14269a2a0(void* self, Object_14269a2a0* object)
{
    if (object) {
        if (object->first) {
            DAT_1465a34c0(object->first);
            object->first = 0;
            object->last = 0;
            object->end = 0;
        }
    }
}
}   // namespace f4m_14269a2a0

// @f4 0x14269a330
namespace f4m_14269a330 {
void FUN_14269a390(void* apThis);

void* FUN_14269a330(void* apThis)
{
	FUN_14269a390(apThis);
	return apThis;
}
}   // namespace f4m_14269a330

// @f4 0x14269a350
namespace f4m_14269a350 {
// src: PC_PDB_2019 0x14269a350
struct UnwindBase
{
	~UnwindBase();
};

struct FixedVectorImpl2_14269a350 : UnwindBase
{
	void* volatile m_p0;
	void* volatile m_p1;
	void* m_p2;
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2_14269a350();
};

void FUN_142594520(void* apThis);

FixedVectorImpl2_14269a350::FixedVectorImpl2_14269a350()
{
	m_p0 = 0;
	m_p1 = 0;
	m_p2 = 0;
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	FUN_142594520(this);
}
}   // namespace f4m_14269a350

// @f4 0x14269a390
namespace f4m_14269a390 {
// src: PDB 1.10.155

namespace bnet { namespace _impl {
template <class T> class StdAllocator {};
}}

namespace std {
template <class T, class Alloc>
class vector {
public:
    T* first;
    T* last;
    T* end;
    vector() : first(0), last(0), end(0) {}
    ~vector();
    vector& operator=(vector&& other);
};
}

namespace bnet { namespace _impl { namespace _detail {
template <class CharT, int N, int A, int B, class Alloc>
class FixedString {
public:
    std::vector<CharT, Alloc> heap;
    size_t len;
    CharT buf[N + 1];

    FixedString(FixedString&& other);
private:
    void Append(const CharT* s, size_t n);
};
}}}

template <>
bnet::_impl::_detail::FixedString<char, 256, 1, 1, bnet::_impl::StdAllocator<char> >::FixedString(FixedString&& other)
    : heap()
    , len(0)
{
    buf[0] = 0;
    heap.last = heap.first;
    if (other.heap.end - other.heap.first != 0) {
        heap = static_cast<std::vector<char, bnet::_impl::StdAllocator<char> >&&>(other.heap);
        len = other.len;
    } else {
        Append(other.buf, other.len);
    }
    other.len = 0;
    other.buf[0] = 0;
    other.heap.last = other.heap.first;
}
}   // namespace f4m_14269a390

// @f4 0x14269a420
namespace f4m_14269a420 {
// src: PC_PDB_2019 0x14269a420
struct UnwindBase
{
	~UnwindBase();
};

struct FixedVectorImpl2_14269a420 : UnwindBase
{
	void* volatile m_p0;
	void* volatile m_p1;
	void* m_p2;
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2_14269a420();
};

void FUN_142594520(void* apThis);

FixedVectorImpl2_14269a420::FixedVectorImpl2_14269a420()
{
	m_p0 = 0;
	m_p1 = 0;
	m_p2 = 0;
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	FUN_142594520(this);
}
}   // namespace f4m_14269a420

// @f4 0x14269a4a0
namespace f4m_14269a4a0 {
// bnet wide string constructed from text: clears, then appends the text including its terminator.
unsigned __int64 FUN_14259b740(const wchar_t* text); // string length

class WideString_14269a4a0
{
public:
    WideString_14269a4a0(const wchar_t* text);
    void FUN_1426287e0(const wchar_t* text, unsigned __int64 count); // append
    std::vector<wchar_t> m_dynamicBuffer;
    unsigned __int64 m_length;
    wchar_t m_buffer[16];
};

WideString_14269a4a0::WideString_14269a4a0(const wchar_t* text) : m_length(0)
{
    m_buffer[0] = 0;
    m_dynamicBuffer.clear();
    FUN_1426287e0(text, FUN_14259b740(text) + 1);
}
}   // namespace f4m_14269a4a0

// @f4 0x14269a500
namespace f4m_14269a500 {
// src: PDB 1.10.155

extern "C" const char DAT_143067ba0[];

struct SmallVec_14269a500;
void FUN_14260e0f0(SmallVec_14269a500* self, size_t cap);
void FUN_142610640(SmallVec_14269a500* self, const char* const* val);

struct SmallVec_14269a500 {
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

struct CbSlot_14269a500 {
    uint8_t unk00[0x18];
    ~CbSlot_14269a500();
};

struct CbBase_14269a500 {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot_14269a500 Clone() const;
};

struct Member215d8_14269a500;
void FUN_142674c80(Member215d8_14269a500* self);
struct Member215d8_14269a500 {
    uint8_t unk00[0x1070];
    Member215d8_14269a500() { FUN_142674c80(this); }
    ~Member215d8_14269a500();
};

struct HttpRequestBase_14269a500;
void FUN_14267e320(HttpRequestBase_14269a500* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase_14269a500 {
    virtual ~HttpRequestBase_14269a500();
    uint8_t unk08[0x1158];
    SmallVec_14269a500 headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase_14269a500(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        FUN_14267e320(this, globalInfo, method, a4, a5, a7);
    }
};

struct HttpRequest_14269af80 { void AddUserAgentHeader(const void* globalInfo); };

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
class CdpFileInfoResult;
template <class Cb>
class HttpRequest : public HttpRequestBase_14269a500 {
public:
    Member215d8_14269a500 m_215d8;
    CbSlot_14269a500 m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_14269a500& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::CdpFileInfoResult>, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_14269a500& cb, bool a7)
    : HttpRequestBase_14269a500(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_14269af80*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(DAT_143067ba0);
}
}   // namespace f4m_14269a500

// @f4 0x14269a600
namespace f4m_14269a600 {
struct BufBase_14269a600
{
    char* begin;
    char* cur;
    char* end;
    char* limit;
    uint16_t flags;

    BufBase_14269a600() throw() { char** d = &begin; *d = 0; cur = 0; end = 0; limit = 0; flags = 0; cur = *d; }
    ~BufBase_14269a600();
    void FUN_1426287e0(const char* s, size_t n);
};

struct Buffer_14269a600 : BufBase_14269a600
{
    Buffer_14269a600(const char* s);
};

size_t FUN_14259b740(const char* s);

Buffer_14269a600::Buffer_14269a600(const char* s)
{
    FUN_1426287e0(s, FUN_14259b740(s) + 1);
}
}   // namespace f4m_14269a600

// @f4 0x14269a710
namespace f4m_14269a710 {
struct Source_14269a710 {
    void* a;         // 00
    void* b;         // 08
    char rest[1];    // 10
};
void FUN_14258dec0(void* rest, const void* other);

// Copies the two pointers, then the rest through FUN_14258dec0.
Source_14269a710* FUN_14269a710(Source_14269a710* to, const Source_14269a710* from)
{
    to->a = from->a;
    to->b = from->b;
    FUN_14258dec0(to->rest, from->rest);
    return to;
}
}   // namespace f4m_14269a710

// @f4 0x14269a960
namespace f4m_14269a960 {
// bnet-style fixed string: std::vector storage + length + inline buffer (neutral stand-in names)
template <class CharT, size_t N>
struct FixedStringBase_14269a960
{
    FixedStringBase_14269a960() : m_length(0)
    {
        m_buffer[0] = 0;
        m_data.clear();
    }

    std::vector<CharT> m_data;      // 0x00
    size_t m_length;                // 0x18
    CharT m_buffer[N];              // 0x20
};

struct Object_14269a960
{
    Object_14269a960();

    uint32_t id;                                        // 0x00
    int32_t index;                                      // 0x04
    void* unk08;                                        // 0x08
    FixedStringBase_14269a960<char, 0x60> str0;         // 0x10
    FixedStringBase_14269a960<char, 0x80> str1;         // 0x90
    FixedStringBase_14269a960<char, 0x40> str2;         // 0x130
    void* unk190;                                       // 0x190
    std::vector<char> data198;                          // 0x198
};

Object_14269a960::Object_14269a960() : id(0), index(-1), unk08(0), unk190(0)
{
}
}   // namespace f4m_14269a960

// @f4 0x14269aa10
namespace f4m_14269aa10 {
struct ArrayBuffer
{
    void* data;
    void* end;
    void* capacity;
    uint64_t size;
};

typedef void (*DataReleaser)(void* data);

extern DataReleaser DAT_1465a34c0;

void FUN_14269aa10(ArrayBuffer* buffer)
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
}   // namespace f4m_14269aa10

// @f4 0x14269aa60
namespace f4m_14269aa60 {
// A std::vector-based container (bnet): its destructor empties the vector, clears the count, then destroys the vector.
void FUN_14269c0f0(void* v); // std::vector::~vector

struct Vector_14269aa60
{
    void* first;
    void* last;
    void* end;
    bool empty() const { return first == last; }
    void FUN_14269c350(); // std::vector::clear
    ~Vector_14269aa60() { FUN_14269c0f0(this); }
};

struct Obj_14269aa60
{
    Vector_14269aa60 items;
    unsigned __int64 count;
    ~Obj_14269aa60();
};

void FUN_14269b340(Obj_14269aa60* self);

Obj_14269aa60::~Obj_14269aa60()
{
    if (items.empty())
        FUN_14269b340(this);
    else
        items.FUN_14269c350();
    count = 0;
}
}   // namespace f4m_14269aa60

// @f4 0x14269aaa0
namespace f4m_14269aaa0 {
extern "C" {
    extern void* DAT_14306b568;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_14269aaa0 {
    ~Member_14269aaa0() {
        FUN_14260c2a0(this);
    }
};

struct Base_14269aaa0 {
    void* vftable;
    ~Base_14269aaa0() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_14269aaa0 : public Base_14269aaa0 {
    char unk08[0x215d0];
    Member_14269aaa0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_14269aaa0();
};

// src: PDB 1.10.155
HttpRequest_14269aaa0::~HttpRequest_14269aaa0() {
    vftable = &DAT_14306b568;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_14269aaa0

// @f4 0x14269ab00
namespace f4m_14269ab00 {
void FUN_14269c0f0();

void FUN_14269ab00(void)
{
    FUN_14269c0f0();
    return;
}
}   // namespace f4m_14269ab00

// @f4 0x14269ab10
namespace f4m_14269ab10 {
extern void (*DAT_1465a34c0)(void* block);
struct Object_14269ab10 {
    char pad00[0x10];
    void* block;  // 10
    void* end;    // 18
    void* limit;  // 20
};

// Frees the block through the function at 0x1465a34c0 and clears the three pointers.
void FUN_14269ab10(Object_14269ab10* object)
{
    if (object->block) {
        DAT_1465a34c0(object->block);
        object->block = 0;
        object->end = 0;
        object->limit = 0;
    }
}
}   // namespace f4m_14269ab10

// @f4 0x14269ab40
namespace f4m_14269ab40 {
extern "C" {
    extern void* DAT_14306b568;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_14269ab40 {
    ~Member_14269ab40() {
        FUN_14260c2a0(this);
    }
};

struct Base_14269ab40 {
    void* vftable;
    ~Base_14269ab40() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_14269ab40 : public Base_14269ab40 {
    char unk08[0x215d0];
    Member_14269ab40 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_14269ab40();
};

// src: PDB 1.10.155
HttpRequest_14269ab40::~HttpRequest_14269ab40() {
    vftable = &DAT_14306b568;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_14269ab40

// @f4 0x14269aba0
namespace f4m_14269aba0 {
extern "C" {
extern unsigned __int64 DAT_1465a34c0;
void FUN_14269b340(void* chunks);
void FUN_14269c350(void* chunks);
void FUN_14269c0f0(void* chunks);
}

struct CdpChunkVector {
    void* first;
    void* last;
    void* reserved;
    void* storage;
};

struct CdpFileInfoResult {
    char gap0[0x10];
    CdpChunkVector field10;
    char gap30[0x60];
    CdpChunkVector field90;
    char gapB0[0x80];
    CdpChunkVector field130;
    char gap150[0x40];
    CdpChunkVector chunks;
};

void FUN_14269aba0(CdpFileInfoResult* self)
{
    CdpChunkVector* chunks = &self->chunks;
    try {
        if (chunks->first == chunks->last)
            FUN_14269b340(chunks);
        else
            FUN_14269c350(chunks);
        chunks->storage = nullptr;
        FUN_14269c0f0(chunks);
        __nop();

        if (self->field130.first != nullptr) {
            ((void (*)(void*))DAT_1465a34c0)(self->field130.first);
            self->field130.first = nullptr;
            self->field130.last = nullptr;
            self->field130.reserved = nullptr;
        }
        if (self->field90.first != nullptr) {
            ((void (*)(void*))DAT_1465a34c0)(self->field90.first);
            self->field90.first = nullptr;
            self->field90.last = nullptr;
            self->field90.reserved = nullptr;
        }
        if (self->field10.first != nullptr) {
            ((void (*)(void*))DAT_1465a34c0)(self->field10.first);
            self->field10.first = nullptr;
            self->field10.last = nullptr;
            self->field10.reserved = nullptr;
        }
    } catch (...) {
        FUN_14269c0f0(chunks);
        ((void (*)(void*))DAT_1465a34c0)(self);
    }
}
}   // namespace f4m_14269aba0

// @f4 0x14269ac70
namespace f4m_14269ac70 {
struct Data_14269ac70
{
    uint64_t unk00;    
    uint64_t unk08;    
    uint64_t unk10;    
    uint64_t unk18;    
    uint8_t unk20;     
};

struct Holder_14269ac70
{
    uint64_t unk00;        
    uint64_t unk08;        
    Data_14269ac70 data;   
};

extern "C" void FUN_1425926e0(Data_14269ac70* destination, Data_14269ac70* source);
extern "C" void FUN_142594c00(Data_14269ac70* destination, uint8_t* source, uint64_t length);

static inline void resetData_14269ac70(Data_14269ac70* data)
{
    data->unk18 = 0;
    (&data->unk20)[0] = 0;
    data->unk08 = data->unk00;
}

Holder_14269ac70* FUN_14269ac70(Holder_14269ac70* destination, Holder_14269ac70* source)
{
    Data_14269ac70* sourceData = &source->data;

    destination->unk00 = source->unk00;
    destination->unk08 = source->unk08;

    Data_14269ac70* destinationData = &destination->data;
    resetData_14269ac70(destinationData);

    if ((sourceData->unk10 - sourceData->unk00) != 0)
    {
        FUN_1425926e0(destinationData, sourceData);
        destinationData->unk18 = sourceData->unk18;
    }
    else
    {
        FUN_142594c00(destinationData, &sourceData->unk20, sourceData->unk18);
    }

    resetData_14269ac70(sourceData);

    return destination;
}
}   // namespace f4m_14269ac70

// @f4 0x14269ada0
namespace f4m_14269ada0 {
namespace bnet
{
namespace _impl
{
namespace _detail
{

// Callee FUN_14260d230 logs "Appending FixedString with nullptr"
// and appends count wchar_t elements from data to this string.
extern "C" void FUN_14260d230(struct FixedStringW2000* apString, const wchar_t* apData, size_t uiCount);

struct FixedStringW2000
{
    wchar_t* begin;
    wchar_t* cur;
    wchar_t* end;
    size_t len;
    wchar_t inlineBuf[2000];

    size_t Capacity() const
    {
        return end - begin;
    }

    size_t Length() const
    {
        return len;
    }

    const wchar_t* Data() const
    {
        return Capacity() > 0 ? begin : inlineBuf;
    }

    // src: STRING "Appending FixedString with nullptr"
    FixedStringW2000& FUN_14269ada0(const FixedStringW2000& other);
};

FixedStringW2000& FixedStringW2000::FUN_14269ada0(const FixedStringW2000& other)
{
    FUN_14260d230(this, other.Data(), other.Length());
    return *this;
}

}  // namespace _detail
}  // namespace _impl
}  // namespace bnet
}   // namespace f4m_14269ada0

// @f4 0x14269ae00
namespace f4m_14269ae00 {
extern "C" {
    extern void* DAT_14306b568;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_14269ae00 {
    ~Member_14269ae00() {
        FUN_14260c2a0(this);
    }
};

struct Base_14269ae00 {
    void* vftable;
    ~Base_14269ae00() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_14269ae00 : public Base_14269ae00 {
    char unk08[0x215d0];
    Member_14269ae00 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_14269ae00() {
        vftable = &DAT_14306b568;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_14269ae00(HttpRequest_14269ae00* p, unsigned int flags) {
    p->~HttpRequest_14269ae00();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_14269ae00

// @f4 0x14269ae80
namespace f4m_14269ae80 {
extern void (*DAT_1465a34c0)(void* block);
struct Object_14269ae80 {
    char pad00[0x10];
    void* first;  // 10
    void* last;   // 18
    void* end;    // 20
};
void FUN_140003110(void* memory);

// Frees the object's block (through the function at 0x1465a34c0), freeing the object when flags bit 0 is set.
Object_14269ae80* FUN_14269ae80(Object_14269ae80* object, uint32_t flags)
{
    if (object->first) {
        DAT_1465a34c0(object->first);
        object->first = 0;
        object->last = 0;
        object->end = 0;
    }
    if (flags & 1) {
        FUN_140003110(object);
    }
    return object;
}
}   // namespace f4m_14269ae80

// @f4 0x14269aed0
namespace f4m_14269aed0 {
extern "C" {
    extern void* DAT_14306b568;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_14269aed0 {
    ~Member_14269aed0() {
        FUN_14260c2a0(this);
    }
};

struct Base_14269aed0 {
    void* vftable;
    ~Base_14269aed0() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_14269aed0 : public Base_14269aed0 {
    char unk08[0x215d0];
    Member_14269aed0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_14269aed0() {
        vftable = &DAT_14306b568;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_14269aed0(HttpRequest_14269aed0* p, unsigned int flags) {
    p->~HttpRequest_14269aed0();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_14269aed0

// @f4 0x14269af50
namespace f4m_14269af50 {
void FUN_14269aba0(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_14269af50(void* apArg1, int apArg2)
{
    FUN_14269aba0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14269af50
