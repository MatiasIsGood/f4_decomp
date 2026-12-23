// src/f4staging/f4blk_1418b0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x1418be050
namespace f4m_1418be050 {
// src: PC_PDB_2019 0x1418be050
// Havok/Animation/Animation/Rig/hkaPose.cpp: a pose is valid when no bone is dirty in both spaces and
// every clean transform (model or local) is finite and normalized.

// src: PC_PDB_2019 (hkBool)
class hkBool
{
public:
    hkBool(bool b) : m_bool(static_cast<char>(b)) {}

    char m_bool;
};

// src: Havok (hkArray, reduced)
template <typename T>
class hkArray
{
public:
    int getSize() const { return m_size; }
    const T& operator[](int i) const { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 (hkQsTransformf, 48 bytes)
class hkQsTransformf
{
public:
    bool isOk(const float epsilon = 1e-3f) const;

    float m_translation[4];
    float m_rotation[4];
    float m_scale[4];
};

// src: PC_PDB_2019 (hkaBone)
struct hkaBone;

// src: PC_PDB_2019 (hkaSkeleton, reduced)
class hkaSkeleton
{
public:
    char m_pad[0x28];
    hkArray<hkaBone> m_bones;       // 0x28
};

// src: PC_PDB_2019 (hkaPose, reduced)
class hkaPose
{
public:
    enum PoseFlags
    {
        F_BONE_LOCAL_DIRTY = 0x1,
        F_BONE_MODEL_DIRTY = 0x2
    };

    hkBool checkPoseTransformsValidity() const;

    const hkaSkeleton* m_skeleton;          // 0x00
    hkArray<hkQsTransformf> m_localPose;    // 0x08
    hkArray<hkQsTransformf> m_modelPose;    // 0x18
    hkArray<unsigned int> m_boneFlags;      // 0x28
    bool m_modelInSync;                     // 0x38
    bool m_localInSync;                     // 0x39
    hkArray<float> m_floatSlotValues;       // 0x40
};

hkBool hkaPose::checkPoseTransformsValidity() const
{
    const int numBones = m_skeleton->m_bones.getSize();
    for (int i = 0; i < numBones; i++)
    {
        const unsigned int flags = m_boneFlags[i];
        if ((flags & F_BONE_MODEL_DIRTY) && (flags & F_BONE_LOCAL_DIRTY))
        {
            return false;
        }
        if (!(flags & F_BONE_MODEL_DIRTY))
        {
            if (!m_modelPose[i].isOk())
            {
                return false;
            }
        }
        if (!(m_boneFlags[i] & F_BONE_LOCAL_DIRTY))
        {
            if (!m_localPose[i].isOk())
            {
                return false;
            }
        }
    }
    return true;
}
}   // namespace f4m_1418be050

// @f4 0x1418be120
namespace f4m_1418be120 {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h,
// Common/Base/Types/hkBaseTypes.h
// src: PC_PDB_2019 0x1418be120 (struct hkResult hkArrayBase<float>::_reserveExactly(class hkMemoryAllocator &,int)); 0x1414d7140 (hkArrayUtil::_reserve)

class hkMemoryAllocator;

enum hkResultEnum
{
    HK_SUCCESS = 0,
};

struct hkResult
{
    hkResult() {}
    hkResult(hkResultEnum b) { m_enum = b; }

    hkResultEnum m_enum;
};

struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator& a, void* array, int reqElem, int sizeElem);
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    hkResult _reserveExactly(hkMemoryAllocator& alloc, int n);

    uint8_t unknown000[0xc];
    int m_capacityAndFlags;
};

template <typename T>
hkResult hkArrayBase<T>::_reserveExactly(hkMemoryAllocator& alloc, int n)
{
    if (getCapacity() < n)
    {
        return hkArrayUtil::_reserve(alloc, this, n, sizeof(T));
    }

    return HK_SUCCESS;
}

template hkResult hkArrayBase<float>::_reserveExactly(hkMemoryAllocator& alloc, int n);
}   // namespace f4m_1418be120

