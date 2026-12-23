// src/f4staging/f4blk_140430000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x140438020
namespace f4m_140438020 {
struct Object;
struct Owner;
Owner* FUN_140444490(Object* object);
void FUN_140479720(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140438020(Object* object)
{
    FUN_140479720(FUN_140444490(object), object);
}
}   // namespace f4m_140438020

// @f4 0x140438050
namespace f4m_140438050 {
uint64_t FUN_140444490();
uint64_t FUN_140465920(uint64_t, uint64_t);

uint64_t FUN_140438050(uint64_t arg1)
{
    uint8_t outputValue1;
    outputValue1 = static_cast<uint8_t>(arg1);
    const uint64_t callResult1 = FUN_140444490();
    const uint64_t callResult2 = FUN_140465920(callResult1, reinterpret_cast<uintptr_t>(&outputValue1));
    return callResult2;
}
}   // namespace f4m_140438050

// @f4 0x140438080
namespace f4m_140438080 {
struct Object;
struct Owner;
Owner* FUN_140443ef0(Object* object);
void FUN_14046df80(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140438080(Object* object)
{
    FUN_14046df80(FUN_140443ef0(object), object);
}
}   // namespace f4m_140438080

// @f4 0x1404380b0
namespace f4m_1404380b0 {
struct Object;
struct Owner;
Owner* FUN_140443ef0(Object* object);
void FUN_140478880(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_1404380b0(Object* object)
{
    FUN_140478880(FUN_140443ef0(object), object);
}
}   // namespace f4m_1404380b0

// @f4 0x140438140
namespace f4m_140438140 {
struct Object;
struct Owner;
Owner* FUN_140442410(Object* object);
void FUN_1404696f0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140438140(Object* object)
{
    FUN_1404696f0(FUN_140442410(object), object);
}
}   // namespace f4m_140438140

// @f4 0x140438170
namespace f4m_140438170 {
struct Object;
struct Owner;
Owner* FUN_140442410(Object* object);
void FUN_1404742a0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140438170(Object* object)
{
    FUN_1404742a0(FUN_140442410(object), object);
}
}   // namespace f4m_140438170

// @f4 0x1404381a0
namespace f4m_1404381a0 {
struct Object_1404381a0;
struct Object2_1404381a0;
struct Object3_1404381a0;
struct Object4_1404381a0;
struct Object5_1404381a0;

struct Object_1404381a0
{
    Object2_1404381a0* m0; // +0x0
};

struct Object2_1404381a0
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
    uint8_t pad21[0x7];
    int m28; // +0x28
};

struct Object3_1404381a0
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object4_1404381a0
{
    virtual void unk0();
    virtual void* unk8();
    int m8; // +0x8
};

struct Object5_1404381a0
{
    virtual void unk0();
    virtual void* unk8();
    int m8; // +0x8
};

struct StackObj20_1404381a0
{
    Object3_1404381a0* m0; // +0x0
    unsigned char m8; // +0x8
};


void* FUN_140442410(unsigned char, Object_1404381a0*);
void* FUN_14045bd20(void*, void*);

void FUN_1404381a0(unsigned char apArg1, Object_1404381a0* apArg2)
{
    StackObj20_1404381a0 tmp;
    tmp.m0 = (Object3_1404381a0*)apArg2->m0;
    void* value2 = apArg2->m0;
    if (apArg2->m0 != 0)
    {
        _InterlockedIncrement((long*)&apArg2->m0->m28);
    }
    tmp.m0 = (Object3_1404381a0*)value2;
    tmp.m8 = apArg1;
    void* result = FUN_140442410(apArg1, apArg2);
    FUN_14045bd20(result, &tmp);
    if (tmp.m0 != 0)
    {
        Object4_1404381a0* sub = (Object4_1404381a0*)&tmp.m0->m20;
        long result3 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((result3 - 1) & 0x3ff) == 0)
        {
            sub->unk8();
        }
    }
    if (apArg2->m0 != 0)
    {
        Object5_1404381a0* sub2 = (Object5_1404381a0*)&apArg2->m0->m20;
        if (((_InterlockedExchangeAdd((long*)&sub2->m8, -1) - 1) & 0x3ff) == 0)
        {
            sub2->unk8();
        }
    }
}
}   // namespace f4m_1404381a0

// @f4 0x140438240
namespace f4m_140438240 {
struct Object;
struct Owner;
Owner* FUN_140442e10(Object* object);
void FUN_14046b1f0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140438240(Object* object)
{
    FUN_14046b1f0(FUN_140442e10(object), object);
}
}   // namespace f4m_140438240

// @f4 0x140438270
namespace f4m_140438270 {
struct Object;
struct Owner;
Owner* FUN_140442e10(Object* object);
void FUN_140475ca0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140438270(Object* object)
{
    FUN_140475ca0(FUN_140442e10(object), object);
}
}   // namespace f4m_140438270

// @f4 0x1404382a0
namespace f4m_1404382a0 {
void* FUN_140442e10(void* a, bool b, void** c, bool d);
void FUN_14045ed20(void* obj, void* args);

void FUN_1404382a0(void* a, bool b, void** c, bool d) {
    struct {
        void* ref;
        void* a;
        bool b;
        bool d;
    } args;

    void* first = *c;
    args.ref = first;
    if (first) {
        _InterlockedIncrement((long*)((char*)first + 0x28));
    }
    args.ref = first;
    args.a = a;
    args.b = b;
    args.d = d;

    void* obj = FUN_140442e10(a, b, c, d);
    FUN_14045ed20(obj, &args);

    void* ref = args.ref;
    if (ref) {
        void* sub = (char*)ref + 0x20;
        if ((_InterlockedDecrement((long*)((char*)sub + 8)) & 0x3ff) == 0) {
            void** vtbl = *(void***)sub;
            ((void (*)(void*))vtbl[1])(sub);
        }
    }

    void* held = *c;
    if (held) {
        void* sub = (char*)held + 0x20;
        if ((_InterlockedDecrement((long*)((char*)sub + 8)) & 0x3ff) == 0) {
            void** vtbl = *(void***)sub;
            ((void (*)(void*))vtbl[1])(sub);
        }
    }
}
}   // namespace f4m_1404382a0

// @f4 0x140438340
namespace f4m_140438340 {
struct Object;
struct Owner;
Owner* FUN_140443590(Object* object);
void FUN_14046c630(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140438340(Object* object)
{
    FUN_14046c630(FUN_140443590(object), object);
}
}   // namespace f4m_140438340

// @f4 0x140438370
namespace f4m_140438370 {
struct Object;
struct Owner;
Owner* FUN_140443590(Object* object);
void FUN_140477020(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140438370(Object* object)
{
    FUN_140477020(FUN_140443590(object), object);
}
}   // namespace f4m_140438370

// @f4 0x1404383a0
namespace f4m_1404383a0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object2* m0;
};

struct Object2
{
    uint8_t pad0[0x28];
    int m28;
};

struct Object3
{
    uint8_t pad0[0x20];
    unsigned char m20;
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    int m8;
};

struct Event
{
    Object3* actor;
};

extern "C" void* FUN_140443590(Object* object);
extern "C" void FUN_140461120(void* source, const Event* event);

void FUN_1404383a0(Object* aspActor)
{
    Object2* actor = aspActor->m0;
    Event event;
    event.actor = (Object3*)actor;
    if (actor != 0)
    {
        _InterlockedIncrement((long*)&actor->m28);
    }
    event.actor = (Object3*)actor;
    void* source = FUN_140443590(aspActor);
    FUN_140461120(source, &event);
    Object3* value = event.actor;
    if (value != 0)
    {
        Object4* sub = (Object4*)((uint8_t*)value + 0x20);
        long oldValue = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((oldValue - 1) & 0x3ff) == 0)
        {
            sub->vf1();
        }
    }
}
}   // namespace f4m_1404383a0

