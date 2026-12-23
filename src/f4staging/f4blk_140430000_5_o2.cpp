// src/f4staging/f4blk_140430000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include <intrin.h>

// @f4 0x140435020
namespace f4m_140435020 {
struct Object;
struct Owner;
Owner* FUN_1404420f0(Object* object);
void FUN_140468e80(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140435020(Object* object)
{
    FUN_140468e80(FUN_1404420f0(object), object);
}
}   // namespace f4m_140435020

// @f4 0x140435050
namespace f4m_140435050 {
struct Object;
struct Owner;
Owner* FUN_1404420f0(Object* object);
void FUN_140473a80(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140435050(Object* object)
{
    FUN_140473a80(FUN_1404420f0(object), object);
}
}   // namespace f4m_140435050

// @f4 0x140435080
namespace f4m_140435080 {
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
class NiPointer_140435080 {
public:
    NiPointer_140435080(const NiPointer_140435080& other) throw() : object(other.object)
    {
        T* p = object;
        if (p)
            p->IncRef();
        object = p;
    }
    ~NiPointer_140435080() throw()
    {
        if (object)
            object->DecRef();
    }

    T* object;
};

struct RefPairEvent_140435080 {
    RefPairEvent_140435080(const NiPointer_140435080<TESObjectREFR>& a, const NiPointer_140435080<TESObjectREFR>& b, unsigned int v) throw()
        : first(a), second(b), value(v)
    {
    }

    NiPointer_140435080<TESObjectREFR> first;
    NiPointer_140435080<TESObjectREFR> second;
    unsigned int value;
};

struct RefPairEventSource;
RefPairEventSource* FUN_1404420f0() throw();
void FUN_14045ae20(RefPairEventSource* source, const RefPairEvent_140435080* event) throw();

void FUN_140435080(const NiPointer_140435080<TESObjectREFR>& first, const NiPointer_140435080<TESObjectREFR>& second, unsigned int value)
{
    RefPairEvent_140435080 event(first, second, value);
    FUN_14045ae20(FUN_1404420f0(), &event);
}
}   // namespace f4m_140435080

// @f4 0x140435120
namespace f4m_140435120 {
struct Object;
struct Owner;
Owner* FUN_140442190(Object* object);
void FUN_140469030(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140435120(Object* object)
{
    FUN_140469030(FUN_140442190(object), object);
}
}   // namespace f4m_140435120

// @f4 0x140435150
namespace f4m_140435150 {
struct Object;
struct Owner;
Owner* FUN_140442190(Object* object);
void FUN_140473c20(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140435150(Object* object)
{
    FUN_140473c20(FUN_140442190(object), object);
}
}   // namespace f4m_140435150

// @f4 0x140435180
namespace f4m_140435180 {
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
class NiPointer {
public:
    NiPointer(const NiPointer& other) throw() : object(other.object)
    {
        T* p = object;
        if (p)
            p->IncRef();
        object = p;
    }
    ~NiPointer() throw()
    {
        if (object)
            object->DecRef();
    }

    T* object;
};

struct RefPairEvent {
    RefPairEvent(const NiPointer<TESObjectREFR>& a, const NiPointer<TESObjectREFR>& b, unsigned int v) throw()
        : first(a), second(b), value(v)
    {
    }