// @f4 0x1418be1c0
namespace f4m_1418be1c0 {
extern void FUN_1418bdd50(uint64_t, uint32_t);

void FUN_1418be1c0(int64_t *argument1,int argument2)
{
  int value1;
  int64_t value2;
  int value3;

  value3 = argument2 + 1;
  value1 = *(int *)(*argument1 + 0x30);
  for (value2 = (int64_t)value3; value2 < value1; value2 = value2 + 1) {
    if (*(short *)(*(int64_t *)(*argument1 + 0x18) + value2 * 2) == argument2) {
      if ((*(uint8_t *)(argument1[5] + value2 * 4) & 2) != 0) {
        FUN_1418bdd50((uint64_t)(argument1), (uint32_t)(value3));
      }
      *(uint32_t *)(argument1[5] + value2 * 4) = 1;
      *(uint8_t *)((int64_t)argument1 + 0x39) = 0;
    }
    value3 = value3 + 1;
  }
  return;
}
}   // namespace f4m_1418be1c0

// @f4 0x1418be260
namespace f4m_1418be260 {
// The static member hkContainerHeapAllocator::s_alloc, declared as a placeholder global because the checker binds only placeholders.

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h,
// Common/Base/Types/hkBaseTypes.h,
// Common/Base/Container/hkContainerAllocators.h
// src: PC_PDB_2019 0x1418be260 (struct hkResult hkArray<float,struct hkContainerHeapAllocator>::reserveExactly(int)); 0x1414d7140 (hkArrayUtil::_reserve)

class hkMemoryAllocator;

enum hkResultEnum
{
    HK_SUCCESS = 0,
};

struct hkResult
{
    hkResult() {}
    hkResult(hkResultEnum b) { m_enum = b; }

    hkResultEnum m_enum;
};

struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator& a, void* array, int reqElem, int sizeElem);
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    hkResult _reserveExactly(hkMemoryAllocator& alloc, int n);

    uint8_t unknown000[0xc];
    int m_capacityAndFlags;
};

template <typename T>
hkResult hkArrayBase<T>::_reserveExactly(hkMemoryAllocator& alloc, int n)
{
    if (getCapacity() < n)
    {
        return hkArrayUtil::_reserve(alloc, this, n, sizeof(T));
    }

    return HK_SUCCESS;
}

extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator
{
    hkMemoryAllocator& get(const void*) { return DAT_14382a4d0; }
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    typedef Allocator AllocatorType;

    hkResult reserveExactly(int size);
};

template <typename T, typename Allocator>
hkResult hkArray<T, Allocator>::reserveExactly(int size)
{
    return hkArrayBase<T>::_reserveExactly(AllocatorType().get(this), size);
}

template hkResult hkArray<float, hkContainerHeapAllocator>::reserveExactly(int size);
}   // namespace f4m_1418be260

