// src/f4staging/f4blk_142660000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <memory>
#include <new>

// @f4 0x14266a010
namespace f4m_14266a010 {
extern const void* const DAT_14305e918[];
extern uint8_t* FUN_1425fdff0(uint8_t*, const uint8_t*);

// src: REASONED copy-constructs the base callback, installs its derived table, and copies the three captured words.
uint8_t* CopyBoundCallback_14266a010(uint8_t* dest, const uint8_t* source) {
    FUN_1425fdff0(dest, source);
    *reinterpret_cast<const void* const**>(dest) = DAT_14305e918;
    *reinterpret_cast<uint64_t*>(dest + 0xe70) = *reinterpret_cast<const uint64_t*>(source + 0xe70);
    *reinterpret_cast<uint64_t*>(dest + 0xe78) = *reinterpret_cast<const uint64_t*>(source + 0xe78);
    *reinterpret_cast<uint64_t*>(dest + 0xe80) = *reinterpret_cast<const uint64_t*>(source + 0xe80);
    return dest;
}
}   // namespace f4m_14266a010

// @f4 0x14266a070
namespace f4m_14266a070 {
// Constructor of the callback bind that owns a GameAccountExternalLinkConflictResolveFlow result.
// Its object starts with the bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo> base and ends with
// the bnet::CallbackBind<Callback<...>, bnet::GameAccountExternalLinkConflictResolveFlow> vtable the constructor
// installs last.
// src: RTTI (both vtable class keys and their RTTI records are present in the executable)

// Vtables written by the constructor.
extern char DAT_14304e2d8[];   // the Callback base's vtable
extern char DAT_14305e918[];   // this CallbackBind's vtable

// Builds the callback state subobject at offset 0x18.
void FUN_1425fea60(void* state);

// The state subobject at 0x18. The constructor only hands its address to FUN_1425fea60; nothing else is
// modelled because this function never reads or writes it directly.
struct GaeLinkCallbackState {
    uint8_t storage[0xa28];
};

// A fresh handle, reset to zero.
struct GaeLinkHandle {
    int64_t value;
    GaeLinkHandle() : value(0) {}
};

// A handle that starts out invalid.
struct GaeLinkInvalidHandle {
    int64_t value;
    GaeLinkInvalidHandle() : value(-1) {}
};

// A counter together with an enable flag, both cleared.
struct GaeLinkValueWithFlag {
    int64_t value;
    bool flag;
    GaeLinkValueWithFlag() : value(0), flag(false) {}
};

// Two values captured by the bind.
struct GaeLinkCapturedValues {
    void* first;
    void* second;
};

// Head of the object: the Callback base's vtable, request id, bound flag and state.
struct GaeLinkCallbackHead {
    void* vtable;                    // 0x00
    int64_t requestId;               // 0x08
    bool bound;                      // 0x10
    uint8_t unk11;                   // 0x11
    uint8_t unk12;                   // 0x12
    uint8_t unk13;                   // 0x13
    int32_t unk14;                   // 0x14
    GaeLinkCallbackState state;      // 0x18

    GaeLinkCallbackHead()
    {
        requestId = -1;
        bound = false;
        vtable = DAT_14304e2d8;
        FUN_1425fea60(&state);
    }
};

// Bookkeeping members of the bind, from 0xa40 through 0xe68.
struct GaeLinkCallbackFields {
    GaeLinkHandle pendingId;              // 0xa40
    GaeLinkInvalidHandle invalidId;       // 0xa48
    int64_t unkA50;                       // 0xa50
    GaeLinkValueWithFlag stateValue;      // 0xa58
    uint8_t storageA68[0x200];            // 0xa68, not touched by this constructor
    GaeLinkValueWithFlag pendingState;    // 0xc68
    uint8_t storageC78[0x1f8];            // 0xc78, not touched by this constructor

