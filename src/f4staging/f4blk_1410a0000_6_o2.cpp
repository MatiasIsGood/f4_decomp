// src/f4staging/f4blk_1410a0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x1410a6030
namespace f4m_1410a6030 {
extern uint32_t DAT_145ad872c, DAT_145ad8728;
extern const char DAT_142d650d0[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatTargetSelectorFixed; caches the registered type ID.
uint32_t FUN_1410a6030() {
    if (!(DAT_145ad872c & 1)) {
        DAT_145ad872c |= 1;
        return DAT_145ad8728 = FUN_14108a550(DAT_142d650d0);
    }
    return DAT_145ad8728;
}
}   // namespace f4m_1410a6030

// @f4 0x1410a6070
namespace f4m_1410a6070 {
extern uint32_t DAT_145ad8724, DAT_145ad8720;
extern const char DAT_142d65058[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatTargetSelectorPreferred; caches the registered type ID.
uint32_t FUN_1410a6070() {
    if (!(DAT_145ad8724 & 1)) {
        DAT_145ad8724 |= 1;
        return DAT_145ad8720 = FUN_14108a550(DAT_142d65058);
    }
    return DAT_145ad8720;
}
}   // namespace f4m_1410a6070

// @f4 0x1410a60b0
namespace f4m_1410a60b0 {
extern uint32_t DAT_145ad8734, DAT_145ad8730;
extern const char DAT_142d65140[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatTargetSelectorRandom; caches the registered type ID.
uint32_t FUN_1410a60b0() {
    if (!(DAT_145ad8734 & 1)) {
        DAT_145ad8734 |= 1;
        return DAT_145ad8730 = FUN_14108a550(DAT_142d65140);
    }
    return DAT_145ad8730;
}
}   // namespace f4m_1410a60b0

// @f4 0x1410a60f0
namespace f4m_1410a60f0 {
extern uint32_t DAT_145ad871c, DAT_145ad8718;
extern const char DAT_142d64fd8[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatTargetSelectorStandard; caches the registered type ID.
uint32_t FUN_1410a60f0() {
    if (!(DAT_145ad871c & 1)) {
        DAT_145ad871c |= 1;
        return DAT_145ad8718 = FUN_14108a550(DAT_142d64fd8);
    }
    return DAT_145ad8718;
}
}   // namespace f4m_1410a60f0

// @f4 0x1410a6130
namespace f4m_1410a6130 {
struct Object;

struct Object
{
	char pad00[0x80];
	float f80;
};

void FUN_14102e5f0();

float FUN_1410a6130(Object* apThis)
{
	FUN_14102e5f0();
	return apThis->f80;
}
}   // namespace f4m_1410a6130

// @f4 0x1410a6150
namespace f4m_1410a6150 {
struct Object;

struct Object
{
	char pad00[0x90];
	float f90;
};

void FUN_14102e5f0();

float FUN_1410a6150(Object* apThis)
{
	FUN_14102e5f0();
	return apThis->f90;
}
}   // namespace f4m_1410a6150

// @f4 0x1410a6260
namespace f4m_1410a6260 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1410a6260(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1410a6260

// @f4 0x1410a62b0
namespace f4m_1410a62b0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1410a62b0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1410a62b0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1410a62b0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry1410a62b0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_1410a62b0(void* context, Entry1410a62b0** item)
{
    EntryManager1410a62b0* manager = DAT_1458cd0a0;
    Entry1410a62b0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1410a62b0

// @f4 0x1410a6400
namespace f4m_1410a6400 {
namespace CombatMathUtilities {
class GenericShape
{
public:
    GenericShape() : eType(0xFF) {}
    uint8_t pad0[2];
    uint8_t eType;
    uint8_t data[0xa0 - 3];
};
}

typedef bool (*ShapeCollideFn)(const CombatMathUtilities::GenericShape&, const CombatMathUtilities::GenericShape&);
extern ShapeCollideFn** DAT_145a5cf50;

class CombatThreat
{
public:
    bool CheckCollision(const CombatMathUtilities::GenericShape& arShape, float afStartTime, float afEndTime) const;
protected:
    bool CreateCollisionShape(float afStartTime, float afEndTime, CombatMathUtilities::GenericShape& arShape) const;
};

// src: PC_PDB_2019 0x1410a6400
bool CombatThreat::CheckCollision(const CombatMathUtilities::GenericShape& arShape, float afStartTime, float afEndTime) const
{
    CombatMathUtilities::GenericShape shape;
    if (CreateCollisionShape(afStartTime, afEndTime, shape))
        return DAT_145a5cf50[shape.eType][arShape.eType](shape, arShape);
    return false;
}
}   // namespace f4m_1410a6400

// @f4 0x1410a6460
namespace f4m_1410a6460 {
class Actor;

extern NiPoint3 DAT_145c08da0;
extern uint8_t DAT_145a5cfb8;

namespace CombatMathUtilities
{
    class Shape
    {
    public:
        uint16_t flags;
        uint8_t shapeType;
        uint8_t pad03;
    };

    class Capsule : public Shape
    {
    public:
        NiPoint3 pointA;
        NiPoint3 pointB;
        float radius;
        float height;

        Capsule()
        {
            flags = 0;
            shapeType = DAT_145a5cfb8;
            pad03 = 0;
            pointA = DAT_145c08da0;
            pointB = DAT_145c08da0;
            radius = 0.0f;
            height = 0.0f;
        }
    };

    class GenericShape : public Shape
    {
    public:
        uint8_t storage[0x9C];

        GenericShape()
        {
            shapeType = 0xFF;
        }
    };

    void CreateCapsule(Actor* apActor, NiPoint3 const& arLocation, Capsule& arCapsule, float afRadius);
}

typedef bool (*CollisionTestFn)(CombatMathUtilities::Shape const*, CombatMathUtilities::Shape const*);
extern CollisionTestFn** DAT_145a5cf50;

class CombatThreat
{
protected:
    bool CreateCollisionShape(float afStartTime, float afEndTime, CombatMathUtilities::GenericShape& arShape) const;

public:
    bool CheckCollision(Actor* apActor, NiPoint3 const& arLocation, float afStartTime, float afEndTime) const;
};

// src: PC_PDB_2019 0x1410a6460
bool CombatThreat::CheckCollision(Actor* apActor, NiPoint3 const& arLocation, float afStartTime, float afEndTime) const
{
    CombatMathUtilities::GenericShape threatShape;
    if (CreateCollisionShape(afStartTime, afEndTime, threatShape))
    {
        CombatMathUtilities::Capsule actorCapsule;
        CombatMathUtilities::CreateCapsule(apActor, arLocation, actorCapsule, 0.0f);
        return DAT_145a5cf50[threatShape.shapeType][actorCapsule.shapeType](&threatShape, &actorCapsule);
    }

    return false;
}
}   // namespace f4m_1410a6460

// @f4 0x1410a6950
namespace f4m_1410a6950 {
// src: checked FO4 Buffer serialization reference; target member offsets and typed member readers recovered from assembly.
struct Buffer{void FUN_140d06bc0(unsigned*);void FUN_140009f10(unsigned*);void FUN_140d06e20(void*,unsigned,unsigned);};struct Point{float x,y,z;};struct Scalar{unsigned value;void FUN_140e8f200(Buffer*);};struct Flags{unsigned value;void FUN_1408ab020(Buffer*);};
struct Object{void* unk0;void* unk8;unsigned field10,field14;Point field18,field24;unsigned field30,field34,field38,field3c,field40,field44;Scalar field48,field4c;Flags field50;unsigned field54,field58;Point field5c;void FUN_1410a6950(Buffer*);};
void Object::FUN_1410a6950(Buffer* b){b->FUN_140d06bc0(&field10);b->FUN_140009f10(&field14);b->FUN_140d06e20(&field30,4,4);field48.FUN_140e8f200(b);field4c.FUN_140e8f200(b);b->FUN_140d06e20(&field34,4,4);b->FUN_140d06e20(&field18,12,4);b->FUN_140d06e20(&field24,12,4);b->FUN_140d06e20(&field38,4,4);b->FUN_140d06e20(&field3c,4,4);b->FUN_140d06e20(&field40,4,4);b->FUN_140d06e20(&field44,4,4);b->FUN_140d06e20(&field5c,12,4);b->FUN_140009f10(&field54);b->FUN_140009f10(&field58);field50.FUN_1408ab020(b);}
}   // namespace f4m_1410a6950
