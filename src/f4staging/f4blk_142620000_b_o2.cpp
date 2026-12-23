// src/f4staging/f4blk_142620000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdarg.h>
#include <cstdarg>
#include <new>
#include <stdint.h>
#include <memory>
#include <vector>

// @f4 0x14262b020
namespace f4m_14262b020 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void FUN_14262b020(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace f4m_14262b020

// @f4 0x14262b180
namespace f4m_14262b180 {
void FUN_14262b180(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}
}   // namespace f4m_14262b180

// @f4 0x14262b190
namespace f4m_14262b190 {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void FUN_1425fc200(void*);

void FUN_14262b190(Object* apArg1)
{
    FUN_1425fc200(&apArg1->m30);
}
}   // namespace f4m_14262b190

// @f4 0x14262b1a0
namespace f4m_14262b1a0 {
void FUN_1425bf9a0(void* apThis);

void* FUN_14262b1a0(void* apThis)
{
	FUN_1425bf9a0(apThis);
	return apThis;
}
}   // namespace f4m_14262b1a0

// @f4 0x14262b1c0
namespace f4m_14262b1c0 {
void FUN_1425bfa10(void* apThis);

void* FUN_14262b1c0(void* apThis)
{
	FUN_1425bfa10(apThis);
	return apThis;
}
}   // namespace f4m_14262b1c0

// @f4 0x14262b1f0
namespace f4m_14262b1f0 {
void FUN_14262b370(void* apThis, const char* apFormat, va_list aArgs);

void* FUN_14262b1f0(void* apThis, const char* apFormat, ...)
{
	va_list kArgs;
	va_start(kArgs, apFormat);
	FUN_14262b370(apThis, apFormat, kArgs);
	return apThis;
}
}   // namespace f4m_14262b1f0

// @f4 0x14262b240
namespace f4m_14262b240 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
extern void* DAT_1465a22c8;
extern int DAT_1438b09d4;
extern int DAT_1438b09d8;
extern char DAT_1430383c0[];
extern char DAT_14303b180[];
struct Bytes_142683cf0 {
    char* first;
    char* last;
    char* end;
};
void FUN_142577820(int level, const char* file, const char* message);
void FUN_142598ad0(Bytes_142683cf0* bytes, size_t count);

// Reserves count bytes, logging (level 4) when the request is above 0x80.
void FUN_14262b240(Bytes_142683cf0* bytes, size_t count)
{
    if (count > 0x80) {
        if (DAT_1465a22c8 && DAT_1438b09d4 <= 4 && DAT_1438b09d8 >= 0) {
            FUN_142577820(4, DAT_1430383c0, DAT_14303b180);
        }
        if (static_cast<size_t>(bytes->end - bytes->first) < count) {
            if (count > static_cast<size_t>(-1)) {
                std::_Xlength_error("vector<T> too long");
            }
            FUN_142598ad0(bytes, count);
        }
    }
}
}   // namespace f4m_14262b240

