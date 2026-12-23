// src/f4staging/f4blk_140fd0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"

// @f4 0x140fd75f0
namespace f4m_140fd75f0 {
// Reports whether the object's sound handle is still valid.  src: traced callee
extern "C" bool FUN_140fd76b0(void* pObject);
// Reports whether the object may play its sound.  src: traced callee
extern "C" bool FUN_140fd7790(void* pObject);
// Reports whether the attached object is ready.  src: traced callee
extern "C" bool FUN_1401cc6c0(void* pObject);
// Reports whether the object may start its sound.  src: traced callee
extern "C" bool FUN_1400f73a0(void* pManager, void* pObject, bool bFlag);
// Starts the object's sound.  src: traced callee
extern "C" void FUN_140d60040(void* pManager, void* pObject);

// The sound manager.  src: data in the executable
extern "C" void* DAT_145aa4288;
// The sound starter.  src: data in the executable
extern "C" void* DAT_145ac64f0;

// The object that owns the sound state.  src: reasoned name
struct Object {
    uint8_t m_pad00[0x10];
    uint32_t m_uFlags10;        // +0x10
    uint8_t m_pad14[0xa4];
    void* m_pFieldB8;           // +0xb8
    uint8_t m_padC0[0x20];
    void* m_pFieldE0;           // +0xe0
    uint8_t m_padE8[0x110];
    void* m_pField1F8;          // +0x1f8
    uint8_t m_pad200[0x60];
    uint64_t m_uFlags260;       // +0x260
};

// Tells whether the object's sound should start now.  src: reasoned name
bool FUN_140fd75f0(Object* self)
{
    uint8_t bit8 = (uint8_t)(self->m_uFlags260 >> 8) & 1;
    if (bit8 != 0)
        return true;

    uint8_t bit0b = (uint8_t)(self->m_uFlags10 >> 0xb) & 1;
    if (bit0b != 0)
        return false;

    if (self->m_pFieldE0 == NULL)
        return false;

    if (!FUN_140fd76b0(self))
        return false;

    if (!FUN_140fd7790(self))
        return false;

    if (self->m_pField1F8 != NULL && !FUN_1401cc6c0(self->m_pField1F8))
        return false;

    if (!FUN_1400f73a0(DAT_145aa4288, self->m_pFieldB8, true))
        return false;

    uint8_t bit2a = (uint8_t)(self->m_uFlags260 >> 0x2a) & 1;
    if (bit2a != 0)
        return false;

    FUN_140d60040(DAT_145ac64f0, self);
    self->m_uFlags260 |= 0x40000000000;

    return false;
}
}   // namespace f4m_140fd75f0

