// src/f4staging/f4blk_140c20000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140c27150
namespace f4m_140c27150 {
// Adds a Pipboy object under `parent` and fills it with four primitive members
// (two floats, an unsigned byte and a bool, all zero); returns the new object.

extern int DAT_1438cce00;
extern char DAT_1438cc980;
// member names (BSFixedString)
extern char DAT_145a696c0;
extern char DAT_145a696d8;
extern char DAT_145a696e0;
extern char DAT_145a696e8;
extern char DAT_145a696f8;
// PipboyPrimitiveValue<float>, <unsigned char>, <bool> vtables
extern char DAT_142d2a6c0;
extern char DAT_142d2b650;
extern char DAT_142d2a618;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct PipboyValue_FUN_140c27150
{
	void* vtbl;
	uint8_t pad08[0x10];
};

template <class T>
struct PipboyPrimitive_FUN_140c27150 : PipboyValue_FUN_140c27150
{
	T value; // 0x18
};

PipboyValue_FUN_140c27150* FUN_140c312d0(void* memory, PipboyValue_FUN_140c27150* parent);
void FUN_140c47ac0(void* memory, PipboyValue_FUN_140c27150* parent);
void FUN_140c31a60(PipboyValue_FUN_140c27150* object, void* name, PipboyValue_FUN_140c27150* value);

static void* HeapAllocate(unsigned int size)
{
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

template <class T>
static PipboyValue_FUN_140c27150* NewPrimitive(PipboyValue_FUN_140c27150* parent, void* vtbl)
{
	PipboyPrimitive_FUN_140c27150<T>* value = (PipboyPrimitive_FUN_140c27150<T>*)HeapAllocate(0x20);
	if (value)
	{
		FUN_140c47ac0(value, parent);
		value->vtbl = vtbl;
		value->value = 0;
	}
	else
		value = 0;
	return value;
}

PipboyValue_FUN_140c27150* FUN_140c27150(PipboyValue_FUN_140c27150* parent)
{
	void* memory = HeapAllocate(0x98);
	PipboyValue_FUN_140c27150* object = memory ? FUN_140c312d0(memory, parent) : 0;
	FUN_140c31a60(parent, &DAT_145a696c0, object);
	FUN_140c31a60(object, &DAT_145a696d8, NewPrimitive<float>(object, &DAT_142d2a6c0));
	FUN_140c31a60(object, &DAT_145a696e0, NewPrimitive<float>(object, &DAT_142d2a6c0));
	FUN_140c31a60(object, &DAT_145a696e8, NewPrimitive<uint8_t>(object, &DAT_142d2b650));
	FUN_140c31a60(object, &DAT_145a696f8, NewPrimitive<bool>(object, &DAT_142d2a618));
	return object;
}
}   // namespace f4m_140c27150

// @f4 0x140c27660
namespace f4m_140c27660 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    int m0;
};

struct Object2
{
    uint8_t pad0[0xd0];
    float md0;
    float md4;
    float md8;
};

struct Object3
{
    uint8_t pad0[0x88];
    unsigned char m88;
};

struct Object4
{
    uint8_t pad0[0x20];
    unsigned char m20;
};

struct Object5
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

struct StackObj28
{
    float m0;
    float m4;
    float m8;
};

void FUN_14000ab60(void*, void*, int);
void* FUN_14040f290(void*);
void* FUN_1404936d0(void*, void*, bool);
void* FUN_140c27740(void*, void*, float);

void FUN_140c27660(void* rMarker, Object* aObjectRefr, int aeScope, float afHeightReference)
{
    Object2* tmp;
    int tmp2;
    StackObj28 tmp3;
    int value = aObjectRefr->m0;
    tmp = 0;
    tmp2 = value;
    FUN_14000ab60(&tmp2, &tmp, aeScope);
    tmp3.m0 = tmp->md0;
    tmp3.m4 = tmp->md4;
    tmp3.m8 = tmp->md8;
    Object4* value5 = (Object4*)tmp;
    Object3* result2 = (Object3*)FUN_14040f290(tmp);
    if (result2 != 0)
    {
        if (aeScope == 0 || (result2->m88 & 0x40) == 0)
        {
            FUN_1404936d0(result2, &tmp3, false);
        }
    }
    if (value5 != 0)
    {
        Object5* sub = (Object5*)&value5->m20;
        long result4 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((result4 - 1) & 0x3ff) == 0)
        {
            sub->vf1();
        }
    }
    FUN_140c27740(rMarker, &tmp3, afHeightReference);
}
}   // namespace f4m_140c27660

// @f4 0x140c279a0
namespace f4m_140c279a0 {
// Adds a Pipboy object under `parent` and fills it with six float members, all zero;
// returns the new object.

extern int DAT_1438cce00;
extern char DAT_1438cc980;
// member names (BSFixedString)
extern char DAT_145a69758;
extern char DAT_145a69760;
extern char DAT_145a69768;
extern char DAT_145a69770;
extern char DAT_145a69778;
extern char DAT_145a69780;
extern char DAT_145a69788;
// PipboyPrimitiveValue<float> vtable
extern char DAT_142d2a6c0;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, unsigned int size, unsigned int alignment, bool aligned);

