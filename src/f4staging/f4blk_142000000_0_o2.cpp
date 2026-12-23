// src/f4staging/f4blk_142000000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>

// @f4 0x142000110
namespace f4m_142000110 {
extern __m128 DAT_143828470;
extern __m128 DAT_143828480;
extern __m128 DAT_143828610;

struct hkVertexFormat {
    enum DataType {
        TYPE_NONE = 0,
        TYPE_ARGB32 = 8,
        TYPE_FLOAT32 = 10
    };
    struct Element {
        hkEnum<DataType, hkUint8> m_dataType;
        uint8_t m_numValues;
        uint8_t m_usage;
        uint8_t m_subUsage;
        uint8_t m_flags;
        uint8_t m_hint;
        uint8_t m_shared;
        uint8_t m_unused;
    };
};

class hkMeshVertexBuffer {
public:
    struct LockedVertices {
        struct Buffer {
            void* m_start;
            int m_stride;
            hkVertexFormat::Element m_element;
        };
    };
};

class hkMeshVertexBufferUtil {
public:
    static void stridedCopy(const void* src, int srcStride, void* dst, int dstStride, int elemSize, int numElems);
    static hkResult getElementVectorArray(const hkMeshVertexBuffer::LockedVertices::Buffer& buffer, float* out, int numVertices);
};

// src: PC_PDB_2019 0x142000110
hkResult hkMeshVertexBufferUtil::getElementVectorArray(const hkMeshVertexBuffer::LockedVertices::Buffer& buffer, float* out, int numVertices) {
    switch (buffer.m_element.m_dataType) {
        case hkVertexFormat::TYPE_FLOAT32: {
            const int numValues = buffer.m_element.m_numValues;
            if (numValues < 4) {
                hkVector4f fill;
                fill.m_quad = DAT_143828470;
                hkVector4f* dst = reinterpret_cast<hkVector4f*>(out);
                for (int i = numVertices - 1; i >= 0; --i) {
                    *dst++ = fill;
                }
            }
            int count = numValues;
            if (count > 4) {
                count = 4;
            }
            stridedCopy(buffer.m_start, buffer.m_stride, out, 16, count * 4, numVertices);
            break;
        }
        case hkVertexFormat::TYPE_ARGB32: {
            const uint8_t* src = static_cast<const uint8_t*>(buffer.m_start);
            if (numVertices > 0) {
                const int stride = buffer.m_stride;
                float* dst = out;
                for (int i = 0; i < numVertices; ++i) {
                    const uint32_t packed = *reinterpret_cast<const uint32_t*>(src);
                    src += stride;
                    const int b0 = static_cast<int>(packed & 0xff);
                    const int b1 = static_cast<int>((packed >> 8) & 0xff);
                    const int b2 = static_cast<int>((packed >> 16) & 0xff);
                    const int b3 = static_cast<int>(packed >> 24);
                    const __m128i v = _mm_setr_epi32(b0, b1, b2, b3);
                    const __m128 f = _mm_mul_ps(_mm_cvtepi32_ps(v), DAT_143828610);
                    _mm_storeu_ps(dst, f);
                    dst += 4;
                }
            }
            break;
        }
        default:
            return HK_FAILURE;
    }

    if (buffer.m_element.m_usage == 8) {
        for (int i = numVertices - 1; i >= 0; --i) {
            hkVector4f v;
            v.load<3>(out + (i << 2));
            hkSimdFloat32 sum = v.horizontalAdd<3>();
            hkSimdFloat32 one;
            one.m_real = DAT_143828480;
            hkSimdFloat32 w;
            w.setSub(one, sum);
            hkSimdFloat32 zero;
            zero.setZero();
            w.setMax(w, zero);
            v.setComponent<3>(w);
            v.store<4, HK_IO_NATIVE_ALIGNED>(out + (i << 2));
        }
    }

    return HK_SUCCESS;
}
}   // namespace f4m_142000110

// @f4 0x1420002c0
namespace f4m_1420002c0 {
struct hkVertexFormat
{
    enum ComponentType
    {
        TYPE_UINT8 = 2,
        TYPE_ARGB32 = 8,
        TYPE_FLOAT32 = 10
    };

    enum ComponentUsage
    {
        USAGE_COLOR = 3
    };

