// src/f4staging/f4blk_140fc0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSSimpleList.h"
#include "Setting.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x140fc4320
namespace f4m_140fc4320 {
// src: PC_PDB_2019 0x140fc4320

class NiAVObject;

class bhkNPCollisionObject
{
public:
	void** __vtbl;
	volatile long m_uiRefCount;
};

template <class T>
class NiPointer
{
public:
	T* m_pObject;
};

namespace bhkUtilFunctions
{
	bhkNPCollisionObject* FindFirstCollisionObject(NiAVObject* apObject);
}

class Projectile
{
public:
	virtual void InitHavok();

	char pad0[0x270 - 8];
};
static_assert(sizeof(Projectile) == 0x270, "Projectile size");

class MissileProjectile : public Projectile
{
public:
	char pad270[0x2B0 - 0x270];
	NiPointer<bhkNPCollisionObject> spModelCollision; // 0x2B0
	uint32_t eImpactResult;                             // 0x2B8
	bool bWaitingToInitialize3D;                        // 0x2BC
	bool bDeferProcessImpale;                           // 0x2BD
	char pad2BE[0x2C0 - 0x2BE];

protected:
	virtual void InitHavok();
};
static_assert(sizeof(MissileProjectile) == 0x2C0, "MissileProjectile size");

// src: PC_PDB_2019 0x140fc4320
void MissileProjectile::InitHavok()
{
	NiAVObject* pNode = ((NiAVObject* (*)(MissileProjectile*))(*(void***)this)[0x460 / 8])(this);
	if (pNode && !spModelCollision.m_pObject)
	{
		bhkNPCollisionObject* pCollision =
			bhkUtilFunctions::FindFirstCollisionObject(pNode);

		bhkNPCollisionObject* pOld = spModelCollision.m_pObject;
		if (pOld != pCollision)
		{
			if (pCollision)
				_InterlockedIncrement(&pCollision->m_uiRefCount);
			spModelCollision.m_pObject = pCollision;
			if (pOld)
			{
				if (!_InterlockedDecrement(&pOld->m_uiRefCount))
					((void (*)(bhkNPCollisionObject*))(*(void***)pOld)[1])(pOld);
			}
		}
	}

	Projectile::InitHavok();
}
}   // namespace f4m_140fc4320

// @f4 0x140fc4390
namespace f4m_140fc4390 {
void FUN_140fcbea0();

void FUN_140fc4390(void)
{
    FUN_140fcbea0();
    return;
}
}   // namespace f4m_140fc4390

// @f4 0x140fc43a0
namespace f4m_140fc43a0 {
class ArrowProjectile;

// src: RTTI (slot 226 of ArrowProjectile's vtable, shared with 1 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140fc43a0(ArrowProjectile* object)
{
}
}   // namespace f4m_140fc43a0

// @f4 0x140fc43b0
namespace f4m_140fc43b0 {
struct Object;

struct Object
{
	char pad00[0x120];
	unsigned int u120;
	char pad124[0x13c];
	unsigned __int64 u260;
	char pad268[0x50];
	unsigned int u2b8;
};



unsigned char FUN_140fc43b0(Object* apThis)
{
	if (apThis->u2b8 == 1)
	{
	unsigned __int64 v0 = apThis->u260 >> 0x26;
	if (!((unsigned char)(v0) & 1) || apThis->u120 >= 3)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_140fc43b0

// @f4 0x140fc43e0
namespace f4m_140fc43e0 {
struct Object;

struct Object
{
	char pad00[0x2b8];
	unsigned int u2b8;
};

unsigned char FUN_140fd0ca0();

unsigned char FUN_140fc43e0(Object* apThis)
{
	unsigned char r0 = FUN_140fd0ca0();
	if (!(unsigned char)r0)
	{
	if (apThis->u2b8 != 3)
	{
	return (unsigned char)r0;
	}
	}
	return 1;
}
}   // namespace f4m_140fc43e0

// @f4 0x140fc46c0
namespace f4m_140fc46c0 {
uint64_t FUN_140fc46c0(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x260);
    *reinterpret_cast<uint64_t*>(arg1 + 0x260) = ((value1 & 0xffffffffffffdfd4ULL) | 0x8040);
    return ((value1 & 0xffffffffffffdfd4ULL) | 0x8040);
}
}   // namespace f4m_140fc46c0

// @f4 0x140fc46f0
namespace f4m_140fc46f0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x270];
    unsigned char m270;
    uint8_t pad271[0x2f];
    float m2a0;
    float m2a4;
    float m2a8;
    uint8_t pad2ac[0xc];
    unsigned char m2b8;
};