    GaeLinkCallbackFields() : pendingId(), invalidId(), stateValue(), pendingState() {}
};

struct GaeLinkCallbackBind : GaeLinkCallbackHead, GaeLinkCallbackFields {
    void* owner;            // 0xe70
    void* captured0;        // 0xe78
    void* captured1;        // 0xe80

    GaeLinkCallbackBind(void* owner, const GaeLinkCapturedValues* captured);
};

GaeLinkCallbackBind::GaeLinkCallbackBind(void* owner_, const GaeLinkCapturedValues* captured)
    : owner(owner_)
{
    vtable = DAT_14305e918;
    captured0 = captured->first;
    captured1 = captured->second;
}
}   // namespace f4m_14266a070

// @f4 0x14266a110
namespace f4m_14266a110 {
extern "C" {
    extern void* DAT_14304e2d8[];
    extern void* DAT_14305e918[];
    void __fastcall FUN_1425fea60(void* p);
}

struct _14266a110_Sub1 {
    uint64_t m00;
    _14266a110_Sub1() : m00((uint64_t)-1) {}
};

struct _14266a110_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _14266a110_Sub2() : m00(0), m08(0) {}
};

struct _14266a110_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint8_t inner18[0xa28];

    _14266a110_Base(const _14266a110_Base& o) {
        vtbl = DAT_14304e2d8;
        m08 = o.m08;
        m10 = o.m10;
        FUN_1425fea60(inner18);
    }
};

struct _14266a110_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _14266a110_CallbackWrapper : public _14266a110_Base {
    uint64_t a40;
    _14266a110_Sub1 s1;
    uint8_t padA50[8];
    _14266a110_Sub2 s2;
    uint8_t padA68[0x200];
    _14266a110_Sub2 s3;
    uint8_t padC78[0x1f8];
    _14266a110_Tail tail;

    _14266a110_CallbackWrapper(const _14266a110_CallbackWrapper& o);
};

// Copies callback wrapper base state, default-constructs slots, and copies trailing handle data.
// src: reasoned name
_14266a110_CallbackWrapper::_14266a110_CallbackWrapper(const _14266a110_CallbackWrapper& o)
    : _14266a110_Base(o)
    , a40(0)
{
    vtbl = DAT_14305e918;
    tail = o.tail;
}
}   // namespace f4m_14266a110

// @f4 0x14266a390
namespace f4m_14266a390 {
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

// src: PC_PDB_2019 0x14266a390
void FUN_14266a390(Obj* self)
{
    try {
        self->m_vtable = &DAT_14304e2d8;
        FUN_1425ff040((char*)self + 24);
        try { self->m_vtable = &DAT_143038348; } catch (...) { self->m_vtable = &DAT_143038348; }
    } catch (...) { self->m_vtable = &DAT_143038348; }
}
}   // namespace f4m_14266a390