// @f4 0x14262b2d0
namespace f4m_14262b2d0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_14262b2d0(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_14262b2d0

// @f4 0x14262b310
namespace f4m_14262b310 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_14262b310(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_14262b310

// @f4 0x14262b370
namespace f4m_14262b370 {
extern int FUN_14259bb30(char* dst, size_t dstSize, const char* fmt, va_list args);

struct DynFixedString_14262b370 {
    char* m_heapStart;
    void* m_allocator;
    char* m_heapEnd;
    size_t m_length;
    char m_inlineBuf[0x80];

    size_t Capacity() const {
        size_t heapCap = static_cast<size_t>(m_heapEnd - m_heapStart);
        return heapCap ? (heapCap - 1) : static_cast<size_t>(0x7f);
    }

    char* Data() {
        return (m_heapEnd - m_heapStart) ? m_heapStart : m_inlineBuf;
    }

    // src: reasoned name (format string with va_list into inline-or-heap fixed string)
    int FormatV(const char* fmt, va_list args);
};

extern void FUN_14262b240(DynFixedString_14262b370* self, size_t needed);

int DynFixedString_14262b370::FormatV(const char* fmt, va_list args) {
    int needed = FUN_14259bb30(0, 0, fmt, args);
    if (needed >= 0) {
        size_t neededSize = static_cast<size_t>(needed);
        if (neededSize > Capacity()) {
            FUN_14262b240(this, neededSize + 1);
        }
        int written = FUN_14259bb30(Data(), Capacity() + 1, fmt, args);
        if (written >= 0 && static_cast<size_t>(written) <= Capacity()) {
            m_length = static_cast<size_t>(written);
            return written;
        }
        m_length = Capacity();
        return -1;
    }
    return needed;
}
}   // namespace f4m_14262b370

// @f4 0x14262b450
namespace f4m_14262b450 {
// An entry built from an id, a moved name, and a moved value that is held in an optional slot.
// src: reasoned names (Entry_14262b450, Optional_14262b450); the value's move constructor is FUN_14262bdc0 (unnamed).
namespace bnet { namespace _impl { template <class T> class StdAllocator { };
namespace _detail { template <class C, int N, int A, int B, class Alloc> class FixedString {
public: FixedString(FixedString&& other); ~FixedString(); __int64 data[0x30 / 8]; }; } } }
typedef bnet::_impl::_detail::FixedString<char, 10, 1, 1, bnet::_impl::StdAllocator<char> > Name_14262b450;
struct Value_FUN_14262bdc0 { __int64 data[0x128 / 8]; Value_FUN_14262bdc0(Value_FUN_14262bdc0&& other); ~Value_FUN_14262bdc0(); };
template <class T> inline T&& move_14262b450(T& v) { return static_cast<T&&>(v); }
inline void construct(Value_FUN_14262bdc0* where, Value_FUN_14262bdc0&& value) { ::new ((void*)where) Value_FUN_14262bdc0(move_14262b450(value)); }
struct Optional_14262b450 {
  union { __int64 storage[0x128 / 8]; };
  bool set;
  Optional_14262b450(Value_FUN_14262bdc0&& value) : set(true) { construct((Value_FUN_14262bdc0*)storage, move_14262b450(value)); }
  ~Optional_14262b450() { if (set) ((Value_FUN_14262bdc0*)storage)->~Value_FUN_14262bdc0(); }
};
struct Entry_14262b450 {
  int id;
  Name_14262b450 name;
  Optional_14262b450 value;
  Entry_14262b450(int id, Name_14262b450&& name, Value_FUN_14262bdc0&& value);
};
Entry_14262b450::Entry_14262b450(int id, Name_14262b450&& name, Value_FUN_14262bdc0&& value)
  : id(id), name(move_14262b450(name)), value(move_14262b450(value))
{
}
}   // namespace f4m_14262b450

// @f4 0x14262b4b0
namespace f4m_14262b4b0 {
void FUN_14262bdc0(void* dest, const void* src);

struct MetadataSlot_14262b4b0 {
    MetadataSlot_14262b4b0(const void* src) { FUN_14262bdc0(this, src); }
};

struct OptionalMetadata_14262b4b0 {
    unsigned char storage[0x128];
    bool initialized;

    OptionalMetadata_14262b4b0* FUN_14262b4b0(const void* src, void* unused);
};

OptionalMetadata_14262b4b0* OptionalMetadata_14262b4b0::FUN_14262b4b0(const void* src, void*) {
    initialized = true;
    void* dest = storage;
    ::new (dest) MetadataSlot_14262b4b0(src);
    return this;
}
}   // namespace f4m_14262b4b0

// @f4 0x14262b4f0
namespace f4m_14262b4f0 {
void FUN_14262bdc0(void* dest, const void* src);

struct MetadataSlot_14262b4f0 {
    MetadataSlot_14262b4f0(const void* src) { FUN_14262bdc0(this, src); }
};

struct OptionalMetadata_14262b4f0 {
    unsigned char storage[0x128];
    bool initialized;

    OptionalMetadata_14262b4f0* FUN_14262b4f0(const void* src, void* unused);
};

OptionalMetadata_14262b4f0* OptionalMetadata_14262b4f0::FUN_14262b4f0(const void* src, void*) {
    initialized = true;
    void* dest = storage;
    ::new (dest) MetadataSlot_14262b4f0(src);
    return this;
}
}   // namespace f4m_14262b4f0

// @f4 0x14262b5d0
namespace f4m_14262b5d0 {
// FUN_14262b5d0: copies a text into an output buffer, resolving backslash escapes: "\u" escapes (six characters with
// the backslash) are decoded by FUN_14262b9e0, any other escaped character is mapped by FUN_14260e980. The text
// and the buffer are private stand-ins.

struct TextSpan
{
    const char* data;
    uint64_t length;
};

class TextBuffer;

uint64_t FUN_14262b9e0(const char* escape, uint64_t length, TextBuffer& output);
char FUN_14260e980(char escaped);
void FUN_142594330(TextBuffer& output, const char* text, uint64_t length);

void FUN_14262b5d0(const TextSpan& text, TextBuffer& output)
{
    bool escaped = false;
    const char* end = text.data + text.length;
    for (const char* p = text.data; p != end; ++p)
    {
        char c;
        if (escaped)
        {
            if (*p == 'u')
            {
                p += FUN_14262b9e0(p - 1, 6, output) - 2;
                escaped = false;
                continue;
            }
            escaped = false;
            c = FUN_14260e980(*p);
        }
        else if (*p == '\\')
        {
            escaped = true;
            continue;
        }
        else
        {
            c = *p;
        }
        FUN_142594330(output, &c, 1);
    }
}
}   // namespace f4m_14262b5d0

// @f4 0x14262b680
namespace f4m_14262b680 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void FUN_14262b720(Object* object);

std::unique_ptr<Object, void (*)(Object*)> FUN_14262b680(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, FUN_14262b720);
}
}   // namespace f4m_14262b680

