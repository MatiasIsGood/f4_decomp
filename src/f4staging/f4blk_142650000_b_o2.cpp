// src/f4staging/f4blk_142650000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <new>

// @f4 0x14265b060
namespace f4m_14265b060 {
extern "C" {
    extern void* (__fastcall *DAT_1465a34b8)(size_t);
    extern void* DAT_14303b2f8[];
    extern void* DAT_14305c248[];
}

struct _14265b060_Sub1 {
    uint64_t m00;
    _14265b060_Sub1() : m00((uint64_t)-1) {}
};

struct _14265b060_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _14265b060_Sub2() : m00(0), m08(0) {}
};

struct _14265b060_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint64_t p18;
    _14265b060_Sub1 s1;
    uint8_t pad28[8];
    _14265b060_Sub2 s2;
    uint8_t pad40[0x200];
    _14265b060_Sub2 s3;
    uint8_t pad250[0x1f8];

    void* operator new(size_t sz) {
        return DAT_1465a34b8(sz);
    }

    _14265b060_Base(_14265b060_Base& o)
        : vtbl(DAT_14303b2f8), m08(o.m08), m10(o.m10), p18(o.p18), s1(), s2(), s3()
    {
    }
};

struct _14265b060_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _14265b060_CallbackBind : public _14265b060_Base {
    _14265b060_Tail tail;

    _14265b060_CallbackBind(_14265b060_CallbackBind& o)
        : _14265b060_Base(o)
    {
        vtbl = DAT_14305c248;
        tail = o.tail;
    }

    // Clones callback bind object onto the allocator heap.
    // src: reasoned name
    _14265b060_CallbackBind* Clone_14265b060();
};

_14265b060_CallbackBind* _14265b060_CallbackBind::Clone_14265b060() {
    return new _14265b060_CallbackBind(*this);
}
}   // namespace f4m_14265b060

// @f4 0x14265b110
namespace f4m_14265b110 {
extern "C" {
    extern void* (__fastcall *DAT_1465a34b8)(size_t);
    extern void* DAT_14305c1d8[];
    extern void* DAT_14305c210[];
}

struct _14265b110_Zero3 {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
    _14265b110_Zero3() : q0(0), q1(0), q2(0) {}
};

struct _14265b110_Sub1 {
    uint64_t m00;
    _14265b110_Sub1() : m00((uint64_t)-1) {}
};

struct _14265b110_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _14265b110_Sub2() : m00(0), m08(0) {}
};

struct _14265b110_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    _14265b110_Zero3 z;
    _14265b110_Sub1 s1;
    uint8_t pad38[8];
    _14265b110_Sub2 s2;
    uint8_t pad50[0x200];
    _14265b110_Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return DAT_1465a34b8(sz);
    }

    _14265b110_Base(const _14265b110_Base& o)
        : vtbl(DAT_14305c1d8), m08(o.m08), m10(o.m10), z(), s1(), s2(), s3()
    {
    }
};

struct _14265b110_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _14265b110_CallbackBind : public _14265b110_Base {
    _14265b110_Tail tail;

    _14265b110_CallbackBind(const _14265b110_CallbackBind& o)
        : _14265b110_Base(o)
    {
        vtbl = DAT_14305c210;
        tail = o.tail;
    }

    // Clones callback bind object onto the allocator heap.
    // src: reasoned name
    _14265b110_CallbackBind* Clone();
};

_14265b110_CallbackBind* _14265b110_CallbackBind::Clone() {
    return new _14265b110_CallbackBind(*this);
}
}   // namespace f4m_14265b110

// @f4 0x14265b1c0
namespace f4m_14265b1c0 {
extern "C" {
    extern void* (__fastcall *DAT_1465a34b8)(size_t);
    extern void* DAT_14305c1d8[];
    extern void* DAT_14305c210[];
}

struct _14265b1c0_MovePair {
    uint64_t p18;
    uint64_t p20;
    _14265b1c0_MovePair(_14265b1c0_MovePair& o)
        : p18(o.p18), p20(o.p20)
    {
        o.p18 = 0;
        o.p20 = 0;
    }
};

struct _14265b1c0_Sub1 {
    uint64_t m00;
    _14265b1c0_Sub1() : m00((uint64_t)-1) {}
};

struct _14265b1c0_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _14265b1c0_Sub2() : m00(0), m08(0) {}
};

struct _14265b1c0_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    _14265b1c0_MovePair mp;
    uint64_t p28;
    _14265b1c0_Sub1 s1;
    uint8_t pad38[8];
    _14265b1c0_Sub2 s2;
    uint8_t pad50[0x200];
    _14265b1c0_Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return DAT_1465a34b8(sz);
    }

    _14265b1c0_Base(_14265b1c0_Base& o)
        : vtbl(DAT_14305c1d8), m08(o.m08), m10(o.m10), mp(o.mp), p28(o.p28), s1(), s2(), s3()
    {
    }
};

struct _14265b1c0_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _14265b1c0_CallbackBind : public _14265b1c0_Base {
    _14265b1c0_Tail tail;

    _14265b1c0_CallbackBind(_14265b1c0_CallbackBind& o)
        : _14265b1c0_Base(o)
    {
        vtbl = DAT_14305c210;
        tail = o.tail;
    }

    // Move-clones callback bind object onto the allocator heap.
    // src: reasoned name
    _14265b1c0_CallbackBind* MoveClone();
};

_14265b1c0_CallbackBind* _14265b1c0_CallbackBind::MoveClone() {
    return new _14265b1c0_CallbackBind(*this);
}
}   // namespace f4m_14265b1c0

