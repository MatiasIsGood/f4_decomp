// src/f4staging/f4blk_140810000_0_f4_mhkvolatile-nipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HKVOLATILE_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "hkcdRay.h"
#include "havok_base.h"
#include "Actor.h"

// @f4 0x140810a10
#pragma push_macro("HKVOLATILE_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_140810a10 {
#define HKVOLATILE_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

template <class T> class NiPointer;
template <> class NiPointer<TESObjectREFR> {
  public:
    TESObjectREFR *m_pObject;
};

typedef hkHandle<unsigned short, 0xffff, struct hknpMaterialIdDiscriminant> hknpMaterialId;
class hknpCollisionFilter;
struct hknpQueryFilterData {
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned> m_collisionFilterInfo;
    hkPadSpu<hkUlong> m_userData;
    hknpQueryFilterData()
        : m_materialId(hknpMaterialId::invalid()), m_collisionFilterInfo(0), m_userData(0) {}
};
struct hknpCollisionQuery {
    hkPadSpu<hknpCollisionFilter *> m_filter;
    hknpQueryFilterData m_filterData;
    hkUint8 m_levelOfDetail;
    hknpCollisionQuery() {
        m_filter = 0;
        m_levelOfDetail = 0;
    }
};
class hknpShape : public hkReferencedObject {
  public:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits, m_dispatchType;
    hkReal m_convexRadius;
    hkUlong m_userData;
    class hkRefCountedProperties *m_properties;
    hknpShape(float radius) {
        m_convexRadius = radius;
        m_properties = 0;
        m_numShapeKeyBits = 0;
        m_dispatchType = 1;
        m_userData = 0;
    }
};
template <class T> struct hkRelArray {
    hkUint16 m_size, m_offset;
    T *begin() { return reinterpret_cast<T *>(reinterpret_cast<char *>(this) + m_offset); }
};
class hknpConvexShape : public hknpShape {
  public:
    __declspec(align(16)) hkRelArray<hkVector4f> m_vertices;
    explicit hknpConvexShape(float radius) : hknpShape(radius) {}
};
class hknpSphereShape : public hknpConvexShape {
  public:
    __forceinline hknpSphereShape(const hkVector4f &center, float radius) : hknpConvexShape(radius) {
        m_vertices.m_offset = static_cast<hkUint16>(reinterpret_cast<char *>(this + 1) -
                                                    reinterpret_cast<char *>(&m_vertices));
        m_vertices.m_size = 4;
        m_flags = 0x111;
        hkVector4f *v = m_vertices.begin();
        v[0] = center;
        v[1] = center;
        v[2] = center;
        v[3] = center;
        v[0](3) = 0.5f;
        v[1](3) = 0.5f;
        v[2](3) = 0.5f;
        v[3](3) = 0.5f;
    }
};

class hknpCollisionFilter : public hkReferencedObject {
  public:
    unsigned char m_type;
    explicit hknpCollisionFilter(unsigned char type) : m_type(type) {}
};
class CFilter {
  public:
    unsigned uiFilter;
    explicit CFilter(unsigned filter) : uiFilter(filter) {}
};
class hknpBSCustomCollisionFilter : public hknpCollisionFilter {
  public:
    hkUlong CollideAgainstLayers;
    CFilter CustomFilter;
    bool IgnoreNoCollisionFlag;

    explicit hknpBSCustomCollisionFilter(unsigned filter)
        : hknpCollisionFilter(4), CollideAgainstLayers(0x38066a1e), CustomFilter(filter),
          IgnoreNoCollisionFlag(false) {}
};
struct hknpShapeCastQuery : hknpCollisionQuery {
    hkPadSpu<const hknpShape *> m_shape;
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy, m_startTolerance, m_hitTolerance;
    hkPadSpu<const class hknpBody *> m_body;
    __forceinline hknpShapeCastQuery(const hknpShape *shape, const hkVector4f &start, const hkVector4f &end)
        : m_shape(shape), m_accuracy(0.001f), m_body(0) {
        m_startTolerance = 0;
        m_hitTolerance = 0;
        hkVector4f delta, dir, inv;
        delta.setSub(end, start);
        dir.setXYZ_W(delta, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
        dir.zeroIfTrue(dir.equalZero());
        inv.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(dir);
        inv.setInt24W(int(dir.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>()));
        m_ray.m_direction = dir;
        m_ray.m_invDirection = inv;
        m_ray.m_origin = start;
    }
};
class hknpBodyId {
  public:
    unsigned m_serialAndIndex;
    hknpBodyId() : m_serialAndIndex(0x7fffffffu) {}
};
struct hknpCollisionResult {
    struct BodyInfo {
        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
        hkPadSpu<unsigned> m_shapeKey;
        hkPadSpu<unsigned> m_shapeCollisionFilterInfo;
        hkPadSpu<unsigned __int64> m_shapeUserData;
        void reset() {
            m_bodyId = hknpBodyId();
            m_shapeKey = ~0u;
            m_shapeMaterialId = hknpMaterialId::invalid();
            m_shapeCollisionFilterInfo = 0;
            m_shapeUserData = 0;
        }
    };
    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    unsigned m_queryType;
    hkPadSpu<unsigned> m_hitResult;
    hknpCollisionResult() { reset(); }
    void reset() {
        m_queryType = 0;
        m_hitResult = 0;
        m_fraction = 3.40282e38f;
        m_position.setZero();
        m_normal.setZero();
        m_queryBodyInfo.reset();
        m_hitBodyInfo.reset();
    }
};

class hknpCollisionQueryCollector : public hkBaseObject {
  public:
    hknpCollisionQueryCollector()
        : m_hints(0), m_earlyOutThreshold(hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>()) {}
    virtual void reset();
    virtual void addHit(const hknpCollisionResult &hit);
    virtual bool hasHit() const;
    virtual unsigned getNumHits() const;
    virtual const hknpCollisionResult *getHits() const;
    unsigned m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};
class hknpClosestHitCollector : public hknpCollisionQueryCollector {
  public:
    hknpClosestHitCollector() : m_hasHit(false) {}
    hknpCollisionResult m_hit;
    hkBool m_hasHit;
};
class hknpAnyHitCollector : public hknpClosestHitCollector {
  public:
    hknpAnyHitCollector() { m_hints |= 1; }
};

class hknpBSWorld;
extern void FUN_141d6d8d0(const hknpBSWorld *);
extern void FUN_141d6d8f0(const hknpBSWorld *);
extern void FUN_141d6d8b0(const hknpBSWorld *);
class hknpWorld : public hkReferencedObject {
  public:
    void castShape(const hknpShapeCastQuery &query, const hkRotationf &queryShapeOrientation,
                   hknpCollisionQueryCollector *collector,
                   hknpCollisionQueryCollector *startCollector) const;
};
class hknpBSWorld : public hknpWorld {};
class bhkWorld {
  public:
    char worldState[96];
    hkRefPtr<hknpBSWorld> spWorldNP;
};

extern float DAT_145a588ac;
extern unsigned DAT_142e3ec9c;
extern __declspec(thread) unsigned DAT_146a8c9c0;
extern __declspec(thread) bool DAT_146a8d539;
struct QueryScope {
    unsigned saved;
    QueryScope() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = 0x33; }
    ~QueryScope() { DAT_146a8c9c0 = saved; }
};
class bhkWorldReadGuard {
    hknpBSWorld *world;
    int mode;