// @f4 0x14262b780
namespace f4m_14262b780 {
// Whether the channel's messages are written.  src: reasoned name
extern bool DAT_1438b09c2;
// The channel's id.  src: reasoned name
extern int32_t DAT_1438b09cc;

// Writes one formatted message to a log channel.  src: reasoned name
void FUN_1425a7380(int32_t level, int32_t channel, const char* channelName, const char* format, va_list args);

// Logs a formatted message on the "UGC" channel when it is enabled.  src: STRING "UGC"
void FUN_14262b780(int32_t level, const char* format, ...)
{
    if (DAT_1438b09c2) {
        va_list args;
        va_start(args, format);
        FUN_1425a7380(level, DAT_1438b09cc, "UGC", format, args);
    }
}
}   // namespace f4m_14262b780

// @f4 0x14262b7c0
namespace f4m_14262b7c0 {
extern "C" void* (*DAT_1465a34b8)(size_t);

namespace bnet {
namespace _impl {

template <typename T>
class StdAllocator {
};

namespace _detail {

template <typename CharT, size_t InlineCap, bool Flag1, bool Flag2, typename Alloc>
class FixedString {
public:
    FixedString(FixedString&& arOther);
    ~FixedString();

private:
    char m_inlineBuf[16];
    void* m_pFirst;
    void* m_pLast;
    void* m_pEnd;
    uint64_t m_extra;
};

} // namespace _detail
} // namespace _impl
} // namespace bnet

namespace FUN_14262bdc0 {
struct InnerData {
    InnerData(const InnerData& arOther);
    ~InnerData();

    static void* operator new(size_t, void* apWhere) {
        return apWhere;
    }

    uint64_t m_fields[0x128 / 8];
};
} // namespace FUN_14262bdc0

namespace bnet {

typedef FUN_14262bdc0::InnerData InnerData;

template <typename T>
class Optional {
public:
    explicit Optional(const T& arValue) {
        m_hasData = true;
        Construct(arValue);
    }

    void Construct(const T& arValue) {
        void* p = m_storage;
        new (p) T(arValue);
    }

private:
    char m_storage[sizeof(T)];
    bool m_hasData;
};

struct AllocatedEntry {
    typedef _impl::_detail::FixedString<char, 10, true, true, _impl::StdAllocator<char> > ShortString;

    AllocatedEntry(const uint32_t& arId, ShortString&& arName, const InnerData& arData)
        : m_id(arId)
        , m_name(static_cast<ShortString&&>(arName))
        , m_data(arData) {
    }
    ~AllocatedEntry();

    static void* operator new(size_t, void* apWhere) {
        return apWhere;
    }

    uint32_t m_id;
    ShortString m_name;
    Optional<InnerData> m_data;
};

} // namespace bnet

bnet::AllocatedEntry* FUN_14262b7c0(
    const uint32_t& arId,
    bnet::AllocatedEntry::ShortString&& arName,
    const bnet::InnerData& arData) {
    void* pMem = DAT_1465a34b8(sizeof(bnet::AllocatedEntry));
    return new (pMem) bnet::AllocatedEntry(arId, static_cast<bnet::AllocatedEntry::ShortString&&>(arName), arData);
}
}   // namespace f4m_14262b7c0