// @f4 0x140fd76b0
namespace f4m_140fd76b0 {
class NiAVObject;
class QueuedFile;

class Projectile
{
public:
    virtual void Vf000();
    virtual void Vf001();
    virtual void Vf002();
    virtual void Vf003();
    virtual void Vf004();
    virtual void Vf005();
    virtual void Vf006();
    virtual void Vf007();
    virtual void Vf008();
    virtual void Vf009();
    virtual void Vf010();
    virtual void Vf011();
    virtual void Vf012();
    virtual void Vf013();
    virtual void Vf014();
    virtual void Vf015();
    virtual void Vf016();
    virtual void Vf017();
    virtual void Vf018();
    virtual void Vf019();
    virtual void Vf020();
    virtual void Vf021();
    virtual void Vf022();
    virtual void Vf023();
    virtual void Vf024();
    virtual void Vf025();
    virtual void Vf026();
    virtual void Vf027();
    virtual void Vf028();
    virtual void Vf029();
    virtual void Vf030();
    virtual void Vf031();
    virtual void Vf032();
    virtual void Vf033();
    virtual void Vf034();
    virtual void Vf035();
    virtual void Vf036();
    virtual void Vf037();
    virtual void Vf038();
    virtual void Vf039();
    virtual void Vf040();
    virtual void Vf041();
    virtual void Vf042();
    virtual void Vf043();
    virtual void Vf044();
    virtual void Vf045();
    virtual void Vf046();
    virtual void Vf047();
    virtual void Vf048();
    virtual void Vf049();
    virtual void Vf050();
    virtual void Vf051();
    virtual void Vf052();
    virtual void Vf053();
    virtual void Vf054();
    virtual void Vf055();
    virtual void Vf056();
    virtual void Vf057();
    virtual void Vf058();
    virtual void Vf059();
    virtual void Vf060();
    virtual void Vf061();
    virtual void Vf062();
    virtual void Vf063();
    virtual void Vf064();
    virtual void Vf065();
    virtual void Vf066();
    virtual void Vf067();
    virtual void Vf068();
    virtual void Vf069();
    virtual void Vf070();
    virtual void Vf071();
    virtual void Vf072();
    virtual void Vf073();
    virtual void Vf074();
    virtual void Vf075();
    virtual void Vf076();
    virtual void Vf077();
    virtual void Vf078();
    virtual void Vf079();
    virtual void Vf080();
    virtual void Vf081();
    virtual void Vf082();
    virtual void Vf083();
    virtual void Vf084();
    virtual void Vf085();
    virtual void Vf086();
    virtual void Vf087();
    virtual void Vf088();
    virtual void Vf089();
    virtual void Vf090();
    virtual void Vf091();
    virtual void Vf092();
    virtual void Vf093();
    virtual void Vf094();
    virtual void Vf095();
    virtual void Vf096();
    virtual void Vf097();
    virtual void Vf098();
    virtual void Vf099();
    virtual void Vf100();
    virtual void Vf101();
    virtual void Vf102();
    virtual void Vf103();
    virtual void Vf104();
    virtual void Vf105();
    virtual void Vf106();
    virtual void Vf107();
    virtual void Vf108();
    virtual void Vf109();
    virtual void Vf110();
    virtual void Vf111();
    virtual void Vf112();
    virtual void Vf113();
    virtual void Vf114();
    virtual void Vf115();
    virtual void Vf116();
    virtual void Vf117();
    virtual void Vf118();
    virtual void Vf119();
    virtual void Vf120();
    virtual void Vf121();
    virtual void Vf122();
    virtual void Vf123();
    virtual void Vf124();
    virtual void Vf125();
    virtual void Vf126();
    virtual void Vf127();
    virtual void Vf128();
    virtual void Vf129();
    virtual void Vf130();
    virtual void Vf131();
    virtual void Vf132();
    virtual void Vf133();
    virtual NiAVObject* Vf134(bool abArg);
    virtual void Vf135();
    virtual void Vf136();
    virtual void Vf137();
    virtual void Vf138();
    virtual void Vf139();
    virtual NiAVObject* Get3D() const;
    uint8_t pad008[0x1e0 - 8];
    QueuedFile* spProjectileDBFiles;
    uint8_t pad1e8[0x268 - 0x1e8];
    bool bArtRequested;
    bool bAnimationsLoaded;
    uint8_t pad26a[6];
protected:
    bool GetProjectileArtReady();
private:
    void RequestArt();
};

// src: PC_PDB_2019 0x140fd76b0
bool Projectile::GetProjectileArtReady()
{
    bool bReady = (!spProjectileDBFiles && bArtRequested) || Get3D();
    if (!bReady)
    {
        if (!bArtRequested)
            RequestArt();
        else if (spProjectileDBFiles && bAnimationsLoaded && Vf134(false))
            bReady = true;
    }
    return bReady;
}
}   // namespace f4m_140fd76b0

// @f4 0x140fd7750
namespace f4m_140fd7750 {
struct Name { int FUN_141b42170(); };
struct Data { char pad[0xc0]; unsigned int flags; char pad2[0x94]; Name name; };
struct Obj {
    char pad[0xe0]; Data* data;
    bool FUN_140fd7750();
};
bool Obj::FUN_140fd7750() {
    Data* d = data;
    return (static_cast<unsigned char>(d->flags >> 3) & 1) && d->name.FUN_141b42170() != 0;
}
}   // namespace f4m_140fd7750