// @f4 0x14265b280
namespace f4m_14265b280 {
extern void* (*DAT_1465a34b8)(size_t);
// Opaque request type; the caller supplies the full allocation extent.
class _FUN_1426c4a60 { public: _FUN_1426c4a60(void*,void*,int,int,void*); };
_FUN_1426c4a60* FUN_14265b280(void* first,void* const& second,const int& third,const int& fourth,void* fifth) {
 return new(DAT_1465a34b8(0x22668)) _FUN_1426c4a60(first,second,third,fourth,fifth);
}
}   // namespace f4m_14265b280

// @f4 0x14265b310
namespace f4m_14265b310 {
extern void* (*DAT_1465a34b8)(size_t size);

class Object_FUN_1426c3f30
{
public:
    Object_FUN_1426c3f30(void* a, void* b, void* c, uint32_t d, void* e);
    static void* operator new(size_t, void* p) { return p; }
    char data[0x22670];
};

Object_FUN_1426c3f30* FUN_14265b310(void* a, void* b, void* c, const uint32_t* d, void* e)
{
    return new (DAT_1465a34b8(sizeof(Object_FUN_1426c3f30))) Object_FUN_1426c3f30(a, b, c, *d, e);
}
}   // namespace f4m_14265b310

// @f4 0x14265b3a0
namespace f4m_14265b3a0 {
namespace bnet {

class BaseTarget_14265b3a0 {};
class DerivedSource_14265b3a0 : public BaseTarget_14265b3a0 {};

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
bnet::UniquePtr<bnet::BaseTarget_14265b3a0> FUN_14265b3a0(
    bnet::UniquePtr<bnet::DerivedSource_14265b3a0>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_14265b3a0*))
{
    bnet::UniquePtr<bnet::DerivedSource_14265b3a0> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_14265b3a0>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_14265b3a0>(static_cast<bnet::BaseTarget_14265b3a0*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_14265b3a0

// @f4 0x14265b3d0
namespace f4m_14265b3d0 {
extern const char DAT_142587520[];
void FUN_14265b3a0(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* FUN_14265b3d0(void* self, void* input, const void*, uintptr_t key)
{
    FUN_14265b3a0(self, input, DAT_142587520, key, 0);
    return self;
}
}   // namespace f4m_14265b3d0

// @f4 0x14265b400
namespace f4m_14265b400 {
namespace bnet {

class BaseTarget_14265b400 {};
class DerivedSource_14265b400 : public BaseTarget_14265b400 {};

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
bnet::UniquePtr<bnet::BaseTarget_14265b400> FUN_14265b400(
    bnet::UniquePtr<bnet::DerivedSource_14265b400>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_14265b400*))
{
    bnet::UniquePtr<bnet::DerivedSource_14265b400> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_14265b400>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_14265b400>(static_cast<bnet::BaseTarget_14265b400*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_14265b400

// @f4 0x14265b430
namespace f4m_14265b430 {
struct Request14265b430;
// The completion callback.
void FUN_14265af30(void* result);
// Base constructor: (request, name, callback, context, flags).
void FUN_14265b400(Request14265b430* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request14265b430 {
    Request14265b430* FUN_14265b430(void* name, void* unused, void* context);
};

// Constructor: the base request with FUN_14265af30 as its callback.
Request14265b430* Request14265b430::FUN_14265b430(void* name, void* unused, void* context)
{
    FUN_14265b400(this, name, FUN_14265af30, context, 0);
    return this;
}
}   // namespace f4m_14265b430

// @f4 0x14265beb0
namespace f4m_14265beb0 {
extern "C" {
    extern void* DAT_14305c1d8;
    extern void* DAT_143038348;
}

struct CallbackBase_14265beb0 {
    void* vftable;
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    ~CallbackBase_14265beb0() {
        vftable = &DAT_143038348;
    }
};

struct Callback_14265beb0 : public CallbackBase_14265beb0 {
    ~Callback_14265beb0();
};

// src: PDB 1.10.155
Callback_14265beb0::~Callback_14265beb0() {
    vftable = &DAT_14305c1d8;
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace f4m_14265beb0

// @f4 0x14265bf00
namespace f4m_14265bf00 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_143038348[];
}

void FUN_14265bf00(void* self)
{
    *(void**)self = DAT_143038348;
}
}   // namespace f4m_14265bf00

// @f4 0x14265bf10
namespace f4m_14265bf10 {
extern "C" {
    extern void* DAT_14305c1d8;
    extern void* DAT_143038348;
}

struct CallbackBase_14265bf10 {
    void* vftable;
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    ~CallbackBase_14265bf10() {
        vftable = &DAT_143038348;
    }
};

struct Callback_14265bf10 : public CallbackBase_14265bf10 {
    ~Callback_14265bf10();
};

// src: PDB 1.10.155
Callback_14265bf10::~Callback_14265bf10() {
    vftable = &DAT_14305c1d8;
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace f4m_14265bf10

// @f4 0x14265bf60
namespace f4m_14265bf60 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_14265bf60(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_14265bf60

// @f4 0x14265bfa0
namespace f4m_14265bfa0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_14265bfa0(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_14265bfa0

// @f4 0x14265bfe0
namespace f4m_14265bfe0 {
struct Resource;

struct ResourceHolder
{
    Resource* resource;
    void (*release)(Resource*);
};

void FUN_14265bfe0(ResourceHolder* holder)
{
    if (holder->release)
        holder->release(holder->resource);
    holder->resource = 0;
}
}   // namespace f4m_14265bfe0
