// src/f4staging/f4blk_140fb0000_0_f4_mbsintrusiverefcounted-nipoint3a-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include "Setting.h"
#include "Actor.h"
#include "NiPointer.h"
#include "BSIntrusiveRefCounted.h"
#include "BSPointerHandle.h"

// @f4 0x140fb05d0
#pragma push_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140fb05d0 {
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS

extern const __m128 DAT_142c49380, DAT_142c4a520, DAT_142c6a730;
extern __m128 DAT_145ad6ce0, DAT_145ad6cf0;
extern float DAT_145ad6ca0;
extern SettingT<INISettingCollection> DAT_1437b2bc0;
extern SettingT<GameSettingCollection> fExplosionForceMultAngular, fExplosionForceMultLinear,
    fExplosionMaxImpulse, fExplosionSourceRefMult, fExplosionForceClutterUpBias;

static __forceinline __m128 dot3(__m128 a, __m128 b) {
    __m128 product = _mm_mul_ps(a, b);
    __m128 yz = _mm_shuffle_ps(product, product, _MM_SHUFFLE(2, 1, 2, 1));
    product = _mm_add_ss(product, yz);
    yz = _mm_shuffle_ps(yz, yz, _MM_SHUFFLE(1, 1, 1, 1));
    return _mm_add_ss(product, yz);
}

#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS

// SIMD loads and stores require aligned point storage.
struct __declspec(align(16)) AlignedPoint : NiPoint3A {
    AlignedPoint(const NiPoint3& p) : NiPoint3A(p) {}
    AlignedPoint(__m128 v) { _mm_store_ps(&x, v); }
    AlignedPoint operator-(const NiPoint3A& p) const { return _mm_sub_ps(_mm_load_ps(&x), p); }
};

static __forceinline AlignedPoint operator*(const AlignedPoint& point, float scale) {
    return _mm_mul_ps(_mm_load_ps(&point.x), _mm_set1_ps(scale));
}

static __forceinline void Unitize(AlignedPoint& direction) {
    __m128 v = _mm_load_ps(&direction.x);
    __m128 square = dot3(v, v);
    __m128 length = _mm_sqrt_ps(_mm_shuffle_ps(square, square, 0));
    __m128 unit = _mm_div_ps(v, length);
    __m128 valid = _mm_cmpneq_ps(length, _mm_setzero_ps());
    __m128 finite = _mm_cmpneq_ps(length, DAT_142c4a520);
    unit = _mm_and_ps(unit, valid);
    _mm_store_ps(&direction.x, _mm_and_ps(unit, finite));
}

static __forceinline hkVector4f PhysicsVector(const AlignedPoint& point) {
    hkVector4f v;
    v.m_quad = _mm_and_ps(_mm_mul_ps(_mm_load_ps(&point.x), DAT_145ad6cf0), DAT_142c49380);
    return v;
}

struct BGSExplosionData {
    char effectsAndProjectile[0x44];
    float fForce;
};
class BGSExplosion {
  public:
    char components[0xd8];
    BGSExplosionData Data;
};
class NiAVObject;
extern TESObjectREFR* FUN_140408580(NiAVObject*);

class bhkRagdollPenetrationUtil : public BSIntrusiveRefCounted {
  public:
    virtual ~bhkRagdollPenetrationUtil();
    char state[0x3c];
    bool bAttemptToInitializeNextUpdate;
};
template <> class BSTSmartPointer<bhkRagdollPenetrationUtil, BSTSmartPointerIntrusiveRefCount> {
  public:
    bhkRagdollPenetrationUtil* ptr;
    BSTSmartPointer() : ptr(0) {}
    ~BSTSmartPointer() {
        bhkRagdollPenetrationUtil* p = ptr;
        if (p && !p->DecRef())
            delete p;
    }
};

