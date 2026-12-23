// src/f4staging/f4blk_1426d0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <xmemory>
#include <memory>
#include <vector>
#include <type_traits>

// @f4 0x1426db010
namespace f4m_1426db010 {
// src: PC_PDB_2019 0x1426db010 (a std allocator construct<T> instantiation that copy-constructs in place; the PDB gives each one's exact name)
void FUN_1426db1b0(void *destination, const void *source);

struct Element {
    char storage[1];
    Element(const Element &other) { FUN_1426db1b0(this, &other); }
};

void FUN_1426db010(void *allocator, Element *where, const Element &value)
{
    (void)allocator;
    ::new (static_cast<void *>(where)) Element(value);
}
}   // namespace f4m_1426db010

// @f4 0x1426db040
namespace f4m_1426db040 {
// FUN_1426db040: placement copy-constructs an object into storage the caller
// provides. The copy constructor is out of line at 0x1426db1b0.
struct _FUN_1426db1b0
{
    int unk00;

    _FUN_1426db1b0(const _FUN_1426db1b0& src);
};

void FUN_1426db040(void* unused, _FUN_1426db1b0* dest, const _FUN_1426db1b0* src)
{
    new (dest) _FUN_1426db1b0(*src);
}
}   // namespace f4m_1426db040

// @f4 0x1426db0a0
namespace f4m_1426db0a0 {
// The pointers of a string's storage.
struct TextStorage
{
    char* first;
    char* last;
    char* limit;
    TextStorage() : first(0), last(0), limit(0) {}
};

// bnet::_impl::FixedString<70, 1, 1, StdAllocator<char>>, named after its destructor.
class FUN_142621f70
{
public:
    FUN_142621f70() : length(0)
    {
        local[0] = 0;
        storage.last = storage.first;
    }
    ~FUN_142621f70();

    TextStorage storage;
    uint64_t length;
    char local[70];
};
typedef FUN_142621f70 FixedString70;

namespace bnet
{
class JsonSubString
{
public:
    void FUN_1426dac90(FixedString70& out) const;

    template <class String>
    String str() const;
};
}

// src: PDB 1.10.155 0x1426db0a0
template <>
FixedString70 bnet::JsonSubString::str<FixedString70>() const
{
    FixedString70 result;
    FUN_1426dac90(result);
    return result;
}
}   // namespace f4m_1426db0a0

// @f4 0x1426db120
namespace f4m_1426db120 {
struct FixedString_1426a9130 {
    uint64_t align;
    uint8_t data[0x60];
    FixedString_1426a9130(FixedString_1426a9130&&);
    ~FixedString_1426a9130();
};

struct FixedString_1426a90a0 {
    uint64_t align;
    uint8_t data[0x40];
    FixedString_1426a90a0(FixedString_1426a90a0&&);
    ~FixedString_1426a90a0();
};

namespace bnet {
namespace _impl {
template <typename T>
class StdAllocator {};

namespace _detail {
template <typename CharT, int Capacity, int A, int B, typename Alloc>
class FixedString {
public:
    uint64_t align;
    uint8_t data[0x18 + Capacity];
    FixedString(FixedString&&);
    ~FixedString();
};
} // namespace _detail
} // namespace _impl
} // namespace bnet

// src: reasoned name 0x1426db120
struct _FUN_1426db120 {
    uint32_t m_unk00;
    FixedString_1426a9130 m_str08;
    bnet::_impl::_detail::FixedString<char, 32, 1, 1, bnet::_impl::StdAllocator<char> > m_str70;
    FixedString_1426a90a0 m_strB0;
    uint64_t m_unkF8;
    uint64_t m_unk100;
    uint8_t m_unk108;
    uint64_t m_unk110;
    uint64_t m_unk118;
    uint64_t m_unk120;

    _FUN_1426db120(
        uint32_t a1,
        FixedString_1426a9130&& a2,
        bnet::_impl::_detail::FixedString<char, 32, 1, 1, bnet::_impl::StdAllocator<char> >&& a3,
        FixedString_1426a90a0&& a4);
};

_FUN_1426db120::_FUN_1426db120(
    uint32_t a1,
    FixedString_1426a9130&& a2,
    bnet::_impl::_detail::FixedString<char, 32, 1, 1, bnet::_impl::StdAllocator<char> >&& a3,
    FixedString_1426a90a0&& a4)
    : m_unk00(a1)
    , m_str08(static_cast<FixedString_1426a9130&&>(a2))
    , m_str70(static_cast<bnet::_impl::_detail::FixedString<char, 32, 1, 1, bnet::_impl::StdAllocator<char> >&&>(a3))
    , m_strB0(static_cast<FixedString_1426a90a0&&>(a4))
    , m_unkF8(0)
    , m_unk100(0)
    , m_unk108(0)
    , m_unk110(0)
    , m_unk118(0)
    , m_unk120(0)
{
}
}   // namespace f4m_1426db120

