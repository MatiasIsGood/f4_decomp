// src/f4staging/f4blk_141e10000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <float.h>
#include <emmintrin.h>
#include "BSFixedString.h"
#include <xmmintrin.h>
#include "BSTArray.h"
#include <intrin.h>
#include <type_traits>

// @f4 0x141e17030
namespace f4m_141e17030 {
class bhkQuadOrientationController;

bool FUN_141e17030(const bhkQuadOrientationController*)
{
    return true;
}
}   // namespace f4m_141e17030

// @f4 0x141e17040
namespace f4m_141e17040 {
class bhkICharOrientationController
{
public:
    virtual ~bhkICharOrientationController();

private:
    virtual void ResetSupportImpl() = 0;
};

class bhkQuadOrientationController : public bhkICharOrientationController
{
private:
    void ResetSupportImpl() override;
    void ClearSupportHeight();

    enum { NUM_SUPPORT_POINTS = 4 };
    hkVector4f m_supportSearchPoints[NUM_SUPPORT_POINTS];
    hkVector4f m_localSupportPoints[NUM_SUPPORT_POINTS];
    hkVector4f m_supportPointSums[NUM_SUPPORT_POINTS];
    unsigned int m_supportPointCounts[NUM_SUPPORT_POINTS];
};

// src: PC_PDB_2019 0x141e17040
void bhkQuadOrientationController::ClearSupportHeight()
{
    for (int i = 0; i < NUM_SUPPORT_POINTS; ++i)
    {
        m_supportPointSums[i].setAll(FLT_MIN);
        m_supportPointCounts[i] = 0;
    }
}
}   // namespace f4m_141e17040

// @f4 0x141e170d0
namespace f4m_141e170d0 {
extern "C" float DAT_142c48d60;

extern "C" bool FUN_141e170d0(void* self, uint32_t index, __m128* out)
{
    uint8_t* base = reinterpret_cast<uint8_t*>(self);
    uint64_t offset = (static_cast<uint64_t>(index) + 9) * 2;
    __m128 value = *reinterpret_cast<__m128*>(base + offset * 8);
    *out = value;

    uint32_t count = *reinterpret_cast<uint32_t*>(base + static_cast<uint64_t>(index) * 4 + 0xD0);
    if (count > 1) {
        __m128 scale = _mm_set1_ps(DAT_142c48d60 / static_cast<float>(count));
        *out = _mm_mul_ps(scale, value);
    }
    return count != 0;
}
}   // namespace f4m_141e170d0

// @f4 0x141e17b00
namespace f4m_141e17b00 {
// Four-float SIMD vector.
struct hkVector4
{
	__m128 m_quad;
};

// BSFixedString::QLength
unsigned int FUN_141b42170(const BSFixedString* str);

// Scene graph object: only the name and local translation are read here.
struct NiAVObject
{
	char pad00[0x10];
	BSFixedString name;		// 10
	char pad18[0x10];
	float translate[3];		// 28
};

// Receives the four stability points, already in Havok units.
struct StabilityPoints
{
	char pad00[0x50];
	hkVector4 front;	// 50
	hkVector4 back;		// 60
	hkVector4 left;		// 70
	hkVector4 right;	// 80
};

// The lambda's captures.
struct StabilityPointVisitor
{
	StabilityPoints* points;
};

extern const float DAT_1465772b0;			// fBS2HkScaleSC
extern BSFixedString DAT_1465772b8;			// StabilityFrontC
extern BSFixedString DAT_1465772c0;			// StabilityBackC
extern BSFixedString DAT_1465772c8;			// StabilityLeftC
extern BSFixedString DAT_1465772d0;			// StabilityRightC

// Scene visitor: when the object is one of the named stability nodes, stores its translation
// scaled to Havok units in the matching slot. Always continues the visit.
// src: PC_PDB_2019 0x141e17b00
int FUN_141e17b00(StabilityPointVisitor* self, NiAVObject* const& object)
{
	if (object && FUN_141b42170(&object->name))
	{
		hkVector4 pos;
		pos.m_quad.m128_f32[0] = object->translate[0] * DAT_1465772b0;
		pos.m_quad.m128_f32[1] = object->translate[1] * DAT_1465772b0;
		pos.m_quad.m128_f32[2] = object->translate[2] * DAT_1465772b0;
		pos.m_quad.m128_f32[3] = 0.0f;
		if (object->name.pData == DAT_1465772b8.pData)
		{
			self->points->front.m_quad = pos.m_quad;
		}
		else if (object->name.pData == DAT_1465772c0.pData)
		{
			self->points->back.m_quad = pos.m_quad;
		}
		else if (object->name.pData == DAT_1465772c8.pData)
		{
			self->points->left.m_quad = pos.m_quad;
		}
		else if (object->name.pData == DAT_1465772d0.pData)
		{
			self->points->right.m_quad = pos.m_quad;
		}
	}
	return 1;
}
}   // namespace f4m_141e17b00

