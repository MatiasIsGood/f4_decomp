// src/f4staging/f4blk_142600000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <vector>

// @f4 0x14260a050
namespace f4m_14260a050 {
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
    void FUN_14260a050(Value_142610040* p, const Value_142610040& value);
};

void Allocator_142610040::FUN_14260a050(Value_142610040* p, const Value_142610040& value)
{
    ::new ((void*)p) Value_142610040(value);
}
}   // namespace f4m_14260a050

// @f4 0x14260a120
namespace f4m_14260a120 {
extern void (*DAT_1465a34c0)(void* allocation);

struct Buffer
{
    void* storage;
    size_t size;
    size_t capacity;

    void Release()
    {
        if (storage)
        {
            DAT_1465a34c0(storage);
            storage = 0;
            size = 0;
            capacity = 0;
        }
    }
};

struct Workspace
{
    Buffer primary;
    uint8_t workspaceState[0x68];
    Buffer scratch;
};

struct BufferManager;

void FUN_14260a120(BufferManager* manager, Workspace* workspace)
{
    if (workspace)
    {
        workspace->scratch.Release();
        workspace->primary.Release();
    }
}
}   // namespace f4m_14260a120

// @f4 0x14260a180
namespace f4m_14260a180 {
extern "C" void (__fastcall *DAT_1465a34c0)(void* ptr);

struct _Vec_14260a180 {
    void* ptr;
    void* end;
    void* cap;
};

struct _Pair_14260a180 {
    _Vec_14260a180 a;
    uint8_t pad18[0x68];
    _Vec_14260a180 b;
};

// Releases both vector buffers in the pair if non-null and zeroes their bounds.
// src: reasoned name
void FreePair_14260a180(void* unused, _Pair_14260a180* p) {
    if (p) {
        if (p->b.ptr) {
            DAT_1465a34c0(p->b.ptr);
            p->b.ptr = 0;
            p->b.end = 0;
            p->b.cap = 0;
        }
        if (p->a.ptr) {
            DAT_1465a34c0(p->a.ptr);
            p->a.ptr = 0;
            p->a.end = 0;
            p->a.cap = 0;
        }
    }
}
}   // namespace f4m_14260a180

// @f4 0x14260a360
namespace f4m_14260a360 {
struct InsertTag_14260a360
{
};

struct WideIterator_14260a360
{
	wchar_t* m_ptr;
	WideIterator_14260a360(wchar_t* a_ptr) : m_ptr(a_ptr) {}
};

struct MoveIterator_14260a360
{
	wchar_t* m_current;
};

struct WideVector_14260a360
{
	wchar_t* m_first;
	wchar_t* m_last;
	wchar_t* m_end;

	void FUN_142609800(WideIterator_14260a360 a_where, MoveIterator_14260a360 a_first, MoveIterator_14260a360 a_last, InsertTag_14260a360 a_tag);
	WideIterator_14260a360 FUN_14260a360(WideIterator_14260a360 a_where, MoveIterator_14260a360 a_first, MoveIterator_14260a360 a_last);
};

WideIterator_14260a360 WideVector_14260a360::FUN_14260a360(WideIterator_14260a360 a_where, MoveIterator_14260a360 a_first, MoveIterator_14260a360 a_last)
{
	unsigned long long offset = a_where.m_ptr - m_first;
	InsertTag_14260a360 tag;
	FUN_142609800(a_where, a_first, a_last, tag);
	return WideIterator_14260a360(m_first + offset);
}
}   // namespace f4m_14260a360

// @f4 0x14260a500
namespace f4m_14260a500 {
uint64_t FUN_142609ad0(uint64_t, uint64_t, uint64_t, uint32_t, uint64_t);

uint64_t FUN_14260a500(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    if (!(arg1 == arg2)) {
        if (!(arg2 == arg3)) {
            FUN_142609ad0(arg1, arg2, arg3, 0, 0);
        }
    }
    return arg1 + (static_cast<uint64_t>((static_cast<int64_t>((arg3 - arg2)) >> 1)) * 2);
}
}   // namespace f4m_14260a500

