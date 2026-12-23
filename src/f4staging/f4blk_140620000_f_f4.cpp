// src/f4staging/f4blk_140620000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"

// @f4 0x14062fc60
namespace f4m_14062fc60 {
// src: PDB 1.10.155 (class and members)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}

    unsigned int iBits;
};

// src: PDB 1.10.155 (class and members)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& aHandle) : Handle(aHandle) {}
    BSPointerHandle(const Handle& aRhs) : Handle(aRhs) {}

    const BSPointerHandle& operator=(const BSPointerHandle& aHandle)
    {
        this->iBits = aHandle.iBits;
        return *this;
    }
};

// src: PDB 1.10.155 (class and members)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

// src: PDB 1.10.155 (class and members)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject) { if (apObject) apObject->IncRefCount(); }
    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject) { m_pObject = Acquire(arPtr.m_pObject); }
    ~NiPointer() { Release(m_pObject); }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOldObject = m_pObject;
            m_pObject = Acquire(apObject);
            Release(pOldObject);
        }
        return *this;
    }
    NiPointer& operator=(const NiPointer& arOther)
    {
        if (m_pObject != arOther.m_pObject)
        {
            T* pOldObject = m_pObject;
            m_pObject = Acquire(arOther.m_pObject);
            Release(pOldObject);
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
protected:
    T* Acquire(T* apObject) { if (apObject) apObject->IncRefCount(); return apObject; }
    void Release(T* apObject) { if (apObject) apObject->DecRefCount(); }
    T* m_pObject;
};

extern const BSUntypedPointerHandle<21, 5> DAT_1438cce04;  // BSUntypedPointerHandle<21, 5>::hNull, the empty handle

struct hknpBodyIdBaseDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant> hknpBodyIdBase;

// src: PDB 1.10.155 (class and members)
struct hknpBodyId : public hknpBodyIdBase
{
    enum Preset
    {
        INVALID = 0x7fffffff,
        PRESET_WORLD = 0
    };

    hknpBodyId() {}
    hknpBodyId(Preset aePreset) : hknpBodyIdBase(aePreset) {}
    explicit hknpBodyId(int i) : hknpBodyIdBase(i) {}
};

struct hknpMotionIdBaseDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffff, hknpMotionIdBaseDiscriminant> hknpMotionIdBase;

// src: PDB 1.10.155 (class and members)
struct hknpMotionId : public hknpMotionIdBase
{
    enum Preset
    {
        INVALID = 0x7fffffff,
        PRESET_WORLD = 0
    };

    hknpMotionId() {}
    hknpMotionId(Preset aePreset) : hknpMotionIdBase(aePreset) {}
    explicit hknpMotionId(int i) : hknpMotionIdBase(i) {}
};

class hknpShape;

struct hknpMaterialIdBaseDiscriminant;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdBaseDiscriminant> hknpMaterialIdBase;

// src: PDB 1.10.155 (class and members)
struct hknpMaterialId : public hknpMaterialIdBase
{
    enum Preset
    {
        INVALID = 0xffff,
        PRESET_DEFAULT = 0
    };

    hknpMaterialId() {}
    hknpMaterialId(Preset aePreset) : hknpMaterialIdBase(aePreset) {}
};

// src: PDB 1.10.155 (class and members)
struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
        hkPadSpu<hkUint32> m_shapeKey;
        hkPadSpu<hkUint32> m_shapeCollisionFilterInfo;
        hkPadSpu<hkUint64> m_shapeUserData;
    };

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    hkUint32 m_queryType;
    hkPadSpu<hkUint32> m_hitResult;
};

// src: PDB 1.10.155 (class and members)
class hknpBody
{
public:
    hkTransformf m_transform;
    hkUint32 m_flags;
    hkUint32 m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkUint64 uiAabb50;
    hkUint64 uiAabb58;
    hknpBodyId m_id;
    hknpBodyId m_nextAttachedBodyId;
    hknpMotionId m_motionId;
    hkUint32 m_broadPhaseId;
    hkUint16 m_materialId;
    hkUint8 m_qualityId;
    hkUint8 m_timAngle;
    hkUint16 m_maxTimDistance;
    hkUint16 m_maxContactDistance;
    hkUint32 m_indexIntoActiveListOrDeactivatedIslandId;
    hkUint64 uiUnknown80;
    hkUint64 m_userData;
};

