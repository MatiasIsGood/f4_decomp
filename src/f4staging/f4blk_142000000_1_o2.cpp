// src/f4staging/f4blk_142000000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x142001120
namespace f4m_142001120 {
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
        TYPE_FLOAT32,
        TYPE_VECTOR4,
        TYPE_LAST
    };

    enum ComponentUsage : int;
    enum HintFlags : int;

    struct Element
    {
        hkEnum<ComponentType, hkUint8> m_dataType;
        hkUint8 m_numValues;
        hkEnum<ComponentUsage, hkUint8> m_usage;
        hkUint8 m_subUsage;
        hkFlags<HintFlags, hkUint8> m_flags;
        hkUint8 m_pad[3];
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
    static hkResult setElementIntArray(const hkMeshVertexBuffer::LockedVertices& lockedVertices, int bufferIndex,
                                      const int* src);
};

namespace
{
template <typename T>
__forceinline void setComponents(void* dst, int stride, int numVertices, int numValues, const int* src)
{
    for (int vertex = 0; vertex < numVertices; ++vertex)
    {
        T* components = static_cast<T*>(dst);
        for (int component = 0; component < numValues; ++component)
        {
            components[component] = static_cast<T>(*src++);
        }
        dst = hkAddByteOffset(dst, stride);
    }
}
}

// src: PC_PDB_2019 0x142001120
hkResult hkMeshVertexBufferUtil::setElementIntArray(const hkMeshVertexBuffer::LockedVertices& lockedVertices,
                                                   int bufferIndex, const int* src)
{
    const int numVertices = lockedVertices.m_numVertices;
    const hkMeshVertexBuffer::LockedVertices::Buffer& buffer = lockedVertices.m_buffers[bufferIndex];
    const hkVertexFormat::ComponentType dataType = buffer.m_element.m_dataType;
    const int numValues = buffer.m_element.m_numValues;
    void* dst = buffer.m_start;
    const int stride = buffer.m_stride;

    switch (dataType)
    {
        case hkVertexFormat::TYPE_INT8:
            setComponents<hkInt8>(dst, stride, numVertices, numValues, src);
            break;
        case hkVertexFormat::TYPE_UINT8:
            setComponents<hkUint8>(dst, stride, numVertices, numValues, src);
            break;
        case hkVertexFormat::TYPE_INT16:
            setComponents<hkInt16>(dst, stride, numVertices, numValues, src);
            break;
        case hkVertexFormat::TYPE_UINT16:
            setComponents<hkUint16>(dst, stride, numVertices, numValues, src);
            break;
        case hkVertexFormat::TYPE_INT32:
            setComponents<hkInt32>(dst, stride, numVertices, numValues, src);
            break;
        case hkVertexFormat::TYPE_FLOAT32:
            setComponents<hkFloat32>(dst, stride, numVertices, numValues, src);
            break;
        case hkVertexFormat::TYPE_UINT32:
            setComponents<hkUint32>(dst, stride, numVertices, numValues, src);
            break;
        case hkVertexFormat::TYPE_UINT8_DWORD:
            for (int vertex = 0; vertex < numVertices; ++vertex)
            {
                hkUint32 packed = static_cast<hkUint32>(*src++) & 0xff;
                packed = (packed << 8) | (static_cast<hkUint32>(*src++) & 0xff);
                packed = (packed << 8) | (static_cast<hkUint32>(*src++) & 0xff);
                packed = (packed << 8) | (static_cast<hkUint32>(*src++) & 0xff);
                *static_cast<hkUint32*>(dst) = packed;
                dst = hkAddByteOffset(dst, stride);
            }
            break;
        case hkVertexFormat::TYPE_ARGB32:
            for (int vertex = 0; vertex < numVertices; ++vertex)
            {
                hkUint8* components = static_cast<hkUint8*>(dst);
                components[0] = static_cast<hkUint8>(src[0]);
                components[1] = static_cast<hkUint8>(src[1]);
                components[2] = static_cast<hkUint8>(src[2]);
                components[3] = static_cast<hkUint8>(src[3]);
                src += 4;
                dst = hkAddByteOffset(dst, stride);
            }
            break;
        default:
            return HK_FAILURE;
    }
    return HK_SUCCESS;
}
}   // namespace f4m_142001120