    struct Element
    {
        hkEnum<ComponentType, hkUint8> m_dataType;
        hkUint8 m_numValues;
        hkEnum<ComponentUsage, hkUint8> m_usage;
        hkUint8 m_formatDetails[5];
    };
};

class hkMeshVertexBuffer
{
public:
    struct LockedVertices
    {
        struct Buffer
        {
            const hkUint8* m_start;
            int m_stride;
            hkVertexFormat::Element m_element;
        };
    };
};

class hkMeshVertexBufferUtil
{
public:
    static hkResult getIndexedElementVectorArray(const hkMeshVertexBuffer::LockedVertices::Buffer& buffer,
                                                 const int* vertexIndices, float* vectors, int numVertices);
};

extern const hkVector4f DAT_143828610;

// src: PC_PDB_2019 0x1420002c0
hkResult hkMeshVertexBufferUtil::getIndexedElementVectorArray(
    const hkMeshVertexBuffer::LockedVertices::Buffer& buffer, const int* vertexIndices, float* vectors, int numVertices)
{
    hkVertexFormat::Element element = buffer.m_element;
    if (element.m_usage == hkVertexFormat::USAGE_COLOR && element.m_numValues == 4 &&
        element.m_dataType == hkVertexFormat::TYPE_UINT8)
    {
        element.m_dataType = hkVertexFormat::TYPE_ARGB32;
    }

    switch (element.m_dataType)
    {
        case hkVertexFormat::TYPE_FLOAT32:
        {
            const int numComponents = hkMath::min2(4, int(element.m_numValues));
            switch (numComponents)
            {
                case 1:
                    for (int i = 0; i < numVertices; ++i)
                    {
                        const float* src = reinterpret_cast<const float*>(
                            buffer.m_start + hkLong(vertexIndices[i]) * buffer.m_stride);
                        vectors[4 * i] = src[0];
                        vectors[4 * i + 1] = 0.0f;
                        vectors[4 * i + 2] = 0.0f;
                        vectors[4 * i + 3] = 0.0f;
                    }
                    break;
                case 2:
                    for (int i = 0; i < numVertices; ++i)
                    {
                        const float* src = reinterpret_cast<const float*>(
                            buffer.m_start + vertexIndices[i] * buffer.m_stride);
                        vectors[4 * i] = src[0];
                        vectors[4 * i + 1] = src[1];
                        vectors[4 * i + 2] = 0.0f;
                        vectors[4 * i + 3] = 0.0f;
                    }
                    break;
                case 3:
                    for (int i = 0; i < numVertices; ++i)
                    {
                        const float* src = reinterpret_cast<const float*>(
                            buffer.m_start + vertexIndices[i] * buffer.m_stride);
                        vectors[4 * i] = src[0];
                        vectors[4 * i + 1] = src[1];
                        vectors[4 * i + 2] = src[2];
                        vectors[4 * i + 3] = 0.0f;
                    }
                    break;
                case 4:
                    for (int i = 0; i < numVertices; ++i)
                    {
                        const float* src = reinterpret_cast<const float*>(
                            buffer.m_start + vertexIndices[i] * buffer.m_stride);
                        vectors[4 * i] = src[0];
                        vectors[4 * i + 1] = src[1];
                        vectors[4 * i + 2] = src[2];
                        vectors[4 * i + 3] = src[3];
                    }
                    break;
            }
            break;
        }
        case hkVertexFormat::TYPE_ARGB32:
            for (int i = 0; i < numVertices; ++i)
            {
                const int rgba = *reinterpret_cast<const int*>(
                    buffer.m_start + hkLong(vertexIndices[i]) * buffer.m_stride);
                hkIntVector channels;
                channels.set(hkUint8(rgba), hkUint8(rgba >> 8), hkUint8(rgba >> 16), hkUint8(rgba >> 24));
                hkVector4f color;
                channels.convertS32ToF32(color);
                color.mul(DAT_143828610);
                color.store<4, HK_IO_BYTE_ALIGNED>(vectors + i * 4);
            }
            break;
        default:
            return HK_FAILURE;
    }
    return HK_SUCCESS;
}
}   // namespace f4m_1420002c0

// @f4 0x142000820
namespace f4m_142000820 {
extern void FUN_142000110(uint64_t, uint64_t, uint64_t, uint32_t);

uint64_t FUN_142000820(uint64_t argument1,int64_t argument2,int argument3,uint64_t argument4)
{
  FUN_142000110((uint64_t)(argument1), (uint64_t)(argument2 + (int64_t)argument3 * 0x18), (uint64_t)(argument4), (uint32_t)(*(uint32_t *)(argument2 + 0x304)))
  ;
  return argument1;
}
}   // namespace f4m_142000820

// @f4 0x142000860
namespace f4m_142000860 {
// Havok 2014.1: hkMeshVertexBuffer.h
struct hkVertexFormat
{
	enum { MAX_ELEMENTS = 32 };

