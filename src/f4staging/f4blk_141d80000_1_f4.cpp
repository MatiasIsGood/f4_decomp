// src/f4staging/f4blk_141d80000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "hkPlanarPrelude.h"

// @f4 0x141d81170
namespace f4m_141d81170 {
// Scene-graph side (NetImmerse). Layouts as used by this function.
class NiUpdateData {
public:
    float fTime;
    class NiCamera* pCamera;
    unsigned int Flags;
    unsigned int RenderObjects;
    unsigned int FadeNodeDepth;
};

class __declspec(align(16)) NiMatrix3 {
public:
    __m128 entry[3];
};

class __declspec(align(16)) NiTransform {
public:
    NiMatrix3 m_Rotate;    // 00
    NiPoint3 m_Translate;  // 30
    float m_fScale;        // 3C
};

class NiAVObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk50();
    virtual void Unk51();
    virtual void UpdateWorldData(NiUpdateData* pkData);  // slot 52

    char pad08[0x70 - 0x08];
    NiTransform m_kWorld;  // 70
};

template <class T>
class NiPointer {
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// Havok physics side (hknp). Layouts as used by this function.
struct hknpBodyId {
    hknpBodyId() {}
    explicit hknpBodyId(hkUint32 uiValue) : m_serialAndIndex(uiValue) {}
    hkUint32 value() const { return m_serialAndIndex; }
    bool isValid() const { return m_serialAndIndex != 0x7fffffff; }
    bool operator==(const hknpBodyId& kOther) const { return m_serialAndIndex == kOther.m_serialAndIndex; }

    hkUint32 m_serialAndIndex;
};

struct hknpMotionId {
    hkUint32 value() const { return m_serialAndIndex; }

    hkUint32 m_serialAndIndex;
};

struct hknpActivationBehavior {
    enum Enum { KEEP_DEACTIVATED, ACTIVATE, KEEP_ACTIVATION };
};

class __declspec(align(16)) hknpBody {
public:
    enum { IS_STATIC = 1, IS_DYNAMIC = 2, IS_KEYFRAMED = 4 };

    char pad00[0x40];
    hkUint32 m_flags;           // 40
    char pad44[0x68 - 0x44];
    hknpMotionId m_motionId;    // 68
    char pad6c[0x90 - 0x6c];
};

class __declspec(align(16)) hknpMotion {
public:
    char pad00[0x28];
    hknpBodyId m_firstAttachedBodyId;  // 28
    char pad2c[0x80 - 0x2c];
};

class hknpThreadSafetyCheck {
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

class hknpReadAccessScope {
public:
    hknpReadAccessScope(hknpThreadSafetyCheck& kCheck) : m_kCheck(kCheck) { m_kCheck.acquireReadAccess(); }
    ~hknpReadAccessScope() { m_kCheck.releaseReadAccess(); }

    hknpThreadSafetyCheck& m_kCheck;
};

class hknpWorld {
public:
    void predictBodyTransform(hknpBodyId bodyId, float fDeltaTime, hkTransformf& kTransformOut) const;

    __forceinline const hknpBody& getBody(hknpBodyId bodyId) const
    {
        hknpReadAccessScope kScope(m_threadSafetyCheck);
        return m_bodies[bodyId.value()];
    }

    __forceinline const hknpMotion& getMotion(hknpMotionId motionId) const
    {
        hknpReadAccessScope kScope(m_threadSafetyCheck);
        return m_motions[motionId.value()];
    }

    char pad00[0x20];
    hkArray<hknpBody> m_bodies;     // 20
    char pad30[0xe0 - 0x30];
    hkArray<hknpMotion> m_motions;  // E0
    char padf0[0x690 - 0xf0];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;  // 690
};

class hknpBSWorld : public hknpWorld {
public:
    void FUN_141d6d890();  // write mark
    void FUN_141d6d8b0();  // write unmark
    void FUN_141d6d8f0();  // read unmark
    void markForRead();

