// src/f4staging/f4blk_141780000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <stdint.h>

// @f4 0x141789020
namespace f4m_141789020 {
class IForwarder
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Forward(void* a0, void* a1, void* a2, void* a3, void* a4, void* a5, void* a6, int a7);
};

void FUN_141789020(void* pThis, void* a0, void* a1, void* a2, void* a3, void* a4, void* a5, void* a6, int a7)
{
    ((IForwarder*)pThis)->Forward(a0, a1, a2, a3, a4, a5, a6, a7);
}
}   // namespace f4m_141789020

// @f4 0x141789030
namespace f4m_141789030 {
struct hkCommand
{
    uint16_t m_sizePaddedTo16;
    uint8_t m_filterBits;
    uint8_t m_primaryType;
    uint16_t m_secondaryType;
};

struct hknpEvent : hkCommand
{
};

struct hknpBodyId
{
    uint32_t m_value;
};

struct hknpBinaryBodyEvent : hknpEvent
{
    hknpBodyId m_bodyIds[2];
};

struct hknpTriggerEvent : hknpBinaryBodyEvent
{
    uint8_t m_source;
    uint8_t m_status;
    uint32_t m_shapeKeys[2];
};

hknpTriggerEvent* FUN_141789030(hknpTriggerEvent* s, hknpBodyId idA, hknpBodyId idB, uint8_t source, uint8_t status)
{
    s->m_filterBits = 0;
    s->m_primaryType = 3;
    s->m_secondaryType = 0;
    (&s->m_sizePaddedTo16)[0] = 0x20;
    (&s->m_bodyIds[0])[0] = idA;
    s->m_bodyIds[1] = idB;
    s->m_source = source;
    (&s->m_status)[0] = status;
    (&s->m_shapeKeys[0])[0] = (uint32_t)-1;
    (&s->m_shapeKeys[1])[0] = (uint32_t)-1;
    return s;
}
}   // namespace f4m_141789030

// @f4 0x141789060
namespace f4m_141789060 {
// src: PC_PDB_2019 0x141789060
class hknpTriggerCollisionCache {
public:
    unsigned char getState() const;
};

unsigned char hknpTriggerCollisionCache::getState() const
{
    return *reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 0xa);
}
}   // namespace f4m_141789060

// @f4 0x141789070
namespace f4m_141789070 {
// src: PC_PDB_2019 0x141789070  hknpTriggerCollisionCache::setState
struct hknpTriggerCollisionCache
{
    uint8_t pad0[0xa];        // 0x00
    uint8_t state;            // 0x0a
    void setState(unsigned char state);
};

void hknpTriggerCollisionCache::setState(unsigned char state)
{
    this->state = state;
}
}   // namespace f4m_141789070

// @f4 0x141789080
namespace f4m_141789080 {
struct CommandTarget_141789080
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* command);
};

struct Object_141789080
{
    uint16_t type;       
    uint16_t unk02;      
    uint16_t unk04;      
    uint16_t unk06;      
    uint32_t value;      
};

