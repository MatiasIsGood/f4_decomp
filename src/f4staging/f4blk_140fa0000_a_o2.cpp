// src/f4staging/f4blk_140fa0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x140faa0b0
namespace f4m_140faa0b0 {
// Under the lock, stores a float value for the reference's handle in the value map.

struct ObjectRefHandle
{
	uint32_t handle;  // 00
};

struct HandleSource
{
	ObjectRefHandle* FUN_140411410(ObjectRefHandle* a_out) throw();  // the object's handle
};

struct HandleValueMap
{
	void FUN_140fb3b10(const ObjectRefHandle& a_handle, float a_value) throw();
};

struct LockedSpinLock : BSSpinLock
{
	void FUN_1400244d0(const char* a_name) throw();  // lock

	void Unlock()
	{
		uint32_t expected = lockCount;
		uint32_t desired = expected - 1;
		if (desired == 0) {
			owningThread = 0;
			_mm_mfence();
			_InterlockedCompareExchange((long*)&lockCount, desired, expected);
		} else {
			_InterlockedDecrement((long*)&lockCount);
		}
	}
};

// Holds a spin lock for the lifetime of the guard.
struct SpinLockGuard
{
	explicit SpinLockGuard(LockedSpinLock* a_lock) :
		lock(a_lock)
	{
		lock->FUN_1400244d0(0);
	}

	~SpinLockGuard()
	{
		if (lock)
			lock->Unlock();
	}

	LockedSpinLock* lock;
};

struct HandleValueTable
{
	void FUN_140faa0b0(HandleSource* a_source, float a_value);

	uint32_t unk00;          // 00
	LockedSpinLock lock;     // 04
	uint32_t unk0C;          // 0C
	uint64_t unk10;          // 10
	uint64_t unk18;          // 18
	uint64_t unk20;          // 20
	HandleValueMap values;   // 28
};

void HandleValueTable::FUN_140faa0b0(HandleSource* a_source, float a_value)
{
	SpinLockGuard guard(&lock);
	ObjectRefHandle handle;
	values.FUN_140fb3b10(*a_source->FUN_140411410(&handle), a_value);
}
}   // namespace f4m_140faa0b0

// @f4 0x140faa140
namespace f4m_140faa140 {
extern float DAT_145b5b6d0;
void FUN_140faa160(void*, float);

void FUN_140faa140(void* apArg1)
{
    FUN_140faa160(apArg1, DAT_145b5b6d0);
}
}   // namespace f4m_140faa140

// @f4 0x140faa620
namespace f4m_140faa620 {
struct Record_140faa620 {
    uint32_t first;
    uint32_t second;
};

struct Owner_140faa620 {
    uint8_t unk00[0x28];
    Record_140faa620* records;
};

uint32_t FUN_140d06dc0(void* stream);
void FUN_140fb6a30(Record_140faa620** array, uint32_t count);
void FUN_140009f10(void* stream, Record_140faa620* record);
void FUN_140d06e20(void* stream, void* destination, uint32_t size, uint32_t count);

void FUN_140faa620(Owner_140faa620* owner, void* stream)
{
    uint32_t count = FUN_140d06dc0(stream);
    FUN_140fb6a30(&owner->records, count);
    for (uint32_t i = 0; i < count; i++)
    {
        Record_140faa620* record = &owner->records[i];
        FUN_140009f10(stream, record);
        FUN_140d06e20(stream, &record->second, 4, 4);
    }
}
}   // namespace f4m_140faa620

// @f4 0x140faa6c0
namespace f4m_140faa6c0 {
struct HeapArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void Clear()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
    }
};

// FUN_140faa6c0: frees the array at offset 0x28.  src: reasoned name (placeholder kept)
void FUN_140faa6c0(char* self)
{
    ((HeapArray*)(self + 0x28))->Clear();
}
}   // namespace f4m_140faa6c0

// @f4 0x140faa7d0
namespace f4m_140faa7d0 {
// A hazard keeps a live handle target in the low bits of its reference count.
// src: PDB 1.10.155
struct Hazard {
    char pad[0x28];
    unsigned int m_uiRefCount;
};

// Null bit pattern shared by untyped pointer handles.
extern unsigned DAT_1438cce04;

// Builds a pointer handle for a live object.
// src: PDB 1.10.155 (BSPointerHandleManagerInterface<Hazard,HandleManager>::CreateHandle)
void FUN_140fb5cb0(unsigned int* outHandle, Hazard* hazard);

// Compares a stored handle against a hazard object.
// src: PDB 1.10.155 (operator==)
bool FUN_140faa7d0(unsigned int* aHandle, Hazard* apHazard)
{
    unsigned int iBits;

    if (apHazard != nullptr) {
        if ((apHazard->m_uiRefCount & 0x3FF) == 0)
            iBits = DAT_1438cce04;
        else
            FUN_140fb5cb0(&iBits, apHazard);
        if (iBits == *aHandle)
            goto equal;
    } else if (*aHandle == DAT_1438cce04) {
        goto equal;
    }
    return false;

equal:
    return true;
}
}   // namespace f4m_140faa7d0

