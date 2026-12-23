// src/f4staging/f4blk_140430000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x140437020
namespace f4m_140437020 {
struct Local20;

struct Local20
{
	unsigned int u0;
	unsigned short u4;
	unsigned char u6;
	char pad07[0x1];
};

unsigned __int64 FUN_140443810();
void FUN_140461d20(unsigned __int64, void*);

void FUN_140437020(unsigned int auiArg0, unsigned short auiArg1, unsigned char auiArg2)
{
	Local20 kLocal20;
	kLocal20.u0 = (unsigned int)auiArg0;
	kLocal20.u4 = (unsigned short)auiArg1;
	kLocal20.u6 = (unsigned char)auiArg2;
	unsigned __int64 r0 = FUN_140443810();
	FUN_140461d20(r0, &kLocal20);
}
}   // namespace f4m_140437020

// @f4 0x140437050
namespace f4m_140437050 {
struct Object;
struct Owner;
Owner* FUN_1404438b0(Object* object);
void FUN_14046cea0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140437050(Object* object)
{
    FUN_14046cea0(FUN_1404438b0(object), object);
}
}   // namespace f4m_140437050

// @f4 0x140437080
namespace f4m_140437080 {
struct Object;
struct Owner;
Owner* FUN_1404438b0(Object* object);
void FUN_140477840(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140437080(Object* object)
{
    FUN_140477840(FUN_1404438b0(object), object);
}
}   // namespace f4m_140437080

// @f4 0x1404370b0
namespace f4m_1404370b0 {
struct Local20;

struct Local20
{
	unsigned int u0;
	unsigned char u4;
	unsigned char u5;
	char pad06[0x2];
};

unsigned __int64 FUN_1404438b0();
void FUN_140462020(unsigned __int64, void*);

void FUN_1404370b0(unsigned int auiArg0, unsigned char auiArg1, unsigned char auiArg2)
{
	Local20 kLocal20;
	kLocal20.u0 = (unsigned int)auiArg0;
	kLocal20.u4 = (unsigned char)auiArg1;
	kLocal20.u5 = (unsigned char)auiArg2;
	unsigned __int64 r0 = FUN_1404438b0();
	FUN_140462020(r0, &kLocal20);
}
}   // namespace f4m_1404370b0

// @f4 0x1404370e0
namespace f4m_1404370e0 {
struct Object;
struct Owner;
Owner* FUN_140443950(Object* object);
void FUN_14046d050(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_1404370e0(Object* object)
{
    FUN_14046d050(FUN_140443950(object), object);
}
}   // namespace f4m_1404370e0

// @f4 0x140437110
namespace f4m_140437110 {
struct Object;
struct Owner;
Owner* FUN_140443950(Object* object);
void FUN_1404779e0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140437110(Object* object)
{
    FUN_1404779e0(FUN_140443950(object), object);
}
}   // namespace f4m_140437110

// @f4 0x1404371a0
namespace f4m_1404371a0 {
struct Object;
struct Owner;
Owner* FUN_1404439f0(Object* object);
void FUN_14046d200(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_1404371a0(Object* object)
{
    FUN_14046d200(FUN_1404439f0(object), object);
}
}   // namespace f4m_1404371a0

// @f4 0x1404371d0
namespace f4m_1404371d0 {
struct Object;
struct Owner;
Owner* FUN_1404439f0(Object* object);
void FUN_140477b80(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_1404371d0(Object* object)
{
    FUN_140477b80(FUN_1404439f0(object), object);
}
}   // namespace f4m_1404371d0

// @f4 0x140437200
namespace f4m_140437200 {
void* FUN_1404439f0();
void FUN_140462620(void* apThis, int* apValue);

void FUN_140437200(int aiValue)
{
	int iValue = aiValue;
	FUN_140462620(FUN_1404439f0(), &iValue);
}
}   // namespace f4m_140437200

// @f4 0x140437230
namespace f4m_140437230 {
struct Object;
struct Owner;
Owner* FUN_140443b30(Object* object);
void FUN_14046d560(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140437230(Object* object)
{
    FUN_14046d560(FUN_140443b30(object), object);
}
}   // namespace f4m_140437230

// @f4 0x140437260
namespace f4m_140437260 {
struct Object;
struct Owner;
Owner* FUN_140443b30(Object* object);
void FUN_140477ec0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140437260(Object* object)
{
    FUN_140477ec0(FUN_140443b30(object), object);
}
}   // namespace f4m_140437260

// @f4 0x140437290
namespace f4m_140437290 {
uint64_t FUN_140443b30();
uint64_t FUN_140462c20(uint64_t, uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface140437290_4d {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

uint64_t FUN_140437290(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    struct LocalHelperState1 {
        uint32_t value1;
        uint32_t value2;
        uint16_t value3;
        uint64_t value4;
    };
    LocalHelperState1 localState1;
    const uint64_t value41 = *reinterpret_cast<const uint64_t*>(arg4);
    localState1.value1 = static_cast<uint32_t>(arg1);
    localState1.value2 = static_cast<uint32_t>(arg2);
    localState1.value3 = static_cast<uint16_t>(arg3);
    localState1.value4 = value41;
    if (!(value41 == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value41)->value);
    }
    const uint64_t callResult351 = FUN_140443b30();
    const uint64_t callResult481 = FUN_140462c20(callResult351, reinterpret_cast<uintptr_t>(&localState1));
    const uint64_t value531 = localState1.value4;
    if (value531 == 0) {
        return callResult481;
    } else {
        const uint32_t atomicValue631 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value531)->value));
        if (atomicValue631 != 0) {
            return callResult481;
        } else {
            const uint64_t value691 = *reinterpret_cast<const uint64_t*>(value531);
            const uint64_t callResult771 = reinterpret_cast<DispatchInterface140437290_4d*>(value531)->Invoke(1);
            return callResult771;
        }
    }
}
}   // namespace f4m_140437290

// @f4 0x1404372f0
namespace f4m_1404372f0 {
struct Object;
struct Owner;
Owner* FUN_140443a90(Object* object);
void FUN_14046d3b0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_1404372f0(Object* object)
{
    FUN_14046d3b0(FUN_140443a90(object), object);
}
}   // namespace f4m_1404372f0

// @f4 0x140437320
namespace f4m_140437320 {
struct Object;
struct Owner;
Owner* FUN_140443a90(Object* object);
void FUN_140477d20(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140437320(Object* object)
{
    FUN_140477d20(FUN_140443a90(object), object);
}
}   // namespace f4m_140437320

// @f4 0x140437350
namespace f4m_140437350 {
uint64_t FUN_140443a90(uint64_t);
uint64_t FUN_140462920(uint64_t, uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface140437350_60 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

uint64_t FUN_140437350(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5, uint64_t arg6)
{
    struct LocalHelperState1 {
        uint32_t value1;
        uint32_t value2;
        uint32_t value3;
        uint32_t value4;
        uint16_t value5;
        uint64_t value6;
    };
    LocalHelperState1 localState1;
    localState1.value1 = static_cast<uint32_t>(arg1);
    localState1.value2 = static_cast<uint32_t>(arg2);
    localState1.value5 = static_cast<uint16_t>(static_cast<uint32_t>(static_cast<uint16_t>(arg5)));
    localState1.value3 = static_cast<uint32_t>(arg3);
    const uint64_t value321 = *reinterpret_cast<const uint64_t*>(arg6);
    localState1.value4 = static_cast<uint32_t>(arg4);
    localState1.value6 = value321;
    if (!(value321 == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value321)->value);
    }
    const uint64_t callResult541 = FUN_140443a90(value321);
    const uint64_t callResult671 = FUN_140462920(callResult541, reinterpret_cast<uintptr_t>(&localState1));
    const uint64_t value721 = localState1.value6;
    if (value721 == 0) {
        return callResult671;
    } else {
        const uint32_t atomicValue821 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value721)->value));
        if (atomicValue821 != 0) {
            return callResult671;
        } else {
            const uint64_t value881 = *reinterpret_cast<const uint64_t*>(value721);
            const uint64_t callResult961 = reinterpret_cast<DispatchInterface140437350_60*>(value721)->Invoke(1);
            return callResult961;
        }
    }
}
}   // namespace f4m_140437350

// @f4 0x1404373c0
namespace f4m_1404373c0 {
struct Object;
struct Owner;
Owner* FUN_140443bd0(Object* object);
void FUN_14046d710(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_1404373c0(Object* object)
{
    FUN_14046d710(FUN_140443bd0(object), object);
}
}   // namespace f4m_1404373c0

// @f4 0x1404373f0
namespace f4m_1404373f0 {
struct Object;
struct Owner;
Owner* FUN_140443bd0(Object* object);
void FUN_140478060(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_1404373f0(Object* object)
{
    FUN_140478060(FUN_140443bd0(object), object);
}
}   // namespace f4m_1404373f0

// @f4 0x140437420
namespace f4m_140437420 {
// src: modding community (NiRefObject: reference count at 0x08)
struct NiRefObject_140437420
{
    virtual void DeleteThis(uint32_t flags); // slot 0, deleting destructor