// src: PDB 1.10.155 (class and members)
class hknpMotion
{
public:
    hkVector4f m_centerOfMassAndMassFactor;
    hkVector4f m_orientation;
    hkVector4f m_inverseInertia;
    hkVector4f uiUnknown30;
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;
    hkVector4f m_previousStepLinearVelocity;
    hkVector4f m_previousStepAngularVelocity;
};

// src: PDB 1.10.155 (class and members)
class hknpMaterial
{
public:
    const char* m_name;
    hkUint32 m_isExclusive;
    hkInt32 m_flags;
    hkUint8 m_triggerType;
    hkUint8 ucUnknown11;
    hkUint16 usUnknown12;
    hkUint32 uiUnknown14;
    hkUint64 uiUnknown18, uiUnknown20, uiUnknown28, uiUnknown30, uiUnknown38, uiUnknown40, uiUnknown48;
};

// src: PDB 1.10.155 (class and members)
class hknpMaterialLibrary
{
public:
    hkUint64 uiUnknown00, uiUnknown08, uiUnknown10, uiUnknown18, uiUnknown20;
    hknpMaterial* m_entries;
};

// src: PDB 1.10.155 (class and members)
class hknpThreadSafetyCheck
{
public:
    struct State
    {
        unsigned int m_numReaders : 5;
        unsigned int m_numWriters : 3;
        unsigned int m_writerThreadId : 24;
    };
    void acquireReadAccess();
    void releaseReadAccess();
    template <int ACCESS>
    struct Accessor
    {
        Accessor(hknpThreadSafetyCheck& owner) : m_owner(owner) { m_owner.acquireReadAccess(); }
        ~Accessor() { m_owner.releaseReadAccess(); }
        hknpThreadSafetyCheck& m_owner;
    };
    State m_state;
    unsigned char unknown004[4];
    unsigned char unknown008[0x28];
    hkBool m_enabled;
    unsigned char unknown031[7];
};

// src: PDB 1.10.155 (class and members)
class hknpWorld : public hkReferencedObject
{
public:
    const hknpBody& getBody(hknpBodyId bodyId) const
    {
        hknpThreadSafetyCheck::Accessor<0> accessor(m_threadSafetyCheck);
        return m_bodies[(int)bodyId.valueUnchecked()];
    }
    const hknpMotion& getMotion(hknpMotionId motionId) const
    {
        hknpThreadSafetyCheck::Accessor<0> accessor(m_threadSafetyCheck);
        return m_motions[(int)motionId.valueUnchecked()];
    }
    const hknpMaterialLibrary* getMaterialLibrary() const
    {
        hknpThreadSafetyCheck::Accessor<0> accessor(m_threadSafetyCheck);
        return m_materialLibrary;
    }

    unsigned char unknown010[0x10];
    hkArray<hknpBody> m_bodies;
    unsigned char unknown030[0xb0];
    hkArray<hknpMotion> m_motions;
    unsigned char unknown0f0[0x4d8];
    hknpMaterialLibrary* m_materialLibrary;
    unsigned char unknown5d0[0xc0];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

// src: PDB 1.10.155 (class and members)
class hknpBSWorld : public hknpWorld
{
};

namespace TESHavokUtilities
{
    TESObjectREFR* FindBodyIdRef(const hknpBSWorld& arWorld, hknpBodyId aBodyId);
}

namespace bhkUtilFunctions
{
    unsigned int GetMaterialForShape(const hknpShape* apShape, unsigned int auiShapeKey);
}

class ZoneEntry;
class bhkWorld;

// src: PDB 1.10.155 (class and members)
template <class T>
class bhkTTNode
{
public:
    virtual ~bhkTTNode();
    hkUint64 uiUnknown08;
    bhkTTNode* pNext;
    hknpBodyId bodyId;
    T hObject;
};

// src: PDB 1.10.155 (class and members)
class TargetEntry : public bhkTTNode<ObjectRefHandle>
{
public:
    virtual void Run(const bhkWorld& arWorld, ZoneEntry* apZone, bool& abFlag);
    virtual void DataSetupFinished(ZoneEntry* apZone, bool abWasAdded);

    hkVector4f PositionAtHit;
    hkVector4f VelocityAtHit;
    unsigned int eMaterialAtHit;
};

// src: PDB 1.10.155 (class and members)
class ZoneEntry : public bhkTTNode<ObjectRefHandle>
{
public:
    virtual TargetEntry* AddTarget(ObjectRefHandle ahTarget, hknpBodyId aBodyId, unsigned int aiFlags, bool& abWasAdded);
    TargetEntry* AddTrapTarget(ObjectRefHandle ahTarget, hknpBodyId aBodyId, unsigned int aiFlags, bool& abWasAdded);
    ZoneEntry* QNextEntry() { return static_cast<ZoneEntry*>(pNext); }
    ZoneEntry* GetZoneEntry(hknpBodyId aZoneBodyId)
    {
        ZoneEntry* pZone = this;
        while (pZone && pZone->bodyId != aZoneBodyId)
            pZone = pZone->QNextEntry();
        return pZone;
    }

