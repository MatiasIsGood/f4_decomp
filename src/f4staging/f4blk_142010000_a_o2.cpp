// src/f4staging/f4blk_142010000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <Windows.h>
#include <windows.h>
#include "hkPlanarPrelude.h"

// @f4 0x14201a2c0
namespace f4m_14201a2c0 {
extern DWORD DAT_145b02960;

class hkLifoAllocator
{
public:
    class Implementation;
    Implementation* m_impl;
    void* m_slabAllocator;
    int m_slabSize;
    char* m_cur;
    char* m_end;

protected:
    void* allocateFromNewSlab(int numBytes);

public:
    char* blockAlloc(int numBytes)
    {
        char* p = m_cur;
        char* end = p + numBytes;
        if (numBytes > m_slabSize || end > m_end)
            return static_cast<char*>(allocateFromNewSlab(numBytes));
        m_cur = end;
        return p;
    }
};

template <typename T>
class hkFixedArray
{
protected:
    T* m_data;
    int m_size;
};

template <typename T>
class hkLocalBuffer : public hkFixedArray<T>
{
public:
    hkLocalBuffer(int capacity, const char* what);
};
// src: PC_PDB_2019 0x14201a2c0
template <>
hkLocalBuffer<unsigned char>::hkLocalBuffer(int capacity, const char*)
{
    hkLifoAllocator* allocator = static_cast<hkLifoAllocator*>(TlsGetValue(DAT_145b02960));
    int numBytes = (capacity * static_cast<int>(sizeof(unsigned char)) + 127) & ~127;
    m_data = reinterpret_cast<unsigned char*>(allocator->blockAlloc(numBytes));
    m_size = capacity;
}
}   // namespace f4m_14201a2c0

// @f4 0x14201a320
namespace f4m_14201a320 {
// Release the buffer held by a hkLocalBuffer back to the per-thread LIFO allocator. The
// allocator's fast path is inlined here: a block that exactly completes the region already
// marked as freed, and that is not the block still handed out, simply becomes the new tail of
// the freed region; every other block goes to the out-of-line slow path.
// src: PC_PDB_2019 0x14201a320

template<class T>
class hkFixedArray {
public:
    T* m_data;
    int m_size;
};

class hkLifoAllocator {
public:
    void* vtbl;
    void* unk08;
    int m_maxSize;
    void* m_lastFreedBlock;
    void* unk20;
    void* m_lastAllocedBlock;
};

// hkLifoAllocator::slowBlockFree is protected, so this toolchain mangles it under a name the
// symbol map does not bind; it is called through its placeholder name.
extern void FUN_141507190(hkLifoAllocator* pAllocator, void* pBlock, unsigned int iSize);

extern unsigned int DAT_145b02960;

template<class T>
class hkLocalBuffer : public hkFixedArray<T> {
};

extern "C" void FUN_14201a320(hkLocalBuffer<unsigned char>* pBuffer) {
    unsigned char* pData = pBuffer->m_data;
    const int iSize = (pBuffer->m_size + 0x7F) & ~0x7F;
    hkLifoAllocator* pAllocator = reinterpret_cast<hkLifoAllocator*>(TlsGetValue(DAT_145b02960));
    const int iAligned = (iSize + 0x0F) & ~0x0F;

    if (iSize <= pAllocator->m_maxSize &&
        reinterpret_cast<char*>(pData) + iAligned == pAllocator->m_lastFreedBlock &&
        pAllocator->m_lastAllocedBlock != pData) {
        pAllocator->m_lastFreedBlock = pData;
    } else {
        FUN_141507190(pAllocator, pData, iAligned);
    }
}
}   // namespace f4m_14201a320

// @f4 0x14201a3a0
namespace f4m_14201a3a0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0;
    int m8;
    int mc;
};

struct Object2
{
    int m0;
    int m4;
    int m8;
    int mc;
    int m10;
    int m14;
    int m18;
    int m1c;
};

struct Object3
{
    int m0;
    int m4;
    int m8;
    int mc;
    int m10;
    int m14;
    int m18;
    int m1c;
};

void FUN_1414d7200(void*, Object*, int);

