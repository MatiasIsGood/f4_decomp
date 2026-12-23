// src/f4staging/f4blk_142000000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <emmintrin.h>
#include <cstdint>

// @f4 0x142003020
namespace f4m_142003020 {
class hkVertexFormat
{
public:
    enum ComponentType
    {
        TYPE_NONE = 0
    };

    enum ComponentUsage
    {
        USAGE_NONE = 0,
        USAGE_POSITION = 1,
        USAGE_NORMAL = 2,
        USAGE_COLOR = 3,
        USAGE_TANGENT = 4,
        USAGE_BINORMAL = 5,
        USAGE_BLEND_MATRIX_INDEX = 6,
        USAGE_BLEND_WEIGHTS = 7,
        USAGE_BLEND_WEIGHTS_LAST_IMPLIED = 8,
        USAGE_TEX_COORD = 9,
        USAGE_POINT_SIZE = 10,
        USAGE_USER = 11
    };

    struct Element
    {
        hkEnum<ComponentType, hkUint8> m_dataType;
        hkUint8 m_numValues;
        hkEnum<ComponentUsage, hkUint8> m_usage;
        hkUint8 m_subUsage;
        hkUint32 m_flags;
        hkUint8 m_pad[4];
    };
};

class hkMeshVertexBuffer
{
public:
    struct LockedVertices
    {
        struct Buffer
        {
            void* m_start;
            int m_stride;
            hkVertexFormat::Element m_element;
        };
    };
};

class hkMeshVertexBufferUtil
{
public:
    typedef hkMeshVertexBuffer::LockedVertices::Buffer Buffer;

    struct Thresholds
    {
        hkReal m_positionThreshold;
        hkReal m_normalThreshold;
        hkReal m_colorThreshold;
        hkReal m_otherThreshold;
        hkReal m_texCoordThreshold;
    };

    static hkBool32 isBufferDataEqual(const Buffer& bufferA, const Buffer& bufferB, hkSimdRealParameter threshold);
    static hkBool32 isBufferNormalDataEqual(const Buffer& bufferA, const Buffer& bufferB, hkSimdRealParameter threshold);
    static hkBool32 isBufferDataEqual(const Buffer* buffersA, const Buffer* buffersB, int numBuffers, const Thresholds& thresholds);
};

// src: PC_PDB_2019 0x142003020
hkBool32 hkMeshVertexBufferUtil::isBufferDataEqual(const Buffer* buffersA, const Buffer* buffersB, int numBuffers, const Thresholds& thresholds)
{
    for (int i = 0; i < numBuffers; i++)
    {
        const Buffer& bufferA = buffersA[i];
        const Buffer& bufferB = buffersB[i];

        const hkVertexFormat::Element& elementA = bufferA.m_element;
        const hkVertexFormat::Element& elementB = bufferB.m_element;
        if (elementA.m_usage != elementB.m_usage)
        {
            return false;
        }

        switch (elementA.m_usage)
        {
            case hkVertexFormat::USAGE_POSITION:
            case hkVertexFormat::USAGE_POINT_SIZE:
            {
                hkSimdReal threshold;
                threshold.setFromFloat(thresholds.m_positionThreshold);
                if (!isBufferDataEqual(bufferA, bufferB, threshold))
                {
                    return false;
                }
                break;
            }
            case hkVertexFormat::USAGE_NORMAL:
            case hkVertexFormat::USAGE_TANGENT:
            case hkVertexFormat::USAGE_BINORMAL:
            {
                hkSimdReal threshold;
                threshold.setFromFloat(thresholds.m_normalThreshold);
                if (!isBufferNormalDataEqual(bufferA, bufferB, threshold))
                {
                    return false;
                }
                break;
            }
            case hkVertexFormat::USAGE_COLOR:
            {
                hkSimdReal threshold;
                threshold.setFromFloat(thresholds.m_colorThreshold);
                if (!isBufferDataEqual(bufferA, bufferB, threshold))
                {
                    return false;
                }
                break;
            }
            case hkVertexFormat::USAGE_TEX_COORD:
            {
                hkSimdReal threshold;
                threshold.setFromFloat(thresholds.m_texCoordThreshold);
                if (!isBufferDataEqual(bufferA, bufferB, threshold))
                {
                    return false;
                }
                break;
            }
            default:
            {
                hkSimdReal threshold;
                threshold.setFromFloat(thresholds.m_otherThreshold);
                if (!isBufferDataEqual(bufferA, bufferB, threshold))
                {
                    return false;
                }
                break;
            }
        }
    }
    return true;
}
}   // namespace f4m_142003020

