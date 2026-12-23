// src/f4staging/f4blk_1416b0000_1_o2_mhkmasktocmpfdat142dc0960.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_MASKTOCMP_F DAT_142dc0960
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "BSTArray.h"
#include "BSTAlignedHeapArrayAllocator_16.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
extern "C" __declspec(align(16)) const int DAT_142dc0960[64];

// @f4 0x1416b1940
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_1416b1940 {
// Source: the game's disassembly and the PDB's class layouts for AnimationStanceNodeLocationData<AnimationBoneTransform>, AnimationBoneTransform, AnimationBoneTransformData and NiQuaternion; shared headers hkPlanarPrelude.h, BSTArray.h, BSTAlignedHeapArrayAllocator_16.h, BSFixedString.h, NiPoint3.h
// The mask table at 0x142dc0960 is this object file's own copy (the code loads its X, Y and Z rows).
#define HK_MASKTOCMP_F DAT_142dc0960
// the table sits on a 16-byte boundary and the code reads its rows with aligned loads


// src: PC_PDB_2019 NiQuaternion (layout only)
class NiQuaternion {
public:
    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;
};

template <class T>
class BSTArrayConstIterator {
public:
    BSTArrayConstIterator(const T* apItem) : pCurrent(apItem) {}
    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    const T& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++() { ++pCurrent; return *this; }
private:
    const T* pCurrent;
};

template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase {
public:
    BSTArrayConstIterator<T> begin() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->pBuffer)); }
    BSTArrayConstIterator<T> end() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->pBuffer) + size); }
    const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(this->pBuffer)[auiIndex]; }
};

// src: PC_PDB_2019 AnimationBoneTransformData
struct AnimationBoneTransformData {
    BSTArray<hkQsTransformf, BSTAlignedHeapArrayAllocator<16>::BSTAlignedHeapArrayAllocator_Allocator> TransformArray;
    BSFixedString BoneName;
};

// src: PC_PDB_2019 AnimationBoneTransform
struct AnimationBoneTransform {
    NiQuaternion Rotation;
    NiPoint3 Translation;
};

// src: PC_PDB_2019 AnimationStanceNodeLocationData<AnimationBoneTransform>
template <class T>
class AnimationStanceNodeLocationData {
public:
    void Init(const AnimationBoneTransformData* const aTransformDataArray);

    T NodeLocationArray[3];
};

namespace AnimationStanceDataUtils {
// Chains every transform of the bone's array into one and keeps its rotation and translation. The game inlines
// this into Init below, so its body has to be visible here.
// src: PC_PDB_2019 0x1416adec0
// @f4-second-body 0x1416adec0
void ConvertTransformData(const AnimationBoneTransformData& data, AnimationBoneTransform& out)
{
    hkQsTransformf total(hkQsTransformf::IDENTITY);
    for (const hkQsTransformf& t : data.TransformArray) {
        total.setMulEq(t);
    }
    NiPoint3& rTranslation = out.Translation;
    total.m_translation.getComponent(0).store<1>(&rTranslation.x);
    total.m_translation.getComponent(1).store<1>(&rTranslation.y);
    total.m_translation.getComponent(2).store<1>(&rTranslation.z);
    out.Rotation.m_fX = total.m_rotation(0);
    out.Rotation.m_fY = total.m_rotation(1);
    out.Rotation.m_fZ = total.m_rotation(2);
    out.Rotation.m_fW = total.m_rotation(3);
}
}

// Fills the three node transforms from the three bones' data.
// src: PC_PDB_2019 0x1416b1940
template <>
void AnimationStanceNodeLocationData<AnimationBoneTransform>::Init(const AnimationBoneTransformData* const aTransformDataArray)
{
    for (int i = 0; i < 3; ++i) {  // Q14: node loop counter, kept for the bytes (578 B exact with it; the pointer-walk outer forms tried instead run past the game's extent; the PDB lists no such local)
        AnimationStanceDataUtils::ConvertTransformData(aTransformDataArray[i], NodeLocationArray[i]);
    }
}
}   // namespace f4m_1416b1940
#pragma pop_macro("HK_MASKTOCMP_F")
