// src/f4staging/f4blk_142000000_2_f4_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x142002460
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_142002460 {
// src: rebuilt from the listing and PDB layouts; structure after Havok 2014 hkMeshVertexBuffer.h:215-290 and hkMeshVertexBufferUtil.h:105

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

class hkMeshVertexBuffer;
class hkMeshVertexBufferUtil;
struct hkVertexFormat;
struct hkVertexFormat
{
    struct Element;
    enum ComponentType {};   // enumerators are not in the PDB facts
    enum ComponentUsage {};   // enumerators are not in the PDB facts
    enum HintFlags {};   // enumerators are not in the PDB facts
    // Havok/common/geometryutilities/mesh/hkmeshvertexbuffer.h:111  (size 0x8)
    struct Element
    {
        hkEnum<hkVertexFormat::ComponentType,unsigned char> m_dataType;   // 0x0
        unsigned char m_numValues;   // 0x1
        hkEnum<hkVertexFormat::ComponentUsage,unsigned char> m_usage;   // 0x2
        unsigned char m_subUsage;   // 0x3
        hkFlags<hkVertexFormat::HintFlags,unsigned char> m_flags;   // 0x4
        unsigned char m_pad[3];   // 0x5
    };
    hkVertexFormat();   // callee 0x141ac79f0
    int findElementIndex(hkVertexFormat::ComponentUsage usage, int subUsage) const;   // callee 0x141ac7ba0
    hkVertexFormat::Element m_elements[32];   // 0x0
    int m_numElements;   // 0x100
};
class hkMeshVertexBufferUtil
{
public:
    static hkResult getElementVectorArray(hkMeshVertexBuffer * vertexBuffer, hkVertexFormat::ComponentUsage usage, int subUsage, hkArray<hkVector4f,hkContainerHeapAllocator> & vectorsOut);   // the target
};
class hkMeshVertexBuffer : public hkReferencedObject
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
	enum Flags { ACCESS_READ = 1, ACCESS_WRITE = 2, ACCESS_READ_WRITE = 3, ACCESS_WRITE_DISCARD = 4, ACCESS_ELEMENT_ARRAY = 8 };
	enum LockResult { RESULT_FAILURE = 0, RESULT_SUCCESS = 1, RESULT_IN_USE = 2 };
	struct LockInput
	{
		LockInput() : m_startVertex(0), m_numVertices(-1), m_noWait(false), m_contiguousAccess(false), m_lockFlags(ACCESS_READ_WRITE) {}
		int m_startVertex;
		int m_numVertices;
		hkBool m_noWait;
		hkBool m_contiguousAccess;
		int m_lockFlags;
	};
	struct PartialLockInput
	{
		PartialLockInput() {}
		int m_numLockFlags;
		int m_elementIndices[32];
		hkUint8 m_lockFlags[32];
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

hkResult hkMeshVertexBufferUtil::getElementVectorArray(hkMeshVertexBuffer* vertexBuffer, hkVertexFormat::ComponentUsage usage, int subUsage, hkArray<hkVector4f,hkContainerHeapAllocator>& vectorsOut)
{
	hkVertexFormat vertexFormat;
	vertexBuffer->getVertexFormat(vertexFormat);
	const int elementIndex = vertexFormat.findElementIndex(usage, subUsage);
	if (elementIndex < 0)
	{
		return HK_FAILURE;
	}
	hkMeshVertexBuffer::LockInput lockInput;
	hkMeshVertexBuffer::PartialLockInput partialLockInput;
	partialLockInput.m_numLockFlags = 1;
	partialLockInput.m_elementIndices[0] = elementIndex;
	partialLockInput.m_lockFlags[0] = hkMeshVertexBuffer::ACCESS_READ | hkMeshVertexBuffer::ACCESS_ELEMENT_ARRAY;
	hkMeshVertexBuffer::LockedVertices lockedVertices;
	if (vertexBuffer->partialLock(lockInput, partialLockInput, lockedVertices) != hkMeshVertexBuffer::RESULT_SUCCESS)
	{
		return HK_FAILURE;
	}
	vectorsOut.setSize(lockedVertices.m_numVertices);
	hkArray<hkFloat32, hkContainerTempAllocator> va;
	va.setSize(lockedVertices.m_numVertices * 4);
	vertexBuffer->getElementVectorArray(lockedVertices, 0, va.begin());
	for (int i = 0; i < lockedVertices.m_numVertices; i++)
	{
		vectorsOut[i].load<4, HK_IO_BYTE_ALIGNED>(&va[i * 4]);
	}
	vertexBuffer->unlock(lockedVertices);
	return HK_SUCCESS;
}

}   // namespace f4m_142002460
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