// @f4 0x14260a550
namespace f4m_14260a550 {
extern void FUN_142608120(void);

int64_t FUN_14260a550(uint64_t argument1,int64_t argument2)
{
  uint64_t *length = (uint64_t *)(argument2 + 8);
  *length = 0;
  int64_t result = argument2;
  *(uint8_t *)(argument2 + 0x10) = 0;
  FUN_142608120();
  return result;
}
}   // namespace f4m_14260a550

// @f4 0x14260a830
namespace f4m_14260a830 {
extern "C" void FUN_1425fc510(void* dst, const char* src, void* ptr);

struct _Base_14260a830 {
    uint8_t pad00[0x8];
    void* ptr;
};

struct _MoveObj_14260a830 : _Base_14260a830 {
    char buf[8];

    _MoveObj_14260a830* MoveConstruct_14260a830(_MoveObj_14260a830* rhs);
};

// Move-constructs by zeroing destination, transferring payload via FUN_1425fc510, and clearing source.
// src: reasoned name
_MoveObj_14260a830* _MoveObj_14260a830::MoveConstruct_14260a830(_MoveObj_14260a830* rhs) {
    ptr = 0;
    buf[0] = 0;
    FUN_1425fc510(this, rhs->buf, rhs->ptr);
    rhs->ptr = 0;
    rhs->buf[0] = 0;
    return this;
}
}   // namespace f4m_14260a830

// @f4 0x14260a890
namespace f4m_14260a890 {
void FUN_14260a9b0(void* apThis);

void* FUN_14260a890(void* apThis)
{
	FUN_14260a9b0(apThis);
	return apThis;
}
}   // namespace f4m_14260a890

// @f4 0x14260a8d0
namespace f4m_14260a8d0 {
// src: PC_PDB_2019 0x14260a8d0
struct FixedVectorBase
{
	void* volatile m_p0;
	void* volatile m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl2_14260a8d0 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2_14260a8d0();
};

void FUN_1425ffab0(void* apThis);

FixedVectorImpl2_14260a8d0::FixedVectorImpl2_14260a8d0()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	FUN_1425ffab0(this);
}
}   // namespace f4m_14260a8d0

// @f4 0x14260a910
namespace f4m_14260a910 {
// src: PC_PDB_2019 0x14260a910
struct FixedVectorBase
{
	void* volatile m_p0;
	void* volatile m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl2_14260a910 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2_14260a910();
};

void FUN_14260cd50(void* apThis);

FixedVectorImpl2_14260a910::FixedVectorImpl2_14260a910()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	FUN_14260cd50(this);
}
}   // namespace f4m_14260a910

// @f4 0x14260a950
namespace f4m_14260a950 {
extern "C" void FUN_1425fc510(void* dst, const char* src, void* ptr);

struct _Base_14260a950 {
    uint8_t pad00[0x8];
    void* ptr;
};

struct _MoveObj_14260a950 : _Base_14260a950 {
    char buf[8];

    _MoveObj_14260a950* MoveConstruct_14260a950(_MoveObj_14260a950* rhs);
};

// Move-constructs by zeroing destination, transferring payload via FUN_1425fc510, and clearing source.
// src: reasoned name
_MoveObj_14260a950* _MoveObj_14260a950::MoveConstruct_14260a950(_MoveObj_14260a950* rhs) {
    ptr = 0;
    buf[0] = 0;
    FUN_1425fc510(this, rhs->buf, rhs->ptr);
    rhs->ptr = 0;
    rhs->buf[0] = 0;
    return this;
}
}   // namespace f4m_14260a950

// @f4 0x14260a9b0
namespace f4m_14260a9b0 {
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

class FixedStringMove_14260a9b0;
extern void FUN_14260cb60(FixedStringMove_14260a9b0* self, const char* s, size_t n);

class FixedStringMove_14260a9b0 {
public:
    std::vector<char, bnet::_impl::StdAllocator<char> > heap;
    size_t len;
    char buf[33];

