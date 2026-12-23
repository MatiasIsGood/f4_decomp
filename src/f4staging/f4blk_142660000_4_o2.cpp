// src/f4staging/f4blk_142660000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <vector>
#include <new>
#include <memory>
#include <string.h>

// @f4 0x142664080
namespace f4m_142664080 {
// bnet heap free hook (StdAllocator::deallocate)
extern void (*DAT_1465a34c0)(void* ptr);

namespace bnet
{
	template <class T>
	class StdAllocator : public std::allocator<T>
	{
	public:
		template <class U> struct rebind { typedef StdAllocator<U> other; };
		StdAllocator() {}
		template <class U> StdAllocator(const StdAllocator<U>&) {}
		void deallocate(T* ptr, size_t) { DAT_1465a34c0(ptr); }
	};
}

// bnet::DynFixedString<40>: heap vector, length, inline buffer (0x48 bytes); Append is FUN_1425ab850.
class DynFixedString_1425ab850
{
public:
	DynFixedString_1425ab850(const DynFixedString_1425ab850& rhs) : m_length(0)
	{
		m_buffer[0] = 0;
		m_heap.clear();
		FUN_1425ab850(rhs.c_str(), rhs.size());
	}

	DynFixedString_1425ab850& operator=(const DynFixedString_1425ab850& rhs)
	{
		m_length = 0;
		m_buffer[0] = 0;
		m_heap.clear();
		FUN_1425ab850(rhs.c_str(), rhs.size());
		return *this;
	}

	void FUN_1425ab850(const char* text, size_t length);   // Append

	const char* c_str() const { return m_heap.capacity() ? m_heap.data() : m_buffer; }
	size_t size() const { return m_length; }

private:
	std::vector<char, bnet::StdAllocator<char> > m_heap;   // 00
	size_t m_length;                                        // 18
	char m_buffer[40];                                      // 20
};

// bnet::DynFixedString<64> (0x60 bytes).
class DynFixedString_142665bb0
{
public:
	DynFixedString_142665bb0(const DynFixedString_142665bb0& rhs) : m_length(0)
	{
		m_buffer[0] = 0;
		m_heap.clear();
		Append(rhs.c_str(), rhs.size());
	}

	DynFixedString_142665bb0& operator=(const DynFixedString_142665bb0& rhs)
	{
		m_length = 0;
		m_buffer[0] = 0;
		m_heap.clear();
		Append(rhs.c_str(), rhs.size());
		return *this;
	}

	void Append(const char* text, size_t length);

	const char* c_str() const { return m_heap.capacity() ? m_heap.data() : m_buffer; }
	size_t size() const { return m_length; }

private:
	std::vector<char, bnet::StdAllocator<char> > m_heap;   // 00
	size_t m_length;                                        // 18
	char m_buffer[64];                                      // 20
};

int FUN_14259b780(const char* lhs, const char* rhs);   // string compare

// Element of the heap (0xa8 bytes): two strings, ordered by the second.
struct StringPair_142663960
{
	bool operator<(const StringPair_142663960& rhs) const
	{
		return FUN_14259b780(second.c_str(), rhs.second.c_str()) < 0;
	}

	DynFixedString_1425ab850 first;     // 00
	DynFixedString_142665bb0 second;    // 48
};

// std::_Push_heap<StringPair*, ptrdiff_t, StringPair>: percolate _Hole to _Top or where _Val belongs, using operator<
void FUN_142664080(StringPair_142663960* _First, ptrdiff_t _Hole, ptrdiff_t _Top, StringPair_142663960&& _Val)
{
	for (ptrdiff_t _Idx = (_Hole - 1) / 2;
		_Top < _Hole && *(_First + _Idx) < _Val;
		_Idx = (_Hole - 1) / 2)
	{	// move _Hole up to parent
		*(_First + _Hole) = std::move(*(_First + _Idx));
		_Hole = _Idx;
	}

	*(_First + _Hole) = std::move(_Val);
}
}   // namespace f4m_142664080

