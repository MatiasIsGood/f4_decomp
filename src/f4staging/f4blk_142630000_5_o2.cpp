// src/f4staging/f4blk_142630000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <utility>
#include <vector>

// @f4 0x142635150
namespace f4m_142635150 {
class Object_142635150;
void FUN_1426356c0(Object_142635150* self, void* arg);

class Object_142635150
{
public:
    Object_142635150(void* arg) { FUN_1426356c0(this, arg); }
};

void FUN_142635150(void* unused0, void* unused1, Object_142635150* where, void* arg)
{
    ::new (where) Object_142635150(arg);
}
}   // namespace f4m_142635150

// @f4 0x142635190
namespace f4m_142635190 {
extern void (*DAT_1465a34c0)(void*);

template<class Char> struct DynamicCharacters {
    Char* first;
    Char* last;
    Char* limit;

    void Release() {
        if (first) {
            DAT_1465a34c0(first);
            first = nullptr;
            last = nullptr;
            limit = nullptr;
        }
    }
    DynamicCharacters& operator=(DynamicCharacters&& source) {
        if (this != &source) {
            Release();
            first = source.first;
            last = source.last;
            limit = source.limit;
            source.first = nullptr;
            source.last = nullptr;
            source.limit = nullptr;
        }
        return *this;
    }
};
namespace bnet { namespace _impl {
template<class T> class StdAllocator;
namespace _detail {
template<class Char, size_t N, bool Expand, bool Terminate, class Alloc>
class FixedString {
public:
    DynamicCharacters<Char> heap;
    size_t length;
    Char local[N];
    private:
    void Append(const Char*, size_t);
public:
    size_t Capacity() const { return heap.limit - heap.first; }
    const Char* Data() const { return Capacity() ? heap.first : local; }
    void Clear() {
        length = 0;
        local[0] = 0;
        heap.last = heap.first;
    }
    FixedString& operator=(FixedString&& source) {
        Clear();
        if (source.Capacity()) {
            heap = std::move(source.heap);
            length = source.length;
        } else {
            Append(source.Data(), source.length);
        }
        source.Clear();
        return *this;
    }
};
}}}
typedef bnet::_impl::_detail::FixedString<char, 128, true, true, bnet::_impl::StdAllocator<char> > String;
static_assert(sizeof(String) == 160, "fixed string stride");

// src: the bound append helper and the forward traversal of consecutive string objects.
String* FUN_142635190(String* first, String* last, String* destination)
{
    for (; first != last; ++first, ++destination)
        *destination = std::move(*first);
    return destination;
}
}   // namespace f4m_142635190

// @f4 0x1426353d0
namespace f4m_1426353d0 {
struct Tag
{
};
void FUN_142635470(void* apA, void* apB, void* apC, Tag* apD, void* apE, Tag aTag);

void FUN_1426353d0(void* apThis, void* apA, void* apB, void* apC)
{
	Tag kTag;
	FUN_142635470(apA, apB, apC, &kTag, 0, kTag);
}
}   // namespace f4m_1426353d0

// @f4 0x142635410
namespace f4m_142635410 {
extern "C" void FUN_14258af10(void*, void*);

struct Buffer_142635410
{
    void* first;
    void* last;
    void* end;
    Buffer_142635410() : first(0), last(0), end(0) {}
    ~Buffer_142635410();
};

struct String_142635410
{
    Buffer_142635410 buffer;
    void* extra;
    char flags;
    char storage[0x7f];
    String_142635410() : extra(0), flags(0) { buffer.last = buffer.first; }
};

struct Allocator_142635410
{
    void construct(String_142635410* p) { ::new ((void*)p) String_142635410(); }
    void destroy(String_142635410* p) { FUN_14258af10(this, p); }
};

void FUN_142635410(String_142635410* first, unsigned __int64 count, Allocator_142635410& allocator)
{
    String_142635410* next = first;
    try
    {
        for (; 0 < count; --count, ++first)
            allocator.construct(first);
    }
    catch (...)
    {
        for (; next != first; ++next)
            allocator.destroy(next);
        throw;
    }
}
}   // namespace f4m_142635410