    FixedStringMove_14260a9b0(FixedStringMove_14260a9b0&& other);
    FixedStringMove_14260a9b0() : heap(), len(0) {}
};

// FUN_14260a9b0 is the move constructor of the 32-character fixed string.
FixedStringMove_14260a9b0::FixedStringMove_14260a9b0(FixedStringMove_14260a9b0&& other)
    : heap()
    , len(0)
{
    buf[0] = 0;
    heap.last = heap.first;
    if (other.heap.end - other.heap.first != 0) {
        heap = static_cast<std::vector<char, bnet::_impl::StdAllocator<char> >&&>(other.heap);
        len = other.len;
    } else {
        FUN_14260cb60(this, other.buf, other.len);
    }
    other.len = 0;
    other.buf[0] = 0;
    other.heap.last = other.heap.first;
}
}   // namespace f4m_14260a9b0

// @f4 0x14260aa60
namespace f4m_14260aa60 {
// src: PC_PDB_2019 0x14260aa60
struct FixedVectorBase
{
	void* volatile m_p0;
	void* volatile m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl2_14260aa60 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2_14260aa60();
};

void FUN_1425ffab0(void* apThis);

FixedVectorImpl2_14260aa60::FixedVectorImpl2_14260aa60()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	FUN_1425ffab0(this);
}
}   // namespace f4m_14260aa60

// @f4 0x14260aaa0
namespace f4m_14260aaa0 {
// src: PC_PDB_2019 0x14260aaa0
struct FixedVectorBase
{
	void* volatile m_p0;
	void* volatile m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl2_14260aaa0 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2_14260aaa0();
};

void FUN_14260cd50(void* apThis);

FixedVectorImpl2_14260aaa0::FixedVectorImpl2_14260aaa0()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	FUN_14260cd50(this);
}
}   // namespace f4m_14260aaa0

// @f4 0x14260aae0
namespace f4m_14260aae0 {
void FUN_14260c570(void* dst, void* src);
void FUN_14260cfb0(void* self, const wchar_t* str, size_t len);

namespace bnet {

struct WCharVec {
    wchar_t* first;
    wchar_t* last;
    wchar_t* end;

    WCharVec() : first(0), last(0), end(0) {}
    ~WCharVec();
    void clear() { last = first; }
    size_t capacity() const { return end - first; }
};

struct FixedStringW48 {
    WCharVec vec;
    size_t length;
    wchar_t buffer[48];

    FixedStringW48(FixedStringW48&& other);
};

FixedStringW48::FixedStringW48(FixedStringW48&& other)
    : vec(), length(0) {
    buffer[0] = 0;
    vec.clear();
    if (other.vec.capacity() > 0) {
        FUN_14260c570(this, &other);
        length = other.length;
    } else {
        FUN_14260cfb0(this, other.buffer, other.length);
    }
    other.length = 0;
    other.buffer[0] = 0;
    other.vec.clear();
}

}
}   // namespace f4m_14260aae0

// @f4 0x14260ab70
namespace f4m_14260ab70 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

// bnet::_impl::FixedString-style wide string (vector header + length + inline buffer); neutral stand-in names
struct VecBase_14260acf0
{
    void _Orphan_all() {}
};

struct WideFixedStringBase_14260acf0
{
    struct Vec : public VecBase_14260acf0
    {
        Vec() : _Myfirst(0), _Mylast(0), _Myend(0) {}
        void clear() { _Orphan_all(); _Mylast = _Myfirst; }
        wchar_t* _Myfirst;      // 0x00
        wchar_t* _Mylast;       // 0x08
        wchar_t* _Myend;        // 0x10
    };

    WideFixedStringBase_14260acf0() : m_length(0) { m_buffer[0] = 0; m_data.clear(); }
    ~WideFixedStringBase_14260acf0() throw();

    Vec m_data;                 // 0x00
    uint64_t m_length;          // 0x18
    wchar_t m_buffer[1];        // 0x20
};

