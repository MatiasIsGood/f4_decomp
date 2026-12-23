// src/f4staging/f4blk_142650000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <cstdint>

// @f4 0x14265c020
namespace f4m_14265c020 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_14265c020(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_14265c020

// @f4 0x14265c060
namespace f4m_14265c060 {
extern char DAT_14305c158[],DAT_14305c1a8[],DAT_14305c1b8[],DAT_14304dc58[],DAT_14304dad0[];
extern void FUN_1425ec3a0(void*);
extern void FUN_1425fc630(void*);
extern void FUN_1425fc150(void*);
extern void FUN_1429372a8(void*,unsigned __int64,int,void(*)(void*));
namespace bnet { class Job; template<class T> class UniquePtr; template<class T> class IProducerConsumerQueue { public: virtual ~IProducerConsumerQueue(){} unsigned __int64 field08; }; }
struct CompositeStorage { void* jobVtable; __int64 field08; unsigned __int64 field10; void* collectionVtable;  unsigned __int64 field20; unsigned __int64 field28; unsigned __int64 field30; unsigned __int64 field38; unsigned __int64 field40; unsigned __int64 field48; unsigned __int64 field50; unsigned __int64 field58; unsigned __int64 field60; unsigned __int64 field68; unsigned __int64 field70; unsigned __int64 field78; unsigned __int64 field80; unsigned __int64 field88; unsigned __int64 field90; unsigned __int64 field98; unsigned __int64 fielda0; unsigned __int64 fielda8; unsigned __int64 fieldb0; unsigned __int64 fieldb8; unsigned __int64 fieldc0; unsigned __int64 fieldc8; unsigned __int64 fieldd0; unsigned __int64 fieldd8; ~CompositeStorage(){FUN_1425ec3a0(this);} };
struct QueueEntry { unsigned __int64 field00,field08,field10; };
struct Queue { bnet::IProducerConsumerQueue<bnet::UniquePtr<bnet::Job> > interface; QueueEntry entries[2]; ~Queue(){FUN_1429372a8(entries,sizeof(QueueEntry),2,FUN_1425fc150);} };
struct ImplStorage { CompositeStorage base; Queue queue; };
struct AsyncOperationStorage { void* vtable; ~AsyncOperationStorage(){vtable=DAT_14304dad0;} };
struct ObservableStorage:public AsyncOperationStorage { unsigned __int64 field08,field10,field18,field20; ~ObservableStorage(){vtable=DAT_14304dc58;FUN_1425fc630(this);} };
struct CallbackHandle { void* pointer; void(*destroy)(void*); ~CallbackHandle(){if(destroy)destroy(pointer);pointer=0;} };
class FUN_14265c060:public ImplStorage { public: ObservableStorage operation; unsigned __int64 field148; CallbackHandle callback; ~FUN_14265c060(); };
// src: RTTI UnlinkAccountFlow destructor and its Job, IJobCollection and operation vtables, 0x14265c060
FUN_14265c060::~FUN_14265c060(){base.jobVtable=DAT_14305c158;base.collectionVtable=DAT_14305c1a8;operation.vtable=DAT_14305c1b8;operation.field20=static_cast<unsigned __int64>(_InterlockedOr64(&base.field08,0));FUN_1425fc630(&operation);}
}   // namespace f4m_14265c060

// @f4 0x14265c150
namespace f4m_14265c150 {
struct CallbackOwnedPointer14265c150 {
    typedef void (*Release)(void*);

    void* object;
    Release release;
};

// src: reasoned name from moving both ownership fields and releasing the old object.
CallbackOwnedPointer14265c150* MoveCallbackOwnedPointer_14265c150(CallbackOwnedPointer14265c150* destination, CallbackOwnedPointer14265c150* source)
{
    const CallbackOwnedPointer14265c150::Release sourceRelease = source->release;
    const CallbackOwnedPointer14265c150::Release previousRelease = destination->release;
    destination->release = sourceRelease;

    void* incoming = source->object;
    source->release = previousRelease;
    void* previous = destination->object;
    destination->object = incoming;

    const CallbackOwnedPointer14265c150::Release release = source->release;
    source->object = previous;
    if (release) {
        release(previous);
    }
    source->object = nullptr;
    return destination;
}
}   // namespace f4m_14265c150

// @f4 0x14265c1d0
namespace f4m_14265c1d0 {
namespace bnet {

// src: PDB 1.10.155
class BaseCallback {
public:
    virtual ~BaseCallback() {}
    char pad[0x10];
};

class UpgradeTokenResult;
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

template class Callback<UniquePtr<UpgradeTokenResult>, HttpResponseInfo>;

}
}   // namespace f4m_14265c1d0

// @f4 0x14265c240
namespace f4m_14265c240 {
extern const void* const DAT_143038348[];
void FUN_140003110(void* storage);

// src: RTTI BnetCallbackBindBnetCallbackBnet_stdVoid_tBnetHttpResponseInfoBnetUnlinkAccountFlow; REASONED destroys the object and conditionally releases its storage.
void* DeleteBnetCallbackBindBnetCallbackBnet_stdVoid_tBnetHttpResponseInfoBnetUnlinkAccountFlow(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_143038348;
    if (flags & 1) {
        FUN_140003110(object);
    }
    return object;
}
}   // namespace f4m_14265c240

// @f4 0x14265c270
namespace f4m_14265c270 {
// src: placeholder name FUN_14265c270 (scalar deleting destructor of a bnet Callback<UniquePtr<T>, HttpResponseInfo>; PC_PDB_2019 0x14265c270)
// Store the Callback vtable, run the bound function once if one is set and clear its argument, store the
// BaseCallback vtable, and free the object when the delete flag is set.
extern void *DAT_14305c1d8;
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

void *FUN_14265c270(BoundCallback *self, unsigned int flags)
{
	self->vtable = &DAT_14305c1d8;
	self->~BoundCallback();
	if (flags & 1)
		FreeDefaultAlignedAllocation(self);
	return self;
}
}   // namespace f4m_14265c270

// @f4 0x14265c2e0
namespace f4m_14265c2e0 {
void FUN_14265c060(void* apArg1, int apArg2);
void FreeDefaultAlignedAllocation(void* apArg1);

void* FUN_14265c2e0(void* apArg1, int apArg2)
{
    FUN_14265c060(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        FreeDefaultAlignedAllocation(apArg1);
    }
    return apArg1;
}
}   // namespace f4m_14265c2e0

// @f4 0x14265c310
namespace f4m_14265c310 {
// src: PC_PDB_2019 0x14265c310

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

class Callback_14265c310 : public bnet::BaseCallback
{
public:
    virtual bnet::UniquePtr<Callback_14265c310> Clone() const = 0;
    bnet::UniquePtr<bnet::BaseCallback> BaseClone() const;
};

bnet::UniquePtr<bnet::BaseCallback> Callback_14265c310::BaseClone() const
{
    return Clone();
}
}   // namespace f4m_14265c310

// @f4 0x14265c380
namespace f4m_14265c380 {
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

void FUN_14265c380(Object* object)
{
    object->callback450(
        object->base448 + object->index458,
        object->unknown008,
        &object->unknown011,
        object->unknown018,
        &object->unknown020);
}
}   // namespace f4m_14265c380

// @f4 0x14265c3c0
namespace f4m_14265c3c0 {
// src: PDB 1.10.155

struct UniquePtr_14265c3c0 {
    void* ptr;
    void (*deleter)(void*);
    __forceinline UniquePtr_14265c3c0(UniquePtr_14265c3c0& other) {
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
    ~UniquePtr_14265c3c0() {
        if (deleter) {
            deleter(ptr);
        }
    }
};

struct Arg3_14265c3c0 {
    uint8_t data[0x428];
};

struct BaseA_14265c3c0 { int a; };
struct BaseB_14265c3c0 { int b; };
struct TargetObj_14265c3c0 : BaseA_14265c3c0, BaseB_14265c3c0 {};

struct CallbackBind_14265c3c0 {
    void* vptr;
    void* arg0;
    bool called;
    UniquePtr_14265c3c0 up;
    void* arg2;
    Arg3_14265c3c0 arg3;
    TargetObj_14265c3c0* obj;
    void (TargetObj_14265c3c0::*fn)(void*, UniquePtr_14265c3c0&, void*, const Arg3_14265c3c0&);

    void Call();
};

void CallbackBind_14265c3c0::Call()
{
    void* a2 = arg2;
    if (!called) {
        UniquePtr_14265c3c0 tmp(up);
        tmp.Reset();
    }
    (obj->*fn)(arg0, up, a2, arg3);
}
}   // namespace f4m_14265c3c0

// @f4 0x14265c450
namespace f4m_14265c450 {
// The block whose flag byte at offset 0x41 this accessor sets.
struct OwnedBlockQ {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    unsigned char unk40;
    unsigned char unk41;
};

// Sets the block's flag byte at offset 0x41.
void FUN_14265c450(OwnedBlockQ* self)
{
    self->unk41 = 1;
}
}   // namespace f4m_14265c450

// @f4 0x14265c460
namespace f4m_14265c460 {
class CallbackBind_14265c460;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_142590ef0
{
public:
    ~FUN_142590ef0();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_14265c460Ptr
{
public:
    ~CallbackBind_14265c460Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_14265c460* m_ptr;
    void (*m_deleter)(CallbackBind_14265c460*);
};

CallbackBind_14265c460Ptr FUN_14265aca0(const CallbackBind_14265c460& source);
FUN_142590ef0 FUN_14265b3d0(CallbackBind_14265c460Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x14265c460.
class CallbackBind_14265c460
{
public:
    virtual FUN_142590ef0 Clone() const;
};

// src: PDB 1.10.155 0x14265c460
FUN_142590ef0 CallbackBind_14265c460::Clone() const
{
    return FUN_14265b3d0(FUN_14265aca0(*this));
}
}   // namespace f4m_14265c460

// @f4 0x14265c4c0
namespace f4m_14265c4c0 {
class CallbackBind_14265c4c0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_14265bf60
{
public:
    ~FUN_14265bf60();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_14265c4c0Ptr
{
public:
    ~CallbackBind_14265c4c0Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_14265c4c0* m_ptr;
    void (*m_deleter)(CallbackBind_14265c4c0*);
};

CallbackBind_14265c4c0Ptr FUN_14265adc0(const CallbackBind_14265c4c0& source);
FUN_14265bf60 FUN_14265b430(CallbackBind_14265c4c0Ptr&& source);

// bnet::CallbackBind, the instance whose Clone is at 0x14265c4c0.
class CallbackBind_14265c4c0
{
public:
    virtual FUN_14265bf60 Clone() const;
};

// src: PDB 1.10.155 0x14265c4c0
FUN_14265bf60 CallbackBind_14265c4c0::Clone() const
{
    return FUN_14265b430(FUN_14265adc0(*this));
}
}   // namespace f4m_14265c4c0

// @f4 0x14265c520
namespace f4m_14265c520 {
extern "C" {
    void FUN_1426427e0(void* self);
    void FUN_1425fc720(void* self);
}

struct TargetObject {
    uint8_t unk000[0x161];
    uint8_t flag_161;
};

void FUN_14265c520(TargetObject* self) {
    if (self->flag_161 != 0) {
        FUN_1426427e0(self);
    }
    FUN_1425fc720(self);
}
}   // namespace f4m_14265c520

// @f4 0x14265c560
namespace f4m_14265c560 {
// FUN_14265c560: 8-byte field getter at offset 0x28.
// src: reasoned â€” plain qword getter shape.
struct Self14265c560 {
    long long f00, f08, f10, f18, f20;
    long long value;
};

long long FUN_14265c560(Self14265c560* self) {
    return self->value;
}
}   // namespace f4m_14265c560

// @f4 0x14265c570
namespace f4m_14265c570 {
// Answers the block's secondary link.
void* FUN_14265c570(void** block)
{
    return block[1];
}
}   // namespace f4m_14265c570

// @f4 0x14265c580
namespace f4m_14265c580 {
extern "C" float DAT_142c48d60;

struct VTable_14265c580 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    bool (*func28)(void*);
};

struct Obj_14265c580 {
    uint8_t unk00[0x44];
    float unk44;
};

extern "C" float FUN_14265c580(Obj_14265c580* self)
{
    uint8_t* base = reinterpret_cast<uint8_t*>(self) - 0x120;
    VTable_14265c580* vtbl = *reinterpret_cast<VTable_14265c580**>(base);
    if (vtbl->func28(base)) {
        return DAT_142c48d60;
    }
    return self->unk44;
}
}   // namespace f4m_14265c580

// @f4 0x14265c5d0
namespace f4m_14265c5d0 {
// FUN_14265c5d0: virtual function 4 with its last argument 0, returning its result by value.
// src: reasoned (name unknown)
struct Result_14265c5d0 {
    Result_14265c5d0();
    Result_14265c5d0(const Result_14265c5d0& a_other);

    uint64_t unk00;  // 00
};

class Object_14265c5d0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual Result_14265c5d0 Unk04(void* a_arg1, void* a_arg2, uint32_t a_arg3);  // 20

    Result_14265c5d0 FUN_14265c5d0(void* a_arg1, void* a_arg2);
};

Result_14265c5d0 Object_14265c5d0::FUN_14265c5d0(void* a_arg1, void* a_arg2)
{
    return Unk04(a_arg1, a_arg2, 0);
}
}   // namespace f4m_14265c5d0

// @f4 0x14265c5f0
namespace f4m_14265c5f0 {
class CallbackBind_14265c5f0;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_142590ef0
{
public:
    ~FUN_142590ef0();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_14265c5f0Ptr
{
public:
    ~CallbackBind_14265c5f0Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_14265c5f0* m_ptr;
    void (*m_deleter)(CallbackBind_14265c5f0*);
};

CallbackBind_14265c5f0Ptr FUN_14265ad60(CallbackBind_14265c5f0& source);
FUN_142590ef0 FUN_14265b3d0(CallbackBind_14265c5f0Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x14265c5f0.
class CallbackBind_14265c5f0
{
public:
    virtual FUN_142590ef0 MakePtr();
};

// src: PDB 1.10.155 0x14265c5f0
FUN_142590ef0 CallbackBind_14265c5f0::MakePtr()
{
    return FUN_14265b3d0(FUN_14265ad60(*this));
}
}   // namespace f4m_14265c5f0

// @f4 0x14265c650
namespace f4m_14265c650 {
class CallbackBind_14265c650;

// bnet::UniquePtr of the callback interface, named after its destructor.
class FUN_14265bf60
{
public:
    ~FUN_14265bf60();

    void* m_ptr;
    void (*m_deleter)(void*);
};

// bnet::UniquePtr of the concrete callback.
class CallbackBind_14265c650Ptr
{
public:
    ~CallbackBind_14265c650Ptr()
    {
        if (m_deleter)
            m_deleter(m_ptr);
    }

    CallbackBind_14265c650* m_ptr;
    void (*m_deleter)(CallbackBind_14265c650*);
};

CallbackBind_14265c650Ptr FUN_14265adf0(CallbackBind_14265c650& source);
FUN_14265bf60 FUN_14265b430(CallbackBind_14265c650Ptr&& source);

// bnet::CallbackBind, the instance whose MakePtr is at 0x14265c650.
class CallbackBind_14265c650
{
public:
    virtual FUN_14265bf60 MakePtr();
};

// src: PDB 1.10.155 0x14265c650
FUN_14265bf60 CallbackBind_14265c650::MakePtr()
{
    return FUN_14265b430(FUN_14265adf0(*this));
}
}   // namespace f4m_14265c650

// @f4 0x14265c6b0
namespace f4m_14265c6b0 {
// src: placeholder name FUN_14265c6b0 (no PDB entry for this address)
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

DeleterPtrStub *FUN_14265c6b0(CallbackStub *self)
{
	if (!self->dataSet) {
		DeleterPtrStub local;
		local.deleter = Take(self->owned.deleter);
		local.ptr = Take(self->owned.ptr);
		local.reset();
	}
	return &self->owned;
}
}   // namespace f4m_14265c6b0

// @f4 0x14265c710
namespace f4m_14265c710 {
struct Field150_14265c710 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

struct Invocable_14265c710 {
    virtual void unk00();
    virtual void invoke();
};

struct Field150_14265c710;
struct Holder_14265c710;
Holder_14265c710* FUN_1425fbba0(Holder_14265c710* holder, Field150_14265c710** field);

struct Holder_14265c710 {
    Invocable_14265c710* target;
    void (*callback)(void* target);
    Holder_14265c710(Field150_14265c710** field, Holder_14265c710*& out) { out = FUN_1425fbba0(this, field); }
    ~Holder_14265c710()
    {
        if (callback != 0)
            callback(target);
    }
};

struct Dispatcher_14265c710 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void dispatch(Holder_14265c710* holder);
};

struct Object_14265c710 {
    uint8_t unk000[0x148];
    Dispatcher_14265c710* dispatcher;
    Field150_14265c710* field150;
    uint8_t unk158[9];
    uint8_t flag161;
};


void FUN_1426005f0(Field150_14265c710* field, void* data);

// src: PC_PDB_2019 0x14265c710
void FUN_14265c710(Object_14265c710* object, void* arg2, void* arg3, void* arg4, void* arg5)
{
    if (arg4 != 0)
    {
        object->field150->unk18 = arg4;
        FUN_1426005f0(object->field150, arg5);
    }

    if (object->flag161 != 0)
        object->field150->unk18 = (void*)0x3000000000008ULL;

    Holder_14265c710* result;
    Holder_14265c710 holder(&object->field150, result);

    if (object->dispatcher != 0)
        object->dispatcher->dispatch(result);
    else
        result->target->invoke();
}
}   // namespace f4m_14265c710

// @f4 0x14265c7b0
namespace f4m_14265c7b0 {
// src: reasoned from the bnet HttpRequest/CallbackBind symbols in the same
// translation unit (f4blk_142650000); the target itself has no PDB name.
extern "C" void* FUN_1425fbba0(void* out, void* src) throw(...);
namespace bnet {
struct HeldObject { char pad[0x18]; unsigned long long flags; };
struct VT3 { void (*s[4])(void*, void*); };
struct VO3 { void* vtable; };
struct VT1 { void (*s[2])(void*); };
struct VO1 { void* vtable; };
struct Target { char pad0[0x148]; VO3* receiver; HeldObject* obj; char pad158[9]; char flag161; };
struct ScopedPtr { void* obj; void (*release)(void*); ~ScopedPtr(){if(release)release(obj);} };
void FUN_14265c7b0(Target* self)
{
    ScopedPtr holder;
    if (self->flag161) self->obj->flags = 0x3000000000008ull;
    ScopedPtr* p = (ScopedPtr*)FUN_1425fbba0(&holder, &self->obj);
    try {
        if (self->receiver) { VT3* vt = (VT3*)self->receiver->vtable; vt->s[3](self->receiver, p); }
        else { VO1* o = (VO1*)p->obj; VT1* vt = (VT1*)o->vtable; vt->s[1](o); }
    } catch (...) { throw; }
}
}
}   // namespace f4m_14265c7b0

// @f4 0x14265ca50
namespace f4m_14265ca50 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_14265ca50(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_14265ca50

// @f4 0x14265ca90
namespace f4m_14265ca90 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_14265ca90(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_14265ca90

// @f4 0x14265cad0
namespace f4m_14265cad0 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_14265cad0(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_14265cad0

// @f4 0x14265cb10
namespace f4m_14265cb10 {
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void FUN_14265cb10(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}
}   // namespace f4m_14265cb10

// @f4 0x14265cc40
namespace f4m_14265cc40 {
extern "C" {
    extern void* DAT_1430593a8;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_14265cc40 {
    ~Member_14265cc40() {
        FUN_14260c2a0(this);
    }
};

struct Base_14265cc40 {
    void* vftable;
    ~Base_14265cc40() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_14265cc40 : public Base_14265cc40 {
    char unk08[0x215d0];
    Member_14265cc40 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_14265cc40();
};

// src: PDB 1.10.155
HttpRequest_14265cc40::~HttpRequest_14265cc40() {
    vftable = &DAT_1430593a8;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_14265cc40

// @f4 0x14265cca0
namespace f4m_14265cca0 {
extern "C" {
    extern void* DAT_1430593a8;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
    void FUN_140003110(void* p);
}

struct Member_14265cca0 {
    ~Member_14265cca0() {
        FUN_14260c2a0(this);
    }
};

struct Base_14265cca0 {
    void* vftable;
    ~Base_14265cca0() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_14265cca0 : public Base_14265cca0 {
    char unk08[0x215d0];
    Member_14265cca0 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_14265cca0() {
        vftable = &DAT_1430593a8;
        if (m_cb_fn) {
            m_cb_fn(m_cb_ctx);
        }
        m_cb_ctx = 0;
    }
};

// src: PDB 1.10.155
void* scalar_dtor_14265cca0(HttpRequest_14265cca0* p, unsigned int flags) {
    p->~HttpRequest_14265cca0();
    if (flags & 1) {
        FUN_140003110(p);
    }
    return p;
}
}   // namespace f4m_14265cca0

// @f4 0x14265ce30
namespace f4m_14265ce30 {
// The text returned for the special message kind.
// src: string in the executable ("Possible causes:")
extern "C" char DAT_14305c3a0[];

// Looks up the message text of a child object.
// src: reasoned name
extern "C" char* FUN_14267f480(void* self, int32_t kind);

// A child object whose message text starts at 0x248.
// src: reasoned name
struct ChildText {
    uint8_t pad00[0x248];
    char text[1];  // 0x248
};

// An object that caches its child at 0x22648.
// src: reasoned name
struct MessageOwner {
    uint8_t pad00[0x22648];
    ChildText* child;  // 0x22648
};

// Returns the message text for the requested kind.
// src: reasoned name
char* MessageOwner_GetText(MessageOwner* self, int32_t kind)
{
    if (kind == 0x191)
        return DAT_14305c3a0;

    ChildText* child = self->child;
    if (child != NULL) {
        char* text = child->text;
        return text;
    }

    char* text = FUN_14267f480(self, kind);
    return text;
}
}   // namespace f4m_14265ce30
