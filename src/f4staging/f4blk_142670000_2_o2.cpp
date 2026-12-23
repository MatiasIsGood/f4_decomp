// src/f4staging/f4blk_142670000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdexcept>
#include <vector>
#include <new>
#include <string.h>

// @f4 0x142672010
namespace f4m_142672010 {
// Does nothing (an empty override or callback).
void FUN_142672010()
{
}
}   // namespace f4m_142672010

// @f4 0x142672020
namespace f4m_142672020 {
extern void* (*DAT_1465a34b8)(size_t);
extern void (*DAT_1465a34c0)(void*);


struct Elem_1426701c0 {
    unsigned long long storage[163];
    void FUN_142670eb0();
    ~Elem_1426701c0() { FUN_142670eb0(); }
};
typedef Elem_1426701c0 Element;
static_assert(sizeof(Element) == 0x518, "object stride");
struct ElementAllocator {};
struct MoveTag {};
Element* FUN_1426701c0(Element* first, Element* last,
    Element* destination, ElementAllocator& alloc, Element*, MoveTag);

inline Element* MoveRange(Element* begin, Element* end, Element* out) {
    ElementAllocator alloc;
    MoveTag tag;
    return FUN_1426701c0(begin, end, out, alloc, nullptr, tag);
}
struct Vector_142672020 {
    Element* first;
    Element* last;
    Element* limit;
    void FUN_142672020(size_t count);
};
// src: the range move and element destruction in this target establish the element stride and cleanup.
void Vector_142672020::FUN_142672020(size_t count) {
    Element* replacement = static_cast<Element*>(DAT_1465a34b8(count * sizeof(Element)));
    try {
        MoveRange(first, last, replacement);
    } catch (...) {
        DAT_1465a34c0(replacement);
        throw;
    }
    size_t previousSize = last - first;
    if (first) {
        Element* stop = last;
        for (Element* item = first; item != stop; ++item)
            if (item) item->~Element();
        DAT_1465a34c0(first);
    }
    limit = replacement + count;
    last = replacement + previousSize;
    first = replacement;
}
}   // namespace f4m_142672020

// @f4 0x142672110
namespace f4m_142672110 {
// std::vector<bnet::Entitlements::Item,bnet::_impl::StdAllocator<bnet::Entitlements::Item>>::_Reserve(unsigned___int64)  // src: modding community (Buffout 4 PDB)
struct bnet_Entitlements_Item_bnet_impl_StdAllocator_bnet_Entitlements_Item_Vector {
    // bnet::Entitlements::Item,bnet::_impl::StdAllocator<bnet::Entitlements::Item>: 1304 bytes (from max_size()).  src: modding community (Buffout 4 PDB)
    struct Item {
        uint8_t bytes[1304];
    };

    size_t size() const { return _Mylast - _Myfirst; }
    size_t max_size() const { return (size_t)-1 / sizeof(Item); }
    size_t _Unused_capacity() const { return _Myend - _Mylast; }
    size_t capacity() const { return _Myend - _Myfirst; }

    void _Reserve(size_t count);
    // std::vector::_Grow_to  // src: modding community (Buffout 4 PDB)
    size_t FUN_142671f90(size_t count) const;
    // std::vector::_Reallocate  // src: modding community (Buffout 4 PDB)
    void FUN_142672020(size_t count);

    Item* _Myfirst;
    Item* _Mylast;
    Item* _Myend;
};

// Makes room for count more elements, growing the block exponentially.  src: modding community (Buffout 4 PDB)
void bnet_Entitlements_Item_bnet_impl_StdAllocator_bnet_Entitlements_Item_Vector::_Reserve(size_t count)
{
    if (_Unused_capacity() < count) {
        if (max_size() - size() < count)
            std::_Xlength_error("vector<T> too long");
        FUN_142672020(FUN_142671f90(size() + count));
    }
}
}   // namespace f4m_142672110

// @f4 0x1426721b0
namespace f4m_1426721b0 {
extern void (*DAT_1465a34c0)(void*);

struct Elem_1426721b0 {
    uint64_t raw[0x518 / 8];
};

struct Vec_1426721b0 {
    Elem_1426721b0* first;
    Elem_1426721b0* last;
    Elem_1426721b0* end;

    void FUN_1426721b0();
};

void FUN_142670eb0(Elem_1426721b0* p);

// src: reasoned name (destroy and free element range)
void Vec_1426721b0::FUN_1426721b0() {
    Elem_1426721b0* p = first;
    if (p) {
        for (Elem_1426721b0* q = last; p != q; ++p) {
            if (p) {
                FUN_142670eb0(p);
            }
        }
        DAT_1465a34c0(first);
        first = 0;
        last = 0;
        end = 0;
    }
}
}   // namespace f4m_1426721b0