// @f4 0x1418be430
namespace f4m_1418be430 {
namespace hkMath {

// src: PC_PDB_2019 0x1418be430
__m128 quadAsin(const __m128& xx)
{
    const __m128 one = _mm_set1_ps(1.0f);
    const __m128 signMask = _mm_set1_ps(-0.0f);
    const __m128 halfPi = _mm_set1_ps(1.5707963705062866f);
    const __m128 linearLimit = _mm_set1_ps(9.999999747378752e-05f);
    const __m128 coeff4 = _mm_set1_ps(0.04216320067644119f);
    const __m128 coeff3 = _mm_set1_ps(0.024181311950087547f);
    const __m128 coeff2 = _mm_set1_ps(0.04547002539038658f);
    const __m128 coeff1 = _mm_set1_ps(0.07495300471782684f);
    const __m128 coeff0 = _mm_set1_ps(0.16666752099990845f);

    const __m128 magnitude = _mm_andnot_ps(signMask, xx);
    const __m128 sign = _mm_and_ps(xx, signMask);
    const __m128 clamped = _mm_min_ps(one, magnitude);
    const __m128 linearRange = _mm_cmplt_ps(clamped, linearLimit);

    const __m128 remainder = _mm_mul_ps(_mm_sub_ps(one, clamped), _mm_set1_ps(0.5f));
    const __m128 root = _mm_sqrt_ps(remainder);
    const __m128 highRange = _mm_cmplt_ps(_mm_set1_ps(0.5f), clamped);
    const __m128 scale = _mm_or_ps(_mm_and_ps(highRange, root), _mm_andnot_ps(highRange, clamped));
    const __m128 square = _mm_mul_ps(clamped, clamped);
    const __m128 argument = _mm_or_ps(_mm_andnot_ps(highRange, square), _mm_and_ps(highRange, remainder));

    __m128 polynomial = _mm_mul_ps(coeff4, argument);
    polynomial = _mm_add_ps(polynomial, coeff3);
    polynomial = _mm_mul_ps(polynomial, argument);
    polynomial = _mm_add_ps(polynomial, coeff2);
    polynomial = _mm_mul_ps(polynomial, argument);
    polynomial = _mm_add_ps(polynomial, coeff1);
    polynomial = _mm_mul_ps(polynomial, argument);
    polynomial = _mm_add_ps(polynomial, coeff0);
    polynomial = _mm_mul_ps(polynomial, argument);

    const __m128 arc = _mm_add_ps(_mm_mul_ps(polynomial, scale), scale);
    const __m128 complement = _mm_sub_ps(halfPi, _mm_add_ps(arc, arc));
    const __m128 curved = _mm_or_ps(_mm_and_ps(highRange, complement), _mm_andnot_ps(highRange, arc));
    const __m128 result = _mm_or_ps(_mm_andnot_ps(linearRange, curved), _mm_and_ps(linearRange, clamped));
    return _mm_xor_ps(result, sign);
}

} // namespace hkMath
}   // namespace f4m_1418be430

// @f4 0x1418be530
namespace f4m_1418be530 {
extern "C" const __m128 DAT_142db9e00;
extern "C" const __m128 DAT_142db9e30;
extern "C" const __m128 DAT_142db9e80;
extern "C" const __m128 DAT_142db9eb0;
extern "C" const __m128 DAT_142dcfc90;
extern "C" const __m128 DAT_142dcfca0;
extern "C" const __m128 DAT_142dcfcb0;
extern "C" const __m128 DAT_142dcfcc0;
extern "C" const __m128 DAT_142dcfcd0;
extern "C" const __m128 DAT_142dcfce0;

namespace hkMath {

// src: PC_PDB_2019 0x1418be530
__m128 quadAcos_1418be530(__m128 xx) {
    __m128 absx = _mm_andnot_ps(DAT_142db9e00, xx);
    __m128 sign = _mm_and_ps(xx, DAT_142db9e00);
    __m128 one = DAT_142db9e80;
    absx = _mm_min_ps(one, absx);

    __m128 smallMask = _mm_cmplt_ps(absx, DAT_142dcfc90);
    __m128 half = DAT_142db9eb0;
    __m128 t = _mm_mul_ps(_mm_sub_ps(one, absx), half);
    __m128 largeMask = _mm_cmplt_ps(half, absx);
    __m128 s = _mm_sqrt_ps(t);

    __m128 u = _mm_or_ps(_mm_and_ps(s, largeMask), _mm_andnot_ps(largeMask, absx));
    __m128 z = _mm_or_ps(_mm_andnot_ps(largeMask, _mm_mul_ps(absx, absx)), _mm_and_ps(largeMask, t));

    __m128 p = _mm_mul_ps(z, DAT_142dcfca0);
    p = _mm_add_ps(p, DAT_142dcfcb0);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(p, DAT_142dcfcc0);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(p, DAT_142dcfcd0);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(p, DAT_142dcfce0);
    p = _mm_mul_ps(p, z);
    p = _mm_add_ps(_mm_mul_ps(p, u), u);

    __m128 halfPi = DAT_142db9e30;
    __m128 resLarge = _mm_sub_ps(halfPi, _mm_add_ps(p, p));
    __m128 asinAbs = _mm_or_ps(_mm_and_ps(resLarge, largeMask), _mm_andnot_ps(largeMask, p));
    asinAbs = _mm_or_ps(_mm_andnot_ps(smallMask, asinAbs), _mm_and_ps(smallMask, absx));
    __m128 asinVal = _mm_xor_ps(asinAbs, sign);
    return _mm_sub_ps(halfPi, asinVal);
}

}  // namespace hkMath
}   // namespace f4m_1418be530

