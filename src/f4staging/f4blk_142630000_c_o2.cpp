// src/f4staging/f4blk_142630000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdexcept>
#include <vector>
#include <new>
#include <type_traits>
#include <utility>
#include <memory>
#include <stdint.h>

// @f4 0x14263c080
namespace f4m_14263c080 {
void FUN_14263c080(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}
}   // namespace f4m_14263c080

// @f4 0x14263c090
namespace f4m_14263c090 {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void FUN_1425fc200(void*);

void FUN_14263c090(Object* apArg1)
{
    FUN_1425fc200(&apArg1->m30);
}
}   // namespace f4m_14263c090

// @f4 0x14263c0a0
namespace f4m_14263c0a0 {
struct Elem { uint64_t a, b, c, d, e, f; };
struct Vec {
    Elem* first;
    Elem* last;
    Elem* endCap;
    size_t FUN_14263c0a0(size_t count) const;
};
size_t Vec::FUN_14263c0a0(size_t count) const {
    size_t cap = (size_t)(endCap - first);
    size_t maxSz = 0x555555555555555ULL;
    cap = (maxSz - (cap >> 1) < cap) ? 0 : (cap + (cap >> 1));
    if (cap < count) {
        cap = count;
    }
    return cap;
}
}   // namespace f4m_14263c0a0

// @f4 0x14263c100
namespace f4m_14263c100 {
struct Obj {
    unsigned __int64 m_start;
    unsigned __int64 m_end;
};
bool FUN_14263c100(Obj* self, unsigned __int64 v) { bool a = v < self->m_end; bool b = self->m_start <= v; return a && b; }
}   // namespace f4m_14263c100

// @f4 0x14263c120
namespace f4m_14263c120 {
// Does nothing (an empty override or callback).
void FUN_14263c120()
{
}
}   // namespace f4m_14263c120

// @f4 0x14263c130
namespace f4m_14263c130 {
extern void* (*DAT_1465a34b8)(size_t);
extern void (*DAT_1465a34c0)(void*);

struct SmallString {
    char* first;
    char* last;
    char* limit;
    size_t length;
    char local[10];
    ~SmallString() {
        if (first) {
            DAT_1465a34c0(first);
            first = nullptr;
            last = nullptr;
            limit = nullptr;
        }
    }
};
static_assert(sizeof(SmallString) == 48, "fixed string stride");
struct StringAllocator {};
struct MoveTag {};
SmallString* FUN_14263af20(SmallString* first, SmallString* last,
    SmallString* destination, StringAllocator& alloc, SmallString*, MoveTag);

inline SmallString* MoveRange(SmallString* begin, SmallString* end, SmallString* out) {
    StringAllocator alloc;
    MoveTag tag;
    return FUN_14263af20(begin,end,out,alloc,nullptr,tag);
}
struct FixedStringVector {
    SmallString* first;
    SmallString* last;
    SmallString* limit;
    void FUN_14263c130(size_t count);
};
// src: the move helper calls the bound bnet fixed string constructor for ten inline characters.
void FixedStringVector::FUN_14263c130(size_t count) {
    typedef SmallString String;
    String* replacement = static_cast<String*>(DAT_1465a34b8(count * sizeof(String)));
    try {
        MoveRange(first,last,replacement);
    } catch (...) {
        DAT_1465a34c0(replacement);
        throw;
    }
    size_t previousSize = last - first;
    if (first) {
        String* stop = last;
        for (String* item = first; item != stop; ++item)
            if (item) item->~String();
        DAT_1465a34c0(first);
    }
    limit = replacement + count;
    last = replacement + previousSize;
    first = replacement;
}
}   // namespace f4m_14263c130

// @f4 0x14263c240
namespace f4m_14263c240 {
// std::vector<bnet::_impl::FixedString<10,1,1,bnet::_impl::StdAllocator<char>>,bnet::_impl::StdAllocator<bnet::_impl::FixedString<10,1,1,bnet::_impl::StdAllocator<char>>>>::_Reserve(unsigned___int64)  // src: modding community (Buffout 4 PDB)
struct bnet_impl_FixedString_10_1_1_bnet_impl_StdAllocator_char_bnet_impl_StdAllocator_bnet_impl_FixedString_10_1_1_bnet_impl_StdAllocator_char_Vector {
    // bnet::_impl::FixedString<10,1,1,bnet::_impl::StdAllocator<char>>,bnet::_impl::StdAllocator<bnet::_impl::FixedString<10,1,1,bnet::_impl::StdAllocator<char>>>: 48 bytes (from max_size()).  src: modding community (Buffout 4 PDB)
    struct Item {
        uint8_t bytes[48];
    };

