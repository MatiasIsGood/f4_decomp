#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "NiTransform.h"
#include "Actor.h"
#include "hkcdRay.h"
#include "havok_base.h"

class hknpCollisionFilter;
struct hknpQueryFilterData {
    hkHandle<unsigned short, 0xffff, struct MaterialTag> m_materialId;
    hkPadSpu<unsigned> m_collisionFilterInfo;
    hkPadSpu<hkUlong> m_userData;
    hknpQueryFilterData()
        : m_materialId(hkHandle<unsigned short, 0xffff, struct MaterialTag>::invalid()), m_collisionFilterInfo(0),
          m_userData(0) {}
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
struct hknpCollisionResult {
    struct BodyInfo {
        hkHandle<unsigned, 0x7fffffff, struct BodyTag> m_bodyId;
        hkHandle<unsigned short, 0xffff, struct MaterialTag> m_shapeMaterialId;
        hkPadSpu<unsigned> m_shapeKey;
        hkPadSpu<unsigned> m_shapeCollisionFilterInfo;
        hkPadSpu<hkUlong> m_shapeUserData;
    };
    hkVector4f m_position;
    hkVector4f m_normal;
    float m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    unsigned m_queryType;
    unsigned m_hitResult;
    hknpCollisionResult() { reset(); }
    void reset() {
        m_queryType = 0;
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.40282e38f;
        m_queryBodyInfo.m_bodyId = m_queryBodyInfo.m_bodyId.invalid();
        m_queryBodyInfo.m_shapeKey = ~0u;
        m_queryBodyInfo.m_shapeMaterialId = m_queryBodyInfo.m_shapeMaterialId.invalid();
        m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_queryBodyInfo.m_shapeUserData = 0;
        m_hitBodyInfo.m_bodyId = m_hitBodyInfo.m_bodyId.invalid();
        m_hitBodyInfo.m_shapeKey = ~0u;
        m_hitBodyInfo.m_shapeMaterialId = m_hitBodyInfo.m_shapeMaterialId.invalid();
        m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_hitBodyInfo.m_shapeUserData = 0;
        m_hitResult = 0;
    }
};
struct hknpRayCastQueryResult : hknpCollisionResult {};
struct hknpRayCastQuery : hknpCollisionQuery {
    hkcdRay m_ray;
    unsigned m_flags;
    hknpRayCastQuery() : m_flags(0) {}
};

class hknpCollisionQueryCollector : public hkBaseObject {
  public:
    hknpCollisionQueryCollector() : m_hints(0) {}
    virtual void addHit(const hknpCollisionResult &);
    unsigned m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
    virtual void reset() = 0;
};
class hknpAllHitsCollector : public hknpCollisionQueryCollector {
  public:
    void addHit(const hknpCollisionResult &);
    hkInplaceArray<hknpCollisionResult, 10> m_hits;

    __forceinline hknpAllHitsCollector() { reset(); }
    __forceinline ~hknpAllHitsCollector() { reset(); }
    void reset() {
        m_hits.clear();
        m_earlyOutThreshold = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>();
    }
};

class hknpBSWorld : public hkReferencedObject {};

class CFilter;
class bhkPickData {
  public:
    hknpRayCastQuery npCastQuery;
    hknpRayCastQueryResult npResult;
    hkRefPtr<const hknpBSWorld> spCastWorld;
    unsigned __int64 CustomCollideLayers;
    hknpCollisionQueryCollector *pnpCollector;
    unsigned eCollectorType;
    bool IncrementPickTime, AllowFailedPicks, bPickFailed;