// @f4 0x141e17c10
namespace f4m_141e17c10 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int FUN_141e17b00(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int FUN_141e17c10(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = FUN_141e17b00(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_141e17c10

// @f4 0x141e17d30
namespace f4m_141e17d30 {
struct hknpBSWorld;

struct Collector
{
    void* m0;
    int m8;
    uint8_t padc[0x4];
    __m128 m10;
    __m128 m20;
    __m128 m30;
    int m40;
    uint8_t pad44[0x4];
    int m48;
    unsigned short m4c;
    uint8_t pad4e[0x2];
    unsigned int m50;
    int m54;
    void* m58;
    int m60;
    unsigned short m64;
    uint8_t pad66[0x2];
    unsigned int m68;
    int m6c;
    void* m70;
    void* m78;
    unsigned char m80;
    uint8_t pad81[0xf];
    void* m90;
    float m98;
};

extern __m128 DAT_143828670;
extern unsigned char DAT_142c4a7d8[];
extern unsigned char DAT_142c4a818[];
extern unsigned char DAT_142e9a9c8[];

Collector* FUN_141e17d30(Collector* apThis, void* arWorld, float aMoveMassLimit)
{
    apThis->m0 = DAT_142c4a7d8;
    apThis->m8 = 0;
    apThis->m10 = DAT_143828670;
    apThis->m0 = DAT_142c4a818;
    apThis->m78 = 0;
    (&apThis->m40)[0] = 0x7f7fffee;
    apThis->m20 = _mm_setzero_ps();
    apThis->m30 = _mm_setzero_ps();
    (&apThis->m48)[0] = 0x7fffffff;
    apThis->m50 = 0xffffffff;
    (&apThis->m4c)[0] = 0xffff;
    apThis->m54 = 0;
    apThis->m58 = 0;
    apThis->m60 = 0x7fffffff;
    apThis->m68 = 0xffffffff;
    (&apThis->m64)[0] = 0xffff;
    apThis->m6c = 0;
    apThis->m70 = 0;
    apThis->m10 = DAT_143828670;
    (&apThis->m78)[0] = 0;
    apThis->m20 = _mm_setzero_ps();
    (&apThis->m40)[0] = 0x7f7fffee;
    apThis->m30 = _mm_setzero_ps();
    (&apThis->m48)[0] = 0x7fffffff;
    apThis->m50 = 0xffffffff;
    (&apThis->m4c)[0] = 0xffff;
    apThis->m54 = 0;
    apThis->m58 = 0;
    apThis->m60 = 0x7fffffff;
    apThis->m68 = 0xffffffff;
    (&apThis->m64)[0] = 0xffff;
    apThis->m6c = 0;
    apThis->m70 = 0;
    apThis->m80 = 0;
    (&apThis->m98)[0] = aMoveMassLimit;
    (&apThis->m90)[0] = arWorld;
    (&apThis->m0)[0] = DAT_142e9a9c8;
    return apThis;
}
}   // namespace f4m_141e17d30

// @f4 0x141e17e20
namespace f4m_141e17e20 {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char DAT_142c4a7c0[];
}

void FUN_141e17e20(void* self)
{
    *(void**)self = DAT_142c4a7c0;
}
}   // namespace f4m_141e17e20

// @f4 0x141e17e30
namespace f4m_141e17e30 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_141e17e30(void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, true);
}
}   // namespace f4m_141e17e30

// @f4 0x141e17e70
namespace f4m_141e17e70 {
extern const void* const DAT_142e9a8c8[];
void FUN_141d9fa00(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI bhkQuadOrientationController; REASONED; destroys the object and conditionally releases its storage.
void* DeletebhkQuadOrientationController(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142e9a8c8;
    FUN_141d9fa00(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, true);
    }
    return object;
}
}   // namespace f4m_141e17e70

// @f4 0x141e17ed0
namespace f4m_141e17ed0 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t DAT_142c4a7c0[];
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * FUN_141e17ed0(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(DAT_142c4a7c0);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x90));
  }
  return argument1;
}
}   // namespace f4m_141e17ed0

// @f4 0x141e17f30
#pragma push_macro("hkSse_floatTwo")
namespace f4m_141e17f30 {
#define hkSse_floatTwo DAT_142db9e90
#undef hkSse_floatTwo


// src: PC_PDB_2019 collision result layout and member names.
struct hknpBodyId
{
    int m_value;
};

class hknpCollisionQueryType
{
public:
    enum Enum
    {
        UNDEFINED
    };
};

struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId m_bodyId;
        hkUint32 m_shapeKey;
        hkUint32 m_materialId;
        hkPadSpu<hkUint32> m_collisionFilterInfo;
        hkUint64 m_userData;
    };

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    hknpCollisionQueryType::Enum m_queryType;
    hkPadSpu<hkUint32> m_hitResult;
};