// @f4 0x140fd7790
namespace f4m_140fd7790 {
// src: PC_PDB_2019 0x140fd7790 (declaration types; members are read and written at byte offsets)

uint32_t FUN_141b42170(uint8_t*);
uint8_t* FUN_141b94b00(uint8_t*);

struct Vol140fd7790_c_uint32_t
{
    uint8_t pad0[0xc];
    uint32_t volatile f;
};

bool FUN_140fd7790(uint8_t* self)
{
    uint8_t* v0;
    uint64_t t0;
    uint32_t r1;
    uint64_t t2;
    uint64_t t3;
    uint8_t* r4;
    uint64_t t5;
    int32_t r6;
    t0 = *(uint64_t*)(self + 0xe0);
    if (((uint8_t)((uint8_t)(*(uint32_t*)((uint8_t*)(uint8_t*)t0 + 0xc0) >> (uint8_t)0x3) & (uint8_t)0x1) != (uint8_t)0x0)) {
        r1 = FUN_141b42170((uint8_t*)(t0 + (uint64_t)0x158));
        if ((r1 != 0)) {
            if ((*(uint64_t*)(self + 0x1e8) != (uint64_t)0)) {
                if ((*(uint64_t*)(self + 0x1f0) == (uint64_t)0)) {
                    uint32_t tt = ((Vol140fd7790_c_uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0x1e8)))->f & 0x70000000;
                    if (((tt - 0x30000000) & 0xefffffff) == 0) {
                        t2 = *(uint64_t*)(self + 0x1e8);
                        t3 = *(uint64_t*)((uint8_t*)(uint8_t*)t2 + 0x20);
                        r4 = FUN_141b94b00((uint8_t*)t3);
                        t5 = *(uint64_t*)(self + 0x1f0);
                        if ((t5 != (uint64_t)r4)) {
                            if (((uint64_t)r4 != (uint64_t)0)) {
                                _InterlockedIncrement((long*)(r4 + 0x8));
                                v0 = r4;
                            } else {
                                v0 = 0;
                            }
                            *(uint64_t*)(self + 0x1f0) = (uint64_t)v0;
                            if ((t5 != (uint64_t)0)) {
                                r6 = _InterlockedExchangeAdd((long*)((uint8_t*)(uint8_t*)t5 + 0x8), -1);
                                if ((((uint32_t)r6 - 1) == 0)) {
                                    ((void (*)(uint64_t))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t5) + 0x8))(t5);
                                }
                            }
                        }
                        return true;
                    } else {
                        return false;
                    }
                } else {
                    return false;
                }
            } else {
                return true;
            }
        } else {
            return true;
        }
    } else {
        return true;
    }
}
}   // namespace f4m_140fd7790

// @f4 0x140fd7840
namespace f4m_140fd7840 {
class ArrowProjectile;

bool FUN_140fd7840(const ArrowProjectile*)
{
    return false;
}
}   // namespace f4m_140fd7840

// @f4 0x140fd7ad0
namespace f4m_140fd7ad0 {
struct Record_140fd7ad0 { unsigned char unknown[0x269]; bool enabled; };

void FUN_140fd7ad0(Record_140fd7ad0* self)
{
    if (self)
        self->enabled = true;
}
}   // namespace f4m_140fd7ad0

// @f4 0x140fd7af0
namespace f4m_140fd7af0 {
extern "C" {
bool FUN_14006d2f0(const void*);
void* FUN_14006b1f0();
bool FUN_140070090(void*, void*, void*);
float FUN_14006d1d0(const void*);
}

struct ActorValueSingleton {
    uint8_t pad0[0xd8];
    void* healthAV;
};

struct EffectSetting {
    uint8_t pad0[0x70];
    uint32_t flags70;
    uint8_t pad74[0x58];
    float weightCC;
    uint8_t padD0[8];
    void* primaryAV;
    uint8_t padE0[0x18];
    void* secondaryAV;
    bool IsDetrimental() const { return (flags70 >> 2) & 1; }
};

struct EffectItem {
    uint8_t pad0[0x10];
    EffectSetting* setting;
};

struct DamageVisitor {
    uint64_t pad0;
    float total;
    uint32_t padC;
    void* target;
    void* caster;
};

extern "C" int32_t FUN_140fd7af0(DamageVisitor* self, EffectItem* eff) {
    if (FUN_14006d2f0(eff)) {
        EffectSetting* es = eff->setting;
        if (es->IsDetrimental()) {
            void* av = es->primaryAV;
            if (((ActorValueSingleton*)FUN_14006b1f0())->healthAV == av &&
                FUN_140070090(eff->setting, self->caster, self->target)) {
                float cur1 = self->total;
                self->total = FUN_14006d1d0(eff) + cur1;
            }
            void* av2 = eff->setting->secondaryAV;
            if (((ActorValueSingleton*)FUN_14006b1f0())->healthAV == av2 &&
                FUN_140070090(eff->setting, self->caster, self->target)) {
                float cur = self->total;
                EffectSetting* es2 = eff->setting;
                float weight = es2->secondaryAV ? es2->weightCC : 0.0f;
                self->total = FUN_14006d1d0(eff) * weight + cur;
            }
        }
    }
    return 1;
}
}   // namespace f4m_140fd7af0