struct Context_141789080
{
    void* unk000;   
    void* unk008;   
    void* unk010;   
    void* unk018;   
    void* unk020;   
    void* unk028;   
    void* unk030;   
    void* unk038;   
    void* unk040;   
    void* unk048;   
    void* unk050;   
    void* unk058;   
    void* unk060;   
    void* unk068;   
    void* unk070;   
    void* unk078;   
    void* unk080;   
    void* unk088;   
    void* unk090;   
    void* unk098;   
    void* unk0a0;   
    void* unk0a8;   
    void* unk0b0;   
    void* unk0b8;   
    void* unk0c0;   
    void* unk0c8;   
    void* unk0d0;   
    void* unk0d8;   
    void* unk0e0;   
    void* unk0e8;   
    void* unk0f0;   
    void* unk0f8;   
    void* unk100;   
    void* unk108;   
    void* unk110;   
    void* unk118;   
    void* unk120;   
    void* unk128;   
    void* unk130;   
    void* unk138;   
    void* unk140;   
    void* unk148;   
    void* unk150;   
    void* unk158;   
    void* unk160;   
    void* unk168;   
    void* unk170;   
    void* unk178;   
    void* unk180;   
    void* unk188;   
    void* unk190;   
    void* unk198;   
    void* unk1a0;   
    void* unk1a8;   
    void* unk1b0;   
    void* unk1b8;   
    void* unk1c0;   
    void* unk1c8;   
    void* unk1d0;   
    void* unk1d8;   
    void* unk1e0;   
    void* unk1e8;   
    void* unk1f0;   
    void* unk1f8;   
    void* unk200;   
    void* unk208;   
    void* unk210;   
    void* unk218;   
    void* unk220;   
    void* unk228;   
    void* unk230;   
    void* unk238;   
    void* unk240;   
    void* unk248;   
    void* unk250;   
    void* unk258;   
    void* unk260;   
    void* unk268;   
    void* unk270;   
    void* unk278;   
    void* unk280;   
    void* unk288;   
    void* unk290;   
    void* unk298;   
    void* unk2a0;   
    void* unk2a8;   
    void* unk2b0;   
    void* unk2b8;   
    void* unk2c0;   
    void* unk2c8;   
    void* unk2d0;   
    void* unk2d8;   
    void* unk2e0;   
    void* unk2e8;   
    void* unk2f0;   
    void* unk2f8;   
    void* unk300;   
    void* unk308;   
    void* unk310;   
    void* unk318;   
    void* unk320;   
    void* unk328;   
    void* unk330;   
    void* unk338;   
    void* unk340;   
    void* unk348;   
    void* unk350;   
    void* unk358;   
    void* unk360;   
    void* unk368;   
    void* unk370;   
    void* unk378;   
    void* unk380;   
    void* unk388;   
    void* unk390;   
    void* unk398;   
    CommandTarget_141789080* target;   
};

void FUN_141789080(void* unused, Context_141789080* context, uint32_t* valuePtr)
{
    CommandTarget_141789080* target = context->target;
    Object_141789080 command;
    command.unk02 = 0x0300;
    command.unk04 = 0x0015;
    command.type = 0x10;
    command.value = *valuePtr;
    target->unk20(&command);
}
}   // namespace f4m_141789080

// @f4 0x141789ce0
namespace f4m_141789ce0 {
// src: Havok SDK (hknpBodyId: HK_DECLARE_HANDLE over a 32-bit serial and index; 0 is the world body)
struct hknpBodyId
{
	hkUint32 m_serialAndIndex;
	hkUint32 value() const { return m_serialAndIndex; }
};

// src: Havok SDK hkpConstraintAtom.h (the atoms the shift touches)
struct hkpConstraintAtom
{
	hkUint16 m_type;
};

struct __declspec(align(16)) hkpSetLocalTranslationsConstraintAtom : public hkpConstraintAtom
{
	hkVector4f m_translationA;   // 10
	hkVector4f m_translationB;   // 20
};

struct __declspec(align(16)) hkpSetLocalTransformsConstraintAtom : public hkpConstraintAtom
{
	hkTransformf m_transformA;   // 10
	hkTransformf m_transformB;   // 50
};

// src: Havok SDK hkpConstraintData.h
class hkpConstraintData : public hkReferencedObject
{
public:
	enum ConstraintType
	{
		CONSTRAINT_TYPE_BALLANDSOCKET = 0,
		CONSTRAINT_TYPE_HINGE = 1,
		CONSTRAINT_TYPE_LIMITEDHINGE = 2,
		CONSTRAINT_TYPE_POINTTOPATH = 3,
		CONSTRAINT_TYPE_PRISMATIC = 6,
		CONSTRAINT_TYPE_RAGDOLL = 7,
		CONSTRAINT_TYPE_STIFFSPRING = 8,
		CONSTRAINT_TYPE_WHEEL = 9,
		CONSTRAINT_TYPE_GENERIC = 10,
		CONSTRAINT_TYPE_CONTACT = 11,
		CONSTRAINT_TYPE_BREAKABLE = 12,
		CONSTRAINT_TYPE_MALLEABLE = 13,
		CONSTRAINT_TYPE_POINTTOPLANE = 14,
		CONSTRAINT_TYPE_PULLEY = 15,
		CONSTRAINT_TYPE_ROTATIONAL = 16,
		CONSTRAINT_TYPE_HINGE_LIMITS = 18,
		CONSTRAINT_TYPE_RAGDOLL_LIMITS = 19,
		CONSTRAINT_TYPE_CUSTOM = 20,
		CONSTRAINT_TYPE_RACK_AND_PINION = 21,
		CONSTRAINT_TYPE_COG_WHEEL = 22,
		CONSTRAINT_TYPE_FIXED = 23,
	};

