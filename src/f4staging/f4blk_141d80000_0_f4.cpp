// src/f4staging/f4blk_141d80000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <type_traits>

// @f4 0x141d80260
namespace f4m_141d80260 {
class bhkPhysicsSystem;
class hknpBSWorld;

// src: modding community (NetImmerse smart pointer layout)
template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

private:
    T* m_pObject;
};

// src: PC_PDB_2019 0x141d80260
class bhkNPCollisionObjectBase
{
    std::aligned_storage<0x20, 8>::type collisionObjectState; // src: reasoned name for the base state
};

// src: PC_PDB_2019 0x14001f890
struct hknpBodyId : public hkHandle<hkUint32, 0x7fffffff, hknpBodyId>
{
    hknpBodyId() : hkHandle(InvalidValue) {}
};

// src: PC_PDB_2019 0x1414b2500
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess(); // src: PC_PDB_2019 0x1414b2640

    // src: reasoned name for the read access guard
    class ScopedReadAccess
    {
    public:
        explicit ScopedReadAccess(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
        ~ScopedReadAccess() { m_check.releaseReadAccess(); }

    private:
        hknpThreadSafetyCheck& m_check;
    };
};

// src: PC_PDB_2019 0x1414b9980
class hknpBody
{
public:
    hkTransformf m_transform; // src: reasoned name for the body transform

private:
    std::aligned_storage<0x50, 16>::type m_bodyState; // src: reasoned name for the remaining body state
};

// src: PC_PDB_2019 0x14063acc0
class hknpWorld
{
public:
    __forceinline const hkTransformf& getBodyTransform(hknpBodyId id) const // src: PC_PDB_2019 0x14063acc0
    {
        hknpThreadSafetyCheck::ScopedReadAccess readAccess(m_threadSafetyCheck);
        return getBody(id).m_transform;
    }

private:
    __forceinline const hknpBody& getBody(hknpBodyId id) const // src: PC_PDB_2019 0x140067ee0
    {
        hknpThreadSafetyCheck::ScopedReadAccess readAccess(m_threadSafetyCheck);
        return m_bodies[static_cast<int>(id.value())];
    }

    // src: reasoned names for the body buffer and surrounding world state
    std::aligned_storage<0x20, 8>::type m_worldHeader;
    hkArray<hknpBody> m_bodies;
    std::aligned_storage<0x660, 8>::type m_worldState;
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

// src: PC_PDB_2019 0x141d83de0
class hknpBSWorld : public hknpWorld
{
};

// src: PC_PDB_2019 0x141d83de0
class bhkPhysicsSystem
{
public:
    const hknpBSWorld* getWorld() const;
    hknpBodyId GetBodyId(unsigned int index) const; // src: PC_PDB_2019 0x141d83d10
};

// src: PC_PDB_2019 0x141d80260
class bhkNPCollisionObject : public bhkNPCollisionObjectBase
{
public:
    bool GetTransform(hkTransformf& arTransf) const;

private:
    hknpBodyId GetBodyId() const // src: PC_PDB_2019 0x141d7f7c0
    {
        return spSystem ? spSystem->GetBodyId(uiSystemBodyIdx) : hknpBodyId();
    }

    NiPointer<bhkPhysicsSystem> spSystem;
    unsigned int uiSystemBodyIdx;
};

// src: PC_PDB_2019 0x141d80260
bool bhkNPCollisionObject::GetTransform(hkTransformf& arTransf) const
{
    bool transformed = false;
    if (spSystem->getWorld()) {
        const hknpBodyId bodyId = GetBodyId();
        const hknpWorld* world = spSystem->getWorld();
        arTransf = world->getBodyTransform(bodyId);
        transformed = true;
    }
    return transformed;
}
}   // namespace f4m_141d80260