    NiPointer<TESObjectREFR> first;
    NiPointer<TESObjectREFR> second;
    unsigned int value;
};

struct RefPairEventSource;
RefPairEventSource* FUN_140442190() throw();
void FUN_14045b120(RefPairEventSource* source, const RefPairEvent* event) throw();

void FUN_140435180(const NiPointer<TESObjectREFR>& first, const NiPointer<TESObjectREFR>& second, unsigned int value)
{
    RefPairEvent event(first, second, value);
    FUN_14045b120(FUN_140442190(), &event);
}
}   // namespace f4m_140435180

// @f4 0x140435220
namespace f4m_140435220 {
struct Object;
struct Owner;
Owner* FUN_140442230(Object* object);
void FUN_1404691e0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140435220(Object* object)
{
    FUN_1404691e0(FUN_140442230(object), object);
}
}   // namespace f4m_140435220

// @f4 0x140435250
namespace f4m_140435250 {
struct Object;
struct Owner;
Owner* FUN_140442230(Object* object);
void FUN_140473dc0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140435250(Object* object)
{
    FUN_140473dc0(FUN_140442230(object), object);
}
}   // namespace f4m_140435250

// @f4 0x1404352e0
namespace f4m_1404352e0 {
struct Object;
struct Owner;
Owner* FUN_1404422d0(Object* object);
void FUN_140469390(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_1404352e0(Object* object)
{
    FUN_140469390(FUN_1404422d0(object), object);
}
}   // namespace f4m_1404352e0

// @f4 0x140435310
namespace f4m_140435310 {
struct Object;
struct Owner;
Owner* FUN_1404422d0(Object* object);
void FUN_140473f60(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140435310(Object* object)
{
    FUN_140473f60(FUN_1404422d0(object), object);
}
}   // namespace f4m_140435310

// @f4 0x1404353a0
namespace f4m_1404353a0 {
struct Object;
struct Owner;
Owner* FUN_140442370(Object* object);
void FUN_140469540(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_1404353a0(Object* object)
{
    FUN_140469540(FUN_140442370(object), object);
}
}   // namespace f4m_1404353a0

// @f4 0x1404353d0
namespace f4m_1404353d0 {
struct Object;
struct Owner;
Owner* FUN_140442370(Object* object);
void FUN_140474100(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_1404353d0(Object* object)
{
    FUN_140474100(FUN_140442370(object), object);
}
}   // namespace f4m_1404353d0

// @f4 0x140435400
namespace f4m_140435400 {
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
class NiPointer_140435400 {
public:
    NiPointer_140435400(const NiPointer_140435400& other) throw() : object(other.object)
    {
        T* p = object;
        if (p)
            p->IncRef();
        object = p;
    }
    ~NiPointer_140435400() throw()
    {
        if (object)
            object->DecRef();
    }

    T* object;
};

struct RefPairEvent_140435400 {
    RefPairEvent_140435400(const NiPointer_140435400<TESObjectREFR>& a, const NiPointer_140435400<TESObjectREFR>& b, unsigned int v) throw()
        : first(a), second(b), value(v)
    {
    }

    NiPointer_140435400<TESObjectREFR> first;
    NiPointer_140435400<TESObjectREFR> second;
    unsigned int value;
};

struct RefPairEventSource;
RefPairEventSource* FUN_140442370() throw();
void FUN_14045ba20(RefPairEventSource* source, const RefPairEvent_140435400* event) throw();

void FUN_140435400(const NiPointer_140435400<TESObjectREFR>& first, const NiPointer_140435400<TESObjectREFR>& second, unsigned int value)
{
    RefPairEvent_140435400 event(first, second, value);
    FUN_14045ba20(FUN_140442370(), &event);
}
}   // namespace f4m_140435400

// @f4 0x1404354a0
namespace f4m_1404354a0 {
struct Object;
struct Owner;
Owner* FUN_1404424b0(Object* object);
void FUN_1404698a0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_1404354a0(Object* object)
{
    FUN_1404698a0(FUN_1404424b0(object), object);
}
}   // namespace f4m_1404354a0

// @f4 0x1404354d0
namespace f4m_1404354d0 {
struct Object;
struct Owner;
Owner* FUN_1404424b0(Object* object);
void FUN_140474440(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_1404354d0(Object* object)
{
    FUN_140474440(FUN_1404424b0(object), object);
}
}   // namespace f4m_1404354d0

// @f4 0x140435500
namespace f4m_140435500 {
extern "C" void* FUN_1404424b0();
extern "C" void FUN_14045c020(void* self, void* params);

extern "C" void FUN_140435500(uint32_t a, uint32_t b, uint32_t c, uint32_t d, uint32_t e, uint16_t f)
{
    struct {
        uint32_t p0;
        uint32_t p1;
        uint32_t p2;
        uint32_t p3;
        uint32_t p4;
        uint16_t p5;
    } params;
    params.p0 = a;
    params.p1 = b;
    params.p2 = c;
    params.p3 = d;
    params.p4 = e;
    params.p5 = f;
    void* obj = FUN_1404424b0();
    FUN_14045c020(obj, &params);
}
}   // namespace f4m_140435500

// @f4 0x140435550
namespace f4m_140435550 {
struct Object;
struct Owner;
Owner* FUN_140441330(Object* object);
void FUN_140466960(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140435550(Object* object)
{
    FUN_140466960(FUN_140441330(object), object);
}
}   // namespace f4m_140435550

// @f4 0x140435580
namespace f4m_140435580 {
struct Object;
struct Owner;
Owner* FUN_140441330(Object* object);
void FUN_1404716c0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140435580(Object* object)
{
    FUN_1404716c0(FUN_140441330(object), object);
}
}   // namespace f4m_140435580

// @f4 0x1404355b0
namespace f4m_1404355b0 {
struct Object;
struct Owner;
Owner* FUN_140441330(Object* object);
void FUN_140456c20(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_1404355b0(Object* object)
{
    FUN_140456c20(FUN_140441330(object), object);
}
}   // namespace f4m_1404355b0

// @f4 0x1404355e0
namespace f4m_1404355e0 {
struct Object;
struct Owner;
Owner* FUN_1404425f0(Object* object);
void FUN_140469c00(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_1404355e0(Object* object)
{
    FUN_140469c00(FUN_1404425f0(object), object);
}
}   // namespace f4m_1404355e0

// @f4 0x140435610
namespace f4m_140435610 {
struct Object;
struct Owner;
Owner* FUN_1404425f0(Object* object);
void FUN_140474780(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140435610(Object* object)
{
    FUN_140474780(FUN_1404425f0(object), object);
}
}   // namespace f4m_140435610

// @f4 0x140435640
namespace f4m_140435640 {
// A reference-counted part of an object.  The count lives in the low bits of one word: the owner is only
// deleted when the count reaches a multiple of 0x400.
struct RefCounted
{
    virtual void Destroy();
    virtual void DeleteThis();

