// src/f4staging/f4blk_1407d0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "hkPlanarPrelude.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1407d9070
#pragma push_macro("VSLOT")
namespace f4m_1407d9070 {
#define VSLOT(n) virtual void VirtualSlot##n();

struct hknpBodyIdBaseDiscriminant;
struct hknpMotionIdBaseDiscriminant;

struct hknpBodyId : public hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant>
{
};

struct hknpMotionId : public hkHandle<hkUint32, 0x7fffffff, hknpMotionIdBaseDiscriminant>
{
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();

    struct ReadScope
    {
        ReadScope(hknpThreadSafetyCheck* apCheck) : m_pCheck(apCheck) { m_pCheck->acquireReadAccess(); }
        ~ReadScope() { m_pCheck->releaseReadAccess(); }
        hknpThreadSafetyCheck* m_pCheck;
    };

    hkUint8 m_data[0x28];
};

class hknpBody
{
public:
    const hkTransformf& getTransform() const { return m_transform; }

    hkTransformf m_transform;          // 00
    hkUint32 m_flags;                  // 40
    hkUint32 m_collisionFilterInfo;    // 44
    hkUint8 m_pad48[0x68 - 0x48];
    hknpMotionId m_motionId;           // 68
    hkUint8 m_pad6c[0x70 - 0x6c];
    hkUint16 m_materialId;             // 70
    hkUint8 m_pad72[0x90 - 0x72];
};

class hknpMaterial
{
public:
    hkUint8 m_pad00[0x10];
    hkUint8 m_triggerType;             // 10
    hkUint8 m_pad11[0x50 - 0x11];
};

class hknpMaterialLibrary
{
public:
    const hknpMaterial& getEntry(hkUint16 id) const { return m_entries[id]; }

    hkUint8 m_pad00[0x28];
    hknpMaterial* m_entries;           // 28
};

class hknpMotion
{
public:
    __forceinline const hkSimdFloat32 getInverseMass() const
    {
        hkVector4f invInertia;
        invInertia.load<4>(&m_inverseInertia[0]);
        return invInertia.getComponent<3>();
    }

    hkUint8 m_pad00[0x20];
    hkHalf m_inverseInertia[4];        // 20
    hkUint8 m_pad28[0x80 - 0x28];
};

class hknpWorld
{
public:
    const hkVector4f& getBodyLinearVelocity(hknpBodyId bodyId) const;
    void getBodyAngularVelocity(hknpBodyId bodyId, hkVector4f& velocityOut) const;

    __forceinline const hknpBody& getBody(const hknpBodyId& bodyId) const
    {
        hknpThreadSafetyCheck::ReadScope scope(&m_threadSafetyCheck);
        return m_bodies[bodyId.value()];
    }

    __forceinline const hknpMaterialLibrary* getMaterialLibrary() const
    {
        hknpThreadSafetyCheck::ReadScope scope(&m_threadSafetyCheck);
        return m_materialLibrary;
    }

    __forceinline const hknpMotion& getMotion(hknpMotionId motionId) const
    {
        hknpThreadSafetyCheck::ReadScope scope(&m_threadSafetyCheck);
        return m_motions[motionId.value()];
    }

    hkUint8 m_pad000[0x20];
    hkArray<hknpBody> m_bodies;                   // 020
    hkUint8 m_pad030[0xe0 - 0x30];
    hkArray<hknpMotion> m_motions;                // 0E0
    hkUint8 m_pad0f0[0x5c8 - 0xf0];
    hknpMaterialLibrary* m_materialLibrary;       // 5C8
    hkUint8 m_pad5d0[0x690 - 0x5d0];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;   // 690
};

// stand-in for the Bethesda hknpWorld subclass
class hknpBSWorld : public hknpWorld
{
public:
    void FUN_141d6d180(hknpBodyId bodyId, const hkVector4f& impulse);   // applyBodyLinearImpulse
    void FUN_141d6d1b0(hknpBodyId bodyId, const hkVector4f& impulse);   // applyBodyAngularImpulse

    void FUN_141d6d890();   // markForWrite
    void FUN_141d6d8d0();   // markForRead
    void FUN_141d6d8b0();   // unmarkForWrite
    void FUN_141d6d8f0();   // unmarkForRead
};

class bhkWorld
{
public:
    hkUint8 pad00[0x60];
    hknpBSWorld* pWorld;   // 60
};

extern __declspec(thread) bool DAT_146a8d539;

// stand-in for the scoped hknpBSWorld access lock (same form as verified 0x141dcb240)
class bhkWorldLock
{
public:
    enum LockType
    {
        kRead = 0,
        kWrite = 1,
        kNone = 2
    };

    void Lock()
    {
        if (eType == kRead)
            pWorld->FUN_141d6d8d0();
        else
            pWorld->FUN_141d6d890();
    }

    bhkWorldLock(hknpBSWorld* apWorld, LockType aeType) : pWorld(apWorld), eType(aeType)
    {
        if (!DAT_146a8d539)
        {
            if (pWorld)
                Lock();
        }
        else
        {
            pWorld = 0;
            eType = kNone;
        }
    }