// @f4 0x142672250
namespace f4m_142672250 {
// FUN_142672250: a std::vector growth check that failed: throws length_error("vector<T> too long").
// src: the string in the executable; std::vector<T>::_Xlen in the Visual C++ 2012 library

void FUN_142672250()
{
    std::_Xlength_error("vector<T> too long");
}
}   // namespace f4m_142672250

// @f4 0x142672350
namespace f4m_142672350 {
void FUN_1426707e0(void* dest, void* src);

struct EntitlementItem {
    EntitlementItem(void* src) { FUN_1426707e0(this, src); }
};

void FUN_142672350(void*, void* dest, void* src) {
    ::new (dest) EntitlementItem(src);
}
}   // namespace f4m_142672350

// @f4 0x142672420
namespace f4m_142672420 {
// src: PDB 1.10.155

struct Item_142672420;
void FUN_1426707e0(Item_142672420* dst, const Item_142672420* src);

struct Item_142672420 {
    uint8_t unk00[0x518];
    Item_142672420(const Item_142672420& o) { FUN_1426707e0(this, &o); }
};

struct bnet_Entitlements_Item_bnet_impl_StdAllocator_bnet_Entitlements_Item_Vector {
    Item_142672420* _Myfirst;
    Item_142672420* _Mylast;
    Item_142672420* _Myend;
    void _Reserve(size_t _Count);
    void construct(Item_142672420* _Ptr, const Item_142672420& _Val) {
        void* _Vptr = _Ptr;
        ::new (_Vptr) Item_142672420(_Val);
    }
    void push_back(const Item_142672420& _Val);
};

void bnet_Entitlements_Item_bnet_impl_StdAllocator_bnet_Entitlements_Item_Vector::push_back(const Item_142672420& _Val)
{
    if (&_Val < _Mylast && _Myfirst <= &_Val) {
        size_t _Idx = &_Val - _Myfirst;
        if (_Mylast == _Myend) {
            _Reserve(1);
        }
        const Item_142672420& _Ref = _Myfirst[_Idx];
        construct(_Mylast, _Ref);
    } else {
        if (_Mylast == _Myend) {
            _Reserve(1);
        }
        construct(_Mylast, _Val);
    }
    ++_Mylast;
}
}   // namespace f4m_142672420

