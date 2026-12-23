// src/f4staging/f4blk_141c60000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <new>
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <stddef.h>
#include "MemoryManager.h"

// @f4 0x141c6d040
namespace f4m_141c6d040 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141c6cc60();

void FUN_141c6d040(void)
{
    FUN_141c6cc60();
    return;
}
}   // namespace f4m_141c6d040

// @f4 0x141c6d060
namespace f4m_141c6d060 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141c65250(void*, int);

void* FUN_141c6d060(void* apArg1, int apArg2)
{
    FUN_141c65250(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141c6d060

// @f4 0x141c6d0c0
namespace f4m_141c6d0c0 {
struct NiRTTI;
extern const NiRTTI DAT_145c0c018;

class NiPSysBoxEmitter {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysBoxEmitter::GetRTTI() const
{
    return &DAT_145c0c018;
}
}   // namespace f4m_141c6d0c0

// @f4 0x141c6d1d0
namespace f4m_141c6d1d0 {
uint64_t FUN_141c64e00();
class DispatchInterface141c6d1d0_2c {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual void ReservedSlot22() = 0;
    virtual void ReservedSlot23() = 0;
    virtual void ReservedSlot24() = 0;
    virtual void ReservedSlot25() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface141c6d1d0_56 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t FUN_141c6d1d0(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t callResult241 = FUN_141c64e00();
    const uint64_t value291 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    if (!(value291 == 0)) {
        const uint64_t value381 = *reinterpret_cast<const uint64_t*>(value291);
        const uint64_t callResult441 = reinterpret_cast<DispatchInterface141c6d1d0_2c*>(value291)->Invoke(arg3);
        const uint64_t value501 = *reinterpret_cast<const uint64_t*>(arg2 + 0x30);
        if (!(value501 == callResult441)) {
            if (!(callResult441 == 0)) {
                _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(callResult441)->value);
            }
            *reinterpret_cast<uint64_t*>(arg2 + 0x30) = callResult441;
            if (!(value501 == 0)) {
                const uint32_t atomicValue771 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value501)->value));
                if (!(atomicValue771 != 0)) {
                    const uint64_t value831 = *reinterpret_cast<const uint64_t*>(value501);
                    const uint64_t callResult861 = reinterpret_cast<DispatchInterface141c6d1d0_56*>(value501)->Invoke();
                    return callResult861;
                } else {
                    return callResult441;
                }
            } else {
                return callResult441;
            }
        } else {
            return callResult441;
        }
    } else {
        return callResult241;
    }
}
}   // namespace f4m_141c6d1d0

// @f4 0x141c6d240
namespace f4m_141c6d240 {
// NiPSysColliderManager::LoadBinary (vtable slot 27): loads the base modifier data, then reads
// the link id of the first collider.

struct NiPSysColliderManager;
struct NiStream;

void FUN_141c64e40(NiPSysColliderManager* self, NiStream* stream);
void FUN_141bb9fe0(NiStream* stream);

void FUN_141c6d240(NiPSysColliderManager* self, NiStream* stream)
{
	FUN_141c64e40(self, stream);
	FUN_141bb9fe0(stream);
}
}   // namespace f4m_141c6d240

// @f4 0x141c6d270
namespace f4m_141c6d270 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	void IncRefCount() { _InterlockedIncrement(&m_refCount); }

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	NiPointer& operator=(T* a_object)
	{
		T* old = m_object;
		if (old != a_object) {
			if (a_object) {
				a_object->IncRefCount();
			}
			m_object = a_object;
			if (old) {
				old->DecRefCount();
			}
		}
		return *this;
	}

	T* m_object;
};

struct LoadSource;

NiRefObject* FUN_141bba1a0(LoadSource* a_source);

class LoadedObject_141c6d270;

void FUN_141c64ee0(LoadedObject_141c6d270* a_object, LoadSource* a_source);

// Loads the first part through FUN_141c64ee0, then the object pointer at +0x30 from the source.
class LoadedObject_141c6d270
{
public:
	void FUN_141c6d270(LoadSource* a_source);

	void*                  unk00;     // 00
	void*                  unk08;     // 08
	void*                  unk10;     // 10
	void*                  unk18;     // 18
	void*                  unk20;     // 20
	void*                  unk28;     // 28
	NiPointer<NiRefObject> m_object;  // 30
};

void LoadedObject_141c6d270::FUN_141c6d270(LoadSource* a_source)
{
	FUN_141c64ee0(this, a_source);
	m_object = FUN_141bba1a0(a_source);
}
}   // namespace f4m_141c6d270

// @f4 0x141c6d2d0
namespace f4m_141c6d2d0 {
// An object reached through the owner's field at 0x30.  src: reasoned name
struct InnerObject {
    void** vtbl;  // 0x00
};

// The owner: its state up to the pointer to the inner object.  src: reasoned name
struct OwnerObject {
    unsigned char field00[0x30];  // 0x00
    InnerObject* inner;           // 0x30
};

extern "C" bool FUN_141c64f10(OwnerObject* self);

// Validates the owner and forwards the argument to the inner object.  src: reasoned name
bool FUN_141c6d2d0(OwnerObject* self, void* arg)
{
    if (!FUN_141c64f10(self))
        return false;
    InnerObject* inner = self->inner;
    if (inner) {
        typedef void (__fastcall* Method)(InnerObject*, void*);
        ((Method)inner->vtbl[0x1d])(inner, arg);
    }
    return true;
}
}   // namespace f4m_141c6d2d0