// @f4 0x140fd7c40
namespace f4m_140fd7c40 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140fd7c40(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_140fd7c40

// @f4 0x140fd7c70
namespace f4m_140fd7c70 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140fd7c70(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_140fd7c70

// @f4 0x140fd7cd0
namespace f4m_140fd7cd0 {
extern "C" uint32_t DAT_145b02960;

class hkcdVertex : public hkVector4f {};

struct hkRelArrayVertices {
    uint16_t m_size;
    uint16_t m_offset;

    __forceinline const hkcdVertex* begin() const
    {
        return reinterpret_cast<const hkcdVertex*>(reinterpret_cast<const uint8_t*>(this) + m_offset);
    }
};

class __declspec(align(16)) hknpShape : public hkReferencedObject {
public:
    uint16_t m_flags;
    uint8_t m_numShapeKeyBits;
    uint8_t m_dispatchType;
    float m_convexRadius;
    uint64_t m_userData;
    void* m_properties;

    __forceinline const class hknpConvexShape* asConvexShape() const
    {
        return (m_flags & 1) ? reinterpret_cast<const class hknpConvexShape*>(this) : 0;
    }
};

class hknpConvexShape : public hknpShape {
public:
    __declspec(align(16)) hkRelArrayVertices m_vertices;
};

struct hknpBodyId {
    uint32_t m_serialAndIndex;

    static __forceinline hknpBodyId invalid()
    {
        hknpBodyId id;
        id.m_serialAndIndex = 0x7fffffff;
        return id;
    }
};

struct hkAabb16 {
    uint16_t m_min[4];
    uint16_t m_max[4];
};

class hknpBody {
public:
    hkTransformf m_transform;
    uint32_t m_flags;
    uint32_t m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id;
};

struct hknpQueryFilterData {
    uint16_t m_materialId;
    uint32_t m_collisionFilterInfo;
    uint64_t m_userData;
};

struct hknpCollisionQuery {
    hkPadSpu<void*> m_filter;
    hknpQueryFilterData m_filterData;
    uint8_t m_levelOfDetail;
};

struct hknpClosestPointsQuery : public hknpCollisionQuery {
    hkPadSpu<const hknpShape*> m_shape;
    hkPadSpu<float> m_maxDistance;
    hkPadSpu<const hknpBody*> m_body;
};

struct hknpShapeKeyPath {
    uint32_t m_key;
    int32_t m_size;
};

struct hknpShapeQueryInfo {
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const void*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<uint32_t> m_shapeIsScaled;
    hkPadSpu<uint32_t> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionResult {
    struct BodyInfo {
        hknpBodyId m_bodyId;
        uint16_t m_shapeMaterialId;
        hkPadSpu<uint32_t> m_shapeKey;
        hkPadSpu<uint32_t> m_shapeCollisionFilterInfo;
        hkPadSpu<uint64_t> m_shapeUserData;

        __forceinline BodyInfo()
        {
            m_bodyId.m_serialAndIndex = 0x7fffffff;
            m_shapeMaterialId = 0xffff;
            m_shapeKey = 0xffffffff;
            m_shapeCollisionFilterInfo = 0;
            m_shapeUserData = 0;
        }
    };

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    uint64_t m_queryType;

    __forceinline hknpCollisionResult()
    {
        m_position.setZero();
        m_normal.setZero();
        m_queryType = 4;
    }
};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
    virtual void reset();
    virtual void addHit(const hknpCollisionResult& hit);
    int32_t m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

namespace hkcdGsk {
    enum GetClosestPointStatus { STATUS_OK = 0 };
    struct GetClosestPointInput {
        hkTransformf m_aTb;
        hkPadSpu<uint32_t> m_handlePenetration;
        hkSimdFloat32 m_coreCollisionTolerance;
        hkPadSpu<float> m_terminationGrowthRate;

        __forceinline GetClosestPointInput()
        {
            m_handlePenetration = 0;
            m_coreCollisionTolerance = hkSimdFloat32::fromFloat(3.40282e+38f);
            m_terminationGrowthRate = 1.4f;
        }
    };
    struct Cache {
        uint8_t m_vertexIds[4];
        uint8_t m_dimAb;

        __forceinline void initEmpty()
        {
            *reinterpret_cast<uint32_t*>(m_vertexIds) = 0;
            m_dimAb = 0x41;
        }
    };
    struct GetClosestPointOutput {
        hkSimdFloat32 m_distance;
        hkVector4f m_normalInA;
        hkVector4f m_pointAinA;
    };
    GetClosestPointStatus __cdecl getClosestPoint(
        const hkcdVertex* vertsA, int numVertsA,
        const hkcdVertex* vertsB, int numVertsB,
        const GetClosestPointInput& input, Cache* __restrict cache, GetClosestPointOutput& output);
}

class hkLifoAccess : public hkLifoAllocator {
public:
    __forceinline void* alloc128(int numBytes)
    {
        void* next = static_cast<char*>(m_cur) + numBytes;
        if (numBytes <= m_slabSize && hkUlong(next) <= hkUlong(m_end)) {
            void* ret = m_cur;
            m_cur = next;
            return ret;
        }
        return allocateFromNewSlab(numBytes);
    }
};

static __forceinline const hkcdVertex* AllocScaledVerts(const hknpShapeQueryInfo& info, const hkcdVertex* verts, int numVerts)
{
    hkLifoAccess* lifo = static_cast<hkLifoAccess*>(TlsGetValue(DAT_145b02960));
    int numBytes = (numVerts * static_cast<int>(sizeof(hkcdVertex)) + 127) & ~127;
    hkcdVertex* scaled = static_cast<hkcdVertex*>(lifo->alloc128(numBytes));
    for (int i = 0; i < numVerts; i++) {
        const hkcdVertex& src = verts[i];
        hkcdVertex& dst = scaled[i];
        hkVector4f v;
        v.setAddMul(info.m_shapeScaleOffset, info.m_shapeScale, src);
        dst.setXYZ_W(v, src);
    }
    return scaled;
}

static __forceinline void FreeScaledVerts(const hkcdVertex* verts, int numVerts)
{
    int numBytes = (numVerts * static_cast<int>(sizeof(hkcdVertex)) + 127) & ~127;
    hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(DAT_145b02960));
    lifo->fastBlockFree(const_cast<hkcdVertex*>(verts), numBytes);
}

extern "C" const hkVector4f DAT_143828470;
extern "C" const hkVector4f DAT_1438286b0;
extern "C" const hkVector4f DAT_143828480;
extern "C" const hkVector4f DAT_143828660;
extern "C" const float DAT_142c4cfe0;

extern "C" const __m128 DAT_142db9ea0;
extern "C" const __m128 DAT_142db9eb0;

static __forceinline void Dot3_3vs3(const hkVector4f& a0, const hkVector4f& b0, const hkVector4f& a1, const hkVector4f& b1,
                                    const hkVector4f& a2, const hkVector4f& b2, hkVector4f& dotsOut)
{
    hkVector4f c0; c0.setMul(a0, b0);
    hkVector4f c1; c1.setMul(a1, b1);
    hkVector4f c2; c2.setMul(a2, b2);
    {
        const __m128 tmp = _mm_unpacklo_ps(c0.m_quad, c1.m_quad);
        const __m128 tmp2 = _mm_unpackhi_ps(c0.m_quad, c1.m_quad);
        c0.m_quad = _mm_movelh_ps(tmp, c2.m_quad);
        c1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(c0.m_quad, tmp), c2.m_quad, _MM_SHUFFLE(3, 1, 1, 0));
        c2.m_quad = _mm_shuffle_ps(tmp2, c2.m_quad, _MM_SHUFFLE(3, 2, 1, 0));
    }
    hkVector4f s; s.setAdd(c0, c1);
    dotsOut.setAdd(s, c2);
}


struct hknpCollisionQueryContext;

namespace anon_140fd7cd0 {
namespace hknpClosestPointFuncs {

// src: PC_PDB_2019 0x140fd7cd0
void convexVsConvex(hknpCollisionQueryContext* queryContext,
                    const hknpClosestPointsQuery& query,
                    const hknpShapeQueryInfo& queryShapeInfo,
                    const hknpShape* targetShape,
                    const hknpQueryFilterData& targetShapeFilterData,
                    const hknpShapeQueryInfo& targetShapeInfo,
                    const hkTransformf& queryToTarget,
                    bool queryAndTargetSwapped,
                    hknpCollisionQueryCollector* collector)
{
    const hknpConvexShape* convexA = query.m_shape->asConvexShape();
    const hknpConvexShape* convexB = targetShape->asConvexShape();
    const hkcdVertex* vertsA = convexA->m_vertices.begin();
    const hkcdVertex* vertsB = convexB->m_vertices.begin();
    int numA = convexA->m_vertices.m_size;
    int numB = convexB->m_vertices.m_size;

    if (queryShapeInfo.m_shapeIsScaled) {
        vertsA = AllocScaledVerts(queryShapeInfo, vertsA, numA);
    }
    if (targetShapeInfo.m_shapeIsScaled) {
        vertsB = AllocScaledVerts(targetShapeInfo, vertsB, numB);
    }

    const float radiusB = targetShapeInfo.m_shapeConvexRadius;
    const float radiusA = queryShapeInfo.m_shapeConvexRadius;
    hkSimdFloat32 maxDistance = collector->m_earlyOutThreshold;
    hkSimdFloat32 rB; rB.setFromFloat(radiusB);
    hkSimdFloat32 rA; rA.setFromFloat(radiusA);
    hkSimdFloat32 radiusSum; radiusSum.setAdd(rA, rB);

    hkVector4f hitNormal; hitNormal.setZero();
    hkVector4f hitPoint; hitPoint.setZero();
    bool hit;

    if (numA == 1 && numB == 3) {
        hkVector4f p; p._setTransformedPos(queryToTarget, vertsA[0]);
        hkVector4f lo; lo.setXYZ_W(DAT_143828470, DAT_1438286b0);
        hkVector4f hi; hi.setXYZ_W(DAT_143828480, DAT_143828660);
        hkVector4f e0; e0.setSub(vertsB[1], vertsB[0]);
        hkVector4f e1; e1.setSub(vertsB[2], vertsB[1]);
        hkVector4f e2; e2.setSub(vertsB[0], vertsB[2]);
        hkVector4f d0; d0.setSub(p, vertsB[0]);
        hkVector4f d1; d1.setSub(p, vertsB[1]);
        hkVector4f d2; d2.setSub(p, vertsB[2]);
        hkVector4f n; n.setCross(e0, e1);
        hkVector4f c0; c0.setCross(e0, d0);
        hkVector4f c1; c1.setCross(e1, d1);
        hkVector4f c2; c2.setCross(e2, d2);

        hkVector4f dots;
        Dot3_3vs3(c0, n, c1, n, c2, n, dots);

        hkVector4f closest;
        if (lo.less(dots).allAreSet<hkVector4ComparisonMask::MASK_XYZ>()) {
            hkSimdFloat32 nn = n.dot<3>(n);
            hkSimdFloat32 nd = n.dot<3>(d0);
            hkSimdFloat32 t; t.setDiv<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(nd, nn);
            closest.setSubMul(p, n, t);
        } else {
            hkVector4f lens; Dot3_3vs3(e0, e0, e1, e1, e2, e2, lens);
            hkVector4f proj; Dot3_3vs3(d0, e0, d1, e1, d2, e2, proj);
            hkVector4f t; t.setDiv<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(proj, lens);
            t.setClamped(t, lo, hi);

            hkVector4f ty; ty.setBroadcast<1>(t);
            hkVector4f q1; q1.setSubMul(d1, ty, e1);
            hkVector4f tz; tz.setBroadcast<2>(t);
            hkVector4f tx; tx.setBroadcast<0>(t);
            hkVector4f q2; q2.setSubMul(d2, tz, e2);
            hkVector4f q0; q0.setSubMul(d0, tx, e0);

            q0.setSelect(q1.dot<3>(q1).greater(q0.dot<3>(q0)), q0, q1);
            q0.setSelect(q0.dot<3>(q0).less(q2.dot<3>(q2)), q0, q2);
            closest.setSub(p, q0);
        }

        p.sub(closest);
        hkSimdFloat32 lenSq = p.dot<3>(p);
        hkSimdFloat32 invLen;
        {
            const __m128 equalsZero = _mm_cmple_ps(lenSq.m_real, _mm_setzero_ps());
            hkSimdFloat32 selfNonZero = lenSq;
            hkSimdReal_AdvancedInterface::avoidDivideByZeroInDebug<HK_ACC_23_BIT>(equalsZero, selfNonZero.m_real);
            const __m128 e = _mm_rsqrt_ps(selfNonZero.m_real);
            const __m128 he = _mm_mul_ps(DAT_142db9eb0, e);
            const __m128 ree = _mm_mul_ps(_mm_mul_ps(selfNonZero.m_real, e), e);
            invLen.m_real = _mm_andnot_ps(equalsZero, _mm_mul_ps(he, _mm_sub_ps(DAT_142db9ea0, ree)));
        }
        p.mul(invLen);
        hkSimdFloat32 distance;
        distance.m_real = _mm_sub_ps(_mm_mul_ps(invLen.m_real, lenSq.m_real), radiusSum.m_real);
        if (distance.isLess(maxDistance)) {
            hitPoint.setAddMul(closest, p, rB);
            hitNormal = p;
            maxDistance = distance;
            hit = true;
        } else {
            hit = false;
        }
    } else {
        hkcdGsk::GetClosestPointInput input;
        input.m_terminationGrowthRate = DAT_142c4cfe0;
        input.m_coreCollisionTolerance.m_real = DAT_143828660.m_quad;
        input.m_handlePenetration = 1;
        hkcdGsk::Cache cache;
        cache.initEmpty();
        input.m_aTb = queryToTarget;
        hkcdGsk::GetClosestPointOutput output;
        int status = hkcdGsk::getClosestPoint(vertsB, numB, vertsA, numA, input, &cache, output);
        hkSimdFloat32 distance; distance.setSub(output.m_distance, radiusSum);
        if (status <= 4 && distance.isLess(maxDistance)) {
            hitPoint.setSubMul(output.m_pointAinA, output.m_normalInA, rB);
            hitNormal.setNeg<4>(output.m_normalInA);
            maxDistance = distance;
            hit = true;
        } else {
            hit = false;
        }
    }

    if (targetShapeInfo.m_shapeIsScaled) {
        FreeScaledVerts(vertsB, numB);
    }
    if (queryShapeInfo.m_shapeIsScaled) {
        FreeScaledVerts(vertsA, numA);
    }

    if (hit) {
        hknpCollisionResult result;
        result.m_fraction = maxDistance.getReal();
        result.m_position._setTransformedPos(*targetShapeInfo.m_shapeToWorld.val(), hitPoint);
        result.m_normal._setRotatedDir(targetShapeInfo.m_shapeToWorld->getRotation(), hitNormal);

        const hknpBody* bodyA = queryShapeInfo.m_body;
        result.m_queryBodyInfo.m_bodyId = bodyA ? bodyA->m_id : hknpBodyId::invalid();
        result.m_queryBodyInfo.m_shapeKey = queryShapeInfo.m_shapeKeyPath.m_key;
        result.m_queryBodyInfo.m_shapeMaterialId = query.m_filterData.m_materialId;
        result.m_queryBodyInfo.m_shapeCollisionFilterInfo = query.m_filterData.m_collisionFilterInfo;
        result.m_queryBodyInfo.m_shapeUserData = query.m_filterData.m_userData;

        const hknpBody* bodyB = targetShapeInfo.m_body;
        result.m_hitBodyInfo.m_bodyId = bodyB ? bodyB->m_id : hknpBodyId::invalid();
        result.m_hitBodyInfo.m_shapeKey = targetShapeInfo.m_shapeKeyPath.m_key;
        result.m_hitBodyInfo.m_shapeMaterialId = targetShapeFilterData.m_materialId;
        result.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetShapeFilterData.m_collisionFilterInfo;
        result.m_hitBodyInfo.m_shapeUserData = targetShapeFilterData.m_userData;

        collector->addHit(result);
    }
}

} // namespace hknpClosestPointFuncs
} // namespace anon_140fd7cd0
}   // namespace f4m_140fd7cd0
