// src/f4staging/f4blk_141d80000_1_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141d815a0
namespace f4m_141d815a0 {
class NiAVObject;

// src: PC_PDB_2019 (template name)
template <class T>
class NiPointer {
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (struct name; reasoned layout)
struct hknpBodyId {
    hknpBodyId() {}
    explicit hknpBodyId(hkUint32 uiValue) : m_serialAndIndex(uiValue) {}
    hkUint32 value() const { return m_serialAndIndex; }
    bool isValid() const { return m_serialAndIndex != 0x7fffffff; }

    hkUint32 m_serialAndIndex;
};

// src: PC_PDB_2019 (struct name; reasoned layout)
struct hknpMotionId {
    hkUint32 value() const { return m_serialAndIndex; }

    hkUint32 m_serialAndIndex;
};

class hknpShape;

// src: PC_PDB_2019 (struct name; reasoned layout for the fields used here)
struct __declspec(align(16)) hknpBodyCinfo {
    hknpBodyCinfo();

    const hknpShape* m_shape;
    char pad08[0x20 - 0x08];
    hkStringPtr m_name;
    char pad28[0x30 - 0x28];
    hkVector4f m_position;
    hkQuaternionf m_orientation;
    char pad50[0x58 - 0x50];
    hkRefPtr<hkReferencedObject> m_localFrame;
};

// src: PC_PDB_2019 (struct and member names; reasoned size)
struct __declspec(align(16)) hknpMotionCinfo {
    hknpMotionCinfo();
    void initializeWithMass(const hknpBodyCinfo* apBodyCinfo, int aiQuality, float afMass);
    void initializeWithDensity(const hknpBodyCinfo* apBodyCinfo, int aiQuality, float afDensity);
    void initializeAsKeyFramed(const hknpBodyCinfo* apBodyCinfo, int aiQuality);

    char pad00[0x70];
};

// src: PC_PDB_2019 (class name; reasoned layout)
class __declspec(align(16)) hknpBody {
public:
    hkTransformf m_transform;
    hkUint32 m_flags;
    const hknpShape* m_shape;
    char pad50[0x90 - 0x50];
};

// src: PC_PDB_2019 (class and member names)
class hknpThreadSafetyCheck {
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

// Reasoned RAII scope for hknpThreadSafetyCheck read access.
class hknpReadAccessScope {
public:
    hknpReadAccessScope(hknpThreadSafetyCheck& kCheck) : m_kCheck(kCheck) { m_kCheck.acquireReadAccess(); }
    ~hknpReadAccessScope() { m_kCheck.releaseReadAccess(); }

    hknpThreadSafetyCheck& m_kCheck;
};

// src: PC_PDB_2019 (class name; reasoned layout for the members used here)
class hknpWorld {
public:
    enum RebuildCachesMode {
        REBUILD_CACHES = 0
    };

    __forceinline const hknpBody& getBody(hknpBodyId bodyId) const
    {
        hknpReadAccessScope kScope(m_threadSafetyCheck);
        return m_bodies[bodyId.value()];
    }

    char pad00[0x20];
    hkArray<hknpBody> m_bodies;
    char pad30[0x690 - 0x30];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

// src: PC_PDB_2019 (class and member names)
class hknpBSWorld : public hknpWorld {
public:
    hknpMotionId createMotion(const hknpMotionCinfo& arCinfo);
    void setBodyMotion(hknpBodyId aBodyId, hknpMotionId aMotionId, hknpWorld::RebuildCachesMode aeRebuildCaches);
};

// src: PC_PDB_2019 (class and member names)
class bhkPhysicsSystem {
public:
    hknpBodyId GetBodyId(unsigned int uiIndex) const;
    hknpBSWorld* accessWorld();
    const hknpBSWorld* getWorld() const;
};

// src: PC_PDB_2019 (class name; reasoned layout)
class NiCollisionObject {
public:
    virtual ~NiCollisionObject();

    unsigned int m_uiRefCount;
    NiAVObject* m_pSceneObject;
};

// src: PC_PDB_2019 (class name; reasoned layout)
class bhkNPCollisionObjectBase : public NiCollisionObject {
public:
    unsigned short m_usFlags;
};

// src: PC_PDB_2019 (class and member names; reasoned layout)
class bhkNPCollisionObject : public bhkNPCollisionObjectBase {
public:
    hknpBodyId GetBodyId() const
    {
        return spSystem ? spSystem->GetBodyId(uiSystemBodyIdx) : hknpBodyId(0x7fffffff);
    }

    void ForceNewDynamicMotion(float afMassOrDensity);

    NiPointer<bhkPhysicsSystem> spSystem;
    unsigned int uiSystemBodyIdx;
};

// src: PC_PDB_2019 0x141d815a0
void bhkNPCollisionObject::ForceNewDynamicMotion(float afMassOrDensity)
{
    if (!spSystem || !spSystem->GetBodyId(uiSystemBodyIdx).isValid()) {
        return;
    }

    const hknpBody& kBody = spSystem->getWorld()->getBody(GetBodyId());

    hknpMotionCinfo kMotionCinfo;
    {
        hknpBodyCinfo kBodyCinfo;
        kBodyCinfo.m_shape = kBody.m_shape;
        kBodyCinfo.m_position = kBody.m_transform.getTranslation();
        kBodyCinfo.m_orientation.set(kBody.m_transform.getRotation());

        if (afMassOrDensity > 0.0f) {
            kMotionCinfo.initializeWithMass(&kBodyCinfo, 1, afMassOrDensity);
        } else if (afMassOrDensity < 0.0f) {
            kMotionCinfo.initializeWithDensity(&kBodyCinfo, 1, -afMassOrDensity);
        } else {
            kMotionCinfo.initializeAsKeyFramed(&kBodyCinfo, 1);
        }
    }

    hknpMotionId kMotionId = spSystem->accessWorld()->createMotion(kMotionCinfo);
    spSystem->accessWorld()->setBodyMotion(GetBodyId(), kMotionId, hknpWorld::REBUILD_CACHES);
}
}   // namespace f4m_141d815a0
