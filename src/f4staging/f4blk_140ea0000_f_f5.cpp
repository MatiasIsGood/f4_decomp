// src/f4staging/f4blk_140ea0000_f_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "Setting.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140eaf6b0
#pragma push_macro("VF1")
#pragma push_macro("VF10")
#pragma push_macro("VF100")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_140eaf6b0 {
#define g_vectorfConstants DAT_143828450
#define hkSse_floatTwo DAT_142db9e90
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0

struct hknpBodyId : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> {
    typedef hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> Base;
    hknpBodyId() {}
    explicit hknpBodyId(unsigned v) : Base(v) {}
    static hknpBodyId invalid() { return hknpBodyId(0x7fffffff); }
};
typedef hkHandle<unsigned short, 0xffff, struct hknpMaterialIdDiscriminant> hknpMaterialId;

struct hkcdRay {
    hkVector4f m_origin, m_direction, m_invDirection;
};
class hknpCollisionFilter;
struct hknpQueryFilterData {
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned> m_collisionFilterInfo;
    hkPadSpu<hkUlong> m_userData;
};
struct hknpCollisionQuery {
    hkPadSpu<hknpCollisionFilter *> m_filter;
    hknpQueryFilterData m_filterData;
    hkUint8 m_levelOfDetail;
};
struct hknpRayCastQuery : hknpCollisionQuery {
    hkcdRay m_ray;
    unsigned m_flags;
};
struct hknpCollisionResult {
    struct BodyInfo {
        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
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

class hknpCollisionQueryCollector : public hkBaseObject {
public:
    hknpCollisionQueryCollector() : m_hints(0) {}
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult &) = 0;
    virtual bool hasHit() const = 0;
    virtual int getNumHits() const = 0;
    virtual const hknpCollisionResult *getHits() const = 0;
    unsigned m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};
class hknpAllHitsCollector : public hknpCollisionQueryCollector {
public:
    void addHit(const hknpCollisionResult &);
    bool hasHit() const { return m_hits.getSize() != 0; }
    int getNumHits() const { return m_hits.getSize(); }
    const hknpCollisionResult *getHits() const { return m_hits.begin(); }
    hkInplaceArray<hknpCollisionResult, 10> m_hits;

    __forceinline hknpAllHitsCollector() { reset(); }
    ~hknpAllHitsCollector() { reset(); }
    void reset() {
        m_hits.clear();
        m_earlyOutThreshold = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>();
    }
};

struct hknpThreadSafetyCheck {
    void acquireReadAccess();
    void releaseReadAccess();
};
struct ReadAccess {
    hknpThreadSafetyCheck *check;
    __forceinline ReadAccess(hknpThreadSafetyCheck *c) : check(c) { check->acquireReadAccess(); }
    __forceinline ~ReadAccess() { check->releaseReadAccess(); }
};
struct hknpBody {
    hkTransformf m_transform;
    unsigned m_flags;
    unsigned m_collisionFilterInfo;
    char pad48[0x90 - 0x48];
    const hkTransformf &getTransform() const { return m_transform; }
};
class hknpWorld : public hkReferencedObject {
public:
    char pad010[0x10];
    hknpBody *m_bodies;
    char pad028[0x690 - 0x28];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;

