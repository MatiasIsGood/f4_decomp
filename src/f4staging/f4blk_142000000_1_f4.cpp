// src/f4staging/f4blk_142000000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x142001d10
namespace f4m_142001d10 {
extern const hkUint8 DAT_142e08fc0[12];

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
        TYPE_VECTOR4
    };

    enum ComponentUsage
    {
        USAGE_COLOR = 3
    };

    enum HintFlags
    {
        HINT_NONE = 0
    };

    struct Element
    {
        hkEnum<ComponentType, hkUint8> m_dataType;
        hkUint8 m_numValues;
        hkEnum<ComponentUsage, hkUint8> m_usage;
        hkUint8 m_subUsage;
        hkFlags<HintFlags, hkUint8> m_hintFlags;

        int getSize() const
        {
            return m_dataType == TYPE_ARGB32 ? 4 : DAT_142e08fc0[m_dataType] * m_numValues;
        }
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

    static void stridedCopy(const void* src, int srcStride, void* dst, int dstStride, int size, int numVertices);
    static void convert(const Buffer& src, const Buffer& dst, int numVertices);

private:
    static void copy(const Buffer& src, const Buffer& dst, int numVertices)
    {
        stridedCopy(src.m_start, src.m_stride, dst.m_start, dst.m_stride, (src.m_element.getSize() + 3) & ~3,
                    numVertices);
    }
};

namespace
{
    typedef hkMeshVertexBuffer::LockedVertices::Buffer VertexBuffer;
}

void FUN_1420034c0(const VertexBuffer&, const VertexBuffer&, int); // Packed bytes to unsigned bytes.
void FUN_1420036b0(const VertexBuffer&, const VertexBuffer&, int); // Packed bytes to signed shorts.
void FUN_142003730(const VertexBuffer&, const VertexBuffer&, int); // Signed shorts to packed bytes.
void FUN_1420037d0(const VertexBuffer&, const VertexBuffer&, int); // Packed bytes to ARGB.
void FUN_142003840(const VertexBuffer&, const VertexBuffer&, int); // ARGB to floats.
void FUN_142003920(const VertexBuffer&, const VertexBuffer&, int); // Packed bytes to floats.
void FUN_1420039e0(const VertexBuffer&, const VertexBuffer&, int); // Unsigned bytes to packed bytes.
void FUN_142003c10(const VertexBuffer&, const VertexBuffer&, int); // Unsigned bytes to floats.
void FUN_142003de0(const VertexBuffer&, const VertexBuffer&, int); // Unsigned bytes to signed shorts.
void FUN_142003e50(const VertexBuffer&, const VertexBuffer&, int); // Unsigned bytes to unsigned shorts.
void FUN_142003ee0(const VertexBuffer&, const VertexBuffer&, int); // Floats to unsigned bytes.
void FUN_142004090(const VertexBuffer&, const VertexBuffer&, int); // Signed shorts to unsigned bytes.
void FUN_142004100(const VertexBuffer&, const VertexBuffer&, int); // Floats to a larger float element.
void FUN_142004230(const VertexBuffer&, const VertexBuffer&, int); // Floats to a vector.
void FUN_142004380(const VertexBuffer&, const VertexBuffer&, int, int); // Vector to floats.
void hkMeshVertexBufferUtil_convertFloat32ToArgb32(const VertexBuffer&, const VertexBuffer&, int);
int FUN_1416ddfb0(int id, const char* description, const char* file, int line); // hkError warning.

