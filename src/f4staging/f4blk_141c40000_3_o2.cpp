// src/f4staging/f4blk_141c40000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include "NiRefObject.h"

// @f4 0x141c43150
namespace f4m_141c43150 {
struct Record_141c43150
{
    unsigned __int64 field00, field08, field10, field18, field20;
    void* data;
};
extern void FUN_141c2ffc0(void* data, float first, float second);

// src: reasoned - forwards two float values to the optional data object.
void UpdateOptionalData(Record_141c43150* record, float first, float second)
{
    if (record->data)
        FUN_141c2ffc0(record->data, first, second);
}
}   // namespace f4m_141c43150

// @f4 0x141c43230
namespace f4m_141c43230 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141c42c10();

void FUN_141c43230(void)
{
    FUN_141c42c10();
    return;
}
}   // namespace f4m_141c43230

// @f4 0x141c43240
namespace f4m_141c43240 {
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};
struct Object
{
	char pad00[0x28];
	NiRefObject* p28;
};
void FUN_141c2c9d0(Object* apThis);

void FUN_141c43240(Object* apThis)
{
	if (NiRefObject* p28 = apThis->p28)
	{
		if (_InterlockedDecrement(&p28->m_uiRefCount) == 0)
			p28->DeleteThis();
	}
	FUN_141c2c9d0(apThis);
}
}   // namespace f4m_141c43240

// @f4 0x141c43270
namespace f4m_141c43270 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class NiKeyBasedInterpolator;

void FUN_141c2c9d0(NiKeyBasedInterpolator* object);  // NiKeyBasedInterpolator's destructor

// src: modding community (NiRefObject: reference count at +8, DeleteThis is vtable slot 1)
class NiPoint3InterpolatorMemberRef {
public:
    virtual ~NiPoint3InterpolatorMemberRef();
    virtual void DeleteThis();

    volatile long refCount;  // 08
};

// src: RTTI (.?AVNiPoint3Interpolator@@); the reference it holds at +0x28
struct NiPoint3InterpolatorDtorView {
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    NiPoint3InterpolatorMemberRef* member;  // 28
};

// src: RTTI (slot 0 of NiPoint3Interpolator's vtable: its scalar deleting destructor, written out). Releases the reference at
// +0x28 (an NiPointer), runs NiKeyBasedInterpolator's destructor, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NiPoint3InterpolatorDtorView* object, unsigned int flags)
{
    NiPoint3InterpolatorMemberRef* member = object->member;
    if (member && _InterlockedDecrement(&member->refCount) == 0) {
        member->DeleteThis();
    }
    FUN_141c2c9d0(reinterpret_cast<NiKeyBasedInterpolator*>(object));
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141c43270

// @f4 0x141c43310
namespace f4m_141c43310 {
struct NiRTTI;
extern const NiRTTI DAT_145c0baf0;

class NiPoint3Interpolator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPoint3Interpolator::GetRTTI() const
{
    return &DAT_145c0baf0;
}
}   // namespace f4m_141c43310

// @f4 0x141c43320
namespace f4m_141c43320 {
struct RefObject {
    void* vtable;
    long refCount;
};

struct RefHolder {
    uint8_t unk00[0x28];
    RefObject* object;
};

void FUN_141c43320(RefHolder* holder, RefObject* incoming)
{
    RefObject* previous = holder->object;
    if (previous != incoming) {
        if (incoming != 0)
            _InterlockedIncrement(&incoming->refCount);

        holder->object = incoming;

        if (previous != 0 && _InterlockedDecrement(&previous->refCount) == 0) {
            void* vtable = previous->vtable;
            ((void(__fastcall*)(RefObject*))((*(void***)((char*)vtable + 8))))(previous);
        }
    }
}
}   // namespace f4m_141c43320

// @f4 0x141c43350
namespace f4m_141c43350 {
void FUN_141c2bd50();

void FUN_141c43350(void)
{
    FUN_141c2bd50();
    return;
}
}   // namespace f4m_141c43350

// @f4 0x141c43360
namespace f4m_141c43360 {
void FUN_141c2bd80();

void FUN_141c43360(void)
{
    FUN_141c2bd80();
    return;
}
}   // namespace f4m_141c43360

// @f4 0x141c43370
namespace f4m_141c43370 {
void FUN_141c2bd90();

void FUN_141c43370(void)
{
    FUN_141c2bd90();
    return;
}
}   // namespace f4m_141c43370

// @f4 0x141c43380
namespace f4m_141c43380 {
void FUN_141c2bd60();

void FUN_141c43380(void)
{
    FUN_141c2bd60();
    return;
}
}   // namespace f4m_141c43380

// @f4 0x141c43390
namespace f4m_141c43390 {
void FUN_141c2bd40();

void FUN_141c43390(void)
{
    FUN_141c2bd40();
    return;
}
}   // namespace f4m_141c43390

// @f4 0x141c434e0
namespace f4m_141c434e0 {
class NiCloningProcess;

// The engine's reference-counted base: a private stand-in.
// src: PDB 1.10.155 (class name, member names)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    uint32_t IncRefCount() { return _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    uint32_t DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (newRefCount == 0)
        {
            DeleteThis();
        }
        return newRefCount;
    }

    uint32_t m_uiRefCount;
};