	virtual int getType() const = 0;   // 20
	virtual void vf28();
	virtual void vf30();
	virtual void vf38();
	virtual void vf40();
	virtual void vf48();
	virtual void vf50();
	virtual void vf58();
	virtual void vf60();
	virtual void vf68();
	virtual void vf70();
	virtual void vf78();
	virtual void vf80();
	virtual void vf88();
	virtual void vf90();
	virtual void vf98();
	virtual void vfa0();
	virtual void vfa8();
	virtual void vfb0();
	virtual void vfb8();
	virtual void vfc0();

	hkUlong m_userData;   // 10
};

// src: Havok SDK hkpWrappedConstraintData.h (base of the breakable and malleable wrappers)
class hkpWrappedConstraintData : public hkpConstraintData
{
public:
	virtual hkpConstraintData* getWrappedConstraintData();   // c8

	hkpConstraintData* m_constraintData;
};

class hkpBallAndSocketConstraintData : public hkpConstraintData
{
public:
	struct Atoms
	{
		hkpSetLocalTranslationsConstraintAtom m_pivots;
	};
	__declspec(align(16)) Atoms m_atoms;   // 20
};

class hkpHingeConstraintData : public hkpConstraintData
{
public:
	struct Atoms
	{
		hkpSetLocalTransformsConstraintAtom m_transforms;
	};
	__declspec(align(16)) Atoms m_atoms;   // 20
};

class hkpStiffSpringConstraintData : public hkpConstraintData
{
public:
	struct Atoms
	{
		hkpSetLocalTranslationsConstraintAtom m_pivots;
	};
	__declspec(align(16)) Atoms m_atoms;   // 20
};

class hkpLimitedHingeConstraintData : public hkpConstraintData
{
public:
	struct Atoms
	{
		hkpSetLocalTransformsConstraintAtom m_transforms;
	};
	__declspec(align(16)) Atoms m_atoms;   // 20
};

class hkpPrismaticConstraintData : public hkpConstraintData
{
public:
	struct Atoms
	{
		hkpSetLocalTransformsConstraintAtom m_transforms;
	};
	__declspec(align(16)) Atoms m_atoms;   // 20
};

class hkpRagdollConstraintData : public hkpConstraintData
{
public:
	struct Atoms
	{
		hkpSetLocalTransformsConstraintAtom m_transforms;
	};
	__declspec(align(16)) Atoms m_atoms;   // 20
};

class hkpPointToPlaneConstraintData : public hkpConstraintData
{
public:
	struct Atoms
	{
		hkpSetLocalTransformsConstraintAtom m_transforms;
	};
	__declspec(align(16)) Atoms m_atoms;   // 20
};

class hkpRackAndPinionConstraintData : public hkpConstraintData
{
public:
	struct Atoms
	{
		hkpSetLocalTransformsConstraintAtom m_transforms;
	};
	__declspec(align(16)) Atoms m_atoms;   // 20
};

class hkpCogWheelConstraintData : public hkpConstraintData
{
public:
	struct Atoms
	{
		hkpSetLocalTransformsConstraintAtom m_transforms;
	};
	__declspec(align(16)) Atoms m_atoms;   // 20
};

class hkpFixedConstraintData : public hkpConstraintData
{
public:
	struct Atoms
	{
		hkpSetLocalTransformsConstraintAtom m_transforms;
	};
	__declspec(align(16)) Atoms m_atoms;   // 20
};

class hkpBreakableConstraintData : public hkpWrappedConstraintData
{
};

class hkpMalleableConstraintData : public hkpWrappedConstraintData
{
};

// src: PC_PDB_2019 0x141789ce0
void FUN_141789ce0(hkpConstraintData* ctData, hkVector4fParameter offset, const hknpBodyId& bodyA, const hknpBodyId& bodyB)
{
	bool bWrapped;
	do
	{
		bWrapped = false;
		switch (ctData->getType())
		{
		case hkpConstraintData::CONSTRAINT_TYPE_BALLANDSOCKET:
		{
			hkpBallAndSocketConstraintData* data = static_cast<hkpBallAndSocketConstraintData*>(ctData);
			if (bodyA.value() == 0)
				data->m_atoms.m_pivots.m_translationA.add(offset);
			if (bodyB.value() == 0)
				data->m_atoms.m_pivots.m_translationB.setAdd(data->m_atoms.m_pivots.m_translationB, offset);
			break;
		}
		case hkpConstraintData::CONSTRAINT_TYPE_STIFFSPRING:
		{
			hkpStiffSpringConstraintData* data = static_cast<hkpStiffSpringConstraintData*>(ctData);
			if (bodyA.value() == 0)
				data->m_atoms.m_pivots.m_translationA.add(offset);
			if (bodyB.value() == 0)
				data->m_atoms.m_pivots.m_translationB.setAdd(data->m_atoms.m_pivots.m_translationB, offset);
			break;
		}
		case hkpConstraintData::CONSTRAINT_TYPE_HINGE:
		{
			hkpHingeConstraintData* data = static_cast<hkpHingeConstraintData*>(ctData);
			if (bodyA.value() == 0)
				data->m_atoms.m_transforms.m_transformA.getTranslation().add(offset);
			if (bodyB.value() == 0)
				data->m_atoms.m_transforms.m_transformB.getTranslation().add(offset);
			break;
		}
		case hkpConstraintData::CONSTRAINT_TYPE_LIMITEDHINGE:
		{
			hkpLimitedHingeConstraintData* data = static_cast<hkpLimitedHingeConstraintData*>(ctData);
			if (bodyA.value() == 0)
				data->m_atoms.m_transforms.m_transformA.getTranslation().add(offset);
			if (bodyB.value() == 0)
				data->m_atoms.m_transforms.m_transformB.getTranslation().add(offset);
			break;
		}
		case hkpConstraintData::CONSTRAINT_TYPE_PRISMATIC:
		{
			hkpPrismaticConstraintData* data = static_cast<hkpPrismaticConstraintData*>(ctData);
			if (bodyA.value() == 0)
				data->m_atoms.m_transforms.m_transformA.getTranslation().add(offset);
			if (bodyB.value() == 0)
				data->m_atoms.m_transforms.m_transformB.getTranslation().add(offset);
			break;
		}
		case hkpConstraintData::CONSTRAINT_TYPE_RAGDOLL:
		{
			hkpRagdollConstraintData* data = static_cast<hkpRagdollConstraintData*>(ctData);
			if (bodyA.value() == 0)
				data->m_atoms.m_transforms.m_transformA.getTranslation().add(offset);
			if (bodyB.value() == 0)
				data->m_atoms.m_transforms.m_transformB.getTranslation().add(offset);
			break;
		}
		case hkpConstraintData::CONSTRAINT_TYPE_POINTTOPLANE:
		{
			hkpPointToPlaneConstraintData* data = static_cast<hkpPointToPlaneConstraintData*>(ctData);
			if (bodyA.value() == 0)
				data->m_atoms.m_transforms.m_transformA.getTranslation().add(offset);
			if (bodyB.value() == 0)
				data->m_atoms.m_transforms.m_transformB.getTranslation().add(offset);
			break;
		}
		case hkpConstraintData::CONSTRAINT_TYPE_RACK_AND_PINION:
		{
			hkpRackAndPinionConstraintData* data = static_cast<hkpRackAndPinionConstraintData*>(ctData);
			if (bodyA.value() == 0)
				data->m_atoms.m_transforms.m_transformA.getTranslation().add(offset);
			if (bodyB.value() == 0)
				data->m_atoms.m_transforms.m_transformB.getTranslation().add(offset);
			break;
		}
		case hkpConstraintData::CONSTRAINT_TYPE_COG_WHEEL:
		{
			hkpCogWheelConstraintData* data = static_cast<hkpCogWheelConstraintData*>(ctData);
			if (bodyA.value() == 0)
				data->m_atoms.m_transforms.m_transformA.getTranslation().add(offset);
			if (bodyB.value() == 0)
				data->m_atoms.m_transforms.m_transformB.getTranslation().add(offset);
			break;
		}
		case hkpConstraintData::CONSTRAINT_TYPE_FIXED:
		{
			hkpFixedConstraintData* data = static_cast<hkpFixedConstraintData*>(ctData);
			if (bodyA.value() == 0)
				data->m_atoms.m_transforms.m_transformA.getTranslation().add(offset);
			if (bodyB.value() == 0)
				data->m_atoms.m_transforms.m_transformB.getTranslation().add(offset);
			break;
		}
		case hkpConstraintData::CONSTRAINT_TYPE_BREAKABLE:
		{
			hkpBreakableConstraintData* data = static_cast<hkpBreakableConstraintData*>(ctData);
			ctData = data->getWrappedConstraintData();
			bWrapped = true;
			break;
		}
		case hkpConstraintData::CONSTRAINT_TYPE_MALLEABLE:
		{
			hkpMalleableConstraintData* data = static_cast<hkpMalleableConstraintData*>(ctData);
			ctData = data->getWrappedConstraintData();
			bWrapped = true;
			break;
		}
		default:
			break;
		}
	} while (bWrapped);
}
}   // namespace f4m_141789ce0

