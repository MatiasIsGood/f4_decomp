// src/f4staging/f4blk_140fa0000_8_f2_mhkmasktocmpfdat142d53de0.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_MASKTOCMP_F DAT_142d53de0
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "Setting.h"
#include "BSTArray.h"
#include <math.h>
#include <new>
extern "C" { extern __declspec(align(16)) const int DAT_142d53de0[16 * 4]; }

// @f4 0x140fa80f0
#pragma push_macro("HK_MASKTOCMP_F")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_140fa80f0 {
#define hkSse_floatTwo DAT_142db9e90
#define HK_MASKTOCMP_F DAT_142d53de0


struct hknpBodyId : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> {
    typedef hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> Base;
    hknpBodyId() {}
    explicit hknpBodyId(int v) : Base(v) {}
};

struct hknpMotionId : hkHandle<unsigned, 0x7fffffff, struct hknpMotionIdBaseDiscriminant> {
};

struct hknpMaterialId : hkHandle<unsigned short, 0xffff, struct hknpMaterialIdBaseDiscriminant> {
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
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    unsigned m_queryType;
    hkPadSpu<unsigned> m_hitResult;
};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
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
    void reset();
    void addHit(const hknpCollisionResult &);
    bool hasHit() const;
    int getNumHits() const;
    const hknpCollisionResult *getHits() const;
};

class hknpThreadSafetyCheck {
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

struct hknpBody {
    char pad00[0x40];
    unsigned m_flags;
    char pad44[0x68 - 0x44];
    hknpMotionId m_motionId;
    char pad6c[0x90 - 0x6c];

    __forceinline bool isDynamic() const { return (m_flags & 2) && !(m_flags & 4); }
};

struct hknpMotion {
    char pad00[0x20];
    hkHalf m_inverseInertia[4];
    char pad28[0x80 - 0x28];

    __forceinline hkSimdFloat32 getInverseMass() const {
        hkVector4f v;
        v.load<4>(m_inverseInertia);
        return v.getComponent<3>();
    }
    __forceinline hkSimdFloat32 getMass() const {
        hkSimdFloat32 mass;
        mass.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(getInverseMass());
        return mass;
    }
};

class hknpBSWorld {
public:
    char pad000[0x20];
    hknpBody *m_bodies;
    char pad028[0xe0 - 0x28];
    hknpMotion *m_motions;
    char pad0e8[0x690 - 0xe8];
    mutable hknpThreadSafetyCheck m_check;

    struct ReadAccess {
        hknpThreadSafetyCheck *check;
        __forceinline ReadAccess(hknpThreadSafetyCheck *c) : check(c) { check->acquireReadAccess(); }
        __forceinline ~ReadAccess() { check->releaseReadAccess(); }
    };
    __forceinline const hknpBody &getBody(hknpBodyId aId) const {
        ReadAccess access(&m_check);
        return m_bodies[(int)aId.value()];
    }
    __forceinline const hknpMotion &getMotion(hknpMotionId aId) const {
        ReadAccess access(&m_check);
        return m_motions[(int)aId.value()];
    }
};

class bhkWorld {
public:
    char pad00[0x60];
    hknpBSWorld *spWorldNP;
};

extern float DAT_1437b2ae0;
extern float DAT_1437b2ad8;
extern float DAT_145ad6c58;

class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
    NiPoint3 &operator=(const NiPoint3 &p) {
        x = p.x;
        y = p.y;
        z = p.z;
        return *this;
    }
    float &operator[](int i) { return (&x)[i]; }
    NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
    __forceinline NiPoint3 operator-(const NiPoint3 &p) const { return NiPoint3(x - p.x, y - p.y, z - p.z); }
    __forceinline NiPoint3 operator*(float f) const { return NiPoint3(x * f, y * f, z * f); }
    __forceinline float Dot(const NiPoint3 &p) const { return x * p.x + y * p.y + z * p.z; }
    __forceinline float Unitize() {
        float fLength = sqrtf(x * x + y * y + z * z);
        if (fLength > 1e-6f) {
            float fInv = 1.0f / fLength;
            x *= fInv;
            y *= fInv;
            z *= fInv;
        } else {
            x = 0.0f;
            y = 0.0f;
            z = 0.0f;
        }
        return fLength;
    }
};