// src: RTTI collector type and PC_PDB_2019 callee signature.
class hknpClosestHitCollector
{
public:
    virtual void addHit(const hknpCollisionResult& arHit);

private:
    std::aligned_storage<0x28, 8>::type m_queryCollectorState;
    hknpCollisionResult m_hit;
};

// src: PC_PDB_2019 callee names.
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

// src: reasoned names from the physics body and motion lookups.
struct hknpBody
{
    enum Flags
    {
        NON_DYNAMIC = 0x05,
        TRIGGER_VOLUME = 0x10
    };

    hkTransformf m_transform;
    hkFlags<Flags, hkUint32> m_flags;

    hkBool32 isTriggerVolume() const { return m_flags.anyIsSet(TRIGGER_VOLUME); }
    hkBool32 isStaticOrKeyframed() const { return m_flags.anyIsSet(NON_DYNAMIC); }
    hkUint32 m_collisionFilterInfo;
    const class hknpShape* m_shape;
    hkUint64 m_userData;
    hknpBodyId m_id;
    hknpBodyId m_nextAttachedBodyId;
    hkUint32 m_broadPhaseId;
    hkUint32 m_materialInfo;
    hkPadSpu<int> m_motionId;
    std::aligned_storage<0x24, 4>::type m_bodyState;
};

struct hknpMotion
{
    hkVector4f m_centerOfMass;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertiaAndMass[4];
    std::aligned_storage<0x58, 8>::type m_motionState;
};

// src: reasoned name for scoped access to the world buffers.
class hknpScopedReadAccess
{
public:
    explicit hknpScopedReadAccess(hknpThreadSafetyCheck& check) : m_check(check)
    {
        m_check.acquireReadAccess();
    }

    ~hknpScopedReadAccess() { m_check.releaseReadAccess(); }

private:
    hknpThreadSafetyCheck& m_check;
};

class hknpWorld
{
public:
    const hknpBody& getBody(hknpBodyId bodyId)
    {
        hknpScopedReadAccess readAccess(m_threadSafetyCheck);
        return m_bodies[bodyId.m_value];
    }

    __forceinline const hknpMotion& getMotion(hkPadSpu<int> motionId)
    {
        hknpScopedReadAccess readAccess(m_threadSafetyCheck);
        return m_motions[motionId.val()];
    }

private:
    std::aligned_storage<0x20, 8>::type m_worldState;
    hknpBody* m_bodies;
    std::aligned_storage<0xB8, 8>::type m_bodyManagerState;
    hknpMotion* m_motions;
    std::aligned_storage<0x5A8, 8>::type m_simulationState;
    hknpThreadSafetyCheck m_threadSafetyCheck;
};

class bhkWorld
{
public:
    hknpWorld* getWorld() const { return m_world; }

private:
    std::aligned_storage<0x60, 8>::type m_wrapperState;
    hknpWorld* m_world;
};

namespace
{
// src: reasoned names for the collision layers filtered by this collector.
enum CollisionLayer
{
    LAYER_MASK = 0x7F,
    CLUTTER = 4,
    WEAPON = 5,
    PROJECTILE = 6,
    LARGE_CLUTTER = 0x1D,
    CHARACTER_CONTROLLER = 0x1E,
    BIPED_NO_CONTROLLER = 0x21
};

class hknpBSQuadOrientationCollector : public hknpClosestHitCollector
{
public:
    virtual void addHit(const hknpCollisionResult& arHit);

private:
    const bhkWorld* m_world;
    float m_minimumSupportMass;
};

// src: PC_PDB_2019 0x141e17f30
void hknpBSQuadOrientationCollector::addHit(const hknpCollisionResult& arHit)
{
    const hkPadSpu<hkUint32> filterInfo = arHit.m_hitBodyInfo.m_collisionFilterInfo;
    const hknpBody& body = m_world->getWorld()->getBody(arHit.m_hitBodyInfo.m_bodyId);
    if (body.isTriggerVolume())
        return;

    switch (static_cast<CollisionLayer>(filterInfo.val() & LAYER_MASK))
    {
    case CLUTTER:
    case WEAPON:
    case PROJECTILE:
    case LARGE_CLUTTER:
    {
        const hknpMotion& motion = m_world->getWorld()->getMotion(body.m_motionId);
        hkVector4f inverseInertiaAndMass;
        inverseInertiaAndMass.load<4>(motion.m_inverseInertiaAndMass);
        hkSimdFloat32 mass;
        mass.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(inverseInertiaAndMass.getComponent<3>());
        const float supportMass = mass.getReal();
        if (body.isStaticOrKeyframed() || supportMass > m_minimumSupportMass)
            hknpClosestHitCollector::addHit(arHit);
        return;
    }
    case CHARACTER_CONTROLLER:
    case BIPED_NO_CONTROLLER:
        return;
    default:
        hknpClosestHitCollector::addHit(arHit);
        return;
    }
}
}
}   // namespace f4m_141e17f30
#pragma pop_macro("hkSse_floatTwo")
