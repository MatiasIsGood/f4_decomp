// src/f4staging/f4blk_140430000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "TESForm.h"
#include <stdint.h>

// @f4 0x140436010
namespace f4m_140436010 {
struct Object;
struct Owner;
Owner* FUN_140444670(Object* object);
void FUN_14046f3c0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140436010(Object* object)
{
    FUN_14046f3c0(FUN_140444670(object), object);
}
}   // namespace f4m_140436010

// @f4 0x140436040
namespace f4m_140436040 {
struct Object;
struct Owner;
Owner* FUN_140444670(Object* object);
void FUN_140479c00(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140436040(Object* object)
{
    FUN_140479c00(FUN_140444670(object), object);
}
}   // namespace f4m_140436040

// @f4 0x140436070
namespace f4m_140436070 {
struct vc0 {
    virtual void s0();
    virtual void s1();
};
struct vc1 {
    virtual void s0();
    virtual void s1();
};

__int64 FUN_140444670();
void FUN_140466220(__int64, __int64);
void FUN_140fbde20(__int64);
void FUN_140fbdef0(__int64);
void FUN_141b41d70(__int64, __int64);
void FUN_141b41e60(__int64);

void FUN_140436070(__int64 a0, __int64 a1, int a2, int a3, __int64 a4)
{
    struct { __int64 q[33]; } lframe;
    __int64 v1005;
    __int64 v1006;
    unsigned int v1007;
    unsigned int v1008;
    __int64 v1009;
    __int64 v1023;
    __int64 v1024;
    __int64 v1025;
    __int64 v1026;
    __int64 v1044;
    __int64 v1053;
    __int64 v1054;
    __int64 v1068;
    __int64 v1082;
    unsigned int v1083;
    __int64 v1084;
    unsigned int v1085;
    unsigned int v1087;
    __int64 v1088;
    __int64 v1102;
    __int64 v1103;
    unsigned int v1105;
    __int64 v1106;
    __int64 v1120;
    __int64 v1134;
    __int64 v1135;
    __int64 v1136;
    __int64 v1137;
    __int64 v_l8;
    __int64 t3;
    int t5;
    __int64 t7;
    int t9;
    __int64 t16;
    unsigned int t18;
    __int64 t22;
    unsigned int t24;
    __int64 v_w_rsp;
    v1005 = (__int64)((__int64)(a0));
    v1006 = (__int64)((__int64)&lframe);
    v1007 = (unsigned int)((unsigned int)(a3));
    v1008 = (unsigned int)((unsigned int)(a2));
    v1009 = (__int64)((__int64)(a1));
    FUN_140fbde20((__int64)(v1006));
    v1023 = (__int64)(*(__int64*)((char*)(v1005)));
    *(__int64*)((char*)((__int64)&lframe) + 224) = (__int64)(v1023);
    if (v1023 != (__int64)0) {
        t3 = (__int64)((__int64)&*(int*)((char*)(v1023) + 40));
        t5 = (int)_InterlockedIncrement((long*)(t3));
    }
    *(__int64*)((char*)((__int64)&lframe) + 224) = (__int64)(v1023);
    v1024 = (__int64)(*(__int64*)((char*)(v1009)));
    *(__int64*)((char*)((__int64)&lframe) + 232) = (__int64)(v1024);
    if (v1024 != (__int64)0) {
        t7 = (__int64)((__int64)&*(int*)((char*)(v1024) + 40));
        t9 = (int)_InterlockedIncrement((long*)(t7));
    }
    v1025 = (__int64)((__int64)(a4));
    v1026 = (__int64)((__int64)&lframe + (__int64)240);
    *(__int64*)((char*)((__int64)&lframe) + 232) = (__int64)(v1024);
    FUN_141b41d70((__int64)(v1026), (__int64)(v1025));
    *(int*)((char*)((__int64)&lframe) + 248) = (int)(v1008);
    *(int*)((char*)((__int64)&lframe) + 252) = (int)(v1007);
    *(unsigned char*)((char*)((__int64)&lframe) + 256) = (unsigned char)((unsigned char)0);
    v1044 = (__int64)FUN_140444670();
    v1053 = (__int64)((__int64)&lframe);
    v1054 = (__int64)(v1044);
    FUN_140466220((__int64)(v1054), (__int64)(v1053));
    v1068 = (__int64)((__int64)&lframe + (__int64)240);
    FUN_141b41e60((__int64)(v1068));
    v1082 = (__int64)(*(__int64*)((char*)((__int64)&lframe) + 232));
    v1083 = (unsigned int)((int)(-1));
    if (v1082 != (__int64)0) {
        v1084 = (__int64)(v1082 + (__int64)32);
        v1085 = (unsigned int)(v1083);
        t16 = (__int64)((__int64)&*(int*)((char*)(v1084) + 8));
        v1087 = (int)_InterlockedDecrement((long*)(t16));
        t18 = (unsigned int)(v1087 & (unsigned int)1023);
        if (t18 == (unsigned int)0) {
            v1088 = (__int64)(*(__int64*)((char*)(v1084)));
            ((vc0*)(v1084))->s1();
        }
    }
    v1102 = (__int64)(*(__int64*)((char*)((__int64)&lframe) + 224));
    if (v1102 != (__int64)0) {
        v1103 = (__int64)(v1102 + (__int64)32);
        t22 = (__int64)((__int64)&*(int*)((char*)(v1103) + 8));
        v1105 = (int)_InterlockedDecrement((long*)(t22));
        t24 = (unsigned int)(v1105 & (unsigned int)1023);
        if (t24 == (unsigned int)0) {
            v1106 = (__int64)(*(__int64*)((char*)(v1103)));
            ((vc1*)(v1103))->s1();
        }
    }
    v1120 = (__int64)((__int64)&lframe);
    FUN_140fbdef0((__int64)(v1120));
    v1134 = (__int64)((__int64)&v_l8);
    v1135 = (__int64)(*(__int64*)((char*)(v1134) + 16));
    v1136 = (__int64)(*(__int64*)((char*)(v1134) + 24));
    v1137 = (__int64)(*(__int64*)((char*)(v1134) + 32));
    v_w_rsp = (__int64)(v1134);
    return;
}
}   // namespace f4m_140436070

// @f4 0x140436270
namespace f4m_140436270 {
struct Object;
struct Owner;
Owner* FUN_140441b50(Object* object);
void FUN_140467f50(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140436270(Object* object)
{
    FUN_140467f50(FUN_140441b50(object), object);
}
}   // namespace f4m_140436270

// @f4 0x1404362a0
namespace f4m_1404362a0 {
struct Object;
struct Owner;
Owner* FUN_140441b50(Object* object);
void FUN_140472be0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_1404362a0(Object* object)
{
    FUN_140472be0(FUN_140441b50(object), object);
}
}   // namespace f4m_1404362a0

// @f4 0x1404362d0
namespace f4m_1404362d0 {
struct RefCount_1404362d0 {
    virtual void Slot0();
    virtual void DeleteThis();
    volatile long count;
};

class TESObjectREFR {
public:
    char pad[0x20];
    RefCount_1404362d0 handle;
};

template <class T>
class NiPointer {
public:
    NiPointer() throw() : m_pObject(0) {}
    NiPointer(const NiPointer& o) throw() : m_pObject(o.m_pObject)
    {
        T* p = o.m_pObject;
        if (p) _InterlockedIncrement(&p->handle.count);
        m_pObject = p;
    }
    ~NiPointer() throw()
    {
        if (m_pObject) {
            RefCount_1404362d0* c = &m_pObject->handle;
            if (((_InterlockedExchangeAdd(&c->count, -1) - 1) & 0x3ff) == 0)
                c->DeleteThis();
        }
    }
    T* m_pObject;
};

class BSFixedString {
public:
    BSFixedString(const char* s) throw();
    ~BSFixedString() throw();
    const char* data;
};

struct HolotapeChatterEvent {
    NiPointer<TESObjectREFR> spRef;      // 0x00
    BSFixedString sChatter;              // 0x08
    float fNumericData;                  // 0x10
    NiPointer<TESObjectREFR> spTapeRef;  // 0x18
    uint32_t uiTapeBaseID;               // 0x20
    uint16_t usTapeUniqueID;             // 0x24
};

template <class T> class BSTEventSource {
public:
    void Notify(const T& evn) throw();
};

struct HolotapeChatterEventSource;
BSTEventSource<HolotapeChatterEvent>* FUN_140441b50() throw();

namespace TESObjectREFR_Events {
// src: PC_PDB_2019 0x1404362d0
void SendHolotapeChatter(const NiPointer<TESObjectREFR>& aspRef, const NiPointer<TESObjectREFR>& aspTapeRef,
                         unsigned int auiTapeBaseID, unsigned short ausTapeUniqueID, const char* apChatter, float afNumericData);
}

void TESObjectREFR_Events::SendHolotapeChatter(const NiPointer<TESObjectREFR>& aspRef, const NiPointer<TESObjectREFR>& aspTapeRef,
                         unsigned int auiTapeBaseID, unsigned short ausTapeUniqueID, const char* apChatter, float afNumericData)
{
    HolotapeChatterEvent evn = { aspRef, BSFixedString(apChatter), afNumericData, aspTapeRef, auiTapeBaseID, ausTapeUniqueID };
    FUN_140441b50()->Notify(evn);
}
}   // namespace f4m_1404362d0

// @f4 0x1404363c0
namespace f4m_1404363c0 {
struct Object;
struct Owner;
Owner* FUN_140441bf0(Object* object);
void FUN_140468100(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_1404363c0(Object* object)
{
    FUN_140468100(FUN_140441bf0(object), object);
}
}   // namespace f4m_1404363c0

// @f4 0x1404363f0
namespace f4m_1404363f0 {
struct Object;
struct Owner;
Owner* FUN_140441bf0(Object* object);
void FUN_140472d80(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_1404363f0(Object* object)
{
    FUN_140472d80(FUN_140441bf0(object), object);
}
}   // namespace f4m_1404363f0

// @f4 0x140436420
namespace f4m_140436420 {
struct ReferenceCounter
{
    virtual void Destroy();
    virtual void DeleteThis();

