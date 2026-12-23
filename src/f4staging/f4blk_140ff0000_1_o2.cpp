// src/f4staging/f4blk_140ff0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include "NiRefObject.h"
#include <string.h>

// @f4 0x140ff11c0
namespace f4m_140ff11c0 {
class MemoryManager;
class AimControllerOwner;
class CombatTrackTargetAimController;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern volatile long DAT_145c08e70;

void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void FUN_1408a00c0(AimControllerOwner* owner, CombatTrackTargetAimController* controller);

class NiRefObject {
public:
    NiRefObject(const NiRefObject&) : referenceCount(0)
    {
        _InterlockedIncrement(&DAT_145c08e70);
    }

    virtual ~NiRefObject();

private:
    uint32_t referenceCount;
};

class CombatAimController : public NiRefObject {
public:
    CombatAimController(const CombatAimController& other)
        : NiRefObject(other), owner(other.owner), unknown18(other.unknown18), unknown1c(other.unknown1c),
          unknown20(other.unknown20), unknown24(other.unknown24), unknown28(other.unknown28),
          unknown2c(other.unknown2c), unknown30(other.unknown30), unknown34(other.unknown34),
          unknown38(other.unknown38)
    {}

protected:
    AimControllerOwner* owner;

private:
    uint32_t unknown18;
    uint32_t unknown1c;
    uint32_t unknown20;
    uint32_t unknown24;
    uint32_t unknown28;
    uint32_t unknown2c;
    uint32_t unknown30;
    uint32_t unknown34;
    const void* unknown38;
};

class CombatTrackTargetAimController : public CombatAimController {
public:
    CombatTrackTargetAimController(const CombatTrackTargetAimController& other)
        : CombatAimController(other), unknown40(other.unknown40), unknown44(other.unknown44)
    {}

    virtual CombatTrackTargetAimController* Clone();

private:
    uint32_t unknown40;
    bool unknown44;
};

// src: RTTI (owning class); reasoned name from copying the controller and registering the result.
CombatTrackTargetAimController* CombatTrackTargetAimController::Clone()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    void* storage = FUN_141b0efd0(&DAT_1438cc980, sizeof(*this), 0, false);
    CombatTrackTargetAimController* clone = storage ? ::new (storage) CombatTrackTargetAimController(*this) : nullptr;
    if (clone->owner) {
        FUN_1408a00c0(clone->owner, clone);
    }
    return clone;
}
}   // namespace f4m_140ff11c0

// @f4 0x140ff12b0
namespace f4m_140ff12b0 {
// src: reasoned layout from these functions: the save buffer (data at +8, capacity at +0x10, size at +0x14)
struct AimControllerSaveBuffer {
    void* vtable;
    char* data;         // 08
    uint32_t capacity;  // 10
    uint32_t size;      // 14
};

void FUN_140d0a110(AimControllerSaveBuffer* buffer, uint32_t size);  // grows the buffer to at least the size

// src: reasoned name: appends one value to the buffer, growing it first when needed
template <class T>
inline void AimControllerWrite(AimControllerSaveBuffer* buffer, T value)
{
    uint32_t size = buffer->size + sizeof(T);
    if (size > buffer->capacity) {
        FUN_140d0a110(buffer, size);
    }
    *reinterpret_cast<T*>(buffer->data + buffer->size) = value;
    buffer->size = size;
}

// src: RTTI (.?AVCombatTrackTargetAimController@@, a CombatAimController); fields from this function
struct TrackTargetAimControllerSaveView {
    uint8_t unk00[0x40];
    float unk40;   // 40
    bool unk44;    // 44
};

void FUN_140ff0bd0(TrackTargetAimControllerSaveView* controller, AimControllerSaveBuffer* buffer);  // the base controller's save

// src: RTTI (slot 3 of CombatTrackTargetAimController's vtable); the function's name is not known. Saves the base
// controller, then its float at +0x40 and its flag at +0x44.
void FUN_140ff12b0(TrackTargetAimControllerSaveView* controller, AimControllerSaveBuffer* buffer)
{
    FUN_140ff0bd0(controller, buffer);
    AimControllerWrite(buffer, controller->unk40);
    AimControllerWrite(buffer, controller->unk44);
}
}   // namespace f4m_140ff12b0

