// src/f4staging/f4blk_142620000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x142625000
namespace f4m_142625000 {
namespace bnet { namespace _impl {

template <class T> class StdAllocator {};

namespace _detail {

template <class C, int N, int A, int B, class Alloc>
class FixedString
{
public:
    FixedString(FixedString&& other);
    char data[0x60];
};

}

typedef _detail::FixedString<char, 64, 1, 1, StdAllocator<char> > Str64;

struct Entry
{
    Entry(Entry&& other) : name((Str64&&)other.name), id(other.id) {}
    Str64 name;
    uint32_t id;
};

// src: PC_PDB_2019 0x142625000
Entry* FUN_142625000(Entry* where, Entry& src)
{
    return ::new (where) Entry((Entry&&)src);
}

}}
}   // namespace f4m_142625000

// @f4 0x142625050
namespace f4m_142625050 {
// Move-assign a payload-and-destroyer pair into this object and release the
// pair the argument was holding. src: reasoned name (34 byte-identical copies)

struct Inner142625050 {
    void* object;                 // 0x00
    void (*destroy)(void*);       // 0x08
};

struct Outer142625050 {
    uint64_t unknown0;            // 0x00
    uint64_t unknown8;            // 0x08
    bool     hasValue;            // 0x10
    uint32_t unknown14;           // 0x14
    Inner142625050 inner;         // 0x18
};

void FUN_142625050(Outer142625050* self, Inner142625050* other)
{
    self->hasValue = true;

    Inner142625050& mine = self->inner;
    void (*selfDestroy)(void*) = mine.destroy;
    void (*otherDestroy)(void*) = other->destroy;
    Inner142625050* src = other;
    mine.destroy = otherDestroy;
    src->destroy = selfDestroy;

    void* selfObject = mine.object;
    void* otherObject = src->object;
    mine.object = otherObject;
    src->object = selfObject;

    if (src->destroy)
        src->destroy(src->object);
    src->object = 0;
}
}   // namespace f4m_142625050

// @f4 0x1426250a0
namespace f4m_1426250a0 {
namespace bnet {

class BaseTarget_1426250a0 {};
class DerivedSource_1426250a0 : public BaseTarget_1426250a0 {};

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
bnet::UniquePtr<bnet::BaseTarget_1426250a0> FUN_1426250a0(
    bnet::UniquePtr<bnet::DerivedSource_1426250a0>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_1426250a0*))
{
    bnet::UniquePtr<bnet::DerivedSource_1426250a0> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_1426250a0>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_1426250a0>(static_cast<bnet::BaseTarget_1426250a0*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_1426250a0

// @f4 0x1426250d0
namespace f4m_1426250d0 {
struct Request1426250d0;
// The completion callback.
void FUN_1425fbb30(void* result);
// Base constructor: (request, name, callback, context, flags).
void FUN_1426250a0(Request1426250d0* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request1426250d0 {
    Request1426250d0* FUN_1426250d0(void* name, void* unused, void* context);
};

// Constructor: the base request with FUN_1425fbb30 as its callback.
Request1426250d0* Request1426250d0::FUN_1426250d0(void* name, void* unused, void* context)
{
    FUN_1426250a0(this, name, FUN_1425fbb30, context, 0);
    return this;
}
}   // namespace f4m_1426250d0

// @f4 0x142625100
namespace f4m_142625100 {
// bnet::_impl::StringUtil::UTF16toUTF8<bnet::_impl::FixedString<128,1,1,StdAllocator<char> > >
// src: PDB 1.10.155 0x142634f90

struct FixedString128;

// bnet::_impl::StringUtil::ConvertUTF16toUTF8Code  // src: PDB 1.10.155 0x14259b7f0
extern "C" unsigned short FUN_14259b7f0(const char* pHex);
// bnet::_impl::_detail::FixedString<char,128,1,1,StdAllocator<char> >::Append
// src: PC_PDB_2019 0x142594e60
extern "C" void FUN_142594c00(FixedString128* str, const char* pSrc, size_t count);

extern "C" size_t FUN_142625100(const char* const pSrc, size_t length, FixedString128* out)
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
                FUN_142594c00(out, buffer, 1);
            } else if (usCode < 0x0800) {
                char buffer[3];
                buffer[0] = (char)(0xC0 | (usCode >> 6));
                buffer[1] = (char)(0x80 | (usCode & 0x3F));
                buffer[2] = 0;
                FUN_142594c00(out, buffer, 2);
            } else if (usCode < 0xD800 || usCode >= 0xE000) {
                char buffer[4];
                buffer[0] = (char)(0xE0 | (usCode >> 12));
                buffer[1] = (char)(0x80 | ((usCode >> 6) & 0x3F));
                buffer[2] = (char)(0x80 | (usCode & 0x3F));
                buffer[3] = 0;
                FUN_142594c00(out, buffer, 3);
            }

            p = pHex + 3;
        } else {
            FUN_142594c00(out, p, 1);
        }
    }

    return (size_t)(pEnd - pSrc);
}
}   // namespace f4m_142625100