// @f4 0x1426db1b0
namespace f4m_1426db1b0 {
// A record's move constructor: three strings moved through their (out-of-line) base move constructors, two owned
// buffers handed over, the rest copied. bnet's strings are thin derived types whose inline move constructor forwards
// to the base; that forwarding is what makes cl set up the destination before the source.
// src: reasoned names (Record_1426db1b0, Moved_1426db1b0, Buffer_1426db1b0); the string move constructors are from
// the shared map.
namespace bnet { namespace _impl { template <class T> class StdAllocator { };
namespace _detail { template <class C, int N, int A, int B, class Alloc> class FixedString {
public: FixedString(FixedString&& other); ~FixedString(); __int64 data[0x40 / 8]; }; }
template <int N, int A, int B, class Alloc> class FixedString : public _detail::FixedString<char, N, A, B, Alloc> {
public: FixedString(FixedString&& other) : _detail::FixedString<char, N, A, B, Alloc>(static_cast<_detail::FixedString<char, N, A, B, Alloc>&&>(other)) {} };
} }
struct FixedString_1426a9130 { __int64 data[0x68 / 8]; FixedString_1426a9130(FixedString_1426a9130&& other); ~FixedString_1426a9130(); };
struct FixedString_1426a90a0 { __int64 data[0x48 / 8]; FixedString_1426a90a0(FixedString_1426a90a0&& other); ~FixedString_1426a90a0(); };
struct Buffer_1426db1b0 { void* begin; void* end;
  Buffer_1426db1b0(Buffer_1426db1b0&& other) : begin(other.begin), end(other.end) { other.begin = 0; other.end = 0; } };
// A string type that moves through its base's move constructor.
template <class Base> struct Moved_1426db1b0 : Base {
  Moved_1426db1b0(Moved_1426db1b0&& other) : Base(static_cast<Base&&>(other)) {} };
template <class T> inline T&& move_1426db1b0(T& v) { return static_cast<T&&>(v); }
struct Record_1426db1b0 {
  int id;
  Moved_1426db1b0<FixedString_1426a9130> name;
  bnet::_impl::FixedString<32, 1, 1, bnet::_impl::StdAllocator<char> > tag;
  Moved_1426db1b0<FixedString_1426a90a0> path;
  Buffer_1426db1b0 first;
  bool flag;
  Buffer_1426db1b0 second;
  __int64 extra;
  Record_1426db1b0(Record_1426db1b0&& other);
};
Record_1426db1b0::Record_1426db1b0(Record_1426db1b0&& other)
  : id(other.id), name(move_1426db1b0(other.name)), tag(move_1426db1b0(other.tag)), path(move_1426db1b0(other.path)),
    first(move_1426db1b0(other.first)), flag(other.flag), second(move_1426db1b0(other.second)), extra(other.extra)
{
}
}   // namespace f4m_1426db1b0

// @f4 0x1426db280
namespace f4m_1426db280 {
namespace std {
    __declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char*);
}

struct Elem_1426db280 {
    uint8_t raw[0x128];
};

struct DynArray_1426db280;
extern void FUN_1426db7c0(DynArray_1426db280* self, size_t count);
extern void FUN_1426dbb80(DynArray_1426db280* self, const Elem_1426db280& val);
extern void FUN_142652be0(Elem_1426db280* elem);

struct DynArray_1426db280 {
    Elem_1426db280* m_first;
    Elem_1426db280* m_last;
    Elem_1426db280* m_end;
    size_t m_inlineSize;
    Elem_1426db280 m_inlineBuf[1];

    // src: reasoned name (migrate inline element buffer to dynamic vector storage)
    void MigrateToDynamic(size_t newCap);
};

