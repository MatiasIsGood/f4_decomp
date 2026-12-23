// src/f4staging/f4blk_141730000_6_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141736ea0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141736ea0 {
#define HK_DISABLE_MATH_CONSTRUCTORS


struct hknpBodyIdBaseDiscriminant;

struct hknpBodyId : public hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant>
{
};

class hknpRagdoll
{
public:
    __forceinline int getBoneIndexOfBody(hknpBodyId bodyId) const
    {
        const int bodyIndex = m_bodyIds.indexOf(bodyId);
        return (bodyIndex != -1) ? m_boneToBodyMap.indexOf(bodyIndex) : -1;
    }

    char m_pad0[0x20];
    hkArray<hknpBodyId> m_bodyIds;          // +0x20
    char m_pad30[0x48 - 0x30];
    hkArray<int> m_boneToBodyMap;           // +0x48
};

class hkBitField
{
public:
    __forceinline void set(int index) { m_words[index >> 5] |= (1 << (index & 0x1f)); }
    __forceinline void clear(int index) { m_words[index >> 5] &= ~(1 << (index & 0x1f)); }
    __forceinline void assign(int index, int value)
    {
        if (value)
            set(index);
        else
            clear(index);
    }

    hkUint32* m_words;                      // +0x00
    int m_numWords;                         // +0x08
    int m_capacityAndFlags;                 // +0x0c
    int m_numBits;                          // +0x10
};

class hkbnpRagdollInterface
{
public:
    void setRigidBodyDisabled(hknpBodyId bodyId, bool abDisabled);

    char m_pad0[0x18];
    hknpRagdoll* m_ragdoll;                 // +0x18
    char m_pad20[0x40 - 0x20];
    hkBitField m_disabledRigidBodies;       // +0x40
};

// src: PC_PDB_2019 0x141736ea0
void hkbnpRagdollInterface::setRigidBodyDisabled(hknpBodyId bodyId, bool abDisabled)
{
    if (m_ragdoll)
    {
        const int boneIndex = m_ragdoll->getBoneIndexOfBody(bodyId);
        if (boneIndex != -1)
            m_disabledRigidBodies.assign(boneIndex, abDisabled);
    }
}
}   // namespace f4m_141736ea0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
