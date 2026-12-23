// src/f4staging/f4blk_141e20000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141e2b600
namespace f4m_141e2b600 {
// src: PC_PDB_2019 0x141e2b600

extern "C" unsigned long DAT_145b02f18;
extern const char DAT_142e9bcc0[];   // "TtUpdate All Vertex Frames (T)"
extern const char DAT_142c630d0[];   // "Et"

class hkMonitorStream
{
public:
	struct Command
	{
		const char* m_commandAndMonitor;
	};

	struct TimerCommand : public Command
	{
		unsigned int m_time0;
		unsigned int m_time1;

		__forceinline void setTime()
		{
			m_time0 = static_cast<unsigned int>(__rdtsc());
		}
	};

	static __forceinline hkMonitorStream& __cdecl getInstance()
	{
		return *static_cast<hkMonitorStream*>(TlsGetValue(DAT_145b02f18));
	}

	__forceinline hkBool memoryAvailable() const
	{
		return m_end.val() < m_capacityMinus16.val();
	}

	__forceinline char* getEnd() const { return m_end.val(); }
	__forceinline void setEnd(char* p) { m_end = p; }

public:
	hkPadSpu<char*> m_start;
	hkPadSpu<char*> m_end;
	hkPadSpu<char*> m_capacity;
	hkPadSpu<char*> m_capacityMinus16;
	hkBool m_isBufferAllocatedOnTheHeap;
};

struct hclVectorBuffer
{
	void* m_bufferStart;
	hkUint32 m_numElements;
	hkUint8 m_stride;
	hkUint32 m_flags;
};

struct hclTriangleBuffer
{
	void* m_bufferStart;
	hkUint32 m_numElements;
	hkUint8 m_stride;
	hkBool m_use16BitsIndices;
};

class hclBuffer : public hkReferencedObject
{
public:
	hclVectorBuffer m_positions;
	hclTriangleBuffer m_triangles;
	hclVectorBuffer m_normals;
	hclVectorBuffer m_tangents;
	hclVectorBuffer m_biTangents;
	hkMatrix4f m_worldFromMesh;
	hkMatrix4f m_meshFromWorld;
	hkUint32 m_currentShadowIndex;
};

class hclOperator : public hkReferencedObject
{
public:
	const char* m_name;
	hkUint32 m_type;
};

class SimdVertexFrameUpdateInput
{
public:
	__forceinline SimdVertexFrameUpdateInput(const hclVectorBuffer& buffer)
		: m_buffer(buffer)
	{
	}

	__forceinline const hkVector4& getVertex(int index) const
	{
		const hkVector4* vertices = static_cast<const hkVector4*>(m_buffer.m_bufferStart);
		return *hkAddByteOffsetConst(vertices, index * m_buffer.m_stride);
	}

	hclVectorBuffer m_buffer;
};

class FloatVertexFrameUpdateInput
{
public:
	__forceinline FloatVertexFrameUpdateInput(const hclVectorBuffer& buffer)
		: m_buffer(buffer)
	{
	}

	__forceinline const hkVector4 getVertex(int index) const
	{
		hkVector4 v;
		v.load<4, HK_IO_NATIVE_ALIGNED>(hkAddByteOffsetConst(static_cast<const hkReal*>(m_buffer.m_bufferStart), index * m_buffer.m_stride));
		return v;
	}

	hclVectorBuffer m_buffer;
};

class FloatVertexFrameUpdateOutput
{
public:
	__forceinline FloatVertexFrameUpdateOutput(const hclVectorBuffer& buffer)
		: m_buffer(buffer)
	{
	}

	static __forceinline void store(hkUint8* p, const hkVector4& v)
	{
		v.store<3, HK_IO_NATIVE_ALIGNED>(reinterpret_cast<hkReal*>(p));
	}

	static __forceinline void store1(hkUint8*& data, hkUint32 stride, const hkVector4& v)
	{
		store(data, v);
		data += stride;
	}

	static __forceinline void store4(hkUint8*& data, hkUint32 stride, hkUint32 stride2, hkUint32 stride3, hkUint32 stride4, const hkVector4& v0, const hkVector4& v1, const hkVector4& v2, const hkVector4& v3)
	{
		hkUint8* next = data + stride4;
		hkMath::prefetch128(next + stride4);
		store(data, v0);
		store(data + stride, v1);
		store(data + stride2, v2);
		store(data + stride3, v3);
		data = next;
	}