// @f4 0x1420031f0
namespace f4m_1420031f0 {
// src: PC_PDB_2019 0x1420031f0
extern "C" void FUN_141ac79f0(void* self);
extern "C" int FUN_141ac7ba0(void* self, int usage, int start);
struct Buffer { void* vtable; };
bool FUN_1420031f0(Buffer* self)
{
    uint8_t fmt[0x110];
    FUN_141ac79f0(fmt);
    void** vt = *(void***)(void*)self;
    ((void(__cdecl*)(void*, void*))vt[6])(self, fmt);
    if (FUN_141ac7ba0(fmt, 1, 0) >= 0) goto yes;
    if (FUN_141ac7ba0(fmt, 2, 0) >= 0) goto yes;
    if (FUN_141ac7ba0(fmt, 4, 0) >= 0) goto yes;
    if (FUN_141ac7ba0(fmt, 5, 0) >= 0) goto yes;
    return false;
yes:
    return true;
}
}   // namespace f4m_1420031f0

// @f4 0x142003290
namespace f4m_142003290 {
struct Object_142003290 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30(void* state);
};

struct State_142003290 {
    uint8_t data[0x110];
};

void FUN_141ac79f0(State_142003290* state);
int FUN_141ac7ba0(State_142003290* state, int index, int unused);

bool FUN_142003290(Object_142003290* object)
{
    State_142003290 state;
    FUN_141ac79f0(&state);
    object->unk30(&state);
    int a = FUN_141ac7ba0(&state, 7, 0);
    int b = FUN_141ac7ba0(&state, 6, 0);
    if (b < 0)
        b = FUN_141ac7ba0(&state, 8, 0);
    return a >= 0 && b >= 0;
}
}   // namespace f4m_142003290

// @f4 0x142003320
namespace f4m_142003320 {
struct hkVertexFormat
{
    enum ComponentType
    {
        TYPE_NONE = 0,
        TYPE_INT8,
        TYPE_UINT8,
        TYPE_INT16,
        TYPE_UINT16,
        TYPE_INT32,
        TYPE_UINT32,
        TYPE_UINT8_DWORD,
        TYPE_ARGB32,
        TYPE_FLOAT16,
        TYPE_FLOAT32,
        TYPE_VECTOR4,
        TYPE_LAST
    };

    enum ComponentUsage
    {
        USAGE_NONE = 0,
        USAGE_POSITION = 1,
        USAGE_NORMAL,
        USAGE_COLOR,
        USAGE_TANGENT,
        USAGE_BINORMAL,
        USAGE_BLEND_MATRIX_INDEX,
        USAGE_BLEND_WEIGHTS,
        USAGE_BLEND_WEIGHTS_LAST_IMPLIED,
        USAGE_TEX_COORD,
        USAGE_POINT_SIZE,
        USAGE_USER,
        USAGE_LAST
    };

    enum HintFlags
    {
        FLAG_READ = 0x1,
        FLAG_WRITE = 0x2,
        FLAG_DYNAMIC = 0x4,
        FLAG_NOT_SHARED = 0x8
    };

    enum { MAX_ELEMENTS = 32 };

    struct Element
    {
        uint8_t m_dataType;
        uint8_t m_numValues;
        uint8_t m_usage;
        uint8_t m_subUsage;
        uint8_t m_flags;
        uint8_t m_pad[3];
    };

    Element m_elements[32];
    int m_numElements;

