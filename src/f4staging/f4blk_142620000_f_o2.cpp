// src/f4staging/f4blk_142620000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <utility>
#include <new>

// @f4 0x14262f060
namespace f4m_14262f060 {
extern void* (*DAT_1465a34b8)(size_t size);
struct Block_142692c40 {
    void* a;
    void* b;
    void* c;
    void* d;
    char rest[0x1568];
};

// Clears the block's first four pointers.
inline Block_142692c40* InitBlock_142692c40(Block_142692c40* block)
{
    block->a = 0;
    block->b = 0;
    block->c = 0;
    block->d = 0;
    return block;
}

// Allocates a 0xf20-byte block through the function at 0x1465a34b8, clearing its first four pointers.
Block_142692c40* FUN_14262f060()
{
    void* memory = DAT_1465a34b8(0xf20);
    return memory ? InitBlock_142692c40(static_cast<Block_142692c40*>(memory)) : 0;
}
}   // namespace f4m_14262f060

// @f4 0x14262f120
namespace f4m_14262f120 {
struct MovePair_14262f120 {
    void* ptr;
    void (*fn)(void*);

    void swap_with(MovePair_14262f120& other) {
        void (*t_fn)(void*) = other.fn;
        other.fn = fn;
        fn = t_fn;
        void* t_ptr = other.ptr;
        other.ptr = ptr;
        ptr = t_ptr;
    }
};

struct Target_14262f120 {
    uint64_t unk00;
    uint64_t unk08;
    bool flag;
    MovePair_14262f120 pair;

    void FUN_14262f120(MovePair_14262f120* other);
};

// src: reasoned name (swaps callback pair and invokes old callback)
void Target_14262f120::FUN_14262f120(MovePair_14262f120* other) {
    flag = true;
    other->swap_with(pair);
    if (other->fn) {
        other->fn(other->ptr);
    }
    other->ptr = 0;
}
}   // namespace f4m_14262f120