// @f4 0x140438400
namespace f4m_140438400 {
struct Object;
struct Owner;
Owner* FUN_140443310(Object* object);
void FUN_14046bf70(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140438400(Object* object)
{
    FUN_14046bf70(FUN_140443310(object), object);
}
}   // namespace f4m_140438400

// @f4 0x140438430
namespace f4m_140438430 {
struct Object;
struct Owner;
Owner* FUN_140443310(Object* object);
void FUN_1404769a0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140438430(Object* object)
{
    FUN_1404769a0(FUN_140443310(object), object);
}
}   // namespace f4m_140438430

// @f4 0x1404384c0
namespace f4m_1404384c0 {
struct Object;
struct Owner;
Owner* FUN_140441ab0(Object* object);
void FUN_140467da0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_1404384c0(Object* object)
{
    FUN_140467da0(FUN_140441ab0(object), object);
}
}   // namespace f4m_1404384c0

// @f4 0x1404384f0
namespace f4m_1404384f0 {
struct Object;
struct Owner;
Owner* FUN_140441ab0(Object* object);
void FUN_140472a40(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_1404384f0(Object* object)
{
    FUN_140472a40(FUN_140441ab0(object), object);
}
}   // namespace f4m_1404384f0

// @f4 0x140438520
namespace f4m_140438520 {
struct ReferenceState {
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long references;
};

struct ObjectReference {
    unsigned char formState[0x20];
    ReferenceState reference;
};

struct ObjectPtr {
    ObjectReference* object;