    size_t size() const { return _Mylast - _Myfirst; }
    size_t max_size() const { return (size_t)-1 / sizeof(Item); }
    size_t _Unused_capacity() const { return _Myend - _Mylast; }
    size_t capacity() const { return _Myend - _Myfirst; }

    void _Reserve(size_t count);
    // std::vector::_Grow_to  // src: modding community (Buffout 4 PDB)
    size_t FUN_14263c0a0(size_t count) const;
    // std::vector::_Reallocate  // src: modding community (Buffout 4 PDB)
    void FUN_14263c130(size_t count);

    Item* _Myfirst;
    Item* _Mylast;
    Item* _Myend;
};

// Makes room for count more elements, growing the block exponentially.  src: modding community (Buffout 4 PDB)
void bnet_impl_FixedString_10_1_1_bnet_impl_StdAllocator_char_bnet_impl_StdAllocator_bnet_impl_FixedString_10_1_1_bnet_impl_StdAllocator_char_Vector::_Reserve(size_t count)
{
    if (_Unused_capacity() < count) {
        if (max_size() - size() < count)
            std::_Xlength_error("vector<T> too long");
        FUN_14263c130(FUN_14263c0a0(size() + count));
    }
}
}   // namespace f4m_14263c240

// @f4 0x14263c310
namespace f4m_14263c310 {
// FUN_14263c310: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void FUN_14263c310()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace f4m_14263c310

// @f4 0x14263c3e0
namespace f4m_14263c3e0 {
// src: PC_PDB_2019 0x14263c3e0 (a std allocator construct<T> instantiation that copy-constructs in place; the PDB gives each one's exact name)
void FUN_14262bc20(void *destination, const void *source);

struct Element {
    char storage[1];
    Element(const Element &other) { FUN_14262bc20(this, &other); }
};

void FUN_14263c3e0(void *allocator, Element *where, const Element &value)
{
    (void)allocator;
    ::new (static_cast<void *>(where)) Element(value);
}
}   // namespace f4m_14263c3e0

// @f4 0x14263c4d0
namespace f4m_14263c4d0 {
namespace bnet { namespace _impl {
template<class T> class StdAllocator;
namespace _detail {
template<class C, size_t N, bool Grow, bool Terminate, class Alloc>
class FixedString {
public:
    C* first;
    C* last;
    C* limit;
    size_t size;
    C local[N];
    FixedString(FixedString&& source);
};
}
template<size_t N, bool Grow, bool Terminate, class Alloc>
class FixedString : public _detail::FixedString<char,N,Grow,Terminate,Alloc> {
    typedef _detail::FixedString<char,N,Grow,Terminate,Alloc> Base;
public:
    FixedString(FixedString&& other) : Base(std::move(other)) {}
};
}}
typedef bnet::_impl::FixedString<10,true,true,bnet::_impl::StdAllocator<char> > Element;

template<class T> static void ConstructAt(T* destination, Element&& item) {
    new (destination) T(std::move(item));
}
class DynamicStrings {
public:
    void FUN_14263c590(Element&& item);
    Element* first;
    Element* last;
    Element* limit;
};
class DynArray_14263bd30 {
public:
    void MigrateToDynamic(size_t capacity);
    void push_back(Element&& item);
private:
    DynamicStrings dynamic;
    size_t count;
    std::aligned_storage<sizeof(Element), __alignof(Element)>::type slots[16];
};
// src: the dynamic-vector append and element constructor bound by this packet's symbol map.
void DynArray_14263bd30::push_back(Element&& item)
{
    if (dynamic.first != dynamic.last) {
        dynamic.FUN_14263c590(std::move(item));
        count = dynamic.last - dynamic.first;
    } else {
        size_t required = count + 1;
        if (required > 16) {
            MigrateToDynamic(required);
            dynamic.FUN_14263c590(std::move(item));
            count = dynamic.last - dynamic.first;
        } else {
            ConstructAt(reinterpret_cast<Element*>(&slots[required - 1]), std::move(item));
            ++count;
        }
    }
}
}   // namespace f4m_14263c4d0

// @f4 0x14263c590
namespace f4m_14263c590 {
namespace bnet { namespace _impl {
template<class T> class StdAllocator;
namespace _detail {
template<class C, size_t N, bool Grow, bool Terminate, class Alloc>
class FixedString {
public:
    C* first;
    C* last;
    C* limit;
    size_t size;
    C local[N];
    FixedString(FixedString&& source);
};
}
template<size_t N, bool Grow, bool Terminate, class Alloc>
class FixedString : public _detail::FixedString<char,N,Grow,Terminate,Alloc> {
    typedef _detail::FixedString<char,N,Grow,Terminate,Alloc> Base;
public:
    FixedString(FixedString&& other) : Base(std::move(other)) {}
};
}}
typedef bnet::_impl::FixedString<10,true,true,bnet::_impl::StdAllocator<char> > Element;
class bnet_impl_FixedString_10_1_1_bnet_impl_StdAllocator_char_bnet_impl_StdAllocator_bnet_impl_FixedString_10_1_1_bnet_impl_StdAllocator_char_Vector {
public:
    Element* first;
    Element* last;
    Element* limit;