	hclVectorBuffer m_buffer;
};

class SimdVertexFrameUpdateOutput
{
public:
	__forceinline SimdVertexFrameUpdateOutput(const hclVectorBuffer& buffer)
		: m_buffer(buffer)
	{
	}

	static __forceinline void store(hkUint8* p, const hkVector4& v)
	{
		_mm_store_ps(reinterpret_cast<hkReal*>(p), v.m_quad);
	}

	static __forceinline void store1(hkUint8*& data, hkUint32 stride, const hkVector4& v)
	{
		store(data, v);
		data += stride;
	}

	static __forceinline void store4(hkUint8*& data, hkUint32 stride, hkUint32 stride2, hkUint32 stride3, hkUint32 stride4, const hkVector4& v0, const hkVector4& v1, const hkVector4& v2, const hkVector4& v3)
	{
		hkUint8* next = data + stride4;
		hkMath::prefetch128(next + stride4);
		store(data, v0);
		store(data + stride, v1);
		store(data + stride2, v2);
		store(data + stride3, v3);
		data = next;
	}

	hclVectorBuffer m_buffer;
};

class hclUpdateAllVertexFramesOperator : public hclOperator
{
public:
	hkArray<hkUint16> m_vertToNormalID;
	hkArray<hkUint8> m_triangleFlips;
	hkArray<hkUint16> m_referenceVertices;
	hkArray<hkReal> m_tangentEdgeCosAngle;
	hkArray<hkReal> m_tangentEdgeSinAngle;
	hkArray<hkReal> m_biTangentFlip;
	hkUint32 m_bufferIdx;
	hkUint32 m_numUniqueNormalIDs;
	hkBool m_updateNormals;
	hkBool m_updateTangents;
	hkBool m_updateBiTangents;

protected:
	template <typename POSITIONS_INPUT, typename NORMALS_INPUT, typename TANGENTS_OUTPUT>
	void _execute_T(hclBuffer& meshInOut) const;
};

template <typename POSITIONS_INPUT, typename NORMALS_INPUT, typename TANGENTS_OUTPUT>
void hclUpdateAllVertexFramesOperator::_execute_T(hclBuffer& meshInOut) const
{
	{
		hkMonitorStream& mStream = hkMonitorStream::getInstance();
		if (mStream.memoryAvailable())
		{
			hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd());
			h->m_commandAndMonitor = DAT_142e9bcc0;
			h->setTime();
			mStream.setEnd(reinterpret_cast<char*>(h + 1));
		}
	}

	const int numVertices = meshInOut.m_positions.m_numElements;
	POSITIONS_INPUT positionsPlug(meshInOut.m_positions);
	NORMALS_INPUT normalsPlug(meshInOut.m_normals);
	const hkUint8* __restrict normals = static_cast<const hkUint8*>(normalsPlug.m_buffer.m_bufferStart);
	const hkUint8 normalsStride = normalsPlug.m_buffer.m_stride;
	const hkUint8 normalsStride2 = normalsStride * 2;
	const hkUint8 normalsStride3 = normalsStride * 3;
	const hkUint8 normalsStride4 = normalsStride * 4;
	TANGENTS_OUTPUT tangentsPlug(meshInOut.m_tangents);
	hkUint8* __restrict tangents = static_cast<hkUint8*>(tangentsPlug.m_buffer.m_bufferStart);
	const hkUint8 tangentsStride = tangentsPlug.m_buffer.m_stride;
	const hkUint32 tangentsStride2 = tangentsStride * 2;
	const hkUint32 tangentsStride3 = tangentsStride * 3;
	const hkUint32 tangentsStride4 = tangentsStride * 4;

	const hkReal* cosAngles = m_tangentEdgeCosAngle.begin();
	const hkReal* sinAngles = m_tangentEdgeSinAngle.begin();

	hkUint16 vertexIndex = 0;