// The engine's counted pointer: a private stand-in. It releases its object through its own Release member.
// src: PDB 1.10.155 (class name, member names, Acquire, Release and their parameter name)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(NULL) {}
    NiPointer(const NiPointer& other) : m_pObject(other.m_pObject)
    {
        if (m_pObject)
        {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer() { Release(m_pObject); }

    T* Acquire(T* apObject)
    {
        if (apObject)
        {
            apObject->IncRefCount();
        }
        return apObject;
    }
    void Release(T* apObject)
    {
        if (apObject)
        {
            apObject->DecRefCount();
        }
    }

    NiPointer& operator=(const NiPointer& rhs)
    {
        if (m_pObject != rhs.m_pObject)
        {
            T* pOld = m_pObject;
            m_pObject = Acquire(rhs.m_pObject);
            Release(pOld);
        }
        return *this;
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            m_pObject = Acquire(apObject);
            Release(pOld);
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class NiQuaternionInterpolator;
struct NiRotData;

class NiKeyBasedInterpolator
{
public:
    void FUN_141c2c970(NiKeyBasedInterpolator*, NiCloningProcess&);

    uint8_t unknown000[0x18];
};

class NiQuaternionInterpolator : public NiKeyBasedInterpolator
{
public:
    void CopyMembers(NiQuaternionInterpolator*, NiCloningProcess&);

    uint32_t unknown018;
    uint32_t unknown01c;
    uint32_t unknown020;
    uint32_t unknown024;
    NiPointer<NiRotData> m_spQuaternionData;
    uint32_t m_uiLastIdx;
};

struct NiRotData : NiRefObject
{
};

// src: PC_PDB_2019 0x141c434e0 (function name)
// src: PDB 1.10.155 (parameter names, class names, member names, member types, base classes)
void NiQuaternionInterpolator::CopyMembers(NiQuaternionInterpolator* dest, NiCloningProcess& cloning)
{
    // 0x141c2c970 is NiKeyBasedInterpolator::CopyMembers (PDB 1.10.155); the shared map names this address NiKeyBasedInterpolator::LinkObject
    NiKeyBasedInterpolator::FUN_141c2c970(dest, cloning);
    dest->unknown018 = this->unknown018;
    dest->unknown01c = this->unknown01c;
    dest->unknown020 = this->unknown020;
    dest->unknown024 = this->unknown024;
    dest->m_spQuaternionData = this->m_spQuaternionData;
    dest->m_uiLastIdx = this->m_uiLastIdx;
}
}   // namespace f4m_141c434e0

// @f4 0x141c43550
namespace f4m_141c43550 {
uint64_t FUN_141c2c980();
uint64_t FUN_141ba96e0(uint64_t, uint64_t);
uint64_t FUN_141bba130(uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface141c43550_4d {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t FUN_141c43550(uint64_t arg1, uint64_t arg2)
{
    FUN_141c2c980();
    FUN_141ba96e0(arg1 + 0x18, arg2);
    const uint64_t callResult361 = FUN_141bba130(arg2);
    const uint64_t value411 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
    if (value411 == callResult361) {
        return callResult361;
    } else {
        if (!(callResult361 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(callResult361)->value);
        }
        *reinterpret_cast<uint64_t*>(arg1 + 0x28) = callResult361;
        if (value411 == 0) {
            return callResult361;
        } else {
            const uint32_t atomicValue681 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value411)->value));
            if (atomicValue681 != 0) {
                return callResult361;
            } else {
                const uint64_t value741 = *reinterpret_cast<const uint64_t*>(value411);
                const uint64_t callResult771 = reinterpret_cast<DispatchInterface141c43550_4d*>(value411)->Invoke();
                return callResult771;
            }
        }
    }
}
}   // namespace f4m_141c43550

// @f4 0x141c435c0
namespace f4m_141c435c0 {
void FUN_141c2c990();

void FUN_141c435c0(void)
{
    FUN_141c2c990();
    return;
}
}   // namespace f4m_141c435c0

// @f4 0x141c435d0
namespace f4m_141c435d0 {
class BinaryStream;
class QuaternionKeys {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual bool RegisterStreamables(BinaryStream* stream);
};

struct QuaternionInterpolator {
    char base[0x28];
    QuaternionKeys* keys;
};

extern bool FUN_141c2c9a0(QuaternionInterpolator* interpolator, BinaryStream* stream);

bool FUN_141c435d0(QuaternionInterpolator* interpolator, BinaryStream* stream)
{
    if (!FUN_141c2c9a0(interpolator, stream))
        return false;

    if (interpolator->keys)
        interpolator->keys->RegisterStreamables(stream);
    return true;
}
}   // namespace f4m_141c435d0

// @f4 0x141c43620
namespace f4m_141c43620 {
class BinaryStream {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void WriteInterpolatorData(const void* data);
};

struct QuaternionInterpolator {
    char base[0x18];
    float rotation[4];
    const void* keyframeData;
};

extern void FUN_141c2c9b0(QuaternionInterpolator* interpolator, BinaryStream* stream);

extern void FUN_141ba9790(float* rotation, BinaryStream* stream);

void FUN_141c43620(QuaternionInterpolator* interpolator, BinaryStream* stream)
{
    FUN_141c2c9b0(interpolator, stream);
    FUN_141ba9790(interpolator->rotation, stream);
    stream->WriteInterpolatorData(interpolator->keyframeData);
}
}   // namespace f4m_141c43620

// @f4 0x141c43700
namespace f4m_141c43700 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    __declspec(nothrow) void* Allocate(size_t size, unsigned int alignment, bool aligned);
    void Deallocate(void* memory, bool aligned);

protected:
    static __declspec(nothrow) void UpdateInitState(char* buffer, unsigned int* fence);
};