void DynArray_1426db280::MigrateToDynamic(size_t newCap) {
    if (static_cast<size_t>(m_end - m_first) < newCap) {
        if (newCap > static_cast<size_t>(0xdd67c8a60dd67cULL)) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_1426db7c0(this, newCap);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        FUN_1426dbb80(this, m_inlineBuf[i]);
    }
    for (size_t i = 0; i < m_inlineSize; ++i) {
        FUN_142652be0(&m_inlineBuf[i]);
    }
}
}   // namespace f4m_1426db280

// @f4 0x1426db730
namespace f4m_1426db730 {
size_t FUN_1426db730(const uint8_t* const* vec, size_t count)
{
    size_t cap = static_cast<size_t>((vec[2] - vec[0]) / 296);
    const size_t maxSize = 0xdd67c8a60dd67cULL;
    if (maxSize - cap / 2 < cap) {
        cap = 0;
    } else {
        cap += cap / 2;
    }
    if (cap < count) {
        cap = count;
    }
    return cap;
}
}   // namespace f4m_1426db730

// @f4 0x1426db790
namespace f4m_1426db790 {
struct Obj {
    unsigned __int64 m_start;
    unsigned __int64 m_end;
};
bool FUN_1426db790(Obj* self, unsigned __int64 v) { bool a = v < self->m_end; bool b = self->m_start <= v; return a && b; }
}   // namespace f4m_1426db790

// @f4 0x1426db7b0
namespace f4m_1426db7b0 {
// Does nothing (an empty override or callback).
void FUN_1426db7b0()
{
}
}   // namespace f4m_1426db7b0

// @f4 0x1426db7c0
namespace f4m_1426db7c0 {
// FUN_1426db7c0: reserve-like operation on a three-pointer vector.
// src: reasoned from staging obj f4blk_1426d0000_o2.cpp (bnet::HttpRequestSlot vector reserve).
extern "C" {
    extern void* (*DAT_1465a34b8)(unsigned long long);
    extern void (*DAT_1465a34c0)(void*);
}

namespace bnet { namespace _impl {
class HttpRequestSlot {
public:
    HttpRequestSlot(HttpRequestSlot&&);
    ~HttpRequestSlot();
    char pad[0x128];
};
}}

namespace FUN_1426daf70 {
template <class T> class StdAllocator : public std::allocator<T> {
public:
    StdAllocator() throw() {}
};
}

struct Vec { char* m0; char* m1; char* m2; };
typedef bnet::_impl::HttpRequestSlot Elem;
typedef FUN_1426daf70::StdAllocator<Elem> ElemAlloc;
typedef std::_Wrap_alloc<ElemAlloc> ElemWrap;

extern template Elem* std::_Uninit_move<Elem*, Elem*, ElemAlloc, Elem>(
    Elem*, Elem*, Elem*, ElemWrap&, Elem*, std::_Nonscalar_ptr_iterator_tag);

template <class OutIt, class Alloc>
OutIt MoveRange(Elem* first, Elem* last, OutIt dst, Alloc& al, Elem* end, std::_Nonscalar_ptr_iterator_tag tag)
{
    return std::_Uninit_move(first, last, dst, al, end, tag);
}

void FUN_1426db7c0(Vec* v, long long count)
{
    long long bytes = count * 0x128;
    char* p = (char*)DAT_1465a34b8(bytes);
    std::_Nonscalar_ptr_iterator_tag tag;
    ElemWrap al;
    try {
        MoveRange((Elem*)v->m0, (Elem*)v->m1, (Elem*)p, al, (Elem*)0, tag);
    } catch (...) {
        DAT_1465a34c0(p);
        throw;
    }
    char* last = v->m1;
    char* first = v->m0;
    long long n = (last - first) / 0x128;
    if (first) {
        if (first != last) {
            Elem* cur = (Elem*)first;
            Elem* end = (Elem*)last;
            do {
                if (cur) cur->~HttpRequestSlot();
                ++cur;
            } while (cur != end);
        }
        DAT_1465a34c0(v->m0);
    }
    v->m2 = (char*)(count * 0x128 + (size_t)p);
    v->m1 = (char*)(p + n * 0x128);
    v->m0 = p;
}

template Elem* MoveRange<Elem*, ElemWrap>(Elem*, Elem*, Elem*, ElemWrap&, Elem*, std::_Nonscalar_ptr_iterator_tag);
}   // namespace f4m_1426db7c0