    int findElementIndex(ComponentUsage dataUsage, int subUsage) const;
};

class hkMeshVertexBufferUtil
{
public:
    static void mergeVertexFormat(hkVertexFormat& dstFmt, const hkVertexFormat& srcFmt);
};

// src: PC_PDB_2019 0x142003320
void hkMeshVertexBufferUtil::mergeVertexFormat(hkVertexFormat& dstFmt, const hkVertexFormat& srcFmt)
{
    __int64 numElements = srcFmt.m_numElements;
    if (numElements <= 0)
        return;

    const uint8_t* p_m_subUsage = &srcFmt.m_elements[0].m_subUsage;
    do
    {
        hkVertexFormat::ComponentUsage usage = (hkVertexFormat::ComponentUsage)*(p_m_subUsage - 1);
        int elemIndex = dstFmt.findElementIndex(usage, *p_m_subUsage);
        if (elemIndex < 0)
        {
            hkVertexFormat::Element* newElem = &dstFmt.m_elements[dstFmt.m_numElements];
            dstFmt.m_numElements++;
            *newElem = *(const hkVertexFormat::Element*)(p_m_subUsage - 3);
        }
        else
        {
            uint8_t srcValues = *(p_m_subUsage - 2);
            hkVertexFormat::Element* v7 = &dstFmt.m_elements[elemIndex];
            uint8_t dstValues = v7->m_numValues;
            if (dstValues > srcValues)
                srcValues = dstValues;
            v7->m_numValues = srcValues;

            uint8_t srcType = *(p_m_subUsage - 3);
            const uint8_t* p_srcFmta;
            uint8_t srcFmta;
            uint8_t v12;
            if (v7->m_dataType > srcType)
            {
                srcFmta = v7->m_dataType;
                p_srcFmta = &srcFmta;
            }
            else
            {
                v12 = srcType;
                p_srcFmta = &v12;
            }
            v7->m_dataType = *p_srcFmta;
        }
        p_m_subUsage += 8;
        --numElements;
    } while (numElements != 0);
}
}   // namespace f4m_142003320

// @f4 0x1420033f0
namespace f4m_1420033f0 {
extern void FUN_142003320(uint64_t, uint64_t);

void FUN_1420033f0(int64_t argument1,int64_t argument2,uint32_t argument3)
{
  uint64_t value1;

  *(uint32_t *)(argument1 + 0x100) = 0;
  if (0 < (int)argument3) {
    value1 = (uint64_t)argument3;
    do {
      FUN_142003320((uint64_t)(argument1), (uint64_t)(argument2));
      argument2 = argument2 + 0x104;
      value1 = value1 - 1;
    } while (value1 != 0);
  }
  return;
}
}   // namespace f4m_1420033f0

// @f4 0x142003450
namespace f4m_142003450 {
typedef uint64_t (*Callback1R)(uint64_t);
typedef void (*Callback2V)(uint64_t, uint64_t);
typedef uint64_t (*Callback3R)(uint64_t, uint64_t, uint64_t);
extern void FUN_141ac79f0(uint64_t);
extern void FUN_142001b30(uint64_t, uint64_t);

uint64_t FUN_142003450(int64_t *argument1,int64_t *argument2)
{
  uint32_t value1;
  uint64_t value2;
  uint8_t buffer118 [272];

  FUN_141ac79f0((uint64_t)(buffer118));
  ((Callback2V)(*(uint64_t *)(*argument2 + 0x30)))((uint64_t)(argument2), (uint64_t)(buffer118));
  value1 = (uint32_t)(((Callback1R)(*(uint64_t *)(*argument2 + 0x38)))((uint64_t)(argument2)));
  value2 = ((Callback3R)(*(uint64_t *)(*argument1 + 0x50)))((uint64_t)(argument1), (uint64_t)(buffer118), (uint64_t)(value1));
  FUN_142001b30((uint64_t)(argument2), (uint64_t)(value2));
  return value2;
}
}   // namespace f4m_142003450

