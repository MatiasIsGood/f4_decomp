// src/f4staging/f4blk_140630000_8_f4_mbsintrusiverefcounted-hkdisablemathconstructors-nipoint3copy-nipoint3ops.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "NiTransform.h"
#include "NiRefObject.h"
#include "BSIntrusiveRefCounted.h"
#include "TESObjectREFR.h"
#include "hkAabb16.h"

// @f4 0x140638170
#pragma push_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace f4m_140638170 {
// src: PC_PDB_2019 0x140638170
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
namespace DirectX {
    struct __declspec(align(16)) XMVECTORI32 { __m128 v; };
    extern const XMVECTORI32 g_XMMask3,g_XMMaskW;
}

struct hknpBodyId : hkHandle<hkUint32, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> {
    explicit __forceinline hknpBodyId(int id = 0x7fffffff) : hkHandle(id) {}
};

typedef hkArray<hknpBodyId, hkContainerHeapAllocator> BodyIds;

template<class T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator> {
    T* m_localMemory;
    int m_initialCapacity;
public:
    __forceinline hkLocalArray(int capacity) : m_initialCapacity(capacity) {
        T* mem = hkAllocateStack<T>(capacity);
        this->m_data = mem;
        m_localMemory = mem;
        this->m_capacityAndFlags = capacity | this->DONT_DEALLOCATE_FLAG;
    }
    __forceinline ~hkLocalArray() {
        if (m_localMemory == this->begin()) {
            this->clear();
        }
        hkDeallocateStack(m_localMemory, m_initialCapacity);
    }
};

struct hknpMotionId : hkHandle<hkUint32, 0x7fffffff, struct hknpMotionIdBaseDiscriminant> {
    explicit __forceinline hknpMotionId(int id = 0x7fffffff) : hkHandle(id) {}
};

class hknpShape;

class hknpBody {
public:
    hkTransformf m_transform;
    unsigned int m_flags;
    unsigned int m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id;
    hknpBodyId m_nextAttachedBodyId;
    hknpMotionId m_motionId;
    unsigned int m_broadPhaseId;
    unsigned char m_remaining[32];
};

class hknpMotion {
public:
    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    unsigned char m_inverseInertia[8];
    hknpBodyId m_firstAttachedBodyId;
    unsigned char m_remaining[84];
};

class hknpThreadSafetyCheck {
    unsigned char m_state[56];
public:
    void acquireReadAccess();
    void acquireWriteAccess();
    void releaseReadAccess();
    void releaseWriteAccess();
};

struct hknpActivationBehavior {
    enum Enum { ACTIVATE = 1 };
};

class ReadAccess {
    hknpThreadSafetyCheck* m_check;
public:
    __forceinline explicit ReadAccess(hknpThreadSafetyCheck& check) : m_check(&check) { m_check->acquireReadAccess(); }
    __forceinline ~ReadAccess() { m_check->releaseReadAccess(); }
};

class WriteAccess {
    hknpThreadSafetyCheck* m_check;
public:
    __forceinline explicit WriteAccess(hknpThreadSafetyCheck& check) : m_check(&check) { m_check->acquireWriteAccess(); }
    __forceinline ~WriteAccess() { m_check->releaseWriteAccess(); }
};

class hknpWorld {
public:
    unsigned char m_header[32];
    hknpBody* m_bodies;
    int m_numBodies;
    unsigned char m_gap[180];
    hknpMotion* m_motions;
    unsigned char m_managers[1448];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
    unsigned char m_tail[8];

    void getBodyAabb(hknpBodyId, hkAabb&) const;
    const hkVector4f& getBodyLinearVelocity(hknpBodyId) const;

    __forceinline hknpBody& accessBody(hknpBodyId id) {
        WriteAccess scope(m_threadSafetyCheck);
        hknpBody& body = m_bodies[static_cast<int>(id.value())];
        return body;
    }