    void _Reserve(size_t extra);
    void push_back(Element&& entry);
};

// src: vector storage, reserve call, alias handling and placement construction verified against the target.
void bnet_impl_FixedString_10_1_1_bnet_impl_StdAllocator_char_bnet_impl_StdAllocator_bnet_impl_FixedString_10_1_1_bnet_impl_StdAllocator_char_Vector::push_back(Element&& entry)
{
    std::allocator<Element> allocator;
    if (&entry < last && first <= &entry) {
        size_t index = &entry - first;
        if (last == limit)
            _Reserve(1);
        std::allocator_traits<std::allocator<Element> >::construct(allocator, last, std::move(first[index]));
    } else {
        if (last == limit)
            _Reserve(1);
        std::allocator_traits<std::allocator<Element> >::construct(allocator, last, std::move(entry));
    }
    ++last;
}
}   // namespace f4m_14263c590

// @f4 0x14263c660
namespace f4m_14263c660 {
struct _14263c660_Item {
    uint8_t data[0x30];
};

extern "C" void __fastcall FUN_14263c130(void* v, size_t n);


struct _14263c660_Vec {
    _14263c660_Item* first;
    _14263c660_Item* last;
    _14263c660_Item* end;

    // src: reasoned name
    void Reserve_14263c660(size_t n);
};


// Reserves capacity for at least n elements if below current capacity.
void _14263c660_Vec::Reserve_14263c660(size_t n) {
    if (static_cast<size_t>(end - first) < n) {
        if (n > 0x555555555555555ull) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_14263c130(this, n);
    }
}
}   // namespace f4m_14263c660

// @f4 0x14263c6c0
namespace f4m_14263c6c0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_14263c6c0(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_14263c6c0

// @f4 0x14263cb10
namespace f4m_14263cb10 {
extern "C" {
    extern void* DAT_143054948;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_14263cb10 {
    ~Member_14263cb10() {
        FUN_14260c2a0(this);
    }
};

struct Base_14263cb10 {
    void* vftable;
    ~Base_14263cb10() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_14263cb10 : public Base_14263cb10 {
    char unk08[0x215d0];
    Member_14263cb10 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_14263cb10();
};

// src: PDB 1.10.155
HttpRequest_14263cb10::~HttpRequest_14263cb10() {
    vftable = &DAT_143054948;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_14263cb10

// @f4 0x14263cb70
namespace f4m_14263cb70 {
extern "C" {
    extern void* DAT_143054948;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_14263cb70 {
    ~Member_14263cb70() {
        FUN_14260c2a0(this);
    }
};

struct Base_14263cb70 {
    void* vftable;
    ~Base_14263cb70() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_14263cb70 : public Base_14263cb70 {
    char unk08[0x215d0];
    Member_14263cb70 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_14263cb70() {
        vftable = &DAT_143054948;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_14263cb70(HttpRequest_14263cb70* p, unsigned int flags) {
    p->~HttpRequest_14263cb70();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_14263cb70

// @f4 0x14263cdf0
namespace f4m_14263cdf0 {
// Builds the featured-content URL for the given path: starts from the path,
// then appends the product, the platform (the requested browse platform when
// set, the current platform otherwise) and the two Creation Club flags as
// query parameters.

namespace bnet
{
    enum Platform
    {
        PlatformUnknown
    };

    const char* PlatformEnumToString(Platform platform);
}

class FUN_14260c320
{
public:
    FUN_14260c320(const char* path) { FUN_142684270(path); }
    ~FUN_14260c320();

    void FUN_142684270(const char* path); // FUN_14260c320 constructor (src: PDB 1.10.155)
    void FUN_1426848d0(const char* key, const char* value); // AppendQuery (src: PDB 1.10.155)

private:
    char m_url[0xfc0];
    bool m_queryStarted;
    char m_querySeparator;
    uint8_t unknown0fc2[6];
};

class GlobalInfo
{
public:
    const char* FUN_14264bc40() const; // GetProduct (src: PDB 1.10.155)
};

struct OptionalPlatform
{
    bnet::Platform m_data;
    bool m_hasData;
};

// View of an OptionalPlatform whose data member refers to the original
// storage instead of copying the platform value.
struct OptionalPlatformRef
{
    const bnet::Platform& m_data;
    bool m_hasData;

    OptionalPlatformRef(const OptionalPlatform& other) : m_data(other.m_data), m_hasData(other.m_hasData) {}
};

struct FeaturedParams
{
    bool CreationClubMod;
    bool CreationClubStudioOwner;
    OptionalPlatform BrowsePlatform;
};

bnet::Platform FUN_1425de000(); // GetCurrentPlatform (src: PDB 1.10.155)

FUN_14260c320 FUN_14263cdf0(const GlobalInfo& info, const char* path, const FeaturedParams& params)
{
    FUN_14260c320 url(path);
    url.FUN_1426848d0("product", info.FUN_14264bc40());

    bnet::Platform platform = FUN_1425de000();
    OptionalPlatformRef browsePlatform = params.BrowsePlatform;
    if (browsePlatform.m_hasData)
        platform = browsePlatform.m_data;

    url.FUN_1426848d0("platform", bnet::PlatformEnumToString(platform));
    url.FUN_1426848d0("cc_mods", params.CreationClubMod ? "true" : "false");
    url.FUN_1426848d0("cc_studio_owner", params.CreationClubStudioOwner ? "true" : "false");
    return url;
}
}   // namespace f4m_14263cdf0

// @f4 0x14263ced0
namespace f4m_14263ced0 {
// bnet::Url, named after its destructor.
class FUN_14260c320;
typedef FUN_14260c320 Url;

void FUN_142684270(Url* url, const char* text);
void FUN_1426848d0(Url* url, const char* key, const char* value);
extern const char DAT_143054e28[];
extern const char DAT_1430567e8[];

class FUN_14260c320
{
public:
    FUN_14260c320(const char* text) { FUN_142684270(this, text); }
    ~FUN_14260c320();

    char* first;
    char* last;
    char* limit;
    uint64_t length;
    char local[4000];
    char delimiters[2];
};

namespace bnet
{
enum Platform : int;
const char* PlatformEnumToString(Platform platform);
}

namespace bnet
{
class GlobalInfo;
}

const char* FUN_14264bc40(const bnet::GlobalInfo& info);

namespace bnet
{
// The original function is local to its source file; this namespace stands in for that file.
namespace ProductPlatformFile
{
// src: PDB 1.10.155 0x14263ced0
Url BuildUrl(const GlobalInfo& info, const char* basePath, Platform platform)
{
    Url url(basePath);
    FUN_1426848d0(&url, DAT_143054e28, FUN_14264bc40(info));
    FUN_1426848d0(&url, DAT_1430567e8, PlatformEnumToString(platform));
    return url;
}
}
}
}   // namespace f4m_14263ced0

// @f4 0x14263cf80
namespace f4m_14263cf80 {
// The heap block of a small-buffer string: used once the text outgrows the inline buffer.
struct HeapBlock {
    HeapBlock() : first(0), last(0), end(0) {}
    ~HeapBlock();
    void clear() { last = first; }

    char* first;
    char* last;
    char* end;
};

// A string with a 500-byte inline buffer (the bnet memory logger's text buffer; name unknown).
class StringBuffer_FUN_14263cf80 {
public:
    StringBuffer_FUN_14263cf80(const StringBuffer_FUN_14263cf80& other);

    const char* data() const { return capacity() ? heap.first : inlineBuffer; }
    size_t capacity() const { return heap.end - heap.first; }
    void FUN_14263d5d0(const char* text, size_t length);   // append
    void Assign(const StringBuffer_FUN_14263cf80& o) { heap.clear(); size_t length = o.size; FUN_14263d5d0(o.data(), length); }

    HeapBlock heap;
    size_t size;
    char inlineBuffer[500];
};

StringBuffer_FUN_14263cf80::StringBuffer_FUN_14263cf80(const StringBuffer_FUN_14263cf80& other) : size(0)
{
    inlineBuffer[0] = 0;
    Assign(other);
}
}   // namespace f4m_14263cf80
