// src/f4staging/f4blk_1416a0000_d_o2_mhkmasktocmpfdat142dc0960.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_MASKTOCMP_F DAT_142dc0960
#include "f4_common.h"
#include "BSTArray.h"
#include "hkPlanarPrelude.h"
extern "C" __declspec(align(16)) const int HK_MASKTOCMP_F[16 * 4];

// @f4 0x1416adec0
#pragma push_macro("HK_MASKTOCMP_F")
#pragma push_macro("g_vectorfConstants")
namespace f4m_1416adec0 {
#define HK_MASKTOCMP_F DAT_142dc0960

#define g_vectorfConstants DAT_143828450
#undef g_vectorfConstants

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    struct ConstIterator {
        const T* item;
        ConstIterator(const T* item = nullptr) : item(item) {}
        bool operator!=(ConstIterator other) const { return item != other.item; }
        const T& operator*() const { return *item; }
        ConstIterator& operator++() { ++item; return *this; }
    };

    ConstIterator begin() const {
        ConstIterator first;
        if (this->size)
            first.item = static_cast<const T*>(this->data);
        return first;
    }

    ConstIterator end() const {
        return this->size ? static_cast<const T*>(this->data) + this->size : nullptr;
    }
};

struct NiPoint3 {
    float x;
    float y;
    float z;
};

struct NiQuaternion {
    float w;
    float x;
    float y;
    float z;

    void Set(const hkQuaternionf& rotation) {
        x = rotation.m_vec(0);
        y = rotation.m_vec(1);
        z = rotation.m_vec(2);
        w = rotation.m_vec(3);
    }
};

struct AnimationBoneTransformData {
    BSTArray<hkQsTransformf> transforms;
};

struct AnimationBoneTransform {
    NiQuaternion rotation;
    NiPoint3 translation;
};

namespace AnimationStanceDataUtils {
// src: PC_PDB_2019 0x1416adec0
void ConvertTransformData(const AnimationBoneTransformData& source, AnimationBoneTransform& result)
{
    hkQsTransformf transform;
    transform.setIdentity();
    auto bone = source.transforms.begin();
    const auto end = source.transforms.end();
    for (; bone != end; ++bone)
        transform.setMulEq(*bone);

    const hkVector4f& translation = transform.getTranslation();
    result.translation.x = translation.getComponent(0).getReal();
    result.translation.y = translation.getComponent(1).getReal();
    result.translation.z = translation.getComponent(2).getReal();
    result.rotation.Set(transform.getRotation());
}
}
}   // namespace f4m_1416adec0
#pragma pop_macro("HK_MASKTOCMP_F")
#pragma pop_macro("g_vectorfConstants")