// @f4 0x1420034c0
namespace f4m_1420034c0 {
struct ChannelLayout_1420034c0
{
    uint8_t* data;
    int32_t stride;
    int8_t format;
    uint8_t bytes;
};

void FUN_1420034c0(const ChannelLayout_1420034c0* source,
                   ChannelLayout_1420034c0* dest,
                   int32_t count)
{
    uint8_t bytes = source->bytes;
    if (bytes != dest->bytes)
        return;
    if ((uint8_t)(source->format - 7) > 1)
        return;
    if (dest->format != 2)
        return;

    uint8_t* src = source->data;
    int32_t dstStride = dest->stride;

    int32_t srcStride = source->stride;
    uint8_t* dst = dest->data;
    switch (bytes)
    {
    case 1:
        for (int32_t i = 0; i < count; ++i)
        {
            uint32_t value = *src;
            src += srcStride;
            *dst = (uint8_t)value;
            dst += dstStride;
        }
        break;
    case 2:
        for (int32_t i = 0; i < count; ++i)
        {
            uint32_t value = *(const uint32_t*)src;
            src += srcStride;
            dst[0] = (uint8_t)value;
            dst[1] = (uint8_t)(value >> 8);
            dst += dstStride;
        }
        break;
    case 3:
        for (int32_t i = 0; i < count; ++i)
        {
            uint32_t value = *(const uint32_t*)src;
            dst[0] = (uint8_t)value;
            src += srcStride;
            dst[1] = (uint8_t)(value >> 8);
            dst[2] = (uint8_t)(value >> 16);
            dst += dstStride;
        }
        break;
    case 4:
        for (int32_t i = 0; i < count; ++i)
        {
            uint32_t value = *(const uint32_t*)src;
            src += srcStride;
            dst[0] = (uint8_t)value;
            dst[1] = (uint8_t)(value >> 8);
            dst[2] = (uint8_t)(value >> 16);
            dst[3] = (uint8_t)(value >> 24);
            dst += dstStride;
        }
        break;
    default:
    {
        int32_t dwords = bytes >> 2;
        int32_t remainder = bytes & 3;
        for (int32_t i = 0; i < count; ++i)
        {
            uint8_t* s = src;
            uint8_t* d = dst;
            for (int32_t j = 0; j < dwords; ++j)
            {
                uint32_t value = *(const uint32_t*)s;
                d += 4;
                s += 4;
                d[-4] = (uint8_t)value;
                d[-3] = (uint8_t)(value >> 8);
                d[-2] = (uint8_t)(value >> 16);
                d[-1] = (uint8_t)(value >> 24);
            }
            switch (remainder)
            {
            case 1:
            {
                uint32_t value = *s;
                *d = (uint8_t)value;
                break;
            }
            case 2:
            {
                uint32_t value = *(const uint32_t*)s;
                d[0] = (uint8_t)value;
                d[1] = (uint8_t)(value >> 8);
                break;
            }
            case 3:
            {
                uint32_t value = *(const uint32_t*)s;
                d[0] = (uint8_t)value;
                d[1] = (uint8_t)(value >> 8);
                d[2] = (uint8_t)(value >> 16);
                break;
            }
            }
        }
        break;
    }
    }
}
}   // namespace f4m_1420034c0

// @f4 0x1420036b0
namespace f4m_1420036b0 {
struct hkMeshVertexBufferBuffer
{
    char* m_start;
    int m_stride;
    unsigned char m_element;
    unsigned char m_numElements;
    char pad[10];
};

// src: PC_PDB_2019 0x1420036b0
void hkMeshVertexBufferUtil_convertUint8DwordToInt16(const hkMeshVertexBufferBuffer& srcBuffer, const hkMeshVertexBufferBuffer& dstBuffer, int numVertices)
{
    if (srcBuffer.m_numElements == 4 && dstBuffer.m_numElements == 4 && srcBuffer.m_element == 7 && dstBuffer.m_element == 3)
    {
        const char* src = srcBuffer.m_start;
        int srcStride = srcBuffer.m_stride;
        short* dst = (short*)dstBuffer.m_start;
        int dstStride = dstBuffer.m_stride / sizeof(short);
        for (int i = 0; i < numVertices; i++)
        {
            unsigned int v = *(const unsigned int*)src;
            dst[0] = (unsigned char)(v);
            dst[1] = (unsigned char)(v >> 8);
            dst[2] = (unsigned char)(v >> 16);
            dst[3] = (unsigned char)(v >> 24);
            src += srcStride;
            dst += dstStride;
        }
    }
}
}   // namespace f4m_1420036b0

// @f4 0x142003730
namespace f4m_142003730 {
struct VertexBuf_142003730 {
    void* pData;           // +0x00
    int Stride;            // +0x08
    unsigned char Format;  // +0x0C
    unsigned char Count;   // +0x0D
};

void ConvertVertex_142003730(const VertexBuf_142003730* src, VertexBuf_142003730* dst, int count) {
    if (src->Count == 4 && dst->Count == 4 && src->Format == 3 &&
        (dst->Format == 7 || dst->Format == 8)) {
        const short* s = static_cast<const short*>(src->pData);
        unsigned char* d = static_cast<unsigned char*>(dst->pData);
        int dstStride = static_cast<int>(static_cast<unsigned __int64>(dst->Stride) / sizeof(short));
        int srcStride = src->Stride;
        for (int i = 0; i < count; ++i) {
            int r = s[0];
            int g = s[1];
            int b = s[2];
            int a = s[3];
            unsigned int v = ((b & 0xFF) << 16) | ((g & 0xFF) << 8) | (r & 0xFF) | ((a & 0xFF) << 24);
            *reinterpret_cast<unsigned int*>(d) = v;
            s += srcStride;
            d += dstStride;
        }
    }
}
}   // namespace f4m_142003730