    void IncRefCount()
    {
        _InterlockedIncrement(&refCount);
    }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0)
            DeleteThis();
    }

    long refCount;
};

void RefCounted::Destroy()
{
}

void RefCounted::DeleteThis()
{
}

// The tracked object.  Its reference-counted part sits at +0x20.
struct SharedThing
{
    uint64_t id;
    uint32_t size;
    uint32_t flags;
    void* data;
    uint64_t checksum;

    RefCounted ref;
};

// A plain reference holder; the owner calls Release where it needs to.
struct SmartPointer
{
    SmartPointer() : ptr(0)
    {
    }

    SmartPointer(SharedThing* p) : ptr(p)
    {
        if (ptr)
            ptr->ref.IncRefCount();
    }

    SmartPointer(const SmartPointer& other)
    {
        SharedThing* p = other.ptr;
        ptr = p;
        if (p)
            p->ref.IncRefCount();
        ptr = p;
    }

    void Release()
    {
        if (ptr)
            ptr->ref.DecRefCount();
    }

    SharedThing* ptr;
};

void* FUN_1404425f0(SmartPointer& a, SmartPointer& b);
void FUN_14045c620(void* key, SmartPointer* pair);

// src: reasoned name (pair of references handed to the engine's registration call)
void FUN_140435640(SmartPointer& a, SmartPointer& b)
{
    SmartPointer pair[2] = { a, b };
    FUN_14045c620(FUN_1404425f0(a, b), pair);
    pair[1].Release();
    pair[0].Release();
}
}   // namespace f4m_140435640

// @f4 0x1404356e0
namespace f4m_1404356e0 {
struct Object;
struct Owner;
Owner* FUN_140442550(Object* object);
void FUN_140469a50(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_1404356e0(Object* object)
{
    FUN_140469a50(FUN_140442550(object), object);
}
}   // namespace f4m_1404356e0

// @f4 0x140435710
namespace f4m_140435710 {
struct Object;
struct Owner;
Owner* FUN_140442550(Object* object);
void FUN_1404745e0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140435710(Object* object)
{
    FUN_1404745e0(FUN_140442550(object), object);
}
}   // namespace f4m_140435710

// @f4 0x140435740
namespace f4m_140435740 {
struct RefCount_140435740 {
    virtual void Slot0();
    virtual void DeleteThis();
    volatile long count;
};

class TESObjectREFR {
public:
    char pad[0x20];
    RefCount_140435740 handle;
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
            RefCount_140435740* c = &m_pObject->handle;
            if (((_InterlockedExchangeAdd(&c->count, -1) - 1) & 0x3ff) == 0)
                c->DeleteThis();
        }
    }
    T* m_pObject;
};

struct TESDeathEvent {
    NiPointer<TESObjectREFR> spActorDying;
    NiPointer<TESObjectREFR> spActorKiller;
    bool bDead;
};

template <class T> class BSTEventSource {
public:
    void Notify(const T& evn) throw();
};

BSTEventSource<TESDeathEvent>* FUN_140442550() throw();

namespace TESObjectREFR_Events {
void SendDeath(const NiPointer<TESObjectREFR>& ahActorDying, const NiPointer<TESObjectREFR>& ahActorKiller);
}

// src: PC_PDB_2019 0x140435740
void TESObjectREFR_Events::SendDeath(const NiPointer<TESObjectREFR>& ahActorDying, const NiPointer<TESObjectREFR>& ahActorKiller)
{
    TESDeathEvent evn = { ahActorDying, ahActorKiller, true };
    FUN_140442550()->Notify(evn);
}
}   // namespace f4m_140435740

// @f4 0x1404357e0
namespace f4m_1404357e0 {
struct TESObjectREFR;

// BSHandleRefObject, the reference-counted handle base of TESObjectREFR.  // src: CommonLibF4
struct BSHandleRefObject
{
    virtual ~BSHandleRefObject() {}   // 00
    virtual void DeleteThis() {}      // 08
    uint32_t m_uiRefCount;            // 08