class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
    float w;
};

class CFilter {
public:
    unsigned value;
};

class TESMagicTargetForm {
public:
    virtual ~TESMagicTargetForm();
};

class TESForm {
public:
    virtual ~TESForm();
    char pad08[0x12];
    unsigned char formType;
    char pad1b[5];
};

class Actor;
class TESObjectREFR : public TESForm {
public:
    __forceinline Actor *AsActor() { return formType == 0x41 ? reinterpret_cast<Actor *>(this) : 0; }
    char pad20[0xe0 - 0x20];
    TESForm *pObjectReference;
};
class Actor : public TESObjectREFR {
};

class BGSMaterialType {
public:
    char pad00[0x68];
    unsigned materialID;
};

class BGSProjectile {
public:
    char pad000[0x100];
    float fForce;
};

class TESObjectCELL;
class NiNode;

struct HeapFunctor {
    const void *const *vtable;
    BSTArrayHeapAllocator *allocator;
};
extern const void *DAT_142c4a948[];
extern const void *DAT_142c496c8[];

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    T *GetData() { return static_cast<T *>(data); }
    T &operator[](unsigned auiIndex) { return GetData()[auiIndex]; }
    __forceinline unsigned Find(const T &arItem) {
        unsigned index = 0xffffffff;
        for (unsigned i = 0; i < size && index == 0xffffffff; ++i) {
            if (GetData()[i] == arItem)
                index = i;
        }
        return index;
    }
    __forceinline bool IsInArray(T arItem) { return Find(arItem) < size; }
    __forceinline unsigned Add(T aItem) {
        HeapFunctor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        unsigned index = AddUninitialized(reinterpret_cast<IAllocatorFunctor &>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        new (&GetData()[index]) T(aItem);
        return index;
    }
};

class Projectile {
public:
    struct ImpactCreation {
        NiPoint3A location, normal;
        TESObjectREFR *collidee;
        CFilter filter;
        hknpBodyId hitBodyId;
        unsigned shapeKey;
        bool processed, backface, raycast;
    };
    struct ImpactData {
        char pad00[0x58];
        bool bSpellCast;
        char pad59[7];
    };
    struct Methods {
        void *referenceMethods[0xe4];
        unsigned (*addImpact)(Projectile *, const ImpactCreation &);
    };
    const Methods *dispatch() const { return *reinterpret_cast<const Methods *const *>(this); }
    unsigned AddImpact(const ImpactCreation &arCData) { return dispatch()->addImpact(this, arCData); }

    char pad008[0xb0];
    TESObjectCELL *pParentCell;
    char pad0c0[0x110 - 0xc0];
    BSTArray<ImpactData> Impacts;
    char pad128[0x270 - 0x128];

protected:
    virtual bool HandleHits(const hknpAllHitsCollector &arCollector, const NiPoint3 &arFrom, const NiPoint3 &pos);
};

class ConeProjectile : public Projectile {
public:
    unsigned eImpactResult;
    float fEnvironmentTimer;
    float fConeAngleTangent;
    float fInitialCollisionSphereRadius;
    NiPoint3 Origin;
    hknpBSWorld *spCollisionShape;
    BSTArray<hknpBodyId> Collisions;

protected:
    virtual bool HandleHits(const hknpAllHitsCollector &arCollector, const NiPoint3 &, const NiPoint3 &pos);
};