// @f4 0x142635470
namespace f4m_142635470 {
// src: PDB 1.10.155

struct Elem_142635470 {
    uint8_t unk00[0xa0];
    __forceinline Elem_142635470(Elem_142635470& o);
    ~Elem_142635470();
};
void FUN_1426356c0(Elem_142635470* dst, Elem_142635470* src);
inline Elem_142635470::Elem_142635470(Elem_142635470& o) { FUN_1426356c0(this, &o); }

struct Alloc_142635470 {
    // src: rollback invokes the allocator with the element slot.
    void destroy_FUN_14258af10(Elem_142635470* p);
};

Elem_142635470* UninitMove_142635470(Elem_142635470* _First, Elem_142635470* _Last, Elem_142635470* _Dest, Alloc_142635470& _Al) {
    Elem_142635470* _Next = _Dest;
    try {
        for (; _First != _Last; ++_Dest, ++_First) {
            ::new (_Dest) Elem_142635470(*_First);
        }
    } catch (...) {
        for (; _Next != _Dest; ++_Next) {
            _Al.destroy_FUN_14258af10(_Next);
        }
        throw;
    }
    return _Dest;
}
}   // namespace f4m_142635470

// @f4 0x1426354e0
namespace f4m_1426354e0 {
struct Tag
{
};
void FUN_142635410(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void FUN_1426354e0(void* apA, void* apB, void* apC)
{
	Tag kTag;
	FUN_142635410(apA, apB, apC, 0, kTag);
}
}   // namespace f4m_1426354e0

// @f4 0x142635500
namespace f4m_142635500 {
// FUN_142635500: passes its four arguments on to FUN_142635470 with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag_142635500 {
};

void FUN_142635470(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag_142635500 a_tag);

void FUN_142635500(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag_142635500 tag;
    FUN_142635470(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace f4m_142635500

// @f4 0x142635570
namespace f4m_142635570 {
// src: PC_PDB_2019 0x142635570 (a std allocator construct<T> instantiation that copy-constructs in place; the PDB gives each one's exact name)
void FUN_1426356c0(void *destination, const void *source);

struct Element {
    char storage[1];
    Element(const Element &other) { FUN_1426356c0(this, &other); }
};

void FUN_142635570(void *allocator, Element *where, const Element &value)
{
    (void)allocator;
    ::new (static_cast<void *>(where)) Element(value);
}
}   // namespace f4m_142635570

// @f4 0x1426355a0
namespace f4m_1426355a0 {
// src: placeholder name FUN_1426355a0 (no PDB entry for this address)
// allocator_traits<...>::construct for a 64-character fixed string: move-construct in place.
void FUN_1426356c0(void *dst, void *src);

struct FixedString64 {
	FixedString64(FixedString64 &other) { FUN_1426356c0(this, &other); }
};

void FUN_1426355a0(void *allocator, FixedString64 *ptr, FixedString64 *value)
{
	::new (static_cast<void *>(ptr)) FixedString64(*value);
}
}   // namespace f4m_1426355a0

// @f4 0x142635630
namespace f4m_142635630 {
// bnet-style fixed string: std::vector storage + length + inline buffer (neutral stand-in names,
// same shape as the matched work/0x14269a960)
struct FUN_1425909b0
{
    FUN_1425909b0() : m_length(0)
    {
        m_buffer[0] = 0;
        m_data.clear();
    }
    ~FUN_1425909b0();

    std::vector<char> m_data;
    size_t m_length;
    char m_buffer[1];
};

typedef FUN_1425909b0 String_1426500f0;

class Object_1426500f0
{
public:
    String_1426500f0 FUN_142635630() const;
    void FUN_142634ca0(String_1426500f0& out) const;
};

String_1426500f0 Object_1426500f0::FUN_142635630() const
{
    String_1426500f0 result;
    FUN_142634ca0(result);
    return result;
}
}   // namespace f4m_142635630

// @f4 0x142635680
namespace f4m_142635680 {
struct Tag {};

void* FUN_142635280(void*, void*, void*);

void* FUN_142635680(void* a, void* b, void* c, Tag)
{
    if (a != b) {
        return FUN_142635280(a, b, c);
    }
    return c;
}
}   // namespace f4m_142635680

// @f4 0x1426356a0
namespace f4m_1426356a0 {
void FUN_1426356c0(void* apThis);

void* FUN_1426356a0(void* apThis)
{
	FUN_1426356c0(apThis);
	return apThis;
}
}   // namespace f4m_1426356a0

// @f4 0x1426356c0
namespace f4m_1426356c0 {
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
bnet::_impl::_detail::FixedString<char, 128, 1, 1, bnet::_impl::StdAllocator<char> >::FixedString(FixedString&& other)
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
}   // namespace f4m_1426356c0

// @f4 0x142635770
namespace f4m_142635770 {
// src: PDB 1.10.155

extern "C" const char DAT_143067ba0[];

struct SmallVec_142635770;
void FUN_14260e0f0(SmallVec_142635770* self, size_t cap);
void FUN_142610640(SmallVec_142635770* self, const char* const* val);

struct SmallVec_142635770 {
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

struct CbSlot_142635770 {
    uint8_t unk00[0x18];
    ~CbSlot_142635770();
};

struct CbBase_142635770 {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot_142635770 Clone() const;
};

struct Member215d8_142635770;
void FUN_142674c80(Member215d8_142635770* self);
struct Member215d8_142635770 {
    uint8_t unk00[0x1070];
    Member215d8_142635770() { FUN_142674c80(this); }
    ~Member215d8_142635770();
};

struct HttpRequestBase_142635770;
void FUN_14267e320(HttpRequestBase_142635770* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase_142635770 {
    virtual ~HttpRequestBase_142635770();
    uint8_t unk08[0x1158];
    SmallVec_142635770 headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase_142635770(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        FUN_14267e320(this, globalInfo, method, a4, a5, a7);
    }
};

struct HttpRequest_142635e10 { void AddUserAgentHeader(const void* globalInfo); };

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
class HttpRequest : public HttpRequestBase_142635770 {
public:
    Member215d8_142635770 m_215d8;
    CbSlot_142635770 m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_142635770& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::_impl::FixedString<128, 1, 1, bnet::_impl::StdAllocator<char> >, 8, 1, bnet::_impl::StdAllocator<bnet::_impl::FixedString<128, 1, 1, bnet::_impl::StdAllocator<char> >> > >, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_142635770& cb, bool a7)
    : HttpRequestBase_142635770(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_142635e10*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(DAT_143067ba0);
}
}   // namespace f4m_142635770

// @f4 0x1426358a0
namespace f4m_1426358a0 {
struct Request;

void FUN_14267e800(Request* request);
void FUN_142635770(Request* request, int32_t method, void* client, const char* path, int32_t flags, void* callback, bool post);
void FUN_14267e8f0(Request* request);

// src: RTTI ListProductsRequest
extern void* DAT_143055c38[];

// A bnet web request.  src: reasoned name
struct Request {
    void** vtable;
    Request(int32_t method, void* client, const char* path, int32_t flags, void* callback, bool post)
    {
        FUN_142635770(this, method, client, path, flags, callback, post);
    }
    ~Request();
};

// src: RTTI ListProductsRequest
struct ListProductsHead : Request {
    ListProductsHead(void* client, void* callback)
        : Request(6, client, "/ugc-static/list/products", 0, callback, false)
    {
        vtable = DAT_143055c38;
    }
};

// src: RTTI ListProductsRequest
struct ListProductsRequest : Request {
    ListProductsRequest(void* client, void* callback);
};

ListProductsRequest::ListProductsRequest(void* client, void* callback)
    : Request(6, client, "/ugc-static/list/products", 0, callback, false)
{
    vtable = DAT_143055c38;
    FUN_14267e800(this);
    FUN_14267e8f0(this);
}
}   // namespace f4m_1426358a0

// @f4 0x142635910
namespace f4m_142635910 {
// A std::vector-based container (bnet): its destructor empties the vector, clears the count, then destroys the vector.
void FUN_142599270(void* v); // std::vector::~vector

struct Vector_142635910
{
    void* first;
    void* last;
    void* end;
    bool empty() const { return first == last; }
    void FUN_142599c20(); // std::vector::clear
    ~Vector_142635910() { FUN_142599270(this); }
};

struct Obj_142635910
{
    Vector_142635910 items;
    unsigned __int64 count;
    ~Obj_142635910();
};

void FUN_142636160(Obj_142635910* self);

Obj_142635910::~Obj_142635910()
{
    if (items.empty())
        FUN_142636160(this);
    else
        items.FUN_142599c20();
    count = 0;
}
}   // namespace f4m_142635910

// @f4 0x142635950
namespace f4m_142635950 {
extern "C" {
    extern void* DAT_143055bb8;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_142635950 {
    ~Member_142635950() {
        FUN_14260c2a0(this);
    }
};

struct Base_142635950 {
    void* vftable;
    ~Base_142635950() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_142635950 : public Base_142635950 {
    char unk08[0x215d0];
    Member_142635950 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_142635950();
};

// src: PDB 1.10.155
HttpRequest_142635950::~HttpRequest_142635950() {
    vftable = &DAT_143055bb8;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_142635950

// @f4 0x1426359b0
namespace f4m_1426359b0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_1426359b0(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1426359b0

// @f4 0x1426359f0
namespace f4m_1426359f0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_1426359f0(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1426359f0

// @f4 0x142635a30
namespace f4m_142635a30 {
extern "C" {
    extern void* DAT_143055bb8;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_142635a30 {
    ~Member_142635a30() {
        FUN_14260c2a0(this);
    }
};

struct Base_142635a30 {
    void* vftable;
    ~Base_142635a30() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_142635a30 : public Base_142635a30 {
    char unk08[0x215d0];
    Member_142635a30 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_142635a30();
};

// src: PDB 1.10.155
HttpRequest_142635a30::~HttpRequest_142635a30() {
    vftable = &DAT_143055bb8;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_142635a30

// @f4 0x142635a90
namespace f4m_142635a90 {
struct SmallBuffer
{
    char* begin;
    char* end;
    char* limit;
    size_t size;
    char inlineData[1];

    void Clear()
    {
        size = 0;
        inlineData[0] = '\0';
        end = begin;
    }

    SmallBuffer* FUN_142635a90(SmallBuffer& source);
};

void FUN_1425926e0(SmallBuffer* destination, SmallBuffer* source);
void FUN_142594e60(SmallBuffer* destination, const char* data, size_t size);

SmallBuffer* SmallBuffer::FUN_142635a90(SmallBuffer& source)
{
    Clear();
    if (source.limit - source.begin != 0)
    {
        FUN_1425926e0(this, &source);
        size = source.size;
    }
    else
    {
        FUN_142594e60(this, source.inlineData, source.size);
    }
    source.Clear();
    return this;
}
}   // namespace f4m_142635a90

// @f4 0x142635b00
namespace f4m_142635b00 {
struct SmallBufferArray
{
    char* begin;        // 00
    void* current;      // 08
    char* storage;      // 10
    uint64_t size; // 18
    char buffer[8];      // 20
};

void FUN_1425926e0(SmallBufferArray* a_dst, SmallBufferArray* a_src);
void FUN_142594e60(SmallBufferArray* a_dst, void* a_data, uint64_t a_size);

SmallBufferArray* FUN_142635b00(SmallBufferArray* a_this, SmallBufferArray* a_other)
{
    a_this->size = 0;
    a_this->buffer[0] = 0;
    a_this->current = a_this->begin;
    if (a_other->storage - a_other->begin != 0) {
        FUN_1425926e0(a_this, a_other);
        a_this->size = a_other->size;
    } else {
        FUN_142594e60(a_this, a_other->buffer, a_other->size);
    }
    a_other->size = 0;
    a_other->buffer[0] = 0;
    a_other->current = a_other->begin;
    return a_this;
}
}   // namespace f4m_142635b00

// @f4 0x142635b70
namespace f4m_142635b70 {
struct CallbackOwnedPointer142635b70 {
    typedef void (*Release)(void*);

    void* object;
    Release release;
};

// src: reasoned name from moving both ownership fields and releasing the old object.
CallbackOwnedPointer142635b70* MoveCallbackOwnedPointer_142635b70(CallbackOwnedPointer142635b70* destination, CallbackOwnedPointer142635b70* source)
{
    const CallbackOwnedPointer142635b70::Release sourceRelease = source->release;
    const CallbackOwnedPointer142635b70::Release previousRelease = destination->release;
    destination->release = sourceRelease;

    void* incoming = source->object;
    source->release = previousRelease;
    void* previous = destination->object;
    destination->object = incoming;

    const CallbackOwnedPointer142635b70::Release release = source->release;
    source->object = previous;
    if (release) {
        release(previous);
    }
    source->object = nullptr;
    return destination;
}
}   // namespace f4m_142635b70

// @f4 0x142635c60
namespace f4m_142635c60 {
void FUN_142635630(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned int);

unsigned __int64 FUN_142635c60(void*, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	FUN_142635630(auiArg2, auiArg1, auiArg2, auiArg3, 0);
	return auiArg1;
}
}   // namespace f4m_142635c60

// @f4 0x142635cb0
namespace f4m_142635cb0 {
extern void FUN_142636160(void*);
extern void FUN_142599c20(void*);
extern void FUN_142599270(void*);

struct SBase {
    ~SBase() {
        FUN_142599270(this);
    }
};

struct S : SBase {
    void* f0;
    void* f8;
    void* f10;
    void* f18;

    ~S() {
        if (f0 == f8) {
            FUN_142636160(this);
        } else {
            FUN_142599c20(this);
        }
        f18 = nullptr;
    }
};

void* FUN_142635cb0(S* self, uint32_t flags) {
    self->~S();
    if (flags & 1) {
        ::operator delete(self);
    }
    return self;
}
}   // namespace f4m_142635cb0

// @f4 0x142635d10
namespace f4m_142635d10 {
extern "C" {
    extern void* DAT_143055bb8;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_142635d10 {
    ~Member_142635d10() {
        FUN_14260c2a0(this);
    }
};

struct Base_142635d10 {
    void* vftable;
    ~Base_142635d10() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_142635d10 : public Base_142635d10 {
    char unk08[0x215d0];
    Member_142635d10 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_142635d10() {
        vftable = &DAT_143055bb8;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_142635d10(HttpRequest_142635d10* p, unsigned int flags) {
    p->~HttpRequest_142635d10();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_142635d10

// @f4 0x142635d90
namespace f4m_142635d90 {
extern "C" {
    extern void* DAT_143055bb8;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_142635d90 {
    ~Member_142635d90() {
        FUN_14260c2a0(this);
    }
};

struct Base_142635d90 {
    void* vftable;
    ~Base_142635d90() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_142635d90 : public Base_142635d90 {
    char unk08[0x215d0];
    Member_142635d90 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_142635d90() {
        vftable = &DAT_143055bb8;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_142635d90(HttpRequest_142635d90* p, unsigned int flags) {
    p->~HttpRequest_142635d90();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_142635d90