struct WideFixedString_14260ab70 : public WideFixedStringBase_14260acf0
{
    WideFixedString_14260ab70(const wchar_t* ptr);
};

// Append(const wchar_t*)
void FUN_14260cf40(WideFixedStringBase_14260acf0* self, const wchar_t* ptr);

WideFixedString_14260ab70::WideFixedString_14260ab70(const wchar_t* ptr)
{
    FUN_14260cf40(this, ptr);
}
}   // namespace f4m_14260ab70

// @f4 0x14260ac20
namespace f4m_14260ac20 {
void FUN_14260c570(void* dst, void* src);
void FUN_14260d230(void* self, const wchar_t* str, size_t len);

namespace bnet {

struct WCharVec {
    wchar_t* first;
    wchar_t* last;
    wchar_t* end;

    WCharVec() : first(0), last(0), end(0) {}
    ~WCharVec();
    void clear() { last = first; }
    size_t capacity() const { return end - first; }
};

struct FixedStringW4048 {
    WCharVec vec;
    size_t length;
    wchar_t buffer[4048];

    FixedStringW4048(FixedStringW4048&& other);
};

FixedStringW4048::FixedStringW4048(FixedStringW4048&& other)
    : vec(), length(0) {
    buffer[0] = 0;
    vec.clear();
    if (other.vec.capacity() > 0) {
        FUN_14260c570(this, &other);
        length = other.length;
    } else {
        FUN_14260d230(this, other.buffer, other.length);
    }
    other.length = 0;
    other.buffer[0] = 0;
    other.vec.clear();
}

}
}   // namespace f4m_14260ac20

// @f4 0x14260acd0
namespace f4m_14260acd0 {
void FUN_14260aae0(void* apThis);

void* FUN_14260acd0(void* apThis)
{
	FUN_14260aae0(apThis);
	return apThis;
}
}   // namespace f4m_14260acd0

// @f4 0x14260acf0
namespace f4m_14260acf0 {
// bnet::_impl::FixedString-style wide string (vector header + length + inline buffer); neutral stand-in names
struct VecBase_14260acf0
{
    void _Orphan_all() {}
};

struct WideFixedStringBase_14260acf0
{
    struct Vec : public VecBase_14260acf0
    {
        Vec() : _Myfirst(0), _Mylast(0), _Myend(0) {}
        void clear() { _Orphan_all(); _Mylast = _Myfirst; }
        wchar_t* _Myfirst;      // 0x00
        wchar_t* _Mylast;       // 0x08
        wchar_t* _Myend;        // 0x10
    };

    WideFixedStringBase_14260acf0() : m_length(0) { m_buffer[0] = 0; m_data.clear(); }
    ~WideFixedStringBase_14260acf0() throw();

    Vec m_data;                 // 0x00
    uint64_t m_length;          // 0x18
    wchar_t m_buffer[1];        // 0x20
};

struct WideFixedString_14260acf0 : public WideFixedStringBase_14260acf0
{
    WideFixedString_14260acf0(const wchar_t* ptr);
};

// Append(const wchar_t*)
void FUN_14260cf40(WideFixedStringBase_14260acf0* self, const wchar_t* ptr);

WideFixedString_14260acf0::WideFixedString_14260acf0(const wchar_t* ptr)
{
    FUN_14260cf40(this, ptr);
}
}   // namespace f4m_14260acf0

// @f4 0x14260ad80
namespace f4m_14260ad80 {
// src: reasoned name (the wide-character fixed string constructor)
//
// A wide-character string with a 149-character inline buffer. The storage base owns the heap
// buffer a long string allocates, so its destructor is non-trivial.
class WideStringStorage
{
public:
    ~WideStringStorage();
};

class WideString : public WideStringStorage
{
public:
    WideString(const char* apText);