struct Object2
{
    uint8_t pad0[0x8];
    void* m8;
    unsigned int m10;
    int m14;
};

struct Object3
{
    float m0;
    float m4;
    float m8;
};

extern "C" void FUN_140fcd580(void*, void*);
extern "C" void FUN_140d09f30(void*, void*, unsigned int, unsigned int);
extern "C" void FUN_140d0a110(void*, unsigned int);
extern "C" void FUN_140d09eb0(void*, void*, unsigned int, unsigned int, unsigned int);

void FUN_140fc46f0(Object* apArg1, Object2* apArg2)
{
    FUN_140fcd580(apArg1, apArg2);
    FUN_140d09f30(apArg2, &apArg1->m270, 0x30, 0);
    unsigned int newSize = apArg2->m14 + 0xc;
    float x = apArg1->m2a0;
    float y = apArg1->m2a4;
    float z = apArg1->m2a8;
    if (newSize > apArg2->m10)
    {
        FUN_140d0a110(apArg2, newSize);
    }
    unsigned int oldSize = apArg2->m14;
    Object3* dst = (Object3*)((uint8_t*)apArg2->m8 + oldSize);
    (&dst->m0)[0] = x;
    (&dst->m4)[0] = y;
    (&dst->m8)[0] = z;
    (&apArg2->m14)[0] = newSize;
    FUN_140d09eb0(apArg2, &apArg1->m2b8, 4, 4, 0);
}
}   // namespace f4m_140fc46f0

// @f4 0x140fc47c0
namespace f4m_140fc47c0 {
struct SaveStream;
struct Projectile;

struct ProjectileLoadState
{
    uint8_t stateBlock[48];
    float position[3];
    float velocity[3];
    uint32_t stateFlags;
};

void FUN_140fcdaa0(Projectile* projectile, SaveStream* stream);
void FUN_140d06e60(SaveStream* stream, void* destination, uint32_t size);
void FUN_140d06e20(SaveStream* stream, void* destination, uint32_t size, uint32_t alignment);

struct Projectile
{
    ProjectileLoadState& LoadState()
    {
        const size_t stateOffset = 0x270;
        return *reinterpret_cast<ProjectileLoadState*>(reinterpret_cast<char*>(this) + stateOffset);
    }

    void FUN_140fc47c0(SaveStream* stream);
};

void Projectile::FUN_140fc47c0(SaveStream* stream)
{
    FUN_140fcdaa0(this, stream);
    ProjectileLoadState& state = LoadState();
    FUN_140d06e60(stream, state.stateBlock, sizeof(state.stateBlock));
    FUN_140d06e20(stream, state.position, sizeof(state.position), sizeof(state.position[0]));
    FUN_140d06e20(stream, &state.stateFlags, sizeof(state.stateFlags), sizeof(state.stateFlags));
}
}   // namespace f4m_140fc47c0

// @f4 0x140fc4830
namespace f4m_140fc4830 {
void FUN_140fcdf10();

void FUN_140fc4830(void)
{
    FUN_140fcdf10();
    return;
}
}   // namespace f4m_140fc4830