// @f4 0x142001590
namespace f4m_142001590 {
struct ArgumentSlot_142001590
{
    int64_t value;       
    int32_t size;        
    uint8_t unk0c[0x0c]; 
};

struct CallFrame_142001590
{
    ArgumentSlot_142001590 slots[32]; 
    uint32_t unk300;                  
    uint32_t finalArg;                
    uint64_t unk308;                  
};

void FUN_142001120(void* object, CallFrame_142001590* frame, int index, uint64_t arg);

void* FUN_142001590(void* object, const CallFrame_142001590* source, int index, int scale, uint64_t arg6, uint32_t arg7)
{
    CallFrame_142001590 frame = *source;
    frame.finalArg = arg7;
    frame.slots[index].value += (int64_t)(frame.slots[index].size * scale);
    FUN_142001120(object, &frame, index, arg6);
    return object;
}
}   // namespace f4m_142001590

// @f4 0x1420016a0
namespace f4m_1420016a0 {
typedef uint8_t hkUint8;
typedef uint32_t hkUint32;

class hkString
{
public:
    // hkString::memCpy (identical-code folded; the symbol map names it memSet)
    static void FUN_1416550a0(void* dst, const void* src, int n);
};

class hkMeshVertexBufferUtil
{
public:
    static void stridedCopy(const void* srcIn, int srcStride, void* dstIn, int dstStride, int elementSize, int numVertices);
};

// Copies numVertices elements between strided buffers: one block copy when both are packed, dword copies for
// elements of 4/8/12/16 bytes, otherwise element by element.
// src: PC_PDB_2019 0x1420016a0
void hkMeshVertexBufferUtil::stridedCopy(const void* srcIn, int srcStride, void* dstIn, int dstStride, int elementSize, int numVertices)
{
    if (elementSize == 0)
        return;

    if (srcStride == dstStride && srcStride == elementSize)
    {
        hkString::FUN_1416550a0(dstIn, srcIn, elementSize * numVertices);
        return;
    }

    const hkUint8* src = static_cast<const hkUint8*>(srcIn);
    hkUint8* dst = static_cast<hkUint8*>(dstIn);

    if ((elementSize & 3) == 0)
    {
        const hkUint8* end = src + srcStride * numVertices;
        switch (elementSize >> 2)
        {
        case 1:
            while (src != end)
            {
                reinterpret_cast<hkUint32*>(dst)[0] = reinterpret_cast<const hkUint32*>(src)[0];
                src += srcStride;
                dst += dstStride;
            }
            return;
        case 2:
            while (src != end)
            {
                reinterpret_cast<hkUint32*>(dst)[0] = reinterpret_cast<const hkUint32*>(src)[0];
                reinterpret_cast<hkUint32*>(dst)[1] = reinterpret_cast<const hkUint32*>(src)[1];
                src += srcStride;
                dst += dstStride;
            }
            return;
        case 3:
            while (src != end)
            {
                reinterpret_cast<hkUint32*>(dst)[0] = reinterpret_cast<const hkUint32*>(src)[0];
                reinterpret_cast<hkUint32*>(dst)[1] = reinterpret_cast<const hkUint32*>(src)[1];
                reinterpret_cast<hkUint32*>(dst)[2] = reinterpret_cast<const hkUint32*>(src)[2];
                src += srcStride;
                dst += dstStride;
            }
            return;
        case 4:
            while (src != end)
            {
                reinterpret_cast<hkUint32*>(dst)[0] = reinterpret_cast<const hkUint32*>(src)[0];
                reinterpret_cast<hkUint32*>(dst)[1] = reinterpret_cast<const hkUint32*>(src)[1];
                reinterpret_cast<hkUint32*>(dst)[2] = reinterpret_cast<const hkUint32*>(src)[2];
                reinterpret_cast<hkUint32*>(dst)[3] = reinterpret_cast<const hkUint32*>(src)[3];
                src += srcStride;
                dst += dstStride;
            }
            return;
        default:
            break;
        }
    }

    const hkUint8* end = src + srcStride * numVertices;
    while (src != end)
    {
        hkString::FUN_1416550a0(dst, src, elementSize);
        src += srcStride;
        dst += dstStride;
    }
}
}   // namespace f4m_1420016a0