// @f4 0x140ff1340
namespace f4m_140ff1340 {
struct Object;

struct Member40_Object
{
	char data[0x4];
};

struct Member44_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x40];
	Member40_Object k40;
	Member44_Object k44;
};

void FUN_140ff0d40();
void FUN_140d06e20(unsigned __int64, void*, unsigned int, unsigned int);

void FUN_140ff1340(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_140ff0d40();
	FUN_140d06e20(auiArg1, &apThis->k40, 4, 4);
	FUN_140d06e20(auiArg1, &apThis->k44, 1, 1);
}
}   // namespace f4m_140ff1340

// @f4 0x140ff1390
namespace f4m_140ff1390 {
extern uint32_t DAT_145ad727c;
extern const char DAT_142d592e0[];
extern uint32_t DAT_145ad7278;
uint32_t FUN_14108a550(const void* argument);

uint32_t FUN_140ff1390()
{
    if ((DAT_145ad727c & 1) == 0) {
        DAT_145ad727c |= 1;
        DAT_145ad7278 = FUN_14108a550(DAT_142d592e0);
    }
    return DAT_145ad7278;
}
}   // namespace f4m_140ff1390

// @f4 0x140ff13d0
namespace f4m_140ff13d0 {
class CombatController;

extern uint8_t DAT_142d59308[];
void FUN_140fef110(void* apThis, CombatController* apCombatController, uint32_t aePriority);

class CombatMeleeAimController {
public:
    uint64_t reserved0;
    uint64_t reserved1;
    uint64_t reserved2;
    uint64_t reserved3;
    uint64_t reserved4;
    uint64_t reserved5;
    uint32_t reserved6;
    uint32_t uiFlags;
    uint32_t reserved7;
    uint32_t reserved8;
    float fMaxDistance;
    uint8_t bFlag;
    uint8_t pad45[0x3];
    float fMinDistance;

    CombatMeleeAimController* FUN_140ff13d0(CombatController* apCombatController, uint32_t aePriority, float afMinDistance, float afMaxDistance);
};

CombatMeleeAimController* CombatMeleeAimController::FUN_140ff13d0(CombatController* apCombatController, uint32_t aePriority, float afMinDistance, float afMaxDistance)
{
    FUN_140fef110(this, apCombatController, aePriority);
    bFlag = 0;
    fMinDistance = afMinDistance;
    fMaxDistance = afMaxDistance;
    ((void**)this)[0] = DAT_142d59308;
    uiFlags |= 0x804u;
    return this;
}
}   // namespace f4m_140ff13d0

// @f4 0x140ff1640
namespace f4m_140ff1640 {
// src: modding community (BSHandleRefObject: reference count in the low 10 bits at +8, DeleteThis is vtable slot 1)
class MeleeHandleRefObject {
public:
    virtual ~MeleeHandleRefObject();
    virtual void DeleteThis();

    volatile long handleRefCount;  // 08
};

// src: modding community (TESObjectREFR: its BSHandleRefObject base at +0x20)
struct MeleeReference {
    uint8_t unk00[0x20];
    MeleeHandleRefObject handleRef;  // 20
};

// src: reasoned layout from FUN_1408aab30: the target (a held reference, then two plain pointers)
struct MeleeTarget {
    MeleeReference* held;      // 00 (holds a handle reference)
    MeleeReference* actor;     // 08
    MeleeReference* other;     // 10

    // src: modding community (the held reference released by hand)
    void Release() throw()
    {
        if (held) {
            MeleeHandleRefObject* ref = &held->handleRef;
            if ((_InterlockedDecrement(&ref->handleRefCount) & 0x3FF) == 0) {
                ref->DeleteThis();
            }
        }
    }
};

// src: reasoned layout from FUN_140898120: the 0x20-byte value it fills
struct MeleeTargetData {
    uint8_t unk00[0x20];
};

// src: RTTI (.?AVCombatMeleeAimController@@, a CombatAimController); slot 8 does the work
class CombatMeleeAimControllerView {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual bool v08(void* argument, void* actorData);
};

MeleeTargetData* FUN_140898120(CombatMeleeAimControllerView* controller, MeleeTargetData* data) throw();  // fills the target data; returns it
void FUN_1408aab30(MeleeTarget* target, MeleeTargetData* data) throw();                                     // builds the target from it

// src: RTTI (slot 9 of CombatMeleeAimController's vtable); the function's name is not known. Builds the current
// target and, when it has an actor, returns slot 8's answer for the actor's data at +0xD0; true otherwise.
bool FUN_140ff1640(CombatMeleeAimControllerView* controller, void* argument)
{
    MeleeTargetData data;
    MeleeTarget target;
    FUN_1408aab30(&target, FUN_140898120(controller, &data));
    bool result;
    if (target.actor) {
        result = controller->v08(argument, reinterpret_cast<char*>(target.actor) + 0xd0);
    } else {
        result = true;
    }
    target.Release();
    return result;
}
}   // namespace f4m_140ff1640

