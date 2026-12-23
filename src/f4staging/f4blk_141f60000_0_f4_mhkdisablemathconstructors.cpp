// src/f4staging/f4blk_141f60000_0_f4_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141f60120
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("hkSort")
namespace f4m_141f60120 {
// src: Havok 2013.2 Common/GeometryUtilities/Mesh/MultipleVertexBuffer/hkMultipleVertexBuffer.cpp:170-333, hkMultipleVertexBuffer.h:56-207, Common/GeometryUtilities/Mesh/hkMeshVertexBuffer.h:43-342, hkMeshVertexBuffer.inl:64-76, Common/GeometryUtilities/Mesh/Memory/hkMemoryMeshVertexBuffer.h:17-119, Common/GeometryUtilities/Mesh/Utils/VertexBufferUtil/hkMeshVertexBufferUtil.h:18-141, Common/Base/Algorithm/Sort/hkSort.h:178-195,394, hkSort.inl:141-150; PC_PDB_2019 0x141f60120

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

class hkMemoryMeshVertexBuffer;
class hkMeshVertexBuffer;
class hkMeshVertexBufferUtil;
class hkMultipleVertexBuffer;
struct hkVertexFormat;

// src: Havok 2013.2 hkMeshVertexBuffer.h:43-206
struct hkVertexFormat
{
    enum { MAX_ELEMENTS = 32 };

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

    struct Element
    {
        hkEnum<hkVertexFormat::ComponentType, hkUint8> m_dataType;   // 0x0
        hkUint8 m_numValues;                                         // 0x1
        hkEnum<hkVertexFormat::ComponentUsage, hkUint8> m_usage;     // 0x2
        hkUint8 m_subUsage;                                          // 0x3
        hkFlags<hkVertexFormat::HintFlags, hkUint8> m_flags;         // 0x4
        hkUint8 m_pad[3];                                            // 0x5
    };

    hkVertexFormat();   // callee 0x141ac79f0
    __forceinline ~hkVertexFormat() {}
    void addElement(const Element& element);   // callee 0x141ac7ca0
    void makeCanonicalOrder();   // callee 0x141ac7af0
    int findElementIndex(ComponentUsage dataUsage, int subUsage) const;   // callee 0x141ac7ba0

    struct Element m_elements[hkVertexFormat::MAX_ELEMENTS];   // 0x0
    int m_numElements;                                         // 0x100
};

// src: Havok 2013.2 hkMeshVertexBuffer.h:216-342, hkMeshVertexBuffer.inl:64-76
class hkMeshVertexBuffer : public hkReferencedObject
{
public:
    struct LockedVertices
    {
        __forceinline void* __cdecl operator new(hk_size_t nbytes)
        {
            void* obj = hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(LockedVertices));
            return obj;
        }
        __forceinline void __cdecl operator delete(void* p, hk_size_t nbytes)
        {
            if (p)
            {
                hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(LockedVertices));
            }
        }

        struct Buffer
        {
            void* m_start;                              // 0x0
            int m_stride;                               // 0x8
            struct hkVertexFormat::Element m_element;   // 0xc
        };