enum MEM_CONTEXT : int
{
    kQuaternionInterpolator = 0x74
};

extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;

class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = context;
    }

    ~AutoMemContext()
    {
        DAT_146a8c9c0 = previousContext;
    }

private:
    MEM_CONTEXT previousContext;
};

class NiObject : public NiRefObject
{
public:
    static void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    static void operator delete(void* memory)
    {
        MemoryManager::Instance().Deallocate(memory, false);
    }
};

class NiKeyBasedInterpolator : public NiObject
{
protected:
    __declspec(nothrow) NiKeyBasedInterpolator();

private:
    char interpolatorState[8];
};

static_assert(sizeof(NiKeyBasedInterpolator) == 24, "layout");

struct NiQuaternion
{
    float w, x, y, z;
};

extern const NiQuaternion DAT_145c0aa48;

class NiRotData;

template <class T>
class NiPointer
{
public:
    NiPointer() {}
    NiPointer(T* ptr) : m_ptr(ptr) {}

private:
    T* m_ptr;
};

class NiQuaternionInterpolator : public NiKeyBasedInterpolator
{
public:
    static NiObject* CreateObject();

private:
    __forceinline __declspec(nothrow) NiQuaternionInterpolator()
        : m_kQuaternionValue(DAT_145c0aa48), m_spQuaternionData(nullptr), m_uiLastIdx(0)
    {
    }