// @f4 0x1420037d0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1420037d0 {
// FUN_1420037d0: hkMeshVertexBufferUtil_convertUint8DwordToArgb32  // src: Havok 2014.1.0 SDK, hkGeometryUtilities.lib
// (hkMeshVertexBufferUtil.obj; its symbol and variable records). File-static in the original unit; the shared map does
// not name it, so it goes under its placeholder with external linkage.
// Written after the Havok 2014.1.0 SDK (Common/GeometryUtilities/Mesh/hkMeshVertexBuffer.h).
// Copies four-byte TYPE_UINT8_DWORD elements into TYPE_ARGB32 elements, vertex by vertex.
#define HK_DISABLE_MATH_CONSTRUCTORS   // this unit's own setting; the shared header asks such a unit to define it first

// src: Havok 2014.1.0 SDK, Common/GeometryUtilities/Mesh/hkMeshVertexBuffer.h (the members this file uses); private
// stand-ins until include/ has the types
struct hkVertexFormat
{
	enum ComponentType
	{
		TYPE_NONE = 0,
		TYPE_INT8,
		TYPE_UINT8,
		TYPE_INT16,
		TYPE_UINT16,
		TYPE_INT32,
		TYPE_UINT32,
		TYPE_UINT8_DWORD,
		TYPE_ARGB32,
		TYPE_FLOAT16,
		TYPE_FLOAT32,
		TYPE_VECTOR4,
		TYPE_LAST
	};

	struct Element
	{
		hkEnum<ComponentType, hkUint8> m_dataType;
		hkUint8 m_numValues;
		hkUint8 unknown002[6];
	};
};

class hkMeshVertexBuffer
{
public:
	struct LockedVertices
	{
		struct Buffer
		{
			void* m_start;
			int m_stride;
			struct hkVertexFormat::Element m_element;
		};
	};
};

// src: Havok 2014.1.0 SDK, hkGeometryUtilities.lib (hkMeshVertexBufferUtil.obj): hkMeshVertexBufferUtil.cpp is not
// shipped; the body follows its debug build (statement order, calls and variable names)
void FUN_1420037d0( const hkMeshVertexBuffer::LockedVertices::Buffer& srcBuffer, const hkMeshVertexBuffer::LockedVertices::Buffer& dstBuffer, int numVertices )
{
	const hkVertexFormat::Element& srcElement = srcBuffer.m_element;
	const hkVertexFormat::Element& dstElement = dstBuffer.m_element;

	if ( srcElement.m_numValues != dstElement.m_numValues || srcElement.m_dataType != hkVertexFormat::TYPE_UINT8_DWORD || dstElement.m_dataType != hkVertexFormat::TYPE_ARGB32 )
	{
		return;
	}

	hkUint8* dstV = (hkUint8*)dstBuffer.m_start;
	const hkUint8* srcV = (const hkUint8*)srcBuffer.m_start;
	int srcStride = srcBuffer.m_stride;
	int dstStride = dstBuffer.m_stride;

	switch ( srcElement.m_numValues )
	{
		case 4:
		{
			for ( int i = 0; i < numVertices; i++ )
			{
				dstV[0] = srcV[0];
				dstV[1] = srcV[1];
				dstV[2] = srcV[2];
				dstV[3] = srcV[3];

				srcV += srcStride;
				dstV += dstStride;
			}
			break;
		}
	}
}
}   // namespace f4m_1420037d0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x142003840
namespace f4m_142003840 {
// hkMeshVertexBufferUtil_convertArgb32ToToFloat32
struct Buffer_142003840
{
    void* m_start;            // +0x00
    int m_stride;             // +0x08
    unsigned char m_type;     // +0x0c
    unsigned char m_usage;    // +0x0d
};

extern const __m128 DAT_143828610; // 1/255 in every lane

void hkMeshVertexBufferUtil_convertArgb32ToToFloat32(const Buffer_142003840& src, const Buffer_142003840& dst, int numVertices)
{
    if ((src.m_usage == 1 || dst.m_usage == 4) && src.m_type == 8 && dst.m_type == 10)
    {
        const unsigned int* s = (const unsigned int*)src.m_start;
        int srcStride = int((unsigned __int64)(__int64)src.m_stride / sizeof(unsigned int));
        float* d = (float*)dst.m_start;
        int dstStride = int((unsigned __int64)(__int64)dst.m_stride / sizeof(float));
        for (int i = 0; i < numVertices; i++)
        {
            unsigned int v = *s;
            s += srcStride;
            __m128i iv = _mm_setr_epi32((unsigned char)v, (unsigned char)(v >> 8), (unsigned char)(v >> 16), v >> 24);
            _mm_storeu_ps(d, _mm_mul_ps(_mm_cvtepi32_ps(iv), DAT_143828610));
            d += dstStride;
        }
    }
}
}   // namespace f4m_142003840