// @f4 0x141c6d320
namespace f4m_141c6d320 {
class Arg1;
struct Object;

class Arg1
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11(unsigned __int64);
};

struct Object
{
	char pad00[0x30];
	unsigned __int64 u30;
};

void FUN_141c64f60();

void FUN_141c6d320(Object* apThis, Arg1* apArg1)
{
	FUN_141c64f60();
	apArg1->V11(apThis->u30);
}
}   // namespace f4m_141c6d320

// @f4 0x141c6d360
namespace f4m_141c6d360 {
// NiPSysColliderManager::IsEqual (vtable slot 31): equal when the base
// modifier data matches and both collider chains are equal (or both empty).

struct NiObject
{
	virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
	virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
	virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
	virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
	virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
	virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
	virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
	virtual void v28(); virtual void v29(); virtual void v30();
	virtual bool IsEqual(NiObject* other);  // slot 31
};

struct NiPSysColliderManager
{
	char pad00[0x30];
	NiObject* colliders;  // +0x30
};

bool FUN_141c64ff0(NiPSysColliderManager* self, NiPSysColliderManager* other);

bool FUN_141c6d360(NiPSysColliderManager* self, NiPSysColliderManager* other)
{
	if (!FUN_141c64ff0(self, other))
		return false;
	if (self->colliders && !other->colliders || !self->colliders && other->colliders)
		return false;
	if (self->colliders && other->colliders && !self->colliders->IsEqual(other->colliders))
		return false;
	return true;
}
}   // namespace f4m_141c6d360

// @f4 0x141c6d3d0
namespace f4m_141c6d3d0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context
extern char DAT_1438cc980;
extern int DAT_1438cce00;

struct ScopedMemoryContext_141c6d3d0
{
    explicit ScopedMemoryContext_141c6d3d0(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_141c6d3d0() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

void FUN_141b0f450(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

// Stand-in for NiPSysCollider base (src: RTTI); its constructor is FUN_141c65180.
class NiPSysColliderManager_Base_FUN_141c65180
{
public:
    NiPSysColliderManager_Base_FUN_141c65180() throw();
    virtual ~NiPSysColliderManager_Base_FUN_141c65180();

    char pad08[0x30 - 0x8];
};

struct Ptr_141c6d3d0 { Ptr_141c6d3d0() throw() : p(0) {} void* p; };

// src: RTTI (class name)
class NiPSysColliderManager : public NiPSysColliderManager_Base_FUN_141c65180
{
public:
    NiPSysColliderManager() throw();
    virtual ~NiPSysColliderManager();

    Ptr_141c6d3d0 collider;     // 0x30
};

NiPSysColliderManager::NiPSysColliderManager() throw()
    : NiPSysColliderManager_Base_FUN_141c65180()
{
}

NiPSysColliderManager* FUN_141c6d3d0()
{
    ScopedMemoryContext_141c6d3d0 scope(0x3e);
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x38, 0, false);
    return memory ? new (memory) NiPSysColliderManager() : 0;
}
}   // namespace f4m_141c6d3d0

// @f4 0x141c6d490
namespace f4m_141c6d490 {
extern uint8_t DAT_142e28e88[];
uint64_t FUN_141b41d40(uint64_t);
void FUN_141c651d0(uint64_t, uint64_t, uint64_t);
void FUN_141b41e60(uint64_t);

uint64_t * FUN_141c6d490(uint64_t *argument1,uint64_t argument2,int64_t argument3)

{
  uint64_t value1;
  uint8_t auStackX_8 [8];
  
  value1 = FUN_141b41d40((uint64_t)(auStackX_8));
  FUN_141c651d0((uint64_t)(argument1),(uint64_t)(value1),(uint64_t)(5000));
  FUN_141b41e60((uint64_t)(auStackX_8));
  *argument1 = (uint64_t)DAT_142e28e88;
  argument1[6] = argument3;
  if (argument3 != 0) {
        _InterlockedIncrement((long *)((int *)(argument3 + 8)));
  }
  return argument1;
}
}   // namespace f4m_141c6d490

// @f4 0x141c6d4f0
namespace f4m_141c6d4f0 {
class NiAVObject;
class NiNode;
class NiStream;
class NiCloningProcess;
class NiColorA;
class NiPSysData;
class NiPSysModifier;
class NiPSysSpawnModifier;
struct NiRTTI;

class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* AsNode();
    virtual const NiNode* AsNode() const;
    virtual NiObject* AsSwitchNode();
    virtual NiObject* AsFadeNode();
    virtual NiObject* AsMultiBoundNode();
    virtual NiObject* AsGeometry();
    virtual NiObject* AsTriStrips();
    virtual NiObject* AsTriShape();
    virtual NiObject* AsDynamicTriShape();
    virtual NiObject* AsMeshLODTriShape();
    virtual NiObject* QueryType13();
    virtual NiObject* AsSubIndexTriShape();
    virtual NiObject* QueryType15();
    virtual NiObject* QueryType16();
    virtual NiObject* QueryType17();
    virtual NiObject* QueryType18();
    virtual NiObject* QueryType19();
    virtual NiObject* QueryType20();
    virtual NiObject* QueryType21();
    virtual NiObject* QueryType22();
    virtual NiObject* QueryType23();
    virtual NiObject* QueryType24();
    virtual NiObject* QueryType25();
    virtual NiObject* CreateClone(NiCloningProcess& cloning);
    virtual void LoadBinary(NiStream& stream);
    virtual void LinkObject(NiStream& stream);
    virtual bool RegisterStreamables(NiStream& stream);
    virtual void SaveBinary(NiStream& stream);
    virtual bool IsEqual(NiObject* other);
    virtual void ProcessClone(NiCloningProcess& cloning);
    virtual void PostLinkObject(NiStream& stream);
    virtual bool StreamCanSkip() const;
    virtual const NiRTTI* GetStreamableRTTI() const;
    virtual void* GetControllerManager();
    virtual void* GetStreamableBlock();
    virtual void LinkStreamableBlock(NiStream& stream);
    virtual void* GetGroup() const;
};

template <class T> class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

private:
    T* m_pObject;
};