    ~bhkWorldLock()
    {
        if (pWorld)
        {
            if (eType == kRead)
                pWorld->FUN_141d6d8f0();
            else
                pWorld->FUN_141d6d8b0();
        }
    }

    hknpBSWorld* pWorld;
    LockType eType;
};

class TESObjectCELL
{
public:
    bhkWorld* GetHavokWorld();
};

class NiPoint3A
{
public:
    float x, y, z, w;
};

struct OBJ_REFR
{
    NiPoint3A angle;                   // 00
    NiPoint3A location;                // 10
    void* objectReference;             // 20
};

class TESObjectREFR : public TESForm
{
public:
    VSLOT(74) VSLOT(75) VSLOT(76) VSLOT(77) VSLOT(78) VSLOT(79)
    VSLOT(80) VSLOT(81) VSLOT(82) VSLOT(83) VSLOT(84) VSLOT(85) VSLOT(86) VSLOT(87) VSLOT(88) VSLOT(89)
    VSLOT(90) VSLOT(91) VSLOT(92) VSLOT(93) VSLOT(94) VSLOT(95) VSLOT(96) VSLOT(97) VSLOT(98) VSLOT(99)
    VSLOT(100) VSLOT(101) VSLOT(102) VSLOT(103) VSLOT(104) VSLOT(105) VSLOT(106) VSLOT(107) VSLOT(108) VSLOT(109)
    VSLOT(110) VSLOT(111) VSLOT(112) VSLOT(113) VSLOT(114) VSLOT(115) VSLOT(116) VSLOT(117) VSLOT(118) VSLOT(119)
    VSLOT(120) VSLOT(121) VSLOT(122) VSLOT(123) VSLOT(124) VSLOT(125) VSLOT(126) VSLOT(127) VSLOT(128) VSLOT(129)
    VSLOT(130) VSLOT(131) VSLOT(132) VSLOT(133) VSLOT(134) VSLOT(135) VSLOT(136) VSLOT(137) VSLOT(138) VSLOT(139)
    VSLOT(140) VSLOT(141) VSLOT(142) VSLOT(143) VSLOT(144) VSLOT(145) VSLOT(146) VSLOT(147) VSLOT(148) VSLOT(149)
    VSLOT(150) VSLOT(151) VSLOT(152) VSLOT(153) VSLOT(154) VSLOT(155) VSLOT(156) VSLOT(157) VSLOT(158) VSLOT(159)
    VSLOT(160) VSLOT(161) VSLOT(162) VSLOT(163) VSLOT(164) VSLOT(165) VSLOT(166) VSLOT(167) VSLOT(168) VSLOT(169)
    VSLOT(170) VSLOT(171) VSLOT(172) VSLOT(173) VSLOT(174) VSLOT(175) VSLOT(176) VSLOT(177) VSLOT(178) VSLOT(179)
    VSLOT(180) VSLOT(181) VSLOT(182) VSLOT(183) VSLOT(184) VSLOT(185) VSLOT(186) VSLOT(187) VSLOT(188) VSLOT(189)
    VSLOT(190) VSLOT(191) VSLOT(192) VSLOT(193)
    virtual bool ApplyCurrent(float afDeltaTime, const hkVector4f& arLinVel, const hkVector4f& arAngVel);   // +0x610

    hkUint8 pad020[0xb8 - 0x20];
    TESObjectCELL* pParentCell;        // B8
    OBJ_REFR data;                     // C0
};

namespace BSCurrent
{
    class Point
    {
    public:
        Point(const __m128& arPosition, const __m128& arLinVel, const __m128& arAngVel);

        __m128 kPosition;              // 00
        hkVector4f kLinVel;            // 10
        hkVector4f kAngVel;            // 20
    };

    class ActionArray
    {
    public:
        bool Do(Point& arPoint) const;