	const int numBatches = numVertices >> 2;
	for (int b = 0; b < numBatches; ++b)
	{
		const hkUint8* nextNormals = normals + normalsStride4;
		hkMath::prefetch128(nextNormals + normalsStride4);
		hkVector4 normal0; normal0.load<4, HK_IO_NATIVE_ALIGNED>(reinterpret_cast<const hkReal*>(normals));
		hkVector4 normal1; normal1.load<4, HK_IO_NATIVE_ALIGNED>(reinterpret_cast<const hkReal*>(normals + normalsStride));
		hkVector4 normal2; normal2.load<4, HK_IO_NATIVE_ALIGNED>(reinterpret_cast<const hkReal*>(normals + normalsStride2));
		hkVector4 normal3; normal3.load<4, HK_IO_NATIVE_ALIGNED>(reinterpret_cast<const hkReal*>(normals + normalsStride3));

		const hkVector4 position0 = positionsPlug.getVertex(vertexIndex);
		const hkVector4 referencePosition0 = positionsPlug.getVertex(m_referenceVertices[vertexIndex]);
		vertexIndex++;
		const hkVector4 position1 = positionsPlug.getVertex(vertexIndex);
		const hkVector4 referencePosition1 = positionsPlug.getVertex(m_referenceVertices[vertexIndex]);
		vertexIndex++;
		const hkVector4 position2 = positionsPlug.getVertex(vertexIndex);
		const hkVector4 referencePosition2 = positionsPlug.getVertex(m_referenceVertices[vertexIndex]);
		vertexIndex++;
		const hkVector4 position3 = positionsPlug.getVertex(vertexIndex);
		const hkVector4 referencePosition3 = positionsPlug.getVertex(m_referenceVertices[vertexIndex]);
		vertexIndex++;
		hkVector4 edge0; edge0.setSub(referencePosition0, position0);
		hkVector4 edge1; edge1.setSub(referencePosition1, position1);
		hkVector4 edge2; edge2.setSub(referencePosition2, position2);
		hkVector4 edge3; edge3.setSub(referencePosition3, position3);

		const hkReal dot0 = normal0.dot3(edge0);
		hkVector4 proj0; proj0.setMul4(dot0, normal0);
		hkVector4 tangent0; tangent0.setSub(edge0, proj0);
		const hkReal dot1 = normal1.dot3(edge1);
		hkVector4 proj1; proj1.setMul4(dot1, normal1);
		hkVector4 tangent1; tangent1.setSub(edge1, proj1);
		const hkReal dot2 = normal2.dot3(edge2);
		hkVector4 proj2; proj2.setMul4(dot2, normal2);
		hkVector4 tangent2; tangent2.setSub(edge2, proj2);
		const hkReal dot3 = normal3.dot3(edge3);
		hkVector4 proj3; proj3.setMul4(dot3, normal3);
		hkVector4 tangent3; tangent3.setSub(edge3, proj3);

		tangent0.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
		tangent1.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
		tangent2.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
		tangent3.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();

		hkVector4 cross0; cross0.setCross(normal0, tangent0);
		hkVector4 cross1; cross1.setCross(normal1, tangent1);
		hkVector4 cross2; cross2.setCross(normal2, tangent2);
		hkVector4 cross3; cross3.setCross(normal3, tangent3);

		const hkReal* nextCosAngles = cosAngles + 4;
		const hkReal* nextSinAngles = sinAngles + 4;
		hkMath::prefetch128(nextCosAngles + 4);
		hkMath::prefetch128(nextSinAngles + 4);
		hkUint8* nextTangents = tangents + tangentsStride4;

		hkSimdReal sinAngle0; sinAngle0.load<1>(sinAngles + 0);
		const hkReal cosAngle0 = cosAngles[0];
		cross0.mul4(sinAngle0); cross0.addMul4(cosAngle0, tangent0);
		hkSimdReal sinAngle1; sinAngle1.load<1>(sinAngles + 1);
		const hkReal cosAngle1 = cosAngles[1];
		cross1.mul4(sinAngle1); cross1.addMul4(cosAngle1, tangent1);
		hkSimdReal sinAngle2; sinAngle2.load<1>(sinAngles + 2);
		const hkReal cosAngle2 = cosAngles[2];
		cross2.mul4(sinAngle2); cross2.addMul4(cosAngle2, tangent2);
		hkSimdReal sinAngle3; sinAngle3.load<1>(sinAngles + 3);
		const hkReal cosAngle3 = cosAngles[3];
		cross3.mul4(sinAngle3); cross3.addMul4(cosAngle3, tangent3);

		hkMath::prefetch128(nextTangents + tangentsStride4);
		hkUint8* __restrict output1 = tangents + tangentsStride;
		hkUint8* __restrict output2 = tangents + tangentsStride2;
		hkUint8* __restrict output3 = tangents + tangentsStride3;
		TANGENTS_OUTPUT::store(tangents, cross0);
		TANGENTS_OUTPUT::store(output1, cross1);
		TANGENTS_OUTPUT::store(output2, cross2);
		TANGENTS_OUTPUT::store(output3, cross3);
		normals = nextNormals;
		cosAngles = nextCosAngles;
		sinAngles = nextSinAngles;
		tangents = nextTangents;
	}