class NiParticleInfo
{
public:
    NiPoint3 m_kVelocity;
    float m_fAge;
    float m_fLifeSpan;
    float m_fLastUpdate;
    unsigned short m_usGeneration;
    unsigned short m_usCode;
    short m_sSubtextureStep;
    unsigned short m_usSubtextureSteps;
};

class __declspec(align(16)) NiParticlesData : public NiObject
{
public:
    unsigned short GetActiveVertexCount() const { return m_usActive; }

private:
    unsigned char m_particleCounts[4];
    unsigned short m_usActive;
    unsigned char m_particleData[0x7a];
};

class NiPSysData : public NiParticlesData
{
public:
    NiParticleInfo* GetParticleInfo() const { return m_pkParticleInfo; }

private:
    NiParticleInfo* m_pkParticleInfo;
    float* m_pfRotationSpeeds;
    unsigned short m_usNumAddedParticles;
    unsigned short m_usAddedParticlesBase;
};

class NiParticles : public NiObject
{
    unsigned char m_particleGeometry[0x160];
};

class NiParticleSystem : public NiParticles
{
public:
    float GetLastTime() const { return m_fLastTime; }

private:
    struct ModifierList
    {
        struct Link;
        Link* head;
        Link* tail;
        unsigned int count;
    } m_kModifierList;

    float fLODEmitScale;
    float fLODLastEmitScale;
    float fLODSizeScale;
    float fEmitScale;
    float m_fLastTime;
};

class NiPSysModifier : public NiObject
{
public:
    virtual bool Update(float time, NiPSysData* data, NiPoint3* positions, NiPoint3* velocities,
                        NiColorA* colors) = 0;

protected:
    const char* m_kName;
    unsigned int m_uiOrder;
    NiParticleSystem* m_pkTarget;
    bool m_bActive;
};

class NiPSysCollider : public NiObject
{
public:
    virtual NiPSysCollider* Resolve(float lastTime, float& collisionTime, NiPSysData* data,
                                    unsigned short index, const NiPoint3& position) = 0;
    virtual void Update(float time, NiPSysData* data, unsigned short index, NiPoint3* positions,
                        NiPoint3* velocities, NiColorA* colors);
    virtual void SetResolveConstants() = 0;
};

class NiPSysColliderManager : public NiPSysModifier
{
public:
    virtual bool Update(float time, NiPSysData* data, NiPoint3* positions, NiPoint3* velocities,
                        NiColorA* colors);

private:
    NiPointer<NiPSysCollider> m_spColliders;
};

// src: PC_PDB_2019 0x141c6d4f0
bool NiPSysColliderManager::Update(float time, NiPSysData* data, NiPoint3* positions,
                                   NiPoint3* velocities, NiColorA* colors)
{
    if (m_spColliders && data->GetActiveVertexCount() > 0)
        m_spColliders->SetResolveConstants();

    for (unsigned short index = 0; index < data->GetActiveVertexCount(); ++index) {
        const float lastTime = m_pkTarget->GetLastTime();
        float collisionTime = time;
        NiPSysCollider* collider;
        if (m_spColliders &&
            (collider = m_spColliders->Resolve(lastTime, collisionTime, data, index, positions[index])))
            collider->Update(time, data, index, positions, velocities, colors);
        else
            collisionTime = lastTime;
        data->GetParticleInfo()[index].m_fLastUpdate = collisionTime;
    }
    return true;
}
}   // namespace f4m_141c6d4f0

// @f4 0x141c6d6c0
namespace f4m_141c6d6c0 {
uint64_t FUN_141c65080();
class DispatchInterface141c6d6c0_24 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual void ReservedSlot22() = 0;
    virtual void ReservedSlot23() = 0;
    virtual void ReservedSlot24() = 0;
    virtual void ReservedSlot25() = 0;
    virtual void ReservedSlot26() = 0;
    virtual void ReservedSlot27() = 0;
    virtual void ReservedSlot28() = 0;
    virtual void ReservedSlot29() = 0;
    virtual void ReservedSlot30() = 0;
    virtual void ReservedSlot31() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

uint64_t FUN_141c6d6c0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = FUN_141c65080();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    if (value2 == 0) {
        return callResult1;
    }
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface141c6d6c0_24*>(value2)->Invoke(arg2);
    return callResult2;
}
}   // namespace f4m_141c6d6c0