// @f4 0x14262f170
namespace f4m_14262f170 {
namespace bnet {

class BaseTarget_14262f170 {};
class DerivedSource_14262f170 : public BaseTarget_14262f170 {};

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
bnet::UniquePtr<bnet::BaseTarget_14262f170> FUN_14262f170(
    bnet::UniquePtr<bnet::DerivedSource_14262f170>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_14262f170*))
{
    bnet::UniquePtr<bnet::DerivedSource_14262f170> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_14262f170>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_14262f170>(static_cast<bnet::BaseTarget_14262f170*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_14262f170

// @f4 0x14262f1a0
namespace f4m_14262f1a0 {
extern const char DAT_1425fbb30[];
void FUN_14262f170(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* FUN_14262f1a0(void* self, void* input, const void*, uintptr_t key)
{
    FUN_14262f170(self, input, DAT_1425fbb30, key, 0);
    return self;
}
}   // namespace f4m_14262f1a0

// @f4 0x14262f2b0
namespace f4m_14262f2b0 {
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
typedef bnet::_impl::_detail::FixedString<char, 64, true, true, bnet::_impl::StdAllocator<char> > String;
static_assert(sizeof(String) == 96, "fixed string stride");

// src: the bound append helper and the forward traversal of consecutive string objects.
String* FUN_14262f2b0(String* first, String* last, String* destination)
{
    for (; first != last; ++first, ++destination)
        *destination = std::move(*first);
    return destination;
}
}   // namespace f4m_14262f2b0

// @f4 0x14262f3a0
namespace f4m_14262f3a0 {
struct Entry;
struct EntryAllocator {};
struct CopyCategory {};
struct EntryStorage;

Entry* FUN_14262f440(const Entry* first, const Entry* last, Entry* destination,
                     EntryAllocator& allocator, Entry* entryType, CopyCategory category);

Entry* FUN_14262f3a0(EntryStorage*, const Entry* first, const Entry* last, Entry* destination)
{
    EntryAllocator allocator;
    CopyCategory category;
    return FUN_14262f440(first, last, destination, allocator, nullptr, category);
}
}   // namespace f4m_14262f3a0

// @f4 0x14262f3e0
namespace f4m_14262f3e0 {
extern "C" void FUN_14258ae90(void*, void*);

struct Buffer_14262f3e0
{
    void* first;
    void* last;
    void* end;
    Buffer_14262f3e0() : first(0), last(0), end(0) {}
    ~Buffer_14262f3e0();
};

struct String_14262f3e0
{
    Buffer_14262f3e0 buffer;
    void* extra;
    char flags;
    char storage[0x3f];
    String_14262f3e0() : extra(0), flags(0) { buffer.last = buffer.first; }
};

struct Allocator_14262f3e0
{
    void construct(String_14262f3e0* p) { ::new ((void*)p) String_14262f3e0(); }
    void destroy(String_14262f3e0* p) { FUN_14258ae90(this, p); }
};

void FUN_14262f3e0(String_14262f3e0* first, unsigned __int64 count, Allocator_14262f3e0& allocator)
{
    String_14262f3e0* next = first;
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
}   // namespace f4m_14262f3e0

// @f4 0x14262f440
namespace f4m_14262f440 {
struct Elem16_14262f440
{
    uint64_t a;
    uint64_t b;
};

struct Alloc_14262f440 { int unk; };

Elem16_14262f440* FUN_14262f440(Elem16_14262f440* first, Elem16_14262f440* last, Elem16_14262f440* dest, Alloc_14262f440& al)
{
    Elem16_14262f440* start = dest;
    try
    {
        for (; first != last; ++dest, ++first)
        {
            if (dest)
                *dest = *first;
        }
    }
    catch (...)
    {
        for (; start != dest; ++start)
            ;
        throw;
    }
    return dest;
}
}   // namespace f4m_14262f440

// @f4 0x14262f480
namespace f4m_14262f480 {
struct Tag
{
};
void FUN_14262f3e0(void* apA, void* apB, void* apC, void* apD, Tag aTag);

void FUN_14262f480(void* apA, void* apB, void* apC)
{
	Tag kTag;
	FUN_14262f3e0(apA, apB, apC, 0, kTag);
}
}   // namespace f4m_14262f480

// @f4 0x14262f4a0
namespace f4m_14262f4a0 {
// FUN_14262f4a0: passes its four arguments on to FUN_14262f440 with a null fifth argument and an empty tag object
// (passed by value, which is why the call is not a tail jump).
// src: reasoned (name unknown)

struct Tag_14262f4a0 {
};

void FUN_14262f440(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4, void* a_extra, Tag_14262f4a0 a_tag);

void FUN_14262f4a0(void* a_arg1, void* a_arg2, void* a_arg3, void* a_arg4)
{
    Tag_14262f4a0 tag;
    FUN_14262f440(a_arg1, a_arg2, a_arg3, a_arg4, 0, tag);
}
}   // namespace f4m_14262f4a0

// @f4 0x14262f680
namespace f4m_14262f680 {
// src: PDB 1.10.155

extern "C" const char DAT_143067ba0[];

struct SmallVec_14262f680;
void FUN_14260e0f0(SmallVec_14262f680* self, size_t cap);
void FUN_142610640(SmallVec_14262f680* self, const char* const* val);

struct SmallVec_14262f680 {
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

struct CbSlot_14262f680 {
    uint8_t unk00[0x18];
    ~CbSlot_14262f680();
};

struct CbBase_14262f680 {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot_14262f680 Clone() const;
};

struct Member215d8_14262f680;
void FUN_142674c80(Member215d8_14262f680* self);
struct Member215d8_14262f680 {
    uint8_t unk00[0x1070];
    Member215d8_14262f680() { FUN_142674c80(this); }
    ~Member215d8_14262f680();
};

struct HttpRequestBase_14262f680;
void FUN_14267e320(HttpRequestBase_14262f680* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase_14262f680 {
    virtual ~HttpRequestBase_14262f680();
    uint8_t unk08[0x1158];
    SmallVec_14262f680 headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase_14262f680(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        FUN_14267e320(this, globalInfo, method, a4, a5, a7);
    }
};

struct HttpRequest_14262fde0 { void AddUserAgentHeader(const void* globalInfo); };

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
class UgcListCategoriesResult;
template <class Cb>
class HttpRequest : public HttpRequestBase_14262f680 {
public:
    Member215d8_14262f680 m_215d8;
    CbSlot_14262f680 m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_14262f680& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::UgcListCategoriesResult>, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_14262f680& cb, bool a7)
    : HttpRequestBase_14262f680(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_14262fde0*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(DAT_143067ba0);
}
}   // namespace f4m_14262f680

// @f4 0x14262f930
namespace f4m_14262f930 {
struct OwnedBlock
{
    void* data;       
    void* end;        
    void* unk10;      
    void* capacity;   
};

extern void (*DAT_1465a34c0)(void*);

void FUN_14262f930(OwnedBlock* block)
{
    if (block->data != block->end)
        block->end = block->data;
    block->capacity = nullptr;
    if (block->data != nullptr)
    {
        DAT_1465a34c0(block->data);
        block->data = nullptr;
        block->end = nullptr;
        block->unk10 = nullptr;
    }
}
}   // namespace f4m_14262f930

// @f4 0x14262f980
namespace f4m_14262f980 {
extern "C" {
    extern void* DAT_143054d38;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_14262f980 {
    ~Member_14262f980() {
        FUN_14260c2a0(this);
    }
};

struct Base_14262f980 {
    void* vftable;
    ~Base_14262f980() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_14262f980 : public Base_14262f980 {
    char unk08[0x215d0];
    Member_14262f980 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_14262f980();
};

// src: PDB 1.10.155
HttpRequest_14262f980::~HttpRequest_14262f980() {
    vftable = &DAT_143054d38;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_14262f980

// @f4 0x14262f9e0
namespace f4m_14262f9e0 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_14262f9e0(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_14262f9e0

// @f4 0x14262fa10
namespace f4m_14262fa10 {
extern "C" {
    extern void* DAT_143054d38;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_14262fa10 {
    ~Member_14262fa10() {
        FUN_14260c2a0(this);
    }
};

struct Base_14262fa10 {
    void* vftable;
    ~Base_14262fa10() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_14262fa10 : public Base_14262fa10 {
    char unk08[0x215d0];
    Member_14262fa10 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_14262fa10();
};

// src: PDB 1.10.155
HttpRequest_14262fa10::~HttpRequest_14262fa10() {
    vftable = &DAT_143054d38;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_14262fa10

// @f4 0x14262fa70
namespace f4m_14262fa70 {
void FUN_142595d00(void* self);
void FUN_142599b90(void* self);
void FUN_142599230(void* self);

namespace bnet {

namespace _impl {

class VectorBase {
public:
    ~VectorBase()
    {
        FUN_142599230(this);
    }

    void* m_begin;
    void* m_end;
    void* m_capacity;
};

class FixedVector : public VectorBase {
public:
    ~FixedVector()
    {
        if (m_begin == m_end)
            FUN_142595d00(this);
        else
            FUN_142599b90(this);
        m_pStaticBuffer = 0;
    }

    void* m_pStaticBuffer;
    char m_pad[3872 - 0x20];
};

}  // namespace _impl

class UgcListCategoriesResult {
public:
    ~UgcListCategoriesResult();

    _impl::FixedVector m_categories;
};

}  // namespace bnet

// src: PC_PDB_2019 0x14262fa70
bnet::UgcListCategoriesResult::~UgcListCategoriesResult()
{
}
}   // namespace f4m_14262fa70

// @f4 0x14262fac0
namespace f4m_14262fac0 {
struct SmallBufferArray
{
    char* begin;        // 00
    void* current;      // 08
    char* storage;      // 10
    uint64_t size; // 18
    char buffer[8];      // 20
};

void FUN_1425926e0(SmallBufferArray* a_dst, SmallBufferArray* a_src);
void FUN_142594c00(SmallBufferArray* a_dst, void* a_data, uint64_t a_size);

SmallBufferArray* FUN_14262fac0(SmallBufferArray* a_this, SmallBufferArray* a_other)
{
    a_this->size = 0;
    a_this->buffer[0] = 0;
    a_this->current = a_this->begin;
    if (a_other->storage - a_other->begin != 0) {
        FUN_1425926e0(a_this, a_other);
        a_this->size = a_other->size;
    } else {
        FUN_142594c00(a_this, a_other->buffer, a_other->size);
    }
    a_other->size = 0;
    a_other->buffer[0] = 0;
    a_other->current = a_other->begin;
    return a_this;
}
}   // namespace f4m_14262fac0

// @f4 0x14262fb30
namespace f4m_14262fb30 {
struct SmallBufferArray
{
    char* begin;        // 00
    void* current;      // 08
    char* storage;      // 10
    uint64_t size; // 18
    char buffer[8];      // 20
};

void FUN_1425926e0(SmallBufferArray* a_dst, SmallBufferArray* a_src);
void FUN_142594c00(SmallBufferArray* a_dst, void* a_data, uint64_t a_size);

SmallBufferArray* FUN_14262fb30(SmallBufferArray* a_this, SmallBufferArray* a_other)
{
    a_this->size = 0;
    a_this->buffer[0] = 0;
    a_this->current = a_this->begin;
    if (a_other->storage - a_other->begin != 0) {
        FUN_1425926e0(a_this, a_other);
        a_this->size = a_other->size;
    } else {
        FUN_142594c00(a_this, a_other->buffer, a_other->size);
    }
    a_other->size = 0;
    a_other->buffer[0] = 0;
    a_other->current = a_other->begin;
    return a_this;
}
}   // namespace f4m_14262fb30

// @f4 0x14262fc80
namespace f4m_14262fc80 {
extern "C" {
    extern void* DAT_143054d38;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_14262fc80 {
    ~Member_14262fc80() {
        FUN_14260c2a0(this);
    }
};

struct Base_14262fc80 {
    void* vftable;
    ~Base_14262fc80() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_14262fc80 : public Base_14262fc80 {
    char unk08[0x215d0];
    Member_14262fc80 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_14262fc80() {
        vftable = &DAT_143054d38;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_14262fc80(HttpRequest_14262fc80* p, unsigned int flags) {
    p->~HttpRequest_14262fc80();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_14262fc80

// @f4 0x14262fd00
namespace f4m_14262fd00 {
extern "C" {
    extern void* DAT_143054d38;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_14262fd00 {
    ~Member_14262fd00() {
        FUN_14260c2a0(this);
    }
};

struct Base_14262fd00 {
    void* vftable;
    ~Base_14262fd00() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_14262fd00 : public Base_14262fd00 {
    char unk08[0x215d0];
    Member_14262fd00 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_14262fd00() {
        vftable = &DAT_143054d38;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_14262fd00(HttpRequest_14262fd00* p, unsigned int flags) {
    p->~HttpRequest_14262fd00();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_14262fd00

// @f4 0x14262fd80
namespace f4m_14262fd80 {
// src: reasoned. Scalar deleting destructor of the Bethesda.net library's
// bnet::_impl::FixedVector<FixedString<64>, 40> (callee names from the PDB): empties the vector (dropping the static
// buffer when nothing is in use), destroys the std::vector base and frees the object when asked to.

void FreeDefaultAlignedAllocation(void* apMemory);   // operator delete
void FUN_142599230(void* apVector);                  // std::vector<...>::_Tidy (shared COMDAT)

namespace std
{
    // src: STL <vector> (VS2012), reduced to what this function uses
    template <class T, class Alloc>
    class vector
    {
    public:
        ~vector() { FUN_142599230(this); }

        bool empty() const { return _Myfirst == _Mylast; }
        void clear();

        T* _Myfirst;   // 00
        T* _Mylast;    // 08
        T* _Myend;     // 10
    };
}

namespace bnet
{
namespace _impl
{
    // src: PC_PDB_2019 (bnet::_impl::StdAllocator<T>, reduced)
    template <class T>
    class StdAllocator
    {
    };

    // src: PC_PDB_2019 (bnet::_impl::FixedString<N, ?, ?, Alloc>, reduced)
    template <int N, int A, int B, class Alloc>
    class FixedString
    {
    };

    // src: PC_PDB_2019 (bnet::_impl::FixedVector<T, N, ?, Alloc>, reduced)
    template <class T, int N, int A, class Alloc>
    class FixedVector : public std::vector<T, Alloc>
    {
    public:
        ~FixedVector() { Clear(); }

        void Clear()
        {
            if (this->empty())
                ClearStaticBuffer();
            else
                this->clear();
            m_staticCount = 0;
        }

        FixedVector* FUN_14262fd80(unsigned int auiFlags)
        {
            FixedVector* self = this;
            self->~FixedVector();
            if (auiFlags & 1)
                FreeDefaultAlignedAllocation(self);
            return self;
        }

    private:
        void ClearStaticBuffer();

        unsigned __int64 m_staticCount;   // 18
    };

    typedef FixedString<64, 1, 1, StdAllocator<char> > FixedString64;
    template FixedVector<FixedString64, 40, 1, StdAllocator<FixedString64> >*
        FixedVector<FixedString64, 40, 1, StdAllocator<FixedString64> >::FUN_14262fd80(unsigned int);
}
}
}   // namespace f4m_14262fd80