void FUN_14201a3a0(Object* apArg1, void* apArg2, Object2* apArg3)
{
    if (apArg1->m8 == (apArg1->mc & 0x3fffffff))
    {
        FUN_1414d7200(apArg2, apArg1, 0x20);
    }
    if (((uint8_t*)apArg1->m0 + ((__int64)apArg1->m8 * 0x20)) != 0)
    {
        Object3* sub = (Object3*)((uint8_t*)apArg1->m0 + ((__int64)apArg1->m8 * 0x20));
        sub->m0 = apArg3->m0;
        sub->m4 = apArg3->m4;
        sub->m8 = apArg3->m8;
        sub->mc = apArg3->mc;
        sub->m10 = apArg3->m10;
        sub->m14 = apArg3->m14;
        sub->m18 = apArg3->m18;
        sub->m1c = apArg3->m1c;
    }
    ++apArg1->m8;
}
}   // namespace f4m_14201a3a0

// @f4 0x14201a490
namespace f4m_14201a490 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0;
    int m8;
    int mc;
};

struct Object2
{
    int m0;
    int m4;
    int m8;
    int mc;
    int m10;
    int m14;
    int m18;
    int m1c;
};

struct Object3
{
    int m0;
    int m4;
    int m8;
    int mc;
    int m10;
    int m14;
    int m18;
    int m1c;
};

extern unsigned char DAT_14382a4d0[];
void FUN_1414d7200(void*, Object*, int);

void FUN_14201a490(Object* apArg1, Object2* apArg2)
{
    if (apArg1->m8 == (apArg1->mc & 0x3fffffff))
    {
        FUN_1414d7200(DAT_14382a4d0, apArg1, 0x20);
    }
    if (((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 32) != 0)
    {
        Object3* sub = (Object3*)((uint8_t*)apArg1->m0 + (__int64)apArg1->m8 * 32);
        sub->m0 = apArg2->m0;
        sub->m4 = apArg2->m4;
        sub->m8 = apArg2->m8;
        sub->mc = apArg2->mc;
        sub->m10 = apArg2->m10;
        sub->m14 = apArg2->m14;
        sub->m18 = apArg2->m18;
        sub->m1c = apArg2->m1c;
    }
    ++apArg1->m8;
}
}   // namespace f4m_14201a490

// @f4 0x14201a730
namespace f4m_14201a730 {
// Animation feature-enabled flag, set by hkaProcessFlyingColors (unnamed in the symbol map)
extern hkBool DAT_14657742a;

extern "C" void hkaCheckKeycode();
extern "C" void hkaProcessFlyingColors(hkBool* pEnabled);

class hkaCompression
{
public:
	static void sampleDynamicScalarsInternal(float* poseOut, int numPoseOut, unsigned short const* elements, float const* minimums, float const* spans, unsigned short const* values, int n);
};

// src: PC_PDB_2019 0x14201a730
void hkaCompression::sampleDynamicScalarsInternal(float* poseOut, int numPoseOut, unsigned short const* elements, float const* minimums, float const* spans, unsigned short const* values, int n)
{
	if (!DAT_14657742a)
	{
		hkaCheckKeycode();
		hkaProcessFlyingColors(&DAT_14657742a);
		if (!DAT_14657742a)
		{
			return;
		}
	}

	// Four scalars at a time
	int i = 0;
	const int numBlocks = n & ~3;
	for (; i < numBlocks; i += 4)
	{
		hkIntVector quantized;
		quantized.load<2>(reinterpret_cast<const hkUint32*>(values + i));
		quantized.setConvertLowerU16ToU32(quantized);

		hkVector4f value;
		quantized.convertS32ToF32(value);

		hkVector4f span;
		span.load<4>(spans + i);
		hkVector4f minimum;
		minimum.load<4>(minimums + i);

		value.mul(span);
		value.add(minimum);

		value.getComponent<0>().store<1>(poseOut + elements[i]);
		value.getComponent<1>().store<1>(poseOut + elements[i + 1]);
		value.getComponent<2>().store<1>(poseOut + elements[i + 2]);
		value.getComponent<3>().store<1>(poseOut + elements[i + 3]);
	}

	// Remaining scalars one by one
	for (; i < n; i++)
	{
		hkSimdFloat32 value;
		value.setFromUint16(values[i]);

		hkSimdFloat32 span;
		span.load<1>(spans + i);
		hkSimdFloat32 minimum;
		minimum.load<1>(minimums + i);

		value.mul(span);
		value.add(minimum);
		value.store<1>(poseOut + elements[i]);
	}
}
}   // namespace f4m_14201a730