// @f4 0x141789ea0
namespace f4m_141789ea0 {
struct ListNode_141789ea0;

struct ListNodeVtbl_141789ea0 {
    void* (*unk00)(ListNode_141789ea0* self, uint32_t flags);
    void* unk08;
    void (*unk10)(ListNode_141789ea0* self, void* a, void* b);
};

struct ListNode_141789ea0 {
    ListNodeVtbl_141789ea0* vtbl;
    union {
        uint64_t next;
        uint8_t nextFlags;
    };
};

void FUN_141789ea0(uint64_t* head, void* a, void* b)
{
    uint64_t* link = head;
    *head &= ~(uint64_t)2;
    *head |= 1;
    ListNode_141789ea0* node = (ListNode_141789ea0*)(*head & ~(uint64_t)3);
    while (node) {
        uint64_t next = node->next & ~(uint64_t)3;
        if (node->nextFlags & 3) {
            node->vtbl->unk00(node, 1);
            *link = (*link & 3) | next;
        } else {
            node->vtbl->unk10(node, a, b);
            if (node->nextFlags & 3) {
                node->vtbl->unk00(node, 1);
                *link = (*link & 3) | next;
            } else {
                link = &node->next;
            }
        }
        node = (ListNode_141789ea0*)next;
    }
    *head &= ~(uint64_t)3;
}
}   // namespace f4m_141789ea0

