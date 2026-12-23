// src/f4staging/f4blk_142660000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <vector>
#include <stdexcept>

// @f4 0x142667000
namespace f4m_142667000 {
// src: PDB 1.10.155

struct Item_142667000;
void FUN_142665030(Item_142667000* dst, const Item_142667000* src);

struct Item_142667000 {
    uint8_t unk00[0xa8];
    Item_142667000(const Item_142667000& o) { FUN_142665030(this, &o); }
};

struct bnet_ExternalIdAccountInfo_bnet_impl_StdAllocator_bnet_ExternalIdAccountInfo_Vector {
    Item_142667000* _Myfirst;
    Item_142667000* _Mylast;
    Item_142667000* _Myend;
    void _Reserve(size_t _Count);
    void construct(Item_142667000* _Ptr, const Item_142667000& _Val) {
        void* _Vptr = _Ptr;
        ::new (_Vptr) Item_142667000(_Val);
    }
    void push_back(const Item_142667000& _Val);
};

void bnet_ExternalIdAccountInfo_bnet_impl_StdAllocator_bnet_ExternalIdAccountInfo_Vector::push_back(const Item_142667000& _Val)
{
    if (&_Val < _Mylast && _Myfirst <= &_Val) {
        size_t _Idx = &_Val - _Myfirst;
        if (_Mylast == _Myend) {
            _Reserve(1);
        }
        const Item_142667000& _Ref = _Myfirst[_Idx];
        construct(_Mylast, _Ref);
    } else {
        if (_Mylast == _Myend) {
            _Reserve(1);
        }
        construct(_Mylast, _Val);
    }
    ++_Mylast;
}
}   // namespace f4m_142667000

// @f4 0x1426670e0
namespace f4m_1426670e0 {
struct _1426670e0_Item {
    uint8_t data[0x8];
};

extern "C" void __fastcall FUN_142626b60(void* v, size_t n);

struct _1426670e0_Vec {
    _1426670e0_Item* first;
    _1426670e0_Item* last;
    _1426670e0_Item* end;

    size_t Cap() const { return static_cast<size_t>(end - first); }
    void Reserve(size_t n) {
        if (Cap() < n) {
            if (n > 0x1fffffffffffffffull) {
                std::_Xlength_error("vector<T> too long");
            }
            FUN_142626b60(this, n);
        }
    }
    void EnsureCap(size_t n) {
        size_t minCap = (first != last) ? Cap() : 32;
        if (n > minCap) {
            Reserve(n);
        }
    }
};


struct _1426670e0_Helper {
    // src: reasoned name
    static void EnsureVecCap_1426670e0(_1426670e0_Vec* v, size_t n);
};


// Ensures vector capacity exceeds minimum threshold before reserving n elements.
void _1426670e0_Helper::EnsureVecCap_1426670e0(_1426670e0_Vec* v, size_t n) {
    v->EnsureCap(n);
}
}   // namespace f4m_1426670e0

// @f4 0x142667140
namespace f4m_142667140 {
extern "C" void FUN_142666930(void* a_array, unsigned long long a_capacity);

// A reserve helper for an array of 168-byte records kept in three pointers: the
// first record, the end of the used range, and the end of the allocation.
struct RecordArray_142667140
{
	unsigned char* m_first;
	unsigned char* m_last;
	unsigned char* m_end;

	void FUN_142667140(unsigned long long a_capacity);
};

// Ensure room for a_capacity records; the caller builds the new storage.
void RecordArray_142667140::FUN_142667140(unsigned long long a_capacity)
{
	unsigned long long used = (m_end - m_first) / 168;
	if (used >= a_capacity)
		return;
	if (a_capacity > 0x186186186186186ULL)
		std::_Xlength_error("vector<T> too long");
	FUN_142666930(this, a_capacity);
}
}   // namespace f4m_142667140