// @f4 0x14201a8e0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_14201a8e0 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatTwo DAT_142db9e90
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
#define g_vectorfConstants DAT_143828450


namespace hkaBlender {
enum BLEND_MODE { SUBTRACTIVE = -1, NORMAL = 0, ADDITIVE = 1 };
void blend(float *__restrict dst, const float *__restrict srcL, const float *__restrict srcR, const hkSimdFloat32 &alpha, int n, BLEND_MODE blendMode);
}

// src: PC_PDB_2019 0x14201a8e0
void hkaBlender::blend(float *__restrict dst, const float *__restrict srcL, const float *__restrict srcR, const hkSimdFloat32 &alpha, int n, BLEND_MODE blendMode) {
    if (n <= 0)
        return;
    const hkSimdFloat32 oneMinusAlpha = hkSimdFloat32::getConstant<HK_QUADREAL_1>() - alpha;
    switch (blendMode) {
    case ADDITIVE:
    {
        hkSimdFloat32 l; l.load<1>(srcL);
        hkSimdFloat32 r; r.load<1>(srcR);
        const int last = n - 1;
        for (int i = 0; i < last; i++) {
            hkSimdFloat32 res = alpha * r + l;
            l.load<1>(srcL + i + 1);
            r.load<1>(srcR + i + 1);
            res.store<1>(dst + i);
        }
        hkSimdFloat32 res = alpha * r + l;
        res.store<1>(dst + last);
    }
        break;
    case NORMAL:
    {
        hkSimdFloat32 l; l.load<1>(srcL);
        hkSimdFloat32 r; r.load<1>(srcR);
        const int last = n - 1;
        for (int i = 0; i < last; i++) {
            hkSimdFloat32 res = alpha * r + oneMinusAlpha * l;
            l.load<1>(srcL + i + 1);
            r.load<1>(srcR + i + 1);
            res.store<1>(dst + i);
        }
        hkSimdFloat32 res = alpha * r + oneMinusAlpha * l;
        res.store<1>(dst + last);
    }
        break;
    case SUBTRACTIVE:
    {
        hkSimdFloat32 l; l.load<1>(srcL);
        hkSimdFloat32 r; r.load<1>(srcR);
        const int last = n - 1;
        for (int i = 0; i < last; i++) {
            hkSimdFloat32 res = l - alpha * r;
            l.load<1>(srcL + i + 1);
            r.load<1>(srcR + i + 1);
            res.store<1>(dst + i);
        }
        hkSimdFloat32 res = l - alpha * r;
        res.store<1>(dst + last);
    }
        break;
    }
}
}   // namespace f4m_14201a8e0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x14201aa90
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_14201aa90 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define hkSse_floatTwo DAT_142db9e90
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
#define g_vectorfConstants DAT_143828450


namespace hkaBlender {
enum BLEND_MODE { SUBTRACTIVE = -1, NORMAL = 0, ADDITIVE = 1 };
void blend(hkVector4f *__restrict dst, const hkVector4f *__restrict srcL, const hkVector4f *__restrict srcR, const hkSimdFloat32 &alpha, int n, BLEND_MODE blendMode);
}

// src: PC_PDB_2019 0x14201aa90
void hkaBlender::blend(hkVector4f *__restrict dst, const hkVector4f *__restrict srcL, const hkVector4f *__restrict srcR,
                       const hkSimdFloat32 &alpha, int n, BLEND_MODE blendMode) {
    switch (blendMode) {
    case ADDITIVE:
        for (int i = 0; i < n; ++i)
            dst[i].setAddMul(srcL[i], srcR[i], alpha);
        break;
    case NORMAL:
        for (int i = 0; i < n; ++i)
            dst[i].setInterpolate(srcL[i], srcR[i], alpha);
        break;
    case SUBTRACTIVE:
        for (int i = 0; i < n; ++i)
            dst[i].setSubMul(srcL[i], srcR[i], alpha);
        break;
    }
}
}   // namespace f4m_14201aa90
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")