// @f4 0x142664200
namespace f4m_142664200 {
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

struct FixedString40
{
    std::vector<char, _impl::StdAllocator<char> > m_dynamicBuffer;
    unsigned __int64 m_length;
    char m_buffer[40];
};

struct FixedString64
{
    std::vector<char, _impl::StdAllocator<char> > m_dynamicBuffer;
    unsigned __int64 m_length;
    char m_buffer[64];
};

struct ExternalIdAccountInfo
{
    FixedString40 m_accountId;
    FixedString64 m_externalId;
};
}

typedef bnet::ExternalIdAccountInfo AccountInfoT;

std::pair<AccountInfoT*, AccountInfoT*> FUN_142664490(AccountInfoT* apFirst, AccountInfoT* apLast);
void FUN_142663960(AccountInfoT* apFirst, AccountInfoT* apLast, __int64* apDiff, AccountInfoT* apValue);
void FUN_1426643a0(AccountInfoT* apFirst, AccountInfoT* apLast);
void FUN_142663640(AccountInfoT* apFirst, AccountInfoT* apLast, AccountInfoT* apValue);

void FUN_142664200(AccountInfoT* apFirst, AccountInfoT* apLast, __int64 aiIdeal)
{
    __int64 iCount;
    for (; 32 < (iCount = apLast - apFirst) && 0 < aiIdeal;) {
        std::pair<AccountInfoT*, AccountInfoT*> kMid = FUN_142664490(apFirst, apLast);
        aiIdeal /= 2;
        aiIdeal += aiIdeal / 2;
        if (kMid.first - apFirst < apLast - kMid.second) {
            FUN_142664200(apFirst, kMid.first, aiIdeal);
            apFirst = kMid.second;
        } else {
            FUN_142664200(kMid.second, apLast, aiIdeal);
            apLast = kMid.first;
        }
    }
    if (32 < iCount) {
        if (1 < apLast - apFirst)
            FUN_142663960(apFirst, apLast, 0, 0);
        FUN_1426643a0(apFirst, apLast);
    } else if (1 < iCount) {
        FUN_142663640(apFirst, apLast, 0);
    }
}
}   // namespace f4m_142664200

// @f4 0x1426643a0
namespace f4m_1426643a0 {
extern "C" void FUN_142663f10(void* a, void* b, uint32_t c);

extern "C" void FUN_1426643a0(uint8_t* self, uint8_t* end)
{
    uint8_t* rbx = end;
    uint8_t* rsi = self;
    int64_t count = (int64_t)((end - self) / 0xa8);
    if (count > 1) {
        int64_t rdi = -static_cast<int64_t>(reinterpret_cast<uintptr_t>(self));
        do {
            FUN_142663f10(rsi, rbx, 0);
            rbx -= 0xa8;
            int64_t c2 = (static_cast<int64_t>(reinterpret_cast<uintptr_t>(rbx)) + rdi) / 0xa8;
            if (c2 <= 1) {
                break;
            }
        } while (true);
    }
}
}   // namespace f4m_1426643a0

// @f4 0x142664440
namespace f4m_142664440 {
struct Tag
{
};
void FUN_142664860(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void FUN_142664440(void* apThis, void* apA, void* apB, void* apC)
{
	Tag kTag;
	FUN_142664860(apA, apB, apC, &kTag, 0, kTag);
}
}   // namespace f4m_142664440

// @f4 0x1426647d0
namespace f4m_1426647d0 {
extern void (*DAT_1465a34c0)(char*);

namespace bnet
{
    // Local names for the string storage and its fields are inferred.
    struct CharVector
    {
        char* pBegin;
        char* pEnd;
        char* pCapacityEnd;

        CharVector() : pBegin(0), pEnd(0), pCapacityEnd(0) {}
        ~CharVector()
        {
            if (pBegin)
            {
                DAT_1465a34c0(pBegin);
                pBegin = 0;
                pEnd = 0;
                pCapacityEnd = 0;
            }
        }
    };