    void applyHardKeyFrame(hknpBodyId bodyId, const hkVector4f& kPosition, const hkQuaternionf& kOrientation,
                           float fInvDeltaTime);
    void setBodyTransform(hknpBodyId bodyId, const hkTransformf& kTransform,
                          hknpActivationBehavior::Enum eActivation);
};

// Thread-local flag: while it is set, the access scope below skips marking the world.
extern __declspec(thread) bool DAT_146a8d539;

class hknpBSWorldAccess {
public:
    enum { READ, WRITE, NONE };

    hknpBSWorldAccess(hknpBSWorld* pWorld, int iMode) : m_pWorld(pWorld), m_iMode(iMode)
    {
        if (!DAT_146a8d539) {
            if (m_pWorld) {
                if (m_iMode == READ)
                    m_pWorld->markForRead();
                else
                    m_pWorld->FUN_141d6d890();
            }
        } else {
            m_pWorld = 0;
            m_iMode = NONE;
        }
    }

    ~hknpBSWorldAccess()
    {
        if (m_pWorld) {
            if (m_iMode == READ)
                m_pWorld->FUN_141d6d8f0();
            else
                m_pWorld->FUN_141d6d8b0();
        }
    }

    hknpBSWorld* m_pWorld;
    int m_iMode;
};

class bhkWorld {
public:
    bool IsBodyAdded(hknpBodyId bodyId) const;
};

class bhkPhysicsSystem {
public:
    hknpBodyId GetBodyId(unsigned int uiIndex) const;
    hknpBSWorld* accessWorld();
    const hknpBSWorld* getWorld() const;
    const bhkWorld* getBhkWorld() const;
};

extern __m128 DAT_146543d50;  // vHk2BSScaleSC
extern __m128 DAT_146543d60;  // vBS2HkScaleSC
extern const __m128 DAT_142c49380;  // keeps x, y, z
extern const __m128 DAT_142c49390;  // keeps w
extern const __m128 DAT_142c48f50;  // (0, 0, 0, 1)
extern float DAT_146542c2c;
extern float DAT_146542c24;

class NiCollisionObject {
public:
    virtual ~NiCollisionObject();

    unsigned int m_uiRefCount;    // 08
    NiAVObject* m_pSceneObject;   // 10
};

class bhkNPCollisionObjectBase : public NiCollisionObject {
public:
    bool IsInWorld() const { return (m_usFlags >> 7) & 1; }
    bool NeedsWorldUpdate() const { return (m_usFlags >> 6) & 1; }

    unsigned short m_usFlags;  // 18

protected:
    void SetSceneGraphTransformAndNotify(const NiTransform& kTransform);
};

class bhkNPCollisionObject : public bhkNPCollisionObjectBase {
public:
    virtual void UpdateWorldData(NiUpdateData&);
    bool ApplyHardKeyframe(const hkTransformf& kTransform, float fInvDeltaTime);

