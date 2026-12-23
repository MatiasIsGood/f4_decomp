// src/f4staging/f4blk_1407d0000_6_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "Setting.h"
#include "TESObjectREFR.h"
#include <math.h>
#include <string.h>

// @f4 0x1407d6eb0
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_1407d6eb0 {
#define g_vectorfConstants DAT_143828450
#define hkSse_floatTwo DAT_142db9e90
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0

extern __declspec(thread) bool DAT_146a8d539; // thread is inside a physics step

struct MemoryContext {
    unsigned previous;
    explicit MemoryContext(unsigned context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    void Restore() const { DAT_146a8c9c0 = previous; }
};

struct hknpBodyId : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> {};
struct hknpMotionId : hkHandle<unsigned, 0x7fffffff, struct hknpMotionIdBaseDiscriminant> {};

class hknpThreadSafetyCheck {
  public:
    void acquireReadAccess();
    void releaseReadAccess();
};

class hknpShape : public hkReferencedObject {
  public:
    // The two slots preceding calcAabb follow the inherited reference methods.
    virtual void slot4();
    virtual void slot5();
    virtual void calcAabb(const hkTransformf &transform, hkAabb &aabbOut) const = 0;
};
class hknpBody {
  public:
    hkTransformf m_transform;
    unsigned m_flags;
    char pad44[0x68 - 0x44];
    hknpMotionId m_motionId;
    unsigned m_broadPhaseId;
    char pad70[0x90 - 0x70];

    bool isStaticOrKeyframed() const { return (m_flags & 5) != 0; }
    bool isAddedToWorld() const { return m_broadPhaseId + 1 != 0; }
};

struct hknpMotion {
    hkVector4f m_centerOfMass;
    char pad10[0x10];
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

class hknpWorld {
  public:
    char pad000[0x20];
    hknpBody *m_bodies;
    char pad028[0xe0 - 0x28];
    hknpMotion *m_motions;
    char pad0e8[0x5b0 - 0xe8];
    hkVector4f m_gravity;
    char pad5c0[0x690 - 0x5c0];
    mutable hknpThreadSafetyCheck m_check;

    struct ReadAccess {
        hknpThreadSafetyCheck *check;
        __forceinline ReadAccess(hknpThreadSafetyCheck *c) : check(c) { check->acquireReadAccess(); }
        __forceinline void Release() { check->releaseReadAccess(); }
    };
    __forceinline const hknpBody &getBody(hknpBodyId aId) const {
        ReadAccess access(&m_check);
        const hknpBody &body = m_bodies[(int)aId.value()];
        access.Release();
        return body;
    }
    __forceinline const hknpMotion &getMotion(hknpMotionId aId) const {
        ReadAccess access(&m_check);
        const hknpMotion &motion = m_motions[(int)aId.value()];
        access.Release();
        return motion;
    }
    __forceinline const hkVector4f &getGravity() const {
        ReadAccess access(&m_check);
        access.Release();
        return m_gravity;
    }
};

class hknpBSWorld : public hknpWorld {};
class NiAVObject;
class bhkNPCollisionObject {
  public:
    static bhkNPCollisionObject *Getbhk(const hknpBody &);
    const hknpShape *GetShape() const;
    bool IsBodyConstrained() const;
};

struct BodyIdSet {
    struct Entry {
        hknpBodyId key;
        Entry *next;
    };
    struct NoOpPreviousValueFunctor {};
    unsigned pad00;
    unsigned capacity;
    unsigned freeCount;
    unsigned lastFree;
    Entry *sentinel;
    void *allocator;
    Entry *entries;
};

extern NiAVObject *FUN_141d8c5f0(const hknpBSWorld &arWorld, hknpBodyId aBodyId);
extern TESObjectREFR *FUN_140408580(NiAVObject *apAVObjectIn);
extern void FUN_1414b2d30(const hknpWorld *self, hknpBodyId bodyId, hkAabb &aabbOut);
namespace TESHavokUtilities {
float GetTotalBuoyancy(const hknpBody &arBody);
}

extern void FUN_1416540a0(hkVector4f *self, const hkMatrix3f &a, const hkVector4f &b);
extern void FUN_141d6d890(const hknpBSWorld *self);
extern void FUN_141d6d1e0(hknpBSWorld *self, hknpBodyId bodyId, const hkVector4f &impulse,
                          const hkVector4f &position);
extern void FUN_141d6d8f0(const hknpBSWorld *self);
extern void FUN_141d6d8b0(const hknpBSWorld *self);
extern void FUN_1407d8e80(hknpBSWorld *apPhysicsWorld, hknpBodyId aBodyId, float aGravityFactor);
extern const hkVector4f &FUN_1414b3570(const hknpWorld *self, hknpBodyId bodyId);
extern void FUN_1414b3600(const hknpWorld *self, hknpBodyId bodyId, hkVector4f &angularVelocity);
extern void FUN_141d6d0c0(hknpBSWorld *self, hknpBodyId bodyId, const hkVector4f &linearVelocity);
extern void FUN_141d6d120(hknpBSWorld *self, hknpBodyId bodyId, const hkVector4f &angularVelocity);
namespace BSCRC32 {
void GenerateCRC(unsigned &aiCRC, unsigned auiData, unsigned aInitialValue);
}
extern bool FUN_140410c60(TESObjectREFR *self);

extern bool FUN_140639a70(BodyIdSet *self, BodyIdSet::Entry *apTable, unsigned int auiHashValue,
                          const hknpBodyId &aKey, const hknpBodyId &aValue,
                          BodyIdSet::NoOpPreviousValueFunctor &arPreviousValueHandler);
extern void FUN_14063a720(BodyIdSet *self);

extern BodyIdSet DAT_14374a1f0; // bodies currently in water
extern BodyIdSet DAT_14374a1c0; // bodies processed this update

extern SettingT<INISettingCollection> DAT_14374a100;
extern SettingT<INISettingCollection> DAT_14374a140;
extern SettingT<INISettingCollection> DAT_14374a158;
extern SettingT<INISettingCollection> DAT_14374a170;
extern SettingT<INISettingCollection> DAT_14374a188;
extern SettingT<INISettingCollection> DAT_14374a1a0;
extern SettingT<GameSettingCollection> DAT_14372b428;
extern SettingT<GameSettingCollection> DAT_14372b470;
extern SettingT<GameSettingCollection> DAT_14372b488;
extern SettingT<GameSettingCollection> DAT_14372b4a0;

struct WorldWriteLock {
    enum Mode { Read, Write, None };
    hknpBSWorld *world;
    Mode mode;
    __forceinline WorldWriteLock(hknpBSWorld *apWorld) : world(apWorld), mode(Write) {
        if (!DAT_146a8d539) {
            FUN_141d6d890(world);
        } else {
            world = 0;
            mode = None;
        }
    }
    __forceinline void Unlock() {
        if (world) {
            if (mode == Read)
                FUN_141d6d8f0(world);
            else
                FUN_141d6d8b0(world);
        }
    }
};

static __forceinline unsigned Hash(const hknpBodyId &key) {
    unsigned crc;
    BSCRC32::GenerateCRC(crc, key.value(), 0);
    return crc;
}

static __forceinline bool Contains(const BodyIdSet &set, const hknpBodyId &key) {
    unsigned hash;
    BSCRC32::GenerateCRC(hash, key.value(), 0);
    if (set.entries) {
        const BodyIdSet::Entry *cursor = set.entries + ((set.capacity - 1) & size_t(hash));
        if (cursor && cursor->next) {
            do {
                if (cursor->key.value() == key.value())
                    return true;
                cursor = cursor->next;
            } while (cursor && cursor != set.sentinel);
        }
    }
    return false;
}

static __forceinline void Remove(BodyIdSet &set, const hknpBodyId &key) {
    unsigned hash;
    BSCRC32::GenerateCRC(hash, key.value(), 0);
    if (set.entries) {
        BodyIdSet::Entry *entry = set.entries + ((set.capacity - 1) & size_t(hash));
        if (entry->next) {
            BodyIdSet::Entry *previous = 0;
            do {
                if (entry->key.value() == key.value()) {
                    BodyIdSet::Entry *next = entry->next;
                    if (next == set.sentinel) {
                        if (previous)
                            previous->next = set.sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(BodyIdSet::Entry), next, sizeof(BodyIdSet::Entry));
                        next->next = 0;
                    }
                    ++set.freeCount;
                    break;
                }
                previous = entry;
                entry = entry->next;
            } while (entry != set.sentinel);
        }
    }
}

static __forceinline void Insert(BodyIdSet &set, const hknpBodyId &key) {
    BodyIdSet::NoOpPreviousValueFunctor functor;
    unsigned hash = Hash(key);
    while (!FUN_140639a70(&set, set.entries, hash, key, key, functor))
        FUN_14063a720(&set);
}

static __forceinline int IndexOfMaxComponent(const hkVector4f &v) {
    return v(0) < v(1) ? (v(1) < v(2) ? 2 : 1) : (v(0) < v(2) ? 2 : 0);
}

static __forceinline int IndexOfMinComponent(const hkVector4f &v) {
    return v(0) > v(1) ? (v(1) > v(2) ? 2 : 1) : (v(0) > v(2) ? 2 : 0);
}

namespace BGSWaterCollisionManager {
void PlaySplashEffects(hknpBodyId aBodyId, hknpBSWorld *apPhysicsWorld, float afWaterHeight);
enum RB_RESULT { RB_NONE, RB_LEFT_WATER, RB_IN_WATER, RB_STAYED_IN_WATER };

// src: PC_PDB_2019 0x1407d6eb0
RB_RESULT ProcessBody(hknpBodyId aBodyId, hknpBSWorld *apPhysicsWorld, float afTime, float afWaterHeight) {
    MemoryContext context(0x22);
    RB_RESULT result = RB_NONE;
    const hknpBody &body = apPhysicsWorld->getBody(aBodyId);
    TESObjectREFR *pRef = FUN_140408580(FUN_141d8c5f0(*apPhysicsWorld, aBodyId));
    if (pRef)
        pRef->IncRefCount();

    hkAabb aabb;
    FUN_1414b2d30(apPhysicsWorld, aBodyId, aabb);
    if (aabb.m_min(2) <= afWaterHeight) {
        if (!body.isStaticOrKeyframed() && body.isAddedToWorld()) {
            bhkNPCollisionObject *pColObj = bhkNPCollisionObject::Getbhk(body);
            hkAabb shapeAabb;
            if (pColObj) {
                hkPadSpu<const hknpShape *> pShape = pColObj->GetShape();
                if (pShape)
                    pShape->calcAabb(hkTransformf::getIdentity(), shapeAabb);
            }

            float fBuoyancy = TESHavokUtilities::GetTotalBuoyancy(body);
            bool bConstrained;
            if (pColObj)
                bConstrained = pColObj->IsBodyConstrained();
            else
                bConstrained = false;
            bool bFree = !bConstrained;

            hkVector4f centerOfMass = apPhysicsWorld->getMotion(body.m_motionId).m_centerOfMass;
            float fSubmerged = (afWaterHeight - centerOfMass(2)) / (aabb.m_max(2) - centerOfMass(2));
            if (fSubmerged <= DAT_14374a170.uValue.f && fBuoyancy > 0.0f)
                fBuoyancy *= DAT_14374a188.uValue.f;

            float fMass = apPhysicsWorld->getMotion(body.m_motionId).getMass().getReal();
            const hkVector4f &gravity = apPhysicsWorld->getGravity();
            hkVector4f force;
            force.setMul(hkSimdFloat32(-(fMass * fBuoyancy)), gravity);

            hkVector4f dimensions;
            dimensions.setSub(shapeAabb.m_max, shapeAabb.m_min);
            int iMax = IndexOfMaxComponent(dimensions);
            int iMin = IndexOfMinComponent(dimensions);

            hkVector4f forceLocation;
            if (bFree) {
                hkVector4f offset;
                offset.set(0.0f, 0.0f, 0.0f, 0.0f);
                const float &fMin = dimensions(iMin);
                float fMax = dimensions(iMax);
                float fTolerance = DAT_14374a140.uValue.f * fMin;
                if (fMax > fMin + fTolerance || fMax < fMin - fTolerance) {
                    offset(iMin) = DAT_14374a158.uValue.f * fMin * fMax * (fBuoyancy == 0.0f ? 0.0f : 1.0f);
                    FUN_1416540a0(&forceLocation, body.m_transform.getRotation(), offset);
                    forceLocation.add(centerOfMass);
                } else {
                    forceLocation = centerOfMass;
                }
            } else {
                forceLocation = centerOfMass;
            }

            hkSimdFloat32 time = hkSimdFloat32::fromFloat(afTime);
            if (centerOfMass(2) < afWaterHeight - DAT_14374a140.uValue.f * dimensions(iMin)) {
                WorldWriteLock lock(apPhysicsWorld);
                hkVector4f impulse;
                impulse.setMul(time, force);
                FUN_141d6d1e0(apPhysicsWorld, aBodyId, impulse, forceLocation);
                lock.Unlock();
            }
            FUN_1407d8e80(apPhysicsWorld, aBodyId, DAT_14374a1a0.uValue.f);

            hkVector4f linVelocity = FUN_1414b3570(apPhysicsWorld, aBodyId);
            float fZ = linVelocity.getComponent<2>().getReal();
            linVelocity(2) = 0.0f;
            fZ *= expf(DAT_14372b488.uValue.f * -1.0f * afTime);
            if (linVelocity.length<3>().getReal() > DAT_14372b428.uValue.f)
                linVelocity.mul(expf(DAT_14372b470.uValue.f * -1.0f * afTime));
            linVelocity(2) = fZ;

            hkVector4f angVelocity;
            FUN_1414b3600(apPhysicsWorld, aBodyId, angVelocity);
            angVelocity.mul(expf(DAT_14372b4a0.uValue.f * -1.0f * afTime));
            {
                WorldWriteLock lock(apPhysicsWorld);
                FUN_141d6d0c0(apPhysicsWorld, aBodyId, linVelocity);
                FUN_141d6d120(apPhysicsWorld, aBodyId, angVelocity);
                lock.Unlock();
            }

            if (Contains(DAT_14374a1f0, aBodyId)) {
                result = RB_STAYED_IN_WATER;
            } else {
                if (!pRef || !FUN_140410c60(pRef))
                    PlaySplashEffects(aBodyId, apPhysicsWorld, afWaterHeight * DAT_14374a100.uValue.f);
                result = RB_IN_WATER;
            }
            Insert(DAT_14374a1f0, aBodyId);
        }
    } else {
        if (Contains(DAT_14374a1f0, aBodyId)) {
            if (!pRef || FUN_140410c60(pRef))
                PlaySplashEffects(aBodyId, apPhysicsWorld, afWaterHeight * DAT_14374a100.uValue.f);
            result = RB_LEFT_WATER;
            FUN_1407d8e80(apPhysicsWorld, aBodyId, 1.0f);
        }
        Remove(DAT_14374a1f0, aBodyId);
    }
    Insert(DAT_14374a1c0, aBodyId);
    if (pRef)
        pRef->DecRefCount();
    context.Restore();
    return result;
}
}
}   // namespace f4m_1407d6eb0
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")