    __forceinline const hknpBody& getBody(const hknpBodyId& id) const {
        ReadAccess scope(m_threadSafetyCheck);
        const hknpBody& body = m_bodies[static_cast<int>(id.value())];
        return body;
    }

    __forceinline const hknpMotion& getMotion(hknpMotionId id) const {
        ReadAccess scope(m_threadSafetyCheck);
        const hknpMotion& motion = m_motions[static_cast<int>(id.value())];
        return motion;
    }

    __forceinline const hkVector4f& getBodyPosition(hknpBodyId id) const {
        m_threadSafetyCheck.acquireReadAccess();
        const hkVector4f& p = getBody(id).m_transform.getTranslation();
        m_threadSafetyCheck.releaseReadAccess();
        return p;
    }
};

class hknpBSWorld : public hknpWorld {
    unsigned char m_extra[96];
public:
    void setBodyPosition(hknpBodyId, const hkVector4f&, hknpActivationBehavior::Enum);
    void setBodyVelocity(hknpBodyId, const hkVector4f&, const hkVector4f&);
    void activateBody(hknpBodyId);
    void setBodyLinearVelocity(hknpBodyId, const hkVector4f&);
};

class bhkNPCollisionObject {
public:
    static bhkNPCollisionObject* Getbhk(const hknpBody&);
    bool IsBodyConstrained() const;
    bool IsCompoundBody() const;
    hknpBodyId GetBodyId() const;
};

class TESObjectCELL;

class LoadedAreaBound : public NiRefObject {
public:
    hkAabb LoadedBounds;
    TESObjectCELL* pCurrentCell;
    hknpBSWorld* pWorld;
    bool bRecomputeBounds;
protected:
    void FindWarpLocation(TESObjectREFR*, const NiPoint3&, NiPoint3&, const hkAabb&);
    void WarpBody(hknpBodyId& arBodyId, hkArray<hknpBodyId, hkContainerHeapAllocator>& arWarpedBodyIds);
};

namespace bhkUtilFunctions {
    void GatherAttachedAndConstrainedSystemBodies(const hknpBSWorld&, hknpBodyId, BodyIds&);
}

namespace TESHavokUtilities {
    TESObjectREFR* FindBodyIdRef(const hknpBSWorld&, hknpBodyId);
}

extern const __m128 DAT_1459db7a0;
extern const hkVector4f DAT_1459db750;
extern const float DAT_1459db74c;
extern const float DAT_142c48f30;

class hkaNpRagdollRaycastInterface {
public:
    virtual ~hkaNpRagdollRaycastInterface();
};

class bhkRagdollPenetrationUtil : public hkaNpRagdollRaycastInterface, public BSIntrusiveRefCounted {
    unsigned char m_state[60];
public:
    bool bAttemptToInitializeNextUpdate;
};

template<>
class BSTSmartPointer<bhkRagdollPenetrationUtil, BSTSmartPointerIntrusiveRefCount> {
public:
    bhkRagdollPenetrationUtil* pPtr;
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() {
        bhkRagdollPenetrationUtil* p = pPtr;
        if (p && !p->DecRef()) {
            delete p;
        }
    }
};

typedef BSTSmartPointer<bhkRagdollPenetrationUtil, BSTSmartPointerIntrusiveRefCount> PenetrationPtr;

class Actor : public TESObjectREFR {
public:
    bool GetRagdollPenetrationUtil(PenetrationPtr&) const;
};

static_assert(sizeof(LoadedAreaBound) == 80 && sizeof(hknpBody) == 144 && sizeof(hknpMotion) == 128 && sizeof(hknpBSWorld) == 1840 && sizeof(hkLocalArray<hknpBodyId>) == 32 && sizeof(bhkRagdollPenetrationUtil) == 80, "PDB layout");

