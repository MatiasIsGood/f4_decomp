// src/f4staging/f4blk_142650000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142659720
namespace f4m_142659720 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_143038348[];
}

void FUN_142659720(void* self)
{
    *(void**)self = DAT_143038348;
}
}   // namespace f4m_142659720

// @f4 0x142659730
namespace f4m_142659730 {
extern "C" {
    extern void* DAT_14305b578;
    extern void* DAT_143038348;
}

struct CallbackBase_142659730 {
    void* vftable;
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    ~CallbackBase_142659730() {
        vftable = &DAT_143038348;
    }
};

struct Callback_142659730 : public CallbackBase_142659730 {
    ~Callback_142659730();
};

// src: PDB 1.10.155
Callback_142659730::~Callback_142659730() {
    vftable = &DAT_14305b578;
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace f4m_142659730

// @f4 0x142659780
namespace f4m_142659780 {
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

// src: PC_PDB_2019 0x142659780
void FUN_142659780(Obj* self)
{
    try {
        self->m_vtable = &DAT_14304e2d8;
        FUN_1425ff040((char*)self + 24);
        try { self->m_vtable = &DAT_143038348; } catch (...) { self->m_vtable = &DAT_143038348; }
    } catch (...) { self->m_vtable = &DAT_143038348; }
}
}   // namespace f4m_142659780

// @f4 0x1426597c0
namespace f4m_1426597c0 {
struct StandInStruct {
    uint8_t pad0[0x4];
    uint8_t field4;
};

void FUN_1426597c0(StandInStruct* obj)
{
    if (obj->field4 != 0)
    {
        obj->field4 = 0;
    }
}
}   // namespace f4m_1426597c0

// @f4 0x1426597d0
namespace f4m_1426597d0 {
struct DeferredState
{
    uint32_t status;
    bool pending;

    void FUN_1426597d0();
};

void DeferredState::FUN_1426597d0()
{
    if (pending)
        pending = false;
}
}   // namespace f4m_1426597d0

// @f4 0x1426597e0
namespace f4m_1426597e0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_1426597e0(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1426597e0

// @f4 0x142659820
namespace f4m_142659820 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_142659820(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142659820

// @f4 0x142659860
namespace f4m_142659860 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_142659860(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142659860

// @f4 0x1426598a0
namespace f4m_1426598a0 {
// src: RTTI (bnet::ExternalAuthenticationFlow : bnet::AuthenticationFlow, member bnet::ExternalAuthInfo)

void FUN_1426befa0(void* apFlow);   // bnet::AuthenticationFlow::~AuthenticationFlow

namespace bnet
{
    // src: bnet allocator free hook (the one every bnet container releases through)
    extern void (*DAT_1465a34c0)(void* apMemory);

    // src: RTTI (bnet::_impl::_detail::FixedString<char,...>, reduced to its heap part)
    struct FixedString
    {
        ~FixedString()
        {
            if (_Myfirst)
            {
                DAT_1465a34c0(_Myfirst);
                _Myfirst = 0;
                _Mylast = 0;
                _Myend = 0;
            }
        }

        char* _Myfirst;   // 00
        char* _Mylast;    // 08
        char* _Myend;     // 10
    };

    // src: RTTI
    struct ExternalAuthInfo
    {
        virtual ~ExternalAuthInfo() {}

        int iType;             // 08
        FixedString kToken;    // 10
    };

    // src: RTTI (AuthenticationFlow, reduced to its size; its dtor is not bound yet)
    class AuthenticationFlow
    {
    public:
        ~AuthenticationFlow() { FUN_1426befa0(this); }

        char m_body[0x180];
    };

    // src: RTTI
    class ExternalAuthenticationFlow : public AuthenticationFlow
    {
    public:
        ~ExternalAuthenticationFlow();

        ExternalAuthInfo kAuthInfo;   // 180
    };

    // src: RTTI 0x1426598a0
    ExternalAuthenticationFlow::~ExternalAuthenticationFlow()
    {
    }
}
}   // namespace f4m_1426598a0

// @f4 0x142659910
namespace f4m_142659910 {
extern const void* const DAT_143038348[];
void FUN_140003110(void* storage);

// src: RTTI BnetCallbackBindBnetCallbackBnet_stdVoid_tBnetHttpResponseInfoBnetExternalAuthenticationFlow; REASONED destroys the object and conditionally releases its storage.
void* DeleteBnetCallbackBindBnetCallbackBnet_stdVoid_tBnetHttpResponseInfoBnetExternalAuthenticationFlow(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_143038348;
    if (flags & 1) {
        FUN_140003110(object);
    }
    return object;
}
}   // namespace f4m_142659910

// @f4 0x142659940
namespace f4m_142659940 {
// src: placeholder name FUN_142659940 (scalar deleting destructor of a bnet Callback<UniquePtr<T>, HttpResponseInfo>; PC_PDB_2019 0x142659940)
// Store the Callback vtable, run the bound function once if one is set and clear its argument, store the
// BaseCallback vtable, and free the object when the delete flag is set.
extern void *DAT_14305b578;
extern void *DAT_143038348;
void FreeDefaultAlignedAllocation(void *memory);

struct BoundFunction {
	void *argument;
	void (*function)(void *argument);
	~BoundFunction()
	{
		if (function)
			function(argument);
		argument = 0;
	}
};

struct BaseStep {
	void *vtable;
	~BaseStep() { vtable = &DAT_143038348; }
};

struct BoundCallback : BaseStep {
	char pad[0x10];
	BoundFunction bound;
};

void *FUN_142659940(BoundCallback *self, unsigned int flags)
{
	self->vtable = &DAT_14305b578;
	self->~BoundCallback();
	if (flags & 1)
		FreeDefaultAlignedAllocation(self);
	return self;
}
}   // namespace f4m_142659940

// @f4 0x1426599b0
namespace f4m_1426599b0 {
extern void FUN_1425ff040(void*);

namespace bnet {

class SessionAuthResult {};
class HttpResponseInfo {};

struct CallbackMember {
    ~CallbackMember() {
        FUN_1425ff040(this);
    }
};

class BaseCallback {
public:
    virtual ~BaseCallback() {}
};

template <typename TResult, typename TResponse>
class Callback : public BaseCallback {
public:
    uint64_t m_unk08;
    uint64_t m_unk10;
    CallbackMember m_member;

    virtual ~Callback() {}
};

} // namespace bnet

void* FUN_1426599b0(bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>* obj, unsigned int flags) {
    obj->bnet::Callback<bnet::SessionAuthResult, bnet::HttpResponseInfo>::~Callback();
    if (flags & 1) {
        ::operator delete(obj);
    }
    return obj;
}
}   // namespace f4m_1426599b0

// @f4 0x142659a90
namespace f4m_142659a90 {
typedef void (*Callback)(uint8_t*, uint64_t, uint8_t*, uint64_t, uint8_t*);

struct Object
{
    uint8_t unknown000[8];
    uint64_t unknown008;
    uint8_t unknown010;
    uint8_t unknown011;
    uint8_t unknown012[6];
    uint64_t unknown018;
    uint8_t unknown020;
    uint8_t unknown021[0x427];
    uint8_t* base448;
    Callback callback450;
    int32_t index458;
};

void FUN_142659a90(Object* object)
{
    object->callback450(
        object->base448 + object->index458,
        object->unknown008,
        &object->unknown011,
        object->unknown018,
        &object->unknown020);
}
}   // namespace f4m_142659a90

// @f4 0x142659ad0
namespace f4m_142659ad0 {
// src: PDB 1.10.155

struct UniquePtr_142659ad0 {
    void* ptr;
    void (*deleter)(void*);
    __forceinline UniquePtr_142659ad0(UniquePtr_142659ad0& other) {
        void (*d)(void*) = other.deleter;
        other.deleter = 0;
        deleter = d;
        void* p = other.ptr;
        other.ptr = 0;
        ptr = p;
    }
    void Reset() {
        if (deleter) {
            deleter(ptr);
        }
        ptr = 0;
    }
    ~UniquePtr_142659ad0() {
        if (deleter) {
            deleter(ptr);
        }
    }
};

struct Arg3_142659ad0 {
    uint8_t data[0x428];
};

struct BaseA_142659ad0 { int a; };
struct BaseB_142659ad0 { int b; };
struct TargetObj_142659ad0 : BaseA_142659ad0, BaseB_142659ad0 {};

struct CallbackBind_142659ad0 {
    void* vptr;
    void* arg0;
    bool called;
    UniquePtr_142659ad0 up;
    void* arg2;
    Arg3_142659ad0 arg3;
    TargetObj_142659ad0* obj;
    void (TargetObj_142659ad0::*fn)(void*, UniquePtr_142659ad0&, void*, const Arg3_142659ad0&);

    void Call();
};

void CallbackBind_142659ad0::Call()
{
    void* a2 = arg2;
    if (!called) {
        UniquePtr_142659ad0 tmp(up);
        tmp.Reset();
    }
    (obj->*fn)(arg0, up, a2, arg3);
}
}   // namespace f4m_142659ad0

// @f4 0x142659b60
namespace f4m_142659b60 {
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
void FUN_142659b60(Obj* self) {
    void* r9 = self->pA40;
    if (!self->flag10) {
        FUN_1425fd700(self);
    }
    self->fn(self->pE70 + self->offE80, self->p08, &self->u18, r9, &self->uA48);
}
}   // namespace f4m_142659b60

// @f4 0x142659bc0
namespace f4m_142659bc0 {
class CallbackBind_142659bc0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_142590ef0
{
public:
    ~FUN_142590ef0();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_142659bc0Ptr
{
public:
    ~CallbackBind_142659bc0Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142659bc0* m_ptr;
    void (*m_deleter)(CallbackBind_142659bc0*);
};

CallbackBind_142659bc0Ptr FUN_142657eb0(const CallbackBind_142659bc0& source);
FUN_142590ef0 FUN_142658960(CallbackBind_142659bc0Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x142659bc0.
class CallbackBind_142659bc0
{
public:
    virtual FUN_142590ef0 Clone() const;
};

// src: PDB 1.10.155 0x142659bc0
FUN_142590ef0 CallbackBind_142659bc0::Clone() const
{
    return FUN_142658960(FUN_142657eb0(*this));
}
}   // namespace f4m_142659bc0

// @f4 0x142659c20
namespace f4m_142659c20 {
class CallbackBind_142659c20;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_1426576f0
{
public:
    ~FUN_1426576f0();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_142659c20Ptr
{
public:
    ~CallbackBind_142659c20Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142659c20* m_ptr;
    void (*m_deleter)(CallbackBind_142659c20*);
};

CallbackBind_142659c20Ptr FUN_142657fd0(const CallbackBind_142659c20& source);
FUN_1426576f0 FUN_1426589c0(CallbackBind_142659c20Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x142659c20.
class CallbackBind_142659c20
{
public:
    virtual FUN_1426576f0 Clone() const;
};

// src: PDB 1.10.155 0x142659c20
FUN_1426576f0 CallbackBind_142659c20::Clone() const
{
    return FUN_1426589c0(FUN_142657fd0(*this));
}
}   // namespace f4m_142659c20

// @f4 0x142659c80
namespace f4m_142659c80 {
class CallbackBind_142659c80;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_1425fee70
{
public:
    ~FUN_1425fee70();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_142659c80Ptr
{
public:
    ~CallbackBind_142659c80Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142659c80* m_ptr;
    void (*m_deleter)(CallbackBind_142659c80*);
};

CallbackBind_142659c80Ptr FUN_142658060(const CallbackBind_142659c80& source);
FUN_1425fee70 FUN_142658a20(CallbackBind_142659c80Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x142659c80.
class CallbackBind_142659c80
{
public:
    virtual FUN_1425fee70 Clone() const;
};

// src: PDB 1.10.155 0x142659c80
FUN_1425fee70 CallbackBind_142659c80::Clone() const
{
    return FUN_142658a20(FUN_142658060(*this));
}
}   // namespace f4m_142659c80

// @f4 0x142659d70
namespace f4m_142659d70 {
class CallbackBind_142659d70;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_142590ef0
{
public:
    ~FUN_142590ef0();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_142659d70Ptr
{
public:
    ~CallbackBind_142659d70Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142659d70* m_ptr;
    void (*m_deleter)(CallbackBind_142659d70*);
};

CallbackBind_142659d70Ptr FUN_142657f70(CallbackBind_142659d70& source);
FUN_142590ef0 FUN_142658960(CallbackBind_142659d70Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x142659d70.
class CallbackBind_142659d70
{
public:
    virtual FUN_142590ef0 MakePtr();
};

// src: PDB 1.10.155 0x142659d70
FUN_142590ef0 CallbackBind_142659d70::MakePtr()
{
    return FUN_142658960(FUN_142657f70(*this));
}
}   // namespace f4m_142659d70

// @f4 0x142659dd0
namespace f4m_142659dd0 {
class CallbackBind_142659dd0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_1426576f0
{
public:
    ~FUN_1426576f0();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_142659dd0Ptr
{
public:
    ~CallbackBind_142659dd0Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142659dd0* m_ptr;
    void (*m_deleter)(CallbackBind_142659dd0*);
};

CallbackBind_142659dd0Ptr FUN_142658000(CallbackBind_142659dd0& source);
FUN_1426576f0 FUN_1426589c0(CallbackBind_142659dd0Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x142659dd0.
class CallbackBind_142659dd0
{
public:
    virtual FUN_1426576f0 MakePtr();
};

// src: PDB 1.10.155 0x142659dd0
FUN_1426576f0 CallbackBind_142659dd0::MakePtr()
{
    return FUN_1426589c0(FUN_142658000(*this));
}
}   // namespace f4m_142659dd0

// @f4 0x142659e30
namespace f4m_142659e30 {
class CallbackBind_142659e30;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_1425fee70
{
public:
    ~FUN_1425fee70();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_142659e30Ptr
{
public:
    ~CallbackBind_142659e30Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142659e30* m_ptr;
    void (*m_deleter)(CallbackBind_142659e30*);
};

CallbackBind_142659e30Ptr FUN_1426580c0(CallbackBind_142659e30& source);
FUN_1425fee70 FUN_142658a20(CallbackBind_142659e30Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x142659e30.
class CallbackBind_142659e30
{
public:
    virtual FUN_1425fee70 MakePtr();
};

// src: PDB 1.10.155 0x142659e30
FUN_1425fee70 CallbackBind_142659e30::MakePtr()
{
    return FUN_142658a20(FUN_1426580c0(*this));
}
}   // namespace f4m_142659e30
