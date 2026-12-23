#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#include "BSIntrusiveRefCounted.h"
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "hkcdRay.h"
#include "havok_base.h"
#include "Actor.h"
#include "BSExtraData.h"
#include "NiTransform.h"
#include "BSFixedString.h"
#include "BSTArray_inst.h"
#include <stdlib.h>
#include <math.h>
#include "NiPointer.h"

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
        void reset() {
            m_bodyId = m_bodyId.invalid();
            m_shapeKey = ~0u;
            m_shapeMaterialId = m_shapeMaterialId.invalid();
            m_shapeCollisionFilterInfo = 0;
            m_shapeUserData = 0;
        }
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
        m_hitResult = 0;
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.40282e38f;
        m_queryBodyInfo.reset();
        m_hitBodyInfo.reset();
    }
};
struct hknpRayCastQueryResult : hknpCollisionResult {};
struct hknpRayCastQuery : hknpCollisionQuery {
    hkcdRay m_ray;
    unsigned m_flags;
    hknpRayCastQuery() : m_flags(0) {}
};
class hknpBSWorld : public hkReferencedObject {};
class hknpCollisionQueryCollector;

class CFilter {
  public:
    unsigned uiFilter;
};
struct CFilterBits {
    unsigned uiLayer : 16;
    unsigned uiSystemGroup : 16;
};

extern const NiMatrix3 DAT_143848810;

inline NiPoint3 operator*(const NiPoint3 &p, const NiMatrix3 &m) {
    return NiPoint3(p.x * m.m_pEntry[0].m_pt[0] + p.y * m.m_pEntry[1].m_pt[0] + p.z * m.m_pEntry[2].m_pt[0],
                    p.x * m.m_pEntry[0].m_pt[1] + p.y * m.m_pEntry[1].m_pt[1] + p.z * m.m_pEntry[2].m_pt[1],
                    p.x * m.m_pEntry[0].m_pt[2] + p.y * m.m_pEntry[1].m_pt[2] + p.z * m.m_pEntry[2].m_pt[2]);
}

class NiNode;
class NiAVObject {
  public:
    virtual ~NiAVObject();
    virtual void DeleteThis();
    virtual void *GetRTTI() const;
    virtual NiNode *IsNode();
    virtual NiNode *IsFadeNode();
    NiNode *GetAsFadeNode() { return IsFadeNode(); }

    unsigned uiRefCount;
    BSFixedString name;
    void *pad18[3];
    NiTransform local;
    NiTransform world;
};
class NiNode : public NiAVObject {
  public:
    char pad0b0[0x70];
    void *childrenVtbl;
    NiAVObject **pChildren;
    unsigned short usCapacity;
    unsigned short usSize;
    NiAVObject *GetAt(unsigned int i) const { return usSize > i ? pChildren[i] : 0; }
};

extern float DAT_145ac66f4;

class bhkNPCollisionObject {
  public:
    CFilter GetCollisionFilterInfo() const;
};
class bhkCharacterController : public bhkNPCollisionObject {};
class bhkWorld;

class BaseExtraList {
  public:
    BSExtraData *head;
    BSExtraData **tail;
    unsigned char *presence;
};

extern BSExtraData *FUN_140080680(BaseExtraList const *self, unsigned char acType);
extern NiPoint3 const &FUN_140d704e0(Actor const *self);
extern bhkCharacterController *FUN_140e72d50(AIProcess *self);
extern bhkWorld *FUN_1403b49a0(TESObjectCELL const *self);

extern void FUN_141c93da0(NiPoint3A const &apVector, NiMatrix3 &arResult);
extern int FUN_1400431d0(char *apDest, unsigned __int64 auiSize, char const *apFormat, ...);

