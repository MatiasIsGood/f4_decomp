// src/f4staging/f4blk_1418d0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1418dc000
namespace f4m_1418dc000 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x38];
    void* m40; // +0x40
    void* m48; // +0x48
    int m50; // +0x50
    int m54; // +0x54
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};


extern unsigned char DAT_142dd1d30[];
extern unsigned char DAT_14382a4d0[];
void FUN_1414de800(void*);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void FUN_1418dc000(Object* apArg1)
{
    apArg1->m0 = DAT_142dd1d30;
    int value = (&apArg1->m54)[0];
    apArg1->m50 = 0;
    if (value >= 0)
    {
        ((Object2*)DAT_14382a4d0)->vf4(apArg1->m48, (value & 0x3fffffff) * 4);
    }
    apArg1->m48 = 0;
    (&apArg1->m54)[0] = 0x80000000;
    if (apArg1->m40 != 0)
    {
        HkRemoveReference(apArg1->m40);
    }
    apArg1->m40 = 0;
    FUN_1414de800(apArg1);
}
}   // namespace f4m_1418dc000

// @f4 0x1418dc0c0
namespace f4m_1418dc0c0 {
extern unsigned char DAT_1438314c0[];
void FUN_1418dc0e0(void*, void*, void*, int);

void FUN_1418dc0c0(void* apArg1, void* apArg2)
{
    FUN_1418dc0e0(apArg1, apArg2, DAT_1438314c0, 0);
}
}   // namespace f4m_1418dc0c0

// @f4 0x1418dc360
namespace f4m_1418dc360 {
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyId : hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant> {
    static hknpBodyId invalid()
    {
        hknpBodyId id;
        id.m_value = InvalidValue;
        return id;
    }
};

struct hknpConstraintIdDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffff, hknpConstraintIdDiscriminant> hknpConstraintId;

struct hknpActivationBehavior {
    enum Enum { KEEP_DEACTIVATED, ACTIVATE };
};

class hknpWorld : public hkReferencedObject {
public:
    void setBodyTransform(hknpBodyId id, const hkTransformf& transform, hknpActivationBehavior::Enum activation);
    void setBodyLinearVelocity(hknpBodyId id, const hkVector4f& velocity);
    void setBodyAngularVelocity(hknpBodyId id, const hkVector4f& velocity);
};

class hkaBone;
class hkaSkeleton : public hkReferencedObject {
public:
    hkStringPtr m_name;
    hkArray<hkInt16> m_parentIndices;
    hkArray<hkaBone> m_bones;
};

class hknpPhysicsSystemData;
class hknpPhysicsSystem : public hkReferencedObject {
protected:
    hkRefPtr<const hknpPhysicsSystemData> m_data;
    hkRefPtr<hknpWorld> m_world;
    hkArray<hknpBodyId> m_bodyIds;
    hkArray<hknpConstraintId> m_constraintIds;
};

class hknpRagdoll : public hknpPhysicsSystem {
public:
    void setPoseWorldSpace(const hkQsTransformf* poseWorld);

private:
    hknpBodyId getBodyIdOfBone(int boneIndex) const
    {
        const int bodyIndex = m_boneToBodyMap[boneIndex];
        return bodyIndex != -1 ? m_bodyIds[bodyIndex] : hknpBodyId::invalid();
    }

    hkRefPtr<const hkaSkeleton> m_skeleton;
    hkArray<int> m_boneToBodyMap;
};

extern const hkVector4f DAT_143828470;

// src: PC_PDB_2019 0x1418dc360
void hknpRagdoll::setPoseWorldSpace(const hkQsTransformf* poseWorld)
{
    for (int boneIndex = 0; boneIndex < m_skeleton->m_bones.getSize(); ++boneIndex) {
        const hknpBodyId body = getBodyIdOfBone(boneIndex);
        if (body.isValid()) {
            hkTransformf bodyTransform;
            poseWorld[boneIndex].copyToTransformNoScale(bodyTransform);
            m_world->setBodyTransform(body, bodyTransform, hknpActivationBehavior::ACTIVATE);
            m_world->setBodyLinearVelocity(body, DAT_143828470);
            m_world->setBodyAngularVelocity(body, DAT_143828470);
        }
    }
}
}   // namespace f4m_1418dc360
