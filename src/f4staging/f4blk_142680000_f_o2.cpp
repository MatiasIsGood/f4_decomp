// src/f4staging/f4blk_142680000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <new>
#include <type_traits>

// @f4 0x14268f020
namespace f4m_14268f020 {
struct DynFixedStringBase {
    const char* m_ptr;
    const char* m_unk08;
    size_t m_capacity;
    size_t m_length;
    char m_inline[16];

    DynFixedStringBase() {
        memset(this, 0, 0x21);
    }

    ~DynFixedStringBase();
};

void FUN_1426123e0(DynFixedStringBase* str, const char* text, size_t length);

struct DynFixedString : DynFixedStringBase {
    DynFixedString(const DynFixedString& other) : DynFixedStringBase() {
        m_unk08 = m_ptr;
        const char* src = (other.m_capacity == reinterpret_cast<size_t>(other.m_ptr))
            ? other.m_inline
            : other.m_ptr;
        FUN_1426123e0(this, src, other.m_length);
    }
};

struct SubObject {
    uint8_t m_data[0x240];

    void FUN_142611d80(const SubObject& other);
};

struct FUN_14268f020 {
    uint64_t m_header;
    DynFixedString m_name;
    SubObject m_sub;
    uint64_t m_value278;
    uint8_t m_flag280;
    uint8_t m_pad281[7];
    uint64_t m_optionalValue;
    uint8_t m_hasOptional;

    FUN_14268f020(const FUN_14268f020& other);
};

FUN_14268f020::FUN_14268f020(const FUN_14268f020& other)
    : m_header(other.m_header),
      m_name(other.m_name) {
    m_sub.FUN_142611d80(other.m_sub);
    m_value278 = other.m_value278;
    m_flag280 = other.m_flag280;
    m_hasOptional = other.m_hasOptional;
    if (other.m_hasOptional) {
        m_optionalValue = other.m_optionalValue;
    }
}
}   // namespace f4m_14268f020

// @f4 0x14268f540
namespace f4m_14268f540 {
struct Callback_14268f540
{
    void* ctx;
    void (*fn)(void*);
    Callback_14268f540(Callback_14268f540& o) : ctx(o.ctx), fn(o.fn) { o.fn = 0; o.ctx = 0; }
    ~Callback_14268f540() { if (fn) fn(ctx); ctx = 0; }
};

struct Pair_14268f540
{
    void* a;
    void* b;
};

struct Holder_14268f540
{
    void* ctx;
    void (*fn)(void*);
    Pair_14268f540 p;
};

Holder_14268f540* FUN_14268f540(Holder_14268f540* self, Callback_14268f540 c, const Pair_14268f540& pp)
{
    self->ctx = c.ctx;
    self->fn = c.fn;
    c.fn = 0;
    c.ctx = 0;
    self->p = pp;
    return self;
}
}   // namespace f4m_14268f540

// @f4 0x14268f5c0
namespace f4m_14268f5c0 {
void* FUN_14268fc30(void* arg1, void* arg2);

struct EHGuard {
	void* p;
	~EHGuard() { p = 0; }
};

void* FUN_14268f5c0(void* arg1, void* arg2)
{
	EHGuard g;
	g.p = arg1;
	void** p = (void**)arg1;
	p[0] = 0;
	p[1] = 0;
	p[2] = 0;
	p[3] = 0;
	FUN_14268fc30(arg1, arg2);
	return arg1;
}
}   // namespace f4m_14268f5c0

// @f4 0x14268f600
namespace f4m_14268f600 {
// src: reasoned name from the inline character buffer and its allocation state
struct StringAllocation
{
    StringAllocation() : bounds(), capacityEnd(nullptr), length(0) {}
    ~StringAllocation();

    struct Bounds
    {
        Bounds() : begin(nullptr), end(nullptr) {}
        char* begin;
        char* end;
    } bounds;
    char* capacityEnd;
    size_t length;
};

// src: reasoned name from the inline character buffer
class InlineString : private StringAllocation
{
public:
    InlineString(const InlineString& source);

private:
    char* Data()
    {
        return capacityEnd == bounds.begin ? inlineText : bounds.begin;
    }

    const char* Data() const
    {
        return capacityEnd == bounds.begin ? inlineText : bounds.begin;
    }