// @f4 0x142003920
namespace f4m_142003920 {
// src: PDB 1.10.155
struct hkVertexFormatElement
{
    uint8_t m_dataType;
    uint8_t m_numValues;
    uint8_t m_flags;
};

// src: PDB 1.10.155
struct hkLockedVertexBuffer
{
    void* m_start;
    int m_stride;
    hkVertexFormatElement m_element;
};

// src: PC_PDB_2019 0x142003920
void hkMeshVertexBufferUtil_convertUint8DwordToFloat32(const hkLockedVertexBuffer* srcBuffer,
                                                       const hkLockedVertexBuffer* dstBuffer,
                                                       unsigned int numVertices)
{
    const unsigned char numValues = srcBuffer->m_element.m_numValues;
    if (numValues == dstBuffer->m_element.m_numValues
        && srcBuffer->m_element.m_dataType == 7
        && dstBuffer->m_element.m_dataType == 10)
    {
        float* dst = (float*)dstBuffer->m_start;
        const uint8_t* src = (const uint8_t*)srcBuffer->m_start;
        const int dstStride = (int)((unsigned __int64)dstBuffer->m_stride >> 2);

        if (numValues == 4 && (int)numVertices > 0)
        {
            const __int64 srcStride = srcBuffer->m_stride;
            __int64 count = numVertices;

            do
            {
                hkIntVector ints;
                ints.set(src[0], src[1], src[2], src[3]);
                hkVector4f v;
                ints.convertS32ToF32(v);
                _mm_storeu_ps(dst, v.m_quad);
                src += srcStride;
                dst += dstStride;
            } while (--count);
        }
    }
}
}   // namespace f4m_142003920

// @f4 0x1420039e0
namespace f4m_1420039e0 {
namespace hkMeshVertexBuffer {

struct LockedElement {
    uint8_t* m_buffer;
    int m_stride;
    uint8_t m_dataType;
    uint8_t m_numValues;
};

}  // namespace hkMeshVertexBuffer

// src: PC_PDB_2019 0x1420039e0
void hkMeshVertexBufferUtil_convertUint8ToUint8Dword(
    const hkMeshVertexBuffer::LockedElement& srcBuffer,
    const hkMeshVertexBuffer::LockedElement& dstBuffer,
    int numVertices) {
    if (srcBuffer.m_numValues != dstBuffer.m_numValues) {
        return;
    }
    if (srcBuffer.m_dataType != 2) {
        return;
    }
    if (dstBuffer.m_dataType != 7 && dstBuffer.m_dataType != 8) {
        return;
    }

    const uint8_t* src = srcBuffer.m_buffer;
    uint8_t* dst = dstBuffer.m_buffer;
    const int srcStride = srcBuffer.m_stride;
    const int dstStride = dstBuffer.m_stride;
    const int numValues = srcBuffer.m_numValues;

    switch (numValues) {
        case 1: {
            for (int i = 0; i < numVertices; ++i) {
                *reinterpret_cast<uint32_t*>(dst) = src[0];
                src += srcStride;
                dst += dstStride;
            }
            break;
        }
        case 2: {
            for (int i = 0; i < numVertices; ++i) {
                uint32_t val = (static_cast<uint32_t>(src[1]) << 8) | src[0];
                *reinterpret_cast<uint32_t*>(dst) = val;
                src += srcStride;
                dst += dstStride;
            }
            break;
        }
        case 3: {
            for (int i = 0; i < numVertices; ++i) {
                uint32_t val = (((static_cast<uint32_t>(src[2]) << 8) | src[1]) << 8) | src[0];
                *reinterpret_cast<uint32_t*>(dst) = val;
                src += srcStride;
                dst += dstStride;
            }
            break;
        }
        case 4: {
            for (int i = 0; i < numVertices; ++i) {
                uint32_t val = (((((static_cast<uint32_t>(src[3]) << 8) | src[2]) << 8) | src[1]) << 8) | src[0];
                *reinterpret_cast<uint32_t*>(dst) = val;
                src += srcStride;
                dst += dstStride;
            }
            break;
        }
        default: {
            const int numDwords = static_cast<uint32_t>(numValues) >> 2;
            const int rem = numValues & 3;
            for (int i = 0; i < numVertices; ++i) {
                const uint8_t* s = src;
                uint32_t* d = reinterpret_cast<uint32_t*>(dst);
                for (int j = 0; j < numDwords; ++j) {
                    *d = (((((static_cast<uint32_t>(s[3]) << 8) | s[2]) << 8) | s[1]) << 8) | s[0];
                    s += 4;
                    ++d;
                }
                switch (rem) {
                    case 1:
                        *d = s[0];
                        break;
                    case 2:
                        *d = (static_cast<uint32_t>(s[1]) << 8) | s[0];
                        break;
                    case 3:
                        *d = (((static_cast<uint32_t>(s[2]) << 8) | s[1]) << 8) | s[0];
                        break;
                    default:
                        break;
                }
            }
            break;
        }
    }
}
}   // namespace f4m_1420039e0