// @f4 0x140ff16d0
#pragma push_macro("hNull")
namespace f4m_140ff16d0 {
// src: PDB 1.10.155
class NiPoint3
{
public:
	float x;
	float y;
	float z;

	NiPoint3 &operator=(const NiPoint3 &arOther)
	{
		x = arOther.x;
		y = arOther.y;
		z = arOther.z;
		return *this;
	}
};

// src: PDB 1.10.155
class BSHandleRefObject : public NiRefObject
{
public:
	enum
	{
		kMask_RefCount = 0x3FF
	};

	void DecRefHandle()
	{
		if ((_InterlockedDecrement((long *)&m_uiRefCount) & kMask_RefCount) == 0)
			DeleteThis();
	}
};

// src: PDB 1.10.155
class TESObjectREFR
{
public:
	unsigned char unk00[0x20];
	BSHandleRefObject refObject;	// +20
};

// src: PDB 1.10.155
class Actor : public TESObjectREFR
{
public:
	void DecRefHandle()
	{
		refObject.DecRefHandle();
	}
};

// src: PDB 1.10.155
template <unsigned int INDEX_BITS, unsigned int FLAG_BITS>
class BSUntypedPointerHandle
{
public:
	unsigned int iBits;	// +00

	BSUntypedPointerHandle() : iBits(0)
	{
	}

	BSUntypedPointerHandle(const BSUntypedPointerHandle &arOther) : iBits(arOther.iBits)	// src: F4SE
	{
	}

	BSUntypedPointerHandle &operator=(const BSUntypedPointerHandle &arOther)	// src: F4SE
	{
		iBits = arOther.iBits;
		return *this;
	}
};

// src: PDB 1.10.155
template <class T, class HANDLE = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public BSUntypedPointerHandle<21, 5>
{
};

// src: PDB 1.10.155
template <class T>
class NiPointer
{
public:
	T *m_pObject;	// +00

	NiPointer() : m_pObject(NULL) {}
};

// src: PDB 1.10.155
class CombatHandlePtrProxy
{
public:
	Actor *pObject;			// +00
	BSPointerHandle<Actor> hObject;	// +08

	CombatHandlePtrProxy() : pObject(NULL)
	{
	}
};

// src: PDB 1.10.155
class CombatHandlePtr
{
public:
	NiPointer<Actor> spObject;	// +00
	Actor *pObject;			// +08
};

// src: PDB 1.10.155
class CombatController
{
public:
	unsigned char unk00[0x68];
	BSPointerHandle<Actor> hAttacker;	// +68
	unsigned char unk6C[0x178 - 0x6C];
	NiPointer<Actor> spCachedAttacker;	// +178
};

extern unsigned char DAT_1438cce04[];

// BSUntypedPointerHandle<21,5>::hNull  // src: PDB 1.10.155
#define hNull (*(const BSUntypedPointerHandle<21, 5> *)DAT_1438cce04)

// src: PDB 1.10.155
class CombatAimController
{
public:
	void *vtable;				// +00
	unsigned int m_uiRefCount;		// +08
	unsigned char unk0C[0x10 - 0x0C];	// +0C
	CombatController *pCombatController;	// +10

	CombatHandlePtrProxy GetAttacker() const
	{
		CombatHandlePtrProxy result;
		result.pObject = NULL;
		result.hObject.iBits = 0;
		if (pCombatController != NULL)
		{
			BSPointerHandle<Actor> hAttacker = pCombatController->hAttacker;
			result.pObject = pCombatController->spCachedAttacker.m_pObject;
			result.hObject.iBits = (result.pObject != NULL ? hNull : hAttacker).iBits;
		}
		return result;
	}
};

// src: PDB 1.10.155
class CombatMeleeAimController : public CombatAimController
{
public:
	unsigned char unk18[0x48 - 0x18];
	float fMinDistance;	// +48