    NiQuaternion m_kQuaternionValue;
    NiPointer<NiRotData> m_spQuaternionData;
    unsigned int m_uiLastIdx;
};

static_assert(sizeof(NiQuaternionInterpolator) == 56, "layout");

// src: PC_PDB_2019 0x141c43700
NiObject* NiQuaternionInterpolator::CreateObject()
{
    AutoMemContext context(kQuaternionInterpolator);
    return new NiQuaternionInterpolator;
}
}   // namespace f4m_141c43700

// @f4 0x141c437e0
namespace f4m_141c437e0 {
// The NiQuaternionInterpolator vtable.  src: RTTI
extern "C" char DAT_142e234f8[];

// The default quaternion components stored by the constructor.  src: reasoned name
extern "C" const uint32_t DAT_145c0aa48;
extern "C" const uint32_t DAT_145c0aa4c;
extern "C" const uint32_t DAT_145c0aa50;
extern "C" const uint32_t DAT_145c0aa54;

// The base interpolator constructor.  src: reasoned name
extern "C" void FUN_141c2cc50(void* self);

// A reference-counted engine object with its count at +0x08.  src: reasoned name
struct RefObject
{
    virtual void Slot0();
    volatile long m_iRefCount;   // +0x08
};

// The quaternion interpolator: default quaternion, the interpolated object and
// a flag word.  src: RTTI
struct NiQuaternionInterpolator
{
    uint8_t    m_auGap00[0x18];
    uint32_t   m_uiQuatX;    // +0x18
    uint32_t   m_uiQuatY;    // +0x1c
    uint32_t   m_uiQuatZ;    // +0x20
    uint32_t   m_uiQuatW;    // +0x24
    RefObject* m_pObject;    // +0x28
    uint32_t   m_uiFlags30;  // +0x30
};

// Builds a quaternion interpolator around the given object.  src: reasoned name
NiQuaternionInterpolator* FUN_141c437e0(NiQuaternionInterpolator* self, RefObject* pObject)
{
    FUN_141c2cc50(self);
    *(void**)self = DAT_142e234f8;

    self->m_uiQuatX = DAT_145c0aa48;
    self->m_uiQuatY = DAT_145c0aa4c;
    self->m_uiQuatZ = DAT_145c0aa50;
    self->m_uiQuatW = DAT_145c0aa54;

    RefObject*& rObject = self->m_pObject;
    rObject = pObject;
    if (pObject != 0)
        _InterlockedIncrement(&pObject->m_iRefCount);

    self->m_uiFlags30 = 0;

    return self;
}
}   // namespace f4m_141c437e0

// @f4 0x141c43850
namespace f4m_141c43850 {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	char pad08[0x10];
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
	unsigned int u24;
	unsigned __int64 u28;
	unsigned int u30;
};

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
};

extern void* DAT_142e234f8[];
void FUN_141c2cc50();

Object* FUN_141c43850(Object* apThis, Arg1* apArg1)
{
	FUN_141c2cc50();
	apThis->pVtable = DAT_142e234f8;
	apThis->u18 = apArg1->u0;
	apThis->u1c = apArg1->u4;
	apThis->u20 = apArg1->u8;
	unsigned int v0 = apArg1->uc;
	apThis->u24 = v0;
	apThis->u28 = 0;
	apThis->u30 = 0;
	return apThis;
}
}   // namespace f4m_141c43850