        __m128* pBuffer;
        unsigned int uiBufferSize;
        unsigned int uiEffectiveSize;
        unsigned int uiCount;
    };
}

namespace DirectX
{
    struct XMVECTORI32
    {
        union
        {
            int i[4];
            __m128 v;
        };
    };
    extern const XMVECTORI32 g_XMMask3;
}

extern __m128 DAT_145a57a80;   // vBS2HkScaleSC

namespace BGSWaterCollisionManager
{
    void ApplyCurrent(float afDeltaTime, TESObjectREFR* apRef, hknpBodyId aBodyId, const BSCurrent::ActionArray& arCurrents);
}

// src: PC_PDB_2019 0x1407d9070
void BGSWaterCollisionManager::ApplyCurrent(float afDeltaTime, TESObjectREFR* apRef, hknpBodyId aBodyId, const BSCurrent::ActionArray& arCurrents)
{
    hknpBSWorld* pWorld = apRef->pParentCell->GetHavokWorld()->pWorld;
    const hknpBody& body = pWorld->getBody(aBodyId);
    const hknpMaterialLibrary* pMaterials = pWorld->getMaterialLibrary();
    const bool bCharacter = (body.m_collisionFilterInfo & 0x7f) == 30;

    hkVector4f hkangVel;
    hkVector4f hkpos;
    hkVector4f linVel;
    hkSimdFloat32 mass;
    if (!bCharacter)
    {
        if (pMaterials->getEntry(body.m_materialId).m_triggerType != 0)
            return;
        hkpos = body.getTransform().getTranslation();
        linVel = pWorld->getBodyLinearVelocity(aBodyId);
        pWorld->getBodyAngularVelocity(aBodyId, hkangVel);
        const hknpMotion& motion = pWorld->getMotion(body.m_motionId);
        hkSimdFloat32 motionMass;
        motionMass.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(motion.getInverseMass());
        mass = hkSimdFloat32(motionMass.getReal());
    }
    else
    {
        linVel = hkVector4f::getZero();
        hkpos.m_quad = _mm_and_ps(_mm_mul_ps(_mm_load_ps(&apRef->data.location.x), DAT_145a57a80), DirectX::g_XMMask3.v);
        hkangVel = linVel;
        mass = hkSimdFloat32(1.0f);
    }

    hkVector4f hklinPoint;
    hklinPoint.setXYZ_W(linVel, mass);
    const hkVector4f hkangPoint = hkangVel;
    BSCurrent::Point myPoint(hkpos.m_quad, hklinPoint.m_quad, hkangPoint.m_quad);
    if (arCurrents.Do(myPoint))
    {
        const hkVector4f linVel2 = myPoint.kLinVel;
        const hkVector4f angVel = myPoint.kAngVel;
        if (bCharacter)
        {
            apRef->ApplyCurrent(afDeltaTime, linVel2, angVel);
        }
        else
        {
            hknpBSWorld* pImpulseWorld = apRef->pParentCell->GetHavokWorld()->pWorld;
            bhkWorldLock lock(pImpulseWorld, bhkWorldLock::kWrite);
            hkSimdFloat32 dt;
            dt.setFromFloat(afDeltaTime);
            hkVector4f impulse;
            impulse.setMul(dt, linVel2);
            pImpulseWorld->FUN_141d6d180(aBodyId, impulse);
            impulse.setMul(dt, angVel);
            pImpulseWorld->FUN_141d6d1b0(aBodyId, impulse);
        }
    }
}
}   // namespace f4m_1407d9070
#pragma pop_macro("VSLOT")

// @f4 0x1407d9390
namespace f4m_1407d9390 {
class TESWaterSystem {
public:
    void SetUnderwaterVariables(bool underwater, float level);
};
extern TESWaterSystem* DAT_1458d0ab0;
extern const float DAT_142c48d68;

struct HandleRef {
    virtual ~HandleRef();
    virtual void DeleteThis();
    long refs;
    void Release() {
        if (((_InterlockedDecrement(&refs)) & 0x3ff) == 0)
            DeleteThis();
    }
};
class TESObjectREFR {
public:
    void SetUnderwater(bool underwater);
    char prefix[0x20];
    HandleRef handleRef;
};
struct SmartPtr_14000ac90 { TESObjectREFR* pointer; SmartPtr_14000ac90() : pointer(nullptr) {} };
bool ResolveHandle_14000ac90(const unsigned int*, SmartPtr_14000ac90&);

class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();
    unsigned int capacityAndFlags;
    union { void* heap; unsigned char local[8]; };
    void* Data() {
        return (capacityAndFlags & 0x80000000u) ? static_cast<void*>(local) : heap;
    }
};
void FUN_141b10fc0(BSTArrayBase* base);

struct RefInWater {
    BSTSmallArrayHeapAllocatorCore storage;
    BSTArrayBase entries;
    unsigned int padding;
    unsigned int handle;
    int waterState;
    ~RefInWater() {
        if (storage.Data()) { storage.Deallocate(); entries.size = 0; }
        FUN_141b10fc0(&entries);
    }
    static void operator delete(void* data);
};

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
class MemoryManager {
protected:
    static void UpdateInitState(char*, unsigned int*);
public:
    static MemoryManager* Get() {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void Deallocate(void*, bool);
};

inline void RefInWater::operator delete(void* data) {
    MemoryManager::Get()->Deallocate(data, false);
}

struct AdoptedRef {
    TESObjectREFR* pointer;
    explicit AdoptedRef(TESObjectREFR* p) : pointer(p) {}
    ~AdoptedRef() { if (pointer) pointer->handleRef.Release(); }
    TESObjectREFR* operator->() const { return pointer; }
};
class WaterCollisionCleanup {
public:
    unsigned int operator()(RefInWater* apRefInWater) const;
};

// src: PC_PDB_2019 0x1407d9390
unsigned int WaterCollisionCleanup::operator()(RefInWater* apRefInWater) const
{
    if (apRefInWater->waterState != 0x7fffffff)
        DAT_1458d0ab0->SetUnderwaterVariables(false, DAT_142c48d68);
    SmartPtr_14000ac90 resolved;
    ResolveHandle_14000ac90(&apRefInWater->handle, resolved);
    AdoptedRef spref(resolved.pointer);
    if (spref.pointer)
        spref->SetUnderwater(false);
    delete apRefInWater;
    return 1;
}
}   // namespace f4m_1407d9390