static __forceinline __m128 magnitudeZ(const float& upper, const float& lower, __m128 signMask) {
    const __m128 vertical = _mm_sub_ss(_mm_load_ss(&upper), _mm_set_ss(lower));
    return _mm_and_ps(vertical, signMask);
}

static __forceinline float heightAbs(const hkAabb& a, __m128 mask) {
    return _mm_cvtss_f32(_mm_and_ps(_mm_sub_ss(_mm_load_ss(&a.m_max.m_quad.m128_f32[2]), _mm_load_ss(&a.m_min.m_quad.m128_f32[2])), mask));
}

static __forceinline NiTransform ToNiTransform(const hkTransformf& t) {
    NiTransform out;
    out.m_fScale = 1.0f;
    const __m128 mask = DirectX::g_XMMask3.v;
    _mm_store_ps(out.m_Rotate.m_pEntry[0].m_pt, _mm_and_ps(t.getRotation().getColumn<0>().m_quad, mask));
    _mm_store_ps(out.m_Rotate.m_pEntry[1].m_pt, _mm_and_ps(t.getRotation().getColumn<1>().m_quad, mask));
    _mm_store_ps(out.m_Rotate.m_pEntry[2].m_pt, _mm_and_ps(t.getRotation().getColumn<2>().m_quad, mask));
    // The translation and scale share the final 16 bytes. Preserve scale in W.
    __m128 scale = _mm_and_ps(_mm_load_ps(&out.m_Translate.x), DirectX::g_XMMaskW.v);
    __m128 pos = _mm_mul_ps(t.getTranslation().m_quad, DAT_1459db7a0);
    __m128i temp;
    _mm_store_si128(&temp, _mm_or_si128(_mm_castps_si128(scale), _mm_castps_si128(pos)));
    _mm_store_ps(&out.m_Translate.x, _mm_castsi128_ps(temp));
    return out;
}