// @f4 0x140fc4840
namespace f4m_140fc4840 {
// Finishes loading a missile from a save: the projectile's own part, then either continues once its 3D exists or
// marks it as waiting for its 3D.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class BGSLoadFormBuffer;
class NiAVObject;

// src: RTTI (Projectile); slots 0x10-0x458 are not used here and are named by their offsets.
class Projectile
{
public:
    virtual ~Projectile();
    virtual void unknownVirtual008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0A0();
    virtual void unknown0A8();
    virtual void unknown0B0();
    virtual void unknown0B8();
    virtual void unknown0C0();
    virtual void unknown0C8();
    virtual void unknown0D0();
    virtual void unknown0D8();
    virtual void unknown0E0();
    virtual void unknown0E8();
    virtual void unknown0F0();
    virtual void unknown0F8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1A0();
    virtual void unknown1A8();
    virtual void unknown1B0();
    virtual void unknown1B8();
    virtual void unknown1C0();
    virtual void unknown1C8();
    virtual void unknown1D0();
    virtual void unknown1D8();
    virtual void unknown1E0();
    virtual void unknown1E8();
    virtual void unknown1F0();
    virtual void unknown1F8();
    virtual void unknown200();
    virtual void unknown208();
    virtual void unknown210();
    virtual void unknown218();
    virtual void unknown220();
    virtual void unknown228();
    virtual void unknown230();
    virtual void unknown238();
    virtual void unknown240();
    virtual void unknown248();
    virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();
    virtual void unknown270();
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2A0();
    virtual void unknown2A8();
    virtual void unknown2B0();
    virtual void unknown2B8();
    virtual void unknown2C0();
    virtual void unknown2C8();
    virtual void unknown2D0();
    virtual void unknown2D8();
    virtual void unknown2E0();
    virtual void unknown2E8();
    virtual void unknown2F0();
    virtual void unknown2F8();
    virtual void unknown300();
    virtual void unknown308();
    virtual void unknown310();
    virtual void unknown318();
    virtual void unknown320();
    virtual void unknown328();
    virtual void unknown330();
    virtual void unknown338();
    virtual void unknown340();
    virtual void unknown348();
    virtual void unknown350();
    virtual void unknown358();
    virtual void unknown360();
    virtual void unknown368();
    virtual void unknown370();
    virtual void unknown378();
    virtual void unknown380();
    virtual void unknown388();
    virtual void unknown390();
    virtual void unknown398();
    virtual void unknown3A0();
    virtual void unknown3A8();
    virtual void unknown3B0();
    virtual void unknown3B8();
    virtual void unknown3C0();
    virtual void unknown3C8();
    virtual void unknown3D0();
    virtual void unknown3D8();
    virtual void unknown3E0();
    virtual void unknown3E8();
    virtual void unknown3F0();
    virtual void unknown3F8();
    virtual void unknown400();
    virtual void unknown408();
    virtual void unknown410();
    virtual void unknown418();
    virtual void unknown420();
    virtual void unknown428();
    virtual void unknown430();
    virtual void unknown438();
    virtual void unknown440();
    virtual void unknown448();
    virtual void unknown450();
    virtual void unknown458();
    virtual NiAVObject* Get3D() const;                   // src: CommonLibF4 TESObjectREFRs.h, slot 8C

    void FUN_140fcdf70(BGSLoadFormBuffer* buffer);       // Projectile::FinishLoadGame, the base class's own

    unsigned char unknown008[0x2B4];
    bool waitingToInitialize3D;                          // src: CommonLibF4 Projectiles.h
};

// src: RTTI (MissileProjectile)
class MissileProjectile : public Projectile
{
public:
    void FUN_140fc4840(BGSLoadFormBuffer* buffer);
    void FUN_140fc4a80();
};

void MissileProjectile::FUN_140fc4840(BGSLoadFormBuffer* buffer)
{
    Projectile::FUN_140fcdf70(buffer);
    if (Get3D())
        FUN_140fc4a80();
    else
        waitingToInitialize3D = true;
}
}   // namespace f4m_140fc4840

// @f4 0x140fc4880
namespace f4m_140fc4880 {
// src: PC_PDB_2019 0x140fc4880 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_1458d4f78[];
uint8_t* FUN_141c93980(uint8_t*, uint8_t*, bool, bool);
void FUN_140fce030(uint8_t*, uint8_t*);

void FUN_140fc4880(uint8_t* self, uint8_t* a1)
{
    uint64_t t0;
    uint64_t r1;
    uint64_t t2;
    uint64_t r3;
    uint8_t* t4;
    uint64_t t5;
    uint64_t r6;
    uint8_t* t7;
    uint8_t* r8;
    FUN_140fce030(self, a1);
    t0 = *(uint64_t*)(self);
    *(uint32_t*)(self + 0x2b8) = 0;
    r1 = ((uint64_t (*)(uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)t0 + 0x460))(self);
    if ((r1 != (uint64_t)0)) {
        t2 = *(uint64_t*)(self);
        r3 = ((uint64_t (*)(uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)t2 + 0x460))(self);
        t4 = *(uint8_t**)((uint8_t*)(uint8_t*)t2 + 0x460);
        t5 = *(uint64_t*)((uint8_t*)(uint8_t*)r3);
        r6 = ((uint64_t (*)(uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)t5 + 0x20))(r3);
        t7 = *(uint8_t**)((uint8_t*)(uint8_t*)t5 + 0x20);
        if ((r6 != (uint64_t)0)) {
            r8 = FUN_141c93980((uint8_t*)r6, DAT_1458d4f78, true, true);
            if (((uint64_t)r8 != (uint64_t)0)) {
                ((void (*)(uint64_t, uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)r6) + 0x1e8))(r6, r8);
                return;
            } else {
                return;
            }
        } else {
            return;
        }
    } else {
        return;
    }
}
}   // namespace f4m_140fc4880