    template <size_t Capacity>
    struct DynFixedString
    {
        CharVector storage;
        size_t uiLength;
        char acInline[Capacity];  // Inline string storage including the terminator.

        DynFixedString() : uiLength(0)
        {
            acInline[0] = '\0';
            storage.pEnd = storage.pBegin;
        }
    };

    // Name from RTTI (FixedVector<bnet::ExternalIdAccountInfo>); its vector code steps 0xa8 bytes per element.
    struct ExternalIdAccountInfo
    {
        DynFixedString<40> first;
        DynFixedString<64> second;
    };
}

void FUN_1426649e0(void* pAllocator, bnet::ExternalIdAccountInfo* pElement);

// src: reasoned name 0x1426647d0
void ConstructExternalIdAccountInfos(bnet::ExternalIdAccountInfo* pElement, size_t count,
                                     void* pAllocator)
{
    bnet::ExternalIdAccountInfo* pFirst = pElement;
    try
    {
        for (; count; --count, ++pElement)
            new (pElement) bnet::ExternalIdAccountInfo;
    }
    catch (...)
    {
        for (; pFirst != pElement; ++pFirst)
            FUN_1426649e0(pAllocator, pFirst);
        throw;
    }
}
}   // namespace f4m_1426647d0

// @f4 0x142664860
namespace f4m_142664860 {
// src: PDB 1.10.155
namespace bnet {
    class ExternalIdAccountInfo {
        // src: reasoned from the account record stride and pointer alignment
        std::aligned_storage<0xa8, 8>::type storage;

    public:
        ExternalIdAccountInfo(const ExternalIdAccountInfo& other);
        ~ExternalIdAccountInfo();
    };

    namespace _impl {
        template <class T>
        class StdAllocator : public std::allocator<T> {
        public:
            template <class U>
            struct rebind {
                typedef StdAllocator<U> other;
            };