// @f4 0x141c6d700
namespace f4m_141c6d700 {
struct Object
{
	void** pVtable;
	char pad08[0x28];
	volatile unsigned __int64 uiValue;
};
extern void* DAT_142e28e88[];
void FUN_141c65180(Object* apThis);

Object* FUN_141c6d700(Object* apThis)
{
	FUN_141c65180(apThis);
	apThis->pVtable = DAT_142e28e88;
	apThis->uiValue = 0;
	return apThis;
}
}   // namespace f4m_141c6d700

// @f4 0x141c6d730
namespace f4m_141c6d730 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141c6d3d0();

void FUN_141c6d730(void)
{
    FUN_141c6d3d0();
    return;
}
}   // namespace f4m_141c6d730

// @f4 0x141c6d780
namespace f4m_141c6d780 {
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};
struct Object
{
	char pad00[0x30];
	NiRefObject* p30;
};
void FUN_141c65250(Object* apThis);

void FUN_141c6d780(Object* apThis)
{
	if (NiRefObject* p30 = apThis->p30)
	{
		if (_InterlockedDecrement(&p30->m_uiRefCount) == 0)
			p30->DeleteThis();
	}
	FUN_141c65250(apThis);
}
}   // namespace f4m_141c6d780

// @f4 0x141c6d7b0
namespace f4m_141c6d7b0 {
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
RefCell42a* FUN_141c6d7b0(RefCell42a* self, RefCounted42a* next)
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
}   // namespace f4m_141c6d7b0

// @f4 0x141c6d810
namespace f4m_141c6d810 {
// A reference-counted object whose vtable slot 1 releases it.
struct NiRefObject {
    virtual void Unused00();
    virtual void Unref();
    uint32_t refCount;
};

// Particle-system collider manager: one reference-counted collider at 0x30.
struct NiPSysColliderManager {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    NiRefObject* collider;