    char inlineText[200];
};

void FUN_1426715f0(InlineString* destination, const char* text, size_t length);

inline InlineString::InlineString(const InlineString& source)
{
    inlineText[0] = 0;
    bounds.end = bounds.begin;
    FUN_1426715f0(this, source.Data(), source.length);
}

// src: reasoned name from the inline storage and allocation state
struct RecordAllocation
{
    RecordAllocation() : begin(nullptr), end(nullptr), capacityEnd(nullptr), count(0) {}
    ~RecordAllocation();

    void* begin;
    void* end;
    void* capacityEnd;
    size_t count;
};

// src: reasoned name from the array's inline storage
class InlineRecordArray : private RecordAllocation
{
public:
    InlineRecordArray(const InlineRecordArray& source);

private:
    std::aligned_storage<0x4f8, 8>::type inlineRecords;
};

void FUN_14268fb70(InlineRecordArray* destination, const InlineRecordArray* source);

inline InlineRecordArray::InlineRecordArray(const InlineRecordArray& source)
{
    FUN_14268fb70(this, &source);
}

// src: reasoned name from the string record copy constructor
struct StringRecord_142611f30
{
    StringRecord_142611f30(const StringRecord_142611f30& source);
    ~StringRecord_142611f30();

    std::aligned_storage<0xd8, 8>::type contents;
};

// src: reasoned name from the engagement flag and in-place string record
class OptionalStringRecord
{
public:
    OptionalStringRecord(const OptionalStringRecord& source);

private:
    struct Storage
    {
        void Construct(const Storage& source)
        {
            new (&record) StringRecord_142611f30(
                reinterpret_cast<const StringRecord_142611f30&>(source.record));
        }

        std::aligned_storage<sizeof(StringRecord_142611f30), 8>::type record;
    } storage;
    bool engaged;
};

inline OptionalStringRecord::OptionalStringRecord(const OptionalStringRecord& source)
    : engaged(source.engaged)
{
    if (source.engaged) {
        storage.Construct(source.storage);
    }
}

// src: reasoned name from the copied scalar fields and owned records
class RequestRecord
{
public:
    RequestRecord(const RequestRecord& source);

private:
    uint32_t kind;
    uint64_t identifier;
    uint64_t revision;
    bool active;
    InlineString text;
    uint64_t rangeStart;
    uint64_t rangeEnd;
    InlineRecordArray records;
    OptionalStringRecord details;
};

RequestRecord::RequestRecord(const RequestRecord& source)
    : kind(source.kind),
      identifier(source.identifier),
      revision(source.revision),
      active(source.active),
      text(source.text),
      rangeStart(source.rangeStart),
      rangeEnd(source.rangeEnd),
      records(source.records),
      details(source.details)
{
}
}   // namespace f4m_14268f600