    __forceinline const hknpBody &getBody(hknpBodyId id) const {
        ReadAccess access(&m_threadSafetyCheck);
        return m_bodies[(int)id.value()];
    }
    __forceinline const hkTransformf &getTransform(hknpBodyId id) const {
        ReadAccess access(&m_threadSafetyCheck);
        return getBody(id).getTransform();
    }
};
class hknpBSWorld : public hknpWorld {};

class bhkPickData;
class bhkWorld {
public:
    char pad00[0x60];
    hknpBSWorld *spWorldNP;
    bool FUN_141d70640(bhkPickData &arPickData);
};

class hknpBSMouseSpringAction : public hkReferencedObject {
public:
    char pad10[0x8];
    hknpBodyId m_bodyId;
    const hkVector4f &FUN_141dc20e0() const;
    const hkVector4f &FUN_141dc20f0() const;
    void FUN_141dc2060(const hkVector4f &worldPosition);
    void FUN_141dc2080(const hkRotationf &arUserRotation, const hkTransformf &arUserWorldTransf);
    int FUN_141dc2040(hknpWorld *apWorld, float aDeltaTime);
};

extern void FUN_141d6d8d0(const hknpBSWorld *self);
extern void FUN_141d6d8f0(const hknpBSWorld *self);
extern void FUN_141d6d8b0(const hknpBSWorld *self);
extern __declspec(thread) bool DAT_146a8d539;

struct bhkWorldReadLock {
    hknpBSWorld *world;
    int mode;
    __forceinline bhkWorldReadLock(bhkWorld *apWorld) : world(apWorld->spWorldNP), mode(0) {
        if (!DAT_146a8d539) {
            if (world)
                FUN_141d6d8d0(world);
        } else {
            world = 0;
            mode = 2;
        }
    }
    __forceinline bhkWorldReadLock(hknpBSWorld *apWorld) : mode(0) {
        if (!DAT_146a8d539) {
            world = apWorld;
            FUN_141d6d8d0(world);
        } else {
            world = 0;
            mode = 2;
        }
    }
    __forceinline ~bhkWorldReadLock() {
        if (world) {
            if (mode == 0)
                FUN_141d6d8f0(world);
            else
                FUN_141d6d8b0(world);
        }
    }
};

class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
    NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
    NiPoint3 &operator=(const NiPoint3 &p) {
        x = p.x;
        y = p.y;
        z = p.z;
        return *this;
    }
    NiPoint3 operator+(const NiPoint3 &p) const { return NiPoint3(x + p.x, y + p.y, z + p.z); }
    NiPoint3 operator*(float f) const { return NiPoint3(x * f, y * f, z * f); }
    NiPoint3 &operator+=(const NiPoint3 &p) {
        x += p.x;
        y += p.y;
        z += p.z;
        return *this;
    }
};
struct NiPoint4 {
    __m128 v;
};
class NiMatrix3 {
public:
    NiPoint4 entry[3];
    void FUN_141b918e0(float fZAngle, float fYAngle, float fXAngle);
};
class NiTransform {
public:
    NiMatrix3 rotate;
    union {
        struct {
            NiPoint3 translate;
            float scale;
        };
        __m128 translateAndScale;
    };
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount() {
        if (_InterlockedDecrement(&m_uiRefCount) == 0)
            DeleteThis();
    }
};
class NiAVObject : public NiRefObject {
public:
    char pad10[0x60];
    NiTransform world;
};
class NiNode : public NiAVObject {};

struct BSHandleRefObject {
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount() {
        if (!(_InterlockedDecrement(&m_uiRefCount) & 0x3ff))
            DeleteThis();
    }
};

template <class T> class NiPointer {
public:
    T *m_pObject;
    NiPointer() : m_pObject(0) {}
    NiPointer(T *p) : m_pObject(p) {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T *() const { return m_pObject; }
    T *operator->() const { return m_pObject; }
};

class CFilter {
public:
    unsigned uiFilter;
    CFilter() {}
    CFilter(unsigned auiFilter) : uiFilter(auiFilter) {}
    unsigned short GetGroup() const { return static_cast<unsigned short>(uiFilter >> 16); }
    unsigned short GetLayerAndFlags() const { return static_cast<unsigned short>(uiFilter); }
};

class bhkCollisionQueryCollector;
class bhkPickData {
public:
    hknpRayCastQuery npCastQuery;
    hknpRayCastQueryResult npResult;
    hkRefPtr<const hknpBSWorld> spCastWorld;
    unsigned __int64 CustomCollideLayers;
    hknpCollisionQueryCollector *pnpCollector;
    unsigned eCollectorType;
    bool IncrementPickTime, AllowFailedPicks, bPickFailed;
    bhkPickData(CFilter aiFilter, const NiPoint3 &arFrom, const NiPoint3 &arDir, float afLength);
    NiAVObject *FUN_141d72d40(const hknpCollisionResult &arResult) const;
    float FUN_141d73040(const hknpCollisionResult &arResult) const;
    void SetAllHitsCollector(hknpCollisionQueryCollector *apCollector) {
        pnpCollector = apCollector;
        eCollectorType = 0;
    }
};

class bhkNPCollisionObject {
public:
    hknpBodyId GetBodyId() const;
};
class bhkCharacterController {
public:
    char pad000[0x388];
    int eCurrentState;
    bhkNPCollisionObject *FUN_141d9a890() const;
};

#define VF1(n) virtual void vf##n();
#define VF10(n) VF1(n##0) VF1(n##1) VF1(n##2) VF1(n##3) VF1(n##4) VF1(n##5) VF1(n##6) VF1(n##7) VF1(n##8) VF1(n##9)
#define VF100(n) VF10(n##0) VF10(n##1) VF10(n##2) VF10(n##3) VF10(n##4) VF10(n##5) VF10(n##6) VF10(n##7) VF10(n##8) VF10(n##9)
class TESForm {
public:
    virtual ~TESForm();
    char pad08[0x18];
};
class bhkWorld;
class TESObjectCELL {
public:
    bhkWorld *FUN_1403b49a0() const;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    VF100(1) VF100(2) VF10(30) VF10(31) VF10(32)
    char pad30[0xb8 - 0x30];
    TESObjectCELL *pParentCell;
    TESObjectCELL *GetParentCell() const { return pParentCell; }
    static TESObjectREFR *FUN_140408580(NiAVObject *apAVObjectIn);
};
class Actor : public TESObjectREFR {
public:
    virtual void GetEyeVector(NiPoint3 &arOrigin, NiPoint3 &arDirection, bool abIncludeCameraOffset) const;
    CFilter GetCollisionFilter() const;
    bhkCharacterController *FUN_140d73a00() const;
};

template <int Bits, int Age> class BSUntypedPointerHandle {
public:
    unsigned uiHandle;
};
template <class T, class Handle> class BSPointerHandle {
public:
    Handle hHandle;
};
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut);
};