    wchar_t* mpData;         // 0x00
    wchar_t* mpEnd;          // 0x08
    wchar_t* mpCapacity;     // 0x10
    size_t   muiSize;        // 0x18
    wchar_t  macBuffer[150]; // 0x20
};

size_t FUN_14259b740(const char* apText);
void FUN_14260efa0(WideString* apString, const char* apText, size_t auiLength);

WideString::WideString(const char* apText)
{
    memset(this, 0, offsetof(WideString, macBuffer));
    macBuffer[0] = 0;
    mpEnd = mpData;
    FUN_14260efa0(this, apText, FUN_14259b740(apText) + 1);
}
}   // namespace f4m_14260ad80

// @f4 0x14260ade0
namespace f4m_14260ade0 {
void FUN_14260ac20(void* apThis);

void* FUN_14260ade0(void* apThis)
{
	FUN_14260ac20(apThis);
	return apThis;
}
}   // namespace f4m_14260ade0

// @f4 0x14260ae20
namespace f4m_14260ae20 {
// The base part and the member's copy constructors are not bound to names yet: called by placeholder.
struct CopyBase;
struct CopyMember;
void FUN_14260aae0(CopyBase* apThis, const CopyBase* apOther);
void FUN_14260ac20(CopyMember* apThis, const CopyMember* apOther);

// The first 0x80 bytes of the object (copied by its own copy constructor).
struct CopyBase {
    CopyBase(const CopyBase& arOther) { FUN_14260aae0(this, &arOther); }
    ~CopyBase();

    uint64_t uiData[16];
};

// The member at +0x80 (copied by its own copy constructor).
struct CopyMember {
    CopyMember(const CopyMember& arOther) { FUN_14260ac20(this, &arOther); }
    ~CopyMember();

    uint64_t uiData;
};

namespace FUN_14260ae20 {

class CopyPair : public CopyBase {
public:
    CopyPair(const CopyPair& arOther);

    CopyMember kMember;   // 80
};

// Copy constructor: the base part, then the member.
CopyPair::CopyPair(const CopyPair& arOther) : CopyBase(arOther), kMember(arOther.kMember)
{
}

}
}   // namespace f4m_14260ae20

// @f4 0x14260aed0
namespace f4m_14260aed0 {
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

namespace bnet_std { struct void_t {}; }

struct HttpRequest_14260ca10 { void AddUserAgentHeader(const void* globalInfo); };

namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};
template <int N, int A, int B, class Alloc> class FixedString {};
template <class T, int N, int A, class Alloc> class FixedVector {};
template <class T> class Vector_14260aed0 {};
}
class HttpResponseInfo;
template <class T> class UniquePtr {};
template <class T> class Count {};
template <class A, class B> class Callback {};

template <class Cb>
class HttpRequest : public HttpRequestBase_142625850 {
public:
    Member215d8_142625850 m_215d8;
    CbSlot_142625850 m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_142625850& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_142625850& cb, bool a7)
    : HttpRequestBase_142625850(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_14260ca10*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(DAT_143067ba0);
}
}   // namespace f4m_14260aed0

// @f4 0x14260afd0
namespace f4m_14260afd0 {
void FUN_14260aae0(void* apThis);

void* FUN_14260afd0(void* apThis)
{
	FUN_14260aae0(apThis);
	return apThis;
}
}   // namespace f4m_14260afd0

// @f4 0x14260aff0
namespace f4m_14260aff0 {
// bnet-style fixed string: std::vector storage + length + inline buffer (neutral stand-in names)
struct WideFixedStringBase_14260aff0
{
    WideFixedStringBase_14260aff0() : m_length(0)
    {
        m_buffer[0] = 0;
        m_data.clear();
    }

    std::vector<wchar_t> m_data;    // 0x00
    uint64_t m_length;              // 0x18
    wchar_t m_buffer[1];            // 0x20
};

struct WideFixedString_14260aff0 : public WideFixedStringBase_14260aff0
{
    WideFixedString_14260aff0(const wchar_t* ptr);
};

void FUN_14260cf40(WideFixedStringBase_14260aff0* self, const wchar_t* ptr);

WideFixedString_14260aff0::WideFixedString_14260aff0(const wchar_t* ptr)
{
    FUN_14260cf40(this, ptr);
}
}   // namespace f4m_14260aff0