// @f4 0x142001860
namespace f4m_142001860 {
typedef uint8_t hkUint8;
typedef uint32_t hkUint32;

class hkString
{
public:
    // hkString::memSet
    static void FUN_1416550c0(void* dst, int c, int n);
};

class hkMeshVertexBufferUtil
{
public:
    static void stridedZero(void* dstIn, int dstStride, int elementSize, int numVertices);
};

// Zeroes numVertices elements of a strided buffer: one block clear when packed, dword stores for elements of
// 4/8/12/16 bytes, otherwise element by element. (The end pointer is computed from the element size, as in the game.)
// src: PC_PDB_2019 0x142001860
void hkMeshVertexBufferUtil::stridedZero(void* dstIn, int dstStride, int elementSize, int numVertices)
{
    if (elementSize == 0)
        return;

    if (dstStride == elementSize)
    {
        hkString::FUN_1416550c0(dstIn, 0, elementSize * numVertices);
        return;
    }

    hkUint8* dst = static_cast<hkUint8*>(dstIn);
    hkUint8* end = dst + elementSize * numVertices;

    if ((elementSize & 3) == 0)
    {
        switch (elementSize >> 2)
        {
        case 1:
            while (dst != end)
            {
                reinterpret_cast<hkUint32*>(dst)[0] = 0;
                dst += dstStride;
            }
            return;
        case 2:
            while (dst != end)
            {
                reinterpret_cast<hkUint32*>(dst)[0] = 0;
                reinterpret_cast<hkUint32*>(dst)[1] = 0;
                dst += dstStride;
            }
            return;
        case 3:
            while (dst != end)
            {
                reinterpret_cast<hkUint32*>(dst)[0] = 0;
                reinterpret_cast<hkUint32*>(dst)[1] = 0;
                reinterpret_cast<hkUint32*>(dst)[2] = 0;
                dst += dstStride;
            }
            return;
        case 4:
            while (dst != end)
            {
                reinterpret_cast<hkUint32*>(dst)[0] = 0;
                reinterpret_cast<hkUint32*>(dst)[1] = 0;
                reinterpret_cast<hkUint32*>(dst)[2] = 0;
                reinterpret_cast<hkUint32*>(dst)[3] = 0;
                dst += dstStride;
            }
            return;
        default:
            break;
        }
    }

    while (dst != end)
    {
        hkString::FUN_1416550c0(dst, 0, elementSize);
        dst += dstStride;
    }
}
}   // namespace f4m_142001860

// @f4 0x1420019d0
namespace f4m_1420019d0 {
class hkMeshVertexBuffer {
public:
    struct LockedVertices {
        struct Buffer {
            void* m_start;
            int m_stride;
            char pad[12];
        };
        Buffer m_buffers[32];
        int m_numBuffers;
        int m_numVertices;
        bool m_isInterleaved;
        char pad[7];
    };
};

class hkMeshVertexBufferUtil {
public:
    static void copy(
        hkMeshVertexBuffer::LockedVertices::Buffer const& srcBuffer,
        hkMeshVertexBuffer::LockedVertices::Buffer const& dstBuffer,
        int numVertices);

    // src: PC_PDB_2019 0x1420019d0
    static void copy(
        hkMeshVertexBuffer::LockedVertices const& srcVertices,
        hkMeshVertexBuffer::LockedVertices const& dstVertices);
};

void hkMeshVertexBufferUtil::copy(
    hkMeshVertexBuffer::LockedVertices const& srcVertices,
    hkMeshVertexBuffer::LockedVertices const& dstVertices)
{
    int numVertices = srcVertices.m_numVertices;
    int numBuffers = srcVertices.m_numBuffers;

    if (dstVertices.m_numVertices == numVertices || numBuffers != dstVertices.m_numBuffers)
    {
        hkMeshVertexBuffer::LockedVertices::Buffer const* src = srcVertices.m_buffers;
        hkMeshVertexBuffer::LockedVertices::Buffer const* dst = dstVertices.m_buffers;
        for (int i = 0; i < numBuffers; ++i)
        {
            copy(*src++, *dst++, numVertices);
        }
    }
}
}   // namespace f4m_1420019d0