// src: registered symbol
void hkMeshVertexBufferUtil::convert(const Buffer& src, const Buffer& dst, int numVertices)
{
    const hkUint8 srcType = src.m_element.m_dataType.val();
    const hkUint8 dstType = dst.m_element.m_dataType.val();

    if (srcType == dstType)
    {
        const hkUint8 numValues = src.m_element.m_numValues;
        if (numValues == dst.m_element.m_numValues)
        {
            const int size = srcType == hkVertexFormat::TYPE_ARGB32 ? 4 : DAT_142e08fc0[srcType] * numValues;
            return stridedCopy(src.m_start, src.m_stride, dst.m_start, dst.m_stride, (size + 3) & ~3,
                               numVertices);
        }
    }

    if ((srcType == hkVertexFormat::TYPE_INT16 || srcType == hkVertexFormat::TYPE_UINT16) &&
        (dstType == hkVertexFormat::TYPE_INT16 || dstType == hkVertexFormat::TYPE_UINT16))
    {
        copy(src, dst, numVertices);
        return;
    }

    if (srcType == dstType)
    {
        const hkUint8 numValues = dst.m_element.m_numValues;
        if (src.m_element.m_numValues >= numValues)
        {
            const int size = dstType == hkVertexFormat::TYPE_ARGB32 ? 4 : DAT_142e08fc0[dstType] * numValues;
            return stridedCopy(src.m_start, src.m_stride, dst.m_start, dst.m_stride, (size + 3) & ~3,
                               numVertices);
        }
    }

    if (srcType == hkVertexFormat::TYPE_UINT8_DWORD)
    {
        switch (dstType)
        {
        case hkVertexFormat::TYPE_UINT8:
            return FUN_1420034c0(src, dst, numVertices);
        case hkVertexFormat::TYPE_INT16:
            return FUN_1420036b0(src, dst, numVertices);
        case hkVertexFormat::TYPE_ARGB32:
            return FUN_1420037d0(src, dst, numVertices);
        case hkVertexFormat::TYPE_FLOAT32:
            return FUN_142003920(src, dst, numVertices);
        }
    }
    else if (srcType == hkVertexFormat::TYPE_UINT8)
    {
        switch (dst.m_element.m_dataType)
        {
        case hkVertexFormat::TYPE_INT16:
            return FUN_142003de0(src, dst, numVertices);
        case hkVertexFormat::TYPE_UINT16:
            return FUN_142003e50(src, dst, numVertices);
        case hkVertexFormat::TYPE_UINT8_DWORD:
        case hkVertexFormat::TYPE_ARGB32:
            return FUN_1420039e0(src, dst, numVertices);
        case hkVertexFormat::TYPE_FLOAT32:
            return FUN_142003c10(src, dst, numVertices);
        }
    }
    else if (srcType == hkVertexFormat::TYPE_INT16 || srcType == hkVertexFormat::TYPE_UINT16)
    {
        switch (dst.m_element.m_dataType)
        {
        case hkVertexFormat::TYPE_UINT8:
            FUN_142004090(src, dst, numVertices);
            break;
        case hkVertexFormat::TYPE_UINT8_DWORD:
        case hkVertexFormat::TYPE_ARGB32:
            return FUN_142003730(src, dst, numVertices);
        }
    }
    else if (srcType == hkVertexFormat::TYPE_FLOAT32)
    {
        switch (dstType)
        {
        case hkVertexFormat::TYPE_UINT8:
            return FUN_142003ee0(src, dst, numVertices);
        case hkVertexFormat::TYPE_ARGB32:
            return hkMeshVertexBufferUtil_convertFloat32ToArgb32(src, dst, numVertices);
        case hkVertexFormat::TYPE_FLOAT32:
            return FUN_142004100(src, dst, numVertices);
        case hkVertexFormat::TYPE_VECTOR4:
            return FUN_142004230(src, dst, numVertices);
        }
    }
    else if (src.m_element.m_dataType == hkVertexFormat::TYPE_VECTOR4 &&
             dst.m_element.m_dataType == hkVertexFormat::TYPE_FLOAT32 && src.m_element.m_numValues == 1)
    {
        return FUN_142004380(src, dst, dst.m_element.m_numValues, numVertices);
    }
    else
    {
        if (src.m_element.m_dataType == hkVertexFormat::TYPE_UINT32)
        {
            if (src.m_element.m_numValues == 1 && dstType == hkVertexFormat::TYPE_ARGB32)
            {
                return stridedCopy(src.m_start, src.m_stride, dst.m_start, dst.m_stride, 4, numVertices);
            }
            if (src.m_element.m_numValues == 1 && src.m_element.m_usage == hkVertexFormat::USAGE_COLOR &&
                dstType == hkVertexFormat::TYPE_FLOAT32)
            {
                Buffer color = src;
                color.m_element.m_dataType = hkVertexFormat::TYPE_ARGB32;
                return FUN_142003840(color, dst, numVertices);
            }
        }

        if (srcType == hkVertexFormat::TYPE_ARGB32 && src.m_element.m_numValues == 1 &&
            dstType == hkVertexFormat::TYPE_UINT32)
        {
            return stridedCopy(src.m_start, src.m_stride, dst.m_start, dst.m_stride, 4, numVertices);
        }
        else if (srcType == hkVertexFormat::TYPE_ARGB32 && src.m_element.m_numValues == 1 &&
                 dstType == hkVertexFormat::TYPE_FLOAT32)
        {
            return FUN_142003840(src, dst, numVertices);
        }
        else if (srcType == hkVertexFormat::TYPE_ARGB32 && src.m_element.m_numValues == 4 &&
                 dstType == hkVertexFormat::TYPE_UINT8)
        {
            return FUN_1420034c0(src, dst, numVertices);
        }
        else
        {
            char message[512];
            hkErrStream stream(message, sizeof(message));
            stream << "Cannot convert vertex format from " << int(src.m_element.m_dataType) << " to "
                   << int(dst.m_element.m_dataType);
            FUN_1416ddfb0(0xabba4523, message, "Mesh\\Utils\\VertexBufferUtil\\hkMeshVertexBufferUtil.cpp", 1794);
        }
    }
}
}   // namespace f4m_142001d10