// @f4 0x140fc4910
namespace f4m_140fc4910 {
// The object reached through the projectile's slot at +0xe0.  src: reasoned name
struct Node
{
    uint8_t  pad000[0xc0];
    uint32_t fieldc0;   // +0xc0
};

// Returns the object that holds the flags.  src: reasoned name
extern "C" Node* FUN_140fce280(void* self);

// Tests the flag at bit 13.  src: reasoned name
bool FUN_140fc4910(void* self)
{
    return ((FUN_140fce280(self)->fieldc0 & 0x2000) >> 13) ? true : false;
}
}   // namespace f4m_140fc4910

// @f4 0x140fc4a80
namespace f4m_140fc4a80 {
class BGSProjectile
{
public:
    uint64_t unk00[24];
    uint32_t flags; // 0xc0
};

class bhkNPCollisionObject;

struct BSHandleRefObject
{
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    volatile long refCount;

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
        {
            DeleteThis();
        }
    }
};

class TESObjectREFR
{
public:
    uint8_t unk00[0x1a];
    uint8_t formType; // 0x1a
    uint8_t pad1b[5];
    BSHandleRefObject handleRef; // 0x20
};

template <class T>
struct NiPointerHolder
{
    T* ptr;

    void Release()
    {
        ptr->handleRef.DecRefCount();
    }
};

struct ImpactData
{
    uint8_t unk00[0x20];
    uint32_t collideeHandle; // 0x20
};

struct GlobalState
{
    uint8_t unk00[0x360];
    uint32_t flags; // 0x360
};

extern GlobalState* DAT_145a73360;

bool FUN_14000ab60(uint32_t& handle, TESObjectREFR*& outRef);

class Projectile
{
public:
    BGSProjectile* GetProjectileBase() const;

    uint8_t unk00[0x110];
    ImpactData* impactsData; // 0x110
    uint32_t impactsCapacity; // 0x118
    uint32_t pad11c;
    uint32_t impactsSize; // 0x120
    uint8_t unk124[0x2b8 - 0x124];
};

class MissileProjectile : public Projectile
{
public:
    int32_t eImpactResult; // 0x2b8
    bool bWaitingToInitialize3D; // 0x2bc
    bool bDeferProcessImpale; // 0x2bd

protected:
    void MakeClutter(bhkNPCollisionObject* collision);
    void ProcessImpale();
    void ProcessStick();
    void Initialize3D();
};

// src: PC_PDB_2019 0x140fc4a80
void MissileProjectile::Initialize3D()
{
    BGSProjectile* base = GetProjectileBase();
    if ((static_cast<uint8_t>(base->flags >> 8) & 1) != 0 && impactsSize != 0)
    {
        if (eImpactResult == 3 || eImpactResult == 4)
        {
            TESObjectREFR* spcollidee = 0;
            FUN_14000ab60(impactsData->collideeHandle, spcollidee);
            NiPointerHolder<TESObjectREFR> collidee = { spcollidee };
            if (collidee.ptr)
            {
                TESObjectREFR* actor = (collidee.ptr->formType == 0x41) ? collidee.ptr : 0;
                if (actor)
                {
                    ProcessImpale();
                }
                collidee.Release();
            }
        }
    }

    if (eImpactResult == 4)
    {
        ProcessStick();
    }

    if (eImpactResult == 2 || eImpactResult == 4)
    {
        if (bWaitingToInitialize3D || (static_cast<uint8_t>(DAT_145a73360->flags >> 1) & 1) != 0)
        {
            MakeClutter(0);
        }
    }
}
}   // namespace f4m_140fc4a80