class hknpBSWorld;
struct hknpBodyId {
    unsigned value;
};
class CFilter {
  public:
    unsigned uiFilter;
};
class bhkNPCollisionObject {
  public:
    char objectState[0x10];
    NiAVObject* m_pkSceneObject;
    bool GetCenterOfMassInWorld(hkVector4f&) const;
    CFilter GetCollisionFilterInfo() const;
    float GetMass() const;
    bool ApplyLinearImpulse(const hkVector4f&);
    bool GetLinearVelocity(hkVector4f&) const;
    bool SetLinearVelocity(const hkVector4f&);
    hknpBodyId GetBodyId() const;
    bool ApplyAngularImpulse(const hkVector4f&);
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
struct HandleEntry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry DAT_1438cd030[];

// Resolving a const handle leaves the input unchanged.
// @f4-second-body 0x14000ac90
bool FUN_14000ac90(const RefHandle& aHandle, NiPointer<TESObjectREFR>& spSmartPointerOut) {
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        HandleEntry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<TESObjectREFR*>(rEntry.spPointer.operator->());
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut->m_uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut != 0;
}

namespace TESHavokUtilities {
float ScaleGameplayImpulseForce(float, CFilter, float, bool);
}
extern hknpBSWorld* FUN_141d7f860(const bhkNPCollisionObject*);
namespace TESHavokUtilities {
TESObjectREFR* FindBodyIdRef(const hknpBSWorld&, hknpBodyId);
}
extern bool FUN_140d73bd0(const Actor*,
                          BSTSmartPointer<bhkRagdollPenetrationUtil, BSTSmartPointerIntrusiveRefCount>&);
namespace BSRandom {
float Float(float, float);
}
class Explosion : public TESObjectREFR {
  public:
    char explosionState[0x594 - 0x110];
    RefHandle hExplodedRef;

  protected:
    void PushBody(bhkNPCollisionObject*);
};

// src: PC_PDB_2019 0x140fb05d0
void Explosion::PushBody(bhkNPCollisionObject* apColObj) {
    if (!apColObj)
        return;
    float force = reinterpret_cast<BGSExplosion*>(data.pObjectReference)->Data.fForce;
    if (force > 0.0f) {
        hkVector4f tmp;
        apColObj->GetCenterOfMassInWorld(tmp);
        AlignedPoint rbLoc(_mm_mul_ps(_mm_load_ps(&tmp(0)), DAT_145ad6ce0));
        AlignedPoint direction = rbLoc - data.Location;
        Unitize(direction);
        CFilter bodyFilter = apColObj->GetCollisionFilterInfo();
        unsigned layer = bodyFilter.uiFilter & 127;
        if (layer == 8 || layer == 32 || layer == 33)
            direction.z += fExplosionForceClutterUpBias.uValue.f;
        bool exploded = false;
        RefHandle handle = hExplodedRef;
        NiPointer<TESObjectREFR> spexpRef;
        FUN_14000ac90(handle, spexpRef);
        NiPointer<TESObjectREFR> bodyRef(FUN_140408580(apColObj->m_pkSceneObject));
        if (spexpRef && bodyRef && bodyRef == spexpRef) {
            force *= fExplosionSourceRefMult.uValue.f;
            exploded = true;
        }
        force = TESHavokUtilities::ScaleGameplayImpulseForce(force, bodyFilter, apColObj->GetMass(), true);
        if (!exploded && force >= fExplosionMaxImpulse.uValue.f)
            force = fExplosionMaxImpulse.uValue.f;
        AlignedPoint linImplNi = direction * force * fExplosionForceMultLinear.uValue.f;
        hkVector4f linImpl = PhysicsVector(linImplNi);
        apColObj->ApplyLinearImpulse(linImpl);
        hkVector4f linVel;
        apColObj->GetLinearVelocity(linVel);
        float maxSpeed = DAT_1437b2bc0.uValue.f * DAT_145ad6ca0;
        if (linVel.lengthSquared<3>().getReal() > maxSpeed * maxSpeed) {
            linVel.normalize<3>();
            linVel.m_quad = _mm_mul_ps(linVel.m_quad, _mm_set1_ps(maxSpeed));
            apColObj->SetLinearVelocity(linVel);
            if (FUN_141d7f860(apColObj)) {
                TESObjectREFR* ref =
                    TESHavokUtilities::FindBodyIdRef(*FUN_141d7f860(apColObj), apColObj->GetBodyId());
                if (ref) {
                    Actor* actor = ref->cFormType == 65 ? static_cast<Actor*>(ref) : 0;
                    BSTSmartPointer<bhkRagdollPenetrationUtil, BSTSmartPointerIntrusiveRefCount>
                        spragdollPenUtil;
                    if (actor && FUN_140d73bd0(actor, spragdollPenUtil))
                        spragdollPenUtil.ptr->bAttemptToInitializeNextUpdate = true;
                }
            }
        }
        AlignedPoint kangularForce(
            NiPoint3(BSRandom::Float(-1, 1), BSRandom::Float(-1, 1), BSRandom::Float(-1, 1)));
        AlignedPoint angImplNi = kangularForce * force * fExplosionForceMultAngular.uValue.f;
        hkVector4f angImpl = PhysicsVector(angImplNi);
        hkSimdFloat32 maxAngular;
        maxAngular.m_real = DAT_142c6a730;
        angImpl.setClampedToMaxLength(angImpl, maxAngular);
        apColObj->ApplyAngularImpulse(angImpl);
    }
}
}   // namespace f4m_140fb05d0
#pragma pop_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