    NiPSysColliderManager* ScalarDeletingDestructor(unsigned int flags);
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141c65250(NiPSysColliderManager* self);
void FUN_141b0f450(void* heap, int* lock);
void FUN_141b0f2e0(void* heap, void* mem, bool aligned);

// Releases the held collider, runs the base destructor and frees the object when asked to.
// src: RTTI (NiPSysColliderManager) and its vtable slot 0: the flag-and-free shape of the deleting destructor.
NiPSysColliderManager* NiPSysColliderManager::ScalarDeletingDestructor(unsigned int flags)
{
    NiRefObject* heldCollider = collider;
    if (heldCollider) {
        if (_InterlockedDecrement((long*)&heldCollider->refCount) == 0)
            heldCollider->Unref();
    }
    FUN_141c65250(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_141c6d810

// @f4 0x141c6d8a0
namespace f4m_141c6d8a0 {
struct NiRTTI;
extern const NiRTTI DAT_145c0c030;

class NiPSysColliderManager {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* NiPSysColliderManager::GetRTTI() const
{
    return &DAT_145c0c030;
}
}   // namespace f4m_141c6d8a0

// @f4 0x141c6d8b0
namespace f4m_141c6d8b0 {
// FUN_141c6d8b0: drops one reference to the given object and lets it delete itself (virtual function 1) at zero.
// src: reasoned (name unknown)

class Inner_141c6d8b0 {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08

        volatile long refCount;  // 08
};

struct Object_141c6d8b0 {
    uint64_t unk00;  // 00

    void FUN_141c6d8b0(Inner_141c6d8b0* a_object);
};

void Object_141c6d8b0::FUN_141c6d8b0(Inner_141c6d8b0* a_object)
{
    if (a_object && _InterlockedDecrement(&a_object->refCount) == 0) {
        a_object->Unk01();
    }
}
}   // namespace f4m_141c6d8b0

// @f4 0x141c6d8d0
namespace f4m_141c6d8d0 {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    void* unk30;
};

void FUN_141c6d8d0(C* self, void* value)
{
    self->unk30 = value;
}
}   // namespace f4m_141c6d8d0

// @f4 0x141c6d8e0
namespace f4m_141c6d8e0 {
struct RefCounted
{
    virtual void unknown000();
    virtual void unknown008();
    long refCount;
};

struct Object
{
    uint8_t unknown000[0x38];
    RefCounted* refCounted;
};

void FUN_141c6d8e0(Object* object, RefCounted* source)
{
    RefCounted* previous = object->refCounted;
    if (previous != source)
    {
        if (source != NULL)
        {
            _InterlockedIncrement(&source->refCount);
        }
        object->refCounted = source;
        if (previous != NULL)
        {
            if (_InterlockedDecrement(&previous->refCount) == 0)
            {
                previous->unknown008();
            }
        }
    }
}
}   // namespace f4m_141c6d8e0

// @f4 0x141c6d910
namespace f4m_141c6d910 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

void FUN_141b0f450(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

struct ScopedMemoryContext_141c6d910
{
    explicit ScopedMemoryContext_141c6d910(uint32_t context) throw() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_141c6d910() throw() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

class NiCloningProcess;

// base class NiPSysModifier (ctor at 0x141c65180)
class NiPSysModifier_FUN_141c65180
{
public:
    NiPSysModifier_FUN_141c65180() throw();
    virtual ~NiPSysModifier_FUN_141c65180() throw();

    static void* operator new(size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return ((MemoryManager*)&DAT_1438cc980)->Allocate(size, 0, false);
    }

    char data08[0x30 - 0x8];
};

// src: RTTI
class NiPSysColorModifier : public NiPSysModifier_FUN_141c65180
{
public:
    NiPSysColorModifier() throw() : m_spColorData(0), m_fLoKeyTime(0), m_fHiKeyTime(0) {}
    virtual ~NiPSysColorModifier() throw();

    void CopyMembers(NiPSysColorModifier* pkDest, NiCloningProcess& kCloning) throw();
    NiPSysColorModifier* FUN_141c6d910(NiCloningProcess& kCloning);   // CreateClone

    void* m_spColorData;    // 0x30
    float m_fLoKeyTime;     // 0x38
    float m_fHiKeyTime;     // 0x3c
};

// src: PC_PDB_2019 0x141c6d910
NiPSysColorModifier* NiPSysColorModifier::FUN_141c6d910(NiCloningProcess& kCloning)
{
    ScopedMemoryContext_141c6d910 context(0x3e);
    NiPSysColorModifier* pkClone = new NiPSysColorModifier;
    CopyMembers(pkClone, kCloning);
    return pkClone;
}
}   // namespace f4m_141c6d910

// @f4 0x141c6d9f0
namespace f4m_141c6d9f0 {
class BSFixedString {
public:
    BSFixedString(const char* text) throw();
    ~BSFixedString() throw();
    const char* data;
};

class NiColorData {
public:
    virtual void Slot0();
    virtual void DeleteThis();
    uint32_t refCount;
    uint32_t field0c;
    uint32_t keyCount;
    uint32_t field14;
    uint8_t* keys;
    uint32_t field20;
    uint8_t keyStride;
};

class NiPSysModifier_FUN_141c651d0 {
public:
    NiPSysModifier_FUN_141c651d0(const BSFixedString& name, uint32_t order) throw();
    virtual void Slot0();
    void* field08;
    void* field10;
    void* field18;
    void* field20;
    void* field28;
};

class ColorDataPtr {
public:
    ColorDataPtr() : p(0) {}
    ColorDataPtr& operator=(NiColorData* data) {
        NiColorData* old = p;
        if (old != data) {
            if (data)
                _InterlockedIncrement((long*)&data->refCount);
            p = data;
            if (old) {
                uint32_t remaining = _InterlockedDecrement((long*)&old->refCount);
                if (remaining == 0)
                    old->DeleteThis();
            }
        }
        return *this;
    }
    NiColorData* p;
};

class NiPSysColorModifier : public NiPSysModifier_FUN_141c651d0 {
public:
    virtual void Slot0();
    ColorDataPtr colorData;
    uint32_t firstKey;
    uint32_t lastKey;
};

void FUN_141c64e00(NiPSysColorModifier* self, NiPSysColorModifier* clone);

void FUN_141c6d9f0(NiPSysColorModifier* self, NiPSysColorModifier* clone)
{
    FUN_141c64e00(self, clone);
    clone->colorData = self->colorData.p;
    clone->firstKey = 0;
    clone->lastKey = 0;
    NiColorData* c = clone->colorData.p;
    if (c) {
        uint32_t count = c->keyCount;
        uint8_t stride = c->keyStride;
        uint8_t* keys = c->keys;
        if (count) {
            clone->firstKey = *(uint32_t*)keys;
            clone->lastKey = *(uint32_t*)(keys + (count - 1) * stride);
        }
    }
}
}   // namespace f4m_141c6d9f0

// @f4 0x141c6da80
namespace f4m_141c6da80 {
// NiPSysColorModifier::LoadBinary (vtable slot 27): loads the base modifier data, then reads
// the link id of the color data.

struct NiPSysColorModifier;
struct NiStream;

void FUN_141c64e40(NiPSysColorModifier* self, NiStream* stream);
void FUN_141bb9fe0(NiStream* stream);

void FUN_141c6da80(NiPSysColorModifier* self, NiStream* stream)
{
	FUN_141c64e40(self, stream);
	FUN_141bb9fe0(stream);
}
}   // namespace f4m_141c6da80

// @f4 0x141c6dab0
namespace f4m_141c6dab0 {
struct RefObject_141c6dab0 {
    virtual void unk00();
    virtual void unk08();
    long refCount;                           
    uint32_t unk0c;                          
    uint32_t count;                          
    uint32_t unk14;                          
    uint8_t* data;                           
    uint32_t unk20;                          
    uint8_t stride;                          
};

struct Owner_141c6dab0 {
    uint64_t unk00;                          
    uint64_t unk08;                          
    uint64_t unk10;                          
    uint64_t unk18;                          
    uint64_t unk20;                          
    uint64_t unk28;                          
    RefObject_141c6dab0* object;             
    uint32_t first;                          
    uint32_t last;                           
};

void FUN_141c64ee0(Owner_141c6dab0* owner);
RefObject_141c6dab0* FUN_141bba1a0(void* arg);

void FUN_141c6dab0(Owner_141c6dab0* owner, void* arg)
{
    FUN_141c64ee0(owner);

    RefObject_141c6dab0* incoming = FUN_141bba1a0(arg);
    RefObject_141c6dab0* current = owner->object;
    if (current != incoming) {
        if (incoming != 0)
            _InterlockedIncrement(&incoming->refCount);
        owner->object = incoming;
        if (current != 0) {
            long count0 = _InterlockedDecrement(&current->refCount);
            if (count0 == 0)
                current->unk08();
        }
    }

    owner->first = 0;
    owner->last = 0;

    RefObject_141c6dab0* obj = owner->object;
    if (obj != 0) {
        uint32_t count = obj->count;
        uint8_t stride = obj->stride;
        uint8_t* data = obj->data;
        if (count != 0) {
            owner->first = *(uint32_t*)data;
            owner->last = *(uint32_t*)(data + (count - 1) * stride);
        }
    }
}
}   // namespace f4m_141c6dab0

// @f4 0x141c6db40
namespace f4m_141c6db40 {
class NiStream;

// Streamable object; RegisterStreamables is virtual slot 29.
class NiObject
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual bool RegisterStreamables(NiStream& stream);
};

// Particle-system colour modifier.  src: RTTI (owner class)
struct NiPSysColorModifier
{
    uint8_t baseData[0x30];
    NiObject* colorData;  // 0x30

    bool FUN_141c6db40(NiStream& stream);
};

bool FUN_141c64f10(NiPSysColorModifier* modifier, NiStream& stream);

// Registers the modifier and its colour data with the stream.
bool NiPSysColorModifier::FUN_141c6db40(NiStream& stream)
{
    if (!FUN_141c64f10(this, stream))
        return false;
    if (colorData)
        colorData->RegisterStreamables(stream);
    return true;
}
}   // namespace f4m_141c6db40

// @f4 0x141c6db90
namespace f4m_141c6db90 {
// Writes a particle color modifier: its base class's data, then a link to its color data.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;

// Gamebryo's base object: its virtual slots 00-1F after CommonLibF4 NiObject.h and NiRefObject.h.
class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
    virtual BSDynamicTriShape* IsDynamicTriShape();
    virtual BSSegmentedTriShape* IsSegmentedTriShape();
    virtual BSSubIndexTriShape* IsSubIndexTriShape();
    virtual NiGeometry* IsNiGeometry();
    virtual NiTriBasedGeom* IsNiTriBasedGeom();
    virtual NiTriShape* IsNiTriShape();
    virtual NiParticles* IsParticlesGeom();
    virtual NiParticleSystem* IsParticleSystem();
    virtual BSLines* IsLinesGeom();
    virtual NiLight* IsLight();
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject* IsBhkBlendCollisionObject();
    virtual bhkRigidBody* IsBhkRigidBody();
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess& cloneData);
    virtual void LoadBinary(NiStream& stream);
    virtual void LinkObject(NiStream& stream);
    virtual bool RegisterStreamables(NiStream& stream);
    virtual void SaveBinary(NiStream& stream);
    virtual bool IsEqual(NiObject* object);

    unsigned char unknown008[0x8];
};

// Gamebryo's binary stream (layout after CommonLibF4 NiBinaryStream.h).
class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual size_t DoWrite(const void* buffer, size_t bytes);   // src: CommonLibF4 NiBinaryStream.h, slot 06

    // Writes the bytes and advances the stream's position by what was written.
    void Write(const void* buffer, size_t bytes) { absoluteCurrentPos += DoWrite(buffer, bytes); }

    size_t absoluteCurrentPos;   // src: CommonLibF4 NiBinaryStream.h
};

class BSFixedString;

// Gamebryo's object stream: virtual slots 00-0B and the output stream after CommonLibF4 NiStream.h (overloads are
// declared in reverse, the order Visual C++ gives their slots).
class NiStream
{
public:
    virtual ~NiStream();
    virtual bool Load(const char* fileName);
    virtual bool Load(char* buffer, uint64_t bufferSize);
    virtual bool Load(NiBinaryStream* input);
    virtual bool Save(const char* fileName);
    virtual bool Save(char*& buffer, uint64_t& bufferSize);
    virtual bool Save(NiBinaryStream* output);
    virtual bool RegisterFixedString(const BSFixedString& string);
    virtual bool RegisterSaveObject(NiObject* object);
    virtual void ChangeObject(NiObject* newObject);
    virtual uint32_t GetLinkIDFromObject(const NiObject* object) const;
    virtual void SaveLinkID(const NiObject* object);

