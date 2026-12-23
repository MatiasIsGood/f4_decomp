// src/f4staging/f4blk_142650000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <memory>
#include <new>
#include <stdint.h>
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x14265a070
namespace f4m_14265a070 {
namespace bnet {

class HttpResponseInfo;

class RequestOutcome
{
public:
    void FUN_1426bfa00(int failed, uint64_t error, const HttpResponseInfo& response);
};

struct FlowContext
{
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8;
    uint64_t unk0c0, unk0c8, unk0d0, unk0d8, unk0e0, unk0e8, unk0f0, unk0f8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1a0, unk1a8, unk1b0, unk1b8;
    uint64_t unk1c0, unk1c8, unk1d0, unk1d8, unk1e0, unk1e8, unk1f0, unk1f8;
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278;
    uint64_t unk280, unk288, unk290, unk298, unk2a0, unk2a8, unk2b0, unk2b8;
    uint64_t unk2c0, unk2c8, unk2d0, unk2d8, unk2e0, unk2e8, unk2f0, unk2f8;
    uint64_t unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338;
    uint64_t unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378;
    uint64_t unk380, unk388, unk390, unk398, unk3a0, unk3a8, unk3b0, unk3b8;
    uint64_t unk3c0, unk3c8, unk3d0, unk3d8, unk3e0, unk3e8, unk3f0, unk3f8;
    uint64_t unk400, unk408, unk410, unk418, unk420, unk428, unk430, unk438;
    uint64_t unk440, unk448, unk450, unk458, unk460, unk468, unk470, unk478;
    uint64_t unk480, unk488, unk490, unk498, unk4a0, unk4a8, unk4b0, unk4b8;
    uint64_t unk4c0, unk4c8, unk4d0, unk4d8, unk4e0, unk4e8, unk4f0, unk4f8;
    uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538;
    uint64_t unk540, unk548, unk550, unk558, unk560, unk568, unk570, unk578;
    uint64_t unk580, unk588, unk590, unk598, unk5a0, unk5a8, unk5b0, unk5b8;
    uint64_t unk5c0, unk5c8, unk5d0, unk5d8, unk5e0, unk5e8, unk5f0, unk5f8;
    uint64_t unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638;
    uint64_t unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678;
    uint64_t unk680, unk688, unk690, unk698, unk6a0, unk6a8, unk6b0, unk6b8;
    uint64_t unk6c0, unk6c8, unk6d0, unk6d8, unk6e0, unk6e8, unk6f0, unk6f8;
    uint64_t unk700, unk708, unk710, unk718, unk720, unk728, unk730, unk738;
    uint64_t unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778;
    uint64_t unk780, unk788, unk790, unk798, unk7a0, unk7a8, unk7b0, unk7b8;
    uint64_t unk7c0, unk7c8, unk7d0, unk7d8, unk7e0, unk7e8, unk7f0, unk7f8;
    uint64_t unk800, unk808, unk810, unk818, unk820, unk828, unk830, unk838;
    uint64_t unk840, unk848, unk850, unk858, unk860, unk868, unk870, unk878;
    uint64_t unk880, unk888, unk890, unk898, unk8a0, unk8a8, unk8b0, unk8b8;
    uint64_t unk8c0, unk8c8, unk8d0, unk8d8, unk8e0, unk8e8, unk8f0, unk8f8;
    uint64_t unk900, unk908, unk910, unk918, unk920, unk928, unk930, unk938;
    uint64_t unk940, unk948, unk950, unk958, unk960, unk968, unk970, unk978;
    uint64_t unk980, unk988;
    RequestOutcome outcome;         // 0x990
};

class AuthenticationFlow
{
public:
    void FUN_14265a070(uint64_t requestId, void* requestResult, uint64_t error, const HttpResponseInfo& response);

private:
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038;
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8;
    uint64_t unk0c0, unk0c8, unk0d0, unk0d8, unk0e0, unk0e8, unk0f0, unk0f8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140;
    FlowContext* context;       // 0x148
};

// Completion of the entitlement update that the flow sends before it goes on: notes the outcome in the context.
void AuthenticationFlow::FUN_14265a070(uint64_t, void*, uint64_t error, const HttpResponseInfo& response)
{
    if (context)
        context->outcome.FUN_1426bfa00(error != 0, error, response);
}

}
}   // namespace f4m_14265a070