	bool CheckAim(const NiPoint3 &arLocation, const NiPoint3 &arTargetLocation);
};

// src: PDB 1.10.155
class HandleManager
{
};

// src: PDB 1.10.155
template <class T, class HANDLE>
class BSPointerHandleManagerInterface
{
public:
	static bool GetSmartPointer(const BSPointerHandle<T> &ahHandle, NiPointer<T> &aspObject);
};

// src: PDB 1.10.155
class CombatUtilities
{
public:
	static bool CheckStraightPathNavmesh(TESObjectREFR *apObject, const NiPoint3 &arLocation, NiPoint3 &arTargetLocation, float afDistance);
};

// src: PC_PDB_2019 0x140ff16d0
bool CombatMeleeAimController::CheckAim(const NiPoint3 &arLocation, const NiPoint3 &arTargetLocation)
{
	bool bResult = true;
	Actor *pSmartObject = NULL;

	CombatController *pController = pCombatController;
	CombatHandlePtrProxy hProxy = pController != NULL ? GetAttacker() : CombatHandlePtrProxy();

	CombatHandlePtr spattacker;
	if (hProxy.hObject.iBits != 0)
	{
		BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hProxy.hObject, spattacker.spObject);
		pSmartObject = spattacker.spObject.m_pObject;
		spattacker.pObject = pSmartObject;
	}
	else
	{
		spattacker.pObject = hProxy.pObject;
	}

	if (spattacker.pObject != NULL)
	{
		NiPoint3 targetLocation;
		targetLocation = arTargetLocation;
		bResult = CombatUtilities::CheckStraightPathNavmesh(spattacker.pObject, arLocation, targetLocation, -1.0f);
	}
	if (pSmartObject != NULL)
		pSmartObject->DecRefHandle();
	return bResult;
}
}   // namespace f4m_140ff16d0
#pragma pop_macro("hNull")

// @f4 0x140ff17f0
namespace f4m_140ff17f0 {
struct Object;
struct Object2;

extern "C" void FUN_1408a00c0(void*, Object*);
extern "C" void* FUN_141b0efd0(void*, uint64_t, uint32_t, bool);
extern "C" void FUN_141b0f450(void*, void*);

extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980[];
extern "C" long DAT_145c08e70;
extern "C" unsigned char DAT_142c4cc38[];
extern "C" unsigned char DAT_142d591a8[];
extern "C" unsigned char DAT_142d59258[];
extern "C" unsigned char DAT_142d59308[];

struct Object
{
    void* m0;
    int m8;
    uint8_t padc[0x4];
    void* m10;
    int m18;
    int m1c;
    int m20;
    int m24;
    int m28;
    int m2c;
    int m30;
    int m34;
    void* m38;
    int m40;
    uint8_t m44;
    uint8_t pad45[0x3];
    int m48;
};

struct Object2
{
    uint8_t pad0[0x10];
    void* m10;
    int m18;
    int m1c;
    int m20;
    int m24;
    int m28;
    int m2c;
    int m30;
    int m34;
    void* m38;
    int m40;
    uint8_t m44;
    uint8_t pad45[0x3];
    int m48;
};

Object* FUN_140ff17f0(Object2* apArg1)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

    Object* clone = (Object*)FUN_141b0efd0(DAT_1438cc980, 0x50, 0, false);
    Object* result;

    if (clone != 0)
    {
        clone->m0 = DAT_142c4cc38;
        clone->m8 = 0;
        _InterlockedIncrement(&DAT_145c08e70);
        clone->m0 = DAT_142d591a8;
        clone->m10 = apArg1->m10;
        clone->m18 = apArg1->m18;
        clone->m1c = apArg1->m1c;
        clone->m20 = apArg1->m20;
        clone->m24 = apArg1->m24;
        clone->m28 = apArg1->m28;
        clone->m2c = apArg1->m2c;
        clone->m30 = apArg1->m30;
        clone->m34 = apArg1->m34;
        clone->m38 = apArg1->m38;
        clone->m0 = DAT_142d59258;
        clone->m40 = apArg1->m40;
        clone->m44 = apArg1->m44;
        clone->m0 = DAT_142d59308;
        clone->m48 = apArg1->m48;
        result = clone;
    }
    else
    {
        result = 0;
    }