            void destroy(T* element) { FUN_1426649e0(this, element); }
        };
    }
}

using bnet::ExternalIdAccountInfo;
typedef bnet::_impl::StdAllocator<ExternalIdAccountInfo> AccountAllocator;

void FUN_142665030(ExternalIdAccountInfo* dst, const ExternalIdAccountInfo* src);
void FUN_1426649e0(AccountAllocator* allocator, ExternalIdAccountInfo* element);

inline bnet::ExternalIdAccountInfo::ExternalIdAccountInfo(const ExternalIdAccountInfo& other)
{
    FUN_142665030(this, &other);
}

// src: PDB 1.10.155
template ExternalIdAccountInfo* std::_Uninit_move<ExternalIdAccountInfo*, ExternalIdAccountInfo*,
    AccountAllocator, ExternalIdAccountInfo>(ExternalIdAccountInfo*, ExternalIdAccountInfo*,
    ExternalIdAccountInfo*, std::_Wrap_alloc<AccountAllocator>&, ExternalIdAccountInfo*,
    std::_Nonscalar_ptr_iterator_tag);
}   // namespace f4m_142664860

// @f4 0x1426648d0
namespace f4m_1426648d0 {
struct Tag
{
};
void FUN_1426647d0(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void FUN_1426648d0(void* apA, void* apB, void* apC)
{
	Tag kTag;
	FUN_1426647d0(apA, apB, apC, 0, kTag);
}
}   // namespace f4m_1426648d0

// @f4 0x1426648f0
namespace f4m_1426648f0 {
// FUN_1426648f0: passes its four arguments on to FUN_142664860 with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag_1426648f0 {
};

void FUN_142664860(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag_1426648f0 a_tag);

void FUN_1426648f0(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag_1426648f0 tag;
    FUN_142664860(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace f4m_1426648f0

// @f4 0x142664980
namespace f4m_142664980 {
// src: PC_PDB_2019 0x142664980 (a std allocator construct<T> instantiation that copy-constructs in place; the PDB gives each one's exact name)
void FUN_142665030(void *destination, const void *source);

struct Element {
    char storage[1];
    Element(const Element &other) { FUN_142665030(this, &other); }
};

void FUN_142664980(void *allocator, Element *where, const Element &value)
{
    (void)allocator;
    ::new (static_cast<void *>(where)) Element(value);
}
}   // namespace f4m_142664980

// @f4 0x1426649b0
namespace f4m_1426649b0 {
// FUN_1426649b0: constructs one value in storage the caller provides, the way
// an allocator's construct does: if the destination is non-null, placement-new
// a copy of the value there. The copy constructor is out of line at
// 0x142665030.
struct _FUN_142665030
{
    unsigned char mBytes[0x90];

    _FUN_142665030(const _FUN_142665030 &arOther);
};

void FUN_1426649b0(void *apAlloc, _FUN_142665030 *apPtr, const _FUN_142665030 &arValue)
{
    new (apPtr) _FUN_142665030(arValue);
}
}   // namespace f4m_1426649b0

// @f4 0x1426649e0
namespace f4m_1426649e0 {
typedef void (*DataReleaser)(void* data);

extern DataReleaser DAT_1465a34c0;

struct ArrayBuffer
{
    void* data;
    uint64_t size;
    uint64_t capacity;
};

static inline void ReleaseBuffer(ArrayBuffer* buffer)
{
    if (buffer->data != NULL)
    {
        DAT_1465a34c0(buffer->data);
        buffer->data = NULL;
        buffer->size = 0;
        buffer->capacity = 0;
    }
}

struct Object
{
    ArrayBuffer firstBuffer;
    uint8_t unknown018[0x30];
    ArrayBuffer secondBuffer;
};

void FUN_1426649e0(void* context, Object* object)
{
    if (object != NULL)
    {
        ReleaseBuffer(&object->secondBuffer);
        ReleaseBuffer(&object->firstBuffer);
    }
}
}   // namespace f4m_1426649e0

// @f4 0x142664a40
namespace f4m_142664a40 {
extern "C" void (*DAT_1465a34c0)(void*);

struct FUN_1426649e0_Struct
{
    void* unk00;
    void* unk08;
    void* unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    void* unk48;
    void* unk50;
    void* unk58;
};

extern "C" void FUN_142664a40(FUN_1426649e0_Struct* self, FUN_1426649e0_Struct* obj)
{
    if (obj == nullptr)
        return;

    void* p48 = obj->unk48;
    if (p48 != nullptr)
    {
        DAT_1465a34c0(p48);
        obj->unk48 = nullptr;
        obj->unk50 = nullptr;
        obj->unk58 = nullptr;
    }

    void* p00 = obj->unk00;
    if (p00 != nullptr)
    {
        DAT_1465a34c0(p00);
        obj->unk00 = nullptr;
        obj->unk08 = nullptr;
        obj->unk10 = nullptr;
    }
}
}   // namespace f4m_142664a40

// @f4 0x142664d20
namespace f4m_142664d20 {
// Copy constructor of a bnet dynamic string (unnamed in the symbol map): clears, then appends the source text.
class DynFixedString_142665bb0
{
public:
    DynFixedString_142665bb0(const DynFixedString_142665bb0& other);
    const char* c_str() const { return m_heap.capacity() == 0 ? m_inline : &m_heap[0]; }
    void Append(const char* text, unsigned __int64 length);
    std::vector<char> m_heap;
    volatile unsigned __int64 m_length;
    char m_inline[16];
};

DynFixedString_142665bb0::DynFixedString_142665bb0(const DynFixedString_142665bb0& other) : m_length(0)
{
    m_inline[0] = 0;
    m_heap.clear();
    unsigned __int64 length = other.m_length;
    Append(other.c_str(), length);
}
}   // namespace f4m_142664d20

// @f4 0x142664da0
namespace f4m_142664da0 {
extern void (*DAT_1465a34c0)(void*);

struct Storage_142664da0
{
    Storage_142664da0() { memset(this, 0, offsetof(Storage_142664da0, local) + sizeof(local)); current = begin; }
    ~Storage_142664da0()
    {
        if (begin)
            DAT_1465a34c0(begin);
    }

    char* begin;        // 0x00
    char* current;      // 0x08
    char* limit;        // 0x10
    size_t length;      // 0x18
    char local[1];      // 0x20
};

struct DynFixedString_142665bb0 : Storage_142664da0
{
    DynFixedString_142665bb0(const DynFixedString_142665bb0& other);
    void Append(const char* text, size_t length);

    size_t size() const { return length; }
    size_t capacity() const { return limit - begin; }
    const char& operator[](size_t pos) const { return begin[pos]; }
    const char* c_str() const { return capacity() ? &(*this)[0] : local; }
};

DynFixedString_142665bb0::DynFixedString_142665bb0(const DynFixedString_142665bb0& other)
{
    length = 0;
    local[0] = 0;
    current = begin;
    Append(other.c_str(), other.size());
}
}   // namespace f4m_142664da0

// @f4 0x142664e20
namespace f4m_142664e20 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" TargetStruct* FUN_142664e20(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;
    self->unk18 = 0;

    return self;
}
}   // namespace f4m_142664e20

// @f4 0x142664e40
namespace f4m_142664e40 {
// src: PC_PDB_2019 0x142664e40
struct FixedVectorBase
{
	void* m_p0;
	void* m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl_142664e40 : FixedVectorBase
{
	void* m_p3;

	FixedVectorImpl_142664e40(void* apFirst, void* apLast);
};

void FUN_142667220(void* apThis, void* apFirst, void* apLast);

FixedVectorImpl_142664e40::FixedVectorImpl_142664e40(void* apFirst, void* apLast)
{
	m_p3 = 0;
	FUN_142667220(this, apFirst, apLast);
}
}   // namespace f4m_142664e40

// @f4 0x142664e80
namespace f4m_142664e80 {
// src: PDB 1.10.155

extern "C" const char DAT_143067ba0[];

struct SmallVec_142664e80;
void FUN_14260e0f0(SmallVec_142664e80* self, size_t cap);
void FUN_142610640(SmallVec_142664e80* self, const char* const* val);

struct SmallVec_142664e80 {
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

struct CbSlot_142664e80 {
    uint8_t unk00[0x18];
    ~CbSlot_142664e80();
};

struct CbBase_142664e80 {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot_142664e80 Clone() const;
};

struct Member215d8_142664e80;
void FUN_142674c80(Member215d8_142664e80* self);
struct Member215d8_142664e80 {
    uint8_t unk00[0x1070];
    Member215d8_142664e80() { FUN_142674c80(this); }
    ~Member215d8_142664e80();
};

struct HttpRequestBase_142664e80;
void FUN_14267e320(HttpRequestBase_142664e80* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase_142664e80 {
    virtual ~HttpRequestBase_142664e80();
    uint8_t unk08[0x1158];
    SmallVec_142664e80 headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase_142664e80(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        FUN_14267e320(this, globalInfo, method, a4, a5, a7);
    }
};

struct HttpRequest_142665ad0 { void AddUserAgentHeader(const void* globalInfo); };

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
class ExternalIdAccountInfo;
template <class Cb>
class HttpRequest : public HttpRequestBase_142664e80 {
public:
    Member215d8_142664e80 m_215d8;
    CbSlot_142664e80 m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_142664e80& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::ExternalIdAccountInfo, 4, 1, bnet::_impl::StdAllocator<bnet::ExternalIdAccountInfo> > >, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_142664e80& cb, bool a7)
    : HttpRequestBase_142664e80(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_142665ad0*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(DAT_143067ba0);
}
}   // namespace f4m_142664e80