// src: PC_PDB_2019 0x140638170
void LoadedAreaBound::WarpBody(hknpBodyId& arBodyId, hkArray<hknpBodyId, hkContainerHeapAllocator>& arWarpedBodyIds) {
    if (!pWorld || !arBodyId.isValid()) {
        return;
    }

    hkAabb bodyAabb;
    pWorld->getBodyAabb(arBodyId, bodyAabb);
    __m128 extents = _mm_sub_ps(bodyAabb.m_max.m_quad, bodyAabb.m_min.m_quad);
    if ((_mm_movemask_ps(_mm_cmplt_ps(_mm_setzero_ps(), extents)) & 7) != 7) {
        return;
    }

    hknpBSWorld& bodyWorld = *pWorld;
    const hknpBody& body = bodyWorld.accessBody(arBodyId);
    TESObjectREFR* const ref = TESHavokUtilities::FindBodyIdRef(*pWorld, arBodyId);
    const NiTransform& nitransf = ToNiTransform(body.m_transform);
    // This local transform is the only source of the original position.
    const NiPoint3* __restrict origin = &nitransf.m_Translate;
    NiPoint3 warpLoc;
    bhkNPCollisionObject* collision = bhkNPCollisionObject::Getbhk(body);
    const __m128 mask = _mm_load_ss(&DAT_142c48f30);
    bool handled = false;

    if (collision && (collision->IsBodyConstrained() || collision->IsCompoundBody())) {
        hkLocalArray<hknpBodyId> constrainedBodyIdA(50);
        bhkUtilFunctions::GatherAttachedAndConstrainedSystemBodies(*pWorld, arBodyId, constrainedBodyIdA);
        if (constrainedBodyIdA.getSize()) {
            constrainedBodyIdA.pushBack(arBodyId);
            handled = true;
            hkAabb constrainedSystemAabb;
            constrainedSystemAabb.setEmpty();
            hkVector4f lo = constrainedSystemAabb.m_min;
            hkVector4f hi = constrainedSystemAabb.m_max;
            bool fixed = false;
            for (hkInt32 i = 0; i < constrainedBodyIdA.getSize() && fixed == false; ++i) {
                hkAabb aabb;
                pWorld->getBodyAabb(constrainedBodyIdA[i], aabb);
                lo.m_quad = _mm_min_ps(lo.m_quad, aabb.m_min.m_quad);
                hi.m_quad = _mm_max_ps(hi.m_quad, aabb.m_max.m_quad);
                const hknpBodyId curId = constrainedBodyIdA.begin()[i];
                hknpBSWorld& world = *pWorld;
                constrainedSystemAabb.m_min = lo;
                constrainedSystemAabb.m_max = hi;
                const hknpBody& curBody = world.getBody(curId);
                if (curBody.m_flags & 1) {
                    fixed = true;
                }
            }
            if (!fixed) {
                FindWarpLocation(ref, *origin, warpLoc, constrainedSystemAabb);
                hkVector4f warpOffset;
                const NiPoint3 delta = warpLoc - *origin;
                const float dy = DAT_1459db74c * delta.y;
                const float dx = delta.x * DAT_1459db74c;
                warpOffset.m_quad.m128_f32[0] = dx;
                warpOffset.m_quad.m128_f32[2] = DAT_1459db74c * delta.z;
                warpOffset.m_quad.m128_f32[1] = dy;
                warpOffset.m_quad.m128_f32[3] = 0.0f;
                warpOffset(2) += _mm_cvtss_f32(magnitudeZ(constrainedSystemAabb.m_max(2), constrainedSystemAabb.m_min(2), mask));

                for (hknpBodyId* it = constrainedBodyIdA.begin(), *end = constrainedBodyIdA.end(); it != end; ++it) {
                    hknpBodyId current = *it;
                    const hknpMotionId& motionId = pWorld->getBody(current).m_motionId;
                    if (pWorld->getMotion(motionId).m_firstAttachedBodyId == current) {
                        hkVector4f bodyPosition = pWorld->getBodyPosition(current);
                        bodyPosition.add(warpOffset);
                        pWorld->setBodyPosition(current, bodyPosition, hknpActivationBehavior::ACTIVATE);
                        pWorld->setBodyVelocity(current, hkVector4f::getZero(), hkVector4f::getZero());
                        pWorld->activateBody(current);
                    }
                    arWarpedBodyIds.pushBack(current);
                }

                Actor* actor = ref ? (ref->cFormType == 0x41 ? static_cast<Actor*>(ref) : 0) : 0;
                PenetrationPtr spragdollPenUtil;
                if (actor && actor->GetRagdollPenetrationUtil(spragdollPenUtil)) {
                    spragdollPenUtil.pPtr->bAttemptToInitializeNextUpdate = true;
                }
            }
        }
    }

    if (!handled) {
        FindWarpLocation(ref, *origin, warpLoc, bodyAabb);
        hkVector4f bodyWarpPosition;
        const float& zComponent = warpLoc.z;
        const float scaledZ = DAT_1459db74c * zComponent;
        const float& xComponent = warpLoc.x;
        const float scaledX = DAT_1459db74c * xComponent;
        const float& yComponent = warpLoc.y;
        const float scaledY = DAT_1459db74c * yComponent;
        bodyWarpPosition.m_quad.m128_f32[0] = scaledX;
        bodyWarpPosition.m_quad.m128_f32[2] = scaledZ;
        bodyWarpPosition.m_quad.m128_f32[1] = scaledY;
        bodyWarpPosition.m_quad.m128_f32[3] = 0.0f;
        bodyWarpPosition.m_quad.m128_f32[2] += heightAbs(bodyAabb, mask);
        pWorld->setBodyPosition(arBodyId, bodyWarpPosition, hknpActivationBehavior::ACTIVATE);
        pWorld->setBodyLinearVelocity(arBodyId, DAT_1459db750);
        arWarpedBodyIds.pushBack(arBodyId);
    }
}
}   // namespace f4m_140638170
#pragma pop_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
