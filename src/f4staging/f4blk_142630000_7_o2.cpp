// src/f4staging/f4blk_142630000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <new>

// @f4 0x142637040
namespace f4m_142637040 {
// The engine allocator the object is obtained from.  src: reasoned name
extern "C" void* (*DAT_1465a34b8)(uint32_t size);

// A large engine object whose first four pointer members are cleared.  src: reasoned name
struct AllocatedObject {
    void* field00;                        // 0x000
    void* field08;                        // 0x008
    void* field10;                        // 0x010
    void* field18;                        // 0x018
    unsigned char remainder[0x5c0 - 0x20];  // 0x020

    AllocatedObject()
        : field00(0)
        , field08(0)
        , field10(0)
        , field18(0)
    {
    }

    static void* operator new(size_t size) { return DAT_1465a34b8((uint32_t)size); }
};

// Allocates and constructs the object.  src: reasoned name
AllocatedObject* FUN_142637040()
{
    return new AllocatedObject();
}
}   // namespace f4m_142637040

// @f4 0x142637080
namespace f4m_142637080 {
struct OwnedBlock_142637080
{
    void* data;       
    void* unk08;      
    void* unk10;      
};

extern void (*DAT_1465a34c0)(void*);

void FUN_142637080(OwnedBlock_142637080* block)
{
    if (block != nullptr)
    {
        if (block->data != nullptr)
        {
            DAT_1465a34c0(block->data);
            block->data = nullptr;
            block->unk08 = nullptr;
            block->unk10 = nullptr;
        }
    }
}
}   // namespace f4m_142637080

// @f4 0x1426370c0
namespace f4m_1426370c0 {
struct MovePair_1426370c0 {
    void* ptr;
    void (*fn)(void*);

    void swap_with(MovePair_1426370c0& other) {
        void (*t_fn)(void*) = other.fn;
        other.fn = fn;
        fn = t_fn;
        void* t_ptr = other.ptr;
        other.ptr = ptr;
        ptr = t_ptr;
    }
};

struct Target_1426370c0 {
    uint64_t unk00;
    uint64_t unk08;
    bool flag;
    MovePair_1426370c0 pair;

    void FUN_1426370c0(MovePair_1426370c0* other);
};

// src: reasoned name (swaps callback pair and invokes old callback)
void Target_1426370c0::FUN_1426370c0(MovePair_1426370c0* other) {
    flag = true;
    other->swap_with(pair);
    if (other->fn) {
        other->fn(other->ptr);
    }
    other->ptr = 0;
}
}   // namespace f4m_1426370c0