	const hkUint8 numLeft = hkUint8(numVertices) % 4;
	for (hkUint8 i = 0; i < numLeft; ++i)
	{
		const hkVector4 position = positionsPlug.getVertex(vertexIndex);
		const hkVector4 referencePosition = positionsPlug.getVertex(m_referenceVertices[vertexIndex]);
		vertexIndex++;
		hkVector4 edge; edge.setSub(referencePosition, position);
		hkVector4 normal; normal.load<4, HK_IO_NATIVE_ALIGNED>(reinterpret_cast<const hkReal*>(normals));
		const hkReal dot = normal.dot3(edge);
		hkVector4 proj; proj.setMul4(dot, normal);
		hkVector4 tangent; tangent.setSub(edge, proj);
		tangent.normalizeIfNotZero<3>();

		hkVector4 cross; cross.setCross(normal, tangent);
		const hkReal sinAngle = *sinAngles;
		const hkReal cosAngle = *cosAngles;
		cross.mul4(sinAngle); cross.addMul4(cosAngle, tangent);
		TANGENTS_OUTPUT::store(tangents, cross);
		normals += normalsStride;
		cosAngles++;
		sinAngles++;
		tangents += tangentsStride;
	}

	{
		hkMonitorStream& mStream = hkMonitorStream::getInstance();
		if (mStream.memoryAvailable())
		{
			hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd());
			h->m_commandAndMonitor = DAT_142c630d0;
			h->setTime();
			mStream.setEnd(reinterpret_cast<char*>(h + 1));
		}
	}
}

template void hclUpdateAllVertexFramesOperator::_execute_T<SimdVertexFrameUpdateInput, SimdVertexFrameUpdateInput, SimdVertexFrameUpdateOutput>(hclBuffer& meshInOut) const;
}   // namespace f4m_141e2b600

// @f4 0x141e2bd60
namespace f4m_141e2bd60 {
// src: PC_PDB_2019 0x141e2bd60

extern "C" unsigned long DAT_145b02f18;
extern const char DAT_142e9bcc0[];   // "TtUpdate All Vertex Frames (T)"
extern const char DAT_142c630d0[];   // "Et"

class hkMonitorStream
{
public:
	struct Command
	{
		const char* m_commandAndMonitor;
	};

	struct TimerCommand : public Command
	{
		unsigned int m_time0;
		unsigned int m_time1;

		__forceinline void setTime()
		{
			m_time0 = static_cast<unsigned int>(__rdtsc());
		}
	};

	static __forceinline hkMonitorStream& __cdecl getInstance()
	{
		return *static_cast<hkMonitorStream*>(TlsGetValue(DAT_145b02f18));
	}

	__forceinline hkBool memoryAvailable() const
	{
		return m_end.val() < m_capacityMinus16.val();
	}

	__forceinline char* getEnd() const { return m_end.val(); }
	__forceinline void setEnd(char* p) { m_end = p; }

public:
	hkPadSpu<char*> m_start;
	hkPadSpu<char*> m_end;
	hkPadSpu<char*> m_capacity;
	hkPadSpu<char*> m_capacityMinus16;
	hkBool m_isBufferAllocatedOnTheHeap;
};

struct hclVectorBuffer
{
	void* m_bufferStart;
	hkUint32 m_numElements;
	hkUint8 m_stride;
	hkUint32 m_flags;
};

struct hclTriangleBuffer
{
	void* m_bufferStart;
	hkUint32 m_numElements;
	hkUint8 m_stride;
	hkBool m_use16BitsIndices;
};

class hclBuffer : public hkReferencedObject
{
public:
	hclVectorBuffer m_positions;
	hclTriangleBuffer m_triangles;
	hclVectorBuffer m_normals;
	hclVectorBuffer m_tangents;
	hclVectorBuffer m_biTangents;
	hkMatrix4f m_worldFromMesh;
	hkMatrix4f m_meshFromWorld;
	hkUint32 m_currentShadowIndex;
};

class hclOperator : public hkReferencedObject
{
public:
	const char* m_name;
	hkUint32 m_type;
};

class SimdVertexFrameUpdateInput
{
public:
	__forceinline SimdVertexFrameUpdateInput(const hclVectorBuffer& buffer)
		: m_buffer(buffer)
	{
	}