        struct Buffer m_buffers[hkVertexFormat::MAX_ELEMENTS];   // 0x0
        int m_numBuffers;                                        // 0x300
        int m_numVertices;                                       // 0x304
        hkBool m_isInterleaved;                                  // 0x308
    };

    enum Flags
    {
        ACCESS_READ = 1,
        ACCESS_WRITE = 2,
        ACCESS_READ_WRITE = 3,
        ACCESS_WRITE_DISCARD = 4,
        ACCESS_ELEMENT_ARRAY = 8
    };

    enum LockResult
    {
        RESULT_FAILURE = 0,
        RESULT_SUCCESS = 1,
        RESULT_IN_USE = 2
    };

    struct LockInput
    {
        int m_startVertex;          // 0x0
        int m_numVertices;          // 0x4
        hkBool m_noWait;            // 0x8
        hkBool m_contiguousAccess;  // 0x9
        int m_lockFlags;            // 0xc
    };

    struct PartialLockInput
    {
        __forceinline PartialLockInput()
            : m_numLockFlags(0)
        {
        }

        int m_numLockFlags;                                  // 0x0
        int m_elementIndices[hkVertexFormat::MAX_ELEMENTS];  // 0x4
        hkUint8 m_lockFlags[hkVertexFormat::MAX_ELEMENTS];   // 0x84
    };

    virtual hkMeshVertexBuffer* clone() = 0;
    virtual bool isSharable() = 0;
    virtual void getVertexFormat(hkVertexFormat& formatOut) = 0;
    virtual int getNumVertices() = 0;
    virtual LockResult lock(const LockInput& input, LockedVertices& lockedVerticesOut) = 0;
    virtual LockResult partialLock(const LockInput& input, const PartialLockInput& partialInput, LockedVertices& lockedOut) = 0;
    virtual void getElementVectorArray(const LockedVertices& lockedVertices, int elementIndex, hkFloat32* compData) = 0;
    virtual void setElementVectorArray(const LockedVertices& lockedVertices, int elementIndex, const hkFloat32* compData) = 0;
    virtual void getElementIntArray(const LockedVertices& lockedVertices, int elementIndex, int* compData) = 0;
    virtual void setElementIntArray(const LockedVertices& lockedVertices, int elementIndex, const int* compData) = 0;
    virtual void unlock(const LockedVertices& lockedVertices) = 0;
};

// src: Havok 2013.2 hkMultipleVertexBuffer.h:56-207
class hkMultipleVertexBuffer : public hkMeshVertexBuffer
{
public:
    struct VertexBufferInfo
    {
        hkRefPtr<hkMeshVertexBuffer> m_vertexBuffer;                   // 0x0
        struct hkMeshVertexBuffer::LockedVertices* m_lockedVertices;   // 0x8
        hkBool m_isLocked;                                             // 0x10
    };

    struct ElementInfo
    {
        hkUint8 m_vertexBufferIndex;   // 0x0
        hkUint8 m_elementIndex;        // 0x1
    };

    struct LockedElement
    {
        hkUint8 m_vertexBufferIndex;   // 0x0
        hkUint8 m_elementIndex;        // 0x1
        hkUint8 m_lockedBufferIndex;   // 0x2
        hkUint8 m_vertexFormatIndex;   // 0x3
        hkUint8 m_lockFlags;           // 0x4
        hkUint8 m_outputBufferIndex;   // 0x5
        hkInt8 m_emulatedIndex;        // 0x6
    };

protected:
    void _unlockVertexBuffers();   // callee 0x141f60060
    hkMeshVertexBuffer::LockResult _lockElements(const hkMeshVertexBuffer::LockInput& input, hkMeshVertexBuffer::LockedVertices& lockedOut);

protected:
    struct hkVertexFormat m_vertexFormat;                    // 0x10
    hkArray<struct LockedElement> m_lockedElements;          // 0x118
    hkRefPtr<hkMemoryMeshVertexBuffer> m_lockedBuffer;       // 0x128
    hkArray<struct ElementInfo> m_elementInfos;              // 0x130
    hkArray<struct VertexBufferInfo> m_vertexBufferInfos;    // 0x140
    int m_numVertices;                                       // 0x150
    hkBool m_isLocked;                                       // 0x154
    hkUint32 m_updateCount;                                  // 0x158
    hkBool m_writeLock;                                      // 0x15c
    hkBool m_isSharable;                                     // 0x15d
    hkBool m_constructionComplete;                           // 0x15e
};

bool __cdecl FUN_141f617d0(const hkMultipleVertexBuffer::LockedElement& a, const hkMultipleVertexBuffer::LockedElement& b);   // src: PC_PDB_2019 0x141f617d0 hkMultipleVertexBuffer::_less