// @f4 0x14262b860
namespace f4m_14262b860 {
namespace FUN_14262bdc0
{
    struct Entitlement
    {
        Entitlement(const Entitlement&);
    };
}

FUN_14262bdc0::Entitlement* FUN_14262b860(void* ptr, const FUN_14262bdc0::Entitlement& value)
{
    return ::new (ptr) FUN_14262bdc0::Entitlement(value);
}
}   // namespace f4m_14262b860

// @f4 0x14262b930
namespace f4m_14262b930 {
// Move-assign a payload-and-destroyer pair into this object and release the
// pair the argument was holding. src: reasoned name (34 byte-identical copies)

struct Inner14262b930 {
    void* object;                 // 0x00
    void (*destroy)(void*);       // 0x08
};

struct Outer14262b930 {
    uint64_t unknown0;            // 0x00
    uint64_t unknown8;            // 0x08
    bool     hasValue;            // 0x10
    uint32_t unknown14;           // 0x14
    Inner14262b930 inner;         // 0x18
};

void FUN_14262b930(Outer14262b930* self, Inner14262b930* other)
{
    self->hasValue = true;

    Inner14262b930& mine = self->inner;
    void (*selfDestroy)(void*) = mine.destroy;
    void (*otherDestroy)(void*) = other->destroy;
    Inner14262b930* src = other;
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
}   // namespace f4m_14262b930

// @f4 0x14262b980
namespace f4m_14262b980 {
namespace bnet {

class BaseTarget_14262b980 {};
class DerivedSource_14262b980 : public BaseTarget_14262b980 {};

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
bnet::UniquePtr<bnet::BaseTarget_14262b980> FUN_14262b980(
    bnet::UniquePtr<bnet::DerivedSource_14262b980>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_14262b980*))
{
    bnet::UniquePtr<bnet::DerivedSource_14262b980> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_14262b980>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_14262b980>(static_cast<bnet::BaseTarget_14262b980*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_14262b980

// @f4 0x14262b9b0
namespace f4m_14262b9b0 {
extern const char DAT_1425fbb30[];
void FUN_14262b980(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* FUN_14262b9b0(void* self, void* input, const void*, uintptr_t key)
{
    FUN_14262b980(self, input, DAT_1425fbb30, key, 0);
    return self;
}
}   // namespace f4m_14262b9b0

// @f4 0x14262b9e0
namespace f4m_14262b9e0 {
// bnet::_impl::StringUtil::UTF16toUTF8<bnet::_impl::FixedString<128,1,1,StdAllocator<char> > >
// src: PDB 1.10.155 0x14262b9e0

struct FixedString128;

// bnet::_impl::StringUtil::ConvertUTF16toUTF8Code  // src: PDB 1.10.155 0x14259b7f0
extern "C" unsigned short FUN_14259b7f0(const char* pHex);
// bnet::_impl::_detail::FixedString<char,128,1,1,StdAllocator<char> >::Append
// src: PC_PDB_2019 0x142594e60
extern "C" void FUN_142594330(FixedString128* str, const char* pSrc, size_t count);

extern "C" size_t FUN_14262b9e0(const char* const pSrc, size_t length, FixedString128* out)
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
                FUN_142594330(out, buffer, 1);
            } else if (usCode < 0x0800) {
                char buffer[3];
                buffer[0] = (char)(0xC0 | (usCode >> 6));
                buffer[1] = (char)(0x80 | (usCode & 0x3F));
                buffer[2] = 0;
                FUN_142594330(out, buffer, 2);
            } else if (usCode < 0xD800 || usCode >= 0xE000) {
                char buffer[4];
                buffer[0] = (char)(0xE0 | (usCode >> 12));
                buffer[1] = (char)(0x80 | ((usCode >> 6) & 0x3F));
                buffer[2] = (char)(0x80 | (usCode & 0x3F));
                buffer[3] = 0;
                FUN_142594330(out, buffer, 3);
            }

            p = pHex + 3;
        } else {
            FUN_142594330(out, p, 1);
        }
    }

    return (size_t)(pEnd - pSrc);
}
}   // namespace f4m_14262b9e0

// @f4 0x14262bbb0
namespace f4m_14262bbb0 {
// bnet-style fixed string: std::vector storage + length + inline buffer (neutral stand-in names,
// same shape as the matched work/0x14269a960)
struct FUN_1425907f0
{
    FUN_1425907f0() : m_length(0)
    {
        m_buffer[0] = 0;
        m_data.clear();
    }
    ~FUN_1425907f0();