class TESCameraState {
public:
    char pad00[0x20];
    unsigned id;
};
class TESCamera {
public:
    char pad00[0x28];
    TESCameraState *currentState;
    bool FUN_14082e7c0(NiPointer<NiNode> &aspRoot);
};
class PlayerCamera : public TESCamera {
public:
    bool IsInFreeCameraMode() const { return currentState && currentState->id >= 8; }
};

template <class T> class GrabArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    T &operator[](unsigned auiIndex) { return static_cast<T *>(data)[auiIndex]; }
};

class PlayerCharacter : public Actor {
public:
    char pad0c0[0xb38 - 0xc0];
    GrabArray<hkRefPtr<hknpBSMouseSpringAction> > GrabSpringA;
    NiPoint3 GrabUserRotation;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hGrabbedObject;
    float fGrabObjectWeight;
    float fGrabDistance;
    char padb68[0xce8 - 0xb68];
    int eGrabType;
    char padcec[0xdfe - 0xcec];
    unsigned char ucFlagsdfe;

    void UpdateMouseSprings();
    void DestroyMouseSprings();
};

extern PlayerCharacter *DAT_145aa4388;
static inline PlayerCharacter *GetPlayerSingleton() { return DAT_145aa4388; }
extern PlayerCamera *DAT_1458ceb28;
extern SettingT<GameSettingCollection> DAT_14372c1f0;
extern SettingT<GameSettingCollection> DAT_14372c1d8;
extern float DAT_143795a40;
extern float DAT_145ac7bec;
extern int DAT_146542c34;
extern float DAT_146542c2c;
extern const __m128 DAT_145ac7c70;
extern const __m128 DAT_142c49380;
extern const __m128 DAT_142c48f50;

static __forceinline void ToHavok(hkTransformf &arOut, const NiTransform &arIn) {
    arOut.getRotation().getColumn(0).m_quad = _mm_and_ps(arIn.rotate.entry[0].v, DAT_142c49380);
    arOut.getRotation().getColumn(1).m_quad = _mm_and_ps(arIn.rotate.entry[1].v, DAT_142c49380);
    arOut.getRotation().getColumn(2).m_quad = _mm_and_ps(arIn.rotate.entry[2].v, DAT_142c49380);
    _mm_store_si128(reinterpret_cast<__m128i *>(&arOut.getTranslation().m_quad),
                    _mm_or_si128(_mm_castps_si128(_mm_mul_ps(arIn.translateAndScale, DAT_145ac7c70)), _mm_castps_si128(DAT_142c48f50)));
}

static __forceinline void ToHavok(hkRotationf &arOut, const NiMatrix3 &arIn) {
    arOut.getColumn(0).m_quad = _mm_and_ps(arIn.entry[0].v, DAT_142c49380);
    arOut.getColumn(1).m_quad = _mm_and_ps(arIn.entry[1].v, DAT_142c49380);
    arOut.getColumn(2).m_quad = _mm_and_ps(arIn.entry[2].v, DAT_142c49380);
}