// @f4 0x140faa830
namespace f4m_140faa830 {
struct Explosion
{
    void* vt0;
    uint8_t pad8[0x18];
    void* __restrict vt20;
    char pad28[0x8];
    void* __restrict vt30;
    void* vt38;
    void* vt40;
    void* vt48;
    void* vt50;
    void* vt58;
    uint8_t Collector[0x410];
    bool pad60[0xb0];
    void* hExplosionDBHandle;
    float fAge;
    float fAudioLifetime;
    float f3dLifetime;
    float fBuildTime;
    float fInnerRadius;
    float fOuterRadius;
    float fImageSpaceRadius;
    float fDamageMult;
    void* __restrict TargetListHead;
    void* TargetListTail;
    int8_t pad580[0x8];
    uint8_t SoundHandleA[0x28];
    void* spLight;
    uint32_t hOwner;
    uint32_t hExplodedRef;
    int32_t hCreatedRef;
    uint8_t pad59c[0x4];
    void* __restrict pCaster;
    void* spActorCause;
    uint8_t WeaponSource[0x10];
    int iFrameCount;
    uint8_t pad5c4[0xc];
    float ClosestPointX;
    float ClosestPointY;
    float ClosestPointZ;
    uint8_t pad5dc[0x4];
    float ClosestPointNormalX;
    float ClosestPointNormalY;
    float ClosestPointNormalZ;
    uint8_t pad5ec[0x4];
    float fCalculatedDamage;
    float fScale;
    uint32_t uiFlags;
};

extern void* DAT_142d54968[];
extern void* DAT_142d54fb8[];
extern void* DAT_142d54fd0[];
extern void* DAT_142d54fe8[];
extern void* DAT_142d55000[];
extern void* DAT_142d55018[];
extern void* DAT_142d550f0[];
extern void* DAT_142d55118[];
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

void FUN_1403eb590(void*) throw();
void FUN_141db4b90(void*);
void FUN_141b10d00(void*) throw();
void FUN_1402f7b50(void*, void*, void*);

Explosion* FUN_140faa830(Explosion* apExplosion)
{
    FUN_1403eb590(apExplosion);
    apExplosion->vt0 = (void*)DAT_142d54968;
    (&apExplosion->vt20)[0] = (void*)DAT_142d54fb8;
    apExplosion->vt30 = (void*)DAT_142d54fd0;
    apExplosion->vt38 = (void*)DAT_142d54fe8;
    apExplosion->vt40 = (void*)DAT_142d55000;
    (&apExplosion->vt48)[0] = (void*)DAT_142d55018;
    apExplosion->vt50 = (void*)DAT_142d550f0;
    (&apExplosion->vt58)[0] = (void*)DAT_142d55118;
    FUN_141db4b90(0x110 + (((((int8_t*)apExplosion)))));
    apExplosion->hExplosionDBHandle = 0;
    apExplosion->fAge = 0;
    apExplosion->f3dLifetime = 0;
    apExplosion->fAudioLifetime = 0;
    (&apExplosion->fInnerRadius)[0] = 0;
    (&apExplosion->fBuildTime)[0] = 0;
    apExplosion->fOuterRadius = 0;
    (&apExplosion->fImageSpaceRadius)[0] = 0;
    (&apExplosion->fDamageMult)[0] = 1.0f;
    apExplosion->TargetListHead = 0;
    (&apExplosion->TargetListTail)[0] = 0;
    *(uint32_t*)(0x558 + ((bool*)apExplosion)) = 0x80000000;
    FUN_141b10d00(0x580 + ((((((uint8_t*)apExplosion))))));
    apExplosion->spLight = 0;
    (&apExplosion->hOwner)[0] = 0;
    (&apExplosion->hCreatedRef)[0] = 0;
    (&apExplosion->hExplodedRef)[0] = 0;
    apExplosion->pCaster = 0;
    (&apExplosion->spActorCause)[0] = 0;
    FUN_1402f7b50(0x5b0 + (((char*)apExplosion)), (void*)0, (void*)0);
    apExplosion->iFrameCount = 0;
    (&apExplosion->ClosestPointX)[0] = DAT_145c08da0;
    apExplosion->ClosestPointY = DAT_145c08da4;
    apExplosion->ClosestPointZ = DAT_145c08da8;
    (&apExplosion->ClosestPointNormalX)[0] = DAT_145c08da0;
    apExplosion->ClosestPointNormalY = DAT_145c08da4;
    apExplosion->ClosestPointNormalZ = DAT_145c08da8;
    (&apExplosion->fCalculatedDamage)[0] = -1.0f;
    apExplosion->fScale = 1.0f;
    apExplosion->uiFlags = 0;
    return apExplosion;
}
}   // namespace f4m_140faa830