// @f4 0x142003c10
namespace f4m_142003c10 {
// src: Element type from the vertex format symbols, with fields inferred from the buffer layout.
struct hkVertexFormat
{
    enum ComponentUsage
    {
        USAGE_BLEND_WEIGHTS = 7,
        USAGE_BLEND_WEIGHTS_LAST_IMPLIED = 8
    };

    struct Element
    {
        hkUint8 m_dataType;
        hkUint8 m_numValues;
        hkEnum<ComponentUsage, hkUint8> m_usage;
        hkUint8 m_subUsage;
    };
};

// src: Locked vertex buffer type from the vertex buffer utility symbols.
class hkMeshVertexBuffer
{
public:
    struct LockedVertices
    {
        struct Buffer
        {
            void* m_start;
            int m_stride;
            hkVertexFormat::Element m_element;
        };
    };
};

// src: PC_PDB_2019 0x142003c10
void hkMeshVertexBufferUtil_convertUint8ToFloat32(const hkMeshVertexBuffer::LockedVertices::Buffer& srcBuffer,
                                                const hkMeshVertexBuffer::LockedVertices::Buffer& dstBuffer,
                                                int numVertices)
{
    const hkUint8 srcCount = srcBuffer.m_element.m_numValues;
    const hkUint8 dstCount = dstBuffer.m_element.m_numValues;
    const int srcStride = srcBuffer.m_stride;
    const int dstStride = dstBuffer.m_stride;
    const hkUint8* src = static_cast<const hkUint8*>(srcBuffer.m_start);
    hkUint8* dst = static_cast<hkUint8*>(dstBuffer.m_start);

    if (srcCount == dstCount)
    {
        const int numValues = srcCount;
        for (int vertex = 0; vertex < numVertices; ++vertex)
        {
            float* values = reinterpret_cast<float*>(dst);
            for (int component = 0; component < numValues; ++component)
            {
                const hkSimdFloat32 value = hkSimdFloat32::fromUint8(src[component]);
                const hkSimdFloat32 inv255 = hkSimdFloat32::getConstant<HK_QUADREAL_INV_255>();
                (value * inv255).store<1>(&values[component]);
            }
            dst += dstStride;
            src += srcStride;
        }
    }
    else if (srcBuffer.m_element.m_usage == hkVertexFormat::USAGE_BLEND_WEIGHTS &&
             dstBuffer.m_element.m_usage == hkVertexFormat::USAGE_BLEND_WEIGHTS_LAST_IMPLIED)
    {
        if (srcCount != dstCount - 1)
            return;

        const int numValues = dstCount;
        for (int vertex = 0; vertex < numVertices; ++vertex)
        {
            float* values = reinterpret_cast<float*>(dst);
            for (int component = 0; component < numValues; ++component)
            {
                const hkSimdFloat32 value = hkSimdFloat32::fromUint8(src[component]);
                const hkSimdFloat32 inv255 = hkSimdFloat32::getConstant<HK_QUADREAL_INV_255>();
                (value * inv255).store<1>(&values[component]);
            }
            dst += dstStride;
            src += srcStride;
        }
    }
    else if (srcBuffer.m_element.m_usage == hkVertexFormat::USAGE_BLEND_WEIGHTS_LAST_IMPLIED ||
             dstBuffer.m_element.m_usage == hkVertexFormat::USAGE_BLEND_WEIGHTS)
    {
        if (dstCount != srcCount - 1)
            return;

        const int numValues = dstCount;
        for (int vertex = 0; vertex < numVertices; ++vertex)
        {
            float* values = reinterpret_cast<float*>(dst);
            hkSimdFloat32 sum;
            sum.setZero();
            for (int component = 0; component < numValues; ++component)
            {
                const hkSimdFloat32 value = hkSimdFloat32::fromUint8(src[component]);
                sum.add(value);
                const hkSimdFloat32 inv255 = hkSimdFloat32::getConstant<HK_QUADREAL_INV_255>();
                (value * inv255).store<1>(&values[component]);
            }
            const hkSimdFloat32 fullWeight = hkSimdFloat32::getConstant<HK_QUADREAL_255>();
            const hkSimdFloat32 inv255 = hkSimdFloat32::getConstant<HK_QUADREAL_INV_255>();
            ((fullWeight - sum) * inv255).store<1>(&values[numValues]);
            dst += dstStride;
            src += srcStride;
        }
    }
}
}   // namespace f4m_142003c10