struct PipboyValue_FUN_140c279a0
{
	void* vtbl;
	uint8_t pad08[0x10];
};

template <class T>
struct PipboyPrimitive_FUN_140c279a0 : PipboyValue_FUN_140c279a0
{
	T value; // 0x18
};

PipboyValue_FUN_140c279a0* FUN_140c312d0(void* memory, PipboyValue_FUN_140c279a0* parent);
void FUN_140c47ac0(void* memory, PipboyValue_FUN_140c279a0* parent);
void FUN_140c31a60(PipboyValue_FUN_140c279a0* object, void* name, PipboyValue_FUN_140c279a0* value);

static void* HeapAllocate(unsigned int size)
{
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

template <class T>
static PipboyValue_FUN_140c279a0* NewPrimitive(PipboyValue_FUN_140c279a0* parent, void* vtbl)
{
	PipboyPrimitive_FUN_140c279a0<T>* value = (PipboyPrimitive_FUN_140c279a0<T>*)HeapAllocate(0x20);
	if (value)
	{
		FUN_140c47ac0(value, parent);
		value->vtbl = vtbl;
		value->value = 0;
	}
	else
		value = 0;
	return value;
}

PipboyValue_FUN_140c279a0* FUN_140c279a0(PipboyValue_FUN_140c279a0* parent)
{
	void* memory = HeapAllocate(0x98);
	PipboyValue_FUN_140c279a0* object = memory ? FUN_140c312d0(memory, parent) : 0;
	FUN_140c31a60(parent, &DAT_145a69758, object);
	FUN_140c31a60(object, &DAT_145a69760, NewPrimitive<float>(object, &DAT_142d2a6c0));
	FUN_140c31a60(object, &DAT_145a69768, NewPrimitive<float>(object, &DAT_142d2a6c0));
	FUN_140c31a60(object, &DAT_145a69770, NewPrimitive<float>(object, &DAT_142d2a6c0));
	FUN_140c31a60(object, &DAT_145a69778, NewPrimitive<float>(object, &DAT_142d2a6c0));
	FUN_140c31a60(object, &DAT_145a69780, NewPrimitive<float>(object, &DAT_142d2a6c0));
	FUN_140c31a60(object, &DAT_145a69788, NewPrimitive<float>(object, &DAT_142d2a6c0));
	return object;
}
}   // namespace f4m_140c279a0

// @f4 0x140c27c90
namespace f4m_140c27c90 {
struct PipboyDataGroup;
struct PipboyMembers;

struct MapPoint {
    MapPoint(int16_t px, int16_t py) : x((float)(px << 12)), y((float)(py << 12)) {}
    float x;
    float y;
};

struct MapCell {
    char pad00[8];
    int16_t left;               // 0x08
    int16_t top;                // 0x0a
    int16_t right;              // 0x0c
    int16_t bottom;             // 0x0e
};

struct PipboyMapOwner {
    char pad00[0x228];
    PipboyMembers* members;     // 0x228
    void FUN_140c27c90();
};

void* FUN_140841230(PipboyMapOwner* owner) throw();
MapCell* FUN_140493610(void* world) throw();
void UpdatePipboyMapCorners(PipboyDataGroup* group, PipboyMembers* members, const MapPoint& a, const MapPoint& b, const MapPoint& c);

void PipboyMapOwner::FUN_140c27c90()
{
    void* world = FUN_140841230(this);
    if (world)
    {
        MapCell* cell = FUN_140493610(world);
        if (cell)
        {
            UpdatePipboyMapCorners((PipboyDataGroup*)this, members,
                MapPoint(cell->left, cell->top),
                MapPoint(cell->right, cell->top),
                MapPoint(cell->left, cell->bottom));
        }
    }
}
}   // namespace f4m_140c27c90

// @f4 0x140c27d40
namespace f4m_140c27d40 {
// A 3D point returned by the first helper.  src: reasoned name
struct Vec3 {
    float x, y, z;
};

// A 2D point handed to the second helper.  src: reasoned name
struct Vec2 {
    float x, y;
};

// The object holding the target pointer at +0x230.  src: reasoned name
struct Source {
    uint8_t pad000[0x230];
    void*   field230;  // +0x230
};

extern "C" void FUN_140b88720(Vec3* c, Vec3* b, Vec3* a);
extern "C" void FUN_140c27de0(Source* self, void* target, Vec2* c, Vec2* b, Vec2* a);

// Projects the three helper points to 2D and forwards them.
// src: reasoned name
void FUN_140c27d40(Source* self)
{
    Vec3 a, b, c;
    FUN_140b88720(&c, &b, &a);

    Vec2 pa = { a.x, a.y };
    Vec2 pb = { b.x, b.y };
    Vec2 pc = { c.x, c.y };

    FUN_140c27de0(self, self->field230, &pc, &pb, &pa);
}
}   // namespace f4m_140c27d40
