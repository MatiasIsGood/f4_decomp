// src/f4staging/f4blk_141800000_3_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141803a50
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_141803a50 {
// src: rebuilt from the listing and PDB layouts (hkGeometryProcessing.cpp is not in the SDK)
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

struct hkGeometryProcessing;
struct hkGeometryProcessing
{
    struct SurfaceSampler;
    struct SurfaceSampler
    {
        struct Element;
        struct Element
        {
            float m_value;   // 0x0
            int m_index;   // 0x4
        };
        void addElement(hkVector4f const & a, hkVector4f const & b, hkVector4f const & c, int index);   // the target
        hkArray<hkGeometryProcessing::SurfaceSampler::Element,hkContainerHeapAllocator> m_elements;   // 0x0
        float m_domain;   // 0x10
    };
};

void hkGeometryProcessing::SurfaceSampler::addElement(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c, int index)
{
    Element& e = m_elements.expandOne();
    e.m_index = index;
    e.m_value = m_domain;
    hkVector4f ab = b; hkVector4f ac = c;
    ac.sub(a); ab.sub(a);
    hkVector4f n; n.setCross(ab, ac);    m_domain += n.length<3>().getReal();
}
}   // namespace f4m_141803a50
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141803c10
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141803c10 {
#define HK_DISABLE_MATH_CONSTRUCTORS

namespace hkGeometryProcessing {
struct Prng {
    unsigned m_x, m_y, m_z, m_w, m_c;

    __forceinline float nextFloat() {
        m_y ^= m_y << 5;
        m_y ^= m_y >> 7;
        m_y ^= m_y << 22;
        int sum = static_cast<int>(m_z + m_w + m_c);
        m_z = m_w;
        m_c = sum < 0;
        m_w = sum & 0x7fffffff;
        m_x += 0x542023ab;
        return static_cast<float>(m_x + m_y + m_w) * 2.3283064365386963e-10f;
    }
};

struct SurfaceSampler {
    struct Element {
        float m_value;
        int m_index;
    };
    hkArray<Element> m_elements;
    float m_domain;
    int getSample(Prng& prng, hkVector4f& baryCenter) const;
};

// The search receives the sampler as its first argument and the scaled value as its second.
// @f4-second-body 0x141803b90
int FUN_141803b90(const SurfaceSampler* sampler, float value) {
    int lo = 0;
    int hi = sampler->m_elements.getSize() - 1;
    int found = -1;
    if (hi >= 0) {
        do {
            int mid = (lo + hi) >> 1;
            if (lo < hi && sampler->m_elements[mid].m_value > value)
                hi = mid;
            else if (lo < hi && sampler->m_elements[mid].m_value < value)
                lo = mid + 1;
            else
                found = mid;
        } while (found < 0);
        while (value < sampler->m_elements[found].m_value && found)
            --found;
    }
    return found;
}

// src: PC_PDB_2019 0x141803c10
int SurfaceSampler::getSample(Prng& prng, hkVector4f& baryCenter) const {
    const Element& element = m_elements[FUN_141803b90(this, prng.nextFloat() * m_domain)];
    hkSimdFloat32 r = hkSimdFloat32::fromFloat(prng.nextFloat()).sqrt<HK_ACC_FULL, HK_SQRT_SET_ZERO>();
    hkSimdFloat32 s = hkSimdFloat32::fromFloat(prng.nextFloat());
    hkSimdFloat32 one = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
    baryCenter.set(one - r, (one - s) * r, r * s, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    return element.m_index;
}
}
}   // namespace f4m_141803c10
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
