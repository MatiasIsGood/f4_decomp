// src/f4staging/f4blk_1414d0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1414dc300
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1414dc300 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hknpCollisionFlags : public hkFlags<void, int>
{
};

struct hknpBodyIdBaseDiscriminant;

struct hknpBodyId : public hkHandle<unsigned int, 0x7fffffff, hknpBodyIdBaseDiscriminant>
{
    hknpBodyId() {}
    explicit hknpBodyId(int v) : hkHandle<unsigned int, 0x7fffffff, hknpBodyIdBaseDiscriminant>(v) {}
};

class hknpBody
{
public:
    bool isValid() const { return m_flags.anyIsSet(3) != 0; }
    hkBool32 isAddedToWorld() const { return m_broadPhaseId + 1; }

    char m_transform[64];                   // 0x00 hkTransformf
    hknpCollisionFlags m_flags;             // 0x40
    unsigned int m_collisionFilterInfo;     // 0x44
    const void* m_shape;                    // 0x48
    char m_aabb[16];                        // 0x50 hkAabb16
    hknpBodyId m_id;                        // 0x60
    hknpBodyId m_nextAttachedBodyId;        // 0x64
    unsigned int m_motionId;                // 0x68
    unsigned int m_broadPhaseId;            // 0x6c
    char pad70[0x90 - 0x70];
};

class hknpBodyManager;

class hknpBodyIterator
{
public:
    hknpBodyIterator(const hknpBodyManager& manager, int index) : m_bodyManager(manager), m_bodyIndex(index) {}

    inline void next();
    bool isValid() const { return m_bodyIndex != -1; }
    hknpBodyId getBodyId() const { return hknpBodyId(m_bodyIndex); }
    inline const hknpBody& getBody() const;

    const hknpBodyManager& m_bodyManager;
    int m_bodyIndex;
};

class hknpBodyManager
{
public:
    int getPeakBodyIndex() const { return m_peakBodyIndex; }

    hknpBodyIterator getBodyIterator() const
    {
        hknpBodyIterator it(*this, 0);
        it.next();
        return it;
    }

    void* m_world;                                      // 0x00
    void* m_motionManager;                              // 0x08
    hkArray<hknpBody> m_bodies;                         // 0x10
    char pad20[0x60 - 0x20];
    unsigned int m_peakBodyIndex;                       // 0x60
    char pad64[0xc8 - 0x64];
};

inline void hknpBodyIterator::next()
{
    const int peak = m_bodyManager.getPeakBodyIndex();
    while (++m_bodyIndex <= peak)
    {
        if (m_bodyManager.m_bodies[m_bodyIndex].isValid())
            return;
    }
    m_bodyIndex = -1;
}
inline const hknpBody& hknpBodyIterator::getBody() const
{
    return m_bodyManager.m_bodies[m_bodyIndex];
}

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

struct ReadAccessGuard
{
    ReadAccessGuard(hknpThreadSafetyCheck& c) throw() : m_check(c) { m_check.acquireReadAccess(); }
    ~ReadAccessGuard() throw() { m_check.releaseReadAccess(); }
    hknpThreadSafetyCheck& m_check;
};

class hknpWorld : public hkReferencedObject
{
public:
    hknpBodyIterator getBodyIterator() const
    {
        ReadAccessGuard guard(m_threadSafetyCheck);
        return m_bodyManager.getBodyIterator();
    }

    hknpBodyManager m_bodyManager;                      // 0x10
    char padd8[0x690 - 0xd8];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;  // 0x690
};

class hknpPhysicsSystemData : public hkReferencedObject
{
public:
    void addWorld(const hknpWorld* world, hknpCollisionFlags flagsMask);
    void addBodies(const hknpWorld* world, const hknpBodyId* bodyIds, int numBodyIds);
};