  public:
    explicit bhkWorldReadGuard(bhkWorld *w) : mode(0) {
        if (!DAT_146a8d539) {
            world = w->spWorldNP.val();
            if (world)
                FUN_141d6d8d0(world);
        } else {
            world = 0;
            mode = 2;
        }
    }
    ~bhkWorldReadGuard() {
        if (world) {
            if (mode == 0)
                FUN_141d6d8f0(world);
            else
                FUN_141d6d8b0(world);
        }
    }
};

extern bhkWorld *FUN_1403b49a0(const TESObjectCELL *self); // TESObjectCELL::GetbhkWorld

class BGSSynchronizedAnimationManager {
  public:
    bool HasLineOfSight(const NiPointer<TESObjectREFR> &arRef, const NiPointer<TESObjectREFR> &arTargetRef);
};

static __forceinline Actor *AsActor(TESObjectREFR *ref) {
    return ref->cFormType == 0x41 ? static_cast<Actor *>(ref) : 0;
}

// src: PC_PDB_2019 0x140810a10
bool BGSSynchronizedAnimationManager::HasLineOfSight(const NiPointer<TESObjectREFR> &arRef,
                                                     const NiPointer<TESObjectREFR> &arTargetRef) {
    Actor *actor = AsActor(arRef.m_pObject);
    Actor *target = AsActor(arTargetRef.m_pObject);
    bool clear = false;
    if (actor && target) {
        __declspec(align(16)) char shapeBuffer[256];
        hknpSphereShape *sphere =
            new (shapeBuffer) hknpSphereShape(hkVector4f::getZero(), 30.0f * DAT_145a588ac);
        sphere->setMemorySizeAndFlags(0);

        NiPoint3 from = actor->data.Location;
        NiPoint3 to = target->data.Location;
        from.z += actor->GetEyeLevel();
        to.z += target->GetEyeLevel();
        const float scale = DAT_145a588ac;
        hkVector4f fromHk, toHk;
        fromHk(0) = from.x * scale;
        fromHk(1) = from.y * scale;
        fromHk(2) = from.z * scale;
        fromHk(3) = 0.0f;
        toHk(0) = to.x * scale;
        toHk(1) = to.y * scale;
        toHk(2) = to.z * scale;
        toHk(3) = 0.0f;

        hknpShapeCastQuery shapeCastQuery(sphere, fromHk, toHk);
        shapeCastQuery.m_filterData.m_collisionFilterInfo = 0x60000;
        TESObjectCELL *cell = target->pParentCell;
        if (cell) {
            bhkWorld *world = FUN_1403b49a0(cell);
            if (world) {
                hknpBSCustomCollisionFilter customFilter(
                    shapeCastQuery.m_filterData.m_collisionFilterInfo.val());
                shapeCastQuery.m_filterData.m_collisionFilterInfo = DAT_142e3ec9c;
                shapeCastQuery.m_filter = &customFilter;
                hknpAnyHitCollector col;
                QueryScope scope;
                bhkWorldReadGuard read(world);
                hkRotationf rot;
                rot.setIdentity();
                world->spWorldNP->castShape(shapeCastQuery, rot, &col, 0);
                hknpCollisionQueryCollector &collector = col;
                clear = collector.hasHit() != true;
            }
        }
    }
    return clear;
}
}   // namespace f4m_140810a10
#pragma pop_macro("HKVOLATILE_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