// @f4 0x142001a50
namespace f4m_142001a50 {
extern uint8_t DAT_142e08fc0[];

struct FormatDesc_142001a50 {
    void* data;          
    uint32_t unk08;      
    uint8_t format;      
    uint8_t count;       
};

struct DestDesc_142001a50 {
    void* data;          
    uint32_t size;       
};

void FUN_1420016a0(void* src, uint32_t srcSize, void* dst, uint32_t dstSize, uint32_t elemSize, uint32_t count);

void FUN_142001a50(FormatDesc_142001a50* src, DestDesc_142001a50* dst, uint32_t count)
{
    uint32_t elemSize;
    if (src->format == 8) {
        elemSize = 4;
    } else {
        elemSize = DAT_142e08fc0[src->format] * src->count;
    }

    uint32_t alignedSize = (elemSize + 3) & 0xfffffffc;

    FUN_1420016a0(src->data, src->unk08, dst->data, dst->size, alignedSize, count);
}
}   // namespace f4m_142001a50

// @f4 0x142001ab0
namespace f4m_142001ab0 {
// src: PC_PDB_2019 0x142001ab0

struct hkMeshVertexBuffer {
    struct LockedVertices {
        struct Buffer {
            char pad[0x18];
        };
        Buffer m_buffers[32];
        int m_numBuffers;
        int m_numVertices;
        bool m_isInterleaved;
        char pad[7];
    };
};

class hkMeshVertexBufferUtil {
public:
    static void convert(const hkMeshVertexBuffer::LockedVertices::Buffer& srcBuffer, const hkMeshVertexBuffer::LockedVertices::Buffer& dstBuffer, int numVertices);
    static void convert(const hkMeshVertexBuffer::LockedVertices& srcVertices, const hkMeshVertexBuffer::LockedVertices& dstVertices);
};

void hkMeshVertexBufferUtil::convert(const hkMeshVertexBuffer::LockedVertices& srcVertices, const hkMeshVertexBuffer::LockedVertices& dstVertices)
{
    const int numVertices = srcVertices.m_numVertices;
    const int numBuffers = srcVertices.m_numBuffers;

    if (dstVertices.m_numVertices != numVertices && numBuffers == dstVertices.m_numBuffers)
    {
        return;
    }

    const hkMeshVertexBuffer::LockedVertices::Buffer* src = srcVertices.m_buffers;
    const hkMeshVertexBuffer::LockedVertices::Buffer* dst = dstVertices.m_buffers;
    for (int i = 0; i < numBuffers; ++i)
    {
        convert(src[i], dst[i], numVertices);
    }
}
}   // namespace f4m_142001ab0

// @f4 0x142001b30
namespace f4m_142001b30 {
// src: PC_PDB_2019 0x142001b30
// static void hkMeshVertexBufferUtil::convert(hkMeshVertexBuffer* src, hkMeshVertexBuffer* dst)
// (Havok/Common/GeometryUtilities/Mesh/Utils/VertexBufferUtil/hkMeshVertexBufferUtil.cpp): copies every vertex element
// of src into the matching element of dst (tangents and binormals stand in for each other), converting formats.

// src: Havok SDK (hkVertexFormat)
struct hkVertexFormat
{
    enum ComponentType { TYPE_NONE = 0 };
    enum ComponentUsage
    {
        USAGE_NONE = 0,
        USAGE_TANGENT = 7,
        USAGE_BINORMAL = 8
    };

    struct Element
    {
        hkEnum<ComponentType, hkUint8> m_dataType;    // 00
        hkUint8 m_numValues;                          // 01
        hkEnum<ComponentUsage, hkUint8> m_usage;      // 02
        hkUint8 m_subUsage;                           // 03
        hkFlags<hkUint8, hkUint8> m_flags;            // 04
        hkUint8 m_pad[3];                             // 05
    };

    hkVertexFormat();
    bool operator==(const hkVertexFormat& rhs) const;
    int findElementIndex(ComponentUsage usage, int subUsage) const;

    Element m_elements[32];      // 000
    int m_numElements;           // 100
};

// src: Havok SDK (hkMeshVertexBuffer)
class hkMeshVertexBuffer : public hkReferencedObject
{
public:
    enum LockResult
    {
        RESULT_FAILURE = 0,
        RESULT_SUCCESS = 1,
        RESULT_IN_USE = 2
    };

    enum LockFlags
    {
        ACCESS_READ = 1,
        ACCESS_WRITE = 2
    };

    struct LockInput
    {
        LockInput() : m_startVertex(0), m_numVertices(-1), m_noLoad(false), m_noStore(false),
                      m_lockFlags(ACCESS_READ | ACCESS_WRITE) {}