// @f4 0x1426671a0
namespace f4m_1426671a0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_1426671a0(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1426671a0

// @f4 0x1426671e0
namespace f4m_1426671e0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_1426671e0(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1426671e0

// @f4 0x142667220
namespace f4m_142667220 {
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

typedef std::vector<bnet::ExternalIdAccountInfo, bnet::_impl::StdAllocator<bnet::ExternalIdAccountInfo> > AccountVec;

struct AccountVectorBase : AccountVec
{
    void FUN_142666310(size_t count);
    void FUN_1426673e0(size_t _Newsize);
};

extern void (*DAT_1465a34c0)(void*);

template <class T>
void bnet::_impl::StdAllocator<T>::deallocate(T* ptr, size_t count)
{
    DAT_1465a34c0(ptr);
}

struct FixedString40Slot
{
    std::vector<char, bnet::_impl::StdAllocator<char> > m_dynamicBuffer;
    unsigned __int64 m_length;
    char m_buffer[40];

    FixedString40Slot() : m_length(0) { m_buffer[0] = 0; m_dynamicBuffer.clear(); }
};

struct FixedString64Slot
{
    std::vector<char, bnet::_impl::StdAllocator<char> > m_dynamicBuffer;
    unsigned __int64 m_length;
    char m_buffer[64];

    FixedString64Slot() : m_length(0) { m_buffer[0] = 0; m_dynamicBuffer.clear(); }
};

struct AccountInfoSlot
{
    FixedString40Slot m_accountId;
    FixedString64Slot m_externalId;
};

struct AccountFixedVector4 : AccountVectorBase
{
    unsigned __int64 m_size;
    unsigned char m_buffer[672];

    void FUN_142667220(size_t _Newsize);
};

void AccountFixedVector4::FUN_142667220(size_t _Newsize)
{
    if (this->_Myfirst != this->_Mylast)
    {
        FUN_1426673e0(_Newsize);
        m_size = size();
        return;
    }
    if (_Newsize > m_size)
    {
        if (_Newsize > 4)
        {
            FUN_142666310(_Newsize);
            FUN_1426673e0(_Newsize);
            m_size = size();
            return;
        }
        for (size_t i = m_size; i < _Newsize; ++i)
            ::new ((void*)&((AccountInfoSlot*)m_buffer)[i]) AccountInfoSlot();
        m_size = _Newsize;
    }
    else
    {
        for (size_t i = _Newsize; i < m_size; ++i)
            ((AccountInfoSlot*)m_buffer)[i].~AccountInfoSlot();
        m_size = _Newsize;
    }
}
}   // namespace f4m_142667220

// @f4 0x1426673e0
namespace f4m_1426673e0 {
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

    void construct(T* ptr, const T& value) { new ((void*)ptr) T(value); }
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

typedef std::vector<bnet::ExternalIdAccountInfo, bnet::_impl::StdAllocator<bnet::ExternalIdAccountInfo> > AccountVec;
typedef std::_Wrap_alloc<bnet::_impl::StdAllocator<bnet::ExternalIdAccountInfo> > AccountAlloc;

void FUN_1426647d0(bnet::ExternalIdAccountInfo* first, size_t count, AccountAlloc& al, bnet::ExternalIdAccountInfo* val,
                   std::_Nonscalar_ptr_iterator_tag tag);

inline void UninitializedDefaultFillN(bnet::ExternalIdAccountInfo* first, size_t count, AccountAlloc& al)
{
    FUN_1426647d0(first, count, al, std::_Val_type(first), std::_Ptr_cat(first, first));
}

struct AccountVector : AccountVec
{
    iterator FUN_142666e70(const_iterator first, const_iterator last);
    void FUN_142666a00(size_t count);
    void FUN_142666aa0();
    void FUN_1426673e0(size_t _Newsize);
};

void AccountVector::FUN_1426673e0(size_t _Newsize)
{
    if (_Newsize < size())
        FUN_142666e70(begin() + _Newsize, end());
    else if (size() < _Newsize)
    {
        _Alty _Alval(this->_Getal());
        FUN_142666a00(_Newsize - size());
        try
        {
            UninitializedDefaultFillN(this->_Mylast, _Newsize - size(), _Alval);
        }
        catch (...)
        {
            FUN_142666aa0();
            throw;
        }
        this->_Mylast += _Newsize - size();
    }
}
}   // namespace f4m_1426673e0

// @f4 0x1426674f0
namespace f4m_1426674f0 {
// Owner of an 8-byte pointer at 0x18; the class is not identified yet.
class Unknown1426674f0 {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;

    void* FUN_1426674f0();
};

// Returns the pointer stored at 0x18.
void* Unknown1426674f0::FUN_1426674f0()
{
    return unk18;
}
}   // namespace f4m_1426674f0

// @f4 0x142667500
namespace f4m_142667500 {
// A 168-byte element.
struct Element168 {
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
};

// FUN_142667500: std::vector::size for 168-byte elements.  src: reasoned name (placeholder kept)
size_t FUN_142667500(const std::vector<Element168>* items)
{
    return items->size();
}
}   // namespace f4m_142667500

// @f4 0x142667530
namespace f4m_142667530 {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};



void FUN_142667530(Object* apThis, Arg1* apArg1)
{
	unsigned __int64 v0 = apThis->u8;
	apThis->u8 = apArg1->u8;
	unsigned __int64 v1 = apArg1->u0;
	apArg1->u8 = v0;
	unsigned __int64 v2 = apThis->u0;
	apThis->u0 = v1;
	apArg1->u0 = v2;
}
}   // namespace f4m_142667530

// @f4 0x142667550
namespace f4m_142667550 {
struct TextSpan {
    char* data;
    size_t size;
};

char FUN_14260e980(char value);
void FUN_1425ffab0(void* output, const char* bytes, unsigned int count);
size_t FUN_142667760(char* position, unsigned int length, void* output);

// Walks a character span, handling backslash escape sequences into an output buffer.
void FUN_142667550(TextSpan* text, void* output)
{
    bool escaped = false;
    char* current = text->data;
    char* end = current + text->size;
    for (; current != end; ++current) {
        char value;
        if (escaped) {
            if (*current == 'u') {
                current = current - 2 + FUN_142667760(current - 1, 6, output);
                escaped = false;
                continue;
            }
            escaped = false;
            value = FUN_14260e980(*current);
        } else {
            if (*current == '\\') {
                escaped = true;
                continue;
            }
            value = *current;
        }
        FUN_1425ffab0(output, &value, 1);
    }
}
}   // namespace f4m_142667550

// @f4 0x142667690
namespace f4m_142667690 {
// A text buffer with 2000 bytes of inline storage; a heap block replaces it when the text outgrows it.
struct TextBuffer667690
{
	char* m_heapBegin;
	char* m_cursor;
	char* m_heapEnd;
	unsigned long long m_length;
	char m_inline[2000];

	unsigned long long HeapCapacity() const { return m_heapEnd - m_heapBegin; }
	void Clear()
	{
		m_length = 0;
		m_inline[0] = 0;
		m_cursor = m_heapBegin;
	}
};

// Takes over the other buffer's heap block.
void FUN_1425926e0(TextBuffer667690* a_buffer, TextBuffer667690* a_other);
// Appends a_length bytes of text.
void FUN_1425ffab0(TextBuffer667690* a_buffer, const char* a_text, unsigned long long a_length);

// An object with a flag at +0x10 and a text buffer at +0x18.
struct TextHolder667690
{
	void*             unk00;   // 00
	void*             unk08;   // 08
	bool              m_set;   // 10
	TextBuffer667690  m_text;  // 18

	void FUN_142667690(TextBuffer667690* a_other);
};

// Marks the holder set and moves the other buffer's text into its own: a heap block is taken over (with the length),
// inline text is copied; the other buffer is left empty.
void TextHolder667690::FUN_142667690(TextBuffer667690* a_other)
{
	m_set = true;
	TextBuffer667690& text = m_text;
	text.Clear();
	if (a_other->HeapCapacity()) {
		FUN_1425926e0(&text, a_other);
		text.m_length = a_other->m_length;
	} else {
		FUN_1425ffab0(&text, a_other->m_inline, a_other->m_length);
	}
	a_other->Clear();
}
}   // namespace f4m_142667690

// @f4 0x142667700
namespace f4m_142667700 {
namespace bnet {

class BaseTarget_142667700 {};
class DerivedSource_142667700 : public BaseTarget_142667700 {};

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
bnet::UniquePtr<bnet::BaseTarget_142667700> FUN_142667700(
    bnet::UniquePtr<bnet::DerivedSource_142667700>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_142667700*))
{
    bnet::UniquePtr<bnet::DerivedSource_142667700> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_142667700>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_142667700>(static_cast<bnet::BaseTarget_142667700*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_142667700

// @f4 0x142667730
namespace f4m_142667730 {
extern const char DAT_1425fbb30[];
void FUN_142667700(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* FUN_142667730(void* self, void* input, const void*, uintptr_t key)
{
    FUN_142667700(self, input, DAT_1425fbb30, key, 0);
    return self;
}
}   // namespace f4m_142667730

// @f4 0x142667760
namespace f4m_142667760 {
// bnet::_impl::StringUtil::UTF16toUTF8<bnet::_impl::FixedString<128,1,1,StdAllocator<char> > >
// src: PDB 1.10.155 0x142667760

struct FixedString128;

// bnet::_impl::StringUtil::ConvertUTF16toUTF8Code  // src: PDB 1.10.155 0x14259b7f0
extern "C" unsigned short FUN_14259b7f0(const char* pHex);
// bnet::_impl::_detail::FixedString<char,128,1,1,StdAllocator<char> >::Append
// src: PC_PDB_2019 0x142594e60
extern "C" void FUN_1425ffab0(FixedString128* str, const char* pSrc, size_t count);

extern "C" size_t FUN_142667760(const char* const pSrc, size_t length, FixedString128* out)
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
                FUN_1425ffab0(out, buffer, 1);
            } else if (usCode < 0x0800) {
                char buffer[3];
                buffer[0] = (char)(0xC0 | (usCode >> 6));
                buffer[1] = (char)(0x80 | (usCode & 0x3F));
                buffer[2] = 0;
                FUN_1425ffab0(out, buffer, 2);
            } else if (usCode < 0xD800 || usCode >= 0xE000) {
                char buffer[4];
                buffer[0] = (char)(0xE0 | (usCode >> 12));
                buffer[1] = (char)(0x80 | ((usCode >> 6) & 0x3F));
                buffer[2] = (char)(0x80 | (usCode & 0x3F));
                buffer[3] = 0;
                FUN_1425ffab0(out, buffer, 3);
            }

            p = pHex + 3;
        } else {
            FUN_1425ffab0(out, p, 1);
        }
    }

    return (size_t)(pEnd - pSrc);
}
}   // namespace f4m_142667760

// @f4 0x142667920
namespace f4m_142667920 {
// The pointers of a string's storage.
struct TextStorage
{
    char* first;
    char* last;
    char* limit;
    TextStorage() : first(0), last(0), limit(0) {}
};

// bnet::_impl::FixedString<2000, 1, 1, StdAllocator<char>>, named after its destructor.
class FUN_1425df300
{
public:
    FUN_1425df300() : length(0)
    {
        local[0] = 0;
        storage.last = storage.first;
    }
    ~FUN_1425df300();

    TextStorage storage;
    uint64_t length;
    char local[2000];
};
typedef FUN_1425df300 FixedString2000;

namespace bnet
{
class JsonSubString
{
public:
    void FUN_142667550(FixedString2000& out) const;

    template <class String>
    String str() const;
};
}

// src: PDB 1.10.155 0x142667920
template <>
FixedString2000 bnet::JsonSubString::str<FixedString2000>() const
{
    FixedString2000 result;
    FUN_142667550(result);
    return result;
}
}   // namespace f4m_142667920

// @f4 0x142667970
namespace f4m_142667970 {
void FUN_142667990(void* apThis);

void* FUN_142667970(void* apThis)
{
	FUN_142667990(apThis);
	return apThis;
}
}   // namespace f4m_142667970

// @f4 0x142667990
namespace f4m_142667990 {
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

void FUN_1425ffab0(void* self, const char* s, size_t n);

struct FixedString_142667990 {
    std::vector<char, bnet::_impl::StdAllocator<char> > heap;
    size_t len;
    char buf[64];

    FixedString_142667990(FixedString_142667990&& other);
};

FixedString_142667990::FixedString_142667990(FixedString_142667990&& other)
    : heap()
    , len(0)
{
    buf[0] = 0;
    heap.last = heap.first;
    if (other.heap.end - other.heap.first != 0) {
        heap = static_cast<std::vector<char, bnet::_impl::StdAllocator<char> >&&>(other.heap);
        len = other.len;
    } else {
        FUN_1425ffab0(this, other.buf, other.len);
    }
    other.len = 0;
    other.buf[0] = 0;
    other.heap.last = other.heap.first;
}
}   // namespace f4m_142667990

// @f4 0x142667a20
namespace f4m_142667a20 {
// src: PDB 1.10.155

extern "C" const char DAT_143067ba0[];

struct SmallVec_142667a20;
void FUN_14260e0f0(SmallVec_142667a20* self, size_t cap);
void FUN_142610640(SmallVec_142667a20* self, const char* const* val);

struct SmallVec_142667a20 {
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

struct CbSlot_142667a20 {
    uint8_t unk00[0x18];
    ~CbSlot_142667a20();
};

struct CbBase_142667a20 {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot_142667a20 Clone() const;
};

struct Member215d8_142667a20;
void FUN_142674c80(Member215d8_142667a20* self);
struct Member215d8_142667a20 {
    uint8_t unk00[0x1070];
    Member215d8_142667a20() { FUN_142674c80(this); }
    ~Member215d8_142667a20();
};

struct HttpRequestBase_142667a20;
void FUN_14267e320(HttpRequestBase_142667a20* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase_142667a20 {
    virtual ~HttpRequestBase_142667a20();
    uint8_t unk08[0x1158];
    SmallVec_142667a20 headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase_142667a20(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        FUN_14267e320(this, globalInfo, method, a4, a5, a7);
    }
};

struct HttpRequest_1426680d0 { void AddUserAgentHeader(const void* globalInfo); };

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

template <class Cb>
class HttpRequest : public HttpRequestBase_142667a20 {
public:
    Member215d8_142667a20 m_215d8;
    CbSlot_142667a20 m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_142667a20& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::_impl::FixedString<2000, 1, 1, bnet::_impl::StdAllocator<char> >, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_142667a20& cb, bool a7)
    : HttpRequestBase_142667a20(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_1426680d0*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(DAT_143067ba0);
}
}   // namespace f4m_142667a20

// @f4 0x142667dd0
namespace f4m_142667dd0 {
extern "C" {
    extern void* DAT_14305e198;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_142667dd0 {
    ~Member_142667dd0() {
        FUN_14260c2a0(this);
    }
};

struct Base_142667dd0 {
    void* vftable;
    ~Base_142667dd0() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_142667dd0 : public Base_142667dd0 {
    char unk08[0x215d0];
    Member_142667dd0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_142667dd0();
};

// src: PDB 1.10.155
HttpRequest_142667dd0::~HttpRequest_142667dd0() {
    vftable = &DAT_14305e198;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_142667dd0

// @f4 0x142667e30
namespace f4m_142667e30 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_142667e30(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142667e30

// @f4 0x142667e70
namespace f4m_142667e70 {
extern "C" {
    extern void* DAT_14305e198;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_142667e70 {
    ~Member_142667e70() {
        FUN_14260c2a0(this);
    }
};

struct Base_142667e70 {
    void* vftable;
    ~Base_142667e70() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_142667e70 : public Base_142667e70 {
    char unk08[0x215d0];
    Member_142667e70 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_142667e70();
};

// src: PDB 1.10.155
HttpRequest_142667e70::~HttpRequest_142667e70() {
    vftable = &DAT_14305e198;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_142667e70

// @f4 0x142667ed0
namespace f4m_142667ed0 {
struct SmallBufferArray
{
    char* begin;        // 00
    void* current;      // 08
    char* storage;      // 10
    uint64_t size; // 18
    char buffer[8];      // 20
};

void FUN_1425926e0(SmallBufferArray* a_dst, SmallBufferArray* a_src);
void FUN_1425ffab0(SmallBufferArray* a_dst, void* a_data, uint64_t a_size);

SmallBufferArray* FUN_142667ed0(SmallBufferArray* a_this, SmallBufferArray* a_other)
{
    a_this->size = 0;
    a_this->buffer[0] = 0;
    a_this->current = a_this->begin;
    if (a_other->storage - a_other->begin != 0) {
        FUN_1425926e0(a_this, a_other);
        a_this->size = a_other->size;
    } else {
        FUN_1425ffab0(a_this, a_other->buffer, a_other->size);
    }
    a_other->size = 0;
    a_other->buffer[0] = 0;
    a_other->current = a_other->begin;
    return a_this;
}
}   // namespace f4m_142667ed0

// @f4 0x142667f40
namespace f4m_142667f40 {
struct SmallBufferArray
{
    char* begin;        // 00
    void* current;      // 08
    char* storage;      // 10
    uint64_t size; // 18
    char buffer[8];      // 20
};

void FUN_1425926e0(SmallBufferArray* a_dst, SmallBufferArray* a_src);
void FUN_1425ffab0(SmallBufferArray* a_dst, void* a_data, uint64_t a_size);

SmallBufferArray* FUN_142667f40(SmallBufferArray* a_this, SmallBufferArray* a_other)
{
    a_this->size = 0;
    a_this->buffer[0] = 0;
    a_this->current = a_this->begin;
    if (a_other->storage - a_other->begin != 0) {
        FUN_1425926e0(a_this, a_other);
        a_this->size = a_other->size;
    } else {
        FUN_1425ffab0(a_this, a_other->buffer, a_other->size);
    }
    a_other->size = 0;
    a_other->buffer[0] = 0;
    a_other->current = a_other->begin;
    return a_this;
}
}   // namespace f4m_142667f40

// @f4 0x142667fd0
namespace f4m_142667fd0 {
extern "C" {
    extern void* DAT_14305e198;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_142667fd0 {
    ~Member_142667fd0() {
        FUN_14260c2a0(this);
    }
};

struct Base_142667fd0 {
    void* vftable;
    ~Base_142667fd0() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_142667fd0 : public Base_142667fd0 {
    char unk08[0x215d0];
    Member_142667fd0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_142667fd0() {
        vftable = &DAT_14305e198;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_142667fd0(HttpRequest_142667fd0* p, unsigned int flags) {
    p->~HttpRequest_142667fd0();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_142667fd0