    if (result->m10 != 0)
        FUN_1408a00c0(result->m10, result);

    return result;
}
}   // namespace f4m_140ff17f0

// @f4 0x140ff18f0
namespace f4m_140ff18f0 {
extern "C" void FUN_140ff12b0(void* self);
extern "C" void FUN_140d0a110(void* self, uint32_t count);

struct Cls_140ff18f0 {
    uint8_t unk00[0x48];
    float f48;
};

struct Buf_140ff18f0 {
    uint8_t unk00[8];
    void* data;
    uint32_t capacity;
    uint32_t size;
};

extern "C" void FUN_140ff18f0(Cls_140ff18f0* self, Buf_140ff18f0* buf)
{
    FUN_140ff12b0(self);
    float value = self->f48;
    uint32_t newSize = buf->size + 4;
    if (newSize > buf->capacity) {
        FUN_140d0a110(buf, newSize);
    }
    uint32_t index = buf->size;
    *reinterpret_cast<float*>(static_cast<uint8_t*>(buf->data) + index) = value;
    buf->size = newSize;
}
}   // namespace f4m_140ff18f0

// @f4 0x140ff1950
namespace f4m_140ff1950 {
struct Object;

struct Member40_Object
{
	char data[0x4];
};

struct Member44_Object
{
	char data[0x4];
};

struct Member48_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x40];
	Member40_Object k40;
	Member44_Object k44;
	Member48_Object k48;
};

void FUN_140ff0d40();
void FUN_140d06e20(unsigned __int64, void*, unsigned int, unsigned int);

void FUN_140ff1950(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_140ff0d40();
	FUN_140d06e20(auiArg1, &apThis->k40, 4, 4);
	FUN_140d06e20(auiArg1, &apThis->k44, 1, 1);
	FUN_140d06e20(auiArg1, &apThis->k48, 4, 4);
}
}   // namespace f4m_140ff1950

// @f4 0x140ff19c0
namespace f4m_140ff19c0 {
extern uint32_t DAT_145ad7284;
extern const char DAT_142d59390[];
extern uint32_t DAT_145ad7280;
uint32_t FUN_14108a550(const void* argument);

uint32_t FUN_140ff19c0()
{
    if ((DAT_145ad7284 & 1) == 0) {
        DAT_145ad7284 |= 1;
        DAT_145ad7280 = FUN_14108a550(DAT_142d59390);
    }
    return DAT_145ad7280;
}
}   // namespace f4m_140ff19c0

// @f4 0x140ff1f90
namespace f4m_140ff1f90 {
// Three-component float vector (NiPoint3 layout).
struct Point3
{
    float x;
    float y;
    float z;

    Point3() {}
    Point3(float px, float py, float pz) : x(px), y(py), z(pz) {}

    Point3& operator=(const Point3& other)
    {
        memcpy(this, &other, sizeof(Point3));
        return *this;
    }

    Point3 operator+(const Point3& other) const { return Point3(x + other.x, y + other.y, z + other.z); }
};

// A countdown: how long it runs and how much of that has passed.
struct Countdown
{
    void Start(float length)
    {
        duration = length;
        elapsed = 0;
    }

    float duration;
    uint32_t elapsed;
};

// Moving object: target position, timer and state flags; relativeTarget offsets targets by origin.
struct MovingObject
{
    uint8_t headerData[0x18];
    Point3 target;     // 0x18
    uint8_t pad24[0x10];
    uint32_t flags;    // 0x34

    bool IsRelative() const { return (flags >> 6) & 1; }
    Countdown countdown;  // 0x38
    uint8_t pad40[0x58];
    Point3 origin;     // 0x98
};

extern float DAT_145ac7a08;

// Stores the new target.
inline void SetTarget(MovingObject* object, const Point3& target)
{
    object->target = target;
}

// Sets the target (offset by the origin when relative), restarts the timer and marks the target pending.
void FUN_140ff1f90(MovingObject* object, const Point3* position)
{
    Point3 target = object->IsRelative() ? object->origin + *position : Point3(position->x, position->y, position->z);
    SetTarget(object, target);
    object->countdown.Start(DAT_145ac7a08);
    object->flags |= 1;
}
}   // namespace f4m_140ff1f90