// @f4 0x1426db8b0
namespace f4m_1426db8b0 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element_1426dbca0 {
    char data[0x128];
};
struct Vector_1426dbca0 {
    Element_1426dbca0* first;
    Element_1426dbca0* last;
    Element_1426dbca0* end;
};
size_t FUN_1426db730(Vector_1426dbca0* vector, size_t count);
void FUN_1426db7c0(Vector_1426dbca0* vector, size_t capacity);

// Makes room for count more 0x128-byte elements (growth from FUN_1426db730, reallocation by FUN_1426db7c0).
void FUN_1426db8b0(Vector_1426dbca0* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->last) < count) {
        size_t size = vector->last - vector->first;
        if (0xDD67C8A60DD67C - size < count) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_1426db7c0(vector, FUN_1426db730(vector, size + count));
    }
}
}   // namespace f4m_1426db8b0

// @f4 0x1426db980
namespace f4m_1426db980 {
// FUN_1426db980: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void FUN_1426db980()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace f4m_1426db980

// @f4 0x1426dba50
namespace f4m_1426dba50 {
void FUN_1426db1b0(void* self, void* arg);

class T
{
public:
    T(void* arg, T* target)
    {
        if (target)
            FUN_1426db1b0(this, arg);
    }
};

// src: PC_PDB_2019 0x1426dba50
void FUN_1426dba50(void* self, T* dst, void* arg)
{
    new (dst) T(arg, dst);
}
}   // namespace f4m_1426dba50

// @f4 0x1426dbac0
namespace f4m_1426dbac0 {
struct Item_1426dbb80;
void FUN_1426db1b0(Item_1426dbb80* dest, const Item_1426dbb80* src);
struct Item_1426dbb80 {
    unsigned __int64 storage[37];
    Item_1426dbb80(const Item_1426dbb80& src) {
        FUN_1426db1b0(this, &src);
    }
};
class Vec_1426dbb80 {
public:
    void push_back(const Item_1426dbb80& item);
    Item_1426dbb80* first;
    Item_1426dbb80* last;
    Item_1426dbb80* limit;
};
template<class T> static void ConstructAt(T* dest, const T& item) { new (dest) T(item); }
class DynArray_1426db280 {
public:
    void MigrateToDynamic(size_t required);
    void FUN_1426dbac0(const Item_1426dbb80& item);
private:
    Vec_1426dbb80 dynamic;
    size_t count;
    std::aligned_storage<sizeof(Item_1426dbb80), __alignof(Item_1426dbb80)>::type slots[5];
};

void DynArray_1426db280::FUN_1426dbac0(const Item_1426dbb80& item)
{
    if (dynamic.first != dynamic.last) {
        dynamic.push_back(item);
        count = dynamic.last - dynamic.first;
    } else {
        size_t required = count + 1;
        if (required > 5) {
            MigrateToDynamic(required);
            dynamic.push_back(item);
            count = dynamic.last - dynamic.first;
        } else {
            ConstructAt(reinterpret_cast<Item_1426dbb80*>(&slots[required - 1]), item);
            ++count;
        }
    }
}
}   // namespace f4m_1426dbac0

// @f4 0x1426dbb80
namespace f4m_1426dbb80 {
// src: PDB 1.10.155

struct Item_1426dbb80;
void FUN_1426db1b0(Item_1426dbb80* dst, const Item_1426dbb80* src);
void FUN_1426db8b0(void* self, size_t count);

struct Item_1426dbb80 {
    uint8_t unk00[0x128];
    Item_1426dbb80(const Item_1426dbb80& o) { FUN_1426db1b0(this, &o); }
};

struct Vec_1426dbb80 {
    Item_1426dbb80* _Myfirst;
    Item_1426dbb80* _Mylast;
    Item_1426dbb80* _Myend;