    volatile long refCount; // 0x08
};

// src: modding community (NiPointer)
struct NiPointer_140437420
{
    NiPointer_140437420(const NiPointer_140437420& other) : object(other.object)
    {
        if (object)
        {
            _InterlockedIncrement(&object->refCount);
        }
    }
    ~NiPointer_140437420()
    {
        NiRefObject_140437420* released = object;
        if (released && _InterlockedDecrement(&released->refCount) == 0)
        {
            released->DeleteThis(1);
        }
    }

    NiRefObject_140437420* object;
};

// The event sent to the handlers.
struct Event_140437420
{
    Event_140437420(uint32_t a, uint32_t b, uint32_t c, uint16_t d, const NiPointer_140437420& e) : a(a), b(b), c(c), d(d), e(e) {}

    uint32_t            a; // 0x00
    uint32_t            b; // 0x04
    uint32_t            c; // 0x08
    uint16_t            d; // 0x0C
    NiPointer_140437420 e; // 0x10
};

struct Dispatcher_140437420
{
    void FUN_140462f20(const Event_140437420* event) throw(); // sends the event
};

Dispatcher_140437420* FUN_140443bd0() throw(); // the dispatcher

// Sends the event built from the arguments.
void FUN_140437420(uint32_t a, uint32_t b, uint32_t c, uint16_t d, const NiPointer_140437420& e)
{
    Event_140437420 event(a, b, c, d, e);
    FUN_140443bd0()->FUN_140462f20(&event);
}
}   // namespace f4m_140437420

// @f4 0x140437490
namespace f4m_140437490 {
struct Object;
struct Owner;
Owner* FUN_140443c70(Object* object);
void FUN_14046d8c0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140437490(Object* object)
{
    FUN_14046d8c0(FUN_140443c70(object), object);
}
}   // namespace f4m_140437490

// @f4 0x1404374c0
namespace f4m_1404374c0 {
struct Object;
struct Owner;
Owner* FUN_140443c70(Object* object);
void FUN_140478200(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_1404374c0(Object* object)
{
    FUN_140478200(FUN_140443c70(object), object);
}
}   // namespace f4m_1404374c0

// @f4 0x1404374f0
namespace f4m_1404374f0 {
extern "C" void* FUN_140443c70();
extern "C" void FUN_140463220(void* self, void* arg);

struct Cls_1404374f0 {
    void* unk00;
};

struct RefCounted_1404374f0 {
    uint8_t unk00[0x28];
    volatile long refCount;
};

struct DecRef_1404374f0 {
    uint8_t unk00[8];
    volatile long refCount;
};

struct Arg_1404374f0 {
    void* ptr;
    uint32_t unk08;
    uint16_t unk0c;
};

extern "C" void FUN_1404374f0(Cls_1404374f0* self, uint32_t a2, uint16_t a3)
{
    void* rax = self->unk00;
    Arg_1404374f0 arg;
    arg.ptr = rax;
    if (rax != nullptr) {
        _InterlockedIncrement(&reinterpret_cast<RefCounted_1404374f0*>(rax)->refCount);
    }
    arg.ptr = rax;
    arg.unk08 = a2;
    arg.unk0c = a3;
    void* r = FUN_140443c70();
    FUN_140463220(r, &arg);
    void* rcx = arg.ptr;
    if (rcx != nullptr) {
        DecRef_1404374f0* rc = reinterpret_cast<DecRef_1404374f0*>(reinterpret_cast<uint8_t*>(rcx) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
    }
}
}   // namespace f4m_1404374f0

// @f4 0x140437560
namespace f4m_140437560 {
struct Object;
struct Owner;
Owner* FUN_140443d10(Object* object);
void FUN_14046da70(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140437560(Object* object)
{
    FUN_14046da70(FUN_140443d10(object), object);
}
}   // namespace f4m_140437560

// @f4 0x140437590
namespace f4m_140437590 {
struct Object;
struct Owner;
Owner* FUN_140443d10(Object* object);
void FUN_1404783a0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140437590(Object* object)
{
    FUN_1404783a0(FUN_140443d10(object), object);
}
}   // namespace f4m_140437590

// @f4 0x1404375c0
namespace f4m_1404375c0 {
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

struct TESSleepStartEvent {
    TESSleepStartEvent(float start, float end, NiPointer<TESObjectREFR> bed) throw()
        : fStartTime(start), fDesiredEndTime(end), spBed(bed) {}
    float fStartTime;
    float fDesiredEndTime;
    NiPointer<TESObjectREFR> spBed;
};

template <class T> class BSTEventSource {
public:
    void Notify(const T& evn) throw();
};

BSTEventSource<TESSleepStartEvent>* FUN_140443d10() throw();

namespace TESObjectREFR_Events {
// src: PC_PDB_2019 0x1404375c0
void SendSleepStartEvent(float afStartTime, float afDesiredEndTime, const NiPointer<TESObjectREFR>& aBed);
}

void TESObjectREFR_Events::SendSleepStartEvent(float afStartTime, float afDesiredEndTime, const NiPointer<TESObjectREFR>& aBed)
{
    TESSleepStartEvent evn(afStartTime, afDesiredEndTime, aBed);
    FUN_140443d10()->Notify(evn);
}
}   // namespace f4m_1404375c0

// @f4 0x140437660
namespace f4m_140437660 {
struct Object;
struct Owner;
Owner* FUN_140443db0(Object* object);
void FUN_14046dc20(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140437660(Object* object)
{
    FUN_14046dc20(FUN_140443db0(object), object);
}
}   // namespace f4m_140437660

// @f4 0x140437690
namespace f4m_140437690 {
struct Object;
struct Owner;
Owner* FUN_140443db0(Object* object);
void FUN_140478540(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140437690(Object* object)
{
    FUN_140478540(FUN_140443db0(object), object);
}
}   // namespace f4m_140437690

// @f4 0x1404376c0
namespace f4m_1404376c0 {
struct Object_1404376c0;
struct Object2_1404376c0;
struct Object3_1404376c0;
struct Object4_1404376c0;
struct Object5_1404376c0;

struct Object_1404376c0
{
    Object2_1404376c0* m0; 
};

struct Object2_1404376c0
{
    uint8_t pad0[0x20];
    unsigned char m20; 
    uint8_t pad21[0x7];
    int m28; 
};

struct Object3_1404376c0
{
    virtual void unk0();
    virtual void* unk8(Object_1404376c0*);
    int m8; 
};

struct Object4_1404376c0
{
    uint8_t pad0[0x20];
    unsigned char m20; 
};

struct Object5_1404376c0
{
    virtual void unk0();
    virtual void* unk8();
    int m8; 
};

struct StackObj20_1404376c0
{
    unsigned char m0; 
    uint8_t pad1[0x7];
    Object4_1404376c0* m8; 
};


void* FUN_140443db0();
void* FUN_140463820(void*, void*);

void FUN_1404376c0(unsigned char apArg1, Object_1404376c0* apArg2)
{
    StackObj20_1404376c0 tmp;
    Object2_1404376c0* value2 = apArg2->m0;
    if (apArg2->m0 != 0)
    {
        void* value = apArg2->m0;
        _InterlockedIncrement((long*)&apArg2->m0->m28);
        value2 = (Object2_1404376c0*)value;
    }
    tmp.m0 = apArg1;
    tmp.m8 = (Object4_1404376c0*)value2;
    if (value2 != 0)
    {
        _InterlockedIncrement((long*)&value2->m28);
    }
    tmp.m8 = (Object4_1404376c0*)value2;
    if (value2 != 0)
    {
        Object3_1404376c0* sub = (Object3_1404376c0*)&value2->m20;
        long result = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((result - 1) & 0x3ff) == 0)
        {
            sub->unk8(apArg2);
        }
    }
    void* result3 = FUN_140443db0();
    FUN_140463820(result3, &tmp);
    int value11 = -1;
    if (tmp.m8 != 0)
    {
        Object5_1404376c0* sub2 = (Object5_1404376c0*)&tmp.m8->m20;
        value11 = _InterlockedExchangeAdd((long*)&sub2->m8, value11) - 1;
        if ((value11 & 0x3ff) == 0)
        {
            sub2->unk8();
        }
    }
}
}   // namespace f4m_1404376c0

// @f4 0x140437750
namespace f4m_140437750 {
struct Object;
struct Owner;
Owner* FUN_140443e50(Object* object);
void FUN_14046ddd0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140437750(Object* object)
{
    FUN_14046ddd0(FUN_140443e50(object), object);
}
}   // namespace f4m_140437750

// @f4 0x140437780
namespace f4m_140437780 {
struct Object;
struct Owner;
Owner* FUN_140443e50(Object* object);
void FUN_1404786e0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140437780(Object* object)
{
    FUN_1404786e0(FUN_140443e50(object), object);
}
}   // namespace f4m_140437780

// @f4 0x1404377b0
namespace f4m_1404377b0 {
extern "C" void* FUN_140443e50();
extern "C" void FUN_140463b20(void* self, void* arg);

struct Cls_140437a20 {
    void* unk00;
};

struct RefCountedInc_140437a20 {
    uint8_t unk00[0x28];
    volatile long refCount;
};

struct RefCountedDec_140437a20 {
    uint8_t unk00[8];
    volatile long refCount;
};

struct Arg_140437a20 {
    void* ptr;
    uint32_t unk08;
};

extern "C" void FUN_1404377b0(Cls_140437a20* self, uint32_t value)
{
    Arg_140437a20 arg;
    void* rax = self->unk00;
    arg.ptr = rax;
    if (rax != nullptr) {
        RefCountedInc_140437a20* rc0 = reinterpret_cast<RefCountedInc_140437a20*>(rax);
        _InterlockedIncrement(&rc0->refCount);
    }
    arg.ptr = rax;
    arg.unk08 = value;
    void* result = FUN_140443e50();
    FUN_140463b20(result, &arg);
    void* rcx = arg.ptr;
    if (rcx != nullptr) {
        RefCountedDec_140437a20* rc = reinterpret_cast<RefCountedDec_140437a20*>(reinterpret_cast<uint8_t*>(rcx) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
    }
}
}   // namespace f4m_1404377b0

// @f4 0x140437810
namespace f4m_140437810 {
struct Object;
struct Owner;
Owner* FUN_140443f90(Object* object);
void FUN_14046e130(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140437810(Object* object)
{
    FUN_14046e130(FUN_140443f90(object), object);
}
}   // namespace f4m_140437810

// @f4 0x140437840
namespace f4m_140437840 {
struct Object;
struct Owner;
Owner* FUN_140443f90(Object* object);
void FUN_140478a20(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140437840(Object* object)
{
    FUN_140478a20(FUN_140443f90(object), object);
}
}   // namespace f4m_140437840

// @f4 0x140437870
namespace f4m_140437870 {
// A reference header reached through a sub-object at +0x20 of the owning
// object; the count is eight bytes in and slot 1 of its vtable destroys it.
struct AssetRef
{
    virtual void Slot0();
    virtual void Release();          // slot 1
    volatile long m_iCount;          // +0x08
};

struct Asset
{
    uint8_t m_auGap00[0x20];
    AssetRef m_ref;                  // +0x20
};

struct Reference
{
    virtual void DeleteThis(uint32_t uiFlags);  // slot 0
    volatile long m_lRefCount;       // +0x08
};

// The payload handed to the task dispatcher.
struct TaskParams
{
    Asset*     m_pAsset;             // +0x00
    Reference* m_pRef;               // +0x08
    int32_t    m_iFirst;             // +0x10
    int32_t    m_iSecond;            // +0x14
    uint16_t   m_usThird;            // +0x18
};

extern "C" void* FUN_140443f90();
extern "C" void FUN_140464120(void* pTable, TaskParams* pParams);

// src: reasoned name — builds the task payload from the caller's arguments and
// hands it to the task table.
void FUN_140437870(int32_t iFirst, Asset** ppAsset, int32_t iSecond, uint16_t usThird,
                   Reference** ppRef)
{
    TaskParams params;

    Asset* pAsset = *ppAsset;
    params.m_pAsset = pAsset;
    if (pAsset)
        _InterlockedIncrement(&pAsset->m_ref.m_iCount);
    params.m_pAsset = pAsset;

    params.m_pRef = *ppRef;
    if (params.m_pRef)
        _InterlockedIncrement(&params.m_pRef->m_lRefCount);

    params.m_iFirst = iFirst;
    params.m_iSecond = iSecond;
    params.m_usThird = usThird;

    FUN_140464120(FUN_140443f90(), &params);

    if (params.m_pRef)
    {
        Reference* pRef = params.m_pRef;
        if (_InterlockedDecrement(&pRef->m_lRefCount) == 0)
            pRef->DeleteThis(1);
    }

    if (params.m_pAsset)
    {
        AssetRef* pRef = &params.m_pAsset->m_ref;
        if ((_InterlockedDecrement(&pRef->m_iCount) & 0x3ff) == 0)
            pRef->Release();
    }
}
}   // namespace f4m_140437870

// @f4 0x140437910
namespace f4m_140437910 {
struct Object;
struct Owner;
Owner* FUN_140444030(Object* object);
void FUN_14046e2e0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140437910(Object* object)
{
    FUN_14046e2e0(FUN_140444030(object), object);
}
}   // namespace f4m_140437910

// @f4 0x140437940
namespace f4m_140437940 {
struct Object;
struct Owner;
Owner* FUN_140444030(Object* object);
void FUN_140478bc0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140437940(Object* object)
{
    FUN_140478bc0(FUN_140444030(object), object);
}
}   // namespace f4m_140437940

// @f4 0x140437970
namespace f4m_140437970 {
extern "C" void FUN_141b41d70(void* self, void* src);
extern "C" void* FUN_140444030();
extern "C" void FUN_140464420(void* self, void* item);
extern "C" void FUN_141b41e60(void* self);

extern "C" void FUN_140437970(void* src, uint32_t value)
{
    uint8_t local[0x10];
    FUN_141b41d70(local, src);
    *reinterpret_cast<uint32_t*>(local + 8) = value;
    void* obj = FUN_140444030();
    FUN_140464420(obj, local);
    FUN_141b41e60(local);
}
}   // namespace f4m_140437970

// @f4 0x1404379c0
namespace f4m_1404379c0 {
struct Object;
struct Owner;
Owner* FUN_140443270(Object* object);
void FUN_14046bdc0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_1404379c0(Object* object)
{
    FUN_14046bdc0(FUN_140443270(object), object);
}
}   // namespace f4m_1404379c0

// @f4 0x1404379f0
namespace f4m_1404379f0 {
struct Object;
struct Owner;
Owner* FUN_140443270(Object* object);
void FUN_140476800(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_1404379f0(Object* object)
{
    FUN_140476800(FUN_140443270(object), object);
}
}   // namespace f4m_1404379f0

// @f4 0x140437a20
namespace f4m_140437a20 {
extern "C" void* FUN_140443270();
extern "C" void FUN_140460220(void* self, void* arg);

struct Cls_140437a20 {
    void* unk00;
};

struct RefCountedInc_140437a20 {
    uint8_t unk00[0x28];
    volatile long refCount;
};

struct RefCountedDec_140437a20 {
    uint8_t unk00[8];
    volatile long refCount;
};

struct Arg_140437a20 {
    void* ptr;
    uint32_t unk08;
};

extern "C" void FUN_140437a20(Cls_140437a20* self, uint32_t value)
{
    Arg_140437a20 arg;
    void* rax = self->unk00;
    arg.ptr = rax;
    if (rax != nullptr) {
        RefCountedInc_140437a20* rc0 = reinterpret_cast<RefCountedInc_140437a20*>(rax);
        _InterlockedIncrement(&rc0->refCount);
    }
    arg.ptr = rax;
    arg.unk08 = value;
    void* result = FUN_140443270();
    FUN_140460220(result, &arg);
    void* rcx = arg.ptr;
    if (rcx != nullptr) {
        RefCountedDec_140437a20* rc = reinterpret_cast<RefCountedDec_140437a20*>(reinterpret_cast<uint8_t*>(rcx) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
    }
}
}   // namespace f4m_140437a20

// @f4 0x140437a80
namespace f4m_140437a80 {
struct Object;
struct Owner;
Owner* FUN_1404440d0(Object* object);
void FUN_14046e490(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140437a80(Object* object)
{
    FUN_14046e490(FUN_1404440d0(object), object);
}
}   // namespace f4m_140437a80

// @f4 0x140437ab0
namespace f4m_140437ab0 {
struct Object;
struct Owner;
Owner* FUN_1404440d0(Object* object);
void FUN_140478d60(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140437ab0(Object* object)
{
    FUN_140478d60(FUN_1404440d0(object), object);
}
}   // namespace f4m_140437ab0

// @f4 0x140437ae0
namespace f4m_140437ae0 {
// FUN_140437ae0: builds an event from the two references, the two positions and the extra
// values, sends it through the event source, then drops the references it took.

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

struct EventPosition
{
    EventPosition(const EventPosition& a_rhs) throw() : value(a_rhs.value) {}