    void IncRefCount()
    {
        _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount));
    }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3FF) == 0)
            DeleteThis();
    }
};

// TESObjectREFR  // src: PDB 1.10.155
struct TESObjectREFR
{
    char pad00[0x20];
    BSHandleRefObject handleRefObject;  // +0x20
};

// NiPointer<TESObjectREFR>  // src: PDB 1.10.155
template <class T>
struct NiPointer
{
    T* m_pObject;  // 00
};

// TESDeathEvent  // src: PDB 1.10.155
struct TESDeathEvent
{
    NiPointer<TESObjectREFR> hActorDying;   // 00
    NiPointer<TESObjectREFR> hActorKiller;  // 08
    bool bDead;                             // 10
};

struct BSTEventSourceTESDeathEvent;

extern BSTEventSourceTESDeathEvent* FUN_140442550();
extern void FUN_14045c320(BSTEventSourceTESDeathEvent* apSource, const TESDeathEvent* apEvent);

// src: PC_PDB_2019 0x1404357e0
namespace TESObjectREFR_Events
{
void SendDying(const NiPointer<TESObjectREFR>& ahActorDying, const NiPointer<TESObjectREFR>& ahActorKiller)
{
    TESDeathEvent arEvent;

    TESObjectREFR* pDying = ahActorDying.m_pObject;
    arEvent.hActorDying.m_pObject = pDying;
    if (pDying != nullptr)
        pDying->handleRefObject.IncRefCount();
    arEvent.hActorDying.m_pObject = pDying;

    TESObjectREFR* pKiller = ahActorKiller.m_pObject;
    arEvent.hActorKiller.m_pObject = pKiller;
    if (pKiller != nullptr)
        pKiller->handleRefObject.IncRefCount();
    arEvent.hActorKiller.m_pObject = pKiller;

    // The reference counter increments are full memory barriers, so the event's pointers are
    // written again afterwards to leave them in memory for the notify call.
    arEvent.bDead = false;

    FUN_14045c320(FUN_140442550(), &arEvent);

    if (arEvent.hActorKiller.m_pObject != nullptr)
        arEvent.hActorKiller.m_pObject->handleRefObject.DecRefCount();

    if (arEvent.hActorDying.m_pObject != nullptr)
        arEvent.hActorDying.m_pObject->handleRefObject.DecRefCount();
}
}  // namespace TESObjectREFR_Events
}   // namespace f4m_1404357e0

// @f4 0x140435880
namespace f4m_140435880 {
struct Object;
struct Owner;
Owner* FUN_140442690(Object* object);
void FUN_140469db0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140435880(Object* object)
{
    FUN_140469db0(FUN_140442690(object), object);
}
}   // namespace f4m_140435880

// @f4 0x1404358b0
namespace f4m_1404358b0 {
struct Object;
struct Owner;
Owner* FUN_140442690(Object* object);
void FUN_140474920(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_1404358b0(Object* object)
{
    FUN_140474920(FUN_140442690(object), object);
}
}   // namespace f4m_1404358b0

// @f4 0x1404358e0
namespace f4m_1404358e0 {
struct Object_1404358e0;
struct Object2_1404358e0;
struct Object3_1404358e0;
struct Object4_1404358e0;

struct Object_1404358e0
{
    Object2_1404358e0* m0; // +0x0
};

struct Object2_1404358e0
{
    uint8_t pad0[0x28];
    int m28; // +0x28
};

struct Object3_1404358e0
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object4_1404358e0
{
    virtual void unk0();
    virtual void* unk8();
    int m8; // +0x8
};

struct StackObj20_1404358e0
{
    Object3_1404358e0* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};


void* FUN_140442690(Object_1404358e0*, int, int);
void* FUN_14045c920(void*, void*);

void FUN_1404358e0(Object_1404358e0* apArg1, int apArg2, int apArg3)
{
    StackObj20_1404358e0 tmp;
    tmp.m0 = (Object3_1404358e0*)apArg1->m0;
    void* value2 = apArg1->m0;
    if (apArg1->m0 != 0)
    {
        void* value = apArg1->m0;
        _InterlockedIncrement((long*)&apArg1->m0->m28);
        value2 = value;
    }
    tmp.m0 = (Object3_1404358e0*)value2;
    tmp.m8 = apArg2;
    tmp.mc = apArg3;
    void* result = FUN_140442690(apArg1, apArg2, apArg3);
    FUN_14045c920(result, &tmp);
    if (tmp.m0 != 0)
    {
        Object4_1404358e0* sub = (Object4_1404358e0*)&tmp.m0->m20;
        long result3 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((result3 - 1) & 0x3ff) == 0)
        {
            sub->unk8();
        }
    }
}
}   // namespace f4m_1404358e0

// @f4 0x140435950
namespace f4m_140435950 {
struct Object;
struct Owner;
Owner* FUN_140442730(Object* object);
void FUN_140469f60(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140435950(Object* object)
{
    FUN_140469f60(FUN_140442730(object), object);
}
}   // namespace f4m_140435950

// @f4 0x140435980
namespace f4m_140435980 {
struct Object;
struct Owner;
Owner* FUN_140442730(Object* object);
void FUN_140474ac0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140435980(Object* object)
{
    FUN_140474ac0(FUN_140442730(object), object);
}
}   // namespace f4m_140435980

// @f4 0x140435a10
namespace f4m_140435a10 {
struct Object;
struct Owner;
Owner* FUN_1404427d0(Object* object);
void FUN_14046a110(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140435a10(Object* object)
{
    FUN_14046a110(FUN_1404427d0(object), object);
}
}   // namespace f4m_140435a10

// @f4 0x140435a40
namespace f4m_140435a40 {
struct Object;
struct Owner;
Owner* FUN_1404427d0(Object* object);
void FUN_140474c60(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140435a40(Object* object)
{
    FUN_140474c60(FUN_1404427d0(object), object);
}
}   // namespace f4m_140435a40

// @f4 0x140435ad0
namespace f4m_140435ad0 {
struct Object;
struct Owner;
Owner* FUN_140442910(Object* object);
void FUN_14046a470(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140435ad0(Object* object)
{
    FUN_14046a470(FUN_140442910(object), object);
}
}   // namespace f4m_140435ad0

// @f4 0x140435b00
namespace f4m_140435b00 {
struct Object;
struct Owner;
Owner* FUN_140442910(Object* object);
void FUN_140474fa0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140435b00(Object* object)
{
    FUN_140474fa0(FUN_140442910(object), object);
}
}   // namespace f4m_140435b00

// @f4 0x140435b90
namespace f4m_140435b90 {
struct Object;
struct Owner;
Owner* FUN_1404429b0(Object* object);
void FUN_14046a620(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140435b90(Object* object)
{
    FUN_14046a620(FUN_1404429b0(object), object);
}
}   // namespace f4m_140435b90

// @f4 0x140435bc0
namespace f4m_140435bc0 {
struct Object;
struct Owner;
Owner* FUN_1404429b0(Object* object);
void FUN_140475140(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140435bc0(Object* object)
{
    FUN_140475140(FUN_1404429b0(object), object);
}
}   // namespace f4m_140435bc0

// @f4 0x140435c50
namespace f4m_140435c50 {
struct Object;
struct Owner;
Owner* FUN_140442870(Object* object);
void FUN_14046a2c0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140435c50(Object* object)
{
    FUN_14046a2c0(FUN_140442870(object), object);
}
}   // namespace f4m_140435c50

// @f4 0x140435c80
namespace f4m_140435c80 {
struct Object;
struct Owner;
Owner* FUN_140442870(Object* object);
void FUN_140474e00(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140435c80(Object* object)
{
    FUN_140474e00(FUN_140442870(object), object);
}
}   // namespace f4m_140435c80

// @f4 0x140435cb0
namespace f4m_140435cb0 {
extern "C" void* FUN_140442870();
extern "C" void FUN_14045d220(void* self, void* arg);

struct Cls_140435cb0 {
    void* unk00;
};

struct RefCounted_140435cb0 {
    uint8_t unk00[8];
    volatile long refCount;
};

struct Obj_140435cb0 {
    uint8_t unk00[0x28];
    volatile long refCount;
};

struct Locals_140435cb0 {
    void* ptr;
    uint32_t a2;
    uint32_t a4;
    uint16_t a3;
    uint8_t a5;
};

extern "C" void FUN_140435cb0(Cls_140435cb0* self, uint32_t a2, uint16_t a3, uint32_t a4, uint8_t a5)
{
    void* rax = self->unk00;
    Locals_140435cb0 loc;
    loc.ptr = rax;
    if (rax != nullptr) {
        _InterlockedIncrement(&static_cast<Obj_140435cb0*>(rax)->refCount);
    }
    loc.ptr = rax;
    loc.a2 = a2;
    loc.a4 = a4;
    loc.a3 = a3;
    loc.a5 = a5;
    void* r = FUN_140442870();
    FUN_14045d220(r, &loc);
    void* rcx = loc.ptr;
    if (rcx != nullptr) {
        RefCounted_140435cb0* rc = reinterpret_cast<RefCounted_140435cb0*>(reinterpret_cast<uint8_t*>(rcx) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
    }
}
}   // namespace f4m_140435cb0

// @f4 0x140435d30
namespace f4m_140435d30 {
struct Object;
struct Owner;
Owner* FUN_140442af0(Object* object);
void FUN_14046a980(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140435d30(Object* object)
{
    FUN_14046a980(FUN_140442af0(object), object);
}
}   // namespace f4m_140435d30

// @f4 0x140435d60
namespace f4m_140435d60 {
struct Object;
struct Owner;
Owner* FUN_140442af0(Object* object);
void FUN_140475480(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140435d60(Object* object)
{
    FUN_140475480(FUN_140442af0(object), object);
}
}   // namespace f4m_140435d60

// @f4 0x140435d90
namespace f4m_140435d90 {
struct Object;
struct Owner;
Owner* FUN_140442b90(Object* object);
void FUN_14046ab30(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140435d90(Object* object)
{
    FUN_14046ab30(FUN_140442b90(object), object);
}
}   // namespace f4m_140435d90

// @f4 0x140435dc0
namespace f4m_140435dc0 {
struct Object;
struct Owner;
Owner* FUN_140442b90(Object* object);
void FUN_140475620(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140435dc0(Object* object)
{
    FUN_140475620(FUN_140442b90(object), object);
}
}   // namespace f4m_140435dc0

// @f4 0x140435df0
namespace f4m_140435df0 {
struct Key140435df0 {
    uint32_t id;     // 00
    uint32_t value;        // 04
};
// Get the manager.
void* FUN_140442b90();
void FUN_14045e120(void* manager, const Key140435df0* key);

void FUN_140435df0(uint32_t id, uint32_t value)
{
    Key140435df0 key;
    key.id = id;
    key.value = value;
    FUN_14045e120(FUN_140442b90(), &key);
}
}   // namespace f4m_140435df0

// @f4 0x140435e20
namespace f4m_140435e20 {
void* FUN_140442af0();
void FUN_14045de20(void* apThis, int* apValue);

void FUN_140435e20(int aiValue)
{
	int iValue = aiValue;
	FUN_14045de20(FUN_140442af0(), &iValue);
}
}   // namespace f4m_140435e20

// @f4 0x140435e50
namespace f4m_140435e50 {
struct Object;
struct Owner;
Owner* FUN_140442c30(Object* object);
void FUN_14046ace0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140435e50(Object* object)
{
    FUN_14046ace0(FUN_140442c30(object), object);
}
}   // namespace f4m_140435e50

// @f4 0x140435e80
namespace f4m_140435e80 {
struct Object;
struct Owner;
Owner* FUN_140442c30(Object* object);
void FUN_1404757c0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140435e80(Object* object)
{
    FUN_1404757c0(FUN_140442c30(object), object);
}
}   // namespace f4m_140435e80

// @f4 0x140435eb0
namespace f4m_140435eb0 {
struct EventSource;

class ReferenceHandle
{
public:
    virtual ~ReferenceHandle();
    virtual void DeleteThis();