// @f4 0x1426252a0
namespace f4m_1426252a0 {
extern "C" void (*DAT_1465a34c0)(void*);

struct Element_1426252a0 {
    void* ptr;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18[0x50];
};

extern "C" void FUN_1426252a0(Element_1426252a0* begin, Element_1426252a0* end)
{
    if (begin == end) {
        return;
    }
    do {
        if (begin != nullptr) {
            void* p = begin->ptr;
            if (p != nullptr) {
                DAT_1465a34c0(p);
                begin->ptr = nullptr;
                begin->unk08 = 0;
                begin->unk10 = 0;
            }
        }
        begin = reinterpret_cast<Element_1426252a0*>(reinterpret_cast<uint8_t*>(begin) + 0x68);
    } while (begin != end);
}
}   // namespace f4m_1426252a0

// @f4 0x142625300
namespace f4m_142625300 {
extern "C" void (*DAT_1465a34c0)(void*);

struct Element_1426252a0 {
    void* ptr;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18[0x50];
};

extern "C" void FUN_142625300(Element_1426252a0* begin, Element_1426252a0* end)
{
    if (begin == end) {
        return;
    }
    do {
        if (begin != nullptr) {
            void* p = begin->ptr;
            if (p != nullptr) {
                DAT_1465a34c0(p);
                begin->ptr = nullptr;
                begin->unk08 = 0;
                begin->unk10 = 0;
            }
        }
        begin = reinterpret_cast<Element_1426252a0*>(reinterpret_cast<uint8_t*>(begin) + 0x68);
    } while (begin != end);
}
}   // namespace f4m_142625300

// @f4 0x1426253a0
namespace f4m_1426253a0 {
struct ArrayBuffer
{
    void* data;
    uint64_t unknown008;
    uint64_t unknown010;
};

typedef void (*DataReleaser)(void* data);

extern DataReleaser DAT_1465a34c0;

void FUN_1426253a0(void* object, void* context, ArrayBuffer* buffer)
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
}   // namespace f4m_1426253a0

// @f4 0x1426253d0
namespace f4m_1426253d0 {
namespace bnet { namespace _impl {
template <class T> class StdAllocator { };
namespace _detail {
template <class C, int N, int A, int B, class Al>
class FixedString
{
public:
    FixedString(FixedString&& other);
    char buf[0x60];
};
}
}}

typedef bnet::_impl::_detail::FixedString<char, 64, 1, 1, bnet::_impl::StdAllocator<char> > FS;

struct W : public FS
{
    int len;
    W(W&& o) : FS(static_cast<FS&&>(o)), len(o.len) {}
};

void FUN_1426253d0(void* a, void* b, W* dest, W* src)
{
    new (dest) W(static_cast<W&&>(*src));
}
}   // namespace f4m_1426253d0