    void construct(Item_1426dbb80* _Ptr, const Item_1426dbb80& _Val) {
        void* _Vptr = _Ptr;
        ::new (_Vptr) Item_1426dbb80(_Val);
    }
    void push_back(const Item_1426dbb80& _Val);
};

void Vec_1426dbb80::push_back(const Item_1426dbb80& _Val)
{
    if (&_Val < _Mylast && _Myfirst <= &_Val) {
        size_t _Idx = &_Val - _Myfirst;
        if (_Mylast == _Myend) {
            FUN_1426db8b0(this, 1);
        }
        const Item_1426dbb80& _Ref = _Myfirst[_Idx];
        construct(_Mylast, _Ref);
    } else {
        if (_Mylast == _Myend) {
            FUN_1426db8b0(this, 1);
        }
        construct(_Mylast, _Val);
    }
    ++_Mylast;
}
}   // namespace f4m_1426dbb80

// @f4 0x1426dbca0
namespace f4m_1426dbca0 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Element_1426dbca0 {
    char data[0x128];
};
struct Vector_1426dbca0 {
    Element_1426dbca0* first;
    Element_1426dbca0* last;
    Element_1426dbca0* end;
};
void FUN_1426db7c0(Vector_1426dbca0* vector, size_t count);

// Reserves room for count 0x128-byte elements.
void FUN_1426dbca0(Vector_1426dbca0* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->first) < count) {
        if (count > 0xDD67C8A60DD67C) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_1426db7c0(vector, count);
    }
}
}   // namespace f4m_1426dbca0

