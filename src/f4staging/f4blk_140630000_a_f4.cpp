// src/f4staging/f4blk_140630000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14063acc0
namespace f4m_14063acc0 {
struct hknpBodyId
{
    int m_value;
};

struct hkVector4f
{
    float m_x;
    float m_y;
    float m_z;
    float m_w;
};

struct hkRotationf
{
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

struct hkTransformf
{
    hkRotationf m_rotation;
    hkVector4f m_translation;
};

struct hknpBody
{
    hkTransformf m_transform;
    unsigned char m_padding40_90[0x90 - 0x40];
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();

    unsigned char m_padding00_40[0x40];
};

struct hknpReadAccessGuard
{
    hknpThreadSafetyCheck& m_check;

    hknpReadAccessGuard(hknpThreadSafetyCheck& check)
        : m_check(check)
    {
        m_check.acquireReadAccess();
    }

    ~hknpReadAccessGuard()
    {
        m_check.releaseReadAccess();
    }
};

class hknpBodyManager
{
public:
    unsigned char m_padding00_10[0x10];
    hknpBody* m_bodies;
};

class hknpWorld
{
public:
    unsigned char m_base[0x10];
    hknpBodyManager m_bodyManager;
    unsigned char m_mid[0x690 - 0x10 - sizeof(hknpBodyManager)];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;

    hkTransformf const& getBodyTransform(hknpBodyId bodyId) const;
};

// src: PC_PDB_2019 0x14063acc0
hkTransformf const& hknpWorld::getBodyTransform(hknpBodyId bodyId) const
{
    hknpReadAccessGuard guard1(m_threadSafetyCheck);
    hknpReadAccessGuard guard2(m_threadSafetyCheck);
    return m_bodyManager.m_bodies[bodyId.m_value].m_transform;
}
}   // namespace f4m_14063acc0

// @f4 0x14063ad70
namespace f4m_14063ad70 {
// src: PC_PDB_2019 0x14063ad70  hknpWorld::isBodyAdded (Havok 2014.1, hknpWorld.inl)

struct hknpBodyId
{
    hkUint32 m_serialAndIndex;
    __forceinline int value() const { return (int)m_serialAndIndex; }
    __forceinline bool isValid() const { return m_serialAndIndex != 0x7fffffff; }
};

class hknpBody
{
public:
    enum FlagsEnum { IS_STATIC = 1 << 0, IS_DYNAMIC = 1 << 1 };
    __forceinline hkBool32 isValid() const { return m_flags.anyIsSet(IS_STATIC | IS_DYNAMIC); }
    __forceinline hkBool32 isAddedToWorld() const { return m_broadPhaseId + 1 != 0; }

    hkUint8 m_pad0[0x40];
    hkFlags<FlagsEnum, hkUint32> m_flags;
    hkUint8 m_pad44[0x6c - 0x44];
    hkUint32 m_broadPhaseId;
    hkUint8 m_pad70[0x90 - 0x70];
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
    hkUint8 m_state[0x10];
};

struct hknpReadScope
{
    __forceinline hknpReadScope(hknpThreadSafetyCheck& check) : m_check(&check) { m_check->acquireReadAccess(); }
    __forceinline ~hknpReadScope() { m_check->releaseReadAccess(); }
    hknpThreadSafetyCheck* m_check;
};

class hknpBodyManager
{
public:
    __forceinline hkBool32 isBodyValid(hknpBodyId id) const
    {
        return id.isValid() && (hkUint32)id.value() < (hkUint32)m_bodies.getCapacity() && m_bodies[id.value()].isValid();
    }
    __forceinline const hknpBody& getBody(hknpBodyId id) const { return m_bodies[id.value()]; }

    hkUint8 m_pad0[0x10];
    hkArray<hknpBody> m_bodies;
};

class hknpWorld
{
public:
    hkBool32 isBodyAdded(hknpBodyId bodyId) const;

    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        hknpBodyId id = bodyId;
        hknpReadScope scope(m_threadSafetyCheck);
        return m_bodyManager.isBodyValid(id);
    }

    hkUint8 m_pad0[0x10];
    hknpBodyManager m_bodyManager;
    hkUint8 m_pad1[0x690 - 0x10 - sizeof(hknpBodyManager)];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

hkBool32 hknpWorld::isBodyAdded(hknpBodyId bodyId) const
{
    hknpReadScope scope(m_threadSafetyCheck);
    return isBodyValid(bodyId) && m_bodyManager.getBody(bodyId).isAddedToWorld();
}
}   // namespace f4m_14063ad70