    static ObjectReference* Retain(ObjectReference* object)
    {
        if (object)
            _InterlockedIncrement(&object->reference.references);
        return object;
    }

    explicit ObjectPtr(const ObjectPtr& source) : object(source.object)
    {
        object = Retain(object);
    }

    void Release()
    {
        ObjectReference* retained = object;
        if (retained) {
            ReferenceState* state = &retained->reference;
            long remaining = _InterlockedExchangeAdd(&state->references, -1) - 1;
            if (!(remaining & 0x3ff))
                state->DeleteThis();
        }
    }
};

struct UpdateRequest {
    ObjectPtr reference;
    bool enabled;

    UpdateRequest(const ObjectPtr& source, bool value) : reference(source), enabled(value) {}
};

struct UpdateQueue;

extern "C" {
    UpdateQueue* FUN_140441ab0(const ObjectPtr*);
    void FUN_140459020(UpdateQueue*, UpdateRequest*);
}

void FUN_140438520(const ObjectPtr* reference, bool enabled)
{
    UpdateRequest request(*reference, enabled);
    UpdateQueue* queue = FUN_140441ab0(reference);
    FUN_140459020(queue, &request);
    request.reference.Release();
}
}   // namespace f4m_140438520

// @f4 0x140438580
namespace f4m_140438580 {
struct Object;
struct Owner;
Owner* FUN_1404416f0(Object* object);
void FUN_140467380(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140438580(Object* object)
{
    FUN_140467380(FUN_1404416f0(object), object);
}
}   // namespace f4m_140438580

// @f4 0x1404385b0
namespace f4m_1404385b0 {
struct Object;
struct Owner;
Owner* FUN_1404416f0(Object* object);
void FUN_140472080(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_1404385b0(Object* object)
{
    FUN_140472080(FUN_1404416f0(object), object);
}
}   // namespace f4m_1404385b0

// @f4 0x140438640
namespace f4m_140438640 {
struct Object;
struct Owner;
Owner* FUN_1404413d0(Object* object);
void FUN_140466b10(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140438640(Object* object)
{
    FUN_140466b10(FUN_1404413d0(object), object);
}
}   // namespace f4m_140438640

// @f4 0x140438670
namespace f4m_140438670 {
struct Object;
struct Owner;
Owner* FUN_1404413d0(Object* object);
void FUN_140471860(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140438670(Object* object)
{
    FUN_140471860(FUN_1404413d0(object), object);
}
}   // namespace f4m_140438670

// @f4 0x140438700
namespace f4m_140438700 {
struct Object;
struct Owner;
Owner* FUN_1404415b0(Object* object);
void FUN_140467020(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140438700(Object* object)
{
    FUN_140467020(FUN_1404415b0(object), object);
}
}   // namespace f4m_140438700

// @f4 0x140438730
namespace f4m_140438730 {
struct Object;
struct Owner;
Owner* FUN_1404415b0(Object* object);
void FUN_140471d40(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140438730(Object* object)
{
    FUN_140471d40(FUN_1404415b0(object), object);
}
}   // namespace f4m_140438730

// @f4 0x140438760
namespace f4m_140438760 {
uint64_t FUN_1404415b0();
uint64_t FUN_140457820(uint64_t, uint64_t);

uint64_t FUN_140438760(float arg1)
{
    float outputValue1;
    outputValue1 = arg1;
    const uint64_t callResult1 = FUN_1404415b0();
    const uint64_t callResult2 = FUN_140457820(callResult1, reinterpret_cast<uintptr_t>(&outputValue1));
    return callResult2;
}
}   // namespace f4m_140438760

// @f4 0x140438790
namespace f4m_140438790 {
struct Object;
struct Owner;
Owner* FUN_140441790(Object* object);
void FUN_140467530(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140438790(Object* object)
{
    FUN_140467530(FUN_140441790(object), object);
}
}   // namespace f4m_140438790

// @f4 0x1404387c0
namespace f4m_1404387c0 {
struct Object;
struct Owner;
Owner* FUN_140441790(Object* object);
void FUN_140472220(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_1404387c0(Object* object)
{
    FUN_140472220(FUN_140441790(object), object);
}
}   // namespace f4m_1404387c0

// @f4 0x1404387f0
namespace f4m_1404387f0 {
uint64_t FUN_140441790();
void FUN_140458120(uint64_t object, uint64_t* values);

void FUN_1404387f0(uint64_t first, uint64_t second)
{
    uint64_t values[2] = { first, second };
    uint64_t object = FUN_140441790();
    FUN_140458120(object, values);
}
}   // namespace f4m_1404387f0

// @f4 0x140438820
namespace f4m_140438820 {
struct Object;
struct Owner;
Owner* FUN_140441470(Object* object);
void FUN_140466cc0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140438820(Object* object)
{
    FUN_140466cc0(FUN_140441470(object), object);
}
}   // namespace f4m_140438820

// @f4 0x140438850
namespace f4m_140438850 {
struct Object;
struct Owner;
Owner* FUN_140441470(Object* object);
void FUN_140471a00(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140438850(Object* object)
{
    FUN_140471a00(FUN_140441470(object), object);
}
}   // namespace f4m_140438850

// @f4 0x1404388e0
namespace f4m_1404388e0 {
struct Object;
struct Owner;
Owner* FUN_140441830(Object* object);
void FUN_1404676e0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_1404388e0(Object* object)
{
    FUN_1404676e0(FUN_140441830(object), object);
}
}   // namespace f4m_1404388e0

// @f4 0x140438910
namespace f4m_140438910 {
struct Object;
struct Owner;
Owner* FUN_140441830(Object* object);
void FUN_1404723c0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140438910(Object* object)
{
    FUN_1404723c0(FUN_140441830(object), object);
}
}   // namespace f4m_140438910

// @f4 0x140438940
namespace f4m_140438940 {
// Queues a {reference, value} message with the manager from FUN_140441830 (FUN_140458420), keeping a handle
// reference on the object for the message's lifetime. Real name unknown.

// src: RTTI (BSHandleRefObject: NiRefObject with the handle count in the upper bits of the refcount)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() throw() { _InterlockedIncrement(&refCount); }
    void DecRefCount() throw()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    volatile long refCount;   // 08
};

class TESObjectREFR
{
public:
    char unk00[0x20];
    BSHandleRefObject handleRefObject;   // 20
};

template <class T>
class NiPointer
{
public:
    NiPointer(const NiPointer& rhs) : object(rhs.object) { Attach(object); }
    void Attach(T* p) throw()
    {
        if (p)
            p->handleRefObject.IncRefCount();
        object = p;
    }
    ~NiPointer() throw()
    {
        if (object)
            object->handleRefObject.DecRefCount();
    }