    unsigned char unknown008[0x398];
    NiBinaryStream* ostr;        // src: CommonLibF4 NiStream.h
};

// src: RTTI (NiPSysModifier)
class NiPSysModifier : public NiObject
{
public:
    void FUN_141c64f60(NiStream& stream);   // NiPSysModifier::SaveBinary, the base class's own
};

// src: RTTI (NiColorData)
class NiColorData : public NiObject
{
};

// src: RTTI (NiPSysColorModifier); the field as the NIF format names it (NifTools nif.xml).
class NiPSysColorModifier : public NiPSysModifier
{
public:
    void FUN_141c6db90(NiStream& stream);

    unsigned char unknown010[0x20];
    NiColorData* data;
};

void NiPSysColorModifier::FUN_141c6db90(NiStream& stream)
{
    NiPSysModifier::FUN_141c64f60(stream);
    stream.SaveLinkID(data);
}
}   // namespace f4m_141c6db90

// @f4 0x141c6dbd0
namespace f4m_141c6dbd0 {
// NiPSysColorModifier::IsEqual (vtable slot 31): equal when the base modifier
// data matches and the color data objects are equal.

struct NiColorData
{
	virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
	virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
	virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
	virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
	virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
	virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
	virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
	virtual void v28(); virtual void v29(); virtual void v30();
	virtual bool IsEqual(NiColorData* other);  // slot 31
};

struct NiPSysColorModifier
{
	char pad00[0x30];
	NiColorData* colorData;  // +0x30
};

bool FUN_141c64ff0(NiPSysColorModifier* self, NiPSysColorModifier* other);

bool FUN_141c6dbd0(NiPSysColorModifier* self, NiPSysColorModifier* other)
{
	if (!FUN_141c64ff0(self, other))
		return false;
	if (!self->colorData->IsEqual(other->colorData))
		return false;
	return true;
}
}   // namespace f4m_141c6dbd0

// @f4 0x141c6dcd0
namespace f4m_141c6dcd0 {
class BSFixedString {
public:
    BSFixedString(const char* text) throw();
    ~BSFixedString() throw();
    const char* data;
};

class NiColorData {
public:
    virtual void Slot0();
    virtual void DeleteThis();
    uint32_t refCount;
    uint32_t field0c;
    uint32_t keyCount;
    uint32_t field14;
    uint8_t* keys;
    uint32_t field20;
    uint8_t keyStride;
};

class NiPSysModifier_FUN_141c651d0 {
public:
    NiPSysModifier_FUN_141c651d0(const BSFixedString& name, uint32_t order) throw();
    virtual void Slot0();
    void* field08;
    void* field10;
    void* field18;
    void* field20;
    void* field28;
};

class ColorDataPtr {
public:
    ColorDataPtr() : p(0) {}
    ColorDataPtr& operator=(NiColorData* data) {
        NiColorData* old = p;
        if (old != data) {
            if (data)
                _InterlockedIncrement((long*)&data->refCount);
            p = data;
            if (old) {
                if (_InterlockedDecrement((long*)&old->refCount) == 0)
                    old->DeleteThis();
            }
        }
        return *this;
    }
    NiColorData* p;
};

class NiPSysColorModifier : public NiPSysModifier_FUN_141c651d0 {
public:
    NiPSysColorModifier(const char* name, NiColorData* data) throw();
    virtual void Slot0();
    ColorDataPtr colorData;
    uint32_t firstKey;
    uint32_t lastKey;
};

NiPSysColorModifier::NiPSysColorModifier(const char* name, NiColorData* data) throw()
    : NiPSysModifier_FUN_141c651d0(BSFixedString(name), 0xbb8)
{
    firstKey = 0;
    lastKey = 0;
    colorData = data;
    firstKey = 0;
    lastKey = 0;
    NiColorData* c = colorData.p;
    if (c) {
        uint32_t count = c->keyCount;
        uint8_t stride = c->keyStride;
        uint8_t* keys = c->keys;
        if (count) {
            firstKey = *(uint32_t*)keys;
            lastKey = *(uint32_t*)(keys + (count - 1) * stride);
        }
    }
}
}   // namespace f4m_141c6dcd0

// @f4 0x141c6dd90
namespace f4m_141c6dd90 {
class NiColorA
{
public:
	NiColorA() {}
	NiColorA(const NiColorA& a_rhs) : r(a_rhs.r), g(a_rhs.g), b(a_rhs.b), a(a_rhs.a) {}