	__forceinline const hkVector4& getVertex(int index) const
	{
		const hkVector4* vertices = static_cast<const hkVector4*>(m_buffer.m_bufferStart);
		return *hkAddByteOffsetConst(vertices, index * m_buffer.m_stride);
	}

	hclVectorBuffer m_buffer;
};

class FloatVertexFrameUpdateInput
{
public:
	__forceinline FloatVertexFrameUpdateInput(const hclVectorBuffer& buffer)
		: m_buffer(buffer)
	{
	}

	__forceinline const hkVector4 getVertex(int index) const
	{
		hkVector4 v;
		v.load<4, HK_IO_NATIVE_ALIGNED>(hkAddByteOffsetConst(static_cast<const hkReal*>(m_buffer.m_bufferStart), index * m_buffer.m_stride));
		return v;
	}

	hclVectorBuffer m_buffer;
};

class FloatVertexFrameUpdateOutput
{
public:
	__forceinline FloatVertexFrameUpdateOutput(const hclVectorBuffer& buffer)
		: m_buffer(buffer)
	{
	}

	static __forceinline void store(hkUint8* p, const hkVector4& v)
	{
		hkReal* ptr = reinterpret_cast<hkReal*>(p);
		v.store<3, HK_IO_NATIVE_ALIGNED>(ptr);
	}

	static __forceinline void store1(hkUint8*& data, hkUint32 stride, const hkVector4& v)
	{
		store(data, v);
		data += stride;
	}

	static __forceinline void store4(hkUint8*& data, hkUint32 stride, hkUint32 stride2, hkUint32 stride3, hkUint32 stride4, const hkVector4& v0, const hkVector4& v1, const hkVector4& v2, const hkVector4& v3)
	{
		hkUint8* next = data + stride4;
		hkMath::prefetch128(next + stride4);
		store(data, v0);
		store(data + stride, v1);
		store(data + stride2, v2);
		store(data + stride3, v3);
		data = next;
	}

	hclVectorBuffer m_buffer;
};

class SimdVertexFrameUpdateOutput
{
public:
	__forceinline SimdVertexFrameUpdateOutput(const hclVectorBuffer& buffer)
		: m_buffer(buffer)
	{
	}

	static __forceinline void store(hkUint8* p, const hkVector4& v)
	{
		*reinterpret_cast<hkVector4*>(p) = v;
	}

	static __forceinline void store1(hkUint8*& data, hkUint32 stride, const hkVector4& v)
	{
		store(data, v);
		data += stride;
	}

	static __forceinline void store4(hkUint8*& data, hkUint32 stride, hkUint32 stride2, hkUint32 stride3, hkUint32 stride4, const hkVector4& v0, const hkVector4& v1, const hkVector4& v2, const hkVector4& v3)
	{
		hkUint8* next = data + stride4;
		hkMath::prefetch128(next + stride4);
		store(data, v0);
		store(data + stride, v1);
		store(data + stride2, v2);
		store(data + stride3, v3);
		data = next;
	}

	hclVectorBuffer m_buffer;
};

class hclUpdateAllVertexFramesOperator : public hclOperator
{
public:
	hkArray<hkUint16> m_vertToNormalID;
	hkArray<hkUint8> m_triangleFlips;
	hkArray<hkUint16> m_referenceVertices;
	hkArray<hkReal> m_tangentEdgeCosAngle;
	hkArray<hkReal> m_tangentEdgeSinAngle;
	hkArray<hkReal> m_biTangentFlip;
	hkUint32 m_bufferIdx;
	hkUint32 m_numUniqueNormalIDs;
	hkBool m_updateNormals;
	hkBool m_updateTangents;
	hkBool m_updateBiTangents;

protected:
	template <typename POSITIONS_INPUT, typename NORMALS_INPUT, typename TANGENTS_OUTPUT>
	void _execute_T(hclBuffer& meshInOut) const;
};

template <typename POSITIONS_INPUT, typename NORMALS_INPUT, typename TANGENTS_OUTPUT>
void hclUpdateAllVertexFramesOperator::_execute_T(hclBuffer& meshInOut) const
{
	{
		hkMonitorStream& mStream = hkMonitorStream::getInstance();
		if (mStream.memoryAvailable())
		{
			hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd());
			h->m_commandAndMonitor = DAT_142e9bcc0;
			h->setTime();
			mStream.setEnd(reinterpret_cast<char*>(h + 1));
		}
	}

