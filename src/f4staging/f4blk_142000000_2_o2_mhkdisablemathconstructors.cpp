// src/f4staging/f4blk_142000000_2_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x142002d60
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_142002d60 {
// src: hkMeshVertexBufferUtil::isBufferDataEqual(Buffer, Buffer, hkSimdRealParameter): shape per Havok 2014.1 SDK Common/GeometryUtilities/Mesh/hkMeshVertexBuffer.h (enums) and PDB layouts (PC_PDB_2019 0x142002d60)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif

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
    enum ComponentUsage { USAGE_NONE = 0 };
    enum HintFlags { FLAG_READ = 1 };
    struct Element
    {
        hkEnum<ComponentType, hkUint8> m_dataType;   // 0x0
        hkUint8 m_numValues;                         // 0x1
        hkEnum<ComponentUsage, hkUint8> m_usage;     // 0x2
        hkUint8 m_subUsage;                          // 0x3
        hkFlags<HintFlags, hkUint8> m_flags;         // 0x4
        hkUint8 m_pad[3];                            // 0x5
    };
};

struct hkMeshVertexBuffer
{
    struct LockedVertices
    {
        struct Buffer
        {
            void* m_start;                           // 0x0
            int m_stride;                            // 0x8
            hkVertexFormat::Element m_element;       // 0xc
        };
    };
};

typedef hkMeshVertexBuffer::LockedVertices::Buffer Buffer;

extern const hkSimdFloat32 DAT_143828520;   // hkSimdReal_255

hkBool32 FUN_142002d60(const Buffer& bufferA, const Buffer& bufferB, const hkSimdFloat32& threshold)
{
    const hkVertexFormat::Element& eleA = bufferA.m_element;
    const hkVertexFormat::Element& eleB = bufferB.m_element;

    if (eleA.m_dataType != eleB.m_dataType ||
        eleA.m_numValues != eleB.m_numValues)
    {
        return hkFalse32;
    }

    const int numValues = eleA.m_numValues;
    switch (eleA.m_dataType)
    {
        case hkVertexFormat::TYPE_FLOAT32:
        {
            const hkFloat32* va = (const hkFloat32*)(bufferA.m_start);
            const hkFloat32* vb = (const hkFloat32*)(bufferB.m_start);
            for (int j = 0; j < numValues; j++)
            {
                hkSimdReal vas; vas.load<1>(&va[j]);
                hkSimdReal vbs; vbs.load<1>(&vb[j]);
                hkSimdReal err; err.setAbs(vas - vbs);
                if (err.isGreaterEqual(threshold))
                {
                    return hkFalse32;
                }
            }
            break;
        }
        case hkVertexFormat::TYPE_ARGB32:
        {
            const hkUint32* va = (const hkUint32*)(bufferA.m_start);
            const hkUint32* vb = (const hkUint32*)(bufferB.m_start);
            hkInt32 intThreshold; (threshold * DAT_143828520).storeSaturateInt32(&intThreshold);

            for (int j = 0; j < numValues; j++)
            {
                hkUint32 a = va[j];
                hkUint32 b = vb[j];

                if (a != b)
                {
                    if (threshold.isEqualZero())
                    {
                        return hkFalse32;
                    }

                    for (int i = 0; i < 4; i++)
                    {
                        hkInt32 diff = hkInt32(a & 0xff) - hkInt32(b & 0xff);
                        const hkInt32 mask = diff >> 31;
                        diff = (diff + mask) ^ mask;
                        if (diff > intThreshold)
                        {
                            return hkFalse32;
                        }
                        a = a >> 8;
                        b = b >> 8;
                    }
                }
            }
            break;
        }
        case hkVertexFormat::TYPE_INT32:
        case hkVertexFormat::TYPE_UINT32:
        case hkVertexFormat::TYPE_UINT8_DWORD:
        {
            const hkUint32* va = (const hkUint32*)(bufferA.m_start);
            const hkUint32* vb = (const hkUint32*)(bufferB.m_start);
            for (int j = 0; j < numValues; j++)
            {
                if (va[j] != vb[j])
                {
                    return hkFalse32;
                }
            }
            break;
        }
        case hkVertexFormat::TYPE_INT8:
        case hkVertexFormat::TYPE_UINT8:
        {
            const hkUint8* va = (const hkUint8*)(bufferA.m_start);
            const hkUint8* vb = (const hkUint8*)(bufferB.m_start);
            for (int j = 0; j < numValues; j++)
            {
                if (va[j] != vb[j])
                {
                    return hkFalse32;
                }
            }
            break;
        }
        case hkVertexFormat::TYPE_INT16:
        case hkVertexFormat::TYPE_UINT16:
        {
            const hkUint16* va = (const hkUint16*)(bufferA.m_start);
            const hkUint16* vb = (const hkUint16*)(bufferB.m_start);
            for (int j = 0; j < numValues; j++)
            {
                if (va[j] != vb[j])
                {
                    return hkFalse32;
                }
            }
            break;
        }
        case hkVertexFormat::TYPE_FLOAT16:
        {
            return hkFalse32;
        }
        default:
        {
            return hkFalse32;
        }
    }

    return 1;
}
}   // namespace f4m_142002d60
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