	struct Element
	{
		hkUint8 m_dataType;
		hkUint8 m_numValues;
		hkUint8 m_usage;
		hkUint8 m_subUsage;
		hkUint8 m_flags;
		hkUint8 m_pad[3];
	};

	struct Element m_elements[hkVertexFormat::MAX_ELEMENTS];
	int m_numElements;
};

class hkMeshVertexBuffer : public hkReferencedObject
{
	public:
		struct LockedVertices
		{
			struct Buffer
			{
				void* m_start;
				int   m_stride;
				struct hkVertexFormat::Element m_element;
			};

			struct Buffer m_buffers[ hkVertexFormat::MAX_ELEMENTS ];
			int m_numBuffers;
			int m_numVertices;
			hkBool m_isInterleaved;
		};
};

// Havok 2014.1: hkBitField.h (hkBitFieldBase< hkBitFieldStorage< hkArray<hkUint32> > >)
class hkBitField
{
	public:
		__forceinline int getSize() const { return m_storage.m_numBits; }

		__forceinline int get(int index) const
		{
			const int wordIdx = (index >> 5);
			return ((m_storage.m_words[wordIdx] >> (index & 31)) & 1);
		}

	protected:
		struct Storage
		{
			hkArray<hkUint32> m_words;
			int m_numBits;
		};
		Storage m_storage;
};

// Havok 2014.1: hkMeshVertexBufferUtil.h
class hkMeshVertexBufferUtil
{
	public:
		typedef hkMeshVertexBuffer::LockedVertices LockedVertices;
		typedef hkMeshVertexBuffer::LockedVertices::Buffer Buffer;

		static hkResult __cdecl getElementVectorArray(const Buffer& buffer, hkFloat32* out, int numVertices);
		static hkResult __cdecl getElementVectorArray(const LockedVertices& lockedVertices, int bufferIndex, const hkBitField& verticesToRetrieve, hkFloat32* dst);
};

// src: PC_PDB_2019 0x142000860
hkResult __cdecl hkMeshVertexBufferUtil::getElementVectorArray(const LockedVertices& lockedVertices, int bufferIndex, const hkBitField& verticesToRetrieve, hkFloat32* dst)
{
	Buffer buffer = lockedVertices.m_buffers[bufferIndex];
	hkUint8* start = (hkUint8*)buffer.m_start;

	int numSet = 0;
	for (int i = 0; i < verticesToRetrieve.getSize(); i++)
	{
		if (verticesToRetrieve.get(i))
		{
			buffer.m_start = start + buffer.m_stride * i;
			if (getElementVectorArray(buffer, dst + (numSet << 2), 1) != HK_SUCCESS)
			{
				return HK_FAILURE;
			}
			numSet++;
		}
	}
	return HK_SUCCESS;
}
}   // namespace f4m_142000860

// @f4 0x142000950
namespace f4m_142000950 {
void FUN_142001860(void*, int, int, int);
void FUN_1420016a0(void const*, int, void*, int, int, int);

extern __m128 DAT_143828520;
extern __m128 DAT_142c67d70;

__int64 FUN_142000950(__int64 obj, __int64 obj2, __int64 obj3, int value)
{
    unsigned int value2 = *(unsigned char*)((char*)obj2 + 0xc);
    __int64 cursor = obj3;
    if (value2 != 8) {
        if (value2 != 10) {
            *(int*)obj = 1;
            return obj;
        }
        unsigned int value3 = *(unsigned char*)((char*)obj2 + 0xd);
        unsigned int value4 = value3 << 2;
        if ((int)value3 > 4) {
            FUN_142001860((void*)(*(__int64*)obj2 + 16), *(int*)((char*)obj2 + 8), (int)(value4 + -16), value);
        }
        FUN_1420016a0((void const*)cursor, 16, (void*)*(__int64*)obj2, *(int*)((char*)obj2 + 8), (int)value4, value);
    } else {
        __int64 ptr = *(__int64*)obj2;
        __m128 scale = DAT_143828520;
        __m128 zero = _mm_setzero_ps();
        if (value > 0) {
            __int64 stride = *(int*)((char*)obj2 + 8);
            __int64 count = (unsigned int)value;
            do {
                __m128 v = _mm_mul_ps(_mm_loadu_ps((float*)cursor), scale);
                cursor += 16;
                __m128 mask = _mm_cmplt_ps(v, scale);
                __m128 clamped = _mm_or_ps(_mm_and_ps(mask, v), _mm_andnot_ps(mask, scale));
                __m128 m = _mm_max_ps(zero, clamped);
                __m128i r = _mm_xor_si128(
                    _mm_castps_si128(_mm_cmple_ps(DAT_142c67d70, m)),
                    _mm_cvttps_epi32(m));
                *(int*)ptr = ((((((unsigned int)_mm_cvtsi128_si32(_mm_shuffle_epi32(r, 255)) << 8) | (unsigned int)_mm_cvtsi128_si32(_mm_shuffle_epi32(r, 170))) << 8) | (unsigned int)_mm_cvtsi128_si32(_mm_shuffle_epi32(r, 85))) << 8) | (unsigned int)_mm_cvtsi128_si32(r);
                ptr += stride;
                --count;
            } while (count != 0);
        }
    }
    *(int*)obj = 0;
    return obj;
}
}   // namespace f4m_142000950

