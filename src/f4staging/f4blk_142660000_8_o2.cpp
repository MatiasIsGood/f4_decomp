// src/f4staging/f4blk_142660000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <memory>
#include <new>
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x142668050
namespace f4m_142668050 {
extern "C" {
    extern void* DAT_14305e198;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_142668050 {
    ~Member_142668050() {
        FUN_14260c2a0(this);
    }
};

struct Base_142668050 {
    void* vftable;
    ~Base_142668050() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_142668050 : public Base_142668050 {
    char unk08[0x215d0];
    Member_142668050 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_142668050() {
        vftable = &DAT_14305e198;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_142668050(HttpRequest_142668050* p, unsigned int flags) {
    p->~HttpRequest_142668050();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_142668050

// @f4 0x142668300
namespace f4m_142668300 {
struct TargetObject
{
    uint8_t unk00[0x22648];
    void* unk_22648;
};

struct SubObject
{
    uint8_t unk00[0xa38];
};

extern "C" void* FUN_14267f480(TargetObject* self);

extern "C" void* FUN_142668300(TargetObject* self)
{
    void* ptr = self->unk_22648;

    if (ptr != nullptr)
    {
        return (void*)((uintptr_t)ptr + 0xa38);
    }

    return FUN_14267f480(self);
}
}   // namespace f4m_142668300

// @f4 0x142668320
namespace f4m_142668320 {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* FUN_142668320(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace f4m_142668320

// @f4 0x142668340
namespace f4m_142668340 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* FUN_142668340(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace f4m_142668340

// @f4 0x142668350
namespace f4m_142668350 {
// Answers the block's secondary link.
void* FUN_142668350(void** block)
{
    return block[1];
}
}   // namespace f4m_142668350

// @f4 0x142668360
namespace f4m_142668360 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* FUN_142668360(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace f4m_142668360

// @f4 0x142668370
namespace f4m_142668370 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* FUN_142668370(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_142668370

// @f4 0x142668380
namespace f4m_142668380 {
struct Obj { char m_pad[1]; };
Obj* FUN_142668380(Obj* self) { return (Obj*)((char*)self + 0x810); }
}   // namespace f4m_142668380

// @f4 0x142668390
namespace f4m_142668390 {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void FUN_14264bd50(void*);

void FUN_142668390(Object* apArg1)
{
    FUN_14264bd50(&apArg1->m22658);
}
}   // namespace f4m_142668390

// @f4 0x1426683a0
namespace f4m_1426683a0 {
extern "C" void FUN_14260caf0(void* self);

struct Cls_1426683a0 {
    uint8_t unk00[0x22648];
    uint8_t* unk22648;
};

extern "C" void FUN_1426683a0(Cls_1426683a0* self)
{
    uint8_t* rcx = self->unk22648;
    if (*reinterpret_cast<uint64_t*>(rcx + 0xa30) != 0) {
        return;
    }
    rcx += 0xa28;
    *reinterpret_cast<uint64_t*>(rcx + 8) = 0;
    *reinterpret_cast<uint8_t*>(rcx + 0x10) = 0;
    FUN_14260caf0(rcx);
}
}   // namespace f4m_1426683a0

// @f4 0x1426683d0
namespace f4m_1426683d0 {
struct Obj {
    char m_pad_0x0[0x808];
    void* m_value;
};

void FUN_1426683d0(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_1426683d0

// @f4 0x1426683e0
namespace f4m_1426683e0 {
uint64_t FUN_142667730(uint64_t, uint64_t, uint64_t, uint64_t, uint32_t);

uint64_t FUN_1426683e0(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x22648);
    *reinterpret_cast<uint64_t*>(value1 + 0x808) = arg3;
    FUN_142667730(arg2, arg1 + 0x22648, arg3, arg4, 0);
    return arg2;
}
}   // namespace f4m_1426683e0

// @f4 0x142668430
namespace f4m_142668430 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void FUN_142668430(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace f4m_142668430

// @f4 0x142668590
namespace f4m_142668590 {
void FUN_142668590(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}
}   // namespace f4m_142668590

// @f4 0x1426685a0
namespace f4m_1426685a0 {
struct Object;

struct Object
{
    uint8_t pad0[0x810];
    unsigned char m810; // +0x810
};

void FUN_1425fc200(void*);

void FUN_1426685a0(Object* apArg1)
{
    FUN_1425fc200(&apArg1->m810);
}
}   // namespace f4m_1426685a0

// @f4 0x1426685b0
namespace f4m_1426685b0 {
struct Object_1426685b0
{
    uint32_t* FUN_1426685b0(uint64_t index);

    uint8_t unk00[0x20];
    uint32_t items[1]; // 0x20
};

// The address of the item at the index.
uint32_t* Object_1426685b0::FUN_1426685b0(uint64_t index)
{
    return &items[index];
}
}   // namespace f4m_1426685b0

// @f4 0x1426685c0
namespace f4m_1426685c0 {
void FUN_1425ffab0(void* apThis);

void* FUN_1426685c0(void* apThis)
{
	FUN_1425ffab0(apThis);
	return apThis;
}
}   // namespace f4m_1426685c0

// @f4 0x142668640
namespace f4m_142668640 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_142668640(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142668640

// @f4 0x1426686a0
namespace f4m_1426686a0 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void FUN_142668820(Object* object);

std::unique_ptr<Object, void (*)(Object*)> FUN_1426686a0(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, FUN_142668820);
}
}   // namespace f4m_1426686a0

// @f4 0x1426686d0
namespace f4m_1426686d0 {
// A bnet callback wrapper (a Callback with its handler), as far as used here.
struct CallbackWrapper_1426686d0
{
	void* m_vtable;
};

typedef void* (*AllocateHook_1426686d0)(unsigned long long a_size);
extern AllocateHook_1426686d0 DAT_1465a34b8;

typedef std::unique_ptr<CallbackWrapper_1426686d0, void (*)(CallbackWrapper_1426686d0*)> CallbackPtr_1426686d0;

CallbackWrapper_1426686d0* FUN_142668bf0(void* a_memory, const CallbackWrapper_1426686d0& a_other);
CallbackPtr_1426686d0 FUN_1426686a0(CallbackWrapper_1426686d0* a_wrapper);

// Copies the callback wrapper into a block from the allocation hook and hands it back owned by a unique_ptr
// whose deleter destroys it and frees the block.
CallbackPtr_1426686d0 FUN_1426686d0(const CallbackWrapper_1426686d0& a_other)
{
	void* memory = DAT_1465a34b8(0xe88);
	return FUN_1426686a0(memory ? FUN_142668bf0(memory, a_other) : 0);
}
}   // namespace f4m_1426686d0

// @f4 0x142668730
namespace f4m_142668730 {
// src: PDB 1.10.155

extern "C" void* (*DAT_1465a34b8)(size_t);

struct BaseCb_142668730;
void FUN_1425fdff0(BaseCb_142668730* self, const BaseCb_142668730* other);

struct __declspec(novtable) BaseCb_142668730 {
    virtual ~BaseCb_142668730();
    uint8_t unk08[0xe68];
    __forceinline BaseCb_142668730(const BaseCb_142668730& o) {
        FUN_1425fdff0(this, &o);
    }
};

namespace bnet {
class SessionAuthResult;
class HttpResponseInfo;
class GameAccountLinkFlow;
template <class A, class B> class Callback {};
template <class Cb, class Flow>
class CallbackBind : public BaseCb_142668730 {
public:
    uint64_t f0;
    uint64_t f1;
    uint64_t f2;
    __forceinline CallbackBind(const CallbackBind& o)
        : BaseCb_142668730(o), f0(o.f0), f1(o.f1), f2(o.f2) {}
    virtual ~CallbackBind();
};
}
typedef bnet::CallbackBind<bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>, bnet::GameAccountLinkFlow> BindT_142668730;

struct SharedPtr_142668730;
void FUN_1426686a0(SharedPtr_142668730* self, BindT_142668730* ptr);

struct SharedPtr_142668730 {
    void* p;
    SharedPtr_142668730(BindT_142668730* ptr) { FUN_1426686a0(this, ptr); }
    ~SharedPtr_142668730();
};

SharedPtr_142668730 Create_142668730(const BindT_142668730& src)
{
    void* mem = DAT_1465a34b8(sizeof(BindT_142668730));
    return SharedPtr_142668730(new (mem) BindT_142668730(src));
}
}   // namespace f4m_142668730

// @f4 0x1426687f0
namespace f4m_1426687f0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_1426687f0(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_1426687f0

// @f4 0x142668820
namespace f4m_142668820 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_142668820(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_142668820

// @f4 0x142668850
namespace f4m_142668850 {
extern "C" {
    extern void* DAT_14304e2d8[];
    extern void* DAT_14305e4d8[];
    void FUN_1425fea60(void*);
}

struct MemFnPtr_142668850 {
    uint64_t lo;
    uint64_t hi;
};

struct InnerObj_142668850 {
    uint8_t buf[0xA28];
    InnerObj_142668850() { FUN_1425fea60(this); }
    ~InnerObj_142668850();
};

struct SubA_142668850 {
    uint64_t f0;
    uint64_t f8;
    SubA_142668850() : f0(0), f8(0xFFFFFFFFFFFFFFFFULL) {}
};

struct SubBuf_142668850 {
    uint64_t head;
    uint64_t ptr;
    uint8_t flag;
    uint8_t buf[0x1FF];
    SubBuf_142668850() : ptr(0), flag(0) {}
};

struct CallbackBase_142668850 {
    void* vftable;
    uint64_t id;
    uint8_t flag10;
    uint8_t unk11[7];
    InnerObj_142668850 inner;
    SubA_142668850 subA;
    SubBuf_142668850 subB;
    SubBuf_142668850 subC;

    CallbackBase_142668850()
        : vftable(DAT_14304e2d8), id(0xFFFFFFFFFFFFFFFFULL), flag10(0), inner(), subA(), subB(), subC() {}
    ~CallbackBase_142668850();
};

struct CallbackBind_142668850 : CallbackBase_142668850 {
    void* target;
    MemFnPtr_142668850 fn;

    CallbackBind_142668850(void* t, MemFnPtr_142668850 f) : CallbackBase_142668850(), target(t), fn(f) {
        vftable = DAT_14305e4d8;
    }
};

CallbackBind_142668850 FUN_142668850(void* target, MemFnPtr_142668850 fn) {
    return CallbackBind_142668850(target, fn);
}
}   // namespace f4m_142668850

// @f4 0x142668900
namespace f4m_142668900 {
extern "C" __declspec(dllimport) void* __stdcall FUN_1465a34b8(int);

void FUN_142668bf0(void*, void*);

void FUN_142668900(void* apArg1)
{
    void* result = FUN_1465a34b8(0xe88);
    if (result != 0)
    {
        FUN_142668bf0(result, apArg1);
    }
}
}   // namespace f4m_142668900

// @f4 0x142668930
namespace f4m_142668930 {
// src: PDB 1.10.155

extern "C" void* (*DAT_1465a34b8)(size_t);

struct BaseCb_142668930;
void FUN_1425fdff0(BaseCb_142668930* self, const BaseCb_142668930* other);

struct __declspec(novtable) BaseCb_142668930 {
    virtual ~BaseCb_142668930();
    uint8_t unk08[0xe68];
    __forceinline BaseCb_142668930(const BaseCb_142668930& o) {
        FUN_1425fdff0(this, &o);
    }
};

namespace bnet {
class SessionAuthResult;
class HttpResponseInfo;
class GameAccountLinkFlow;
template <class A, class B> class Callback {};
template <class Cb, class Flow>
class CallbackBind : public BaseCb_142668930 {
public:
    uint64_t f0;
    uint64_t f1;
    uint64_t f2;
    __forceinline CallbackBind(const CallbackBind& o)
        : BaseCb_142668930(o), f0(o.f0), f1(o.f1), f2(o.f2) {}
    virtual ~CallbackBind();
};
}

typedef bnet::CallbackBind<bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>, bnet::GameAccountLinkFlow> BindT_142668930;

BindT_142668930* New_142668930(const BindT_142668930& src)
{
    void* mem = DAT_1465a34b8(sizeof(BindT_142668930));
    return new (mem) BindT_142668930(src);
}
}   // namespace f4m_142668930

// @f4 0x1426689c0
namespace f4m_1426689c0 {
extern void* (*DAT_1465a34b8)(size_t);
class _FUN_1426c74f0 { public: _FUN_1426c74f0(void*,void*,void*,void*,void*); };
_FUN_1426c74f0* FUN_1426689c0(void* first,void* second,void* third,void* const& fourth,void* fifth) {
 return new(DAT_1465a34b8(0x22670)) _FUN_1426c74f0(first,second,third,fourth,fifth);
}
}   // namespace f4m_1426689c0

// @f4 0x142668a50
namespace f4m_142668a50 {
namespace bnet {

class BaseTarget_142668a50 {};
class DerivedSource_142668a50 : public BaseTarget_142668a50 {};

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
bnet::UniquePtr<bnet::BaseTarget_142668a50> FUN_142668a50(
    bnet::UniquePtr<bnet::DerivedSource_142668a50>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_142668a50*))
{
    bnet::UniquePtr<bnet::DerivedSource_142668a50> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_142668a50>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_142668a50>(static_cast<bnet::BaseTarget_142668a50*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_142668a50

// @f4 0x142668a80
namespace f4m_142668a80 {
struct Request142668a80;
// The completion callback.
void FUN_1425fd830(void* result);
// Base constructor: (request, name, callback, context, flags).
void FUN_142668a50(Request142668a80* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request142668a80 {
    Request142668a80* FUN_142668a80(void* name, void* unused, void* context);
};

// Constructor: the base request with FUN_1425fd830 as its callback.
Request142668a80* Request142668a80::FUN_142668a80(void* name, void* unused, void* context)
{
    FUN_142668a50(this, name, FUN_1425fd830, context, 0);
    return this;
}
}   // namespace f4m_142668a80

// @f4 0x142668af0
namespace f4m_142668af0 {
extern const void* const DAT_14305e4d8[];
extern uint8_t* FUN_1425fdff0(uint8_t*, const uint8_t*);

// src: REASONED copy-constructs the base callback, installs its derived table, and copies the three captured words.
uint8_t* CopyBoundCallback_142668af0(uint8_t* dest, const uint8_t* source) {
    FUN_1425fdff0(dest, source);
    *reinterpret_cast<const void* const**>(dest) = DAT_14305e4d8;
    *reinterpret_cast<uint64_t*>(dest + 0xe70) = *reinterpret_cast<const uint64_t*>(source + 0xe70);
    *reinterpret_cast<uint64_t*>(dest + 0xe78) = *reinterpret_cast<const uint64_t*>(source + 0xe78);
    *reinterpret_cast<uint64_t*>(dest + 0xe80) = *reinterpret_cast<const uint64_t*>(source + 0xe80);
    return dest;
}
}   // namespace f4m_142668af0

// @f4 0x142668b50
namespace f4m_142668b50 {
extern "C" {
    extern void* DAT_14304e2d8[];
    extern void* DAT_14305e4d8[];
    void __fastcall FUN_1425fea60(void* p);
}

struct _142668b50_Pair {
    uint64_t a;
    uint64_t b;
};

struct _142668b50_Sub1 {
    uint64_t m00;
    _142668b50_Sub1() : m00((uint64_t)-1) {}
};

struct _142668b50_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _142668b50_Sub2() : m00(0), m08(0) {}
};

struct _142668b50_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint8_t inner18[0xa28];

    _142668b50_Base() {
        vtbl = DAT_14304e2d8;
        m08 = (uint64_t)-1;
        m10 = 0;
        FUN_1425fea60(inner18);
    }
};

struct _142668b50_CallbackBind : public _142668b50_Base {
    uint64_t a40;
    _142668b50_Sub1 s1;
    uint8_t padA50[8];
    _142668b50_Sub2 s2;
    uint8_t padA68[0x200];
    _142668b50_Sub2 s3;
    uint8_t padC78[0x1f8];
    void* target;
    _142668b50_Pair fn;

    _142668b50_CallbackBind(void* tgt, const _142668b50_Pair* method);
};

// Initializes callback wrapper binding target and member pointer pair.
// src: reasoned name
_142668b50_CallbackBind::_142668b50_CallbackBind(void* tgt, const _142668b50_Pair* method)
    : _142668b50_Base()
    , a40(0)
    , target(tgt)
{
    vtbl = DAT_14305e4d8;
    fn = *method;
}
}   // namespace f4m_142668b50

// @f4 0x142668bf0
namespace f4m_142668bf0 {
extern "C" {
    extern void* DAT_14304e2d8[];
    extern void* DAT_14305e4d8[];
    void __fastcall FUN_1425fea60(void* p);
}

struct _142668bf0_Sub1 {
    uint64_t m00;
    _142668bf0_Sub1() : m00((uint64_t)-1) {}
};

struct _142668bf0_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _142668bf0_Sub2() : m00(0), m08(0) {}
};

struct _142668bf0_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint8_t inner18[0xa28];

    _142668bf0_Base(const _142668bf0_Base& o) {
        vtbl = DAT_14304e2d8;
        m08 = o.m08;
        m10 = o.m10;
        FUN_1425fea60(inner18);
    }
};

struct _142668bf0_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _142668bf0_CallbackWrapper : public _142668bf0_Base {
    uint64_t a40;
    _142668bf0_Sub1 s1;
    uint8_t padA50[8];
    _142668bf0_Sub2 s2;
    uint8_t padA68[0x200];
    _142668bf0_Sub2 s3;
    uint8_t padC78[0x1f8];
    _142668bf0_Tail tail;

    _142668bf0_CallbackWrapper(const _142668bf0_CallbackWrapper& o);
};

// Copies callback wrapper base state, default-constructs slots, and copies trailing handle data.
// src: reasoned name
_142668bf0_CallbackWrapper::_142668bf0_CallbackWrapper(const _142668bf0_CallbackWrapper& o)
    : _142668bf0_Base(o)
    , a40(0)
{
    vtbl = DAT_14305e4d8;
    tail = o.tail;
}
}   // namespace f4m_142668bf0

// @f4 0x142668eb0
namespace f4m_142668eb0 {
extern "C" char DAT_14304e2d8;
extern "C" char DAT_143038348;
extern "C" void FUN_1425ff040(void*);

struct Obj
{
    void* m_vtable;
    unsigned __int64 m_f00;
    unsigned __int64 m_f08;
    unsigned __int64 m_f10;
    unsigned __int64 m_f18;
    unsigned __int64 m_f20;
    unsigned __int64 m_f28;
    unsigned __int64 m_f30;
    unsigned __int64 m_f38;
};

// src: PC_PDB_2019 0x142668eb0
void FUN_142668eb0(Obj* self)
{
    try {
        self->m_vtable = &DAT_14304e2d8;
        FUN_1425ff040((char*)self + 24);
        try { self->m_vtable = &DAT_143038348; } catch (...) { self->m_vtable = &DAT_143038348; }
    } catch (...) { self->m_vtable = &DAT_143038348; }
}
}   // namespace f4m_142668eb0

// @f4 0x142668ef0
namespace f4m_142668ef0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_142668ef0(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142668ef0

// @f4 0x142668f50
namespace f4m_142668f50 {
// src: placeholder name FUN_142668f50 (scalar deleting destructor of a CallbackBind<Callback<SessionAuthResult, HttpResponseInfo>> in bnet)
// Scalar deleting destructor written as the real destructor chain: the Callback vtable is stored, the
// bound member is destroyed, then the base step stores the BaseCallback vtable; free when the flag is set.
extern void *DAT_14304e2d8;
extern void *DAT_143038348;
void FUN_1425ff040(void *member);
void FreeDefaultAlignedAllocation(void *memory);

struct BoundMember {
	char storage[1];
	~BoundMember() { FUN_1425ff040(this); }
};

struct BaseStep {
	void *vtable;
	~BaseStep() { vtable = &DAT_143038348; }
};

struct BoundCallback : BaseStep {
	char pad[0x10];
	BoundMember bound;
};

void *FUN_142668f50(BoundCallback *self, unsigned int flags)
{
	self->vtable = &DAT_14304e2d8;
	self->~BoundCallback();
	if (flags & 1)
		FreeDefaultAlignedAllocation(self);
	return self;
}
}   // namespace f4m_142668f50

// @f4 0x142668fb0
namespace f4m_142668fb0 {
void FUN_1426befa0(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_142668fb0(void* apArg1, int apArg2)
{
    FUN_1426befa0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142668fb0

// @f4 0x142668fe0
namespace f4m_142668fe0 {
extern "C" void FUN_1425fd700(void*);
typedef void (*Fn)(void*, void*, void*, void*, void*);
struct Obj {
    uint64_t unk0;
    void* p08;
    uint8_t flag10;
    uint64_t u18;
    uint64_t pad20[(0xa40 - 0x20) / 8];
    void* pA40;
    uint64_t uA48;
    uint64_t padA50[(0xe70 - 0xa50) / 8];
    char* pE70;
    Fn fn;
    int offE80;
};
void FUN_142668fe0(Obj* self) {
    void* r9 = self->pA40;
    if (!self->flag10) {
        FUN_1425fd700(self);
    }
    self->fn(self->pE70 + self->offE80, self->p08, &self->u18, r9, &self->uA48);
}
}   // namespace f4m_142668fe0