// @f4 0x14266a3d0
namespace f4m_14266a3d0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_14266a3d0(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_14266a3d0

// @f4 0x14266a430
namespace f4m_14266a430 {
// src: placeholder name FUN_14266a430 (scalar deleting destructor of a CallbackBind<Callback<SessionAuthResult, HttpResponseInfo>> in bnet)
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

void *FUN_14266a430(BoundCallback *self, unsigned int flags)
{
	self->vtable = &DAT_14304e2d8;
	self->~BoundCallback();
	if (flags & 1)
		FreeDefaultAlignedAllocation(self);
	return self;
}
}   // namespace f4m_14266a430

// @f4 0x14266a490
namespace f4m_14266a490 {
void FUN_1426befa0(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_14266a490(void* apArg1, int apArg2)
{
    FUN_1426befa0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14266a490

// @f4 0x14266a4c0
namespace f4m_14266a4c0 {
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
void FUN_14266a4c0(Obj* self) {
    void* r9 = self->pA40;
    if (!self->flag10) {
        FUN_1425fd700(self);
    }
    self->fn(self->pE70 + self->offE80, self->p08, &self->u18, r9, &self->uA48);
}
}   // namespace f4m_14266a4c0

// @f4 0x14266a520
namespace f4m_14266a520 {
class CallbackBind_14266a520;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_1425fee70
{
public:
    ~FUN_1425fee70();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_14266a520Ptr
{
public:
    ~CallbackBind_14266a520Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_14266a520* m_ptr;
    void (*m_deleter)(CallbackBind_14266a520*);
};

CallbackBind_14266a520Ptr FUN_142669c00(const CallbackBind_14266a520& source);
FUN_1425fee70 FUN_142669fa0(CallbackBind_14266a520Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x14266a520.
class CallbackBind_14266a520
{
public:
    virtual FUN_1425fee70 Clone() const;
};

// src: PDB 1.10.155 0x14266a520
FUN_1425fee70 CallbackBind_14266a520::Clone() const
{
    return FUN_142669fa0(FUN_142669c00(*this));
}
}   // namespace f4m_14266a520

// @f4 0x14266a580
namespace f4m_14266a580 {
class CallbackBind_14266a580;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_1425fee70
{
public:
    ~FUN_1425fee70();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_14266a580Ptr
{
public:
    ~CallbackBind_14266a580Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_14266a580* m_ptr;
    void (*m_deleter)(CallbackBind_14266a580*);
};

CallbackBind_14266a580Ptr FUN_142669c60(CallbackBind_14266a580& source);
FUN_1425fee70 FUN_142669fa0(CallbackBind_14266a580Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x14266a580.
class CallbackBind_14266a580
{
public:
    virtual FUN_1425fee70 MakePtr();
};

// src: PDB 1.10.155 0x14266a580
FUN_1425fee70 CallbackBind_14266a580::MakePtr()
{
    return FUN_142669fa0(FUN_142669c60(*this));
}
}   // namespace f4m_14266a580

// @f4 0x14266a5e0
namespace f4m_14266a5e0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_14266a5e0(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_14266a5e0

// @f4 0x14266a650
namespace f4m_14266a650 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void FUN_14266a8a0(Object* object);

std::unique_ptr<Object, void (*)(Object*)> FUN_14266a650(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, FUN_14266a8a0);
}
}   // namespace f4m_14266a650

// @f4 0x14266a680
namespace f4m_14266a680 {
void* FUN_14266a9b0(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void FUN_14266a650(void* self, void* value);

void* FUN_14266a680(void* self, void* input, void* settings, void* extra)
{
    void* value = FUN_14266a9b0(input, input, settings, extra, 0);
    FUN_14266a650(self, value);
    return self;
}
}   // namespace f4m_14266a680

// @f4 0x14266a6b0
namespace f4m_14266a6b0 {
void* FUN_14266aa60(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void FUN_14266a650(void* self, void* value);

void* FUN_14266a6b0(void* self, void* input, void* settings, void* extra)
{
    void* value = FUN_14266aa60(input, input, settings, extra, 0);
    FUN_14266a650(self, value);
    return self;
}
}   // namespace f4m_14266a6b0

// @f4 0x14266a6e0
namespace f4m_14266a6e0 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void FUN_14266a8d0(Object* object);

std::unique_ptr<Object, void (*)(Object*)> FUN_14266a6e0(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, FUN_14266a8d0);
}
}   // namespace f4m_14266a6e0

// @f4 0x14266a710
namespace f4m_14266a710 {
// The SDK's allocation hook; the creator's extra arguments are handed on to it.  src: reasoned name
extern void* (*DAT_1465a34b8)(size_t size, void* first, void* second, void* third, int flags);

// The argument passed on to the new object.  src: reasoned name
struct Source {
    char unknown000[1];
};

// The object being created.  src: reasoned name
struct Created {
    char unknown000[0xe88];
};

// Constructs the object in the given memory.  src: reasoned name
Created* FUN_14266b0c0(void* memory, Source* source);

// An owning pointer to the created object.  src: reasoned name
struct OwnedPtr {
    char unknown000[8];
};

// Takes ownership of the created object.  src: reasoned name
OwnedPtr* FUN_14266a6e0(OwnedPtr* owner, Created* created);

// Allocates and constructs the object, then hands it to an owning pointer.
OwnedPtr* FUN_14266a710(OwnedPtr* result, Source* source, void* second, void* third)
{
    void* memory = DAT_1465a34b8(sizeof(Created), source, second, third, 0);
    Created* created = memory ? FUN_14266b0c0(memory, source) : nullptr;
    FUN_14266a6e0(result, created);
    return result;
}
}   // namespace f4m_14266a710

// @f4 0x14266a770
namespace f4m_14266a770 {
// src: PDB 1.10.155

extern "C" void* (*DAT_1465a34b8)(size_t);

struct BaseCb_14266a770;
void FUN_1425fdff0(BaseCb_14266a770* self, const BaseCb_14266a770* other);

struct __declspec(novtable) BaseCb_14266a770 {
    virtual ~BaseCb_14266a770();
    uint8_t unk08[0xe68];
    __forceinline BaseCb_14266a770(const BaseCb_14266a770& o) {
        FUN_1425fdff0(this, &o);
    }
};

namespace bnet {
class SessionAuthResult;
class HttpResponseInfo;
class GameAccountUserCredentialsAuthenticationFlow;
template <class A, class B> class Callback {};
template <class Cb, class Flow>
class CallbackBind : public BaseCb_14266a770 {
public:
    uint64_t f0;
    uint64_t f1;
    uint64_t f2;
    __forceinline CallbackBind(const CallbackBind& o)
        : BaseCb_14266a770(o), f0(o.f0), f1(o.f1), f2(o.f2) {}
    virtual ~CallbackBind();
};
}
typedef bnet::CallbackBind<bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>, bnet::GameAccountUserCredentialsAuthenticationFlow> BindT_14266a770;

struct SharedPtr_14266a770;
void FUN_14266a6e0(SharedPtr_14266a770* self, BindT_14266a770* ptr);

struct SharedPtr_14266a770 {
    void* p;
    SharedPtr_14266a770(BindT_14266a770* ptr) { FUN_14266a6e0(this, ptr); }
    ~SharedPtr_14266a770();
};

SharedPtr_14266a770 Create_14266a770(const BindT_14266a770& src)
{
    void* mem = DAT_1465a34b8(sizeof(BindT_14266a770));
    return SharedPtr_14266a770(new (mem) BindT_14266a770(src));
}
}   // namespace f4m_14266a770

// @f4 0x14266a840
namespace f4m_14266a840 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_14266a840(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_14266a840

// @f4 0x14266a870
namespace f4m_14266a870 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_14266a870(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_14266a870

// @f4 0x14266a8a0
namespace f4m_14266a8a0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_14266a8a0(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_14266a8a0

// @f4 0x14266a8d0
namespace f4m_14266a8d0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_14266a8d0(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_14266a8d0

// @f4 0x14266a900
namespace f4m_14266a900 {
extern "C" {
    extern void* DAT_14304e2d8[];
    extern void* DAT_14305ec90[];
    void FUN_1425fea60(void*);
}

struct MemFnPtr_14266a900 {
    uint64_t lo;
    uint64_t hi;
};

struct InnerObj_14266a900 {
    uint8_t buf[0xA28];
    InnerObj_14266a900() { FUN_1425fea60(this); }
    ~InnerObj_14266a900();
};

struct SubA_14266a900 {
    uint64_t f0;
    uint64_t f8;
    SubA_14266a900() : f0(0), f8(0xFFFFFFFFFFFFFFFFULL) {}
};

struct SubBuf_14266a900 {
    uint64_t head;
    uint64_t ptr;
    uint8_t flag;
    uint8_t buf[0x1FF];
    SubBuf_14266a900() : ptr(0), flag(0) {}
};

struct CallbackBase_14266a900 {
    void* vftable;
    uint64_t id;
    uint8_t flag10;
    uint8_t unk11[7];
    InnerObj_14266a900 inner;
    SubA_14266a900 subA;
    SubBuf_14266a900 subB;
    SubBuf_14266a900 subC;

    CallbackBase_14266a900()
        : vftable(DAT_14304e2d8), id(0xFFFFFFFFFFFFFFFFULL), flag10(0), inner(), subA(), subB(), subC() {}
    ~CallbackBase_14266a900();
};

struct CallbackBind_14266a900 : CallbackBase_14266a900 {
    void* target;
    MemFnPtr_14266a900 fn;

    CallbackBind_14266a900(void* t, MemFnPtr_14266a900 f) : CallbackBase_14266a900(), target(t), fn(f) {
        vftable = DAT_14305ec90;
    }
};

CallbackBind_14266a900 FUN_14266a900(void* target, MemFnPtr_14266a900 fn) {
    return CallbackBind_14266a900(target, fn);
}
}   // namespace f4m_14266a900

// @f4 0x14266a9b0
namespace f4m_14266a9b0 {
extern "C" {
    extern void* (__fastcall *DAT_1465a34b8)(size_t);
    extern void* DAT_14305b578[];
    extern void* DAT_14305ec58[];
}

struct _14266a9b0_Zero3 {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
    _14266a9b0_Zero3() : q0(0), q1(0), q2(0) {}
};

struct _14266a9b0_Sub1 {
    uint64_t m00;
    _14266a9b0_Sub1() : m00((uint64_t)-1) {}
};

struct _14266a9b0_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _14266a9b0_Sub2() : m00(0), m08(0) {}
};

struct _14266a9b0_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    _14266a9b0_Zero3 z;
    _14266a9b0_Sub1 s1;
    uint8_t pad38[8];
    _14266a9b0_Sub2 s2;
    uint8_t pad50[0x200];
    _14266a9b0_Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return DAT_1465a34b8(sz);
    }

    _14266a9b0_Base(const _14266a9b0_Base& o)
        : vtbl(DAT_14305b578), m08(o.m08), m10(o.m10), z(), s1(), s2(), s3()
    {
    }
};

struct _14266a9b0_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _14266a9b0_CallbackBind : public _14266a9b0_Base {
    _14266a9b0_Tail tail;

    _14266a9b0_CallbackBind(const _14266a9b0_CallbackBind& o)
        : _14266a9b0_Base(o)
    {
        vtbl = DAT_14305ec58;
        tail = o.tail;
    }

    // Clones callback bind object onto the allocator heap.
    // src: reasoned name
    _14266a9b0_CallbackBind* Clone();
};

_14266a9b0_CallbackBind* _14266a9b0_CallbackBind::Clone() {
    return new _14266a9b0_CallbackBind(*this);
}
}   // namespace f4m_14266a9b0

// @f4 0x14266aa60
namespace f4m_14266aa60 {
extern "C" {
    extern void* (__fastcall *DAT_1465a34b8)(size_t);
    extern void* DAT_14305b578[];
    extern void* DAT_14305ec58[];
}

struct _14266aa60_MovePair {
    uint64_t p18;
    uint64_t p20;
    _14266aa60_MovePair(_14266aa60_MovePair& o)
        : p18(o.p18), p20(o.p20)
    {
        o.p18 = 0;
        o.p20 = 0;
    }
};

struct _14266aa60_Sub1 {
    uint64_t m00;
    _14266aa60_Sub1() : m00((uint64_t)-1) {}
};

struct _14266aa60_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _14266aa60_Sub2() : m00(0), m08(0) {}
};

struct _14266aa60_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    _14266aa60_MovePair mp;
    uint64_t p28;
    _14266aa60_Sub1 s1;
    uint8_t pad38[8];
    _14266aa60_Sub2 s2;
    uint8_t pad50[0x200];
    _14266aa60_Sub2 s3;
    uint8_t pad260[0x1f8];

    void* operator new(size_t sz) {
        return DAT_1465a34b8(sz);
    }

    _14266aa60_Base(_14266aa60_Base& o)
        : vtbl(DAT_14305b578), m08(o.m08), m10(o.m10), mp(o.mp), p28(o.p28), s1(), s2(), s3()
    {
    }
};

struct _14266aa60_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _14266aa60_CallbackBind : public _14266aa60_Base {
    _14266aa60_Tail tail;

    _14266aa60_CallbackBind(_14266aa60_CallbackBind& o)
        : _14266aa60_Base(o)
    {
        vtbl = DAT_14305ec58;
        tail = o.tail;
    }

    // Move-clones callback bind object onto the allocator heap.
    // src: reasoned name
    _14266aa60_CallbackBind* MoveClone();
};

_14266aa60_CallbackBind* _14266aa60_CallbackBind::MoveClone() {
    return new _14266aa60_CallbackBind(*this);
}
}   // namespace f4m_14266aa60

// @f4 0x14266ab20
namespace f4m_14266ab20 {
extern "C" __declspec(dllimport) void* __stdcall FUN_1465a34b8(int);

void FUN_14266b0c0(void*, void*);

void FUN_14266ab20(void* apArg1)
{
    void* result = FUN_1465a34b8(0xe88);
    if (result != 0)
    {
        FUN_14266b0c0(result, apArg1);
    }
}
}   // namespace f4m_14266ab20

// @f4 0x14266ab50
namespace f4m_14266ab50 {
// src: PDB 1.10.155

extern "C" void* (*DAT_1465a34b8)(size_t);

struct BaseCb_14266ab50;
void FUN_1425fdff0(BaseCb_14266ab50* self, const BaseCb_14266ab50* other);

struct __declspec(novtable) BaseCb_14266ab50 {
    virtual ~BaseCb_14266ab50();
    uint8_t unk08[0xe68];
    __forceinline BaseCb_14266ab50(const BaseCb_14266ab50& o) {
        FUN_1425fdff0(this, &o);
    }
};

namespace bnet {
class SessionAuthResult;
class HttpResponseInfo;
class GameAccountUserCredentialsAuthenticationFlow;
template <class A, class B> class Callback {};
template <class Cb, class Flow>
class CallbackBind : public BaseCb_14266ab50 {
public:
    uint64_t f0;
    uint64_t f1;
    uint64_t f2;
    __forceinline CallbackBind(const CallbackBind& o)
        : BaseCb_14266ab50(o), f0(o.f0), f1(o.f1), f2(o.f2) {}
    virtual ~CallbackBind();
};
}

typedef bnet::CallbackBind<bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>, bnet::GameAccountUserCredentialsAuthenticationFlow> BindT_14266ab50;

BindT_14266ab50* New_14266ab50(const BindT_14266ab50& src)
{
    void* mem = DAT_1465a34b8(sizeof(BindT_14266ab50));
    return new (mem) BindT_14266ab50(src);
}
}   // namespace f4m_14266ab50

// @f4 0x14266abe0
namespace f4m_14266abe0 {
extern void* (*DAT_1465a34b8)(size_t);
// Opaque request type; its constructor is known by address and the caller supplies the full allocation extent.
class _FUN_1426c2f50 { public: _FUN_1426c2f50(void*,void*,void*,int,void*); };
_FUN_1426c2f50* FUN_14266abe0(void* first,void* const& second,void* const& third,const int& fourth,void* fifth) {
 return new(DAT_1465a34b8(0x22668)) _FUN_1426c2f50(first,second,third,fourth,fifth);
}
}   // namespace f4m_14266abe0

// @f4 0x14266ac70
namespace f4m_14266ac70 {
class Obj_FUN_1426c7c50
{
public:
    Obj_FUN_1426c7c50(void* a1, void* a2, void* a3, uint32_t a4, void* a5);
    char storage[0x22670];
};

extern void* (*DAT_1465a34b8)(size_t);

Obj_FUN_1426c7c50* FUN_14266ac70(void* a1, void* const& a2, void* const& a3, const uint32_t& a4, void* a5)
{
    return new (DAT_1465a34b8(sizeof(Obj_FUN_1426c7c50))) Obj_FUN_1426c7c50(a1, a2, a3, a4, a5);
}
}   // namespace f4m_14266ac70

// @f4 0x14266ad00
namespace f4m_14266ad00 {
namespace bnet {

class BaseTarget_14266ad00 {};
class DerivedSource_14266ad00 : public BaseTarget_14266ad00 {};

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
bnet::UniquePtr<bnet::BaseTarget_14266ad00> FUN_14266ad00(
    bnet::UniquePtr<bnet::DerivedSource_14266ad00>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_14266ad00*))
{
    bnet::UniquePtr<bnet::DerivedSource_14266ad00> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_14266ad00>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_14266ad00>(static_cast<bnet::BaseTarget_14266ad00*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_14266ad00

// @f4 0x14266ad30
namespace f4m_14266ad30 {
struct Request14266ad30;
// The completion callback.
void FUN_1426567f0(void* result);
// Base constructor: (request, name, callback, context, flags).
void FUN_14266ad00(Request14266ad30* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request14266ad30 {
    Request14266ad30* FUN_14266ad30(void* name, void* unused, void* context);
};

// Constructor: the base request with FUN_1426567f0 as its callback.
Request14266ad30* Request14266ad30::FUN_14266ad30(void* name, void* unused, void* context)
{
    FUN_14266ad00(this, name, FUN_1426567f0, context, 0);
    return this;
}
}   // namespace f4m_14266ad30

// @f4 0x14266ad60
namespace f4m_14266ad60 {
namespace bnet {

class BaseTarget_14266ad60 {};
class DerivedSource_14266ad60 : public BaseTarget_14266ad60 {};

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
bnet::UniquePtr<bnet::BaseTarget_14266ad60> FUN_14266ad60(
    bnet::UniquePtr<bnet::DerivedSource_14266ad60>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_14266ad60*))
{
    bnet::UniquePtr<bnet::DerivedSource_14266ad60> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_14266ad60>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_14266ad60>(static_cast<bnet::BaseTarget_14266ad60*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_14266ad60

// @f4 0x14266ad90
namespace f4m_14266ad90 {
extern const char DAT_1425fd830[];
void FUN_14266ad60(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* FUN_14266ad90(void* self, void* input, const void*, uintptr_t key)
{
    FUN_14266ad60(self, input, DAT_1425fd830, key, 0);
    return self;
}
}   // namespace f4m_14266ad90

// @f4 0x14266afc0
namespace f4m_14266afc0 {
extern const void* const DAT_14305ec90[];
extern uint8_t* FUN_1425fdff0(uint8_t*, const uint8_t*);

// src: REASONED copy-constructs the base callback, installs its derived table, and copies the three captured words.
uint8_t* CopyBoundCallback_14266afc0(uint8_t* dest, const uint8_t* source) {
    FUN_1425fdff0(dest, source);
    *reinterpret_cast<const void* const**>(dest) = DAT_14305ec90;
    *reinterpret_cast<uint64_t*>(dest + 0xe70) = *reinterpret_cast<const uint64_t*>(source + 0xe70);
    *reinterpret_cast<uint64_t*>(dest + 0xe78) = *reinterpret_cast<const uint64_t*>(source + 0xe78);
    *reinterpret_cast<uint64_t*>(dest + 0xe80) = *reinterpret_cast<const uint64_t*>(source + 0xe80);
    return dest;
}
}   // namespace f4m_14266afc0