class BSAutoReadLock {
  public:
    BSAutoReadLock(BSReadWriteLock *apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock() {
        if (pLock)
            pLock->UnlockRead();
    }
    BSReadWriteLock *pLock;
};

template <class T> class PickNodeArray : public BSTArray<T, BSTArrayHeapAllocator> {
  public:
    struct BSTArrayIteratorBase {
        ~BSTArrayIteratorBase() {}
    };
    struct iterator : BSTArrayIteratorBase {
        T *cur;
        iterator(T *ptr) : cur(ptr) {}
        bool operator!=(const iterator &rhs) const { return cur != rhs.cur; }
        iterator &operator++() {
            ++cur;
            return *this;
        }
        T &operator*() const { return *cur; }
    };
    iterator begin() {
        T *first = 0;
        if (size)
            first = static_cast<T *>(data);
        return iterator(first);
    }
    iterator end() {
        T *last;
        if (!size)
            last = 0;
        else
            last = static_cast<T *>(data) + size;
        return iterator(last);
    }
    T &operator[](unsigned i) { return static_cast<T *>(data)[i]; }
};

class ExtraPickNodes : public BSExtraData {
  public:
    PickNodeArray<NiAVObject *> nodes;
    PickNodeArray<bool> hitTypes;
    PickNodeArray<float> hitFractions;
    PickNodeArray<float> lengths;
};

class ExtraDataList {
  public:
    unsigned __int64 uiRefCount;
    BaseExtraList baseList;
    BSReadWriteLock lock;
    BSExtraData *GetByType(unsigned char acType) {
        BSAutoReadLock locker(&lock);
        return FUN_140080680(&baseList, acType);
    }
};

class BSAnimationGraphManager : public BSTEventSink<BSAnimationGraphEvent>, public BSIntrusiveRefCounted {};
struct SetSubGraphFloatVariableFunctor {
    BSFixedString name;
    float value;
    bool flag;
    SetSubGraphFloatVariableFunctor(const BSFixedString &arName, float afValue)
        : name(arName), value(afValue), flag(true) {}
};
// The call passes the graph manager and the address of the float functor.
extern void FUN_140dd9ee0(BSAnimationGraphManager *self, SetSubGraphFloatVariableFunctor &arFunctor);

struct PickNodeTransformFunctor {
    const NiPoint3 *pPoint;
    const NiMatrix3 *pRotation;
};
extern void FUN_140dd5cc0(NiNode *apNode, PickNodeTransformFunctor &arFunctor);

// Slot four returns a success flag and writes the graph manager through its second argument.
struct GraphHolderTable {
    void (*otherMethods[4])();
    bool (*GetAnimationGraphManagerImpl)(const IAnimationGraphManagerHolder *, BSAnimationGraphManager *&);
};
static inline bool GetAnimationGraphManager(const IAnimationGraphManagerHolder *holder,
                                            BSAnimationGraphManager *&manager) {
    const GraphHolderTable *methods = *reinterpret_cast<const GraphHolderTable *const *>(holder);
    auto &getManager = methods->GetAnimationGraphManagerImpl;
    return getManager(holder, manager);
}

struct LOADED_REF_DATA {
    char pad00[0x20];
    unsigned short usFlags;
    unsigned char GetPickFlags() const { return static_cast<unsigned char>(usFlags >> 12); }
};

extern float FUN_14040f5b0(TESObjectREFR const *self, const NiPoint3 &aPt);

extern float DAT_143792c28;

extern Actor *DAT_145aa4388;
extern BSFixedString DAT_145ac67a0;
extern BSFixedString DAT_145ac67b0;
extern BSFixedString DAT_145ac67b8;

static inline bhkCharacterController *GetCharController(Actor *actor) {
    return actor->pCurrentProcess ? FUN_140e72d50(actor->pCurrentProcess) : 0;
}

struct __declspec(align(16)) AlignedPoint {
    NiPoint3 point;
    float w;
    AlignedPoint(const NiPoint3 &pt) : point(pt), w(0.0f) {}
    hkVector4f ToHavok() const {
        hkVector4f v;
        v.m_quad = _mm_load_ps(&point.x);
        return v;
    }
};

static inline void setOriginDirection(hkcdRay &ray, const hkVector4f &start, const hkVector4f &direction,
                                      const hkSimdFloat32 &fraction) {
    hkVector4f dir;
    dir.setXYZ_W(direction, fraction);
    dir.zeroIfTrue(dir.equalZero());
    const __m128 estimate = _mm_rcp_ps(dir.m_quad);
    const __m128 two = _mm_load_ps(reinterpret_cast<const float *>(hkMath::hkSse_floatTwo));
    const __m128 inverse = _mm_mul_ps(estimate, _mm_sub_ps(two, _mm_mul_ps(dir.m_quad, estimate)));
    const __m128 zeros = _mm_cmpeq_ps(dir.m_quad, _mm_setzero_ps());
    const __m128 finite = _mm_andnot_ps(zeros, inverse);
    const __m128i sign = _mm_slli_epi32(_mm_srli_epi32(_mm_castps_si128(dir.m_quad), 31), 31);
    const __m128 limit = _mm_xor_ps(_mm_set1_ps(3.40282e38f), _mm_castsi128_ps(sign));
    const __m128 parallel = _mm_and_ps(zeros, limit);
    hkVector4f inv;
    inv.m_quad = _mm_or_ps(parallel, finite);
    inv.setInt24W(int(dir.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>()));
    ray.m_direction = dir;
    ray.m_invDirection = inv;
    ray.m_origin = start;
}
class bhkPickData {
  public:
    hknpRayCastQuery npCastQuery;
    hknpRayCastQueryResult npResult;
    hkRefPtr<const hknpBSWorld> spCastWorld;
    unsigned __int64 CustomCollideLayers;
    hknpCollisionQueryCollector *pnpCollector;
    unsigned eCollectorType;
    bool IncrementPickTime, AllowFailedPicks, bPickFailed;
    bhkPickData()
        : spCastWorld(0), CustomCollideLayers(0), pnpCollector(0), eCollectorType(3), IncrementPickTime(true),
          AllowFailedPicks(true), bPickFailed(false) {}
    void SetStartDirection(const NiPoint3 &arStart, const NiPoint3 &arDirection, float afLength) {
        float scale = DAT_145ac66f4;
        AlignedPoint dir(arDirection);
        AlignedPoint start(arStart * scale);
        setOriginDirection(npCastQuery.m_ray, start.ToHavok(), dir.ToHavok(), hkSimdFloat32(scale * afLength));
    }
    void SetFilter(const CFilter &arFilter) {
        npCastQuery.m_filterData.m_collisionFilterInfo = arFilter.uiFilter;
    }
    unsigned short GetHitSystemGroup() const {
        return reinterpret_cast<const CFilterBits &>(npResult.m_hitBodyInfo.m_shapeCollisionFilterInfo)
            .uiSystemGroup;
    }
    void SortAllCollectorHits();
    float GetHitFraction(const hknpRayCastQueryResult &arResult) const;
};

extern bool FUN_141d70640(bhkWorld *self, bhkPickData &arPickData);
extern NiPointer<NiNode> DAT_145aa4358;
// Actor::UpdatePickNodes receives the actor in the first register. The shared class lacks the method.
// src: PC_PDB_2019 0x140d87fe0
void UpdatePickNodes(Actor *actor) {
    if (!actor->pLoadedData || !(actor->pLoadedData->GetPickFlags() & 1))
        return;
    ExtraPickNodes *pickNodes = static_cast<ExtraPickNodes *>(actor->spExtraList.pPtr->GetByType(0xcc));
    float maxDistanceSq = DAT_143792c28 * DAT_143792c28;
    unsigned index = 0;
    NiAVObject *camera = DAT_145aa4358->GetAt(0);
    NiPoint3 cameraPos = camera ? camera->world.m_Translate : FUN_140d704e0(DAT_145aa4388);
    if (pickNodes) {
        for (NiAVObject *node : pickNodes->nodes) {
            NiPoint3 direction = NiPoint3(0.0f, 1.0f, 0.0f) * node->world.m_Rotate;
            float length = pickNodes->lengths[index];
            NiPoint3 start(node->world.m_Translate);
            direction.Unitize();
            bhkPickData pd;
            pd.SetStartDirection(start, direction, length);
            if (GetCharController(actor))
                pd.SetFilter(GetCharController(actor)->GetCollisionFilterInfo());
            bool hit = false;
            float hitFraction = 1.0f;
            NiMatrix3 hitRot(DAT_143848810);
            if (FUN_14040f5b0(actor, cameraPos) < maxDistanceSq && actor->pParentCell) {
                if (FUN_141d70640(FUN_1403b49a0(actor->pParentCell), pd)) {
                    pd.SortAllCollectorHits();
                    hitFraction = pd.GetHitFraction(pd.npResult);
                    hit = pd.GetHitSystemGroup() == 2;
                    __declspec(align(16)) NiPoint3A hitNormal(pd.npResult.m_normal.m_quad);
                    FUN_141c93da0(hitNormal, hitRot);
                }
            }
            BSAnimationGraphManager *spanimGraphManager = 0;
            if (GetAnimationGraphManager(actor, spanimGraphManager)) {
                char varName[32];
                const char *nodeName = node->name.QString();
                int nodeIndex = strtol(nodeName + strlen(DAT_145ac67a0.QString()), 0, 10);
                float fraction = 1.0f - hitFraction;

                bool update;
                if (pickNodes->hitTypes[index] != hit) {
                    if (hit)
                        FUN_1400431d0(varName, sizeof(varName), "%s%02d", DAT_145ac67b0.QString(), nodeIndex);
                    else
                        FUN_1400431d0(varName, sizeof(varName), "%s%02d", DAT_145ac67b8.QString(), nodeIndex);
                    SetSubGraphFloatVariableFunctor setVariableType(BSFixedString(varName), 0.0f);
                    FUN_140dd9ee0(spanimGraphManager, setVariableType);
                    pickNodes->hitTypes[index] = hit;
                    update = true;
                } else {
                    float old = pickNodes->hitFractions[index];
                    update = fabsf(old - fraction) > 0.05f ||
                             (old != fraction && (fraction == 0.0f || fraction == 1.0f));
                }
                if (update) {
                    if (hit)
                        FUN_1400431d0(varName, sizeof(varName), "%s%02d", DAT_145ac67b8.QString(), nodeIndex);
                    else
                        FUN_1400431d0(varName, sizeof(varName), "%s%02d", DAT_145ac67b0.QString(), nodeIndex);
                    SetSubGraphFloatVariableFunctor setVariableFraction(BSFixedString(varName), fraction);
                    FUN_140dd9ee0(spanimGraphManager, setVariableFraction);
                    pickNodes->hitFractions[index] = fraction;
                }
            }
            if (NiNode *fadeNode = node->GetAsFadeNode()) {
                NiPoint3 hitPoint(0.0f, hitFraction * pickNodes->lengths[index], 0.0f);
                PickNodeTransformFunctor functor = {&hitPoint, &hitRot};
                FUN_140dd5cc0(fadeNode, functor);
            }
            ++index;
            BSAnimationGraphManager *manager = spanimGraphManager;
            if (manager && manager->DecRef() == 0)
                delete manager;
        }
    }
}