// @f4 0x142625440
namespace f4m_142625440 {
struct Allocator_142625440 {};
struct NonscalarTag_142625440 {};
void** FUN_1426254b0(void** first, void** last, void** dest, Allocator_142625440& al, void** valueType, NonscalarTag_142625440 tag);
struct Vector_142625440
{
    void** FUN_142625440(void** first, void** last, void** dest);
};
// STL-style _Uninitialized_copy wrapper: stateless allocator, _Val_type null pointer and an empty iterator tag.
void** Vector_142625440::FUN_142625440(void** first, void** last, void** dest)
{
    Allocator_142625440 al;
    return FUN_1426254b0(first, last, dest, al, (void**)0, NonscalarTag_142625440());
}
}   // namespace f4m_142625440

// @f4 0x142625470
namespace f4m_142625470 {
struct Tag
{
};
void FUN_142625510(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void FUN_142625470(void* apThis, void* apA, void* apB, void* apC)
{
	Tag kTag;
	FUN_142625510(apA, apB, apC, &kTag, 0, kTag);
}
}   // namespace f4m_142625470

// @f4 0x1426254b0
namespace f4m_1426254b0 {
// addr: 0x1425e85f0
// src: Fallout copy helper

void* FUN_1426254b0(const uint64_t* begin, const uint64_t* end, uint64_t* output)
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
}   // namespace f4m_1426254b0

// @f4 0x1426254f0
namespace f4m_1426254f0 {
struct NonscalarPtrIteratorTag {};

void* FUN_1426254b0(void* first, void* last, void* dest, void* allocator, void* category, NonscalarPtrIteratorTag tag);

// src: reasoned name (std::_Uninitialized_copy: forwards to the range copy with its iterator-category arguments)
void* UninitializedCopy_1426254f0(void* first, void* last, void* dest, void* allocator)
{
    return FUN_1426254b0(first, last, dest, allocator, 0, NonscalarPtrIteratorTag());
}
}   // namespace f4m_1426254f0

// @f4 0x142625510
namespace f4m_142625510 {
// src: PC_PDB_2019 0x14258dec0
namespace bnet {
namespace _impl {
template <class T> class StdAllocator {};

namespace _detail {
template <class C, int N, bool A, bool B, class Al>
class FixedString {
public:
    __int64 data[12];
    FixedString(FixedString&& other);
    ~FixedString();
};
}

// src: PDB 1.10.155
template <int N, bool A, bool B, class Al>
class FixedString : public _detail::FixedString<char, N, A, B, Al> {
    typedef _detail::FixedString<char, N, A, B, Al> Base;
public:
    FixedString(FixedString&& other) : Base(static_cast<Base&&>(other)) {}
};
}

// src: PDB 1.10.155
template <class T>
class Count {
public:
    T value;
    int count;