// @f4 0x14265a0b0
namespace f4m_14265a0b0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_14265a0b0(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_14265a0b0

// @f4 0x14265a0f0
namespace f4m_14265a0f0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_14265a0f0(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_14265a0f0

// @f4 0x14265a130
namespace f4m_14265a130 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_14265a130(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_14265a130

// @f4 0x14265a190
namespace f4m_14265a190 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void FUN_14265a310(Object* object);

std::unique_ptr<Object, void (*)(Object*)> FUN_14265a190(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, FUN_14265a310);
}
}   // namespace f4m_14265a190

// @f4 0x14265a1c0
namespace f4m_14265a1c0 {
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
Created* FUN_14265a6d0(void* memory, Source* source);

// An owning pointer to the created object.  src: reasoned name
struct OwnedPtr {
    char unknown000[8];
};

// Takes ownership of the created object.  src: reasoned name
OwnedPtr* FUN_14265a190(OwnedPtr* owner, Created* created);

// Allocates and constructs the object, then hands it to an owning pointer.
OwnedPtr* FUN_14265a1c0(OwnedPtr* result, Source* source, void* second, void* third)
{
    void* memory = DAT_1465a34b8(sizeof(Created), source, second, third, 0);
    Created* created = memory ? FUN_14265a6d0(memory, source) : nullptr;
    FUN_14265a190(result, created);
    return result;
}
}   // namespace f4m_14265a1c0

// @f4 0x14265a220
namespace f4m_14265a220 {
// src: PDB 1.10.155

extern "C" void* (*DAT_1465a34b8)(size_t);

struct BaseCb_14265a220;
void FUN_1425fdff0(BaseCb_14265a220* self, const BaseCb_14265a220* other);

struct __declspec(novtable) BaseCb_14265a220 {
    virtual ~BaseCb_14265a220();
    uint8_t unk08[0xe68];
    __forceinline BaseCb_14265a220(const BaseCb_14265a220& o) {
        FUN_1425fdff0(this, &o);
    }
};

namespace bnet {
class SessionAuthResult;
class HttpResponseInfo;
class GameCodeAuthenticationFlow;
template <class A, class B> class Callback {};
template <class Cb, class Flow>
class CallbackBind : public BaseCb_14265a220 {
public:
    uint64_t f0;
    uint64_t f1;
    uint64_t f2;
    __forceinline CallbackBind(const CallbackBind& o)
        : BaseCb_14265a220(o), f0(o.f0), f1(o.f1), f2(o.f2) {}
    virtual ~CallbackBind();
};
}
typedef bnet::CallbackBind<bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>, bnet::GameCodeAuthenticationFlow> BindT_14265a220;

struct SharedPtr_14265a220;
void FUN_14265a190(SharedPtr_14265a220* self, BindT_14265a220* ptr);

struct SharedPtr_14265a220 {
    void* p;
    SharedPtr_14265a220(BindT_14265a220* ptr) { FUN_14265a190(this, ptr); }
    ~SharedPtr_14265a220();
};

SharedPtr_14265a220 Create_14265a220(const BindT_14265a220& src)
{
    void* mem = DAT_1465a34b8(sizeof(BindT_14265a220));
    return SharedPtr_14265a220(new (mem) BindT_14265a220(src));
}
}   // namespace f4m_14265a220

// @f4 0x14265a2e0
namespace f4m_14265a2e0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_14265a2e0(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_14265a2e0

// @f4 0x14265a310
namespace f4m_14265a310 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_14265a310(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_14265a310

// @f4 0x14265a340
namespace f4m_14265a340 {
extern "C" {
    extern void* DAT_14304e2d8[];
    extern void* DAT_14305bda8[];
    void FUN_1425fea60(void*);
}

struct MemFnPtr_14265a340 {
    uint64_t lo;
    uint64_t hi;
};

struct InnerObj_14265a340 {
    uint8_t buf[0xA28];
    InnerObj_14265a340() { FUN_1425fea60(this); }
    ~InnerObj_14265a340();
};

struct SubA_14265a340 {
    uint64_t f0;
    uint64_t f8;
    SubA_14265a340() : f0(0), f8(0xFFFFFFFFFFFFFFFFULL) {}
};

struct SubBuf_14265a340 {
    uint64_t head;
    uint64_t ptr;
    uint8_t flag;
    uint8_t buf[0x1FF];
    SubBuf_14265a340() : ptr(0), flag(0) {}
};

struct CallbackBase_14265a340 {
    void* vftable;
    uint64_t id;
    uint8_t flag10;
    uint8_t unk11[7];
    InnerObj_14265a340 inner;
    SubA_14265a340 subA;
    SubBuf_14265a340 subB;
    SubBuf_14265a340 subC;

    CallbackBase_14265a340()
        : vftable(DAT_14304e2d8), id(0xFFFFFFFFFFFFFFFFULL), flag10(0), inner(), subA(), subB(), subC() {}
    ~CallbackBase_14265a340();
};

struct CallbackBind_14265a340 : CallbackBase_14265a340 {
    void* target;
    MemFnPtr_14265a340 fn;

    CallbackBind_14265a340(void* t, MemFnPtr_14265a340 f) : CallbackBase_14265a340(), target(t), fn(f) {
        vftable = DAT_14305bda8;
    }
};

CallbackBind_14265a340 FUN_14265a340(void* target, MemFnPtr_14265a340 fn) {
    return CallbackBind_14265a340(target, fn);
}
}   // namespace f4m_14265a340

// @f4 0x14265a3f0
namespace f4m_14265a3f0 {
extern "C" __declspec(dllimport) void* __stdcall FUN_1465a34b8(int);

void FUN_14265a6d0(void*, void*);

void FUN_14265a3f0(void* apArg1)
{
    void* result = FUN_1465a34b8(0xe88);
    if (result != 0)
    {
        FUN_14265a6d0(result, apArg1);
    }
}
}   // namespace f4m_14265a3f0

// @f4 0x14265a420
namespace f4m_14265a420 {
// src: PDB 1.10.155

extern "C" void* (*DAT_1465a34b8)(size_t);

struct BaseCb_14265a420;
void FUN_1425fdff0(BaseCb_14265a420* self, const BaseCb_14265a420* other);

struct __declspec(novtable) BaseCb_14265a420 {
    virtual ~BaseCb_14265a420();
    uint8_t unk08[0xe68];
    __forceinline BaseCb_14265a420(const BaseCb_14265a420& o) {
        FUN_1425fdff0(this, &o);
    }
};

namespace bnet {
class SessionAuthResult;
class HttpResponseInfo;
class GameCodeAuthenticationFlow;
template <class A, class B> class Callback {};
template <class Cb, class Flow>
class CallbackBind : public BaseCb_14265a420 {
public:
    uint64_t f0;
    uint64_t f1;
    uint64_t f2;
    __forceinline CallbackBind(const CallbackBind& o)
        : BaseCb_14265a420(o), f0(o.f0), f1(o.f1), f2(o.f2) {}
    virtual ~CallbackBind();
};
}

typedef bnet::CallbackBind<bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>, bnet::GameCodeAuthenticationFlow> BindT_14265a420;

BindT_14265a420* New_14265a420(const BindT_14265a420& src)
{
    void* mem = DAT_1465a34b8(sizeof(BindT_14265a420));
    return new (mem) BindT_14265a420(src);
}
}   // namespace f4m_14265a420

// @f4 0x14265a4b0
namespace f4m_14265a4b0 {
struct GlobalInfo;
class GameCodeAuthRequest {
public:
    GameCodeAuthRequest(GlobalInfo &, char *, char *, void *);
};
extern void* (*DAT_1465a34b8)(size_t);

// src: reasoned from the allocation and GameCodeAuthRequest constructor
GameCodeAuthRequest* CreateGameCodeAuthRequest(GlobalInfo & first, char * const& second, char * const& third, void * fourth) {
    void* storage = DAT_1465a34b8(140912);
    return new (storage) GameCodeAuthRequest(first, second, third, fourth);
}
}   // namespace f4m_14265a4b0

// @f4 0x14265a530
namespace f4m_14265a530 {
namespace bnet {

class BaseTarget_14265a530 {};
class DerivedSource_14265a530 : public BaseTarget_14265a530 {};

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
bnet::UniquePtr<bnet::BaseTarget_14265a530> FUN_14265a530(
    bnet::UniquePtr<bnet::DerivedSource_14265a530>&& ptr,
    void (*newDeleter)(bnet::BaseTarget_14265a530*))
{
    bnet::UniquePtr<bnet::DerivedSource_14265a530> tmp(static_cast<bnet::UniquePtr<bnet::DerivedSource_14265a530>&&>(ptr));
    return bnet::UniquePtr<bnet::BaseTarget_14265a530>(static_cast<bnet::BaseTarget_14265a530*>(tmp.Release()), newDeleter);
}
}   // namespace f4m_14265a530

// @f4 0x14265a560
namespace f4m_14265a560 {
extern const char DAT_1425fd830[];
void FUN_14265a530(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* FUN_14265a560(void* self, void* input, const void*, uintptr_t key)
{
    FUN_14265a530(self, input, DAT_1425fd830, key, 0);
    return self;
}
}   // namespace f4m_14265a560

// @f4 0x14265a5d0
namespace f4m_14265a5d0 {
extern const void* const DAT_14305bda8[];
extern uint8_t* FUN_1425fdff0(uint8_t*, const uint8_t*);

// src: REASONED copy-constructs the base callback, installs its derived table, and copies the three captured words.
uint8_t* CopyBoundCallback_14265a5d0(uint8_t* dest, const uint8_t* source) {
    FUN_1425fdff0(dest, source);
    *reinterpret_cast<const void* const**>(dest) = DAT_14305bda8;
    *reinterpret_cast<uint64_t*>(dest + 0xe70) = *reinterpret_cast<const uint64_t*>(source + 0xe70);
    *reinterpret_cast<uint64_t*>(dest + 0xe78) = *reinterpret_cast<const uint64_t*>(source + 0xe78);
    *reinterpret_cast<uint64_t*>(dest + 0xe80) = *reinterpret_cast<const uint64_t*>(source + 0xe80);
    return dest;
}
}   // namespace f4m_14265a5d0

// @f4 0x14265a630
namespace f4m_14265a630 {
extern "C" {
    extern void* DAT_14304e2d8[];
    extern void* DAT_14305bda8[];
    void __fastcall FUN_1425fea60(void* p);
}

struct _14265a630_Pair {
    uint64_t a;
    uint64_t b;
};

struct _14265a630_Sub1 {
    uint64_t m00;
    _14265a630_Sub1() : m00((uint64_t)-1) {}
};

struct _14265a630_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _14265a630_Sub2() : m00(0), m08(0) {}
};

struct _14265a630_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint8_t inner18[0xa28];

    _14265a630_Base() {
        vtbl = DAT_14304e2d8;
        m08 = (uint64_t)-1;
        m10 = 0;
        FUN_1425fea60(inner18);
    }
};

struct _14265a630_CallbackBind : public _14265a630_Base {
    uint64_t a40;
    _14265a630_Sub1 s1;
    uint8_t padA50[8];
    _14265a630_Sub2 s2;
    uint8_t padA68[0x200];
    _14265a630_Sub2 s3;
    uint8_t padC78[0x1f8];
    void* target;
    _14265a630_Pair fn;

    _14265a630_CallbackBind(void* tgt, const _14265a630_Pair* method);
};

// Initializes callback wrapper binding target and member pointer pair.
// src: reasoned name
_14265a630_CallbackBind::_14265a630_CallbackBind(void* tgt, const _14265a630_Pair* method)
    : _14265a630_Base()
    , a40(0)
    , target(tgt)
{
    vtbl = DAT_14305bda8;
    fn = *method;
}
}   // namespace f4m_14265a630

// @f4 0x14265a6d0
namespace f4m_14265a6d0 {
extern "C" {
    extern void* DAT_14304e2d8[];
    extern void* DAT_14305bda8[];
    void __fastcall FUN_1425fea60(void* p);
}

struct _14265a6d0_Sub1 {
    uint64_t m00;
    _14265a6d0_Sub1() : m00((uint64_t)-1) {}
};

struct _14265a6d0_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _14265a6d0_Sub2() : m00(0), m08(0) {}
};

struct _14265a6d0_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint8_t inner18[0xa28];

    _14265a6d0_Base(const _14265a6d0_Base& o) {
        vtbl = DAT_14304e2d8;
        m08 = o.m08;
        m10 = o.m10;
        FUN_1425fea60(inner18);
    }
};

struct _14265a6d0_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _14265a6d0_CallbackWrapper : public _14265a6d0_Base {
    uint64_t a40;
    _14265a6d0_Sub1 s1;
    uint8_t padA50[8];
    _14265a6d0_Sub2 s2;
    uint8_t padA68[0x200];
    _14265a6d0_Sub2 s3;
    uint8_t padC78[0x1f8];
    _14265a6d0_Tail tail;

    _14265a6d0_CallbackWrapper(const _14265a6d0_CallbackWrapper& o);
};

// Copies callback wrapper base state, default-constructs slots, and copies trailing handle data.
// src: reasoned name
_14265a6d0_CallbackWrapper::_14265a6d0_CallbackWrapper(const _14265a6d0_CallbackWrapper& o)
    : _14265a6d0_Base(o)
    , a40(0)
{
    vtbl = DAT_14305bda8;
    tail = o.tail;
}
}   // namespace f4m_14265a6d0

// @f4 0x14265a980
namespace f4m_14265a980 {
extern "C" char DAT_14304e2d8;
extern "C" char DAT_143038348;
extern "C" void FUN_1425ff040(void*);

struct Obj
{
    void* m_vtable;
    unsigned __int64 m_f08;
    unsigned __int64 m_f10;
    unsigned __int64 m_sub;
    unsigned __int64 m_f20;
    unsigned __int64 m_f28;
    unsigned __int64 m_f30;
};

// src: PC_PDB_2019 0x14265a980
void FUN_14265a980(Obj* self)
{
    try {
        self->m_vtable = &DAT_14304e2d8;
        FUN_1425ff040((char*)self + 0x18);
        try { self->m_vtable = &DAT_143038348; } catch (...) { }
    } catch (...) { self->m_vtable = &DAT_143038348; }
}
}   // namespace f4m_14265a980

// @f4 0x14265a9c0
namespace f4m_14265a9c0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_14265a9c0(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_14265a9c0

// @f4 0x14265aa20
namespace f4m_14265aa20 {
// src: placeholder name FUN_14265aa20 (scalar deleting destructor of a CallbackBind<Callback<SessionAuthResult, HttpResponseInfo>> in bnet)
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

void *FUN_14265aa20(BoundCallback *self, unsigned int flags)
{
	self->vtable = &DAT_14304e2d8;
	self->~BoundCallback();
	if (flags & 1)
		FreeDefaultAlignedAllocation(self);
	return self;
}
}   // namespace f4m_14265aa20

// @f4 0x14265aa80
namespace f4m_14265aa80 {
void FUN_1426befa0(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_14265aa80(void* apArg1, int apArg2)
{
    FUN_1426befa0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14265aa80

// @f4 0x14265aab0
namespace f4m_14265aab0 {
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
void FUN_14265aab0(Obj* self) {
    void* r9 = self->pA40;
    if (!self->flag10) {
        FUN_1425fd700(self);
    }
    self->fn(self->pE70 + self->offE80, self->p08, &self->u18, r9, &self->uA48);
}
}   // namespace f4m_14265aab0

// @f4 0x14265ab10
namespace f4m_14265ab10 {
class CallbackBind_14265ab10;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_1425fee70
{
public:
    ~FUN_1425fee70();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_14265ab10Ptr
{
public:
    ~CallbackBind_14265ab10Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_14265ab10* m_ptr;
    void (*m_deleter)(CallbackBind_14265ab10*);
};

CallbackBind_14265ab10Ptr FUN_14265a1c0(const CallbackBind_14265ab10& source);
FUN_1425fee70 FUN_14265a560(CallbackBind_14265ab10Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x14265ab10.
class CallbackBind_14265ab10
{
public:
    virtual FUN_1425fee70 Clone() const;
};

// src: PDB 1.10.155 0x14265ab10
FUN_1425fee70 CallbackBind_14265ab10::Clone() const
{
    return FUN_14265a560(FUN_14265a1c0(*this));
}
}   // namespace f4m_14265ab10

// @f4 0x14265ab70
namespace f4m_14265ab70 {
class CallbackBind_14265ab70;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_1425fee70
{
public:
    ~FUN_1425fee70();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_14265ab70Ptr
{
public:
    ~CallbackBind_14265ab70Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_14265ab70* m_ptr;
    void (*m_deleter)(CallbackBind_14265ab70*);
};

CallbackBind_14265ab70Ptr FUN_14265a220(CallbackBind_14265ab70& source);
FUN_1425fee70 FUN_14265a560(CallbackBind_14265ab70Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x14265ab70.
class CallbackBind_14265ab70
{
public:
    virtual FUN_1425fee70 MakePtr();
};

// src: PDB 1.10.155 0x14265ab70
FUN_1425fee70 CallbackBind_14265ab70::MakePtr()
{
    return FUN_14265a560(FUN_14265a220(*this));
}
}   // namespace f4m_14265ab70

// @f4 0x14265abd0
namespace f4m_14265abd0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_14265abd0(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_14265abd0

// @f4 0x14265ac70
namespace f4m_14265ac70 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void FUN_14265af60(Object* object);

std::unique_ptr<Object, void (*)(Object*)> FUN_14265ac70(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, FUN_14265af60);
}
}   // namespace f4m_14265ac70

// @f4 0x14265aca0
namespace f4m_14265aca0 {
extern void* (*DAT_1465a34b8)(size_t a_size);  // bnet SDK allocator hook

namespace bnet_std
{
	struct void_t
	{
	};
}

namespace bnet
{
	class HttpResponseInfo;
	class __virtual_inheritance UnlinkAccountFlow;

	template <class R, class A>
	class Callback;

	// Owning handle to a heap callback.
	template <class R, class A>
	class CallbackPtr
	{
	public:
		~CallbackPtr();

		Callback<R, A>* callback;  // 00
	};

	// A fixed text buffer with its length.
	template <size_t N>
	struct FixedText
	{
		FixedText() : length(0) { text[0] = 0; }

		uint64_t length;   // 00
		char     text[N];  // 08
	};

	template <class R, class A>
	class Callback  // src: RTTI
	{
	public:
		Callback(const Callback& a_rhs) :
			context(a_rhs.context),
			enabled(a_rhs.enabled),
			unk18(0),
			requestID(static_cast<uint64_t>(-1))
		{
		}

		virtual ~Callback();
		virtual R Invoke(const A& a_arg) = 0;
		virtual CallbackPtr<R, A> Clone() const = 0;

		static void* operator new(size_t a_size) throw() { return DAT_1465a34b8(a_size); }
		static void operator delete(void* a_ptr);

		uint64_t       context;    // 008
		bool           enabled;    // 010
		uint64_t       unk18;      // 018
		uint64_t       requestID;  // 020
		uint64_t       unk28;      // 028
		FixedText<0x208> name;     // 030
		FixedText<0x200> detail;   // 240
	};

	template <class CB, class T>
	class CallbackBind;

	template <class R, class A, class T>
	class CallbackBind<Callback<R, A>, T> : public Callback<R, A>  // src: RTTI
	{
	public:
		typedef R (T::*Method)(const A&);

		CallbackBind(const CallbackBind& a_rhs) :
			Callback<R, A>(a_rhs),
			target(a_rhs.target),
			method(a_rhs.method)
		{
		}

		virtual R Invoke(const A& a_arg);
		virtual CallbackPtr<R, A> Clone() const;

		T*     target;  // 448
		Method method;  // 450
	};

	// Wraps a heap callback in an owning handle.
	CallbackPtr<bnet_std::void_t, HttpResponseInfo> FUN_14265ac70(Callback<bnet_std::void_t, HttpResponseInfo>* a_callback);

	typedef CallbackBind<Callback<bnet_std::void_t, HttpResponseInfo>, UnlinkAccountFlow> UnlinkResponseCallback;

	// src: reasoned - heap copy of an UnlinkAccountFlow HTTP response callback (RTTI names the classes)
	CallbackPtr<bnet_std::void_t, HttpResponseInfo> FUN_14265aca0(const UnlinkResponseCallback& a_callback)
	{
		return FUN_14265ac70(new UnlinkResponseCallback(a_callback));
	}
}
}   // namespace f4m_14265aca0

// @f4 0x14265ad60
namespace f4m_14265ad60 {
void* FUN_14265b060(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void FUN_14265ac70(void* self, void* value);

void* FUN_14265ad60(void* self, void* input, void* settings, void* extra)
{
    void* value = FUN_14265b060(input, input, settings, extra, 0);
    FUN_14265ac70(self, value);
    return self;
}
}   // namespace f4m_14265ad60

// @f4 0x14265ad90
namespace f4m_14265ad90 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void FUN_14265af90(Object* object);

std::unique_ptr<Object, void (*)(Object*)> FUN_14265ad90(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, FUN_14265af90);
}
}   // namespace f4m_14265ad90

// @f4 0x14265adc0
namespace f4m_14265adc0 {
void* FUN_14265b110(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void FUN_14265ad90(void* self, void* value);

void* FUN_14265adc0(void* self, void* input, void* settings, void* extra)
{
    void* value = FUN_14265b110(input, input, settings, extra, 0);
    FUN_14265ad90(self, value);
    return self;
}
}   // namespace f4m_14265adc0

// @f4 0x14265adf0
namespace f4m_14265adf0 {
void* FUN_14265b1c0(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void FUN_14265ad90(void* self, void* value);

void* FUN_14265adf0(void* self, void* input, void* settings, void* extra)
{
    void* value = FUN_14265b1c0(input, input, settings, extra, 0);
    FUN_14265ad90(self, value);
    return self;
}
}   // namespace f4m_14265adf0

// @f4 0x14265ae50
namespace f4m_14265ae50 {
// src: placeholder name FUN_14265ae50 (no PDB entry for this address)
// A Bethesda.net callback object's reset of its owning pointer (custom deleter): move the pointer and its
// deleter into a local, release the pointer through the deleter, and let the local's destructor run the
// deleter once more on the now-null pointer.
struct DeleterPtrStub {
	void *ptr;
	void (*deleter)(void *);

	DeleterPtrStub() : ptr(0), deleter(0) {}
	~DeleterPtrStub()
	{
		if (deleter) {
			deleter(ptr);
		}
	}
	void reset()
	{
		if (deleter) {
			deleter(ptr);
		}
		ptr = 0;
	}
};

template <class T>
inline T Take(T &slot)
{
	T taken = slot;
	slot = 0;
	return taken;
}

struct CallbackStub {
	char pad[0x18];
	DeleterPtrStub owned;
};

void FUN_14265ae50(CallbackStub *self)
{
	DeleterPtrStub local;
	local.deleter = Take(self->owned.deleter);
	local.ptr = Take(self->owned.ptr);
	local.reset();
}
}   // namespace f4m_14265ae50

// @f4 0x14265aea0
namespace f4m_14265aea0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_14265aea0(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_14265aea0

// @f4 0x14265aed0
namespace f4m_14265aed0 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_14265aed0(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_14265aed0

// @f4 0x14265af00
namespace f4m_14265af00 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_14265af00(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_14265af00

// @f4 0x14265af30
namespace f4m_14265af30 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_14265af30(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_14265af30

// @f4 0x14265af60
namespace f4m_14265af60 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_14265af60(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_14265af60

// @f4 0x14265af90
namespace f4m_14265af90 {
class RuntimeObjectForRelease {
public:
    virtual void Destroy(bool releaseStorage);
};
extern void (*DAT_1465a34c0)(void* storage);

// src: REASONED; Runs the virtual destructor before freeing the storage.
void FUN_14265af90(RuntimeObjectForRelease* object) {
    if (object) {
        object->Destroy(false);
        DAT_1465a34c0(object);
    }
}
}   // namespace f4m_14265af90

// @f4 0x14265afc0
namespace f4m_14265afc0 {
// The SDK's allocation hook.  src: reasoned name
extern void* (*DAT_1465a34b8)(size_t size);

inline void* operator new(size_t, void* where) throw()
{
    return where;
}
inline void operator delete(void*, void*) throw()
{
}

namespace bnet_std {
struct void_t {
};
}  // namespace bnet_std

namespace bnet {

// A request handle that starts out empty.  src: reasoned name
struct RequestHandle {
    RequestHandle() : pointer(0) {}
    void* pointer;
};

// A pending request: its handle and id.  src: reasoned name
struct PendingRequest {
    PendingRequest() : id(-1) {}
    RequestHandle handle;
    int64_t id;
};

class HttpResponseInfo;
class UnlinkAccountFlow;

// A completion callback with its pending result.  src: RTTI bnet::Callback
template <class Result, class Info>
class Callback {
public:
    Callback(const Callback& other) : owner(other.owner), enabled(other.enabled), response(0), hasResponse(false), info(0), hasInfo(false)
    {
    }
    virtual ~Callback();

    void* owner;
    bool enabled;
    Result result;
    PendingRequest request;
    char unknown010[8];
    void* response;
    bool hasResponse;
    char unknown021[0x207];
    void* info;
    bool hasInfo;
    char unknown231[0x1ff];
};

// A callback bound to a flow's member function.  src: RTTI bnet::CallbackBind
template <class Base, class Flow>
class CallbackBind : public Base {
public:
    CallbackBind(const CallbackBind& other) : Base(other), flow(other.flow), method(other.method), adjust(other.adjust)
    {
    }

    Flow* flow;
    void* method;
    void* adjust;
};

}  // namespace bnet

typedef bnet::CallbackBind<bnet::Callback<bnet_std::void_t, bnet::HttpResponseInfo>, bnet::UnlinkAccountFlow> BoundCallback;

// Makes a fresh copy of the bound callback.
BoundCallback* FUN_14265afc0(const BoundCallback* callback)
{
    return new (DAT_1465a34b8(sizeof(BoundCallback))) BoundCallback(*callback);
}
}   // namespace f4m_14265afc0