extern bhkWorld *FUN_1403b49a0(const TESObjectCELL *self);
extern void FUN_141d6d890(const hknpBSWorld *self);
extern void FUN_141d6d8b0(const hknpBSWorld *self);
extern void FUN_141d6d8f0(const hknpBSWorld *self);
extern TESObjectREFR *FUN_14063baf0(const hknpBSWorld &arWorld, hknpBodyId aBodyId);
extern bool FUN_140fd5070(Projectile *self, TESObjectREFR *apTarget, int aeCollisionLayer);
extern bool FUN_140fa8b20(ConeProjectile *self, TESObjectREFR *apCollidee, bhkWorld *apWorld, const NiPoint3 &aCollisionLocation);
extern BGSProjectile *FUN_140fce280(const Projectile *self);
extern float FUN_14063bb20(float afBaseForce, CFilter filter, float afBodyMass, bool abUseMinMass);
extern void FUN_141d6d180(hknpBSWorld *self, hknpBodyId bodyId, const hkVector4f &impulse);
extern void FUN_141d6d1b0(hknpBSWorld *self, hknpBodyId bodyId, const hkVector4f &angularImpulse);
extern float FUN_141b12e50(float aMin, float aMax);
extern void FUN_140fd4e00(Projectile *self, TESObjectREFR *apTargetRef, const NiPoint3 &arHitLocation, float afEffectiveness, float afAreaOverride);
extern void *FUN_140fce8f0(Projectile *self, TESObjectREFR *apRef);
extern BGSMaterialType *FUN_140fd1d60(Projectile *self, TESObjectREFR *apTargetRef, const NiPoint3 &arHitLocation, const hknpCollisionResult &arResult, NiNode *apClosestBone, int aeDamagedLimb);
extern bool FUN_140fd4ad0(Projectile *self, TESObjectREFR *apTargetRef, const NiPoint3 &arHitLocation, const NiPoint3 &arHitNormal, int aeCollisionLayer, unsigned int auiMaterial);
extern void FUN_140fc8210(Projectile::ImpactCreation *self, TESObjectREFR *apCollidee, const hknpCollisionResult &arResult, bool abRaycast);

extern __declspec(thread) bool DAT_146a8d539;
extern SettingT<GameSettingCollection> DAT_14372be18;
extern SettingT<GameSettingCollection> DAT_14372be30;
extern SettingT<GameSettingCollection> DAT_14372be48;
extern SettingT<GameSettingCollection> DAT_14372be60;

struct WorldLock {
    enum Mode { Read, Write, None };
    hknpBSWorld *world;
    Mode mode;
    WorldLock(bhkWorld *apWorld) : mode(Write) {
        if (!DAT_146a8d539) {
            world = apWorld->spWorldNP;
            if (world)
                FUN_141d6d890(world);
        } else {
            world = 0;
            mode = None;
        }
    }
    void Unlock() {
        if (world) {
            if (mode == Read)
                FUN_141d6d8f0(world);
            else
                FUN_141d6d8b0(world);
        }
    }
};

static __forceinline void HavokToWorld(NiPoint3 &arOut, const hkVector4f &arVector) {
    float fX = arVector.getComponent(0).getReal();
    arOut.x = fX * DAT_1437b2ae0;
    float fY = arVector.getComponent(1).getReal();
    arOut.y = fY * DAT_1437b2ae0;
    float fZ = arVector.getComponent(2).getReal();
    arOut.z = fZ * DAT_1437b2ae0;
}

static __forceinline void WorldToHavok(hkVector4f &arOut, const NiPoint3 &arPoint) {
    arOut(3) = 0.0f;
    arOut(0) = arPoint.x * DAT_145ad6c58;
    arOut(1) = arPoint.y * DAT_145ad6c58;
    arOut(2) = arPoint.z * DAT_145ad6c58;
}