    Count(Count&& other) : value(static_cast<T&&>(other.value)), count(other.count) {}
};
}

typedef bnet::_impl::FixedString<64, true, true, bnet::_impl::StdAllocator<char> > Str;
typedef bnet::Count<Str> Entry;

// src: PDB 1.10.155
namespace std {
template <class Alloc> struct _Wrap_alloc;
struct _Nonscalar_ptr_iterator_tag {};
}

typedef bnet::_impl::StdAllocator<Entry> Alloc;
typedef std::_Wrap_alloc<Alloc> EntryAllocator;

// src: reasoned from destruction of the constructed prefix
extern "C" void FUN_1426256e0(EntryAllocator* allocator, Entry* entry);

inline void construct(Entry* where, Entry&& entry)
{
    ::new (static_cast<void*>(where)) Entry(static_cast<Entry&&>(entry));
}

// src: PDB 1.10.155
// The name std::_Uninit_move is shared by another copy of this specialization.
Entry* FUN_142625510(Entry* first, Entry* last, Entry* dest, EntryAllocator& al,
                     Entry*, std::_Nonscalar_ptr_iterator_tag)
{
    Entry* next = dest;
    try {
        for (; first != last; ++dest, ++first)
            construct(dest, static_cast<Entry&&>(*first));
    } catch (...) {
        for (; next != dest; ++next)
            FUN_1426256e0(&al, next);
        throw;
    }
    return dest;
}
}   // namespace f4m_142625510

// @f4 0x142625580
namespace f4m_142625580 {
struct Entry;
struct EntryAllocator;
struct ElementwiseCopy {};

Entry** FUN_1426254b0(Entry* const* first, Entry* const* last, Entry** destination,
                      EntryAllocator& allocator, Entry** iteratorTag, ElementwiseCopy category);

Entry** FUN_142625580(Entry* const* first, Entry* const* last, Entry** destination,
                      EntryAllocator& allocator)
{
    return FUN_1426254b0(first, last, destination, allocator, 0, ElementwiseCopy());
}
}   // namespace f4m_142625580

// @f4 0x1426255a0
namespace f4m_1426255a0 {
// FUN_1426255a0: passes its four arguments on to FUN_142625510 with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag_1426255a0 {
};

void FUN_142625510(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag_1426255a0 a_tag);

void FUN_1426255a0(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag_1426255a0 tag;
    FUN_142625510(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace f4m_1426255a0

// @f4 0x142625620
namespace f4m_142625620 {
namespace bnet { namespace _impl {
template <class T> class StdAllocator { };
namespace _detail {
template <class C, int N, int A, int B, class Al>
class FixedString
{
public:
    FixedString(FixedString&& other);
    char buf[0x60];
};
}
}}

typedef bnet::_impl::_detail::FixedString<char, 64, 1, 1, bnet::_impl::StdAllocator<char> > FS;

struct W : public FS
{
    int len;
    W(W&& o) : FS(static_cast<FS&&>(o)), len(o.len) {}
};

void FUN_142625620(void* a, W* dest, W* src)
{
    new (dest) W(static_cast<W&&>(*src));
}
}   // namespace f4m_142625620

// @f4 0x142625670
namespace f4m_142625670 {
namespace bnet { namespace _impl {
template <class T> class StdAllocator { char pad; };
namespace _detail {
template <class C, int N, int A, int B, class Alloc>
class FixedString {
public:
    FixedString(FixedString&& other);
    char data[0x60];
};
} } }

typedef bnet::_impl::_detail::FixedString<char, 64, 1, 1, bnet::_impl::StdAllocator<char> > Str64;

struct Entry_142625670 {
    Str64 name;
    int value;
    Entry_142625670(Entry_142625670& o) : name((Str64&&)o.name), value(o.value) {}
};

void FUN_142625670(void* self, Entry_142625670* dst, Entry_142625670& src)
{
    new (dst) Entry_142625670(src);
}
}   // namespace f4m_142625670

// @f4 0x1426256e0
namespace f4m_1426256e0 {
extern void* DAT_1465a34c0;

void FUN_1426256e0(void* apArg1, void* apArg2)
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
}   // namespace f4m_1426256e0

// @f4 0x142625710
namespace f4m_142625710 {
extern void* DAT_1465a34c0;

void FUN_142625710(void* apArg1, void* apArg2)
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
}   // namespace f4m_142625710

// @f4 0x1426257b0
namespace f4m_1426257b0 {
struct TextStorage
{
    void* buffer;
    void* cursor;
    void* capacityEnd;
    size_t length;
    char inlineText[0x40];
};

struct TextRecord : TextStorage
{
    uint32_t format;

    TextRecord* FUN_1426257b0(TextRecord& source);
};

TextStorage* FUN_14258dec0(TextStorage* destination, TextStorage& source);

TextRecord* TextRecord::FUN_1426257b0(TextRecord& source)
{
    FUN_14258dec0(this, source);
    format = source.format;
    return this;
}
}   // namespace f4m_1426257b0

// @f4 0x142625850
namespace f4m_142625850 {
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

struct HttpRequest_142625ff0 { void AddUserAgentHeader(const void* globalInfo); };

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
class HttpRequest : public HttpRequestBase_142625850 {
public:
    Member215d8_142625850 m_215d8;
    CbSlot_142625850 m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_142625850& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::Count<bnet::_impl::FixedString<64, 1, 1, bnet::_impl::StdAllocator<char> > >, 40, 1, bnet::_impl::StdAllocator<bnet::Count<bnet::_impl::FixedString<64, 1, 1, bnet::_impl::StdAllocator<char> > >> > >, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_142625850& cb, bool a7)
    : HttpRequestBase_142625850(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_142625ff0*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(DAT_143067ba0);
}
}   // namespace f4m_142625850

// @f4 0x142625b60
namespace f4m_142625b60 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_142625b60(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_142625b60

// @f4 0x142625b90
namespace f4m_142625b90 {
struct BufferStorage
{
    uint8_t* begin;
    uint8_t* end;
    uint8_t* capacityEnd;
    size_t size;
};

extern void (*DAT_1465a34c0)(void* buffer);

void FUN_142625b90(BufferStorage* storage)
{
    uint8_t* buffer = storage->begin;
    if (buffer != storage->end)
    {
        storage->end = buffer;
    }
    storage->size = 0;
    if (buffer)
    {
        DAT_1465a34c0(buffer);
        storage->begin = 0;
        storage->end = 0;
        storage->capacityEnd = 0;
    }
}
}   // namespace f4m_142625b90

// @f4 0x142625be0
namespace f4m_142625be0 {
// The heap part of a small-buffer array of 0x68-byte elements.
struct HeapPart_FUN_142626e50 {
    void* pBegin;
    void* pEnd;
    void* pCapacity;

    ~HeapPart_FUN_142626e50();
    void FUN_142627130();  // destroys the elements, keeps the storage
};

// A small-buffer array: elements live in the heap part once it is used, otherwise inline.
struct SmallArray_FUN_142625be0 {
    HeapPart_FUN_142626e50 heap;
    uint64_t uiInlineCount;

    ~SmallArray_FUN_142625be0();
    void FUN_142626420();  // destroys the inline elements
};

SmallArray_FUN_142625be0::~SmallArray_FUN_142625be0()
{
    if (heap.pBegin == heap.pEnd)
        FUN_142626420();
    else
        heap.FUN_142627130();
    uiInlineCount = 0;
}
}   // namespace f4m_142625be0

// @f4 0x142625c20
namespace f4m_142625c20 {
extern "C" {
    extern void* DAT_1430531c8;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_142625c20 {
    ~Member_142625c20() {
        FUN_14260c2a0(this);
    }
};

struct Base_142625c20 {
    void* vftable;
    ~Base_142625c20() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_142625c20 : public Base_142625c20 {
    char unk08[0x215d0];
    Member_142625c20 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_142625c20();
};

// src: PDB 1.10.155
HttpRequest_142625c20::~HttpRequest_142625c20() {
    vftable = &DAT_1430531c8;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_142625c20

// @f4 0x142625c80
namespace f4m_142625c80 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_142625c80(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142625c80

// @f4 0x142625cc0
namespace f4m_142625cc0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_142625cc0(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142625cc0

// @f4 0x142625d00
namespace f4m_142625d00 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_142625d00(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_142625d00

// @f4 0x142625d30
namespace f4m_142625d30 {
void FUN_142626e50();

void FUN_142625d30(void)
{
    FUN_142626e50();
    return;
}
}   // namespace f4m_142625d30

// @f4 0x142625d40
namespace f4m_142625d40 {
extern "C" {
    extern void* DAT_1430531c8;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_142625d40 {
    ~Member_142625d40() {
        FUN_14260c2a0(this);
    }
};

struct Base_142625d40 {
    void* vftable;
    ~Base_142625d40() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_142625d40 : public Base_142625d40 {
    char unk08[0x215d0];
    Member_142625d40 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_142625d40();
};

// src: PDB 1.10.155
HttpRequest_142625d40::~HttpRequest_142625d40() {
    vftable = &DAT_1430531c8;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_142625d40

// @f4 0x142625da0
namespace f4m_142625da0 {
struct CallbackOwnedPointer142625da0 {
    typedef void (*Release)(void*);

    void* object;
    Release release;
};

// src: reasoned name from moving both ownership fields and releasing the old object.
CallbackOwnedPointer142625da0* MoveCallbackOwnedPointer_142625da0(CallbackOwnedPointer142625da0* destination, CallbackOwnedPointer142625da0* source)
{
    const CallbackOwnedPointer142625da0::Release sourceRelease = source->release;
    const CallbackOwnedPointer142625da0::Release previousRelease = destination->release;
    destination->release = sourceRelease;

    void* incoming = source->object;
    source->release = previousRelease;
    void* previous = destination->object;
    destination->object = incoming;

    const CallbackOwnedPointer142625da0::Release release = source->release;
    source->object = previous;
    if (release) {
        release(previous);
    }
    source->object = nullptr;
    return destination;
}
}   // namespace f4m_142625da0

// @f4 0x142625e40
namespace f4m_142625e40 {
extern "C" void FUN_140003110(void* ptr);
extern "C" void* DAT_1465a34c0;

struct FUN_142622ef0_Struct
{
    void* unk00;
    void* unk08;
    void* unk10;
};

extern "C" FUN_142622ef0_Struct* FUN_142625e40(FUN_142622ef0_Struct* self, uint32_t flags)
{
    void* ptr = self->unk00;
    if (ptr != nullptr)
    {
        typedef void (*FreeFunc)(void*);
        FreeFunc freeFunc = reinterpret_cast<FreeFunc>(DAT_1465a34c0);
        freeFunc(ptr);
        self->unk00 = nullptr;
        self->unk08 = nullptr;
        self->unk10 = nullptr;
    }
    if ((flags & 1) != 0)
    {
        FUN_140003110(self);
    }
    return self;
}
}   // namespace f4m_142625e40

// @f4 0x142625e90
namespace f4m_142625e90 {
extern void FUN_142626420(void*);
extern void FUN_142627130(void*);
extern void FUN_142626e50(void*);

struct SBase {
    ~SBase() {
        FUN_142626e50(this);
    }
};

struct S : SBase {
    void* f0;
    void* f8;
    void* f10;
    void* f18;

    ~S() {
        if (f0 == f8) {
            FUN_142626420(this);
        } else {
            FUN_142627130(this);
        }
        f18 = nullptr;
    }
};

void* FUN_142625e90(S* self, uint32_t flags) {
    self->~S();
    if (flags & 1) {
        ::operator delete(self);
    }
    return self;
}
}   // namespace f4m_142625e90

// @f4 0x142625ef0
namespace f4m_142625ef0 {
extern "C" {
    extern void* DAT_1430531c8;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_142625ef0 {
    ~Member_142625ef0() {
        FUN_14260c2a0(this);
    }
};

struct Base_142625ef0 {
    void* vftable;
    ~Base_142625ef0() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_142625ef0 : public Base_142625ef0 {
    char unk08[0x215d0];
    Member_142625ef0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_142625ef0() {
        vftable = &DAT_1430531c8;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_142625ef0(HttpRequest_142625ef0* p, unsigned int flags) {
    p->~HttpRequest_142625ef0();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_142625ef0

// @f4 0x142625f70
namespace f4m_142625f70 {
extern "C" {
    extern void* DAT_1430531c8;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_142625f70 {
    ~Member_142625f70() {
        FUN_14260c2a0(this);
    }
};

struct Base_142625f70 {
    void* vftable;
    ~Base_142625f70() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_142625f70 : public Base_142625f70 {
    char unk08[0x215d0];
    Member_142625f70 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_142625f70() {
        vftable = &DAT_1430531c8;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_142625f70(HttpRequest_142625f70* p, unsigned int flags) {
    p->~HttpRequest_142625f70();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_142625f70