// src: PC_PDB_2019 0x140eaf6b0
void PlayerCharacter::UpdateMouseSprings() {
    NiPointer<TESObjectREFR> spgrab;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hGrabbedObject, spgrab);
    if (spgrab && GrabSpringA[0].val() && GrabSpringA[0]->m_bodyId.isValid()) {
        bhkWorld *pWorld = GetPlayerSingleton()->GetParentCell()->FUN_1403b49a0();
        hknpBSWorld *pnpWorld = pWorld->spWorldNP;
        hkTransformf firstGrabBodyTransform;
        CFilter bodyFilter;
        {
            bhkWorldReadLock lock(pWorld);
            firstGrabBodyTransform = pnpWorld->getTransform(GrabSpringA[0]->m_bodyId);
            bodyFilter.uiFilter = pnpWorld->getBody(GrabSpringA[0]->m_bodyId).m_collisionFilterInfo;
        }
        bhkCharacterController *pController = FUN_140d73a00();
        if (pController && pController->eCurrentState == 1 && pController->FUN_141d9a890() &&
            pController->FUN_141d9a890()->GetBodyId() == GrabSpringA[0]->m_bodyId) {
            DestroyMouseSprings();
            return;
        }
        float fDistance = fGrabDistance;
        NiPoint3 origin;
        NiPoint3 dir;
        GetEyeVector(origin, dir, eGrabType == 1);
        NiPointer<NiNode> spcameraRoot;
        DAT_1458ceb28->FUN_14082e7c0(spcameraRoot);
        if (!DAT_1458ceb28->IsInFreeCameraMode() && !(ucFlagsdfe & 0x10) && spcameraRoot)
            origin = spcameraRoot->world.translate;
        {
            bhkWorldReadLock lock(pnpWorld);
            bhkPickData pd(CFilter((DAT_145aa4388->GetCollisionFilter().GetGroup() << 16) | bodyFilter.GetLayerAndFlags()), origin, dir, fDistance);
            hknpAllHitsCollector collector;
            pd.SetAllHitsCollector(&collector);
            if (pWorld->FUN_141d70640(pd)) {
                float fFraction = 1.0f;
                for (int i = 0; fFraction == 1.0f && i < collector.getNumHits(); ++i) {
                    const hknpCollisionResult &hit = collector.getHits()[i];
                    NiAVObject *pAVObject = pd.FUN_141d72d40(hit);
                    if (pAVObject) {
                        NiPointer<TESObjectREFR> spRef(TESObjectREFR::FUN_140408580(pAVObject));
                        if (spRef) {
                            if (spRef != spgrab && spRef != DAT_145aa4388)
                                fFraction = pd.FUN_141d73040(hit);
                        }
                    }
                }
                float fNewDistance = fFraction * fDistance;
                fDistance = fNewDistance < 0.0f ? 0.0f : fNewDistance;
                if (eGrabType == 2)
                    fGrabDistance = fDistance;
            }
        }
        const hkVector4f &worldPosition = GrabSpringA[0]->FUN_141dc20e0();
        hkVector4f connectionPoint;
        connectionPoint.setTransformedPos(firstGrabBodyTransform, GrabSpringA[0]->FUN_141dc20f0());
        connectionPoint.sub(worldPosition);
        float fLength = connectionPoint.length<3>().getReal() * DAT_143795a40;
        if (eGrabType != 2 && fLength > 96.0f) {
            DestroyMouseSprings();
        } else if (fLength > DAT_14372c1f0.uValue.f && DAT_14372c1d8.uValue.f < 1.0f) {
            DestroyMouseSprings();
        } else {
            NiPoint3 worldPos = origin + dir * fDistance;
            if (eGrabType == 2)
                worldPos += dir * 30.0f;
            hkVector4f worldPosHK;
            worldPosHK(3) = 0.0f;
            worldPosHK(0) = worldPos.x * DAT_145ac7bec;
            worldPosHK(1) = worldPos.y * DAT_145ac7bec;
            worldPosHK(2) = worldPos.z * DAT_145ac7bec;
            for (unsigned i = 0; i < GrabSpringA.size; ++i)
                GrabSpringA[i]->FUN_141dc2060(worldPosHK);
            if (spcameraRoot) {
                hkTransformf cameraTransfHK;
                ToHavok(cameraTransfHK, spcameraRoot->world);
                NiMatrix3 grabUserRotation;
                grabUserRotation.FUN_141b918e0(GrabUserRotation.z, GrabUserRotation.x, GrabUserRotation.y);
                hkRotationf grabUserRotationHK;
                ToHavok(grabUserRotationHK, grabUserRotation);
                for (unsigned i = 0; i < GrabSpringA.size; ++i)
                    GrabSpringA[i]->FUN_141dc2080(grabUserRotationHK, cameraTransfHK);
            }
            if (DAT_146542c34 == 0) {
                hknpBSWorld *pnpUpdateWorld = pWorld->spWorldNP;
                for (unsigned i = 0; i < GrabSpringA.size; ++i)
                    GrabSpringA[i]->FUN_141dc2040(pnpUpdateWorld, DAT_146542c2c);
            }
        }
    } else {
        DestroyMouseSprings();
    }
}
}   // namespace f4m_140eaf6b0
#pragma pop_macro("VF1")
#pragma pop_macro("VF10")
#pragma pop_macro("VF100")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")