// @f4 0x142672570
namespace f4m_142672570 {
namespace bnet {

class BaseTarget_142672570 {};
class DerivedSource_142672570 : public BaseTarget_142672570 {};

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
bnet::UniquePtr<bnet::BaseTarget_142672570> FUN_142672570(
    bnet::UniquePtr<bnet::DerivedSource_142672570>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_142672570*))
{
    bnet::UniquePtr<bnet::DerivedSource_142672570> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_142672570>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_142672570>(static_cast<bnet::BaseTarget_142672570*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_142672570

// @f4 0x1426725a0
namespace f4m_1426725a0 {
struct Request1426725a0;
// The completion callback.
void FUN_1425fbb30(void* result);
// Base constructor: (request, name, callback, context, flags).
void FUN_142672570(Request1426725a0* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request1426725a0 {
    Request1426725a0* FUN_1426725a0(void* name, void* unused, void* context);
};

// Constructor: the base request with FUN_1425fbb30 as its callback.
Request1426725a0* Request1426725a0::FUN_1426725a0(void* name, void* unused, void* context)
{
    FUN_142672570(this, name, FUN_1425fbb30, context, 0);
    return this;
}
}   // namespace f4m_1426725a0

// @f4 0x142672640
namespace f4m_142672640 {
// src: PDB 1.10.155

extern "C" const char DAT_143067ba0[];

struct SmallVec_142672640;
void FUN_14260e0f0(SmallVec_142672640* self, size_t cap);
void FUN_142610640(SmallVec_142672640* self, const char* const* val);

struct SmallVec_142672640 {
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

struct CbSlot_142672640 {
    uint8_t unk00[0x18];
    ~CbSlot_142672640();
};

struct CbBase_142672640 {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot_142672640 Clone() const;
};

struct Member215d8_142672640;
void FUN_142674c80(Member215d8_142672640* self);
struct Member215d8_142672640 {
    uint8_t unk00[0x1070];
    Member215d8_142672640() { FUN_142674c80(this); }
    ~Member215d8_142672640();
};

struct HttpRequestBase_142672640;
void FUN_14267e320(HttpRequestBase_142672640* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase_142672640 {
    virtual ~HttpRequestBase_142672640();
    uint8_t unk08[0x1158];
    SmallVec_142672640 headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase_142672640(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        FUN_14267e320(this, globalInfo, method, a4, a5, a7);
    }
};

struct HttpRequest_142673b20 { void AddUserAgentHeader(const void* globalInfo); };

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
namespace Entitlements { class ConsumeResponse; }
template <class Cb>
class HttpRequest : public HttpRequestBase_142672640 {
public:
    Member215d8_142672640 m_215d8;
    CbSlot_142672640 m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_142672640& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::Entitlements::ConsumeResponse, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_142672640& cb, bool a7)
    : HttpRequestBase_142672640(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_142673b20*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(DAT_143067ba0);
}
}   // namespace f4m_142672640

// @f4 0x142672740
namespace f4m_142672740 {
struct Pool_142672740 {
    uint64_t data;
    uint64_t cursor;
    uint64_t end;
    uint64_t limit;
    uint8_t flag;
    void Init() throw() { uint64_t* d = &data; *d = 0; cursor = 0; end = 0; limit = 0; flag = 0; cursor = *d; }
};
void FUN_142672a60(void* self) throw();

struct Sub_142672740 {
    char d[0x538 - 0x68];
};

struct Obj_142672740 {
    char pad00[0x10];
    Pool_142672740 pool0;
    char pad[0x68 - 0x10 - sizeof(Pool_142672740)];
    Sub_142672740 sub;
    Pool_142672740 pool1;
    char padA[0x588 - 0x538 - sizeof(Pool_142672740)];
    Pool_142672740 pool2;
    char padB[0x5d0 - 0x588 - sizeof(Pool_142672740)];
    Pool_142672740 pool3;
    char padC[0x620 - 0x5d0 - sizeof(Pool_142672740)];
    uint64_t tail;
    uint8_t tailFlag;
};

extern "C" Obj_142672740* FUN_142672740(Obj_142672740* self)
{
    self->pool0.Init();
    FUN_142672a60(self->sub.d);
    self->pool1.Init();
    self->pool2.Init();
    self->pool3.Init();
    self->tail = 0;
    self->tailFlag = 0;
    return self;
}
}   // namespace f4m_142672740

// @f4 0x1426729b0
namespace f4m_1426729b0 {
// bnet::Entitlements::ConsumeResponse constructor (src: PDB 1.10.155).
// Growable string buffer: dynamic vector header followed by an inline
// character buffer.  Laid out to match the 0x48-byte stride used by the object.
struct GrowBuffer
{
    char* volatile begin;
    char* volatile end;
    char* capacityEnd;
    unsigned __int64 length;
    char inlineData[40];
};

struct ConsumeResponse
{
    unsigned char base[0x730];
    GrowBuffer date;
    GrowBuffer source;
};

extern "C" void FUN_142672740(ConsumeResponse* self);

// bnet::Entitlements::ConsumeResponse::ConsumeResponse  // src: PDB 1.10.155
ConsumeResponse* FUN_1426729b0(ConsumeResponse* self)
{
    FUN_142672740(self);

    self->date.begin = nullptr;
    self->date.end = nullptr;
    self->date.capacityEnd = nullptr;
    self->date.length = 0;
    self->date.inlineData[0] = 0;
    self->date.end = self->date.begin;

    self->source.begin = nullptr;
    self->source.end = nullptr;
    self->source.capacityEnd = nullptr;
    self->source.length = 0;
    self->source.inlineData[0] = 0;
    self->source.end = self->source.begin;

    return self;
}
}   // namespace f4m_1426729b0

// @f4 0x142672a60
namespace f4m_142672a60 {
// src: reasoned
struct RangeBuf {
    volatile uint64_t pBegin, pCur; uint64_t pEnd, pCap;
    volatile uint8_t bFlag;
    void Init() { pBegin = 0; pCur = 0; pEnd = 0; pCap = 0; bFlag = 0; pCur = pBegin; }
};
// src: reasoned
struct Small { uint64_t v; uint8_t f; void Init() { v = 0; f = 0; } };
// src: reasoned
struct Quad { uint64_t a, b, c, d; void Init() { a = 0; b = 0; c = 0; d = 0; } };
// src: reasoned
struct Triple { uint64_t a, b, c; void Init() { a = 0; b = 0; c = 0; } };
// src: reasoned
struct Head { uint64_t a; uint32_t b; void Init() { a = (uint64_t)-1; b = 0xf; } };
struct Holder {
    char pad0[0x8];
    RangeBuf m0;
    char pad1[0x30];
    RangeBuf m1;
    char pad2[0xc8];
    RangeBuf m2;
    char pad3[0x38];
    RangeBuf m3;
    char pad4[0x38];
    RangeBuf m4;
    char pad5[0x38];
    RangeBuf m5;
    char pad6[0x30];
    RangeBuf m6;
    char pad7[0x50];
    Small m7;
    char pad8[0x100];
    Quad m8;
    char pad9[0x20];
    Quad m9;
};
Holder* FUN_142672a60(Holder* self) {
    self->m0.Init();
    self->m1.Init();
    self->m2.Init();
    self->m3.Init();
    self->m4.Init();
    self->m5.Init();
    self->m6.Init();
    self->m7.Init();
    self->m8.Init();
    self->m9.Init();
    return self;
}
}   // namespace f4m_142672a60

// @f4 0x142672be0
namespace f4m_142672be0 {
struct Object
{
    uint8_t unknown000[8];
    uint64_t unknown008;
    uint64_t unknown010;
    uint64_t unknown018;
    uint64_t unknown020;
    uint8_t unknown028;
};

Object* FUN_142672be0(Object* object)
{
    memset(&object->unknown008, 0, 0x21);
    object->unknown010 = object->unknown008;
    return object;
}
}   // namespace f4m_142672be0

// @f4 0x142672c10
namespace f4m_142672c10 {
struct Object
{
    uint8_t unknown000[8];
    uint64_t unknown008;
    uint64_t unknown010;
    uint64_t unknown018;
    uint64_t unknown020;
    uint8_t unknown028;
};

Object* FUN_142672c10(Object* object)
{
    memset(&object->unknown008, 0, 0x21);
    object->unknown010 = object->unknown008;
    return object;
}
}   // namespace f4m_142672c10

// @f4 0x142672c40
namespace f4m_142672c40 {
struct Object
{
    uint8_t unknown000[8];
    uint64_t unknown008;
    uint64_t unknown010;
    uint64_t unknown018;
    uint64_t unknown020;
    uint8_t unknown028;
};

Object* FUN_142672c40(Object* object)
{
    memset(&object->unknown008, 0, 0x21);
    object->unknown010 = object->unknown008;
    return object;
}
}   // namespace f4m_142672c40

// @f4 0x142672c70
namespace f4m_142672c70 {
// A three-pointer block that owns its first pointer.
struct OwnedBlock
{
    void* data;       // 0x00
    void* unk08;      // 0x08
    void* unk10;      // 0x10
};

// Deallocator the engine publishes for these blocks.
extern void (*DAT_1465a34c0)(void*);

// Releases the owned block and clears the three pointers.
void FUN_142672c70(OwnedBlock* block)
{
    if (block->data != nullptr)
    {
        DAT_1465a34c0(block->data);
        block->data = nullptr;
        block->unk08 = nullptr;
        block->unk10 = nullptr;
    }
}
}   // namespace f4m_142672c70

// @f4 0x142672ca0
namespace f4m_142672ca0 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_142672ca0(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_142672ca0

// @f4 0x142672cd0
namespace f4m_142672cd0 {
extern "C" {
    extern void* DAT_14305ffd8;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_142672cd0 {
    ~Member_142672cd0() {
        FUN_14260c2a0(this);
    }
};

struct Base_142672cd0 {
    void* vftable;
    ~Base_142672cd0() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_142672cd0 : public Base_142672cd0 {
    char unk08[0x215d0];
    Member_142672cd0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_142672cd0();
};

// src: PDB 1.10.155
HttpRequest_142672cd0::~HttpRequest_142672cd0() {
    vftable = &DAT_14305ffd8;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_142672cd0

// @f4 0x142672d30
namespace f4m_142672d30 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_142672d30(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142672d30

// @f4 0x142672d70
namespace f4m_142672d70 {
extern void (*DAT_1465a34c0)(void* memory);   // free routine

struct Buffer_142672d70
{
    Buffer_142672d70() : data(0), size(0), capacity(0) {}
    ~Buffer_142672d70()
    {
        if (data)
        {
            DAT_1465a34c0(data);
            data = 0;
            size = 0;
            capacity = 0;
        }
    }

    void* data;
    uint64_t size;
    uint64_t capacity;
};

class Member_FUN_142672f70
{
public:
    ~Member_FUN_142672f70();
    char data[0x538 - 0x68];
};

class Object_142672d70
{
public:
    ~Object_142672d70();

    char pad00[0x10];
    Buffer_142672d70 buf10;
    char pad28[0x68 - 0x28];
    Member_FUN_142672f70 member68;
    Buffer_142672d70 buf538;
    char pad550[0x588 - 0x550];
    Buffer_142672d70 buf588;
    char pad5a0[0x5d0 - 0x5a0];
    Buffer_142672d70 buf5d0;
};

Object_142672d70::~Object_142672d70()
{
}
}   // namespace f4m_142672d70

// @f4 0x142672e40
namespace f4m_142672e40 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
    void* field4;
};

void FUN_142672e40(Object* apArg1)
{
    void* ptr = apArg1->field2;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
        apArg1->field4 = nullptr;
    }
}
}   // namespace f4m_142672e40

// @f4 0x142672e70
namespace f4m_142672e70 {
extern "C" {
    extern void* DAT_14305ffd8;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_142672e70 {
    ~Member_142672e70() {
        FUN_14260c2a0(this);
    }
};

struct Base_142672e70 {
    void* vftable;
    ~Base_142672e70() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_142672e70 : public Base_142672e70 {
    char unk08[0x215d0];
    Member_142672e70 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_142672e70();
};

// src: PDB 1.10.155
HttpRequest_142672e70::~HttpRequest_142672e70() {
    vftable = &DAT_14305ffd8;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_142672e70

// @f4 0x142672ed0
namespace f4m_142672ed0 {
extern "C" void FUN_142672d70(void* self);
extern "C" void* DAT_1465a34c0;

struct Cls_142672ed0 {
    uint8_t unk00[0x730];
    void* unk730;
    void* unk738;
    void* unk740;
    uint8_t unk748[0x30];
    void* unk778;
    void* unk780;
    void* unk788;
};

extern "C" void FUN_142672ed0(Cls_142672ed0* self)
{
    void* p = self->unk778;
    if (p != nullptr) {
        reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(p);
        self->unk778 = nullptr;
        self->unk780 = nullptr;
        self->unk788 = nullptr;
    }
    void* q = self->unk730;
    if (q != nullptr) {
        reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(q);
        self->unk730 = nullptr;
        self->unk738 = nullptr;
        self->unk740 = nullptr;
    }
    FUN_142672d70(self);
}
}   // namespace f4m_142672ed0

// @f4 0x142672f40
namespace f4m_142672f40 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
    void* field4;
};

void FUN_142672f40(Object* apArg1)
{
    void* ptr = apArg1->field2;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
        apArg1->field4 = nullptr;
    }
}
}   // namespace f4m_142672f40

// @f4 0x142672f70
namespace f4m_142672f70 {
extern void (*DAT_1465a34c0)(void* p);   // the Bethesda.net free function

namespace bnet
{
namespace _impl
{
    // src: RTTI (bnet::_impl::StdAllocator<T>, reduced)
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
        void deallocate(T* p, size_t) { DAT_1465a34c0(p); }
    };
}
}

typedef std::vector<char, bnet::_impl::StdAllocator<char> > HeapChars;

// Reasoned: a fixed-capacity string whose destructor empties it first (heap vector, length).
struct ClearedString
{
    ~ClearedString()
    {
        if (m_heap.begin() != m_heap.end())
            m_heap.clear();
        m_length = 0;
    }

    HeapChars m_heap;     // 00
    size_t m_length;      // 18
};

// Reasoned: a Bethesda.net record of fixed-capacity strings; only the heap parts matter to its destructor.
struct Record_142672f70
{
    __forceinline ~Record_142672f70() {}

    uint64_t m_id;              // 000
    HeapChars m_s008;           // 008
    char pad020[0x60 - 0x20];
    HeapChars m_s060;           // 060
    char pad078[0x150 - 0x78];
    HeapChars m_s150;           // 150
    char pad168[0x1b0 - 0x168];
    HeapChars m_s1b0;           // 1b0
    char pad1c8[0x210 - 0x1c8];
    HeapChars m_s210;           // 210
    char pad228[0x270 - 0x228];
    HeapChars m_s270;           // 270
    char pad288[0x2c8 - 0x288];
    HeapChars m_s2c8;           // 2c8
    char pad2e0[0x450 - 0x2e0];
    ClearedString m_s450;       // 450
    char pad470[0x490 - 0x470];
    ClearedString m_s490;       // 490
};

// src: reasoned. Destroys the record's strings (the record's destructor).
void FUN_142672f70(Record_142672f70* apRecord)
{
    apRecord->Record_142672f70::~Record_142672f70();
}
}   // namespace f4m_142672f70