// src: PC_PDB_2019 0x1414dc300
void hknpPhysicsSystemData::addWorld(const hknpWorld* world, hknpCollisionFlags flagsMask)
{
    hkArray<hknpBodyId>::Temp bodyIds;
    for (hknpBodyIterator it = world->getBodyIterator(); it.isValid(); it.next())
    {
        if (it.getBody().isAddedToWorld() && it.getBody().m_flags.anyIsSet(flagsMask.get()))
        {
            bodyIds.pushBack(it.getBodyId());
        }
    }
    addBodies(world, bodyIds.begin(), bodyIds.getSize());
}
}   // namespace f4m_1414dc300
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1414dc550
namespace f4m_1414dc550 {
struct hknpBodyId : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> {
    hknpBodyId() {}
    explicit hknpBodyId(int id) : hkHandle(id) {}
};
struct hknpMotionId : hkHandle<unsigned, 0x7fffffff, struct hknpMotionIdBaseDiscriminant> {};
struct hknpMaterialId : hkHandle<unsigned short, 0xffff, struct hknpMaterialIdBaseDiscriminant> {};
class hkLocalFrame : public hkReferencedObject {};
class hknpShape;
class hkpConstraintData;
struct hknpMaterial;
struct hknpMotionProperties;
struct hknpMotionCinfo;

struct hknpBodyCinfo {
    hknpBodyCinfo(const hknpBodyCinfo &);
    const hknpShape *m_shape;
    hknpBodyId m_reservedBodyId;
    hknpMotionId m_motionId;
    unsigned char m_qualityId;
    hknpMaterialId m_materialId;
    unsigned m_collisionFilterInfo;
    unsigned m_flags;
    float m_collisionLookAheadDistance;
    hkStringPtr m_name;
    unsigned __int64 m_userData;
    hkVector4f m_position;
    hkQuaternionf m_orientation;
    unsigned char m_spuFlags;
    hkRefPtr<hkLocalFrame> m_localFrame;
};

struct hknpConstraintCinfo {
    hkRefPtr<hkpConstraintData> m_constraintData;
    hknpBodyId m_bodyA;
    hknpBodyId m_bodyB;
    unsigned char m_flags;
};

class hknpPhysicsSystemData : public hkReferencedObject {
public:
    void removeBody(hknpBodyId bodyId);
    void removeMotion(hknpMotionId);
    void removeMaterial(hknpMaterialId);
    void removeConstraint(int);
    hkArray<hknpMaterial> m_materials;
    hkArray<hknpMotionProperties> m_motionProperties;
    hkArray<hknpMotionCinfo> m_motionCinfos;
    hkArray<hknpBodyCinfo> m_bodyCinfos;
    hkArray<hknpConstraintCinfo> m_constraintCinfos;
};

// src: PC_PDB_2019 0x1414dc550
void hknpPhysicsSystemData::removeBody(hknpBodyId bodyId)
{
    const int bodyIndex = bodyId.value();
    hknpBodyCinfo deletedBodyInfo(m_bodyCinfos[bodyIndex]);
    m_bodyCinfos.removeAt(bodyIndex);

    int i = m_bodyCinfos.getSize() - 1;
    for (; i >= 0; --i)
        if (m_bodyCinfos[i].m_motionId == deletedBodyInfo.m_motionId)
            break;
    if (i < 0)
        removeMotion(deletedBodyInfo.m_motionId);

    for (i = m_bodyCinfos.getSize() - 1; i >= 0; --i)
        if (m_bodyCinfos[i].m_materialId == deletedBodyInfo.m_materialId)
            break;
    if (i < 0)
        removeMaterial(deletedBodyInfo.m_materialId);

    const hknpBodyId lastBody(m_bodyCinfos.getSize());
    for (i = m_constraintCinfos.getSize() - 1; i >= 0; --i) {
        hknpConstraintCinfo &constraint = m_constraintCinfos[i];
        if (constraint.m_bodyA == bodyId || constraint.m_bodyB == bodyId)
            removeConstraint(i);
        else {
            if (constraint.m_bodyA == lastBody)
                constraint.m_bodyA = bodyId;
            if (constraint.m_bodyB == lastBody)
                constraint.m_bodyB = bodyId;
        }
    }
}
}   // namespace f4m_1414dc550