// src: Havok 2013.2 hkMemoryMeshVertexBuffer.h:17-119
class hkMemoryMeshVertexBuffer : public hkMeshVertexBuffer
{
public:
    hkMemoryMeshVertexBuffer(const hkVertexFormat& format, int numVertices);   // callee 0x141f5db20
    virtual ~hkMemoryMeshVertexBuffer();
    virtual void getVertexFormat(hkVertexFormat& formatOut);
    virtual int getNumVertices();
    virtual LockResult lock(const LockInput& input, LockedVertices& lockedVerticesOut);
    virtual LockResult partialLock(const LockInput& input, const PartialLockInput& partialInput, LockedVertices& lockedOut);
    virtual void getElementVectorArray(const LockedVertices& lockedVertices, int elementIndex, hkFloat32* compData);
    virtual void setElementVectorArray(const LockedVertices& lockedVertices, int elementIndex, const hkFloat32* compData);
    virtual void getElementIntArray(const LockedVertices& lockedVertices, int elementIndex, int* compData);
    virtual void setElementIntArray(const LockedVertices& lockedVertices, int elementIndex, const int* compData);
    virtual void unlock(const LockedVertices& lockedVertices);
    virtual hkMeshVertexBuffer* clone();
    virtual bool isSharable();
    void getLockedVerticesBuffer(int elementIndex, LockedVertices::Buffer& buffer);   // callee 0x141f5de90

protected:
    struct hkVertexFormat m_format;                      // 0x10
    int m_elementOffsets[hkVertexFormat::MAX_ELEMENTS];  // 0x114
    hkArray<hkUint8> m_memory;                           // 0x198
    int m_vertexStride;                                  // 0x1a8
    hkBool m_locked;                                     // 0x1ac
    int m_numVertices;                                   // 0x1b0
    hkBool m_isBigEndian;                                // 0x1b4
    hkBool m_isSharable;                                 // 0x1b5
};

// src: Havok 2013.2 hkMeshVertexBufferUtil.h:18-141
class hkMeshVertexBufferUtil
{
public:
    static void __cdecl convert(const hkMeshVertexBuffer::LockedVertices::Buffer& srcBuffer, const hkMeshVertexBuffer::LockedVertices::Buffer& dstBuffer, int numVertices);   // callee 0x142001d10
};

// src: Havok 2013.2 hkSort.h:178-195,394, hkSort.inl:141-150
namespace hkAlgorithm
{
    template<typename T, typename L>
    __forceinline void __cdecl quickSort(T* pArr, int iSize, L cmpLess);

    template<typename T, typename L>
    void __cdecl quickSortRecursive(T* pArr, int d, int h, L cmpLess);

    template<typename T, typename L>
    void __cdecl quickSort(T* pArr, int iSize, L cmpLess)
    {
        if (iSize > 1)
        {
            int low = 0;
            int high = iSize - 1;
            quickSortRecursive(pArr, low, high, cmpLess);
        }
    }
}
#define hkSort hkAlgorithm::quickSort