// src: PC_PDB_2019 0x140fa80f0
bool ConeProjectile::HandleHits(const hknpAllHitsCollector &arCollector, const NiPoint3 &, const NiPoint3 &pos) {
    bhkWorld *pWorld = pParentCell ? FUN_1403b49a0(pParentCell) : 0;
    if (!pWorld)
        return false;

    WorldLock lock(pWorld);
    for (int i = 0; i < arCollector.getNumHits(); ++i) {
        const hknpCollisionResult &hit = arCollector.getHits()[i];
        int eLayer = hit.m_hitBodyInfo.m_shapeCollisionFilterInfo & 0x7f;
        TESObjectREFR *pRef = FUN_14063baf0(*pWorld->spWorldNP, hit.m_hitBodyInfo.m_bodyId);
        TESObjectREFR *pActorRef = (pRef && pRef->AsActor()) ? pRef : 0;
        if (!pActorRef) {
            if (pRef && FUN_140fd5070(this, pRef, eLayer))
                continue;
            if (Collisions.IsInArray(hit.m_hitBodyInfo.m_bodyId))
                continue;
        }

        NiPoint3 hitPos;
        HavokToWorld(hitPos, hit.m_position);
        NiPoint3 normal;
        HavokToWorld(normal, hit.m_normal);
        if (!pActorRef) {
            Collisions.Add(hit.m_hitBodyInfo.m_bodyId);
            bool bHasLOS = false;
            const hknpBody &body = pWorld->spWorldNP->getBody(hit.m_hitBodyInfo.m_bodyId);
            if (body.isDynamic() || eLayer == 0x14) {
                if (FUN_140fa8b20(this, 0, pWorld, hitPos)) {
                    bHasLOS = true;
                    NiPoint3 direction = hitPos - Origin;
                    direction.Unitize();
                    NiPoint3 hitDirection = hitPos;
                    hitDirection.Unitize();
                    float fAngle = acosf(hitDirection.Dot(direction)) * DAT_1437b2ad8;
                    if (fAngle < 90.0f)
                        fAngle = 90.0f;
                    float fForce = ((90.0f - fAngle) * DAT_14372be30.uValue.f + DAT_14372be18.uValue.f) * FUN_140fce280(this)->fForce;
                    const hknpMotion &motion = pWorld->spWorldNP->getMotion(body.m_motionId);
                    CFilter filter;
                    filter.value = hit.m_hitBodyInfo.m_shapeCollisionFilterInfo;
                    float fMass = motion.getMass().getReal();
                    float fImpulse = FUN_14063bb20(fForce, filter, fMass, true);
                    hkVector4f impulseHk;
                    WorldToHavok(impulseHk, direction * fImpulse * DAT_14372be48.uValue.f);
                    FUN_141d6d180(pWorld->spWorldNP, hit.m_hitBodyInfo.m_bodyId, impulseHk);
                    WorldToHavok(impulseHk, NiPoint3(FUN_141b12e50(-1.0f, 1.0f), FUN_141b12e50(-1.0f, 1.0f), FUN_141b12e50(-1.0f, 1.0f)) * fImpulse * DAT_14372be60.uValue.f);
                    FUN_141d6d1b0(pWorld->spWorldNP, hit.m_hitBodyInfo.m_bodyId, impulseHk);
                }
            }
            if (pRef && dynamic_cast<TESMagicTargetForm *>(pRef->pObjectReference)) {
                if (bHasLOS || FUN_140fa8b20(this, pRef, pWorld, hitPos))
                    FUN_140fd4e00(this, pRef, hitPos, -1.0f, -1.0f);
            }
        } else if (!FUN_140fce8f0(this, pActorRef)) {
            ImpactCreation impactCData;
            FUN_140fc8210(&impactCData, pActorRef, arCollector.getHits()[i], false);
            unsigned uiImpact = AddImpact(impactCData);
            Actor *pActor = pActorRef->AsActor();
            if (uiImpact != 0xffffffff && pActor && FUN_140fa8b20(this, pActorRef, pWorld, hitPos)) {
                Impacts[uiImpact].bSpellCast = true;
                BGSMaterialType *pMaterial = FUN_140fd1d60(this, pActor, hitPos, arCollector.getHits()[i], 0, -1);
                FUN_140fd4ad0(this, pActor, hitPos, normal, eLayer, pMaterial ? pMaterial->materialID : 0);
            }
        }
    }
    lock.Unlock();
    return true;
}
}   // namespace f4m_140fa80f0
#pragma pop_macro("HK_MASKTOCMP_F")
#pragma pop_macro("hkSse_floatTwo")