    long references;

    void Acquire()
    {
        _InterlockedIncrement(&references);
    }

    void Release()
    {
        if ((_InterlockedDecrement(&references) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct ObjectReference
{
    void* formVtable;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formId;
    uint16_t loadState;
    uint8_t formType;
    ReferenceCounter handle;
};

struct ReferencePtr
{
    ObjectReference* reference;

    void Acquire(ObjectReference* object)
    {
        reference = object;
        if (reference)
            reference->handle.Acquire();
    }

    void Release()
    {
        if (reference)
            reference->handle.Release();
    }
};

struct ReferenceRequest
{
    ReferencePtr firstObject;
    ReferencePtr secondObject;
    uint32_t eventId;
    uint16_t eventFlags;
};

struct EventDispatcher;
EventDispatcher* FUN_140441bf0();
void FUN_140459620(EventDispatcher* dispatcher, const ReferenceRequest* request);

void FUN_140436420(ObjectReference* firstObject, ObjectReference* secondObject,
                   uint32_t eventId, uint16_t eventFlags)
{
    ReferenceRequest request;
    request.firstObject.Acquire(firstObject);
    request.secondObject.Acquire(secondObject);
    request.eventId = eventId;
    request.eventFlags = eventFlags;
    FUN_140459620(FUN_140441bf0(), &request);
    request.secondObject.Release();
    request.firstObject.Release();
}
}   // namespace f4m_140436420

// @f4 0x1404364c0
namespace f4m_1404364c0 {
struct Object;
struct Owner;
Owner* FUN_1404445d0(Object* object);
void FUN_14046f210(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_1404364c0(Object* object)
{
    FUN_14046f210(FUN_1404445d0(object), object);
}
}   // namespace f4m_1404364c0

// @f4 0x1404364f0
namespace f4m_1404364f0 {
struct Object;
struct Owner;
Owner* FUN_1404445d0(Object* object);
void FUN_140479a60(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_1404364f0(Object* object)
{
    FUN_140479a60(FUN_1404445d0(object), object);
}
}   // namespace f4m_1404364f0

// @f4 0x140436520
namespace f4m_140436520 {
// Returns the shared task queue.  src: reasoned name
void* FUN_1404445d0();

// Submits the job through the queue with its packed argument block.  src: reasoned name
void FUN_140465f20(void* queue, void* arguments);

// Reference counter shared by the payload objects.  src: reasoned name
struct ControlBlock {
    void** vtable;          // +0
    volatile long count;    // +8
};

// Reference-counted payload handed to the queue.  src: reasoned name
struct Payload {
    char pad000[0x20];
    ControlBlock control;   // +0x20
};

// Job argument block.  src: reasoned name
struct JobArguments {
    Payload* object;        // +0
    void* first;            // +8
    void* second;           // +0x10
};

// Submits the job and releases the payload reference.  src: reasoned name
void FUN_140436520(JobArguments* job, void* first, void* second)
{
    Payload* object = (Payload*)*(void**)job;

    JobArguments arguments;
    arguments.object = object;
    if (object)
        _InterlockedIncrement(&object->control.count);
    arguments.object = object;
    arguments.first = first;
    arguments.second = second;

    FUN_140465f20(FUN_1404445d0(), &arguments);

    Payload* submitted = arguments.object;
    if (submitted) {
        ControlBlock* control = &submitted->control;
        long count = _InterlockedExchangeAdd(&control->count, -1) - 1;
        if ((count & 0x3ff) == 0)
            ((void (*)(ControlBlock*))control->vtable[1])(control);
    }
}
}   // namespace f4m_140436520

// @f4 0x140436590
namespace f4m_140436590 {
struct Object;
struct Owner;
Owner* FUN_140442d70(Object* object);
void FUN_14046b040(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140436590(Object* object)
{
    FUN_14046b040(FUN_140442d70(object), object);
}
}   // namespace f4m_140436590

// @f4 0x1404365c0
namespace f4m_1404365c0 {
struct Object;
struct Owner;
Owner* FUN_140442d70(Object* object);
void FUN_140475b00(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_1404365c0(Object* object)
{
    FUN_140475b00(FUN_140442d70(object), object);
}
}   // namespace f4m_1404365c0

// @f4 0x140436650
namespace f4m_140436650 {
struct Object;
struct Owner;
Owner* FUN_140442f50(Object* object);
void FUN_14046b550(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140436650(Object* object)
{
    FUN_14046b550(FUN_140442f50(object), object);
}
}   // namespace f4m_140436650

// @f4 0x140436680
namespace f4m_140436680 {
struct Object;
struct Owner;
Owner* FUN_140442f50(Object* object);
void FUN_140475fe0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140436680(Object* object)
{
    FUN_140475fe0(FUN_140442f50(object), object);
}
}   // namespace f4m_140436680

// @f4 0x1404366b0
namespace f4m_1404366b0 {
void* FUN_140442f50();
void FUN_14045f320(void* apThis, void** apValue);

void FUN_1404366b0(void* apValue)
{
	void* pValue = apValue;
	FUN_14045f320(FUN_140442f50(), &pValue);
}
}   // namespace f4m_1404366b0

// @f4 0x1404366e0
namespace f4m_1404366e0 {
struct Object;
struct Owner;
Owner* FUN_140442ff0(Object* object);
void FUN_14046b700(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_1404366e0(Object* object)
{
    FUN_14046b700(FUN_140442ff0(object), object);
}
}   // namespace f4m_1404366e0

// @f4 0x140436710
namespace f4m_140436710 {
struct Object;
struct Owner;
Owner* FUN_140442ff0(Object* object);
void FUN_140476180(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140436710(Object* object)
{
    FUN_140476180(FUN_140442ff0(object), object);
}
}   // namespace f4m_140436710

// @f4 0x140436740
namespace f4m_140436740 {
// FUN_140436740: builds an event holding one reference, sends it through the event source,
// then drops the reference it took.

class HandleRefCounted
{
public:
    virtual ~HandleRefCounted();
    virtual void DeleteThis();

    volatile long refCountAndFlags;
};

class RefObjectBase
{
public:
    virtual ~RefObjectBase();

    unsigned char pad08[0x18];
};

class EventRef : public RefObjectBase, public HandleRefCounted
{
};

class EventRefPtr
{
public:
    EventRefPtr(const EventRefPtr& a_rhs) throw() : object(a_rhs.object)
    {
        Attach(a_rhs.object);
    }

    void Attach(EventRef* a_object) throw()
    {
        if (a_object) {
            _InterlockedIncrement(&static_cast<HandleRefCounted*>(a_object)->refCountAndFlags);
        }
        object = a_object;
    }

    ~EventRefPtr() throw()
    {
        if (object) {
            HandleRefCounted* counted = object;
            if ((_InterlockedDecrement(&counted->refCountAndFlags) & 0x3ff) == 0) {
                counted->DeleteThis();
            }
        }
    }

    EventRef* object;
};

struct RefEvent
{
    explicit RefEvent(const EventRefPtr& a_ref) throw() : ref(a_ref) {}

    EventRefPtr ref;
};

struct RefEventSource;

RefEventSource* FUN_140442ff0() throw();
void FUN_14045f620(RefEventSource* a_source, RefEvent* a_event) throw();

void FUN_140436740(const EventRefPtr& a_ref)
{
    RefEvent event(a_ref);
    FUN_14045f620(FUN_140442ff0(), &event);
}
}   // namespace f4m_140436740

// @f4 0x1404367a0
namespace f4m_1404367a0 {
struct Object;
struct Owner;
Owner* FUN_140442eb0(Object* object);
void FUN_14046b3a0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_1404367a0(Object* object)
{
    FUN_14046b3a0(FUN_140442eb0(object), object);
}
}   // namespace f4m_1404367a0

// @f4 0x1404367d0
namespace f4m_1404367d0 {
struct Object;
struct Owner;
Owner* FUN_140442eb0(Object* object);
void FUN_140475e40(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_1404367d0(Object* object)
{
    FUN_140475e40(FUN_140442eb0(object), object);
}
}   // namespace f4m_1404367d0

// @f4 0x140436800
namespace f4m_140436800 {
struct Manager;

// The scratch value the call fills in.  src: reasoned name
struct Scratch {
    void* value;
};

Manager* FUN_140442eb0();
void FUN_14045f020(Manager* manager, Scratch* scratch);

// Runs the step on the current manager.
void FUN_140436800()
{
    Scratch scratch;
    FUN_14045f020(FUN_140442eb0(), &scratch);
}
}   // namespace f4m_140436800

// @f4 0x140436830
namespace f4m_140436830 {
struct Object;
struct Owner;
Owner* FUN_140443090(Object* object);
void FUN_14046b8b0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140436830(Object* object)
{
    FUN_14046b8b0(FUN_140443090(object), object);
}
}   // namespace f4m_140436830

// @f4 0x140436860
namespace f4m_140436860 {
struct Object;
struct Owner;
Owner* FUN_140443090(Object* object);
void FUN_140476320(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140436860(Object* object)
{
    FUN_140476320(FUN_140443090(object), object);
}
}   // namespace f4m_140436860

// @f4 0x140436890
namespace f4m_140436890 {
// Builds a two-reference event on the stack and dispatches it through its event source.

// src: RTTI (class key); handle reference count lives in the low 10 bits
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis() throw();

    void IncRef() { _InterlockedIncrement(&refCount); }
    void DecRef()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0)
            DeleteThis();
    }

    volatile long refCount;
};

// src: RTTI (class key)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

// src: RTTI (class key)
template <class T>
class NiPointer_140436890 {
public:
    NiPointer_140436890(const NiPointer_140436890& other) throw() : object(other.object)
    {
        T* p = object;
        if (p)
            p->IncRef();
        object = p;
    }
    ~NiPointer_140436890() throw()
    {
        if (object)
            object->DecRef();
    }

    T* object;
};

struct RefPairEvent_140436890 {
    RefPairEvent_140436890(const NiPointer_140436890<TESObjectREFR>& a, const NiPointer_140436890<TESObjectREFR>& b, unsigned int v) throw()
        : first(a), second(b), value(v)
    {
    }

    NiPointer_140436890<TESObjectREFR> first;
    NiPointer_140436890<TESObjectREFR> second;
    unsigned int value;
};

struct RefPairEventSource;
RefPairEventSource* FUN_140443090() throw();
void FUN_14045f920(RefPairEventSource* source, const RefPairEvent_140436890* event) throw();

void FUN_140436890(const NiPointer_140436890<TESObjectREFR>& first, const NiPointer_140436890<TESObjectREFR>& second, unsigned int value)
{
    RefPairEvent_140436890 event(first, second, value);
    FUN_14045f920(FUN_140443090(), &event);
}
}   // namespace f4m_140436890

// @f4 0x140436930
namespace f4m_140436930 {
struct Object;
struct Owner;
Owner* FUN_140443130(Object* object);
void FUN_14046ba60(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140436930(Object* object)
{
    FUN_14046ba60(FUN_140443130(object), object);
}
}   // namespace f4m_140436930

// @f4 0x140436960
namespace f4m_140436960 {
struct Object;
struct Owner;
Owner* FUN_140443130(Object* object);
void FUN_1404764c0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140436960(Object* object)
{
    FUN_1404764c0(FUN_140443130(object), object);
}
}   // namespace f4m_140436960

// @f4 0x140436990
namespace f4m_140436990 {
class Counted_140436990
{
public:
    virtual void v0();
    virtual void Destroy();
    volatile long refCount;     // 0x08
};

struct Target_140436990
{
    char pad00[0x20];
    Counted_140436990 counted;  // 0x20
};

struct Ref_140436990
{
    Target_140436990* ptr;
};

struct Request_140436990
{
    Target_140436990* first;    // 0x00
    Target_140436990* second;   // 0x08
    int a;                      // 0x10
    int b;                      // 0x14
};

void* FUN_140443130();
void FUN_14045fc20(void* object, Request_140436990* request);

static void Release(Target_140436990* object)
{
    if (object)
    {
        Counted_140436990* c = &object->counted;
        if (((_InterlockedExchangeAdd(&c->refCount, -1) - 1) & 0x3ff) == 0)
            c->Destroy();
    }
}

void FUN_140436990(Ref_140436990* first, Ref_140436990* second, int a, int b)
{
    Request_140436990 request;
    request.first = first->ptr;
    Target_140436990* p = first->ptr;
    if (p)
        _InterlockedIncrement(&p->counted.refCount);
    request.first = p;
    request.second = second->ptr;
    Target_140436990* q = second->ptr;
    if (q)
        _InterlockedIncrement(&q->counted.refCount);
    request.second = q;
    request.a = a;
    request.b = b;
    FUN_14045fc20(FUN_140443130(), &request);
    Release(request.second);
    Release(request.first);
}
}   // namespace f4m_140436990

// @f4 0x140436a40
namespace f4m_140436a40 {
struct Object;
struct Owner;
Owner* FUN_1404431d0(Object* object);
void FUN_14046bc10(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140436a40(Object* object)
{
    FUN_14046bc10(FUN_1404431d0(object), object);
}
}   // namespace f4m_140436a40

// @f4 0x140436a70
namespace f4m_140436a70 {
struct Object;
struct Owner;
Owner* FUN_1404431d0(Object* object);
void FUN_140476660(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140436a70(Object* object)
{
    FUN_140476660(FUN_1404431d0(object), object);
}
}   // namespace f4m_140436a70

// @f4 0x140436aa0
namespace f4m_140436aa0 {
struct Key140436aa0 {
    uint32_t id;     // 00
    bool value;        // 04
};
// Get the manager.
void* FUN_1404431d0();
void FUN_14045ff20(void* manager, const Key140436aa0* key);

void FUN_140436aa0(uint32_t id, bool value)
{
    Key140436aa0 key;
    key.id = id;
    key.value = value;
    FUN_14045ff20(FUN_1404431d0(), &key);
}
}   // namespace f4m_140436aa0

// @f4 0x140436ad0
namespace f4m_140436ad0 {
struct Object;
struct Owner;
Owner* FUN_1404433b0(Object* object);
void FUN_14046c120(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140436ad0(Object* object)
{
    FUN_14046c120(FUN_1404433b0(object), object);
}
}   // namespace f4m_140436ad0

// @f4 0x140436b00
namespace f4m_140436b00 {
struct Object;
struct Owner;
Owner* FUN_1404433b0(Object* object);
void FUN_140476b40(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140436b00(Object* object)
{
    FUN_140476b40(FUN_1404433b0(object), object);
}
}   // namespace f4m_140436b00

// @f4 0x140436b30
namespace f4m_140436b30 {
// Reference-counted interface embedded at +0x20 of a managed object.
// src: modding community
struct RefCounted {
    virtual void unkVirtual();
    virtual void Destroy();
    volatile long refCount;  // +0x08
};

struct ManagedObject {
    uint64_t unk00, unk08, unk10, unk18;
    RefCounted refCounted;  // +0x20
};

struct Handle {
    ManagedObject* first;
    ManagedObject* second;
    bool flag;
};

// Takes the address of the slot: increment the reference count of the object it holds.
static inline void addRef(ManagedObject** pp) {
    ManagedObject* p = *pp;
    if (p)
        _InterlockedIncrement(&p->refCounted.refCount);
    *pp = p;
}

extern "C" {
void* FUN_1404433b0(ManagedObject** a, ManagedObject** b, bool c);
void FUN_140460820(void* result, Handle* h);
}

void FUN_140436b30(ManagedObject** a, ManagedObject** b, bool c) {
    Handle h;
    h.first = *a;
    addRef(&h.first);
    h.second = *b;
    addRef(&h.second);
    h.flag = c;
    void* result = FUN_1404433b0(a, b, c);
    FUN_140460820(result, &h);

    if (h.second) {
        RefCounted* rc = &h.second->refCounted;
        long old = _InterlockedExchangeAdd(&rc->refCount, -1) - 1;
        if ((old & 0x3ff) == 0)
            rc->Destroy();
    }
    if (h.first) {
        RefCounted* rc = &h.first->refCounted;
        long old = _InterlockedExchangeAdd(&rc->refCount, -1) - 1;
        if ((old & 0x3ff) == 0)
            rc->Destroy();
    }
}
}   // namespace f4m_140436b30

// @f4 0x140436bd0
namespace f4m_140436bd0 {
struct Object;
struct Owner;
Owner* FUN_140443450(Object* object);
void FUN_14046c2d0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140436bd0(Object* object)
{
    FUN_14046c2d0(FUN_140443450(object), object);
}
}   // namespace f4m_140436bd0

// @f4 0x140436c00
namespace f4m_140436c00 {
struct Object;
struct Owner;
Owner* FUN_140443450(Object* object);
void FUN_140476ce0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140436c00(Object* object)
{
    FUN_140476ce0(FUN_140443450(object), object);
}
}   // namespace f4m_140436c00

// @f4 0x140436c30
namespace f4m_140436c30 {
struct Object_140436c30;
struct Object2_140436c30;
struct Object3_140436c30;
struct Object4_140436c30;

struct Object_140436c30
{
    Object2_140436c30* m0; // +0x0
};

struct Object2_140436c30
{
    uint8_t pad0[0x28];
    int m28; // +0x28
};

struct Object3_140436c30
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object4_140436c30
{
    virtual void unk0();
    virtual void* unk8();
    int m8; // +0x8
};

struct StackObj20_140436c30
{
    Object3_140436c30* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};


void* FUN_140443450(int, Object_140436c30*, int);
void* FUN_140460b20(void*, void*);

void FUN_140436c30(int apArg1, Object_140436c30* apArg2, int apArg3)
{
    StackObj20_140436c30 tmp;
    tmp.m0 = (Object3_140436c30*)apArg2->m0;
    void* value2 = apArg2->m0;
    if (apArg2->m0 != 0)
    {
        void* value = apArg2->m0;
        _InterlockedIncrement((long*)&apArg2->m0->m28);
        value2 = value;
    }
    tmp.m0 = (Object3_140436c30*)value2;
    tmp.m8 = apArg1;
    tmp.mc = apArg3;
    void* result = FUN_140443450(apArg1, apArg2, apArg3);
    FUN_140460b20(result, &tmp);
    if (tmp.m0 != 0)
    {
        Object4_140436c30* sub = (Object4_140436c30*)&tmp.m0->m20;
        long result3 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((result3 - 1) & 0x3ff) == 0)
        {
            sub->unk8();
        }
    }
}
}   // namespace f4m_140436c30

// @f4 0x140436ca0
namespace f4m_140436ca0 {
struct Object;
struct Owner;
Owner* FUN_1404434f0(Object* object);
void FUN_14046c480(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140436ca0(Object* object)
{
    FUN_14046c480(FUN_1404434f0(object), object);
}
}   // namespace f4m_140436ca0

// @f4 0x140436cd0
namespace f4m_140436cd0 {
struct Object;
struct Owner;
Owner* FUN_1404434f0(Object* object);
void FUN_140476e80(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140436cd0(Object* object)
{
    FUN_140476e80(FUN_1404434f0(object), object);
}
}   // namespace f4m_140436cd0

// @f4 0x140436d00
namespace f4m_140436d00 {
struct FirstBase_140436d00 {
    virtual void unk00();
    uint8_t unk08[0x18];          
};

struct CountedBase_140436d00 {
    virtual void unk00();
    virtual void release();
    long refCount;                

    void ReleaseReference()
    {
        if ((_InterlockedDecrement(&this->refCount) & 0x3ff) != 0)
            return;
        release();
    }
};

struct RefObject_140436d00 : FirstBase_140436d00, CountedBase_140436d00 {
};

struct CallData_140436d00 {
    RefObject_140436d00* first;   
    RefObject_140436d00* second;  
    uint32_t value;               
    uint16_t index;               
};

static inline RefObject_140436d00* retain_140436d00(RefObject_140436d00* ptr)
{
    if (ptr)
        _InterlockedIncrement(&ptr->refCount);
    return ptr;
}

void* FUN_1404434f0(uint32_t value, uint16_t index, RefObject_140436d00** a, RefObject_140436d00** b);
void FUN_140460e20(void* result, CallData_140436d00* data);

void FUN_140436d00(uint32_t value, uint16_t index, RefObject_140436d00** a, RefObject_140436d00** b)
{
    CallData_140436d00 data;
    RefObject_140436d00* first = *a;
    data.first = first;
    data.first = retain_140436d00(first);
    RefObject_140436d00* second = *b;
    data.second = second;
    data.second = retain_140436d00(second);
    data.value = value;
    data.index = index;

    void* result = FUN_1404434f0(value, index, a, b);
    FUN_140460e20(result, &data);

    if (data.second)
        data.second->ReleaseReference();
    if (data.first)
        data.first->ReleaseReference();
}
}   // namespace f4m_140436d00

// @f4 0x140436db0
namespace f4m_140436db0 {
struct Object;
struct Owner;
Owner* FUN_140443630(Object* object);
void FUN_14046c7e0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140436db0(Object* object)
{
    FUN_14046c7e0(FUN_140443630(object), object);
}
}   // namespace f4m_140436db0

// @f4 0x140436de0
namespace f4m_140436de0 {
struct Object;
struct Owner;
Owner* FUN_140443630(Object* object);
void FUN_1404771c0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140436de0(Object* object)
{
    FUN_1404771c0(FUN_140443630(object), object);
}
}   // namespace f4m_140436de0

// @f4 0x140436e70
namespace f4m_140436e70 {
struct Object;
struct Owner;
Owner* FUN_1404436d0(Object* object);
void FUN_14046c990(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140436e70(Object* object)
{
    FUN_14046c990(FUN_1404436d0(object), object);
}
}   // namespace f4m_140436e70

// @f4 0x140436ea0
namespace f4m_140436ea0 {
struct Object;
struct Owner;
Owner* FUN_1404436d0(Object* object);
void FUN_140477360(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140436ea0(Object* object)
{
    FUN_140477360(FUN_1404436d0(object), object);
}
}   // namespace f4m_140436ea0

// @f4 0x140436ed0
namespace f4m_140436ed0 {
void* FUN_1404436d0();
void FUN_140461720(void* apThis, int* apValue);

void FUN_140436ed0(int aiValue)
{
	int iValue = aiValue;
	FUN_140461720(FUN_1404436d0(), &iValue);
}
}   // namespace f4m_140436ed0

// @f4 0x140436f00
namespace f4m_140436f00 {
struct Object;
struct Owner;
Owner* FUN_140443770(Object* object);
void FUN_14046cb40(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140436f00(Object* object)
{
    FUN_14046cb40(FUN_140443770(object), object);
}
}   // namespace f4m_140436f00

// @f4 0x140436f30
namespace f4m_140436f30 {
struct Object;
struct Owner;
Owner* FUN_140443770(Object* object);
void FUN_140477500(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140436f30(Object* object)
{
    FUN_140477500(FUN_140443770(object), object);
}
}   // namespace f4m_140436f30

// @f4 0x140436f60
namespace f4m_140436f60 {
uint64_t FUN_140443770();
uint64_t FUN_140461a20(uint64_t, uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface140436f60_4d {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

uint64_t FUN_140436f60(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint32_t value2;
        uint16_t value3;
        uint8_t value4;
    };
    LocalHelperState1 localState1;
    const uint64_t value41 = *reinterpret_cast<const uint64_t*>(arg4);
    localState1.value1 = value41;
    if (!(value41 == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value41)->value);
    }
    localState1.value2 = static_cast<uint32_t>(arg1);
    localState1.value3 = static_cast<uint16_t>(arg2);
    localState1.value4 = static_cast<uint8_t>(arg3);
    const uint64_t callResult351 = FUN_140443770();
    const uint64_t callResult481 = FUN_140461a20(callResult351, reinterpret_cast<uintptr_t>(&localState1));
    const uint64_t value531 = localState1.value1;
    if (value531 == 0) {
        return callResult481;
    } else {
        const uint32_t atomicValue631 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value531)->value));
        if (atomicValue631 != 0) {
            return callResult481;
        } else {
            const uint64_t value691 = *reinterpret_cast<const uint64_t*>(value531);
            const uint64_t callResult771 = reinterpret_cast<DispatchInterface140436f60_4d*>(value531)->Invoke(1);
            return callResult771;
        }
    }
}
}   // namespace f4m_140436f60

// @f4 0x140436fc0
namespace f4m_140436fc0 {
struct Object;
struct Owner;
Owner* FUN_140443810(Object* object);
void FUN_14046ccf0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140436fc0(Object* object)
{
    FUN_14046ccf0(FUN_140443810(object), object);
}
}   // namespace f4m_140436fc0

// @f4 0x140436ff0
namespace f4m_140436ff0 {
struct Object;
struct Owner;
Owner* FUN_140443810(Object* object);
void FUN_1404776a0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140436ff0(Object* object)
{
    FUN_1404776a0(FUN_140443810(object), object);
}
}   // namespace f4m_140436ff0