// @f4 0x141c43a10
namespace f4m_141c43a10 {
class NiQuaternionInterpolator;

bool FUN_141c43a10(const NiQuaternionInterpolator*)
{
    return true;
}
}   // namespace f4m_141c43a10

// @f4 0x141c43a20
namespace f4m_141c43a20 {
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface141c43a20_2a {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint32_t FUN_141c43a20(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
    if (!(value131 == 0)) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x28) = 0;
        const uint32_t atomicValue331 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value131)->value));
        if (!(atomicValue331 != 0)) {
            const uint64_t value391 = *reinterpret_cast<const uint64_t*>(value131);
            reinterpret_cast<DispatchInterface141c43a20_2a*>(value131)->Invoke();
        }
    }
    const uint32_t value451 = *reinterpret_cast<const uint32_t*>(arg2);
    *reinterpret_cast<uint32_t*>(arg1 + 0x18) = value451;
    const uint32_t value501 = *reinterpret_cast<const uint32_t*>(arg2 + 0x4);
    *reinterpret_cast<uint32_t*>(arg1 + 0x1c) = value501;
    const uint32_t value561 = *reinterpret_cast<const uint32_t*>(arg2 + 0x8);
    *reinterpret_cast<uint32_t*>(arg1 + 0x20) = value561;
    const uint32_t value621 = *reinterpret_cast<const uint32_t*>(arg2 + 0xc);
    *reinterpret_cast<uint32_t*>(arg1 + 0x24) = value621;
    return value621;
}
}   // namespace f4m_141c43a20

// @f4 0x141c43a80
namespace f4m_141c43a80 {
class NiQuaternionInterpolator;

unsigned int FUN_141c43a80(const NiQuaternionInterpolator*)
{
    return 0x1u;
}
}   // namespace f4m_141c43a80

// @f4 0x141c43a90
namespace f4m_141c43a90 {
uint64_t FUN_141c43a90(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
    if (!(value1 != 0)) {
        return value1;
    }
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + 0x10);
    return static_cast<uint64_t>(value2);
}
}   // namespace f4m_141c43a90

// @f4 0x141c43ab0
namespace f4m_141c43ab0 {
uint64_t FUN_141c43ab0(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
    if (!(value1 != 0)) {
        return value1;
    }
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + 0x20);
    return static_cast<uint64_t>(value2);
}
}   // namespace f4m_141c43ab0

// @f4 0x141c43ad0
namespace f4m_141c43ad0 {
class NiQuaternionInterpolator;

unsigned int FUN_141c43ad0(const NiQuaternionInterpolator*)
{
    return 2u;
}
}   // namespace f4m_141c43ad0

// @f4 0x141c43ae0
namespace f4m_141c43ae0 {
uint64_t FUN_141c43ae0(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
    if (!(value1 != 0)) {
        return value1;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0x18);
    return value2;
}
}   // namespace f4m_141c43ae0

// @f4 0x141c43b00
namespace f4m_141c43b00 {
uint64_t FUN_141c43b00(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
    if (!(value1 != 0)) {
        return value1;
    }
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(value1 + 0x24);
    return static_cast<uint64_t>(static_cast<uint32_t>(value2));
}
}   // namespace f4m_141c43b00

// @f4 0x141c43cd0
namespace f4m_141c43cd0 {
struct Record_141c43cd0
{
    unsigned __int64 field00, field08, field10, field18, field20;
    void* data;
};
extern void FUN_141c44a60(void* data, float first, float second);

// src: reasoned - forwards two float values to the optional data object.
void UpdateOptionalData_141c43cd0(Record_141c43cd0* record, float first, float second)
{
    if (record->data)
        FUN_141c44a60(record->data, first, second);
}
}   // namespace f4m_141c43cd0

// @f4 0x141c43db0
namespace f4m_141c43db0 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141c43700();

void FUN_141c43db0(void)
{
    FUN_141c43700();
    return;
}
}   // namespace f4m_141c43db0