    long count;

    void Acquire()
    {
        _InterlockedIncrement(&count);
    }

    void Release()
    {
        if (((_InterlockedExchangeAdd(&count, -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct Reference
{
    void* vtable;
    uintptr_t formData08;
    uintptr_t formData10;
    uintptr_t formData18;
    ReferenceHandle handle;
};

struct ReferencePointer
{
    Reference* reference;

    ReferencePointer(const ReferencePointer& source) : reference(source.reference)
    {
        Attach(reference);
    }

    void Attach(Reference* object)
    {
        if (object)
            object->handle.Acquire();
        reference = object;
    }

    void Release()
    {
        if (reference)
            reference->handle.Release();
    }
};

struct ReferenceEvent
{
    ReferencePointer source;
    ReferencePointer target;
    uint32_t eventFlags;
};

EventSource* FUN_140442c30();
void FUN_14045e420(EventSource* events, const ReferenceEvent& event);

void FUN_140435eb0(const ReferencePointer& source, const ReferencePointer& target, uint32_t eventFlags)
{
    ReferenceEvent event = {source, target, eventFlags};

    FUN_14045e420(FUN_140442c30(), event);

    event.target.Release();
    event.source.Release();
}
}   // namespace f4m_140435eb0

// @f4 0x140435f50
namespace f4m_140435f50 {
struct Object;
struct Owner;
Owner* FUN_140442cd0(Object* object);
void FUN_14046ae90(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140435f50(Object* object)
{
    FUN_14046ae90(FUN_140442cd0(object), object);
}
}   // namespace f4m_140435f50

// @f4 0x140435f80
namespace f4m_140435f80 {
struct Object;
struct Owner;
Owner* FUN_140442cd0(Object* object);
void FUN_140475960(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140435f80(Object* object)
{
    FUN_140475960(FUN_140442cd0(object), object);
}
}   // namespace f4m_140435f80

// @f4 0x140435fb0
namespace f4m_140435fb0 {
struct ReferenceCount
{
    virtual ~ReferenceCount();
    virtual void DeleteThis();

    long countAndFlags;
};

struct ObjectReference
{
    void* vtable;
    void* baseForm;
    void* extraData;
    uint64_t state;
    ReferenceCount references;
};

struct ReferencePointer
{
    ObjectReference* object;

    explicit ReferencePointer(ObjectReference* reference) : object(reference)
    {
        Attach(reference);
    }

    void Attach(ObjectReference* reference)
    {
        if (reference)
        {
            _InterlockedIncrement(&reference->references.countAndFlags);
        }
        object = reference;
    }

    void Release()
    {
        if (object)
        {
            ReferenceCount& references = object->references;
            if ((_InterlockedDecrement(&references.countAndFlags) & 0x3ff) == 0)
            {
                references.DeleteThis();
            }
        }
    }
};

struct ReferenceRequest
{
    ReferencePointer reference;
    bool enabled;

    ReferenceRequest(ObjectReference* object, bool enabled)
        : reference(object), enabled(enabled) {}
};

struct ReferenceController;
ReferenceController* FUN_140442cd0(ReferencePointer* reference);
void FUN_14045e720(ReferenceController* controller, ReferenceRequest* request);

void FUN_140435fb0(ReferencePointer* reference, bool enabled)
{
    ReferenceRequest request(reference->object, enabled);
    FUN_14045e720(FUN_140442cd0(reference), &request);
    request.reference.Release();
}
}   // namespace f4m_140435fb0