// @f4 0x1418be650
namespace f4m_1418be650 {
// src: PC_PDB_2019 0x14187a520

extern "C" {
extern const __m128 DAT_142db9e00;   // 0x80000000 in every lane (sign mask)
extern const __m128 DAT_142db9e30;   // pi/2 in every lane
extern const __m128 DAT_142db9e80;   // 1.0f in every lane
extern const __m128 DAT_142db9eb0;   // 0.5f in every lane
extern const __m128 DAT_142dcfc90;   // linearLimit: below it FUN_1418be650(x) == pi/2 - x
extern const __m128 DAT_142dcfca0;   // coeff4
extern const __m128 DAT_142dcfcb0;   // coeff3
extern const __m128 DAT_142dcfcc0;   // coeff2
extern const __m128 DAT_142dcfcd0;   // coeff1
extern const __m128 DAT_142dcfce0;   // coeff0
}

namespace hkMath {
__m128 FUN_1418be650(float r)
{
    __m128 v = _mm_load_ss(&r);                             // the unit homes the float
    __m128 mag = _mm_andnot_ps(DAT_142db9e00, v);              // |r|
    __m128 sign = _mm_and_ps(DAT_142db9e00, v);                // sign bits kept for the end
    __m128 x = _mm_min_ps(DAT_142db9e80, mag);                 // clamp magnitude to 1

    __m128 oneMinusX = _mm_sub_ps(DAT_142db9e80, x);
    __m128 linear = _mm_cmplt_ps(x, DAT_142dcfc90);            // x inside the linear region
    __m128 t = _mm_mul_ps(oneMinusX, DAT_142db9eb0);           // (1 - x) / 2
    __m128 big = _mm_cmplt_ps(DAT_142db9eb0, x);               // x > 0.5: halve the angle

    __m128 root = _mm_sqrt_ps(t);
    __m128 arg = _mm_or_ps(_mm_and_ps(root, big), _mm_andnot_ps(big, x));
    __m128 red = _mm_or_ps(_mm_andnot_ps(big, _mm_mul_ps(x, x)), _mm_and_ps(t, big));

    auto poly5 = [](__m128 v, const __m128* c) {                // by value: the callee copies v
        __m128 p = _mm_mul_ps(v, c[0]);
        p = _mm_add_ps(p, c[1]);
        p = _mm_mul_ps(p, v);
        p = _mm_add_ps(p, c[2]);
        p = _mm_mul_ps(p, v);
        p = _mm_add_ps(p, c[3]);
        p = _mm_mul_ps(p, v);
        p = _mm_add_ps(p, c[4]);
        return _mm_mul_ps(p, v);
    };
    __m128 p = poly5(red, &DAT_142dcfca0);

    __m128 s = _mm_add_ps(_mm_mul_ps(p, arg), arg);            // arg * (1 + p)
    __m128 wide = _mm_sub_ps(DAT_142db9e30, _mm_add_ps(s, s)); // pi/2 - 2s

    __m128 asin = _mm_or_ps(_mm_and_ps(wide, big), _mm_andnot_ps(big, s));
    asin = _mm_or_ps(_mm_andnot_ps(linear, asin), _mm_and_ps(x, linear));
    asin = _mm_xor_ps(asin, sign);

    return _mm_sub_ps(DAT_142db9e30, asin);                    // FUN_1418be650 = pi/2 - asin
}
} // namespace hkMath
}   // namespace f4m_1418be650