    T* object;
};

struct RefMessage
{
    RefMessage(const NiPointer<TESObjectREFR>& ref, uint64_t value) : ref(ref), value(value) {}

    NiPointer<TESObjectREFR> ref;   // 00
    uint64_t value;                 // 08
};

struct MessageManager;
MessageManager* FUN_140441830() throw();
void FUN_140458420(MessageManager* manager, const RefMessage& message) throw();

void FUN_140438940(const NiPointer<TESObjectREFR>& ref, uint64_t value)
{
    RefMessage message(ref, value);
    FUN_140458420(FUN_140441830(), message);
}
}   // namespace f4m_140438940

// @f4 0x1404389b0
namespace f4m_1404389b0 {
struct Object;
struct Owner;
Owner* FUN_140441650(Object* object);
void FUN_1404671d0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_1404389b0(Object* object)
{
    FUN_1404671d0(FUN_140441650(object), object);
}
}   // namespace f4m_1404389b0

// @f4 0x1404389e0
namespace f4m_1404389e0 {
struct Object;
struct Owner;
Owner* FUN_140441650(Object* object);
void FUN_140471ee0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_1404389e0(Object* object)
{
    FUN_140471ee0(FUN_140441650(object), object);
}
}   // namespace f4m_1404389e0

// @f4 0x140438a10
namespace f4m_140438a10 {
void* FUN_140441650();
void FUN_140457b20(void* apThis, void** apValue);

void FUN_140438a10(void* apValue)
{
	void* pValue = apValue;
	FUN_140457b20(FUN_140441650(), &pValue);
}
}   // namespace f4m_140438a10

// @f4 0x140438a40
namespace f4m_140438a40 {
struct Object;
struct Owner;
Owner* FUN_1404418d0(Object* object);
void FUN_140467890(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140438a40(Object* object)
{
    FUN_140467890(FUN_1404418d0(object), object);
}
}   // namespace f4m_140438a40

// @f4 0x140438a70
namespace f4m_140438a70 {
struct Object;
struct Owner;
Owner* FUN_1404418d0(Object* object);
void FUN_140472560(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140438a70(Object* object)
{
    FUN_140472560(FUN_1404418d0(object), object);
}
}   // namespace f4m_140438a70

// @f4 0x140438aa0
namespace f4m_140438aa0 {
struct Manager;

// The scratch value the call fills in.  src: reasoned name
struct Scratch {
    void* value;
};

Manager* FUN_1404418d0();
void FUN_140458720(Manager* manager, Scratch* scratch);

// Runs the step on the current manager.
void FUN_140438aa0()
{
    Scratch scratch;
    FUN_140458720(FUN_1404418d0(), &scratch);
}
}   // namespace f4m_140438aa0

// @f4 0x140438ad0
namespace f4m_140438ad0 {
struct Object;
struct Owner;
Owner* FUN_140441510(Object* object);
void FUN_140466e70(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140438ad0(Object* object)
{
    FUN_140466e70(FUN_140441510(object), object);
}
}   // namespace f4m_140438ad0

// @f4 0x140438b00
namespace f4m_140438b00 {
struct Object;
struct Owner;
Owner* FUN_140441510(Object* object);
void FUN_140471ba0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140438b00(Object* object)
{
    FUN_140471ba0(FUN_140441510(object), object);
}
}   // namespace f4m_140438b00

// @f4 0x140438b90
namespace f4m_140438b90 {
struct Object;
struct Owner;
Owner* FUN_140441970(Object* object);
void FUN_140467a40(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140438b90(Object* object)
{
    FUN_140467a40(FUN_140441970(object), object);
}
}   // namespace f4m_140438b90

// @f4 0x140438bc0
namespace f4m_140438bc0 {
struct Object;
struct Owner;
Owner* FUN_140441970(Object* object);
void FUN_140472700(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140438bc0(Object* object)
{
    FUN_140472700(FUN_140441970(object), object);
}
}   // namespace f4m_140438bc0

// @f4 0x140438c50
namespace f4m_140438c50 {
struct Object;
struct Owner;
Owner* FUN_140441a10(Object* object);
void FUN_140467bf0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140438c50(Object* object)
{
    FUN_140467bf0(FUN_140441a10(object), object);
}
}   // namespace f4m_140438c50

// @f4 0x140438c80
namespace f4m_140438c80 {
struct Object;
struct Owner;
Owner* FUN_140441a10(Object* object);
void FUN_1404728a0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140438c80(Object* object)
{
    FUN_1404728a0(FUN_140441a10(object), object);
}
}   // namespace f4m_140438c80

// @f4 0x140438d20
namespace f4m_140438d20 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140438d20(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140438d20

// @f4 0x140438da0
namespace f4m_140438da0 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140438da0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140438da0

// @f4 0x140438e30
namespace f4m_140438e30 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1438ccfd0;

void FUN_1400041b0(DispatchSink* sink, Record* record);

bool FUN_140438e30(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400041b0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140438e30

// @f4 0x140438e80
namespace f4m_140438e80 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140438e80(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140438e80

// @f4 0x140438f00
namespace f4m_140438f00 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_140438f00(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140438f00

// @f4 0x140438f20
namespace f4m_140438f20 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_140438f20(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140438f20
