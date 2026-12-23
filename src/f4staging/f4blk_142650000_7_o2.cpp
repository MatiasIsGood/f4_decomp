// src/f4staging/f4blk_142650000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <cstdint>
#include <memory>

// @f4 0x142657070
namespace f4m_142657070 {
extern const void* const DAT_14305b670[];
extern uint8_t* FUN_1425fdff0(uint8_t*, const uint8_t*);

// src: REASONED copy-constructs the base callback, installs its derived table, and copies the three captured words.
uint8_t* CopyBoundCallback_142657070(uint8_t* dest, const uint8_t* source) {
    FUN_1425fdff0(dest, source);
    *reinterpret_cast<const void* const**>(dest) = DAT_14305b670;
    *reinterpret_cast<uint64_t*>(dest + 0xe70) = *reinterpret_cast<const uint64_t*>(source + 0xe70);
    *reinterpret_cast<uint64_t*>(dest + 0xe78) = *reinterpret_cast<const uint64_t*>(source + 0xe78);
    *reinterpret_cast<uint64_t*>(dest + 0xe80) = *reinterpret_cast<const uint64_t*>(source + 0xe80);
    return dest;
}
}   // namespace f4m_142657070

// @f4 0x1426570d0
namespace f4m_1426570d0 {
extern "C" {
    extern void* DAT_14304e2d8[];
    extern void* DAT_14305b670[];
    void __fastcall FUN_1425fea60(void* p);
}

struct _1426570d0_Pair {
    uint64_t a;
    uint64_t b;
};

struct _1426570d0_Sub1 {
    uint64_t m00;
    _1426570d0_Sub1() : m00((uint64_t)-1) {}
};

struct _1426570d0_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _1426570d0_Sub2() : m00(0), m08(0) {}
};

struct _1426570d0_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint8_t inner18[0xa28];

    _1426570d0_Base() {
        vtbl = DAT_14304e2d8;
        m08 = (uint64_t)-1;
        m10 = 0;
        FUN_1425fea60(inner18);
    }
};

struct _1426570d0_CallbackBind : public _1426570d0_Base {
    uint64_t a40;
    _1426570d0_Sub1 s1;
    uint8_t padA50[8];
    _1426570d0_Sub2 s2;
    uint8_t padA68[0x200];
    _1426570d0_Sub2 s3;
    uint8_t padC78[0x1f8];
    void* target;
    _1426570d0_Pair fn;

    _1426570d0_CallbackBind(void* tgt, const _1426570d0_Pair* method);
};

// Initializes callback wrapper binding target and member pointer pair.
// src: reasoned name
_1426570d0_CallbackBind::_1426570d0_CallbackBind(void* tgt, const _1426570d0_Pair* method)
    : _1426570d0_Base()
    , a40(0)
    , target(tgt)
{
    vtbl = DAT_14305b670;
    fn = *method;
}
}   // namespace f4m_1426570d0

// @f4 0x142657170
namespace f4m_142657170 {
extern "C" {
    extern void* DAT_14304e2d8[];
    extern void* DAT_14305b670[];
    void __fastcall FUN_1425fea60(void* p);
}

struct _142657170_Sub1 {
    uint64_t m00;
    _142657170_Sub1() : m00((uint64_t)-1) {}
};

struct _142657170_Sub2 {
    uint64_t m00;
    uint8_t m08;
    _142657170_Sub2() : m00(0), m08(0) {}
};

struct _142657170_Base {
    void* vtbl;
    uint64_t m08;
    uint8_t m10;
    uint8_t pad11[7];
    uint8_t inner18[0xa28];

    _142657170_Base(const _142657170_Base& o) {
        vtbl = DAT_14304e2d8;
        m08 = o.m08;
        m10 = o.m10;
        FUN_1425fea60(inner18);
    }
};

struct _142657170_Tail {
    uint64_t q0;
    uint64_t q1;
    uint64_t q2;
};

struct _142657170_CallbackWrapper : public _142657170_Base {
    uint64_t a40;
    _142657170_Sub1 s1;
    uint8_t padA50[8];
    _142657170_Sub2 s2;
    uint8_t padA68[0x200];
    _142657170_Sub2 s3;
    uint8_t padC78[0x1f8];
    _142657170_Tail tail;