    __forceinline ~bhkPickData() {}
    bhkPickData(CFilter aiFilter, const NiPoint3A &arFrom, const NiPoint3A &arTo);
    void SetCollector(hknpCollisionQueryCollector *apCollector) {
        pnpCollector = apCollector;
        eCollectorType = 0;
    }
};

class CFilter {
  public:
    CFilter(unsigned info) : uiFilter(info) {}
    CFilter() : uiFilter(0) {}
    unsigned short GetSystemGroup() const { return static_cast<unsigned short>(uiFilter >> 16); }
    unsigned uiFilter;
};

extern const __m128 DAT_145ac67d0;
extern const __m128 DAT_142c49380;

static inline hkVector4f ToHavok(const NiPoint3A &p) {
    hkVector4f result;
    result.m_quad = _mm_and_ps(_mm_mul_ps(_mm_load_ps(&p.x), DAT_145ac67d0), DAT_142c49380);
    return result;
}
static inline void SetEndPoints(hkcdRay &ray, const hkVector4f &start, const hkVector4f &end) {
    hkVector4f delta, dir, inv;
    delta.setSub(end, start);
    dir.setXYZ_W(delta, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
    dir.zeroIfTrue(dir.equalZero());
    inv.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(dir);
    inv.setInt24W(int(dir.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>()));
    ray.m_direction = dir;
    ray.m_invDirection = inv;
    ray.m_origin = start;
}

__forceinline bhkPickData::bhkPickData(CFilter aiFilter, const NiPoint3A &arFrom, const NiPoint3A &arTo)
    : CustomCollideLayers(0), pnpCollector(0), eCollectorType(3), IncrementPickTime(true), AllowFailedPicks(true),
      bPickFailed(false) {
    npCastQuery.m_filterData.m_collisionFilterInfo = aiFilter.uiFilter;
    SetEndPoints(npCastQuery.m_ray, ToHavok(arFrom), ToHavok(arTo));
}

// Returning by value puts the destination first, as in the constructor call.
// @f4-second-body 0x140de2bc0
bhkPickData FUN_140de2bc0(CFilter aiFilter, const NiPoint3A &arFrom, const NiPoint3A &arTo) {
    return bhkPickData(aiFilter, arFrom, arTo);
}
class bhkNPCollisionObject {
  public:
    CFilter GetCollisionFilterInfo() const;
};

class AIProcess;
class bhkWorld;
class TESObjectCELL {
  public:
    bhkWorld *GetbhkWorld() const;
};
class bhkWorld {
  public:
    bool PickObject(bhkPickData &);
};

class VATS;
class NiAVObject {
  public:
    char avData[0x70];
    NiTransform world;
    const NiPoint3 &GetWorldTranslate() const { return world.m_Translate; }
};
class VATSCommand {
  public:
    NiAVObject *GetAimAtObject() const { return spAimAtObj; }
    char commandData[16];
    NiAVObject *spAimAtObj;
};
class BGSEquipIndex {
  public:
    unsigned iIndex;
};
extern BGSEquipIndex DAT_1458e2998;
extern VATS *DAT_1458e2a30;
extern Actor *DAT_1459d6fd0, *DAT_145aa4388;
extern __declspec(align(16)) const NiPoint3A DAT_145c08e30;
extern const __m128 DAT_145ac67c0;
struct ReferenceVTable {
    void *baseMethods[0x3d8 / 8];
    // The virtual call takes the result buffer second and returns its address.
    NiPoint3 *(*GetLookingAtLocation)(const TESObjectREFR *, NiPoint3 *);
    void *locationMethods[(0x460 - 0x3e0) / 8];
    NiAVObject *(*Get3D)(const TESObjectREFR *);
    void *modelMethod;
    bool (*Is3rdPersonVisible)(const TESObjectREFR *);
};
// The three calls dispatch through the primary reference table.
static inline const ReferenceVTable &Methods(const TESObjectREFR *ref) {
    return **reinterpret_cast<const ReferenceVTable *const *>(ref);
}
static inline TESObjectCELL *GetParentCell(const TESObjectREFR *ref) { return ref->pParentCell; }
class bhkCharacterController : public bhkNPCollisionObject {};
// The command output is one pointer slot, released on both exit paths.
extern bool FUN_140fe2340(VATS *self, VATSCommand **aspCommand);
extern class NiAVObject *FUN_140d979b0(Actor const *self, class BGSEquipIndex aEquipIndex);
extern class bhkNPCollisionObject *FUN_141d7f370(class NiAVObject *apObj);
extern bool FUN_141d810c0(bhkNPCollisionObject const *self, class hkAabb &arAabbOut);
extern bhkCharacterController *FUN_140e72d50(AIProcess *self);
extern class NiAVObject *FUN_141d72d40(bhkPickData const *self, struct hknpRayCastQueryResult const &arResult);
extern class TESObjectREFR *FUN_140408580(class NiAVObject *apAVObjectIn);
extern void FUN_1402bfcd0(class VATSCommand *apPtr);

// Actor passes its address first and the target second. Its declaration lacks this member.
// src: PC_PDB_2019 0x140da8330
bool GetVATSTargetLimbVisible(Actor *self, TESObjectREFR *apTarget) {
    if (!apTarget || !Methods(apTarget).Get3D(apTarget))
        return false;
    bool visible = false;
    VATSCommand *spvatsCommand = 0;

    if (FUN_140fe2340(DAT_1458e2a30, &spvatsCommand)) {
        NiAVObject *aim = spvatsCommand->GetAimAtObject();
        if (aim) {
            __declspec(align(16)) NiPoint3A fromPos, toPos;
            NiAVObject *fire = FUN_140d979b0(self, DAT_1458e2998);
            if (fire) {
                fromPos = fire->GetWorldTranslate();
                if (self == DAT_1459d6fd0 && !Methods(DAT_145aa4388).Is3rdPersonVisible(DAT_145aa4388))
                    _mm_store_ps(&fromPos.x, _mm_add_ps(_mm_load_ps(&DAT_145c08e30.x), _mm_load_ps(&fromPos.x)));
            } else {
                NiPoint3 lookingAt;
                fromPos = *Methods(self).GetLookingAtLocation(self, &lookingAt);
            }

            toPos = aim->GetWorldTranslate();
            bhkNPCollisionObject *collision = FUN_141d7f370(spvatsCommand->GetAimAtObject());
            if (collision) {
                hkAabb hkbound;
                FUN_141d810c0(collision, hkbound);
                __m128 center = _mm_mul_ps(_mm_add_ps(hkbound.m_max.m_quad, hkbound.m_min.m_quad),
                                           g_vectorfConstants[HK_QUADREAL_INV_2]);
                toPos = _mm_mul_ps(center, DAT_145ac67c0);
            }

            bhkNPCollisionObject *controller = self->pCurrentProcess ? FUN_140e72d50(self->pCurrentProcess) : 0;
            unsigned group = (controller ? controller->GetCollisionFilterInfo() : CFilter()).GetSystemGroup();
            bhkPickData pd = FUN_140de2bc0(CFilter((group << 16) | 39), fromPos, toPos);
            hknpAllHitsCollector collector;
            pd.SetCollector(&collector);
            GetParentCell(DAT_145aa4388)->GetbhkWorld()->PickObject(pd);
            NiAVObject *hit =
                collector.m_hits.getSize()
                    ? FUN_141d72d40(&pd, static_cast<const hknpRayCastQueryResult &>(collector.m_hits[0]))
                    : 0;
            visible = !hit || apTarget == FUN_140408580(hit);
        }
    }
    FUN_1402bfcd0(spvatsCommand);
    return visible;
}