    std::vector<char> m_data;
    size_t m_length;
    char m_buffer[1];
};

typedef FUN_1425907f0 String_1426500f0;

class Object_1426500f0
{
public:
    String_1426500f0 FUN_14262bbb0() const;
    void FUN_14262b5d0(String_1426500f0& out) const;
};

String_1426500f0 Object_1426500f0::FUN_14262bbb0() const
{
    String_1426500f0 result;
    FUN_14262b5d0(result);
    return result;
}
}   // namespace f4m_14262bbb0

// @f4 0x14262bc00
namespace f4m_14262bc00 {
void FUN_14262bc20(void* apThis);

void* FUN_14262bc00(void* apThis)
{
	FUN_14262bc20(apThis);
	return apThis;
}
}   // namespace f4m_14262bc00

// @f4 0x14262bc20
namespace f4m_14262bc20 {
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
bnet::_impl::_detail::FixedString<char, 10, 1, 1, bnet::_impl::StdAllocator<char> >::FixedString(FixedString&& other)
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
}   // namespace f4m_14262bc20

// @f4 0x14262bcb0
namespace f4m_14262bcb0 {
// src: PDB 1.10.155

extern "C" const char DAT_143067ba0[];

struct SmallVec_14262bcb0;
void FUN_14260e0f0(SmallVec_14262bcb0* self, size_t cap);
void FUN_142610640(SmallVec_14262bcb0* self, const char* const* val);

struct SmallVec_14262bcb0 {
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

struct CbSlot_14262bcb0 {
    uint8_t unk00[0x18];
    ~CbSlot_14262bcb0();
};

struct CbBase_14262bcb0 {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot_14262bcb0 Clone() const;
};

struct Member215d8_14262bcb0;
void FUN_142674c80(Member215d8_14262bcb0* self);
struct Member215d8_14262bcb0 {
    uint8_t unk00[0x1070];
    Member215d8_14262bcb0() { FUN_142674c80(this); }
    ~Member215d8_14262bcb0();
};

struct HttpRequestBase_14262bcb0;
void FUN_14267e320(HttpRequestBase_14262bcb0* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase_14262bcb0 {
    virtual ~HttpRequestBase_14262bcb0();
    uint8_t unk08[0x1158];
    SmallVec_14262bcb0 headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase_14262bcb0(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        FUN_14267e320(this, globalInfo, method, a4, a5, a7);
    }
};

struct HttpRequest_14262cc50 { void AddUserAgentHeader(const void* globalInfo); };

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
class UgcCreationResult;
template <class Cb>
class HttpRequest : public HttpRequestBase_14262bcb0 {
public:
    Member215d8_14262bcb0 m_215d8;
    CbSlot_14262bcb0 m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_14262bcb0& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::UgcCreationResult>, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_14262bcb0& cb, bool a7)
    : HttpRequestBase_14262bcb0(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_14262cc50*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(DAT_143067ba0);
}
}   // namespace f4m_14262bcb0

// @f4 0x14262bdc0
namespace f4m_14262bdc0 {
namespace bnet {
namespace _impl {

template <class Char>
class StdAllocator : public std::allocator<Char>
{
public:
    template <class Other>
    struct rebind
    {
        typedef StdAllocator<Other> other;
    };

    void deallocate(Char* storage, size_t count);
};

namespace _detail {

template <class Char, size_t Capacity, int StoragePolicy, int OverflowPolicy, class Allocator>
class FixedString
{
public:
    FixedString(const FixedString& source) : m_size(0)
    {
        m_inlineData[0] = 0;
        m_storage.clear();
        Append(source.Data(), source.m_size);
    }

    ~FixedString();

private:
    const Char* Data() const
    {
        if (m_storage.capacity() == 0)
            return m_inlineData;
        return m_storage.data();
    }

    void Append(const Char* text, size_t length);

    std::vector<Char, Allocator> m_storage;
    size_t m_size;
    Char m_inlineData[Capacity];
};

}
}
}

typedef bnet::_impl::_detail::FixedString<char, 64, 1, 1, bnet::_impl::StdAllocator<char> > MetadataString;

struct MetadataValue
{
    MetadataString first;
    MetadataString second;
    MetadataString third;
    uint32_t type;

    MetadataValue(const MetadataValue& source);
};

MetadataValue::MetadataValue(const MetadataValue& source)
    : first(source.first), second(source.second), third(source.third), type(source.type)
{
}
}   // namespace f4m_14262bdc0