	const int numVertices = meshInOut.m_positions.m_numElements;
	POSITIONS_INPUT positionsPlug(meshInOut.m_positions);
	NORMALS_INPUT normalsPlug(meshInOut.m_normals);
	const hkUint8* __restrict normals = static_cast<const hkUint8*>(normalsPlug.m_buffer.m_bufferStart);
	const hkUint8 normalsStride = normalsPlug.m_buffer.m_stride;
	const hkUint8 normalsStride2 = normalsStride * 2;
	const hkUint8 normalsStride3 = normalsStride * 3;
	const hkUint8 normalsStride4 = normalsStride * 4;
	TANGENTS_OUTPUT tangentsPlug(meshInOut.m_tangents);
	hkUint8* __restrict tangents = static_cast<hkUint8*>(tangentsPlug.m_buffer.m_bufferStart);
	const hkUint8 tangentsStride = tangentsPlug.m_buffer.m_stride;
	const hkUint32 tangentsStride2 = tangentsStride * 2;
	const hkUint32 tangentsStride3 = tangentsStride * 3;
	const hkUint32 tangentsStride4 = tangentsStride * 4;

	const hkReal* cosAngles = m_tangentEdgeCosAngle.begin();
	const hkReal* sinAngles = m_tangentEdgeSinAngle.begin();

	hkUint16 vertexIndex = 0;

	const int numBatches = numVertices >> 2;
	for (int b = 0; b < numBatches; ++b)
	{
		const hkUint8* nextNormals = normals + normalsStride4;
		hkMath::prefetch128(nextNormals + normalsStride4);
		hkVector4 normal0; normal0.load<4, HK_IO_NATIVE_ALIGNED>(reinterpret_cast<const hkReal*>(normals));
		hkVector4 normal1; normal1.load<4, HK_IO_NATIVE_ALIGNED>(reinterpret_cast<const hkReal*>(normals + normalsStride));
		hkVector4 normal2; normal2.load<4, HK_IO_NATIVE_ALIGNED>(reinterpret_cast<const hkReal*>(normals + normalsStride2));
		hkVector4 normal3; normal3.load<4, HK_IO_NATIVE_ALIGNED>(reinterpret_cast<const hkReal*>(normals + normalsStride3));

		const hkVector4 position0 = positionsPlug.getVertex(vertexIndex);
		const hkVector4 referencePosition0 = positionsPlug.getVertex(m_referenceVertices[vertexIndex]);
		vertexIndex++;
		const hkVector4 position1 = positionsPlug.getVertex(vertexIndex);
		const hkVector4 referencePosition1 = positionsPlug.getVertex(m_referenceVertices[vertexIndex]);
		vertexIndex++;
		const hkVector4 position2 = positionsPlug.getVertex(vertexIndex);
		const hkVector4 referencePosition2 = positionsPlug.getVertex(m_referenceVertices[vertexIndex]);
		vertexIndex++;
		const hkVector4 position3 = positionsPlug.getVertex(vertexIndex);
		const hkVector4 referencePosition3 = positionsPlug.getVertex(m_referenceVertices[vertexIndex]);
		vertexIndex++;
		hkVector4 edge0; edge0.setSub(referencePosition0, position0);
		hkVector4 edge1; edge1.setSub(referencePosition1, position1);
		hkVector4 edge2; edge2.setSub(referencePosition2, position2);
		hkVector4 edge3; edge3.setSub(referencePosition3, position3);

		const hkReal dot0 = normal0.dot3(edge0);
		hkVector4 proj0; proj0.setMul4(dot0, normal0);
		hkVector4 tangent0; tangent0.setSub(edge0, proj0);
		const hkReal dot1 = normal1.dot3(edge1);
		hkVector4 proj1; proj1.setMul4(dot1, normal1);
		hkVector4 tangent1; tangent1.setSub(edge1, proj1);
		const hkReal dot2 = normal2.dot3(edge2);
		hkVector4 proj2; proj2.setMul4(dot2, normal2);
		hkVector4 tangent2; tangent2.setSub(edge2, proj2);
		const hkReal dot3 = normal3.dot3(edge3);
		hkVector4 proj3; proj3.setMul4(dot3, normal3);
		hkVector4 tangent3; tangent3.setSub(edge3, proj3);

		tangent0.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
		tangent1.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
		tangent2.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
		tangent3.normalize<3, HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();

		hkVector4 cross0; cross0.setCross(normal0, tangent0);
		hkVector4 cross1; cross1.setCross(normal1, tangent1);
		hkVector4 cross2; cross2.setCross(normal2, tangent2);
		hkVector4 cross3; cross3.setCross(normal3, tangent3);

		const hkReal* nextCosAngles = cosAngles + 4;
		const hkReal* nextSinAngles = sinAngles + 4;
		hkMath::prefetch128(nextCosAngles + 4);
		hkMath::prefetch128(nextSinAngles + 4);
		hkUint8* nextTangents = tangents + tangentsStride4;
		hkUint8* __restrict output2 = tangents + tangentsStride2;
		hkUint8* __restrict output3 = tangents + tangentsStride3;

		hkSimdReal sinAngle0; sinAngle0.load<1>(sinAngles + 0);
		const hkReal cosAngle0 = cosAngles[0];
		cross0.mul4(sinAngle0); cross0.addMul4(cosAngle0, tangent0);
		hkSimdReal sinAngle1; sinAngle1.load<1>(sinAngles + 1);
		const hkReal cosAngle1 = cosAngles[1];
		cross1.mul4(sinAngle1); cross1.addMul4(cosAngle1, tangent1);
		hkSimdReal sinAngle2; sinAngle2.load<1>(sinAngles + 2);
		const hkReal cosAngle2 = cosAngles[2];
		cross2.mul4(sinAngle2); cross2.addMul4(cosAngle2, tangent2);
		hkSimdReal sinAngle3; sinAngle3.load<1>(sinAngles + 3);
		const hkReal cosAngle3 = cosAngles[3];
		cross3.mul4(sinAngle3); cross3.addMul4(cosAngle3, tangent3);

		hkMath::prefetch128(nextTangents + tangentsStride4);
		hkUint8* __restrict output1 = tangents + tangentsStride;
		TANGENTS_OUTPUT::store(tangents, cross0);
		TANGENTS_OUTPUT::store(output1, cross1);
		TANGENTS_OUTPUT::store(output2, cross2);
		TANGENTS_OUTPUT::store(output3, cross3);
		normals = nextNormals;
		cosAngles = nextCosAngles;
		sinAngles = nextSinAngles;
		tangents = nextTangents;
	}