    _142657170_CallbackWrapper(const _142657170_CallbackWrapper& o);
};

// Copies callback wrapper base state, default-constructs slots, and copies trailing handle data.
// src: reasoned name
_142657170_CallbackWrapper::_142657170_CallbackWrapper(const _142657170_CallbackWrapper& o)
    : _142657170_Base(o)
    , a40(0)
{
    vtbl = DAT_14305b670;
    tail = o.tail;
}
}   // namespace f4m_142657170

// @f4 0x142657610
namespace f4m_142657610 {
extern "C" {
    extern void* DAT_14305b578;
    extern void* DAT_143038348;
}

struct CallbackBase_142657610 {
    void* vftable;
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    ~CallbackBase_142657610() {
        vftable = &DAT_143038348;
    }
};

struct Callback_142657610 : public CallbackBase_142657610 {
    ~Callback_142657610();
};

// src: PDB 1.10.155
Callback_142657610::~Callback_142657610() {
    vftable = &DAT_14305b578;
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace f4m_142657610

// @f4 0x142657660
namespace f4m_142657660 {
extern "C" {
    extern void* DAT_14305b578;
    extern void* DAT_143038348;
}

struct CallbackBase_142657660 {
    void* vftable;
    char unk08[0x10];
    void* m_ctx;
    void (*m_fn)(void*);

    ~CallbackBase_142657660() {
        vftable = &DAT_143038348;
    }
};

struct Callback_142657660 : public CallbackBase_142657660 {
    ~Callback_142657660();
};

// src: PDB 1.10.155
Callback_142657660::~Callback_142657660() {
    vftable = &DAT_14305b578;
    if (m_fn) {
        m_fn(m_ctx);
    }
    m_ctx = 0;
}
}   // namespace f4m_142657660

// @f4 0x1426576b0
namespace f4m_1426576b0 {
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

// src: PC_PDB_2019 0x1426576b0
void FUN_1426576b0(Obj* self)
{
    try {
        self->m_vtable = &DAT_14304e2d8;
        FUN_1425ff040((char*)self + 24);
        try { self->m_vtable = &DAT_143038348; } catch (...) { self->m_vtable = &DAT_143038348; }
    } catch (...) { self->m_vtable = &DAT_143038348; }
}
}   // namespace f4m_1426576b0

// @f4 0x1426576f0
namespace f4m_1426576f0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_1426576f0(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_1426576f0

// @f4 0x142657730
namespace f4m_142657730 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_142657730(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142657730

// @f4 0x142657770
namespace f4m_142657770 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_142657770(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142657770

// @f4 0x1426577c0
namespace f4m_1426577c0 {
struct CallbackOwnedPointer1426577c0 {
    typedef void (*Release)(void*);

    void* object;
    Release release;
};

// src: reasoned name from moving both ownership fields and releasing the old object.
CallbackOwnedPointer1426577c0* MoveCallbackOwnedPointer_1426577c0(CallbackOwnedPointer1426577c0* destination, CallbackOwnedPointer1426577c0* source)
{
    const CallbackOwnedPointer1426577c0::Release sourceRelease = source->release;
    const CallbackOwnedPointer1426577c0::Release previousRelease = destination->release;
    destination->release = sourceRelease;

    void* incoming = source->object;
    source->release = previousRelease;
    void* previous = destination->object;
    destination->object = incoming;

    const CallbackOwnedPointer1426577c0::Release release = source->release;
    source->object = previous;
    if (release) {
        release(previous);
    }
    source->object = nullptr;
    return destination;
}
}   // namespace f4m_1426577c0

// @f4 0x142657830
namespace f4m_142657830 {
namespace bnet {

// src: PDB 1.10.155
class BaseCallback {
public:
    virtual ~BaseCallback() {}
    char pad[0x10];
};

class BeamAuthResult;
class HttpResponseInfo;
template <class T> class UniquePtr;

template <class T, class U>
class Callback : public BaseCallback {
public:
    virtual ~Callback()
    {
        if (m_fn) {
            m_fn(m_ctx);
        }
        m_ctx = 0;
    }
    void* m_ctx;                 // src: reasoned
    void (*m_fn)(void*);         // src: reasoned
};

template class Callback<UniquePtr<BeamAuthResult>, HttpResponseInfo>;

}
}   // namespace f4m_142657830

// @f4 0x1426578a0
namespace f4m_1426578a0 {
// src: placeholder name FUN_1426578a0 (scalar deleting destructor of a bnet Callback<UniquePtr<T>, HttpResponseInfo>; PC_PDB_2019 0x1426578a0)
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

void *FUN_1426578a0(BoundCallback *self, unsigned int flags)
{
	self->vtable = &DAT_14305b578;
	self->~BoundCallback();
	if (flags & 1)
		FreeDefaultAlignedAllocation(self);
	return self;
}
}   // namespace f4m_1426578a0

// @f4 0x142657910
namespace f4m_142657910 {
// src: placeholder name FUN_142657910 (scalar deleting destructor of a CallbackBind<Callback<SessionAuthResult, HttpResponseInfo>> in bnet)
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

void *FUN_142657910(BoundCallback *self, unsigned int flags)
{
	self->vtable = &DAT_14304e2d8;
	self->~BoundCallback();
	if (flags & 1)
		FreeDefaultAlignedAllocation(self);
	return self;
}
}   // namespace f4m_142657910

// @f4 0x142657970
namespace f4m_142657970 {
void FUN_1426befa0(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_142657970(void* apArg1, int apArg2)
{
    FUN_1426befa0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_142657970

// @f4 0x1426579a0
namespace f4m_1426579a0 {
// src: PC_PDB_2019 0x1426579a0

namespace bnet
{
    template <typename T>
    class UniquePtr
    {
    public:
        T* ptr;
        void (*deleter)(void*);

        template <typename U>
        UniquePtr(UniquePtr<U>&& o) : ptr(o.ptr), deleter(o.deleter)
        {
            o.ptr = nullptr;
            o.deleter = nullptr;
        }

        ~UniquePtr()
        {
            if (deleter) {
                deleter(ptr);
            }
        }
    };

    class BaseCallback
    {
    public:
        virtual ~BaseCallback();
        virtual void V1();
        virtual void V2();
        virtual UniquePtr<BaseCallback> BaseClone() const;
    };
}

class Callback_1426579a0 : public bnet::BaseCallback
{
public:
    virtual bnet::UniquePtr<Callback_1426579a0> Clone() const = 0;
    bnet::UniquePtr<bnet::BaseCallback> BaseClone() const;
};

bnet::UniquePtr<bnet::BaseCallback> Callback_1426579a0::BaseClone() const
{
    return Clone();
}
}   // namespace f4m_1426579a0

// @f4 0x142657a10
namespace f4m_142657a10 {
// src: PDB 1.10.155

struct UniquePtr_142657a10 {
    void* ptr;
    void (*deleter)(void*);
    __forceinline UniquePtr_142657a10(UniquePtr_142657a10& other) {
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
    ~UniquePtr_142657a10() {
        if (deleter) {
            deleter(ptr);
        }
    }
};

struct Arg3_142657a10 {
    uint8_t data[0x428];
};

struct BaseA_142657a10 { int a; };
struct BaseB_142657a10 { int b; };
struct TargetObj_142657a10 : BaseA_142657a10, BaseB_142657a10 {};

struct CallbackBind_142657a10 {
    void* vptr;
    void* arg0;
    bool called;
    UniquePtr_142657a10 up;
    void* arg2;
    Arg3_142657a10 arg3;
    TargetObj_142657a10* obj;
    void (TargetObj_142657a10::*fn)(void*, UniquePtr_142657a10&, void*, const Arg3_142657a10&);

    void Call();
};

void CallbackBind_142657a10::Call()
{
    void* a2 = arg2;
    if (!called) {
        UniquePtr_142657a10 tmp(up);
        tmp.Reset();
    }
    (obj->*fn)(arg0, up, a2, arg3);
}
}   // namespace f4m_142657a10

// @f4 0x142657aa0
namespace f4m_142657aa0 {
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
void FUN_142657aa0(Obj* self) {
    void* r9 = self->pA40;
    if (!self->flag10) {
        FUN_1425fd700(self);
    }
    self->fn(self->pE70 + self->offE80, self->p08, &self->u18, r9, &self->uA48);
}
}   // namespace f4m_142657aa0

// @f4 0x142657b00
namespace f4m_142657b00 {
class CallbackBind_142657b00;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_1426576f0
{
public:
    ~FUN_1426576f0();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_142657b00Ptr
{
public:
    ~CallbackBind_142657b00Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142657b00* m_ptr;
    void (*m_deleter)(CallbackBind_142657b00*);
};

CallbackBind_142657b00Ptr FUN_142656540(const CallbackBind_142657b00& source);
FUN_1426576f0 FUN_142656cc0(CallbackBind_142657b00Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x142657b00.
class CallbackBind_142657b00
{
public:
    virtual FUN_1426576f0 Clone() const;
};

// src: PDB 1.10.155 0x142657b00
FUN_1426576f0 CallbackBind_142657b00::Clone() const
{
    return FUN_142656cc0(FUN_142656540(*this));
}
}   // namespace f4m_142657b00

// @f4 0x142657b60
namespace f4m_142657b60 {
class CallbackBind_142657b60;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_1425fee70
{
public:
    ~FUN_1425fee70();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_142657b60Ptr
{
public:
    ~CallbackBind_142657b60Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142657b60* m_ptr;
    void (*m_deleter)(CallbackBind_142657b60*);
};

CallbackBind_142657b60Ptr FUN_1426565d0(const CallbackBind_142657b60& source);
FUN_1425fee70 FUN_142656d20(CallbackBind_142657b60Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x142657b60.
class CallbackBind_142657b60
{
public:
    virtual FUN_1425fee70 Clone() const;
};

// src: PDB 1.10.155 0x142657b60
FUN_1425fee70 CallbackBind_142657b60::Clone() const
{
    return FUN_142656d20(FUN_1426565d0(*this));
}
}   // namespace f4m_142657b60

// @f4 0x142657bc0
namespace f4m_142657bc0 {
// The block whose pointer field at offset 0x28 this accessor reads.
struct OwnedBlockI {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
};

// Returns the pointer stored at offset 0x28 of the block.
void* FUN_142657bc0(OwnedBlockI* self)
{
    return self->unk28;
}
}   // namespace f4m_142657bc0

// @f4 0x142657bd0
namespace f4m_142657bd0 {
// Answers the block's secondary link.
void* FUN_142657bd0(void** block)
{
    return block[1];
}
}   // namespace f4m_142657bd0

// @f4 0x142657be0
namespace f4m_142657be0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

void* FUN_142657be0(UnkObject* self) {
    return &self->unk30;
}
}   // namespace f4m_142657be0

// @f4 0x142657bf0
namespace f4m_142657bf0 {
// FUN_142657bf0: virtual function 4 with its last argument 0, returning its result by value.
// src: reasoned (name unknown)
struct Result_142657bf0 {
    Result_142657bf0();
    Result_142657bf0(const Result_142657bf0& a_other);

    uint64_t unk00;  // 00
};

class Object_142657bf0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual Result_142657bf0 Unk04(void* a_arg1, void* a_arg2, uint32_t a_arg3);  // 20

    Result_142657bf0 FUN_142657bf0(void* a_arg1, void* a_arg2);
};

Result_142657bf0 Object_142657bf0::FUN_142657bf0(void* a_arg1, void* a_arg2)
{
    return Unk04(a_arg1, a_arg2, 0);
}
}   // namespace f4m_142657bf0

// @f4 0x142657c10
namespace f4m_142657c10 {
class CallbackBind_142657c10;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_1426576f0
{
public:
    ~FUN_1426576f0();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_142657c10Ptr
{
public:
    ~CallbackBind_142657c10Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142657c10* m_ptr;
    void (*m_deleter)(CallbackBind_142657c10*);
};

CallbackBind_142657c10Ptr FUN_142656570(CallbackBind_142657c10& source);
FUN_1426576f0 FUN_142656cc0(CallbackBind_142657c10Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x142657c10.
class CallbackBind_142657c10
{
public:
    virtual FUN_1426576f0 MakePtr();
};

// src: PDB 1.10.155 0x142657c10
FUN_1426576f0 CallbackBind_142657c10::MakePtr()
{
    return FUN_142656cc0(FUN_142656570(*this));
}
}   // namespace f4m_142657c10

// @f4 0x142657c70
namespace f4m_142657c70 {
class CallbackBind_142657c70;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_1425fee70
{
public:
    ~FUN_1425fee70();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_142657c70Ptr
{
public:
    ~CallbackBind_142657c70Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_142657c70* m_ptr;
    void (*m_deleter)(CallbackBind_142657c70*);
};

CallbackBind_142657c70Ptr FUN_142656630(CallbackBind_142657c70& source);
FUN_1425fee70 FUN_142656d20(CallbackBind_142657c70Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x142657c70.
class CallbackBind_142657c70
{
public:
    virtual FUN_1425fee70 MakePtr();
};

// src: PDB 1.10.155 0x142657c70
FUN_1425fee70 CallbackBind_142657c70::MakePtr()
{
    return FUN_142656d20(FUN_142656630(*this));
}
}   // namespace f4m_142657c70

// @f4 0x142657cd0
namespace f4m_142657cd0 {
// src: placeholder name FUN_142657cd0 (no PDB entry for this address)
// A Bethesda.net callback object's data accessor: when no data has been set it first clears the owning pointer
// (pointer and custom deleter moved into a local, released through the deleter, destructor runs it once more on
// null), then returns a reference to the owned pointer.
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
	char pad[0x10];
	bool dataSet;
	char pad2[7];
	DeleterPtrStub owned;
};

DeleterPtrStub *FUN_142657cd0(CallbackStub *self)
{
	if (!self->dataSet) {
		DeleterPtrStub local;
		local.deleter = Take(self->owned.deleter);
		local.ptr = Take(self->owned.ptr);
		local.reset();
	}
	return &self->owned;
}
}   // namespace f4m_142657cd0

// @f4 0x142657d30
namespace f4m_142657d30 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_142657d30(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142657d30

// @f4 0x142657d70
namespace f4m_142657d70 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_142657d70(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142657d70

// @f4 0x142657db0
namespace f4m_142657db0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_142657db0(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_142657db0

// @f4 0x142657e80
namespace f4m_142657e80 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void FUN_142658230(Object* object);

std::unique_ptr<Object, void (*)(Object*)> FUN_142657e80(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, FUN_142658230);
}
}   // namespace f4m_142657e80

// @f4 0x142657eb0
namespace f4m_142657eb0 {
extern void* (*DAT_1465a34b8)(size_t size);

namespace bnet_std
{
    struct void_t
    {
    };
}

namespace bnet
{
    class HttpResponseInfo;
    class ExternalAuthenticationFlow;

    template <class R, class A>
    class Callback
    {
    public:
        static void* operator new(size_t size) { return DAT_1465a34b8(size); }
        static void operator delete(void* ptr);

        Callback(const Callback& other) :
            unk08(other.unk08),
            unk10(other.unk10),
            unk18(0),
            unk20(-1),
            unk30(0)
        {
            buffer38[0] = 0;
            unk240 = 0;
            buffer248[0] = 0;
        }
        virtual ~Callback();
        virtual R Invoke(const A& arg) = 0;

        uint64_t unk08;
        uint8_t unk10;
        uint64_t unk18;
        int64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
        char buffer38[0x208];
        uint64_t unk240;
        char buffer248[0x200];
    };

    template <class Base, class T>
    class CallbackBind : public Base
    {
    public:
        virtual bnet_std::void_t Invoke(const HttpResponseInfo& arg);

        T* object;
        uint64_t method;
        uint64_t methodAdjust;
    };

    typedef Callback<bnet_std::void_t, HttpResponseInfo> HttpResponseCallback;
    typedef CallbackBind<HttpResponseCallback, ExternalAuthenticationFlow> ChunkedUploadCallback;
}

// Owning handle: the callback plus the function that destroys and frees it.
struct CallbackHandle_142657eb0
{
    ~CallbackHandle_142657eb0();

    bnet::HttpResponseCallback* callback;
    void (*release)(bnet::HttpResponseCallback* callback);
};

CallbackHandle_142657eb0 FUN_142657e80(bnet::HttpResponseCallback* callback);

// Copies a bound ExternalAuthenticationFlow response callback to the heap and wraps it in an owning handle.
CallbackHandle_142657eb0 FUN_142657eb0(const bnet::ChunkedUploadCallback& callback)
{
    return FUN_142657e80(new bnet::ChunkedUploadCallback(callback));
}
}   // namespace f4m_142657eb0

// @f4 0x142657f70
namespace f4m_142657f70 {
void* FUN_142658470(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void FUN_142657e80(void* self, void* value);

void* FUN_142657f70(void* self, void* input, void* settings, void* extra)
{
    void* value = FUN_142658470(input, input, settings, extra, 0);
    FUN_142657e80(self, value);
    return self;
}
}   // namespace f4m_142657f70

// @f4 0x142657fa0
namespace f4m_142657fa0 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void FUN_142658260(Object* object);

std::unique_ptr<Object, void (*)(Object*)> FUN_142657fa0(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, FUN_142658260);
}
}   // namespace f4m_142657fa0

// @f4 0x142657fd0
namespace f4m_142657fd0 {
void* FUN_142658520(void* input, void* duplicate, void* settings, void* extra, uint32_t flags);
void FUN_142657fa0(void* self, void* value);

void* FUN_142657fd0(void* self, void* input, void* settings, void* extra)
{
    void* value = FUN_142658520(input, input, settings, extra, 0);
    FUN_142657fa0(self, value);
    return self;
}
}   // namespace f4m_142657fd0