	float r;
	float g;
	float b;
	float a;
};

class NiAnimationKey
{
public:
	enum KeyType
	{
		NOINTERP,
		LINKEY,
		BEZKEY,
		TCBKEY,
		EULERKEY,
		STEPKEY,
		NUMKEYTYPES
	};

	float m_fTime;  // 00
};

class NiColorKey : public NiAnimationKey
{
public:
	static NiColorA GenInterp(float fTime, NiColorKey* pkKeys, KeyType eType, unsigned int uiNumKeys, unsigned int& uiLastIdx, unsigned char ucSize);

	NiColorA m_Color;  // 04
};

struct NiParticleInfo
{
	NiPoint3       m_kVelocity;         // 00
	float          m_fAge;              // 0C
	float          m_fLifeSpan;         // 10
	float          m_fLastUpdate;       // 14
	unsigned short m_usGeneration;      // 18
	unsigned short m_usCode;            // 1A
	short          sSubTexFrame;        // 1C
	unsigned short sSubTexFrameCount;   // 1E
};

class NiObject : public NiRefObject
{
};

class NiColorData : public NiObject
{
public:
	unsigned int             m_uiNumKeys;  // 10
	NiColorKey*              m_pkKeys;     // 18
	NiAnimationKey::KeyType  m_eType;      // 20
	unsigned char            m_ucKeySize;  // 24
};

class NiBound
{
public:
	NiPoint3 m_kCenter;  // 00
	float    m_fRadius;  // 0C
};

class NiParticlesData : public NiObject
{
public:
	bool            m_bIsOldRotatingParticlesObject;  // 10
	unsigned short  m_usVertices;                     // 12
	unsigned short  m_usActive;                       // 14
	void*           unk18;                            // 18
	NiBound         m_kBound;                         // 20
	void*           m_pkRotations;                    // 30
	NiPoint3*       pPositions;                       // 38
	NiColorA*       pColors;                          // 40
	float*          m_pfRadii;                        // 48
	float*          m_pfSizes;                        // 50
	float*          m_pfRotationAngles;               // 58
	NiPoint3*       m_pkRotationAxes;                 // 60
	NiColorA*       m_pkSubTextureOffsets;            // 68
	unsigned char*  m_pucTextureIndices;              // 70
	unsigned int    m_uiSubTextureOffsetCount;        // 78
	float           fAspectRatio;                     // 7C
	float           fSpeedToAspectAspect2;            // 80
	float           fSpeedToAspectSpeed1;             // 84
	float           fSpeedToAspectSpeed2;             // 88
	unsigned short  usFlags;                          // 8C
};

class NiPSysData : public NiParticlesData
{
public:
	NiParticleInfo* m_pkParticleInfo;  // 90
};

class NiParticleSystem;

class NiPSysModifier : public NiObject
{
public:
	void*              m_kName;    // 10
	unsigned int       m_uiOrder;  // 18
	NiParticleSystem*  m_pkTarget; // 20
	bool               m_bActive;  // 28
};

class NiPSysColorModifier : public NiPSysModifier
{
public:
	virtual bool Update(float fTime, NiPSysData* pkData, NiPoint3* apPositions, NiPoint3* apUnused, NiColorA* apColors);