        int m_startVertex;       // 00
        int m_numVertices;       // 04
        hkBool m_noLoad;         // 08
        hkBool m_noStore;        // 09
        int m_lockFlags;         // 0c
    };

    struct PartialLockInput;

    struct LockedVertices
    {
        struct Buffer
        {
            void* m_start;                        // 00
            hkVertexFormat::Element m_element;    // 08
            int m_stride;                         // 10
        };

        Buffer m_buffers[32];    // 000
        int m_numBuffers;        // 300
        int m_numVertices;       // 304
        hkBool m_isInterleaved;    // 308
    };

    virtual hkMeshVertexBuffer* clone() = 0;
    virtual bool isSharable() = 0;
    virtual void getVertexFormat(hkVertexFormat& formatOut) = 0;
    virtual int getNumVertices() = 0;
    virtual LockResult lock(const LockInput& input, LockedVertices& lockedVerticesOut) = 0;
    virtual LockResult partialLock(const LockInput& input, const PartialLockInput& partialInput, LockedVertices& lockedOut) = 0;
    virtual void getElementVectorArray(const LockedVertices& lockedVertices, int elementIndex, float* compData) = 0;
    virtual void setElementVectorArray(const LockedVertices& lockedVertices, int elementIndex, const float* compData) = 0;
    virtual void getElementIntArray(const LockedVertices& lockedVertices, int elementIndex, int* compData) = 0;
    virtual void setElementIntArray(const LockedVertices& lockedVertices, int elementIndex, const int* compData) = 0;
    virtual void unlock(const LockedVertices& lockedVertices) = 0;
};

// src: Havok SDK (hkMeshVertexBufferUtil)
class hkMeshVertexBufferUtil
{
public:
    static void copy(const hkMeshVertexBuffer::LockedVertices& srcVertices, const hkMeshVertexBuffer::LockedVertices& dstVertices);
    static void convert(const hkMeshVertexBuffer::LockedVertices::Buffer& srcBuffer, const hkMeshVertexBuffer::LockedVertices::Buffer& dstBuffer, int numVertices);
    static void convert(hkMeshVertexBuffer* src, hkMeshVertexBuffer* dst);
};

void hkMeshVertexBufferUtil::convert(hkMeshVertexBuffer* src, hkMeshVertexBuffer* dst)
{
    hkMeshVertexBuffer::LockInput lockInput;

    if (src->getNumVertices() != dst->getNumVertices())
        return;

    hkMeshVertexBuffer::LockedVertices srcLocked;
    if (src->lock(lockInput, srcLocked) != hkMeshVertexBuffer::RESULT_SUCCESS)
        return;

    hkMeshVertexBuffer::LockedVertices dstLocked;
    if (dst->lock(lockInput, dstLocked) != hkMeshVertexBuffer::RESULT_SUCCESS)
    {
        src->unlock(srcLocked);
        return;
    }

    hkVertexFormat srcFormat;
    hkVertexFormat dstFormat;
    src->getVertexFormat(srcFormat);
    dst->getVertexFormat(dstFormat);

    if (srcFormat == dstFormat)
    {
        copy(srcLocked, dstLocked);
    }
    else
    {
        for (int i = 0; i < srcFormat.m_numElements; i++)
        {
            const hkVertexFormat::Element& srcElement = srcFormat.m_elements[i];
            int dstIndex = dstFormat.findElementIndex(srcElement.m_usage, srcElement.m_subUsage);
            if (dstIndex < 0)
            {
                if (srcElement.m_usage == hkVertexFormat::USAGE_TANGENT || srcElement.m_usage == hkVertexFormat::USAGE_BINORMAL)
                {
                    const hkBool isTangent = srcElement.m_usage == hkVertexFormat::USAGE_TANGENT;
                    dstIndex = dstFormat.findElementIndex(isTangent ? hkVertexFormat::USAGE_BINORMAL : hkVertexFormat::USAGE_TANGENT, srcElement.m_subUsage);
                }
            }
            if (dstIndex >= 0)
                convert(srcLocked.m_buffers[i], dstLocked.m_buffers[dstIndex], srcLocked.m_numVertices);
        }
    }

    src->unlock(srcLocked);
    dst->unlock(dstLocked);
}
}   // namespace f4m_142001b30
