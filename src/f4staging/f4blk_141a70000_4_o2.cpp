// src/f4staging/f4blk_141a70000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <new>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141a74020
namespace f4m_141a74020 {
struct Element { __m128 normal, velocity; float friction, upFriction, downFriction, dynamic; int priority; };

struct Allocator
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array
{
    Element* data;
    int count;
    int capacity;
    void FUN_141a74020(Allocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::FUN_141a74020(Allocator& allocator)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141a74020

// @f4 0x141a74080
namespace f4m_141a74080 {
struct Element { __m128 normal, velocity; float friction, upFriction, downFriction, dynamic; int priority; };
struct Allocator;
struct Array;
void FUN_1414d7200(Allocator& allocator, Array* array, int elementSize);
struct Array
{
    Element* data;
    int count;
    int capacity;
    Element& FUN_141a74080(Allocator& allocator);
};

// src: New Vegas Havok array expansion reference.
Element& Array::FUN_141a74080(Allocator& allocator)
{
    if (count == (capacity & 0x3fffffff))
        FUN_1414d7200(allocator, this, sizeof(Element));
    return data[count++];
}
}   // namespace f4m_141a74080

// @f4 0x141a740d0
namespace f4m_141a740d0 {
// Havok's memory allocator interface (only passed through here).
struct hkMemoryAllocator;

// hkArrayUtil::_reserveMore: grows an array's storage by one step.
void FUN_1414d7200(hkMemoryAllocator* a_allocator, void* a_array, int a_elementSize);

// A 64-byte item of four SIMD vectors (a 4x4 matrix or transform).
struct Matrix4_141a740d0 {
    __m128 m_col0;
    __m128 m_col1;
    __m128 m_col2;
    __m128 m_col3;
};

// Havok's dynamic array base with the allocator passed in.
struct Matrix4Array_141a740d0 {
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void FUN_141a740d0(hkMemoryAllocator& a_allocator, const Matrix4_141a740d0& a_item);

    Matrix4_141a740d0* m_data;  // 00
    int m_size;                 // 08
    int m_capacityAndFlags;     // 0C
};

// Appends a copy of a_item, growing the storage through the allocator first when the array is full.
void Matrix4Array_141a740d0::FUN_141a740d0(hkMemoryAllocator& a_allocator, const Matrix4_141a740d0& a_item)
{
    if (m_size == getCapacity())
        FUN_1414d7200(&a_allocator, this, sizeof(Matrix4_141a740d0));
    new (m_data + m_size) Matrix4_141a740d0(a_item);
    m_size++;
}
}   // namespace f4m_141a740d0

// @f4 0x141a74140
namespace f4m_141a74140 {
extern "C" void FUN_1414d7140(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* FUN_141a74140(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        FUN_1414d7140(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 0x40);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_141a74140

// @f4 0x141a74190
namespace f4m_141a74190 {
struct Object_141a74190
{
    void FUN_141a74190();

    uint8_t unk00[0x10];
    void* context; // 0x10
    void (*callback)(void* context); // 0x18
};

// Calls the callback with the context.
void Object_141a74190::FUN_141a74190()
{
    callback(context);
}
}   // namespace f4m_141a74190

// @f4 0x141a741a0
namespace f4m_141a741a0 {
struct Object_141a741a0
{
    void FUN_141a741a0();

    uint8_t unk00[0x10];
    void* context; // 0x10
    void (*callback)(void* context); // 0x18
};

// Calls the callback with the context.
void Object_141a741a0::FUN_141a741a0()
{
    callback(context);
}
}   // namespace f4m_141a741a0

// @f4 0x141a741b0
namespace f4m_141a741b0 {
struct Object_141a741b0
{
    void FUN_141a741b0();

    uint8_t unk00[0x10];
    void* context; // 0x10
    void (*callback)(void* context); // 0x18
};

// Calls the callback with the context.
void Object_141a741b0::FUN_141a741b0()
{
    callback(context);
}
}   // namespace f4m_141a741b0

// @f4 0x141a741c0
namespace f4m_141a741c0 {
struct Object_141a741c0
{
    void FUN_141a741c0();

    uint8_t unk00[0x10];
    void* context; // 0x10
    void (*callback)(void* context); // 0x18
};

// Calls the callback with the context.
void Object_141a741c0::FUN_141a741c0()
{
    callback(context);
}
}   // namespace f4m_141a741c0

// @f4 0x141a741d0
namespace f4m_141a741d0 {
// FUN_141a741d0: sets the 32-bit value at +0x08 to zero.
// src: reasoned (name unknown)
struct Object_141a741d0 {
    uint64_t unk00;  // 00
    uint32_t value;  // 08

    void FUN_141a741d0();
};

void Object_141a741d0::FUN_141a741d0()
{
    value = 0;
}
}   // namespace f4m_141a741d0

// @f4 0x141a741e0
namespace f4m_141a741e0 {
// src: reasoned name unknown; kept as the placeholder.

// Allocator interface whose fifth virtual releases a block of a given byte size.
struct Allocator141a741e0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern uint8_t DAT_14382a4d0[];

// Array of 64-byte elements; the top bit of the capacity marks storage it does not own.
struct Array141a741e0 {
    void* data;
    uint32_t size;
    uint32_t capacity;

    void FreeBuffer() {
        if (!(capacity & 0x80000000)) {
            reinterpret_cast<Allocator141a741e0*>(DAT_14382a4d0)->Deallocate(data, (capacity & 0x3fffffff) * 64);
        }
        data = 0;
        capacity = 0x80000000;
    }

    void FUN_141a741e0();
};

// Empties the array and releases its buffer when it owns one.
void Array141a741e0::FUN_141a741e0()
{
    size = 0;
    FreeBuffer();
}
}   // namespace f4m_141a741e0

// @f4 0x141a74240
namespace f4m_141a74240 {
extern "C" extern const void* DAT_14382a4d0[];
extern "C" void FUN_1414d7200(const void** alloc, void* arr, int elemSize);
struct Elem16 { uint64_t d[8]; };
struct hkArray16 { Elem16* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
Elem16* FUN_141a74240(hkArray16* self) {
    if (self->m_size == (self->m_capacityAndFlags & 0x3fffffff)) {
        FUN_1414d7200(DAT_14382a4d0, self, (int)sizeof(Elem16));
    }
    return &self->m_data[self->m_size++];
}
}   // namespace f4m_141a74240

// @f4 0x141a742d0
namespace f4m_141a742d0 {
extern "C" {
extern __declspec(align(16)) const __m128 DAT_143828470;
extern __declspec(align(16)) const __m128 DAT_143828480;
}

struct Vec4_141a742d0 { __m128 m_quad; };

struct hknpPaddedManifold0
{
    int m_numPoints;                           // 0x00
    float m_minimumDistance;                   // 0x04
    unsigned char pad08[8];                    // 0x08
    Vec4_141a742d0 m_normal;                       // 0x10
    unsigned char pad20[0x10];                 // 0x20
    float m_distances[4];                      // 0x30
    Vec4_141a742d0 m_positions[4];                 // 0x40
    Vec4_141a742d0 m_gskPosition;                  // 0x80
    unsigned char m_manifoldType;              // 0x90
    unsigned char pad91[1];                    // 0x91
    unsigned char m_isNewSurface;              // 0x92
    unsigned char m_isNewManifold;             // 0x93
    int m_numVerticesOfQuad;                   // 0x94
    const void* m_materialB;                   // 0x98
    unsigned int m_shapeKeyA;                  // 0xa0
    unsigned int m_shapeKeyB;                  // 0xa4
    void* m_collisionCache;                    // 0xa8
    void* m_collisionCacheInMainMemory;        // 0xb0
    unsigned char padB8[0x28];                 // 0xb8
    Vec4_141a742d0 m_invInertiaAndMassFactorA;     // 0xe0
    Vec4_141a742d0 m_invInertiaAndMassFactorB;     // 0xf0

    void init(const Vec4_141a742d0& normal, const Vec4_141a742d0& position, float distance);
};

// src: PC_PDB_2019 0x141a742d0
void hknpPaddedManifold0::init(const Vec4_141a742d0& normal, const Vec4_141a742d0& position, float distance)
{
    __m128 fill = DAT_143828470;
    __m128* current = reinterpret_cast<__m128*>(this);
    for (int index = 15; index >= 0; --index)
    {
        __m128* destination = current;
        ++current;
        *destination = fill;
    }

    int* numPoints = &m_numPoints;
    m_isNewSurface = 1;
    m_isNewManifold = 1;
    m_shapeKeyA = 0xFFFFFFFF;
    m_shapeKeyB = 0xFFFFFFFF;
    m_invInertiaAndMassFactorA.m_quad = DAT_143828480;
    m_invInertiaAndMassFactorB.m_quad = DAT_143828480;
    *numPoints = 1;

    m_distances[0] = distance;
    m_distances[1] = distance;
    m_distances[2] = distance;
    m_distances[3] = distance;
    m_minimumDistance = distance;

    __m128 positionQuad = position.m_quad;
    m_positions[0].m_quad = positionQuad;
    m_positions[1].m_quad = positionQuad;
    m_positions[2].m_quad = positionQuad;
    m_positions[3].m_quad = positionQuad;
    m_normal.m_quad = normal.m_quad;
}
}   // namespace f4m_141a742d0

// @f4 0x141a74360
namespace f4m_141a74360 {
extern const __m128 DAT_143828470;
extern const __m128 DAT_143828480;

union Blk_141a74360 {
    __m128 slot[16];
    struct {
        uint8_t pad0[0x92];
        bool enabledA;
        bool enabledB;
        uint8_t pad1[0xc];
        uint64_t key;
        uint8_t pad2[0x38];
        __m128 colorA;
        __m128 colorB;
    };
};

extern "C" void FUN_141a74360(Blk_141a74360* self)
{
    const __m128 zero = DAT_143828470;
    __m128* p = self->slot;
    for (int i = 15; i >= 0; --i)
        _mm_store_ps((float*)p++, zero);
    self->enabledA = true;
    self->enabledB = true;
    self->key = (uint64_t)-1;
    self->colorA = DAT_143828480;
    self->colorB = DAT_143828480;
}
}   // namespace f4m_141a74360

// @f4 0x141a743b0
namespace f4m_141a743b0 {
struct Record_141a743b0 {
    char unk00[0x24];
    unsigned int flags;  // 24
};

struct View_141a743b0 {
    char unk00[0x20];
    Record_141a743b0* record;  // 20
};

// src: reasoned; the record flag bit 21 (0x200000). Name unknown.
unsigned int FUN_141a743b0(const View_141a743b0* view)
{
    return view->record->flags & 0x200000;
}
}   // namespace f4m_141a743b0

// @f4 0x141a743c0
namespace f4m_141a743c0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x10];
    int m10; // +0x10
    uint8_t pad14[0xc];
    Object2* m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
    uint8_t pad28[0x478];
    Object4* m4a0; // +0x4a0
    uint8_t pad4a8[0x1e8];
    unsigned char m690; // +0x690
};

struct Object3
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
    uint8_t pad41[0x37];
    int m78; // +0x78
};

struct Object4
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

struct Object5
{
    uint8_t pad0[0x59];
    unsigned char m59; // +0x59
};

struct Object6
{
    unsigned char m0; // +0x0
};

void FUN_1414b2500(void*, void*);
void FUN_1414b2640(void*);

void* FUN_141a743c0(Object* apArg1, Object6* apArg2)
{
    Object2* value = apArg1->m20;
    __int64 value2 = (__int64)apArg1->m10;
    FUN_1414b2500(&apArg1->m20->m690, apArg2);
    Object3* value3 = (Object3*)((uint8_t*)value->m20 + (value2 * 144));
    FUN_1414b2640(&value->m690);
    if ((value3->m40 & 8) == 0)
    {
        Object5* sub = (Object5*)((void**)apArg1->m20->m4a0->m18)[(__int64)value3->m78];
        if (sub->m59 != 0)
        {
            apArg2->m0 = 1;
            return apArg2;
        }
        apArg2->m0 = 0;
    }
    else
    {
        apArg2->m0 = 1;
    }
    return apArg2;
}
}   // namespace f4m_141a743c0

// @f4 0x141a74470
namespace f4m_141a74470 {
int FUN_141a74470(void* a, void* b, int c)
{
    if (c == 8)
    {
        void* value = *(void**)((uint8_t*)a + 0x18);
        if (*(void**)b == value)
        {
            return 1;
        }
    }
    return 0;
}
}   // namespace f4m_141a74470

// @f4 0x141a74490
namespace f4m_141a74490 {
int FUN_141a74490(void* a, void* b, int c)
{
    if (c == 8)
    {
        void* value = *(void**)((uint8_t*)a + 0x18);
        if (*(void**)b == value)
        {
            return 1;
        }
    }
    return 0;
}
}   // namespace f4m_141a74490

// @f4 0x141a744b0
namespace f4m_141a744b0 {
int FUN_141a744b0(void* a, void* b, int c)
{
    if (c == 8)
    {
        void* value = *(void**)((uint8_t*)a + 0x18);
        if (*(void**)b == value)
        {
            return 1;
        }
    }
    return 0;
}
}   // namespace f4m_141a744b0

// @f4 0x141a744d0
namespace f4m_141a744d0 {
int FUN_141a744d0(void* a, void* b, int c)
{
    if (c == 8)
    {
        void* value = *(void**)((uint8_t*)a + 0x18);
        if (*(void**)b == value)
        {
            return 1;
        }
    }
    return 0;
}
}   // namespace f4m_141a744d0

// @f4 0x141a744f0
namespace f4m_141a744f0 {
struct Matrix
{
    __m128 columns[4];
};

struct MatrixArray
{
    Matrix* entries;
    int32_t count;
    int32_t capacityAndFlags;
};

struct HeapAllocator;
extern HeapAllocator DAT_14382a4d0;
void FUN_1414d7200(HeapAllocator* allocator, MatrixArray* array, uint32_t elementSize);

void FUN_141a744f0(MatrixArray* array, const Matrix& value)
{
    if (array->count == (array->capacityAndFlags & 0x3fffffff))
    {
        FUN_1414d7200(&DAT_14382a4d0, array, sizeof(Matrix));
    }
    new (array->entries + array->count) Matrix(value);
    ++array->count;
}
}   // namespace f4m_141a744f0

// @f4 0x141a74560
namespace f4m_141a74560 {
extern "C" extern const void* DAT_14382a4d0[];
extern "C" void FUN_1414d7140(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray32 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
int32_t* FUN_141a74560(hkArray32* self, int32_t* res, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        FUN_1414d7140(res, DAT_14382a4d0, self, (numElem < cap2) ? cap2 : numElem, 0x40);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_141a74560

// @f4 0x141a745f0
namespace f4m_141a745f0 {
struct Object
{
	void** pVtable;
	char pad08[0x38];
	unsigned char uiValue;
};
extern void* DAT_142e002c8[];
void FUN_141a74e20(Object* apThis);

Object* FUN_141a745f0(Object* apThis)
{
	FUN_141a74e20(apThis);
	apThis->pVtable = DAT_142e002c8;
	apThis->uiValue = 1;
	return apThis;
}
}   // namespace f4m_141a745f0

// @f4 0x141a74620
namespace f4m_141a74620 {
struct Object
{
	void** pVtable;
	char pad08[0x10];
	unsigned int u18;
	char pad1c[0x24];
	unsigned char u40;
};
extern void* DAT_142e002c8[];
void FUN_141a748f0(Object* apThis);
void FUN_141a74ba0(Object* apThis);

void FUN_141a74620(Object* apThis)
{
	apThis->u18 = 0;
	apThis->pVtable = DAT_142e002c8;
	apThis->u40 = 1;
	FUN_141a748f0(apThis);
	FUN_141a74ba0(apThis);
}
}   // namespace f4m_141a74620

// @f4 0x141a748f0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141a748f0 {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?updateMotors@hknpRagdollMotorController@@IEAAHXZ
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuAnimation/PhysicsBridge/hkaPhysicsBridge.h -Gd -TP
// source: Havok/Animation/PhysicsBridge/Ragdoll/Controller/Motor/hknpRagdollMotorController.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
template<class T0> class hkBlockStream;
template<class T0> struct hkSignal1;
template<class T0, class T1, int V2> class hkPtrAndInt;
template<class T0, class T1> struct hkSignal2;
template<class T0, class T1, class T2> struct hkSignal3;
template<class T0> struct hkBitFieldStorage;
template<class T0> class hkBitFieldBase;
struct _RTL_CRITICAL_SECTION;
struct _RTL_CRITICAL_SECTION_DEBUG;
struct hkAabb16;
class hkBitField;
class hkBlockStreamAllocator;
namespace hkBlockStreamBase {
	struct Block;
}
namespace hkBlockStreamBase {
	class Stream;
}
class hkCriticalSection;
class hkIntSpaceUtil;
class hkPrimaryCommandDispatcher;
class hkSecondaryCommandDispatcher;
struct hkSignal;
struct hkSlot;
class hkaBone;
class hkaSkeleton;
class hknpActionManager;
class hknpBody;
struct hknpBodyCinfo;
struct hknpBodyId;
struct hknpBodyIdBaseDiscriminant;
class hknpBodyManager;
class hknpBodyQualityLibrary;
class hknpBroadPhase;
class hknpBroadPhaseConfig;
class hknpCollisionCacheManager;
class hknpCollisionDispatcher;
class hknpCollisionFilter;
class hknpCollisionQueryDispatcherBase;
class hknpConstraint;
class hknpConstraintAtomSolver;
class hknpConstraintCinfo;
struct hknpConstraintIdDiscriminant;
class hknpConstraintManager;
class hknpContactConstraintSolver;
struct hknpContactSolverType;
class hknpDeactivationManager;
class hknpEventDispatcher;
class hknpInternalCommandProcessor;
class hknpMaterial;
class hknpMaterialLibrary;
class hknpModifierManager;
class hknpMotion;
struct hknpMotionCinfo;
struct hknpMotionId;
struct hknpMotionIdBaseDiscriminant;
class hknpMotionManager;
class hknpMotionProperties;
class hknpMotionPropertiesLibrary;
class hknpNullShapeTagCodec;
class hknpPhysicsSystem;
class hknpPhysicsSystemData;
class hknpPostCollideTask;
class hknpPostSolveTask;
class hknpRagdoll;
class hknpRagdollController;
class hknpRagdollMotorController;
class hknpShape;
class hknpShapeManager;
class hknpShapeTagCodec;
class hknpSimulation;
class hknpSimulationContext;
class hknpSolverData;
struct hknpSolverInfo;
class hknpSolverSumVelocity;
class hknpSolverVelocity;
class hknpSpaceSplitter;
struct hknpStepInput;
class hknpThreadSafetyCheck;
class hknpWorld;
struct hknpWorldCinfo;
struct hknpWorldSignals;
struct hkp2dAngConstraintAtom;
struct hkpAngFrictionConstraintAtom;
struct hkpAngLimitConstraintAtom;
struct hkpAngMotorConstraintAtom;
struct hkpBallSocketConstraintAtom;
struct hkpConeLimitConstraintAtom;
struct hkpConstraintAtom;
class hkpConstraintData;
class hkpConstraintMotor;
struct hkpConstraintRuntime;
class hkpLimitedHingeConstraintData;
class hkpRagdollConstraintData;
struct hkpRagdollMotorConstraintAtom;
struct hkpSetLocalTransformsConstraintAtom;
struct hkpSetupStabilizationAtom;
struct hkpTwistLimitConstraintAtom;
class hknpRagdollController : public hkReferencedObject
{
public:
	hknpRagdoll* m_ragdoll;
	float m_strength;
	hkArray<hkQsTransformf,hkContainerHeapAllocator> m_desiredPose;
	hkArray<float,hkContainerHeapAllocator> m_boneStrengths;
};
class hknpRagdollMotorController : public hknpRagdollController
{
public:
protected:
	int updateMotors();
public:
	bool m_motorsEnabled;
};
class hknpPhysicsSystem : public hkReferencedObject
{
public:
	hkRefPtr<hknpPhysicsSystemData const > m_data;
	hkRefPtr<hknpWorld> m_world;
	hkArray<hknpBodyId,hkContainerHeapAllocator> m_bodyIds;
	hkArray<hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant>,hkContainerHeapAllocator> m_constraintIds;
};
class hknpRagdoll : public hknpPhysicsSystem
{
public:
	hkRefPtr<hkaSkeleton const > m_skeleton;
	hkArray<int,hkContainerHeapAllocator> m_boneToBodyMap;
	inline hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> getConstraintIdFromBoneIndex(int boneIndex) const
	{
		int constraintIndex = m_boneToBodyMap[boneIndex] - 1;
		return (constraintIndex < 0) ? hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant>::invalid() : m_constraintIds[constraintIndex];
	}
};
class hknpPhysicsSystemData : public hkReferencedObject
{
public:
	hkArray<hknpMaterial,hkContainerHeapAllocator> m_materials;
	hkArray<hknpMotionProperties,hkContainerHeapAllocator> m_motionProperties;
	hkArray<hknpMotionCinfo,hkContainerHeapAllocator> m_motionCinfos;
	hkArray<hknpBodyCinfo,hkContainerHeapAllocator> m_bodyCinfos;
	hkArray<hknpConstraintCinfo,hkContainerHeapAllocator> m_constraintCinfos;
	hkArray<hkRefPtr<hkReferencedObject const >,hkContainerHeapAllocator> m_referencedObjects;
	hkStringPtr m_name;
};
template<> struct hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> >
{
	hkArray<unsigned int,hkContainerHeapAllocator> m_words;
	int m_numBits;
};
template<> class hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >
{
public:
	hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > m_storage;
};
class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >
{
public:
};
namespace hkBlockStreamBase {
	class Stream
	{
	public:
		hkBlockStreamAllocator* m_allocator;
		int m_numTotalElements;
		hkBlockStreamBase::Stream* m_blockStreamPpu;
		hkBool m_partiallyFreed;
		hkBool m_zeroNewBlocks;
		hkBool m_isLocked;
		hkBool m_spuWronglySentConsumedBlockStreamBack;
		hkInplaceArrayAligned16<hkBlockStreamBase::Block *,24,hkContainerHeapAllocator> m_blocks;
	};
}
template<> class hkBlockStream<char> : public hkBlockStreamBase::Stream
{
public:
};
class hkIntSpaceUtil
{
public:
	hkVector4f m_bitOffsetLow;
	hkVector4f m_bitOffsetHigh;
	hkVector4f m_bitScale;
	hkVector4f m_bitScaleInv;
	hkAabb m_aabb;
};
struct hknpBodyId : public hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>
{
	hknpBodyId() {}
	explicit hknpBodyId(int value) : hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>(value) {}
	hknpBodyId(const hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>& handle) : hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>(handle) {}
};
class hknpBodyManager
{
public:
	struct PropertyBuffer;
	struct ScheduledBodyChange;
	hknpWorld* m_world;
	hknpMotionManager* m_motionManager;
	hkArray<hknpBody,hkContainerHeapAllocator> m_bodies;
	hkBool m_bodyBufferIsUserOwned;
	hknpBodyId m_firstFreeBodyId;
	hkArray<hkAabb16,hkContainerHeapAllocator> m_previousAabbs;
	hkArray<hkStringPtr,hkContainerHeapAllocator> m_bodyNames;
	hkMap<unsigned short,hknpBodyManager::PropertyBuffer *,hkMapOperations<unsigned short>,hkContainerHeapAllocator> m_propertyMap;
	unsigned int m_numAllocatedBodies;
	unsigned int m_numMarkedBodies;
	unsigned int m_peakBodyIndex;
	hkArray<hknpBodyId,hkContainerHeapAllocator> m_activeBodyIds;
	hkArray<unsigned char,hkContainerHeapAllocator> m_bodyIdToCellIndexMap;
	hkArray<hknpBodyManager::ScheduledBodyChange,hkContainerHeapAllocator> m_scheduledBodyChanges;
	hkArray<unsigned int,hkContainerHeapAllocator> m_scheduledBodyChangeIndices;
	hkArray<hknpBodyId,hkContainerHeapAllocator> m_bodiesToAddAsActive;
	hkArray<hknpBodyId,hkContainerHeapAllocator> m_bodiesToAddAsInactive;
};
class hknpConstraintManager
{
public:
	hknpWorld* m_world;
	hknpConstraint* m_constraintBuffer;
	unsigned int m_capacity;
	hkBool m_constraintBufferIsUserOwned;
	hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> m_firstDestroyedConstraintId;
	hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> m_firstFreeConstraintId;
	unsigned int m_numAllocatedConstraints;
	unsigned int m_numDestroyedConstraints;
	hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> m_peakConstraintId;
};
struct hknpContactSolverType
{
	enum Enum {};
};
struct hknpMotionId : public hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>
{
	hknpMotionId() {}
	explicit hknpMotionId(int value) : hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>(value) {}
	hknpMotionId(const hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>& handle) : hkHandle<unsigned int,2147483647,hknpMotionIdBaseDiscriminant>(handle) {}
};
class hknpMotionManager
{
public:
	struct CellData;
	hknpBodyManager* m_bodyManager;
	hkArray<hknpMotion,hkContainerHeapAllocator> m_motions;
	hkBool m_motionBufferIsUserOwned;
	hknpMotionId m_firstFreeMotionId;
	hknpMotionId m_firstMarkedMotionId;
	unsigned int m_numAllocatedMotions;
	unsigned int m_numMarkedMotions;
	unsigned int m_peakMotionIndex;
	hkArray<hknpMotionManager::CellData,hkContainerHeapAllocator> m_activeMotionGrid;
	hkBool m_isLocked;
};
class hknpShapeManager
{
public:
	struct MutableShapeInfo;
	hkArray<hknpShapeManager::MutableShapeInfo *,hkContainerHeapAllocator> m_mutableShapeInfos;
	hkArray<hknpShapeManager::MutableShapeInfo *,hkContainerHeapAllocator> m_freeMutableShapeInfos;
	hkBool m_isAnyShapeMutated;
};
struct hknpSolverInfo
{
	float m_tau;
	float m_frictionTau;
	hkSimdFloat32 m_damping;
	hkSimdFloat32 m_deltaTime;
	hkSimdFloat32 m_invDeltaTime;
	hkSimdFloat32 m_subStepDeltaTime;
	hkSimdFloat32 m_subStepInvDeltaTime;
	hkSimdFloat32 m_distanceToLinearTim;
	hkSimdFloat32 m_linearTimToDistance;
	hkSimdFloat32 m_collisionTolerance;
	hkSimdFloat32 m_unitScale;
	hkSimdFloat32 m_collisionAccuracy;
	float m_maxApproachSpeedForHighQualitySolver;
	int m_numSteps;
	float m_invNumSteps;
	int m_numMicroSteps;
	float m_invNumMicroSteps;
	float m_nominalGravityLength;
	float m_expectedDeltaTime;
	unsigned int m_stepSolveCount;
	hkVector4f m_globalAccelerationPerSubStep;
	hkVector4f m_globalAccelerationPerStep;
	hkVector4f m_integrateVelocityFactor;
	hkVector4f m_invIntegrateVelocityFactor;
	hkSimdFloat32 m_rhsFactor;
	hkSimdFloat32 m_frictionRhsFactor;
	float m_dampDivTau;
	float m_tauDivDamp;
	float m_dampDivFrictionTau;
	float m_frictionTauDivDamp;
};
struct _RTL_CRITICAL_SECTION
{
	_RTL_CRITICAL_SECTION_DEBUG* DebugInfo;
	long LockCount;
	long RecursionCount;
	void* OwningThread;
	void* LockSemaphore;
	unsigned __int64 SpinCount;
};
class hkCriticalSection
{
public:
	_RTL_CRITICAL_SECTION m_section;
};
class hknpThreadSafetyCheck
{
public:
	struct State;
	struct State
	{
		unsigned int m_numReaders : 5;
		unsigned int m_numWriters : 3;
		unsigned int m_writerThreadId : 24;
	};
	hknpThreadSafetyCheck::State m_state;
	hkCriticalSection m_criticalSection;
	hkBool m_enabled;
};
struct hknpWorldCinfo
{
	enum LeavingBroadPhaseBehavior {};
	enum SimulationType {};
	int m_bodyBufferCapacity;
	hknpBody* m_userBodyBuffer;
	int m_motionBufferCapacity;
	hknpMotion* m_userMotionBuffer;
	int m_constraintBufferCapacity;
	hknpConstraint* m_userConstraintBuffer;
	hkBlockStreamAllocator* m_persistentStreamAllocator;
	hkRefPtr<hknpMaterialLibrary> m_materialLibrary;
	hkRefPtr<hknpMotionPropertiesLibrary> m_motionPropertiesLibrary;
	hkRefPtr<hknpBodyQualityLibrary> m_qualityLibrary;
	hkEnum<hknpWorldCinfo::SimulationType,unsigned char> m_simulationType;
	int m_numSplitterCells;
	hkVector4f m_gravity;
	hkBool m_enableContactCaching;
	hkBool m_mergeEventsBeforeDispatch;
	hkEnum<hknpWorldCinfo::LeavingBroadPhaseBehavior,unsigned char> m_leavingBroadPhaseBehavior;
	hkAabb m_broadPhaseAabb;
	hkRefPtr<hknpBroadPhaseConfig> m_broadPhaseConfig;
	hkRefPtr<hknpCollisionFilter> m_collisionFilter;
	hkRefPtr<hknpShapeTagCodec> m_shapeTagCodec;
	float m_collisionTolerance;
	float m_relativeCollisionAccuracy;
	hkBool m_enableWeldingForDefaultObjects;
	hkBool m_enableWeldingForCriticalObjects;
	float m_solverTau;
	float m_solverDamp;
	int m_solverIterations;
	int m_solverMicrosteps;
	float m_defaultSolverTimestep;
	float m_maxApproachSpeedForHighQualitySolver;
	hkBool m_enableDeactivation;
	hkBool m_deleteCachesOnDeactivation;
	int m_largeIslandSize;
	hkBool m_enableSolverDynamicScheduling;
	hknpContactSolverType::Enum m_contactSolverType;
	float m_unitScale;
	hkBool m_applyUnitScaleToStaticConstants;
};
template<> class hkPtrAndInt<hkSlot,unsigned int,3>
{
public:
	unsigned __int64 m_ptrAndInt;
};
struct hkSlot
{
	virtual ~hkSlot();
	hkPtrAndInt<hkSlot,unsigned int,3> m_next;
	void* m_object;
};
struct hkSignal
{
	hkPtrAndInt<hkSlot,unsigned int,3> m_slots;
};
template<> struct hkSignal1<hknpWorld *> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> > : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hkVector4f const &> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpBodyId> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpBodyManager *> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpConstraint *> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpConstraintManager *> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpMotionId> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpMotionManager *> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpSolverData *> : public hkSignal
{
};
template<> struct hkSignal2<hknpWorld *,hknpStepInput const &> : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpBodyCinfo const *,hknpBodyId> : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpBodyId,bool> : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpBodyId,hkRefPtr<hknpShape const > &> : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpBodyId,hknpBodyId> : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpBodyId,hknpMotionId> : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpConstraintCinfo const *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> > : public hkSignal
{
};
template<> struct hkSignal3<hknpWorld *,hknpMotionCinfo const *,hknpMotionId> : public hkSignal
{
};
struct hknpWorldSignals
{
	struct BodyAddedSignal;
	struct BodyAttachToCompoundSignal;
	struct BodyBufferChangedSignal;
	struct BodyBufferFullSignal;
	struct BodyChangedSignal;
	struct BodyCreatedSignal;
	struct BodyDestroyedSignal;
	struct BodyDetachToCompoundSignal;
	struct BodyRemovedSignal;
	struct BodyShapeSetSignal;
	struct BodySwitchStaticDynamicSignal;
	struct ConstraintBufferChangedSignal;
	struct ConstraintBufferFullSignal;
	struct ConstraintCreatedSignal;
	struct ConstraintDestroyedSignal;
	struct ConstraintDisabledSignal;
	struct ConstraintEnabledSignal;
	struct ImmediateConstraintAddedSignal;
	struct MotionBufferChangedSignal;
	struct MotionBufferFullSignal;
	struct MotionCreatedSignal;
	struct MotionDestroyedSignal;
	struct PostCollideSignal;
	struct PostSolveSignal;
	struct PreCollideSignal;
	struct PreSolveSignal;
	struct StaticBodyMovedSignal;
	struct WorldDestroyedSignal;
	struct WorldShiftedSignal;
	struct WorldDestroyedSignal : public hkSignal1<hknpWorld *>
	{
	};
	struct WorldShiftedSignal : public hkSignal2<hknpWorld *,hkVector4f const &>
	{
	};
	struct BodyBufferFullSignal : public hkSignal2<hknpWorld *,hknpBodyManager *>
	{
	};
	struct BodyBufferChangedSignal : public hkSignal2<hknpWorld *,hknpBodyManager *>
	{
	};
	struct BodyCreatedSignal : public hkSignal3<hknpWorld *,hknpBodyCinfo const *,hknpBodyId>
	{
	};
	struct BodyAddedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
	{
	};
	struct BodyRemovedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
	{
	};
	struct BodyDestroyedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
	{
	};
	struct MotionBufferFullSignal : public hkSignal2<hknpWorld *,hknpMotionManager *>
	{
	};
	struct MotionBufferChangedSignal : public hkSignal2<hknpWorld *,hknpMotionManager *>
	{
	};
	struct MotionCreatedSignal : public hkSignal3<hknpWorld *,hknpMotionCinfo const *,hknpMotionId>
	{
	};
	struct MotionDestroyedSignal : public hkSignal2<hknpWorld *,hknpMotionId>
	{
	};
	struct StaticBodyMovedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
	{
	};
	struct BodySwitchStaticDynamicSignal : public hkSignal3<hknpWorld *,hknpBodyId,bool>
	{
	};
	struct BodyAttachToCompoundSignal : public hkSignal3<hknpWorld *,hknpBodyId,hknpBodyId>
	{
	};
	struct BodyDetachToCompoundSignal : public hkSignal3<hknpWorld *,hknpBodyId,hknpMotionId>
	{
	};
	struct BodyShapeSetSignal : public hkSignal3<hknpWorld *,hknpBodyId,hkRefPtr<hknpShape const > &>
	{
	};
	struct BodyChangedSignal : public hkSignal2<hknpWorld *,hknpBodyId>
	{
	};
	struct ConstraintBufferFullSignal : public hkSignal2<hknpWorld *,hknpConstraintManager *>
	{
	};
	struct ConstraintBufferChangedSignal : public hkSignal2<hknpWorld *,hknpConstraintManager *>
	{
	};
	struct ConstraintCreatedSignal : public hkSignal3<hknpWorld *,hknpConstraintCinfo const *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >
	{
	};
	struct ConstraintDestroyedSignal : public hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >
	{
	};
	struct ConstraintEnabledSignal : public hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >
	{
	};
	struct ConstraintDisabledSignal : public hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >
	{
	};
	struct ImmediateConstraintAddedSignal : public hkSignal2<hknpWorld *,hknpConstraint *>
	{
	};
	struct PreCollideSignal : public hkSignal2<hknpWorld *,hknpStepInput const &>
	{
	};
	struct PostCollideSignal : public hkSignal2<hknpWorld *,hknpSolverData *>
	{
	};
	struct PreSolveSignal : public hkSignal2<hknpWorld *,hknpSolverData *>
	{
	};
	struct PostSolveSignal : public hkSignal1<hknpWorld *>
	{
	};
	hknpWorldSignals::WorldDestroyedSignal m_worldDestroyed;
	hknpWorldSignals::WorldShiftedSignal m_worldShifted;
	hknpWorldSignals::BodyBufferFullSignal m_bodyBufferFull;
	hknpWorldSignals::BodyBufferChangedSignal m_bodyBufferChanged;
	hknpWorldSignals::BodyCreatedSignal m_bodyCreated;
	hknpWorldSignals::BodyAddedSignal m_bodyAdded;
	hknpWorldSignals::BodyRemovedSignal m_bodyRemoved;
	hknpWorldSignals::BodyDestroyedSignal m_bodyDestroyed;
	hknpWorldSignals::MotionBufferFullSignal m_motionBufferFull;
	hknpWorldSignals::MotionBufferChangedSignal m_motionBufferChanged;
	hknpWorldSignals::MotionCreatedSignal m_motionCreated;
	hknpWorldSignals::MotionDestroyedSignal m_motionDestroyed;
	hknpWorldSignals::StaticBodyMovedSignal m_staticBodyMoved;
	hknpWorldSignals::BodySwitchStaticDynamicSignal m_bodySwitchStaticDynamic;
	hknpWorldSignals::BodyAttachToCompoundSignal m_bodyAttached;
	hknpWorldSignals::BodyDetachToCompoundSignal m_bodyDetached;
	hknpWorldSignals::BodyShapeSetSignal m_bodyShapeChanged;
	hknpWorldSignals::BodyChangedSignal m_bodyChanged;
	hknpWorldSignals::ConstraintBufferFullSignal m_constraintBufferFull;
	hknpWorldSignals::ConstraintBufferChangedSignal m_constraintBufferChanged;
	hknpWorldSignals::ConstraintCreatedSignal m_constraintCreated;
	hknpWorldSignals::ConstraintDestroyedSignal m_constraintDestroyed;
	hknpWorldSignals::ConstraintEnabledSignal m_constraintEnabled;
	hknpWorldSignals::ConstraintDisabledSignal m_constraintDisabled;
	hknpWorldSignals::ImmediateConstraintAddedSignal m_immediateConstraintAdded;
	hknpWorldSignals::PreCollideSignal m_preCollide;
	hknpWorldSignals::PostCollideSignal m_postCollide;
	hknpWorldSignals::PreSolveSignal m_preSolve;
	hknpWorldSignals::PostSolveSignal m_postSolve;
};
class hknpWorld : public hkReferencedObject
{
public:
	enum SimulationStage {};
	hknpBodyManager m_bodyManager;
	hknpMotionManager m_motionManager;
	hknpConstraintManager m_constraintManager;
	hknpModifierManager* m_modifierManager;
	hkRefPtr<hkBlockStreamAllocator> m_persistentStreamAllocator;
	hkBlockStreamAllocator* m_stepLocalStreamAllocator;
	hknpSimulation* m_simulation;
	hknpSpaceSplitter* m_spaceSplitter;
	hknpBroadPhase* m_broadPhase;
	hkIntSpaceUtil m_intSpaceUtil;
	hkSimdFloat32 m_collisionTolerance;
	hknpCollisionCacheManager* m_collisionCacheManager;
	hknpCollisionDispatcher* m_collisionDispatcher;
	hknpCollisionQueryDispatcherBase* m_collisionQueryDispatcher;
	hkBool m_contactCachingEnabled;
	hkBlockStream<char> m_lastFrameContactData;
	hknpContactSolverType::Enum m_contactSolverType;
	hknpContactConstraintSolver* m_contactSolver;
	hknpConstraintAtomSolver* m_constraintAtomSolver;
	hknpSolverInfo m_solverInfo;
	hkBool m_enableSolverDynamicScheduling;
	hkArray<hknpSolverVelocity,hkContainerHeapAllocator> m_solverVelocities;
	hkArray<hknpSolverSumVelocity,hkContainerHeapAllocator> m_solverSumVelocities;
	hkBool m_deactivationEnabled;
	hknpDeactivationManager* m_deactivationManager;
	hkBool m_deleteCachesOnDeactivation;
	hknpWorldSignals m_signals;
	hkPrimaryCommandDispatcher* m_commandDispatcher;
	hkRefPtr<hkSecondaryCommandDispatcher> m_traceDispatcher;
	unsigned __int64 m_userData;
	hkVector4f m_gravity;
	hkRefPtr<hkReferencedObject> m_defaultModifierSet;
	hkRefPtr<hknpMaterialLibrary> m_materialLibrary;
	hkRefPtr<hknpMotionPropertiesLibrary> m_motionPropertiesLibrary;
	hkRefPtr<hknpBodyQualityLibrary> m_qualityLibrary;
	hkBitField m_dirtyMaterials;
	hkBitField m_dirtyQualities;
	hknpShapeManager m_shapeManager;
	hkRefPtr<hknpShapeTagCodec> m_shapeTagCodec;
	hknpNullShapeTagCodec* m_nullShapeTagCodec;
	hkRefPtr<hknpEventDispatcher> m_eventDispatcher;
	hkRefPtr<hknpInternalCommandProcessor> m_internalPhysicsCommandDispatcher;
	hkBool m_consistencyChecksEnabled;
	hknpPostCollideTask* m_postCollideTask;
	hknpPostSolveTask* m_postSolveTask;
	hkEnum<hknpWorld::SimulationStage,unsigned int> m_simulationStage;
	hknpSimulationContext* m_simulationContext;
	hknpActionManager* m_actionManager;
	hkEnum<hknpWorldCinfo::SimulationType,unsigned char> m_simulationType;
	hkBool m_mergeEventsBeforeDispatch;
	hkEnum<hknpWorldCinfo::LeavingBroadPhaseBehavior,unsigned char> m_leavingBroadPhaseBehavior;
	hknpThreadSafetyCheck m_threadSafetyCheck;
};
struct hknpConstraintIdDiscriminant
{
};
class hkaSkeleton : public hkReferencedObject
{
public:
	struct LocalFrameOnBone;
	struct Partition;
	hkStringPtr m_name;
	hkArray<short,hkContainerHeapAllocator> m_parentIndices;
	hkArray<hkaBone,hkContainerHeapAllocator> m_bones;
	hkArray<hkQsTransformf,hkContainerHeapAllocator> m_referencePose;
	hkArray<float,hkContainerHeapAllocator> m_referenceFloats;
	hkArray<hkStringPtr,hkContainerHeapAllocator> m_floatSlots;
	hkArray<hkaSkeleton::LocalFrameOnBone,hkContainerHeapAllocator> m_localFrames;
	hkArray<hkaSkeleton::Partition,hkContainerHeapAllocator> m_partitions;
};
struct hkpConstraintAtom
{
	enum AtomType {};
	enum SolvingMethod {};
	hkEnum<hkpConstraintAtom::AtomType,unsigned short> m_type;
};
struct hkpAngFrictionConstraintAtom : public hkpConstraintAtom
{
	unsigned char m_isEnabled;
	unsigned char m_firstFrictionAxis;
	unsigned char m_numFrictionAxes;
	float m_maxFrictionTorque;
	unsigned char m_padding[4];
};
struct hkpBallSocketConstraintAtom : public hkpConstraintAtom
{
	hkEnum<hkpConstraintAtom::SolvingMethod,unsigned char> m_solvingMethod;
	unsigned char m_bodiesToNotify;
	hkUFloat8 m_velocityStabilizationFactor;
	hkBool m_enableLinearImpulseLimit;
	float m_breachImpulse;
	float m_inertiaStabilizationFactor;
};
struct hkpConeLimitConstraintAtom : public hkpConstraintAtom
{
	enum MeasurementMode {};
	unsigned char m_isEnabled;
	unsigned char m_twistAxisInA;
	unsigned char m_refAxisInB;
	hkEnum<hkpConeLimitConstraintAtom::MeasurementMode,unsigned char> m_angleMeasurementMode;
	unsigned char m_memOffsetToAngleOffset;
	float m_minAngle;
	float m_maxAngle;
	float m_angularLimitsTauFactor;
	unsigned char m_padding[12];
};
class hkpConstraintData : public hkReferencedObject
{
public:
	virtual int getType() const = 0;
	unsigned __int64 m_userData;
};
struct hkpRagdollMotorConstraintAtom : public hkpConstraintAtom
{
	hkBool m_isEnabled;
	short m_initializedOffset;
	short m_previousTargetAnglesOffset;
	hkMatrix3f m_target_bRca;
	hkpConstraintMotor* m_motors[3];
};
struct hkpSetLocalTransformsConstraintAtom : public hkpConstraintAtom
{
	hkTransformf m_transformA;
	hkTransformf m_transformB;
};
struct hkpSetupStabilizationAtom : public hkpConstraintAtom
{
	hkBool m_enabled;
	unsigned char m_padding[1];
	float m_maxLinImpulse;
	float m_maxAngImpulse;
	float m_maxAngle;
};
struct hkpTwistLimitConstraintAtom : public hkpConstraintAtom
{
	unsigned char m_isEnabled;
	unsigned char m_twistAxis;
	unsigned char m_refAxis;
	float m_minAngle;
	float m_maxAngle;
	float m_angularLimitsTauFactor;
	unsigned char m_padding[12];
};
class hkpRagdollConstraintData : public hkpConstraintData
{
public:
	struct Atoms;
	struct Atoms
	{
		hkpSetLocalTransformsConstraintAtom m_transforms;
		hkpSetupStabilizationAtom m_setupStabilization;
		hkpRagdollMotorConstraintAtom m_ragdollMotors;
		hkpAngFrictionConstraintAtom m_angFriction;
		hkpTwistLimitConstraintAtom m_twistLimit;
		hkpConeLimitConstraintAtom m_coneLimit;
		hkpConeLimitConstraintAtom m_planesLimit;
		hkpBallSocketConstraintAtom m_ballSocket;
	};
	void setMotorsEnabled(hkpConstraintRuntime * runtimeIn, hkBool areEnabled);
	void setTargetRelativeOrientationOfBodies(hkRotationf const & target_bRa);
	hkpRagdollConstraintData::Atoms m_atoms;
};
class hkpConstraintMotor : public hkReferencedObject
{
public:
	enum MotorType {};
	hkEnum<hkpConstraintMotor::MotorType,signed char> m_type;
};
struct hkp2dAngConstraintAtom : public hkpConstraintAtom
{
	unsigned char m_freeRotationAxis;
	unsigned char m_padding[12];
};
struct hkpAngLimitConstraintAtom : public hkpConstraintAtom
{
	unsigned char m_isEnabled;
	unsigned char m_limitAxis;
	float m_minAngle;
	float m_maxAngle;
	float m_angularLimitsTauFactor;
};
struct hkpAngMotorConstraintAtom : public hkpConstraintAtom
{
	hkBool m_isEnabled;
	unsigned char m_motorAxis;
	short m_initializedOffset;
	short m_previousTargetAngleOffset;
	short m_correspondingAngLimitSolverResultOffset;
	float m_targetAngle;
	hkpConstraintMotor* m_motor;
	unsigned char m_padding[12];
};
class hkpLimitedHingeConstraintData : public hkpConstraintData
{
public:
	struct Atoms;
	struct Atoms
	{
		hkpSetLocalTransformsConstraintAtom m_transforms;
		hkpSetupStabilizationAtom m_setupStabilization;
		hkpAngMotorConstraintAtom m_angMotor;
		hkpAngFrictionConstraintAtom m_angFriction;
		hkpAngLimitConstraintAtom m_angLimit;
		hkp2dAngConstraintAtom m_2dAng;
		hkpBallSocketConstraintAtom m_ballSocket;
	};
	void setMotorEnabled(hkpConstraintRuntime * runtimeIn, hkBool isEnabled);
	hkpLimitedHingeConstraintData::Atoms m_atoms;
};
struct hknpImmediateConstraintIdDiscriminant
{
};
class hknpConstraint
{
public:
	enum FlagsEnum {};
	hknpBodyId m_bodyIdA;
	hknpBodyId m_bodyIdB;
	hkRefPtr<hkpConstraintData> m_data;
	hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> m_id;
	hkHandle<unsigned short,65535,hknpImmediateConstraintIdDiscriminant> m_immediateId;
	hkFlags<hknpConstraint::FlagsEnum,unsigned char> m_flags;
	unsigned char m_type;
	const hkpConstraintAtom* m_atoms;
	unsigned short m_sizeOfAtoms;
	unsigned short m_sizeOfSchemas;
	unsigned char m_numSolverResults;
	unsigned char m_numSolverElemTemps;
	unsigned short m_runtimeSize;
	hkpConstraintRuntime* m_runtime;
	unsigned __int64 m_userData;
};
typedef hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> hknpConstraintId;
int hknpRagdollMotorController::updateMotors()
{
    if (m_strength <= 0.0f && !m_motorsEnabled)
    {
        return 0;
    }
    int numEnabled = 0;
    int numBones = m_ragdoll->m_skeleton->m_bones.getSize();
    for (int i = 0; i < numBones; i++)
    {
        hknpConstraintId constraintId = m_ragdoll->getConstraintIdFromBoneIndex(i);
        if (constraintId.isValid())
        {
            hknpConstraint& constraint = m_ragdoll->m_world->m_constraintManager.m_constraintBuffer[constraintId.value()];
            hkpConstraintData* data = constraint.m_data;
            if (data)
            {
                switch (data->getType())
                {
                case 2:
                {
                    hkpLimitedHingeConstraintData* hinge = static_cast<hkpLimitedHingeConstraintData*>(data);
                    if (hinge->m_atoms.m_angMotor.m_motor)
                    {
                        if (m_strength <= 0.0f || m_boneStrengths[i] <= 0.0f)
                        {
                            if (hinge->m_atoms.m_angMotor.m_isEnabled)
                            {
                                hinge->setMotorEnabled(constraint.m_runtime, false);
                            }
                        }
                        else
                        {
                            hinge->setMotorEnabled(constraint.m_runtime, true);
                            hinge->m_atoms.m_angMotor.m_targetAngle = 0.0f;
                            numEnabled++;
                        }
                    }
                    break;
                }
                case 7:
                {
                    hkpRagdollConstraintData* ragdoll = static_cast<hkpRagdollConstraintData*>(data);
                    if (m_strength <= 0.0f || m_boneStrengths[i] <= 0.0f)
                    {
                        if (ragdoll->m_atoms.m_ragdollMotors.m_isEnabled)
                        {
                            ragdoll->setMotorsEnabled(constraint.m_runtime, false);
                        }
                    }
                    else
                    {
                        ragdoll->setMotorsEnabled(constraint.m_runtime, true);
                        ragdoll->setTargetRelativeOrientationOfBodies(hkRotationf::getIdentity());
                        numEnabled++;
                    }
                    break;
                }
                }
            }
        }
    }
    m_motorsEnabled = !(m_strength <= 0.0f);
    return numEnabled;
}
}   // namespace f4m_141a748f0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141a74ab0
namespace f4m_141a74ab0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void FUN_141a74ab0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141a74ab0

// @f4 0x141a74b00
namespace f4m_141a74b00 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void FUN_141a74620(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141a74b00(hkObj* self, uint32_t flags) {
    FUN_141a74620(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x48 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141a74b00