// @f4 0x142000aa0
namespace f4m_142000aa0 {
extern void FUN_142000950(uint64_t, uint64_t, uint64_t, uint32_t);

uint64_t FUN_142000aa0(uint64_t argument1,int64_t argument2,int argument3,uint64_t argument4)
{
  FUN_142000950((uint64_t)(argument1), (uint64_t)(argument2 + (int64_t)argument3 * 0x18), (uint64_t)(argument4), (uint32_t)(*(uint32_t *)(argument2 + 0x304)))
  ;
  return argument1;
}
}   // namespace f4m_142000aa0

// @f4 0x142000ae0
namespace f4m_142000ae0 {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult() {}
    hkResult(hkResultEnum e) : m_enum(e) {}

    hkResultEnum m_enum;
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
            uint64_t m_element;
        };

        Buffer m_buffers[32];
        int m_numBuffers;
        int m_numVertices;
        bool m_isInterleaved;
    };
};

class hkMeshVertexBufferUtil
{
public:
    static hkResult setElementVectorArray(const hkMeshVertexBuffer::LockedVertices::Buffer& buffer, const float* src, int numVertices);
    static hkResult setElementVectorArray(const hkMeshVertexBuffer::LockedVertices& srcLockedVertices, int bufferIndex, int dstStartVertex, const float* src, int numVertices);
};

// src: PC_PDB_2019 0x142000ae0
hkResult hkMeshVertexBufferUtil::setElementVectorArray(const hkMeshVertexBuffer::LockedVertices& srcLockedVertices, int bufferIndex, int dstStartVertex, const float* src, int numVertices)
{
    // Point a copy of the buffer description at the first destination vertex.
    hkMeshVertexBuffer::LockedVertices::Buffer buffer = srcLockedVertices.m_buffers[bufferIndex];
    buffer.m_start = static_cast<char*>(buffer.m_start) + buffer.m_stride * dstStartVertex;
    return setElementVectorArray(buffer, src, numVertices);
}
}   // namespace f4m_142000ae0

// @f4 0x142000b40
namespace f4m_142000b40 {
struct hkVertexFormat
{
    enum ComponentType
    {
        TYPE_NONE,
        TYPE_INT8,
        TYPE_UINT8,
        TYPE_INT16,
        TYPE_UINT16,
        TYPE_INT32,
        TYPE_UINT32,
        TYPE_UINT8_DWORD,
        TYPE_ARGB32,
        TYPE_FLOAT16,
        TYPE_FLOAT32
    };

    enum ComponentUsage : hkUint8;
    enum HintFlags : hkUint8;

    struct Element
    {
        hkEnum<ComponentType, hkUint8> m_dataType;
        hkUint8 m_numValues;
        hkEnum<ComponentUsage, hkUint8> m_usage;
        hkUint8 m_subUsage;
        hkFlags<HintFlags, hkUint8> m_flags;
        hkUint8 m_padding[3];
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