// @f4 0x142003de0
namespace f4m_142003de0 {
typedef struct {
    uint8_t m_dataType;
    uint8_t m_numValues;
} hkVertexFormat_Element;

typedef struct {
    void* m_start;
    int m_stride;
    hkVertexFormat_Element m_element;
} Buffer;

// src: PC_PDB_2019 0x142003de0
void hkMeshVertexBufferUtil_convertUint8ToInt16(
    const Buffer& srcBuffer,
    const Buffer& dstBuffer,
    int numVertices)
{
    int dstStride = dstBuffer.m_stride;
    const uint8_t* src = (const uint8_t*)srcBuffer.m_start;
    int16_t* dst = (int16_t*)dstBuffer.m_start;

    if (srcBuffer.m_element.m_numValues != dstBuffer.m_element.m_numValues) {
        return;
    }

    int numValues = srcBuffer.m_element.m_numValues;

    if (numVertices <= 0) {
        return;
    }

    int srcStride = srcBuffer.m_stride;

    for (int v = 0; v < numVertices; ++v) {
        for (int i = 0; i < numValues; ++i) {
            dst[i] = src[i];
        }
        dst = (int16_t*)((char*)dst + dstStride);
        src = (const uint8_t*)((const char*)src + srcStride);
    }
}
}   // namespace f4m_142003de0

// @f4 0x142003e50
namespace f4m_142003e50 {
struct StringRow_142003e50
{
    uint8_t* data;      
    int32_t stride;     
    uint8_t unk0c;      
    uint8_t count;      
};

void FUN_142003e50(StringRow_142003e50* source, StringRow_142003e50* dest, int32_t rowCount)
{
    int sourceCount = source->count;
    int32_t sourceStride = source->stride;
    uint8_t* sourceData = source->data;
    int destCount = dest->count;
    int32_t destStride = dest->stride;
    uint16_t* destData = (uint16_t*)dest->data;

    if (sourceCount > destCount)
        return;

    int64_t n = (uint32_t)sourceCount;
    int64_t m = (uint32_t)destCount;

    if (rowCount <= 0)
        return;

    uint64_t row = (uint32_t)rowCount;
    do
    {
        int64_t i = 0;
        while (i < n)
        {
            destData[i] = sourceData[i];
            ++i;
        }

        int64_t j = n;
        while (j < m)
        {
            destData[j] = sourceData[n - 1];
            ++j;
        }

        destData = (uint16_t*)((uint8_t*)destData + destStride);
        sourceData += sourceStride;
    } while (--row != 0);
}
}   // namespace f4m_142003e50