    NiPointer<bhkPhysicsSystem> spSystem;  // 20
    unsigned int uiSystemBodyIdx;          // 28
};

static inline void NiToHkTransform(const NiTransform& kIn, hkTransformf& kOut)
{
    kOut.getRotation().getColumn<0>().m_quad = _mm_and_ps(kIn.m_Rotate.entry[0], DAT_142c49380);
    kOut.getRotation().getColumn<1>().m_quad = _mm_and_ps(kIn.m_Rotate.entry[1], DAT_142c49380);
    kOut.getRotation().getColumn<2>().m_quad = _mm_and_ps(kIn.m_Rotate.entry[2], DAT_142c49380);
    _mm_store_si128(reinterpret_cast<__m128i*>(&kOut.getTranslation()),
                    _mm_or_si128(_mm_castps_si128(_mm_mul_ps(*reinterpret_cast<const __m128*>(&kIn.m_Translate),
                                                             DAT_146543d60)),
                                 _mm_castps_si128(DAT_142c48f50)));
    kOut.getRotation().renormalize();
}

static inline void HkToNiTransform(const hkTransformf& kIn, NiTransform& kOut)
{
    const __m128 kMask = DAT_142c49380;
    kOut.m_Rotate.entry[0] = _mm_and_ps(kIn.getRotation().getColumn<0>().m_quad, kMask);
    kOut.m_Rotate.entry[1] = _mm_and_ps(kIn.getRotation().getColumn<1>().m_quad, kMask);
    kOut.m_Rotate.entry[2] = _mm_and_ps(kIn.getRotation().getColumn<2>().m_quad, kMask);
    __m128& kTranslate = *reinterpret_cast<__m128*>(&kOut.m_Translate);
    kTranslate = _mm_castsi128_ps(_mm_or_si128(
        _mm_castps_si128(_mm_and_ps(kTranslate, DAT_142c49390)),
        _mm_castps_si128(_mm_mul_ps(kIn.getTranslation().m_quad, DAT_146543d50))));
}

// src: PC_PDB_2019 0x141d81170
void bhkNPCollisionObject::UpdateWorldData(NiUpdateData&)
{
    NiAVObject* pkObject = m_pSceneObject;
    hknpBodyId bodyId = spSystem ? spSystem->GetBodyId(uiSystemBodyIdx) : hknpBodyId(0x7fffffff);
    if (!pkObject)
        return;

    if (!spSystem || !bodyId.isValid() || !IsInWorld()) {
        pkObject->UpdateWorldData(0);
        return;
    }

    hknpBSWorldAccess kAccess(spSystem->accessWorld(), hknpBSWorldAccess::WRITE);
    const hknpBody& kBody = spSystem->getWorld()->getBody(bodyId);
    const hknpMotion& kMotion = spSystem->getWorld()->getMotion(kBody.m_motionId);

    if (spSystem->getBhkWorld() && spSystem->getBhkWorld()->IsBodyAdded(bodyId) && !NeedsWorldUpdate()) {
        if (kBody.m_flags & hknpBody::IS_KEYFRAMED) {
            pkObject->UpdateWorldData(0);
            if (kMotion.m_firstAttachedBodyId == bodyId) {
                hkTransformf worldTransf;
                NiToHkTransform(pkObject->m_kWorld, worldTransf);
                ApplyHardKeyframe(worldTransf, DAT_146542c2c);
            }
        } else if (kBody.m_flags & hknpBody::IS_DYNAMIC) {
            const hknpBSWorld* pkWorld = spSystem->getWorld();
            float fDeltaTime = DAT_146542c24;
            hkTransformf bodyWorldTransf;
            spSystem->getWorld()->predictBodyTransform(bodyId, fDeltaTime, bodyWorldTransf);
            NiTransform worldTransf;
            worldTransf.m_fScale = 1.0f;
            HkToNiTransform(bodyWorldTransf, worldTransf);
            SetSceneGraphTransformAndNotify(worldTransf);
        }
    } else {
        pkObject->UpdateWorldData(0);
        if ((kBody.m_flags & hknpBody::IS_STATIC) || kMotion.m_firstAttachedBodyId == bodyId) {
            hkTransformf worldTransf;
            NiToHkTransform(m_pSceneObject->m_kWorld, worldTransf);
            if ((kBody.m_flags & hknpBody::IS_DYNAMIC) && DAT_146542c2c > 0.0f && !NeedsWorldUpdate()) {
                hkQuaternionf worldOrientation;
                worldOrientation.set(worldTransf.getRotation());
                spSystem->accessWorld()->applyHardKeyFrame(bodyId, worldTransf.getTranslation(), worldOrientation,
                                                           DAT_146542c2c);
            }
            spSystem->accessWorld()->setBodyTransform(bodyId, worldTransf, hknpActivationBehavior::ACTIVATE);
        }
        m_usFlags &= ~0x40;
    }
}
}   // namespace f4m_141d81170