	const hkUint8 numLeft = hkUint8(numVertices) % 4;
	for (hkUint8 i = 0; i < numLeft; ++i)
	{
		const hkVector4 position = positionsPlug.getVertex(vertexIndex);
		const hkVector4 referencePosition = positionsPlug.getVertex(m_referenceVertices[vertexIndex]);
		vertexIndex++;
		hkVector4 edge; edge.setSub(referencePosition, position);
		hkVector4 normal; normal.load<4, HK_IO_NATIVE_ALIGNED>(reinterpret_cast<const hkReal*>(normals));
		const hkReal dot = normal.dot3(edge);
		hkVector4 proj; proj.setMul4(dot, normal);
		hkVector4 tangent; tangent.setSub(edge, proj);
		tangent.normalizeIfNotZero<3>();

		hkVector4 cross; cross.setCross(normal, tangent);
		const hkReal sinAngle = *sinAngles;
		const hkReal cosAngle = *cosAngles;
		cross.mul4(sinAngle); cross.addMul4(cosAngle, tangent);
		TANGENTS_OUTPUT::store(tangents, cross);
		normals += normalsStride;
		cosAngles++;
		sinAngles++;
		tangents += tangentsStride;
	}

	{
		hkMonitorStream& mStream = hkMonitorStream::getInstance();
		if (mStream.memoryAvailable())
		{
			hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(mStream.getEnd());
			h->m_commandAndMonitor = DAT_142c630d0;
			h->setTime();
			mStream.setEnd(reinterpret_cast<char*>(h + 1));
		}
	}
}

template void hclUpdateAllVertexFramesOperator::_execute_T<SimdVertexFrameUpdateInput, FloatVertexFrameUpdateInput, FloatVertexFrameUpdateOutput>(hclBuffer& meshInOut) const;
}   // namespace f4m_141e2bd60