        Buffer m_buffers[32];
        int m_numBuffers;
        int m_numVertices;
        hkBool m_isInterleaved;
    };
};

class hkMeshVertexBufferUtil
{
public:
    static hkResult getElementIntArray(const hkMeshVertexBuffer::LockedVertices& lockedVertices, int elementIndex,
                                       int* dst);
};

template <typename T>
static inline void copyElementInts(int numVertices, int numValues, const void* src, int stride, int* dst)
{
    for (int vertex = 0; vertex < numVertices; ++vertex) {
        const T* values = static_cast<const T*>(src);
        for (int component = 0; component < numValues; ++component) {
            *dst++ = static_cast<int>(values[component]);
        }
        src = hkAddByteOffsetConst(src, stride);
    }
}

// src: PC_PDB_2019 0x142000b40
hkResult hkMeshVertexBufferUtil::getElementIntArray(const hkMeshVertexBuffer::LockedVertices& lockedVertices,
                                                  int elementIndex, int* dst)
{
    const int numVertices = lockedVertices.m_numVertices;
    const hkMeshVertexBuffer::LockedVertices::Buffer& buffer = lockedVertices.m_buffers[elementIndex];
    const hkVertexFormat::ComponentType type = buffer.m_element.m_dataType;
    const int numValues = buffer.m_element.m_numValues;
    const void* src = buffer.m_start;
    const int stride = buffer.m_stride;

    switch (type) {
    case hkVertexFormat::TYPE_INT8:
        copyElementInts<hkInt8>(numVertices, numValues, src, stride, dst);
        break;
    case hkVertexFormat::TYPE_UINT8:
        copyElementInts<hkUint8>(numVertices, numValues, src, stride, dst);
        break;
    case hkVertexFormat::TYPE_INT16:
        copyElementInts<hkInt16>(numVertices, numValues, src, stride, dst);
        break;
    case hkVertexFormat::TYPE_UINT16:
        copyElementInts<hkUint16>(numVertices, numValues, src, stride, dst);
        break;
    case hkVertexFormat::TYPE_INT32:
        copyElementInts<hkInt32>(numVertices, numValues, src, stride, dst);
        break;
    case hkVertexFormat::TYPE_FLOAT32:
        for (int vertex = 0; vertex < numVertices; ++vertex) {
            const hkFloat32* values = static_cast<const hkFloat32*>(src);
            for (int component = 0; component < numValues; ++component) {
                *dst++ = static_cast<int>(values[component]);
            }
            src = hkAddByteOffsetConst(src, stride);
        }
        break;
    case hkVertexFormat::TYPE_UINT32:
        copyElementInts<hkUint32>(numVertices, numValues, src, stride, dst);
        break;
    case hkVertexFormat::TYPE_UINT8_DWORD:
        for (int vertex = 0; vertex < numVertices; ++vertex) {
            const hkUint32 value = *static_cast<const hkUint32*>(src);
            *dst++ = value & 0xff;
            *dst++ = (value >> 8) & 0xff;
            *dst++ = (value >> 16) & 0xff;
            *dst++ = value >> 24;
            src = hkAddByteOffsetConst(src, stride);
        }
        break;
    case hkVertexFormat::TYPE_ARGB32:
        for (int vertex = 0; vertex < numVertices; ++vertex) {
            const hkUint8* channels = static_cast<const hkUint8*>(src);
            *dst++ = channels[0];
            *dst++ = channels[1];
            *dst++ = channels[2];
            *dst++ = channels[3];
            src = hkAddByteOffsetConst(src, stride);
        }
        break;
    default:
        return HK_FAILURE;
    }
    return HK_SUCCESS;
}
}   // namespace f4m_142000b40

// @f4 0x142000f80
namespace f4m_142000f80 {
struct Element_142000f80
{
    void* ptr;                    
    int32_t multiplier;           
    uint8_t unk0c;                
    uint8_t byteValue;            
    uint16_t unk0e;               
    uint64_t unk10;               
};

struct Object_142000f80
{
    Element_142000f80 elements[32];   
    uint32_t unk300;                  
    uint32_t initialized;             
    uint64_t unk308;                  
};

struct Bitmap_142000f80
{
    uint32_t* bits;               
    uint8_t unk08[8];             
    int32_t count;                
};

struct Status_142000f80
{
    int32_t code;                 
};

Status_142000f80* FUN_142000b40(Status_142000f80* statusOut, Object_142000f80* buffer, int32_t index, int32_t* output);

int32_t* FUN_142000f80(int32_t* result, const Object_142000f80* source, int32_t index,
                       const Bitmap_142000f80* bitmap, int32_t* outputArray)
{
    Object_142000f80 local;
    memcpy(&local, source, sizeof(local));
    local.initialized = 1;

    void* base = source->elements[index].ptr;
    Element_142000f80* element = &local.elements[index];
    int32_t accumulated = 0;

    for (int32_t i = 0; i < bitmap->count; ++i)
    {
        if (((bitmap->bits[i >> 5] >> (i & 0x1f)) & 1) != 0)
        {
            element->ptr = static_cast<char*>(base) + (element->multiplier * i);
            Status_142000f80 statusLocal;
            Status_142000f80* status = FUN_142000b40(&statusLocal, &local, index, &outputArray[accumulated]);
            if (status->code != 0)
            {
                *result = 1;
                return result;
            }
            accumulated += element->byteValue;
        }
    }
    *result = 0;
    return result;
}
}   // namespace f4m_142000f80