	NiColorData* m_spColorData;  // 30
	float        m_fLoKeyTime;   // 38
	float        m_fHiKeyTime;   // 3C
};

template <class T>
inline T NiMax(T a, T b)
{
	return (a > b) ? a : b;
}

template <class T>
inline T NiMin(T a, T b)
{
	return (a < b) ? a : b;
}

// src: PC_PDB_2019 0x141c6dd90
bool NiPSysColorModifier::Update(float fTime, NiPSysData* pkData, NiPoint3* apPositions, NiPoint3* apUnused, NiColorA* apColors)
{
	NiParticleInfo* pkInfo = pkData->m_pkParticleInfo;
	if (apColors) {
		unsigned short usActive = pkData->m_usActive;
		unsigned int uiLastIdx = 0;
		NiColorData* pkColorData = m_spColorData;
		unsigned int uiNumKeys = pkColorData->m_uiNumKeys;
		NiAnimationKey::KeyType eType = pkColorData->m_eType;
		unsigned char ucSize = pkColorData->m_ucKeySize;
		NiColorKey* pkKeys = pkColorData->m_pkKeys;
		for (unsigned short i = 0; i < usActive; ++i) {
			float fLoc = pkInfo->m_fAge / pkInfo->m_fLifeSpan;
			fLoc = NiMax(fLoc, m_fLoKeyTime);
			if (fLoc >= m_fHiKeyTime) {
				fLoc = m_fHiKeyTime;
			}
			uiLastIdx = 0;
			NiColorA kColor = NiColorKey::GenInterp(fLoc, pkKeys, eType, uiNumKeys, uiLastIdx, ucSize);
			apColors[i] = kColor;
			++pkInfo;
		}
	}
	return true;
}
}   // namespace f4m_141c6dd90

// @f4 0x141c6df20
namespace f4m_141c6df20 {
struct Object
{
	void** pVtable;
	char pad08[0x28];
	unsigned __int64 u30;
	unsigned __int64 u38;
};
extern void* DAT_142e29018[];
void FUN_141c65180(Object* apThis);

Object* FUN_141c6df20(Object* apThis)
{
	FUN_141c65180(apThis);
	apThis->pVtable = DAT_142e29018;
	apThis->u30 = 0;
	apThis->u38 = 0;
	return apThis;
}
}   // namespace f4m_141c6df20

// @f4 0x141c6df60
namespace f4m_141c6df60 {
// Same code as 0x14019c020 (matched). Original name unknown.
void FUN_141c6dc20();

void FUN_141c6df60(void)
{
    FUN_141c6dc20();
    return;
}
}   // namespace f4m_141c6df60

// @f4 0x141c6df80
namespace f4m_141c6df80 {
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};
struct Object
{
	char pad00[0x30];
	NiRefObject* p30;
};
void FUN_141c65250(Object* apThis);

void FUN_141c6df80(Object* apThis)
{
	if (NiRefObject* p30 = apThis->p30)
	{
		if (_InterlockedDecrement(&p30->m_uiRefCount) == 0)
			p30->DeleteThis();
	}
	FUN_141c65250(apThis);
}
}   // namespace f4m_141c6df80

// @f4 0x141c6dfb0
namespace f4m_141c6dfb0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};

struct Object
{
	char pad00[0x30];
	NiRefObject* p30;
};
void FUN_141c65250(Object* apThis);

Object* FUN_141c6dfb0(Object* apThis, unsigned int auiFlags)
{
	if (NiRefObject* p30 = apThis->p30)
	{
		if (_InterlockedDecrement(&p30->m_uiRefCount) == 0)
			p30->DeleteThis();
	}
	FUN_141c65250(apThis);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_141c6dfb0