// @f4 0x14268f700
namespace f4m_14268f700 {
extern "C" {
    extern void* DAT_143069d38;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_14268f700 {
    ~Member_14268f700() {
        FUN_14260c2a0(this);
    }
};

struct Base_14268f700 {
    void* vftable;
    ~Base_14268f700() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_14268f700 : public Base_14268f700 {
    char unk08[0x215d0];
    Member_14268f700 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_14268f700();
};

// src: PDB 1.10.155
HttpRequest_14268f700::~HttpRequest_14268f700() {
    vftable = &DAT_143069d38;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_14268f700

// @f4 0x14268f760
namespace f4m_14268f760 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_14268f760(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_14268f760

// @f4 0x14268f7a0
namespace f4m_14268f7a0 {
struct CallbackForRelease {
    void* context;
    void (*release)(void*);
};

// src: REASONED; Releases and clears the callback context.
void FUN_14268f7a0(CallbackForRelease* callback) {
    if (callback->release) {
        callback->release(callback->context);
    }
    callback->context = nullptr;
}
}   // namespace f4m_14268f7a0

// @f4 0x14268f7e0
namespace f4m_14268f7e0 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_14268f7e0(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_14268f7e0

// @f4 0x14268f810
namespace f4m_14268f810 {
extern void (*DAT_1465a34c0)(void*);

struct Elem_14268f810 {
    uint64_t raw[0x4bd8 / 8];
};

struct Vec_14268f810 {
    Elem_14268f810* first;
    Elem_14268f810* last;
    Elem_14268f810* end;

    void FUN_14268f810();
};

void FUN_14268c030(Elem_14268f810* p);

// src: reasoned name (destroy and free element range)
void Vec_14268f810::FUN_14268f810() {
    Elem_14268f810* p = first;
    if (p) {
        for (Elem_14268f810* q = last; p != q; ++p) {
            if (p) {
                FUN_14268c030(p);
            }
        }
        DAT_1465a34c0(first);
        first = 0;
        last = 0;
        end = 0;
    }
}
}   // namespace f4m_14268f810

// @f4 0x14268f880
namespace f4m_14268f880 {
extern void (*DAT_1465a34c0)(void*);

struct Elem_14268f880 {
    uint64_t raw[0x4bd8 / 8];
};

struct Vec_14268f880 {
    Elem_14268f880* first;
    Elem_14268f880* last;
    Elem_14268f880* end;

    void FUN_14268f880();
};

void FUN_14268c030(Elem_14268f880* p);

// src: reasoned name (destroy and free element range)
void Vec_14268f880::FUN_14268f880() {
    Elem_14268f880* p = first;
    if (p) {
        for (Elem_14268f880* q = last; p != q; ++p) {
            if (p) {
                FUN_14268c030(p);
            }
        }
        DAT_1465a34c0(first);
        first = 0;
        last = 0;
        end = 0;
    }
}
}   // namespace f4m_14268f880

// @f4 0x14268f8f0
namespace f4m_14268f8f0 {
extern "C" {
    extern void* DAT_143069d38;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_14268f8f0 {
    ~Member_14268f8f0() {
        FUN_14260c2a0(this);
    }
};

struct Base_14268f8f0 {
    void* vftable;
    ~Base_14268f8f0() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_14268f8f0 : public Base_14268f8f0 {
    char unk08[0x215d0];
    Member_14268f8f0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_14268f8f0();
};

// src: PDB 1.10.155
HttpRequest_14268f8f0::~HttpRequest_14268f8f0() {
    vftable = &DAT_143069d38;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_14268f8f0

// @f4 0x14268f950
namespace f4m_14268f950 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_14268f950(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_14268f950

// @f4 0x14268f990
namespace f4m_14268f990 {
// A text buffer with 16 bytes of inline storage; a heap block replaces it when the text outgrows it.
struct TextBuffer_14268f990
{
	char* m_heapBegin;
	char* m_cursor;
	char* m_heapEnd;
	unsigned long long m_length;
	char m_inline[16];

	unsigned long long HeapCapacity() const { return m_heapEnd - m_heapBegin; }
	const char* Text() const { return HeapCapacity() ? m_heapBegin : m_inline; }
	unsigned long long Length() const { return m_length; }
	void Clear()
	{
		m_length = 0;
		m_inline[0] = 0;
		m_cursor = m_heapBegin;
	}

	void FUN_1426123e0(const char* a_text, unsigned long long a_length);
	TextBuffer_14268f990* FUN_14268f990(const TextBuffer_14268f990& a_other);
};

TextBuffer_14268f990* TextBuffer_14268f990::FUN_14268f990(const TextBuffer_14268f990& a_other)
{
	Clear();
	FUN_1426123e0(a_other.Text(), a_other.Length());
	return this;
}
}   // namespace f4m_14268f990

// @f4 0x14268f9e0
namespace f4m_14268f9e0 {
// A text buffer with 300 bytes of inline storage; a heap block replaces it when the text outgrows it.
struct TextBuffer_14268f9e0
{
	char* m_heapBegin;
	char* m_cursor;
	char* m_heapEnd;
	unsigned long long m_length;
	char m_inline[300];

	unsigned long long HeapCapacity() const { return m_heapEnd - m_heapBegin; }
	const char* Text() const { return HeapCapacity() ? m_heapBegin : m_inline; }
	unsigned long long Length() const { return m_length; }
	void Clear()
	{
		m_length = 0;
		m_inline[0] = 0;
		m_cursor = m_heapBegin;
	}

	void FUN_142690f50(const char* a_text, unsigned long long a_length);
	TextBuffer_14268f9e0* FUN_14268f9e0(const TextBuffer_14268f9e0& a_other);
};

TextBuffer_14268f9e0* TextBuffer_14268f9e0::FUN_14268f9e0(const TextBuffer_14268f9e0& a_other)
{
	Clear();
	FUN_142690f50(a_other.Text(), a_other.Length());
	return this;
}
}   // namespace f4m_14268f9e0

// @f4 0x14268fa30
namespace f4m_14268fa30 {
// A text buffer with 1000 bytes of inline storage; a heap block replaces it when the text outgrows it.
struct TextBuffer_14268fa30
{
	char* m_heapBegin;
	char* m_cursor;
	char* m_heapEnd;
	unsigned long long m_length;
	char m_inline[1000];

	unsigned long long HeapCapacity() const { return m_heapEnd - m_heapBegin; }
	const char* Text() const { return HeapCapacity() ? m_heapBegin : m_inline; }
	unsigned long long Length() const { return m_length; }
	void Clear()
	{
		m_length = 0;
		m_inline[0] = 0;
		m_cursor = m_heapBegin;
	}

	void FUN_142691140(const char* a_text, unsigned long long a_length);
	TextBuffer_14268fa30* FUN_14268fa30(const TextBuffer_14268fa30& a_other);
};

TextBuffer_14268fa30* TextBuffer_14268fa30::FUN_14268fa30(const TextBuffer_14268fa30& a_other)
{
	Clear();
	FUN_142691140(a_other.Text(), a_other.Length());
	return this;
}
}   // namespace f4m_14268fa30

// @f4 0x14268fa80
namespace f4m_14268fa80 {
struct BnetBuffer_14268fa80;
void FUN_1426123e0(BnetBuffer_14268fa80* self, const char* data, size_t size);
struct BnetBuffer_14268fa80 {
    char* begin; char* end; char* heap; size_t size; char inlineBuf[8];
    void Clear() { size = 0; inlineBuf[0] = 0; end = begin; }
    const char* Data() const { return (heap - begin) ? begin : inlineBuf; }
    BnetBuffer_14268fa80& Assign(const BnetBuffer_14268fa80& o);
};
BnetBuffer_14268fa80& BnetBuffer_14268fa80::Assign(const BnetBuffer_14268fa80& o) { Clear(); size_t n = o.size; FUN_1426123e0(this, o.Data(), n); return *this; }
}   // namespace f4m_14268fa80

// @f4 0x14268fad0
namespace f4m_14268fad0 {
struct BnetBuffer_14268fad0;
void FUN_142690f50(BnetBuffer_14268fad0* self, const char* data, size_t size);
struct BnetBuffer_14268fad0 {
    char* begin; char* end; char* heap; size_t size; char inlineBuf[8];
    void Clear() { size = 0; inlineBuf[0] = 0; end = begin; }
    const char* Data() const { return (heap - begin) ? begin : inlineBuf; }
    BnetBuffer_14268fad0& Assign(const BnetBuffer_14268fad0& o);
};
BnetBuffer_14268fad0& BnetBuffer_14268fad0::Assign(const BnetBuffer_14268fad0& o) { Clear(); size_t n = o.size; FUN_142690f50(this, o.Data(), n); return *this; }
}   // namespace f4m_14268fad0

// @f4 0x14268fb20
namespace f4m_14268fb20 {
struct BnetBuffer_14268fb20;
void FUN_142691140(BnetBuffer_14268fb20* self, const char* data, size_t size);
struct BnetBuffer_14268fb20 {
    char* begin; char* end; char* heap; size_t size; char inlineBuf[8];
    void Clear() { size = 0; inlineBuf[0] = 0; end = begin; }
    const char* Data() const { return (heap - begin) ? begin : inlineBuf; }
    BnetBuffer_14268fb20& Assign(const BnetBuffer_14268fb20& o);
};
BnetBuffer_14268fb20& BnetBuffer_14268fb20::Assign(const BnetBuffer_14268fb20& o) { Clear(); size_t n = o.size; FUN_142691140(this, o.Data(), n); return *this; }
}   // namespace f4m_14268fb20

// @f4 0x14268fb70
namespace f4m_14268fb70 {
// FUN_14268fb70: copy-assignment of a vector of 0x4f8-byte records with an inline buffer for the first few;
// the heap part goes through the vector's own assignment, the inline records are copy-constructed in place.
// Name unknown (no symbol or string for it): kept as FUN_14268fb70.

struct InlineRecord;

void FUN_14268ec60(InlineRecord* apThis, const InlineRecord* apOther);

// One record of the container (0x4f8 bytes; only its copy constructor is used here).
struct InlineRecord
{
    InlineRecord(const InlineRecord& arOther) { FUN_14268ec60(this, &arOther); }

    char cData[0x4f8];
};

struct InlineRecordVector;

void FUN_1426234b0(InlineRecordVector* apThis);
void FUN_142623d60(InlineRecordVector* apThis, InlineRecord* apFirst, InlineRecord* apLast);
InlineRecordVector& FUN_142690050(InlineRecordVector* apThis, const InlineRecordVector& arOther);

struct InlineRecordVector
{
    InlineRecord* pFirst;          // 00
    InlineRecord* pLast;           // 08
    InlineRecord* pEnd;            // 10
    size_t uiInlineCount;          // 18
    InlineRecord InlineRecords[4]; // 20 (inline capacity not visible in this function)

    InlineRecordVector& FUN_14268fb70(const InlineRecordVector& arOther);
};

InlineRecordVector& InlineRecordVector::FUN_14268fb70(const InlineRecordVector& arOther)
{
    if (pFirst == pLast) {
        FUN_1426234b0(this);
    } else {
        FUN_142623d60(this, pFirst, pLast);
        pLast = pFirst;
    }
    uiInlineCount = 0;
    FUN_142690050(this, arOther);
    if (arOther.pFirst == arOther.pLast) {
        for (size_t i = 0; i < arOther.uiInlineCount; ++i) {
            InlineRecord* pDest = &InlineRecords[i];
            new (pDest) InlineRecord(arOther.InlineRecords[i]);
        }
    }
    uiInlineCount = arOther.uiInlineCount;
    return *this;
}
}   // namespace f4m_14268fb70

// @f4 0x14268fc30
namespace f4m_14268fc30 {
// bnet::FixedVector<T,N>::operator= (src: RTTI names FixedVector<UgcContent,25> in the same library): clears both the
// inline elements and the overflow vector, copies the overflow vector, then copy-constructs the source's inline
// elements in place when it has no overflow, and takes its inline count.

// The 0x198-byte element (two heap strings among its members).
struct _Elem_14268cd80;

// Destroys [apFirst, apLast) of the overflow vector (the allocator comes first).
void DestroyRange_14268cd80(void* apAllocator, _Elem_14268cd80* apFirst, _Elem_14268cd80* apLast);

// The element's copy constructor.
void FUN_14268ed30(_Elem_14268cd80* apThis, const _Elem_14268cd80* apSource);

struct _Elem_14268cd80
{
    _Elem_14268cd80(const _Elem_14268cd80& akSource) { FUN_14268ed30(this, &akSource); }

    char acData[0x198];
};

namespace bnet
{
    // The overflow storage: a std::vector-shaped heap array.
    template <class T>
    struct OverflowVector
    {
        bool empty() const { return m_pFirst == m_pLast; }
        void clear()
        {
            DestroyRange_14268cd80(this, m_pFirst, m_pLast);
            m_pLast = m_pFirst;
        }

        T* m_pFirst;   // 00
        T* m_pLast;    // 08
        T* m_pEnd;     // 10
    };

    template <class T, unsigned int N>
    class FixedVector;

    // FixedVector::DestroyInline (destroys the inline elements)
    void FUN_14268c8c0(FixedVector<_Elem_14268cd80, 1>* apThis);
    // the overflow vector's copy assignment
    void FUN_142690220(OverflowVector<_Elem_14268cd80>* apThis, const OverflowVector<_Elem_14268cd80>* apSource);

    template <class T, unsigned int N>
    class FixedVector
    {
    public:
        FixedVector& operator=(const FixedVector& akOther);

        OverflowVector<T> m_kOverflow;   // 00
        unsigned __int64  m_uiCount;     // 18
        T*                GetInline() { return (T*)m_acInline; }
        const T*          GetInline() const { return (const T*)m_acInline; }
        char              m_acInline[N * sizeof(T)];   // 20
    };

    template <class T, unsigned int N>
    FixedVector<T, N>& FixedVector<T, N>::operator=(const FixedVector& akOther)
    {
        if (m_kOverflow.empty())
            FUN_14268c8c0(this);
        else
            m_kOverflow.clear();
        m_uiCount = 0;

        FUN_142690220(&m_kOverflow, &akOther.m_kOverflow);
        if (akOther.m_kOverflow.empty())
        {
            for (unsigned __int64 i = 0; i < akOther.m_uiCount; ++i)
                new (&GetInline()[i]) T(akOther.GetInline()[i]);
        }
        m_uiCount = akOther.m_uiCount;
        return *this;
    }

    template class FixedVector<_Elem_14268cd80, 1>;
}
}   // namespace f4m_14268fc30

// @f4 0x14268fcf0
namespace f4m_14268fcf0 {
// element of 0x298 bytes; copy ctor FUN_14268f020
class Element_FUN_14268f020
{
public:
    Element_FUN_14268f020(const Element_FUN_14268f020& other);
    char data[0x298];
};

// std::vector<Element> storage (VS2012 layout); _Destroy and operator= are out of line
struct Vec_14268fcf0
{
    void FUN_14268ce10(Element_FUN_14268f020* first, Element_FUN_14268f020* last);   // _Destroy
    Vec_14268fcf0& FUN_1426903f0(const Vec_14268fcf0& right);                       // operator=

    bool empty() const { return _Myfirst == _Mylast; }
    void clear()
    {
        FUN_14268ce10(_Myfirst, _Mylast);
        _Mylast = _Myfirst;
    }

    Element_FUN_14268f020* _Myfirst;
    Element_FUN_14268f020* _Mylast;
    Element_FUN_14268f020* _Myend;
};

// bnet-style fixed array: vector storage + count + inline buffer
class FixedArray_14268fcf0
{
public:
    FixedArray_14268fcf0& FUN_14268fcf0(const FixedArray_14268fcf0& that);   // operator=

private:
    void FUN_14268c940();   // destroys the inline buffer elements

    static void construct(Element_FUN_14268f020* p, const Element_FUN_14268f020& v)
    {
        ::new ((void*)p) Element_FUN_14268f020(v);
    }

    void clear()
    {
        if (m_data.empty())
            FUN_14268c940();
        else
            m_data.clear();
        m_size = 0;
    }

    Vec_14268fcf0 m_data;               // 0x00
    size_t m_size;                      // 0x18
    Element_FUN_14268f020 m_buffer[1];  // 0x20
};

FixedArray_14268fcf0& FixedArray_14268fcf0::FUN_14268fcf0(const FixedArray_14268fcf0& that)
{
    clear();
    m_data.FUN_1426903f0(that.m_data);
    if (that.m_data.empty())
    {
        for (size_t i = 0; i < that.m_size; ++i)
            construct(&m_buffer[i], that.m_buffer[i]);
    }
    m_size = that.m_size;
    return *this;
}
}   // namespace f4m_14268fcf0

// @f4 0x14268fdb0
namespace f4m_14268fdb0 {
class RequestRecord
{
public:
    RequestRecord(const RequestRecord& akOther);   // src: symbol map 0x14268f600
    unsigned char ucData[0x710];                   // layout unknown; size from the element stride
};

struct Vec_1426905c0
{
    RequestRecord* pBegin;
    RequestRecord* pEnd;
    RequestRecord* pCapacity;
    size_t uiCount;
    RequestRecord kStorage[1];   // inline storage, used while no heap block is held; real count unknown

    Vec_1426905c0& Assign_1426905c0(const Vec_1426905c0& akOther);   // 0x1426905c0
};

struct RecordAllocator {};
struct NonscalarTag {};
void FUN_142621370(RequestRecord* pFirst, RequestRecord* pLast, RecordAllocator* pAlloc, NonscalarTag kTag);
void FUN_142623790(Vec_1426905c0* pThis);

// Placement copy construction, as the standard allocator does it.
static inline void Construct(RequestRecord* pPtr, const RequestRecord& akVal)
{
    ::new ((void*)pPtr) RequestRecord(akVal);
}

// Copy assignment of a vector with inline storage: clear, copy the heap part, then copy the inline items.
Vec_1426905c0* FUN_14268fdb0(Vec_1426905c0* pThis, const Vec_1426905c0* pOther)
{
    if (pThis->pBegin == pThis->pEnd)
    {
        FUN_142623790(pThis);
    }
    else
    {
        RecordAllocator kAlloc;
        NonscalarTag kTag;
        FUN_142621370(pThis->pBegin, pThis->pEnd, &kAlloc, kTag);
        pThis->pEnd = pThis->pBegin;
    }
    pThis->uiCount = 0;
    pThis->Assign_1426905c0(*pOther);
    if (pOther->pBegin == pOther->pEnd)
    {
        for (size_t i = 0; i < pOther->uiCount; ++i)
            Construct(&pThis->kStorage[i], pOther->kStorage[i]);
    }
    pThis->uiCount = pOther->uiCount;
    return pThis;
}
}   // namespace f4m_14268fdb0

// @f4 0x14268fe80
namespace f4m_14268fe80 {
struct StringRecord_142611f30 {
    StringRecord_142611f30(const StringRecord_142611f30& other);
    uint64_t data[27];
};

extern void FUN_1426908b0(void* dst, const void* src);
extern void FUN_1426121d0(void* obj);

struct AlignedStorage {
    char data[0xd8];
    void* address() { return data; }
    const void* address() const { return data; }
};

struct OptionalBase {
    AlignedStorage m_storage;
    bool m_initialized;

    void assign_value(const StringRecord_142611f30& val) {
        FUN_1426908b0(m_storage.address(), &val);
    }
    void destroy_impl() {
        FUN_1426121d0(m_storage.address());
        m_initialized = false;
    }
    void construct(const StringRecord_142611f30& val) {
        ::new (m_storage.address()) StringRecord_142611f30(val);
        m_initialized = true;
    }
    void assign(const OptionalBase& rhs) {
        if (m_initialized) {
            if (rhs.m_initialized)
                assign_value(*static_cast<const StringRecord_142611f30*>(rhs.m_storage.address()));
            else
                destroy_impl();
        } else {
            if (rhs.m_initialized)
                construct(*static_cast<const StringRecord_142611f30*>(rhs.m_storage.address()));
        }
    }
};

struct OptionalRecord : OptionalBase {
    OptionalRecord& FUN_14268fe80(const OptionalRecord& rhs);
};

OptionalRecord& OptionalRecord::FUN_14268fe80(const OptionalRecord& rhs) {
    this->assign(rhs);
    return *this;
}
}   // namespace f4m_14268fe80

// @f4 0x14268fef0
namespace f4m_14268fef0 {
struct StringRecord_142611f30 {
    StringRecord_142611f30(const StringRecord_142611f30& other);
    uint64_t data[27];
};

extern void FUN_1426908b0(void* dst, const void* src);
extern void FUN_1426121d0(void* obj);

struct AlignedStorage {
    char data[0xd8];
    void* address() { return data; }
    const void* address() const { return data; }
};

struct OptionalBase {
    AlignedStorage m_storage;
    bool m_initialized;

    void assign_value(const StringRecord_142611f30& val) {
        FUN_1426908b0(m_storage.address(), &val);
    }
    void destroy_impl() {
        FUN_1426121d0(m_storage.address());
        m_initialized = false;
    }
    void construct(const StringRecord_142611f30& val) {
        ::new (m_storage.address()) StringRecord_142611f30(val);
        m_initialized = true;
    }
    void assign(const OptionalBase& rhs) {
        if (m_initialized) {
            if (rhs.m_initialized)
                assign_value(*static_cast<const StringRecord_142611f30*>(rhs.m_storage.address()));
            else
                destroy_impl();
        } else {
            if (rhs.m_initialized)
                construct(*static_cast<const StringRecord_142611f30*>(rhs.m_storage.address()));
        }
    }
};

struct OptionalRecord : OptionalBase {
    OptionalRecord& FUN_14268fef0(const OptionalRecord& rhs);
};

OptionalRecord& OptionalRecord::FUN_14268fef0(const OptionalRecord& rhs) {
    this->assign(rhs);
    return *this;
}
}   // namespace f4m_14268fef0

// @f4 0x14268ffe0
namespace f4m_14268ffe0 {
struct CallbackOwnedPointer14268ffe0 {
    typedef void (*Release)(void*);

    void* object;
    Release release;
};

// src: reasoned name from moving both ownership fields and releasing the old object.
CallbackOwnedPointer14268ffe0* MoveCallbackOwnedPointer_14268ffe0(CallbackOwnedPointer14268ffe0* destination, CallbackOwnedPointer14268ffe0* source)
{
    const CallbackOwnedPointer14268ffe0::Release sourceRelease = source->release;
    const CallbackOwnedPointer14268ffe0::Release previousRelease = destination->release;
    destination->release = sourceRelease;

    void* incoming = source->object;
    source->release = previousRelease;
    void* previous = destination->object;
    destination->object = incoming;

    const CallbackOwnedPointer14268ffe0::Release release = source->release;
    source->object = previous;
    if (release) {
        release(previous);
    }
    source->object = nullptr;
    return destination;
}
}   // namespace f4m_14268ffe0