// @f4 0x142637110
namespace f4m_142637110 {
namespace bnet {

class BaseTarget_142637110 {};
class DerivedSource_142637110 : public BaseTarget_142637110 {};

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
bnet::UniquePtr<bnet::BaseTarget_142637110> FUN_142637110(
    bnet::UniquePtr<bnet::DerivedSource_142637110>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_142637110*))
{
    bnet::UniquePtr<bnet::DerivedSource_142637110> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_142637110>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_142637110>(static_cast<bnet::BaseTarget_142637110*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_142637110

// @f4 0x142637140
namespace f4m_142637140 {
extern const char DAT_1425fbb30[];
void FUN_142637110(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* FUN_142637140(void* self, void* input, const void*, uintptr_t key)
{
    FUN_142637110(self, input, DAT_1425fbb30, key, 0);
    return self;
}
}   // namespace f4m_142637140

// @f4 0x142637170
namespace f4m_142637170 {
extern "C" void (__fastcall* DAT_1465a34c0)(void* p);

struct _142637170_Item {
    void* a;
    void* b;
    void* c;
    uint8_t tail[0x30];
};

// src: reasoned name
void __fastcall DestroyRange_142637170(_142637170_Item* first, _142637170_Item* last) {
    for (_142637170_Item* it = first; it != last; ++it) {
        if (it && it->a) {
            DAT_1465a34c0(it->a);
            it->a = 0;
            it->b = 0;
            it->c = 0;
        }
    }
}
}   // namespace f4m_142637170

// @f4 0x1426371d0
namespace f4m_1426371d0 {
extern "C" void (__fastcall* DAT_1465a34c0)(void* p);

struct _1426371d0_Item {
    void* a;
    void* b;
    void* c;
    uint8_t tail[0x30];
};

// src: reasoned name
void __fastcall DestroyRange_1426371d0(_1426371d0_Item* first, _1426371d0_Item* last) {
    for (_1426371d0_Item* it = first; it != last; ++it) {
        if (it && it->a) {
            DAT_1465a34c0(it->a);
            it->a = 0;
            it->b = 0;
            it->c = 0;
        }
    }
}
}   // namespace f4m_1426371d0

// @f4 0x142637230
namespace f4m_142637230 {
extern unsigned __int64 DAT_1465a34c0;

// src: reasoned
// Returns a fixed-capacity vector's buffer to the allocator and empties its header.
void ReleaseFixedVectorStorage(unsigned __int64 param1, unsigned __int64 param2, __int64* fields)
{
    if (fields != nullptr && fields[0] != 0)
    {
        ((void (*)(__int64))DAT_1465a34c0)(fields[0]);
        fields[0] = 0;
        fields[1] = 0;
        fields[2] = 0;
    }
}
}   // namespace f4m_142637230

// @f4 0x142637270
namespace f4m_142637270 {
extern void* DAT_1465a34c0;

void FUN_142637270(void* apArg1, void* apArg2)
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
}   // namespace f4m_142637270

// @f4 0x1426372a0
namespace f4m_1426372a0 {
extern void* DAT_1465a34c0;

void FUN_1426372a0(void* apArg1, void* apArg2)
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
}   // namespace f4m_1426372a0

// @f4 0x142637320
namespace f4m_142637320 {
// src: PDB 1.10.155

extern "C" const char DAT_143067ba0[];

struct SmallVec_142637320;
void FUN_14260e0f0(SmallVec_142637320* self, size_t cap);
void FUN_142610640(SmallVec_142637320* self, const char* const* val);

struct SmallVec_142637320 {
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

struct CbSlot_142637320 {
    uint8_t unk00[0x18];
    ~CbSlot_142637320();
};

struct CbBase_142637320 {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual CbSlot_142637320 Clone() const;
};

struct Member215d8_142637320;
void FUN_142674c80(Member215d8_142637320* self);
struct Member215d8_142637320 {
    uint8_t unk00[0x1070];
    Member215d8_142637320() { FUN_142674c80(this); }
    ~Member215d8_142637320();
};

struct HttpRequestBase_142637320;
void FUN_14267e320(HttpRequestBase_142637320* self, const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7);

struct __declspec(novtable) HttpRequestBase_142637320 {
    virtual ~HttpRequestBase_142637320();
    uint8_t unk08[0x1158];
    SmallVec_142637320 headers;
    uint8_t unk11a0[0x20438];
    HttpRequestBase_142637320(const void* globalInfo, uint32_t method, const void* a4, uint32_t a5, bool a7) {
        FUN_14267e320(this, globalInfo, method, a4, a5, a7);
    }
};

struct HttpRequest_142637930 { void AddUserAgentHeader(const void* globalInfo); };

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
class UgcAuthor;
template <class Cb>
class HttpRequest : public HttpRequestBase_142637320 {
public:
    Member215d8_142637320 m_215d8;
    CbSlot_142637320 m_22648;
    uint64_t m_22660;

    HttpRequest(uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_142637320& cb, bool a7);
};
}

template <>
bnet::HttpRequest<bnet::Callback<bnet::UniquePtr<bnet::_impl::FixedVector<bnet::UgcAuthor, 20, 1, bnet::_impl::StdAllocator<bnet::UgcAuthor> > >, bnet::HttpResponseInfo> >::HttpRequest(
    uint32_t method, const void* globalInfo, const void* a4, uint32_t a5, const CbBase_142637320& cb, bool a7)
    : HttpRequestBase_142637320(globalInfo, method, a4, a5, a7)
    , m_215d8()
    , m_22648(cb.Clone())
{
    m_22660 = 0;
    reinterpret_cast<HttpRequest_142637930*>(this)->AddUserAgentHeader(globalInfo);
    headers.PushBack(DAT_143067ba0);
}
}   // namespace f4m_142637320

// @f4 0x1426374b0
namespace f4m_1426374b0 {
struct CbBase_142637320;
extern const char* DAT_1438b88d8;

namespace bnet {
namespace _impl {
template<class T> class StdAllocator;
template<class T, unsigned N, bool Expand, class A> class FixedVector;
}
template<class T> class UniquePtr;
template<class T,class Info> class Callback;
class HttpResponseInfo;
class UgcAuthor;
typedef _impl::FixedVector<UgcAuthor, 20, true, _impl::StdAllocator<UgcAuthor> > UgcAuthorList;
typedef UniquePtr<UgcAuthorList> UgcAuthorResultType;
template<class C> class HttpRequest;
template<> class HttpRequest<Callback<UgcAuthorResultType,HttpResponseInfo> > {
public:
    HttpRequest(unsigned, const void*, const void*, unsigned, const CbBase_142637320&, bool);
    virtual ~HttpRequest();
    void FUN_14267e800();
    void FUN_14267e8f0();
    void FUN_14267eca0(const void* options, bool enabled);
};
typedef HttpRequest<Callback<UgcAuthorResultType,HttpResponseInfo> > UgcListFollowedAuthorRequestBase;
class UgcListFollowedAuthorRequest : public UgcListFollowedAuthorRequestBase {
public:
    UgcListFollowedAuthorRequest(const void* options, const void* service, const CbBase_142637320& callback);
};

// src: RTTI for bnet::UgcListFollowedAuthorRequest and the bound HTTP base constructor.
UgcListFollowedAuthorRequest::UgcListFollowedAuthorRequest(const void* options, const void* service, const CbBase_142637320& callback)
    : UgcListFollowedAuthorRequestBase(6, service, DAT_1438b88d8, 0, callback, false)
{
    FUN_14267e800();
    FUN_14267e8f0();
    FUN_14267eca0(options, true);
}
}
}   // namespace f4m_1426374b0

// @f4 0x142637530
namespace f4m_142637530 {
struct EntryStorage;
void FUN_142637fb0(EntryStorage*);
struct EntryStorage {
    void* begin;
    void* end;
    void* capacityEnd;
    ~EntryStorage() { FUN_142637fb0(this); }
};

struct InlineEntryList {
    EntryStorage heap;
    size_t inlineSize;
    ~InlineEntryList();
};
void FUN_142637c00(InlineEntryList*);
void FUN_142638070(InlineEntryList*);

// src: reasoned from inline and heap element destruction followed by storage release
InlineEntryList::~InlineEntryList() {
    if (heap.begin == heap.end)
        FUN_142637c00(this);
    else
        FUN_142638070(this);
    inlineSize = 0;
}
}   // namespace f4m_142637530

// @f4 0x142637570
namespace f4m_142637570 {
extern "C" {
    extern void* DAT_143055ef8;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_142637570 {
    ~Member_142637570() {
        FUN_14260c2a0(this);
    }
};

struct Base_142637570 {
    void* vftable;
    ~Base_142637570() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_142637570 : public Base_142637570 {
    char unk08[0x215d0];
    Member_142637570 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_142637570();
};

// src: PDB 1.10.155
HttpRequest_142637570::~HttpRequest_142637570() {
    vftable = &DAT_143055ef8;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_142637570

// @f4 0x1426375d0
namespace f4m_1426375d0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_1426375d0(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1426375d0

// @f4 0x142637610
namespace f4m_142637610 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_142637610(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142637610

// @f4 0x142637650
namespace f4m_142637650 {
void FUN_142637fb0();

void FUN_142637650(void)
{
    FUN_142637fb0();
    return;
}
}   // namespace f4m_142637650

// @f4 0x142637660
namespace f4m_142637660 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void FUN_142637660(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_142637660

// @f4 0x142637690
namespace f4m_142637690 {
extern "C" {
    extern void* DAT_143055ef8;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_142637690 {
    ~Member_142637690() {
        FUN_14260c2a0(this);
    }
};

struct Base_142637690 {
    void* vftable;
    ~Base_142637690() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_142637690 : public Base_142637690 {
    char unk08[0x215d0];
    Member_142637690 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_142637690();
};

// src: PDB 1.10.155
HttpRequest_142637690::~HttpRequest_142637690() {
    vftable = &DAT_143055ef8;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_142637690

// @f4 0x1426376f0
namespace f4m_1426376f0 {
struct CallbackOwnedPointer1426376f0 {
    typedef void (*Release)(void*);

    void* object;
    Release release;
};

// src: reasoned name from moving both ownership fields and releasing the old object.
CallbackOwnedPointer1426376f0* MoveCallbackOwnedPointer_1426376f0(CallbackOwnedPointer1426376f0* destination, CallbackOwnedPointer1426376f0* source)
{
    const CallbackOwnedPointer1426376f0::Release sourceRelease = source->release;
    const CallbackOwnedPointer1426376f0::Release previousRelease = destination->release;
    destination->release = sourceRelease;

    void* incoming = source->object;
    source->release = previousRelease;
    void* previous = destination->object;
    destination->object = incoming;

    const CallbackOwnedPointer1426376f0::Release release = source->release;
    source->object = previous;
    if (release) {
        release(previous);
    }
    source->object = nullptr;
    return destination;
}
}   // namespace f4m_1426376f0

// @f4 0x142637780
namespace f4m_142637780 {
extern void FUN_142637c00(void*);
extern void FUN_142638070(void*);
extern void FUN_142637fb0(void*);

struct SBase {
    ~SBase() {
        FUN_142637fb0(this);
    }
};

struct S : SBase {
    void* f0;
    void* f8;
    void* f10;
    void* f18;

    ~S() {
        if (f0 == f8) {
            FUN_142637c00(this);
        } else {
            FUN_142638070(this);
        }
        f18 = nullptr;
    }
};

void* FUN_142637780(S* self, uint32_t flags) {
    self->~S();
    if (flags & 1) {
        ::operator delete(self);
    }
    return self;
}
}   // namespace f4m_142637780

// @f4 0x1426377e0
namespace f4m_1426377e0 {
extern "C" {
    extern void* DAT_143055ef8;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_1426377e0 {
    ~Member_1426377e0() {
        FUN_14260c2a0(this);
    }
};

struct Base_1426377e0 {
    void* vftable;
    ~Base_1426377e0() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_1426377e0 : public Base_1426377e0 {
    char unk08[0x215d0];
    Member_1426377e0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_1426377e0() {
        vftable = &DAT_143055ef8;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_1426377e0(HttpRequest_1426377e0* p, unsigned int flags) {
    p->~HttpRequest_1426377e0();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_1426377e0

// @f4 0x142637860
namespace f4m_142637860 {
// src: reasoned name -- destroys a three-pointer holder through a registered
// cleanup callback and optionally releases the holder's own storage.
void FreeDefaultAlignedAllocation(void* ptr);

typedef void (*CleanupFn)(void*);
extern CleanupFn DAT_1465a34c0;

class Holder {
public:
    void* object;
    void* field08;
    void* field10;

    Holder* destroy(uint32_t flags);
};

Holder* Holder::destroy(uint32_t flags)
{
    if (this->object) {
        DAT_1465a34c0(this->object);
        this->object = nullptr;
        this->field08 = nullptr;
        this->field10 = nullptr;
    }
    if (flags & 1) {
        FreeDefaultAlignedAllocation(this);
    }
    return this;
}
}   // namespace f4m_142637860

// @f4 0x1426378b0
namespace f4m_1426378b0 {
extern "C" {
    extern void* DAT_143055ef8;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_1426378b0 {
    ~Member_1426378b0() {
        FUN_14260c2a0(this);
    }
};

struct Base_1426378b0 {
    void* vftable;
    ~Base_1426378b0() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_1426378b0 : public Base_1426378b0 {
    char unk08[0x215d0];
    Member_1426378b0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_1426378b0() {
        vftable = &DAT_143055ef8;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_1426378b0(HttpRequest_1426378b0* p, unsigned int flags) {
    p->~HttpRequest_1426378b0();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_1426378b0

// @f4 0x142637c00
namespace f4m_142637c00 {
extern "C" void* DAT_1465a34c0;

struct Cls_142637c00 {
    uint8_t unk00[0x18];
    uint64_t count;
    uint8_t unk20[0x48];
};

extern "C" void FUN_142637c00(Cls_142637c00* self)
{
    uint64_t i = 0;
    if (self->count > 0) {
        uint8_t* p = reinterpret_cast<uint8_t*>(self) + 0x20;
        do {
            void* ptr = *reinterpret_cast<void**>(p);
            if (ptr != nullptr) {
                reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(ptr);
                *reinterpret_cast<void**>(p) = nullptr;
                *reinterpret_cast<void**>(p + 8) = nullptr;
                *reinterpret_cast<void**>(p + 0x10) = nullptr;
            }
            ++i;
            p += 0x48;
        } while (i < self->count);
    }
}
}   // namespace f4m_142637c00

// @f4 0x142637c60
namespace f4m_142637c60 {
extern void* FUN_14267f480(void* a1);

class DataContainer {
public:
    void* FUN_142637c60();
};

void* DataContainer::FUN_142637c60()
{
    void* data = *reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(this) + 0x22648);
    if (data != nullptr) {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(data) + 0x258);
    }
    return FUN_14267f480(this);
}
}   // namespace f4m_142637c60

// @f4 0x142637c80
namespace f4m_142637c80 {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* FUN_142637c80(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace f4m_142637c80

// @f4 0x142637ca0
namespace f4m_142637ca0 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* FUN_142637ca0(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace f4m_142637ca0

// @f4 0x142637cb0
namespace f4m_142637cb0 {
// Answers the block's secondary link.
void* FUN_142637cb0(void** block)
{
    return block[1];
}
}   // namespace f4m_142637cb0

// @f4 0x142637cc0
namespace f4m_142637cc0 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* FUN_142637cc0(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace f4m_142637cc0

// @f4 0x142637cd0
namespace f4m_142637cd0 {
// Returns its argument unchanged.
void* FUN_142637cd0(void* object)
{
    return object;
}
}   // namespace f4m_142637cd0

// @f4 0x142637ce0
namespace f4m_142637ce0 {
void* FUN_142637ce0(void* value)
{
    return value;
}
}   // namespace f4m_142637ce0

// @f4 0x142637cf0
namespace f4m_142637cf0 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* FUN_142637cf0(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_142637cf0

// @f4 0x142637d00
namespace f4m_142637d00 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

void* FUN_142637d00(UnkObject* self) {
    return &self->unk30;
}
}   // namespace f4m_142637d00

// @f4 0x142637d10
namespace f4m_142637d10 {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void FUN_14264bd50(void*);

void FUN_142637d10(Object* apArg1)
{
    FUN_14264bd50(&apArg1->m22658);
}
}   // namespace f4m_142637d10

// @f4 0x142637d20
namespace f4m_142637d20 {
class TESForm {
public:
    bool FUN_142637d20();

    void* vtable;
    void* unk08;
};

bool TESForm::FUN_142637d20()
{
    return vtable != unk08;
}
}   // namespace f4m_142637d20

// @f4 0x142637d30
namespace f4m_142637d30 {
void FUN_14260caf0(void* apArg1);

void FUN_142637d30(void* apArg1)
{
    apArg1 = *(void**)((char*)apArg1 + 0x22648);
    if (*(void**)((char*)apArg1 + 0x250) != nullptr)
        return;

    apArg1 = (char*)apArg1 + 0x248;
    *(void**)((char*)apArg1 + 8) = nullptr;
    *((char*)apArg1 + 0x10) = 0;
    FUN_14260caf0(apArg1);
}
}   // namespace f4m_142637d30

// @f4 0x142637d60
namespace f4m_142637d60 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void FUN_142637d60(UnkObject* self, void* value) {
    self->unk28 = value;
}
}   // namespace f4m_142637d60

// @f4 0x142637d70
namespace f4m_142637d70 {
struct Nested {
    uint8_t unknown000[0x28];
    void* unknown028;
};

struct Object {
    uint8_t unknown000[0x22648];
    Nested* unknown22648;
};

void FUN_142637140(void* target, Nested** field, void* value, void* context, int flags);

void* FUN_142637d70(Object* object, void* target, void* value, void* context)
{
    object->unknown22648->unknown028 = value;
    FUN_142637140(target, &object->unknown22648, value, context, 0);
    return target;
}
}   // namespace f4m_142637d70

// @f4 0x142637db0
namespace f4m_142637db0 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void FUN_142637db0(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace f4m_142637db0

// @f4 0x142637f10
namespace f4m_142637f10 {
void FUN_142637f10(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}
}   // namespace f4m_142637f10

// @f4 0x142637f20
namespace f4m_142637f20 {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void FUN_1425fc200(void*);

void FUN_142637f20(Object* apArg1)
{
    FUN_1425fc200(&apArg1->m30);
}
}   // namespace f4m_142637f20

// @f4 0x142637f30
namespace f4m_142637f30 {
// Address of entry a_index in a run of 72-byte entries that starts 0x20 bytes into the owner.
void* FUN_142637f30(void* a_owner, unsigned __int64 a_index)
{
	return static_cast<char*>(a_owner) + 0x20 + a_index * 72;
}
}   // namespace f4m_142637f30

// @f4 0x142637f40
namespace f4m_142637f40 {
extern "C" void (__fastcall* DAT_1465a34c0)(void* p);

struct _142637f40_Item {
    void* a;
    void* b;
    void* c;
    uint8_t tail[0x30];
};

// src: reasoned name
void __fastcall DestroyRange_142637f40(_142637f40_Item* unused, _142637f40_Item* first, _142637f40_Item* last) {
    for (_142637f40_Item* it = first; it != last; ++it) {
        if (it && it->a) {
            DAT_1465a34c0(it->a);
            it->a = 0;
            it->b = 0;
            it->c = 0;
        }
    }
}
}   // namespace f4m_142637f40

// @f4 0x142637fb0
namespace f4m_142637fb0 {
extern "C" void* DAT_1465a34c0;

struct Cls_142637fb0 {
    uint8_t* begin;
    uint8_t* end;
    uint8_t* capacity;
};

extern "C" void FUN_142637fb0(Cls_142637fb0* self)
{
    uint8_t* it = self->begin;
    if (it != nullptr) {
        uint8_t* end = self->end;
        while (it != end) {
            if (it != nullptr) {
                void* p = *reinterpret_cast<void**>(it);
                if (p != nullptr) {
                    reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(p);
                    *reinterpret_cast<void**>(it) = nullptr;
                    *reinterpret_cast<void**>(it + 8) = nullptr;
                    *reinterpret_cast<void**>(it + 0x10) = nullptr;
                }
            }
            it += 0x48;
        }
        reinterpret_cast<void(*)(void*)>(DAT_1465a34c0)(self->begin);
        self->begin = nullptr;
        self->end = nullptr;
        self->capacity = nullptr;
    }
}
}   // namespace f4m_142637fb0