    __m128 value;
};

struct RefPairEvent
{
    RefPairEvent(const EventRefPtr& a_first, const EventRefPtr& a_second, unsigned int a_type,
                 const EventPosition& a_from, const EventPosition& a_to, unsigned int a_value1,
                 bool a_flag, unsigned int a_value2) throw() :
        first(a_first),
        second(a_second),
        type(a_type),
        from(a_from),
        to(a_to),
        value1(a_value1),
        value2(a_value2),
        flag(a_flag)
    {
    }

    EventRefPtr first;
    EventRefPtr second;
    unsigned int type;
    EventPosition from;
    EventPosition to;
    unsigned int value1;
    unsigned int value2;
    bool flag;
};

struct RefPairEventSource;

RefPairEventSource* FUN_1404440d0() throw();
void FUN_140464720(RefPairEventSource* a_source, RefPairEvent* a_event) throw();

void FUN_140437ae0(unsigned int a_type, const EventRefPtr& a_first, const EventRefPtr& a_second,
                   const EventPosition& a_from, const EventPosition& a_to, unsigned int a_value1,
                   bool a_flag, unsigned int a_value2)
{
    RefPairEvent event(a_first, a_second, a_type, a_from, a_to, a_value1, a_flag, a_value2);
    FUN_140464720(FUN_1404440d0(), &event);
}
}   // namespace f4m_140437ae0

// @f4 0x140437bc0
namespace f4m_140437bc0 {
struct Object;
struct Owner;
Owner* FUN_140444210(Object* object);
void FUN_14046e7f0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140437bc0(Object* object)
{
    FUN_14046e7f0(FUN_140444210(object), object);
}
}   // namespace f4m_140437bc0

// @f4 0x140437bf0
namespace f4m_140437bf0 {
struct Object;
struct Owner;
Owner* FUN_140444210(Object* object);
void FUN_1404790a0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140437bf0(Object* object)
{
    FUN_1404790a0(FUN_140444210(object), object);
}
}   // namespace f4m_140437bf0

// @f4 0x140437c20
namespace f4m_140437c20 {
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

void* FUN_140444210(SmartPointer& a, SmartPointer& b);
void FUN_140464d20(void* key, SmartPointer* pair);

// src: reasoned name (pair of references handed to the engine's registration call)
void FUN_140437c20(SmartPointer& a, SmartPointer& b)
{
    SmartPointer pair[2] = { a, b };
    FUN_140464d20(FUN_140444210(a, b), pair);
    pair[1].Release();
    pair[0].Release();
}
}   // namespace f4m_140437c20

// @f4 0x140437cc0
namespace f4m_140437cc0 {
struct Object;
struct Owner;
Owner* FUN_140444170(Object* object);
void FUN_14046e640(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140437cc0(Object* object)
{
    FUN_14046e640(FUN_140444170(object), object);
}
}   // namespace f4m_140437cc0

// @f4 0x140437cf0
namespace f4m_140437cf0 {
struct Object;
struct Owner;
Owner* FUN_140444170(Object* object);
void FUN_140478f00(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140437cf0(Object* object)
{
    FUN_140478f00(FUN_140444170(object), object);
}
}   // namespace f4m_140437cf0

// @f4 0x140437d20
namespace f4m_140437d20 {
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

void* FUN_140444170(SmartPointer& a, SmartPointer& b);
void FUN_140464a20(void* key, SmartPointer* pair);

// src: reasoned name (pair of references handed to the engine's registration call)
void FUN_140437d20(SmartPointer& a, SmartPointer& b)
{
    SmartPointer pair[2] = { a, b };
    FUN_140464a20(FUN_140444170(a, b), pair);
    pair[1].Release();
    pair[0].Release();
}
}   // namespace f4m_140437d20

// @f4 0x140437dc0
namespace f4m_140437dc0 {
struct Object;
struct Owner;
Owner* FUN_1404442b0(Object* object);
void FUN_14046e9a0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140437dc0(Object* object)
{
    FUN_14046e9a0(FUN_1404442b0(object), object);
}
}   // namespace f4m_140437dc0

// @f4 0x140437df0
namespace f4m_140437df0 {
struct Object;
struct Owner;
Owner* FUN_1404442b0(Object* object);
void FUN_140479240(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140437df0(Object* object)
{
    FUN_140479240(FUN_1404442b0(object), object);
}
}   // namespace f4m_140437df0

// @f4 0x140437e20
namespace f4m_140437e20 {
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

void* FUN_1404442b0(SmartPointer& a, SmartPointer& b);
void FUN_140465020(void* key, SmartPointer* pair);

// src: reasoned name (pair of references handed to the engine's registration call)
void FUN_140437e20(SmartPointer& a, SmartPointer& b)
{
    SmartPointer pair[2] = { a, b };
    FUN_140465020(FUN_1404442b0(a, b), pair);
    pair[1].Release();
    pair[0].Release();
}
}   // namespace f4m_140437e20

// @f4 0x140437ec0
namespace f4m_140437ec0 {
struct Object;
struct Owner;
Owner* FUN_140444350(Object* object);
void FUN_14046eb50(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140437ec0(Object* object)
{
    FUN_14046eb50(FUN_140444350(object), object);
}
}   // namespace f4m_140437ec0

// @f4 0x140437ef0
namespace f4m_140437ef0 {
struct Object;
struct Owner;
Owner* FUN_140444350(Object* object);
void FUN_1404793e0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140437ef0(Object* object)
{
    FUN_1404793e0(FUN_140444350(object), object);
}
}   // namespace f4m_140437ef0

// @f4 0x140437f20
namespace f4m_140437f20 {
extern "C" void* FUN_140444350();
extern "C" void FUN_140465320(void* self, void* params);

extern "C" void FUN_140437f20(uint16_t a, uint32_t b, uint16_t c, uint32_t d, uint32_t e)
{
    struct Params {
        uint32_t unk00;
        uint32_t unk04;
        uint32_t unk08;
        uint16_t unk0c;
        uint16_t unk0e;
    };
    Params params;
    params.unk00 = b;
    params.unk04 = d;
    params.unk0c = a;
    params.unk0e = c;
    params.unk08 = e;
    void* obj = FUN_140444350();
    FUN_140465320(obj, &params);
}
}   // namespace f4m_140437f20

// @f4 0x140437f60
namespace f4m_140437f60 {
struct Object;
struct Owner;
Owner* FUN_1404443f0(Object* object);
void FUN_14046ed00(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140437f60(Object* object)
{
    FUN_14046ed00(FUN_1404443f0(object), object);
}
}   // namespace f4m_140437f60

// @f4 0x140437f90
namespace f4m_140437f90 {
struct Object;
struct Owner;
Owner* FUN_1404443f0(Object* object);
void FUN_140479580(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140437f90(Object* object)
{
    FUN_140479580(FUN_1404443f0(object), object);
}
}   // namespace f4m_140437f90

// @f4 0x140437fc0
namespace f4m_140437fc0 {
struct Pair {
  float first;
  float second;
};

void *FUN_1404443f0();
void FUN_140465620(void *object, const Pair *pair);

void FUN_140437fc0(float first, float second) {
  Pair pair = {first, second};
  void *result = FUN_1404443f0();
  FUN_140465620(result, &pair);
}
}   // namespace f4m_140437fc0

// @f4 0x140437ff0
namespace f4m_140437ff0 {
struct Object;
struct Owner;
Owner* FUN_140444490(Object* object);
void FUN_14046eeb0(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_140437ff0(Object* object)
{
    FUN_14046eeb0(FUN_140444490(object), object);
}
}   // namespace f4m_140437ff0