// @f4 0x141789f80
namespace f4m_141789f80 {
struct ListNode_141789f80;

struct ListNodeVtbl_141789f80 {
    void* (*unk00)(ListNode_141789f80* self, uint32_t flags);
    void* unk08;
    void (*unk10)(ListNode_141789f80* self, void* a, void* b);
};

struct ListNode_141789f80 {
    ListNodeVtbl_141789f80* vtbl;
    union {
        uint64_t next;
        uint8_t nextFlags;
    };
};

void FUN_141789f80(uint64_t* head, void* a, void* b)
{
    uint64_t* link = head;
    *head &= ~(uint64_t)2;
    *head |= 1;
    ListNode_141789f80* node = (ListNode_141789f80*)(*head & ~(uint64_t)3);
    while (node) {
        uint64_t next = node->next & ~(uint64_t)3;
        if (node->nextFlags & 3) {
            node->vtbl->unk00(node, 1);
            *link = (*link & 3) | next;
        } else {
            node->vtbl->unk10(node, a, b);
            if (node->nextFlags & 3) {
                node->vtbl->unk00(node, 1);
                *link = (*link & 3) | next;
            } else {
                link = &node->next;
            }
        }
        node = (ListNode_141789f80*)next;
    }
    *head &= ~(uint64_t)3;
}
}   // namespace f4m_141789f80