    TargetEntry* pTargets;
};

// src: PDB 1.10.155 (class and members)
class BGSZoneTargetListener
{
public:
    virtual ~BGSZoneTargetListener();
    virtual ZoneEntry* CreateZoneEntry(ObjectRefHandle ahZone, hknpBodyId aBodyId);

    ZoneEntry* AddZoneTargetPair(const hknpBSWorld& arWorld, const hknpCollisionResult& arPoint, ObjectRefHandle ahZone, ObjectRefHandle ahTarget, unsigned int aiFlags, bool abTrap);

    ZoneEntry* pZones;

protected:
    // @f4-second-body 0x14062fff0
    ZoneEntry* AddZone(ObjectRefHandle ahZone, hknpBodyId aBodyId)
    {
        ZoneEntry* pZone = pZones ? pZones->GetZoneEntry(aBodyId) : 0;
        if (!pZone) {
            pZone = CreateZoneEntry(ahZone, aBodyId);
            pZone->pNext = pZones;
            pZones = pZone;
        }
        return pZone;
    }
};

// src: PC_PDB_2019 0x14062fc60
ZoneEntry* BGSZoneTargetListener::AddZoneTargetPair(const hknpBSWorld& arWorld, const hknpCollisionResult& arPoint, ObjectRefHandle ahZone, ObjectRefHandle ahTarget, unsigned int aiFlags, bool abTrap)
{
    NiPointer<TESObjectREFR> spHitRef = TESHavokUtilities::FindBodyIdRef(arWorld, arPoint.m_hitBodyInfo.m_bodyId);
    NiPointer<TESObjectREFR> spQueryRef = TESHavokUtilities::FindBodyIdRef(arWorld, arPoint.m_queryBodyInfo.m_bodyId);
    ObjectRefHandle hHit = spHitRef ? spHitRef->GetHandle() : DAT_1438cce04;
    ObjectRefHandle hQuery = spQueryRef ? spQueryRef->GetHandle() : DAT_1438cce04;

    hknpBodyId targetBodyId(hknpBodyId::INVALID);
    hknpBodyId zoneBodyId(hknpBodyId::INVALID);
    if (hHit.iBits == ahZone.iBits)
        zoneBodyId = arPoint.m_hitBodyInfo.m_bodyId;
    else if (hQuery.iBits == ahZone.iBits)
        zoneBodyId = arPoint.m_queryBodyInfo.m_bodyId;

    unsigned int uiShapeKey = 0xffffffff;
    if (hHit.iBits == ahTarget.iBits) {
        targetBodyId = arPoint.m_hitBodyInfo.m_bodyId;
        uiShapeKey = arPoint.m_hitBodyInfo.m_shapeKey;
    } else if (hQuery.iBits == ahTarget.iBits) {
        targetBodyId = arPoint.m_queryBodyInfo.m_bodyId;
        uiShapeKey = arPoint.m_queryBodyInfo.m_shapeKey;
    }

    ZoneEntry* pZone = AddZone(ahZone, zoneBodyId);
    bool bwasAdded = false;

    TargetEntry* pTarget;
    if (abTrap)
        pTarget = pZone->AddTrapTarget(ahTarget, targetBodyId, aiFlags, bwasAdded);
    else
        pTarget = pZone->AddTarget(ahTarget, targetBodyId, aiFlags, bwasAdded);

    if (pTarget) {
        pTarget->PositionAtHit = arPoint.m_position;
        const hknpBody& rZoneBody = arWorld.getBody(pZone->bodyId);
        hkVector4f kVelocity;
        if (!arWorld.getMaterialLibrary()->m_entries[rZoneBody.m_materialId].m_triggerType) {
            kVelocity = arWorld.getMotion(rZoneBody.m_motionId).m_linearVelocity;
            pTarget->eMaterialAtHit = bhkUtilFunctions::GetMaterialForShape(arWorld.getBody(targetBodyId).m_shape, uiShapeKey);
        } else {
            kVelocity.setZero();
        }
        pTarget->VelocityAtHit = kVelocity;
        pTarget->DataSetupFinished(pZone, bwasAdded);
    }
    return pZone;
}
}   // namespace f4m_14062fc60
