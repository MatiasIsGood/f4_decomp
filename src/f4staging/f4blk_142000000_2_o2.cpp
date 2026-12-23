// src/f4staging/f4blk_142000000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1420023e0
namespace f4m_1420023e0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct hkVertexFormat
{
    struct Element
    {
        uint8_t unknown000[4];
        uint8_t flags;
        uint8_t unknown005[3];
    };

    Element elements[0x20];
    int32_t numElements;

    void addElement(const Element& element);
};

void FUN_1420023e0(const hkVertexFormat& object, hkVertexFormat& first, hkVertexFormat& second)
{
    first.numElements = 0;
    second.numElements = 0;

    int64_t count = object.numElements;
    if (count <= 0)
        return;

    const hkVertexFormat::Element* current = object.elements;
    do
    {
        if (current->flags & 8)
            second.addElement(*current);
        else
            first.addElement(*current);
        ++current;
    } while (--count);
}
}   // namespace f4m_1420023e0

// @f4 0x142002910
namespace f4m_142002910 {
// src: PC_PDB_2019 (class name). Lock/unlock as in the Havok 2014.1 SDK.
class hkMeshVertexBuffer {
public:
    enum LockResult {
        RESULT_FAILURE = 0,
        RESULT_SUCCESS = 1,
        RESULT_IN_USE = 2
    };

    enum {
        ACCESS_READ = 1,
        ACCESS_WRITE = 2,
        ACCESS_READ_WRITE = 3
    };

    struct LockInput {
        LockInput() : m_startVertex(0), m_numVertices(-1), m_noWait(false), m_contiguousAccess(false), m_lockFlags(ACCESS_READ_WRITE) {}

        int m_startVertex;
        int m_numVertices;
        hkBool m_noWait;
        hkBool m_contiguousAccess;
        int m_lockFlags;
    };

    struct LockedVertices {
        struct Buffer {
            void* m_start;
            int m_stride;
            uint8_t m_element[0x18 - 0x0c];
        };

        enum {
            MAX_BUFFERS = 32
        };

        Buffer m_buffers[MAX_BUFFERS];
        int m_numBuffers;
        int m_numVertices;
        hkBool m_isInterleaved;
    };

    virtual ~hkMeshVertexBuffer();
    virtual void VirtualFunction01();
    virtual void VirtualFunction02();
    virtual void VirtualFunction03();
    virtual void VirtualFunction04();
    virtual void VirtualFunction05();
    virtual void VirtualFunction06();
    virtual void VirtualFunction07();
    virtual LockResult lock(const LockInput& input, LockedVertices& lockedVerticesOut);   // slot 8
    virtual void VirtualFunction09();
    virtual void VirtualFunction10();
    virtual void VirtualFunction11();
    virtual void VirtualFunction12();
    virtual void VirtualFunction13();
    virtual void unlock(const LockedVertices& lockedVertices);   // slot 14
};

// src: PC_PDB_2019 (class name)
class hkMeshVertexBufferUtil {
public:
    static hkResult transform(hkMeshVertexBuffer* buffer, const hkMatrix4f& transformIn, int transformFlags);
    static void transform(const hkMeshVertexBuffer::LockedVertices::Buffer& buffer, const hkMatrix4f& transform,
                          int transformFlags, int numVertices);
};

// src: PC_PDB_2019 0x142002910
hkResult hkMeshVertexBufferUtil::transform(hkMeshVertexBuffer* buffer, const hkMatrix4f& transformIn, int transformFlags)
{
    hkMeshVertexBuffer::LockInput lockInput;
    hkMeshVertexBuffer::LockedVertices lockedVertices;
    hkMeshVertexBuffer::LockResult res = buffer->lock(lockInput, lockedVertices);
    if (res != hkMeshVertexBuffer::RESULT_SUCCESS) {
        return HK_FAILURE;
    }
    const int numBuffers = lockedVertices.m_numBuffers;
    for (int i = 0; i < numBuffers; i++) {
        transform(lockedVertices.m_buffers[i], transformIn, transformFlags, lockedVertices.m_numVertices);
    }
    buffer->unlock(lockedVertices);
    return HK_SUCCESS;
}
}   // namespace f4m_142002910

// @f4 0x142002f90
namespace f4m_142002f90 {
struct hkVertexFormat {
    struct Element {
        unsigned char m_dataType;
        unsigned char m_numValues;
        unsigned char m_usage;
        unsigned char m_subUsage;
        unsigned char m_flags;
        unsigned char m_padding[3];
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
    static unsigned int isBufferDataEqual(const hkMeshVertexBuffer::LockedVertices::Buffer& bufferA,
        const hkMeshVertexBuffer::LockedVertices::Buffer& bufferB, const hkSimdFloat32& threshold);
    static unsigned int isBufferNormalDataEqual(const hkMeshVertexBuffer::LockedVertices::Buffer& bufferA,
        const hkMeshVertexBuffer::LockedVertices::Buffer& bufferB, const hkSimdFloat32& threshold);
};

// src: PC_PDB_2019 0x142002f90
unsigned int hkMeshVertexBufferUtil::isBufferNormalDataEqual(
    const hkMeshVertexBuffer::LockedVertices::Buffer& bufferA,
    const hkMeshVertexBuffer::LockedVertices::Buffer& bufferB, const hkSimdFloat32& threshold)
{
    if (bufferA.m_element.m_dataType != bufferB.m_element.m_dataType ||
        bufferA.m_element.m_numValues != bufferB.m_element.m_numValues) {
        return 0;
    }
    const unsigned char floatDataType = 10;
    if (bufferA.m_element.m_dataType != floatDataType && bufferA.m_element.m_numValues != 3) {
        return isBufferDataEqual(bufferA, bufferB, threshold);
    }
    hkVector4f normalA;
    hkVector4f normalB;
    normalA.load<3, HK_IO_NATIVE_ALIGNED>(static_cast<const float*>(bufferA.m_start));
    normalB.load<3, HK_IO_NATIVE_ALIGNED>(static_cast<const float*>(bufferB.m_start));
    const hkSimdFloat32 dot = normalA.dot<3>(normalB);
    hkSimdFloat32 error;
    error.setAbs(hkSimdFloat32::getConstant<HK_QUADREAL_1>() - dot);
    return error.isLess(threshold);
}

}   // namespace f4m_142002f90