// @f4 0x141c43e00
namespace f4m_141c43e00 {
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};
struct Object
{
	char pad00[0x28];
	NiRefObject* p28;
};
void FUN_141c2c9d0(Object* apThis);

void FUN_141c43e00(Object* apThis)
{
	if (NiRefObject* p28 = apThis->p28)
	{
		if (_InterlockedDecrement(&p28->m_uiRefCount) == 0)
			p28->DeleteThis();
	}
	FUN_141c2c9d0(apThis);
}
}   // namespace f4m_141c43e00

// @f4 0x141c43e30
namespace f4m_141c43e30 {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** FUN_141c43e30(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace f4m_141c43e30

// @f4 0x141c43e70
namespace f4m_141c43e70 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* FUN_141c43e70(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_141c43e70

// @f4 0x141c43ed0
namespace f4m_141c43ed0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class NiKeyBasedInterpolator;

void FUN_141c2c9d0(NiKeyBasedInterpolator* object);  // NiKeyBasedInterpolator's destructor

// src: modding community (NiRefObject: reference count at +8, DeleteThis is vtable slot 1)
class NiQuaternionInterpolatorMemberRef {
public:
    virtual ~NiQuaternionInterpolatorMemberRef();
    virtual void DeleteThis();

    volatile long refCount;  // 08
};

// src: RTTI (.?AVNiQuaternionInterpolator@@); the reference it holds at +0x28
struct NiQuaternionInterpolatorDtorView {
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    NiQuaternionInterpolatorMemberRef* member;  // 28
};

// src: RTTI (slot 0 of NiQuaternionInterpolator's vtable: its scalar deleting destructor, written out). Releases the reference at
// +0x28 (an NiPointer), runs NiKeyBasedInterpolator's destructor, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(NiQuaternionInterpolatorDtorView* object, unsigned int flags)
{
    NiQuaternionInterpolatorMemberRef* member = object->member;
    if (member && _InterlockedDecrement(&member->refCount) == 0) {
        member->DeleteThis();
    }
    FUN_141c2c9d0(reinterpret_cast<NiKeyBasedInterpolator*>(object));
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141c43ed0

// @f4 0x141c43fb0
namespace f4m_141c43fb0 {
struct NiRTTI;
extern const NiRTTI DAT_145c0bb08;

class NiQuaternionInterpolator {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiQuaternionInterpolator::GetRTTI() const
{
    return &DAT_145c0bb08;
}
}   // namespace f4m_141c43fb0

// @f4 0x141c43fc0
namespace f4m_141c43fc0 {
// FUN_141c43fc0: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class Inner_141c43fc0 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08

        volatile long refCount;  // 08
};

struct Object_141c43fc0 {
    uint64_t unk00;  // 00

    void FUN_141c43fc0(Inner_141c43fc0* a_object);
};

void Object_141c43fc0::FUN_141c43fc0(Inner_141c43fc0* a_object)
{
    if (a_object && _InterlockedDecrement(&a_object->refCount) == 0) {
        a_object->Unk01();
    }
}
}   // namespace f4m_141c43fc0

// @f4 0x141c43fe0
namespace f4m_141c43fe0 {
struct RefObject_141c43fe0 {
    void* vtable;
    long refCount;
};

struct RefHolder_141c43fe0 {
    uint8_t unk00[0x28];
    RefObject_141c43fe0* object;
};

void FUN_141c43fe0(RefHolder_141c43fe0* holder, RefObject_141c43fe0* incoming)
{
    RefObject_141c43fe0* previous = holder->object;
    if (previous != incoming) {
        if (incoming != 0)
            _InterlockedIncrement(&incoming->refCount);

        holder->object = incoming;

        if (previous != 0 && _InterlockedDecrement(&previous->refCount) == 0) {
            void* vtable = previous->vtable;
            ((void(__fastcall*)(RefObject_141c43fe0*))((*(void***)((char*)vtable + 8))))(previous);
        }
    }
}
}   // namespace f4m_141c43fe0