// src: Havok 2013.2 hkMultipleVertexBuffer.cpp:170-333
hkMeshVertexBuffer::LockResult hkMultipleVertexBuffer::_lockElements(const hkMeshVertexBuffer::LockInput& input, hkMeshVertexBuffer::LockedVertices& lockedOut)
{
    for (int i = 0; i < m_vertexBufferInfos.getSize(); ++i)
    {
        m_vertexBufferInfos[i].m_lockedVertices = new hkMeshVertexBuffer::LockedVertices();
    }

    const int numElements = m_lockedElements.getSize();
    const int numVertices = input.m_numVertices < 0 ? m_numVertices - input.m_startVertex : input.m_numVertices;

    hkSort(m_lockedElements.begin(), m_lockedElements.getSize(), FUN_141f617d0);

    {
        LockedElement* start = m_lockedElements.begin();
        LockedElement* end = m_lockedElements.end();

        while (start < end)
        {
            int vertexBufferIndex = start->m_vertexBufferIndex;

            LockedElement* cur = start + 1;
            while (cur < end && cur->m_vertexBufferIndex == vertexBufferIndex)
            {
                cur++;
            }

            VertexBufferInfo& bufferInfo = m_vertexBufferInfos[vertexBufferIndex];
            const int numLockElements = int(cur - start);

            {
                hkMeshVertexBuffer::PartialLockInput partialInput;

                partialInput.m_numLockFlags = numLockElements;
                for (int i = 0; i < numLockElements; i++)
                {
                    partialInput.m_elementIndices[i] = start[i].m_elementIndex;
                    partialInput.m_lockFlags[i] = start[i].m_lockFlags;
                    start[i].m_lockedBufferIndex = hkUint8(i);
                }

                if (bufferInfo.m_lockedVertices == 0)
                {
                    bufferInfo.m_lockedVertices = new hkMeshVertexBuffer::LockedVertices();
                }

                hkMeshVertexBuffer::LockResult res = bufferInfo.m_vertexBuffer->partialLock(input, partialInput, *bufferInfo.m_lockedVertices);

                if (res != hkMeshVertexBuffer::RESULT_SUCCESS)
                {
                    _unlockVertexBuffers();
                    return res;
                }
            }

            bufferInfo.m_isLocked = true;

            start = cur;
        }
    }

    lockedOut.m_numBuffers = numElements;
    lockedOut.m_numVertices = numVertices;
    lockedOut.m_isInterleaved = false;

    hkVertexFormat emulateFormat;
    for (int i = 0; i < numElements; i++)
    {
        LockedElement& lockedElement = m_lockedElements[i];
        VertexBufferInfo& bufferInfo = m_vertexBufferInfos[lockedElement.m_vertexBufferIndex];

        hkMeshVertexBuffer::LockedVertices::Buffer& srcBuffer = bufferInfo.m_lockedVertices->m_buffers[lockedElement.m_lockedBufferIndex];
        hkMeshVertexBuffer::LockedVertices::Buffer& dstBuffer = lockedOut.m_buffers[lockedElement.m_outputBufferIndex];

        const hkVertexFormat::Element& srcElement = srcBuffer.m_element;
        const hkVertexFormat::Element& dstElement = m_vertexFormat.m_elements[lockedElement.m_vertexFormatIndex];

        if (dstElement.m_dataType != srcElement.m_dataType || dstElement.m_numValues != srcElement.m_numValues)
        {
            if ((srcElement.m_dataType == hkVertexFormat::TYPE_VECTOR4 && srcElement.m_numValues == 1 &&
                 dstElement.m_dataType == hkVertexFormat::TYPE_FLOAT32 && dstElement.m_numValues <= 4))
            {
                dstBuffer = srcBuffer;

                hkVertexFormat::Element& ele = dstBuffer.m_element;
                ele.m_dataType = dstElement.m_dataType;
                ele.m_numValues = dstElement.m_numValues;

                lockedElement.m_emulatedIndex = -1;
            }
            else
            {
                emulateFormat.addElement(dstElement);
                lockedElement.m_emulatedIndex = 0;

                dstBuffer.m_element = dstElement;
            }
        }
        else
        {
            dstBuffer = srcBuffer;
            lockedElement.m_emulatedIndex = -1;
        }
    }
    if (emulateFormat.m_numElements <= 0)
    {
        m_isLocked = true;
        return RESULT_SUCCESS;
    }

    emulateFormat.makeCanonicalOrder();
    m_lockedBuffer = new hkMemoryMeshVertexBuffer(emulateFormat, numVertices);
    m_lockedBuffer->removeReference();

    for (int i = 0; i < numElements; i++)
    {
        LockedElement& lockedElement = m_lockedElements[i];

        if (lockedElement.m_emulatedIndex >= 0)
        {
            const hkVertexFormat::Element& dstElement = m_vertexFormat.m_elements[lockedElement.m_vertexFormatIndex];
            lockedElement.m_emulatedIndex = hkInt8(emulateFormat.findElementIndex(dstElement.m_usage, dstElement.m_subUsage));

            hkMeshVertexBuffer::LockedVertices::Buffer dstBuffer;
            m_lockedBuffer->getLockedVerticesBuffer(lockedElement.m_emulatedIndex, dstBuffer);

            if ((lockedElement.m_lockFlags & hkMeshVertexBuffer::ACCESS_WRITE_DISCARD) == 0)
            {
                VertexBufferInfo& bufferInfo = m_vertexBufferInfos[lockedElement.m_vertexBufferIndex];
                hkMeshVertexBuffer::LockedVertices::Buffer& srcBuffer = bufferInfo.m_lockedVertices->m_buffers[lockedElement.m_lockedBufferIndex];

                hkMeshVertexBufferUtil::convert(srcBuffer, dstBuffer, numVertices);
            }

            hkMeshVertexBuffer::LockedVertices::Buffer& lockedBuffer = lockedOut.m_buffers[lockedElement.m_outputBufferIndex];
            lockedBuffer.m_start = dstBuffer.m_start;
            lockedBuffer.m_stride = dstBuffer.m_stride;
        }
    }

    m_isLocked = true;
    return RESULT_SUCCESS;
}
}   // namespace f4m_141f60120
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("hkSort")