// @f4 0x1426dbd40
namespace f4m_1426dbd40 {
struct TextSpan {
    char* data;
    size_t size;
};

char FUN_14260e980(char value);
void FUN_1426bf740(void* output, const char* bytes, unsigned int count);
size_t FUN_1426dbfc0(char* position, unsigned int length, void* output);

// Walks a character span, handling backslash escape sequences into an output buffer.
void FUN_1426dbd40(TextSpan* text, void* output)
{
    bool escaped = false;
    char* current = text->data;
    char* end = current + text->size;
    for (; current != end; ++current) {
        char value;
        if (escaped) {
            if (*current == 'u') {
                current = current - 2 + FUN_1426dbfc0(current - 1, 6, output);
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
        FUN_1426bf740(output, &value, 1);
    }
}
}   // namespace f4m_1426dbd40

// @f4 0x1426dbdf0
namespace f4m_1426dbdf0 {
struct BNetOwnedObject
{
    virtual void* Destroy(unsigned int flags) = 0;
};

void FUN_1426dbe70(BNetOwnedObject* object);

typedef std::unique_ptr<BNetOwnedObject, void (*)(BNetOwnedObject*)> BNetOwnedObjectPtr;

// src: reasoned name (bnet object pointer wrapped with its delete function)
BNetOwnedObjectPtr MakeBNetUniquePtr_1426dbdf0(BNetOwnedObject* object)
{
    return BNetOwnedObjectPtr(object, FUN_1426dbe70);
}
}   // namespace f4m_1426dbdf0

// @f4 0x1426dbe30
namespace f4m_1426dbe30 {
extern "C" void* DAT_1465a34c0;

struct FUN_1426c3c30_Struct {
    void* unk00;
    void* unk08;
    void* unk10;
};

extern "C" void FUN_1426dbe30(FUN_1426c3c30_Struct* self)
{
    if (self == nullptr) {
        return;
    }
    void* p = self->unk00;
    if (p != nullptr) {
        reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(p);
        self->unk00 = nullptr;
        self->unk08 = nullptr;
        self->unk10 = nullptr;
    }
    reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(self);
}
}   // namespace f4m_1426dbe30

// @f4 0x1426dbe70
namespace f4m_1426dbe70 {
extern "C" void* DAT_1465a34c0;

struct FUN_1426c3c30_Struct {
    void* unk00;
    void* unk08;
    void* unk10;
};

extern "C" void FUN_1426dbe70(FUN_1426c3c30_Struct* self)
{
    if (self == nullptr) {
        return;
    }
    void* p = self->unk00;
    if (p != nullptr) {
        reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(p);
        self->unk00 = nullptr;
        self->unk08 = nullptr;
        self->unk10 = nullptr;
    }
    reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(self);
}
}   // namespace f4m_1426dbe70

// @f4 0x1426dbeb0
namespace f4m_1426dbeb0 {
extern void* (*DAT_1465a34b8)(size_t);
struct FixedString_1426dc1d0 { FixedString_1426dc1d0(FixedString_1426dc1d0&&); };
struct StringOwner { FixedString_1426dc1d0 value; StringOwner(StringOwner&& other):value(static_cast<FixedString_1426dc1d0&&>(other.value)){} };
StringOwner* FUN_1426dbeb0(StringOwner&& parameter) { return new(DAT_1465a34b8(0x728)) StringOwner(static_cast<StringOwner&&>(parameter)); }
}   // namespace f4m_1426dbeb0

// @f4 0x1426dbf10
namespace f4m_1426dbf10 {
struct ExchangeState
{
    unsigned char pad00[0x10];
    uint8_t flag10;
    unsigned char pad11[0x07];
    void* value18;
    void* value20;
};

struct ExchangeOther
{
    void* value00;
    void* deleter08;
};

// src: reasoned name (no PDB entry for 0x1426dbf10)
void FUN_1426dbf10(ExchangeState* state, ExchangeOther* other)
{
    state->flag10 = 1;

    void* temp20;
    temp20 = (&other->deleter08)[0];
    void* __restrict old20 = (&state->value20)[0];
    (&state->value20)[0] = temp20;
    (&other->deleter08)[0] = old20;

    void* __restrict old18;
    old18 = (&state->value18)[0];
    auto t1 = other->value00;
    (&state->value18)[0] = (t1);
    void* deleter;
    deleter = (&other->deleter08)[0];
    (&other->value00)[0] = old18;

    if (deleter)
        reinterpret_cast<void (*)(void*)>(deleter)(old18);

    other->value00 = nullptr;
}
}   // namespace f4m_1426dbf10

// @f4 0x1426dbf60
namespace f4m_1426dbf60 {
namespace bnet {

class BaseTarget_1426dbf60 {};
class DerivedSource_1426dbf60 : public BaseTarget_1426dbf60 {};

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
bnet::UniquePtr<bnet::BaseTarget_1426dbf60> FUN_1426dbf60(
    bnet::UniquePtr<bnet::DerivedSource_1426dbf60>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_1426dbf60*))
{
    bnet::UniquePtr<bnet::DerivedSource_1426dbf60> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_1426dbf60>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_1426dbf60>(static_cast<bnet::BaseTarget_1426dbf60*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_1426dbf60

// @f4 0x1426dbf90
namespace f4m_1426dbf90 {
struct Request1426dbf90;
// The completion callback.
void FUN_1425fbb30(void* result);
// Base constructor: (request, name, callback, context, flags).
void FUN_1426dbf60(Request1426dbf90* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request1426dbf90 {
    Request1426dbf90* FUN_1426dbf90(void* name, void* unused, void* context);
};

// Constructor: the base request with FUN_1425fbb30 as its callback.
Request1426dbf90* Request1426dbf90::FUN_1426dbf90(void* name, void* unused, void* context)
{
    FUN_1426dbf60(this, name, FUN_1425fbb30, context, 0);
    return this;
}
}   // namespace f4m_1426dbf90

// @f4 0x1426dbfc0
namespace f4m_1426dbfc0 {
// bnet::_impl::StringUtil::UTF16toUTF8<bnet::_impl::FixedString<128,1,1,StdAllocator<char> > >
// src: PDB 1.10.155 0x1426dbfc0

struct FixedString128;

// bnet::_impl::StringUtil::ConvertUTF16toUTF8Code  // src: PDB 1.10.155 0x14259b7f0
extern "C" unsigned short FUN_14259b7f0(const char* pHex);
// bnet::_impl::_detail::FixedString<char,128,1,1,StdAllocator<char> >::Append
// src: PC_PDB_2019 0x142594e60
extern "C" void FUN_1426bf740(FixedString128* str, const char* pSrc, size_t count);

extern "C" size_t FUN_1426dbfc0(const char* const pSrc, size_t length, FixedString128* out)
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
                FUN_1426bf740(out, buffer, 1);
            } else if (usCode < 0x0800) {
                char buffer[3];
                buffer[0] = (char)(0xC0 | (usCode >> 6));
                buffer[1] = (char)(0x80 | (usCode & 0x3F));
                buffer[2] = 0;
                FUN_1426bf740(out, buffer, 2);
            } else if (usCode < 0xD800 || usCode >= 0xE000) {
                char buffer[4];
                buffer[0] = (char)(0xE0 | (usCode >> 12));
                buffer[1] = (char)(0x80 | ((usCode >> 6) & 0x3F));
                buffer[2] = (char)(0x80 | (usCode & 0x3F));
                buffer[3] = 0;
                FUN_1426bf740(out, buffer, 3);
            }

            p = pHex + 3;
        } else {
            FUN_1426bf740(out, p, 1);
        }
    }

    return (size_t)(pEnd - pSrc);
}
}   // namespace f4m_1426dbfc0
