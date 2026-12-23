// src/f4staging/f4blk_141e60000_6_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141e66050
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141e66050 {
// src: PC_PDB_2019 0x141e66050
#define HK_DISABLE_MATH_CONSTRUCTORS

extern "C" {
	__declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
	extern unsigned long DAT_145b02f18;
}

class hkMonitorStream
{
public:
	static __forceinline hkMonitorStream* getInstancePtr()
	{
		return static_cast<hkMonitorStream*>(TlsGetValue(DAT_145b02f18));
	}

	__forceinline char* getEnd() { return m_end; }
	__forceinline char* getCapacityMinus16() { return m_capacityMinus16; }
	__forceinline hkBool memoryAvailable() { return getEnd() < getCapacityMinus16(); }
	__forceinline void setEnd(char* ptr) { m_end = ptr; }

	hkPadSpu<char*> m_start;
	hkPadSpu<char*> m_end;
	hkPadSpu<char*> m_capacity;
	hkPadSpu<char*> m_capacityMinus16;
	hkBool m_isBufferAllocatedOnTheHeap;

	typedef hkUint32 TimerValue;

	struct Command
	{
		const char* m_commandAndMonitor;
	};

	struct TimerCommand : public Command
	{
		TimerValue m_time0;
		TimerValue m_time1;

		__forceinline void setTime()
		{
			m_time0 = static_cast<hkUint32>(__rdtsc());
		}
	};
};

class hkTimeFunctionHelper
{
public:
	__forceinline hkTimeFunctionHelper(hkMonitorStream* ptr) : m_streamPtr(ptr) {}
	__forceinline ~hkTimeFunctionHelper()
	{
		if (m_streamPtr->memoryAvailable())
		{
			hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>(m_streamPtr->getEnd());
			h->m_commandAndMonitor = "Et";
			h->setTime();
			m_streamPtr->setEnd(reinterpret_cast<char*>(h + 1));
		}
	}
	hkMonitorStream* m_streamPtr;
};

static __forceinline void hkTimerBeginBoneSpace(hkMonitorStream& stream)
{
	if (stream.memoryAvailable())
	{
		hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>(stream.getEnd());
		h->m_commandAndMonitor = "TtBone Space Deformer";
		h->setTime();
		stream.setEnd(reinterpret_cast<char*>(h + 1));
	}
}

struct hclVectorBuffer
{
	void* m_bufferStart;
	unsigned int m_numElements;
	unsigned char m_stride;
	unsigned int m_flags;
};

struct hclTriangleBuffer
{
	const void* m_bufferStart;
	unsigned int m_numElements;
	unsigned char m_stride;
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
	unsigned int m_currentShadowIndex;
};

namespace hclNSBoneSpaceDeformer
{
	struct IgnoreComponent
	{
		struct BlendData
		{
			__forceinline void transform(const hkMatrix4f&) {}
		};

		struct VertexData
		{
			__forceinline void initBlend() {}
			__forceinline void blend(BlendData&) {}
		};

		__forceinline IgnoreComponent(const hclVectorBuffer&, unsigned short, unsigned short) {}
		__forceinline void store(unsigned int, const hkVector4f&) const {}
		__forceinline void store(unsigned int, BlendData&) const {}
		__forceinline void store(unsigned int, VertexData&) const {}
		__forceinline void nextBatch() {}
	};

	struct BaseComponent
	{
		struct BlendData
		{
			hkVector4f m_component;

			__forceinline void transform(const hkMatrix4f& m)
			{
				m.transformDirection(m_component, m_component);
			}
		};

		struct VertexData
		{
			hkVector4f m_blendValue;

			__forceinline void initBlend()
			{
				m_blendValue.setZero();
			}

			__forceinline void blend(BlendData& blendData)
			{
				m_blendValue.add(blendData.m_component);
			}
		};
	};

	struct PackedBlockData
	{
		const hkPackedVector3* m_currentPacked;

		__forceinline PackedBlockData(const hkPackedVector3* packed) : m_currentPacked(packed) {}
		__forceinline void next() { ++m_currentPacked; }
		__forceinline void unpack(IgnoreComponent::BlendData&) {}
		__forceinline void unpack(BaseComponent::BlendData& blendData)
		{
			m_currentPacked->unpack(blendData.m_component);
		}
	};

	struct UnpackedBlockData
	{
		const hkVector4f* m_currentUnpacked;

		__forceinline UnpackedBlockData(const hkVector4f* unpacked) : m_currentUnpacked(unpacked) {}
		__forceinline void next() { ++m_currentUnpacked; }
		__forceinline void unpack(IgnoreComponent::BlendData&) {}
		__forceinline void unpack(BaseComponent::BlendData& blendData)
		{
			blendData.m_component = *m_currentUnpacked;
		}
	};

	struct SIMDComponent : public BaseComponent
	{
		const hclVectorBuffer& m_vectorBuffer;

		__forceinline SIMDComponent(const hclVectorBuffer& buffer, unsigned short, unsigned short)
			: m_vectorBuffer(buffer) {}

		__forceinline void store(unsigned int vertexIndex, VertexData& vertexData) const
		{
			*hkAddByteOffset(static_cast<hkVector4f*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride) = vertexData.m_blendValue;
		}

		__forceinline void store(unsigned int vertexIndex, BlendData& blendData) const
		{
			*hkAddByteOffset(static_cast<hkVector4f*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride) = blendData.m_component;
		}

		__forceinline void store(unsigned int vertexIndex, const hkVector4f& v) const
		{
			*hkAddByteOffset(static_cast<hkVector4f*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride) = v;
		}

		__forceinline void nextBatch() {}
	};

	struct FloatComponent : public BaseComponent
	{
		const hclVectorBuffer& m_vectorBuffer;

		__forceinline FloatComponent(const hclVectorBuffer& buffer, unsigned short, unsigned short)
			: m_vectorBuffer(buffer) {}

		__forceinline void store(unsigned int vertexIndex, VertexData& vertexData) const
		{
			vertexData.m_blendValue.store<3, HK_IO_NATIVE_ALIGNED>(hkAddByteOffset(static_cast<hkFloat32*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride));
		}

		__forceinline void store(unsigned int vertexIndex, BlendData& blendData) const
		{
			blendData.m_component.store<3, HK_IO_NATIVE_ALIGNED>(hkAddByteOffset(static_cast<hkFloat32*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride));
		}

		__forceinline void store(unsigned int vertexIndex, const hkVector4f& v) const
		{
			v.store<3, HK_IO_NATIVE_ALIGNED>(hkAddByteOffset(static_cast<hkFloat32*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride));
		}

		__forceinline void nextBatch() {}
	};
}

class hclBoneSpaceDeformer
{
public:
	struct OneBlendEntryBlock
	{
		enum { NUM_VERTICES = 16, NUM_BONES = 1 };
		unsigned short m_vertexIndices[16];
		unsigned short m_boneIndices[16];
	};

	struct TwoBlendEntryBlock
	{
		enum { NUM_VERTICES = 8, NUM_BONES = 2 };
		unsigned short m_vertexIndices[8];
		unsigned short m_boneIndices[16];
	};

	struct ThreeBlendEntryBlock
	{
		enum { NUM_VERTICES = 5, NUM_BONES = 3 };
		unsigned short m_vertexIndices[5];
		unsigned short m_boneIndices[15];
		unsigned char m_padding[8];
	};

	struct FourBlendEntryBlock
	{
		enum { NUM_VERTICES = 4, NUM_BONES = 4 };
		unsigned short m_vertexIndices[4];
		unsigned short m_boneIndices[16];
		unsigned char m_padding[8];
	};

	struct LocalBlockPN
	{
		hkVector4f m_localPosition[16];
		hkPackedVector3 m_localNormal[16];
	};

	static __forceinline const hkPackedVector3* getLocalNormal(const LocalBlockPN* b) { return b->m_localNormal; }
	static __forceinline const hkPackedVector3* getLocalTangent(const LocalBlockPN*) { return 0; }
	static __forceinline const hkPackedVector3* getLocalBiTangent(const LocalBlockPN*) { return 0; }

	hkArray<FourBlendEntryBlock, hkContainerHeapAllocator> m_fourBlendEntries;
	hkArray<ThreeBlendEntryBlock, hkContainerHeapAllocator> m_threeBlendEntries;
	hkArray<TwoBlendEntryBlock, hkContainerHeapAllocator> m_twoBlendEntries;
	hkArray<OneBlendEntryBlock, hkContainerHeapAllocator> m_oneBlendEntries;
	hkArray<unsigned char, hkContainerHeapAllocator> m_controlBytes;
	unsigned short m_startVertexIndex;
	unsigned short m_endVertexIndex;
	unsigned short m_batchSizeSpu;
	hkBool m_partialWrite;

	template <typename LOCAL_BLOCK, typename BLOCK_DATA, typename POS_COMP, typename NORM_COMP, typename TANG_COMP, typename BITANG_COMP, typename ENTRY_BLOCK>
	static __forceinline void _boneSpaceDeformBlock(
		const LOCAL_BLOCK* currentBlendValues,
		const ENTRY_BLOCK* currentBlendBlock,
		const hkMatrix4f* compositeMatrices,
		const POS_COMP& positionAccess,
		const NORM_COMP& normalAccess,
		const TANG_COMP& tangentAccess,
		const BITANG_COMP& biTangentAccess)
	{
		hkMath::prefetch128(currentBlendBlock);
		const hkVector4f* localPosition = currentBlendValues->m_localPosition;
		BLOCK_DATA normalBlock(getLocalNormal(currentBlendValues));
		BLOCK_DATA tangentBlock(getLocalTangent(currentBlendValues));
		BLOCK_DATA biTangentBlock(getLocalBiTangent(currentBlendValues));
		const hkUint16* boneIndices = currentBlendBlock->m_boneIndices;
		for (int i = 0; i < ENTRY_BLOCK::NUM_VERTICES; ++i)
		{
			const unsigned int vertexIndex = currentBlendBlock->m_vertexIndices[i];
			hkVector4f position;
			position.setZero();
			typename NORM_COMP::VertexData normal;
			normal.initBlend();
			typename TANG_COMP::VertexData tangent;
			tangent.initBlend();
			typename BITANG_COMP::VertexData biTangent;
			biTangent.initBlend();
			for (int j = 0; j < ENTRY_BLOCK::NUM_BONES; ++j)
			{
				const hkMatrix4f& m = compositeMatrices[*boneIndices];
				typename NORM_COMP::BlendData normalBlend;
				normalBlock.unpack(normalBlend);
				typename TANG_COMP::BlendData tangentBlend;
				tangentBlock.unpack(tangentBlend);
				typename BITANG_COMP::BlendData biTangentBlend;
				biTangentBlock.unpack(biTangentBlend);
				hkVector4f posTransformed;
				m.multiplyVector(*localPosition, posTransformed);
				normalBlend.transform(m);
				tangentBlend.transform(m);
				biTangentBlend.transform(m);
				position.add(posTransformed);
				normal.blend(normalBlend);
				tangent.blend(tangentBlend);
				biTangent.blend(biTangentBlend);
				++localPosition;
				normalBlock.next();
				tangentBlock.next();
				biTangentBlock.next();
				++boneIndices;
			}
			positionAccess.store(vertexIndex, position);
			normalAccess.store(vertexIndex, normal);
			tangentAccess.store(vertexIndex, tangent);
			biTangentAccess.store(vertexIndex, biTangent);
		}
	}

	template <typename LOCAL_BLOCK, typename BLOCK_DATA, typename POS_COMP, typename NORM_COMP, typename TANG_COMP, typename BITANG_COMP>
	static __forceinline void _boneSpaceDeformOneBlendBlock(
		const LOCAL_BLOCK* currentBlendValues,
		const OneBlendEntryBlock* current1BlendBlock,
		const hkMatrix4f* compositeMatrices,
		const POS_COMP& positionAccess,
		const NORM_COMP& normalAccess,
		const TANG_COMP& tangentAccess,
		const BITANG_COMP& biTangentAccess)
	{
		hkMath::prefetch128(current1BlendBlock);
		const hkVector4f* localPosition = currentBlendValues->m_localPosition;
		BLOCK_DATA normalBlock(getLocalNormal(currentBlendValues));
		BLOCK_DATA tangentBlock(getLocalTangent(currentBlendValues));
		BLOCK_DATA biTangentBlock(getLocalBiTangent(currentBlendValues));
		const hkUint16* boneIndices = current1BlendBlock->m_boneIndices;
		for (int i = 0; i < 16; ++i)
		{
			const unsigned int vertexIndex = current1BlendBlock->m_vertexIndices[i];
			const hkMatrix4f& m = compositeMatrices[*boneIndices];
			typename NORM_COMP::BlendData normalBlend;
			normalBlock.unpack(normalBlend);
			typename TANG_COMP::BlendData tangentBlend;
			tangentBlock.unpack(tangentBlend);
			typename BITANG_COMP::BlendData biTangentBlend;
			biTangentBlock.unpack(biTangentBlend);
			hkVector4f posTransformed;
			m.multiplyVector(*localPosition, posTransformed);
			normalBlend.transform(m);
			tangentBlend.transform(m);
			biTangentBlend.transform(m);
			++localPosition;
			normalBlock.next();
			tangentBlock.next();
			biTangentBlock.next();
			++boneIndices;
			positionAccess.store(vertexIndex, posTransformed);
			normalAccess.store(vertexIndex, normalBlend);
			tangentAccess.store(vertexIndex, tangentBlend);
			biTangentAccess.store(vertexIndex, biTangentBlend);
		}
	}

	template <typename LOCAL_BLOCK, typename BLOCK_DATA, typename POS_COMP, typename NORM_COMP, typename TANG_COMP, typename BITANG_COMP>
	void _boneSpaceDeformCpu(
		const LOCAL_BLOCK* currentBlendValues,
		const hkMatrix4f* compositeMatrices,
		const hclBuffer& bufferOut) const;
};

template <>
void hclBoneSpaceDeformer::_boneSpaceDeformCpu<
	hclBoneSpaceDeformer::LocalBlockPN,
	hclNSBoneSpaceDeformer::PackedBlockData,
	hclNSBoneSpaceDeformer::SIMDComponent,
	hclNSBoneSpaceDeformer::FloatComponent,
	hclNSBoneSpaceDeformer::IgnoreComponent,
	hclNSBoneSpaceDeformer::IgnoreComponent>(
	const hclBoneSpaceDeformer::LocalBlockPN* currentBlendValues,
	const hkMatrix4f* compositeMatrices,
	const hclBuffer& bufferOut) const
{
	typedef hclBoneSpaceDeformer::LocalBlockPN LOCAL_BLOCK;
	typedef hclNSBoneSpaceDeformer::PackedBlockData BLOCK_DATA;
	typedef hclNSBoneSpaceDeformer::SIMDComponent POS_COMP;
	typedef hclNSBoneSpaceDeformer::FloatComponent NORM_COMP;
	typedef hclNSBoneSpaceDeformer::IgnoreComponent TANG_COMP;
	typedef hclNSBoneSpaceDeformer::IgnoreComponent BITANG_COMP;
	hkMonitorStream* _timerStreamPtr = hkMonitorStream::getInstancePtr();
	hkTimerBeginBoneSpace(*_timerStreamPtr);
	hkTimeFunctionHelper _timerHelper(_timerStreamPtr);

	const hkUint8* controlByte = m_controlBytes.begin();
	const FourBlendEntryBlock* current4BlendBlock = m_fourBlendEntries.begin();
	const ThreeBlendEntryBlock* current3BlendBlock = m_threeBlendEntries.begin();
	const TwoBlendEntryBlock* current2BlendBlock = m_twoBlendEntries.begin();
	const OneBlendEntryBlock* current1BlendBlock = m_oneBlendEntries.begin();

	const int numBlocks = m_controlBytes.getSize();
	POS_COMP positionAccess(bufferOut.m_positions, m_startVertexIndex, m_batchSizeSpu);
	NORM_COMP normalAccess(bufferOut.m_normals, m_startVertexIndex, m_batchSizeSpu);
	TANG_COMP tangentAccess(bufferOut.m_tangents, m_startVertexIndex, m_batchSizeSpu);
	BITANG_COMP biTangentAccess(bufferOut.m_biTangents, m_startVertexIndex, m_batchSizeSpu);

	for (int i = 0; i < numBlocks; ++i)
	{
		hkMath::forcePrefetch<256>(currentBlendValues + 1);
		switch (*controlByte)
		{
		case 0:
			_boneSpaceDeformBlock<LOCAL_BLOCK, BLOCK_DATA, POS_COMP, NORM_COMP, TANG_COMP, BITANG_COMP>(
				currentBlendValues, current4BlendBlock, compositeMatrices, positionAccess, normalAccess, tangentAccess, biTangentAccess);
			++currentBlendValues;
			hkMath::forcePrefetch<256>(++current4BlendBlock);
			break;
		case 1:
			_boneSpaceDeformBlock<LOCAL_BLOCK, BLOCK_DATA, POS_COMP, NORM_COMP, TANG_COMP, BITANG_COMP>(
				currentBlendValues, current3BlendBlock, compositeMatrices, positionAccess, normalAccess, tangentAccess, biTangentAccess);
			++currentBlendValues;
			hkMath::forcePrefetch<256>(++current3BlendBlock);
			break;
		case 2:
			_boneSpaceDeformBlock<LOCAL_BLOCK, BLOCK_DATA, POS_COMP, NORM_COMP, TANG_COMP, BITANG_COMP>(
				currentBlendValues, current2BlendBlock, compositeMatrices, positionAccess, normalAccess, tangentAccess, biTangentAccess);
			++currentBlendValues;
			hkMath::forcePrefetch<256>(++current2BlendBlock);
			break;
		case 3:
			_boneSpaceDeformOneBlendBlock<LOCAL_BLOCK, BLOCK_DATA, POS_COMP, NORM_COMP, TANG_COMP, BITANG_COMP>(
				currentBlendValues, current1BlendBlock, compositeMatrices, positionAccess, normalAccess, tangentAccess, biTangentAccess);
			++currentBlendValues;
			hkMath::forcePrefetch<256>(++current1BlendBlock);
			break;
		case 4:
			positionAccess.nextBatch();
			normalAccess.nextBatch();
			tangentAccess.nextBatch();
			biTangentAccess.nextBatch();
			break;
		default:
			break;
		}
		++controlByte;
	}
}
}   // namespace f4m_141e66050
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e66750
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141e66750 {
// src: PC_PDB_2019 0x141e66750
#define HK_DISABLE_MATH_CONSTRUCTORS

extern "C" {
	__declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
	extern unsigned long DAT_145b02f18;
}

class hkMonitorStream
{
public:
	static __forceinline hkMonitorStream* getInstancePtr()
	{
		return static_cast<hkMonitorStream*>(TlsGetValue(DAT_145b02f18));
	}

	__forceinline char* getEnd() { return m_end; }
	__forceinline char* getCapacityMinus16() { return m_capacityMinus16; }
	__forceinline hkBool memoryAvailable() { return getEnd() < getCapacityMinus16(); }
	__forceinline void setEnd(char* ptr) { m_end = ptr; }

	hkPadSpu<char*> m_start;
	hkPadSpu<char*> m_end;
	hkPadSpu<char*> m_capacity;
	hkPadSpu<char*> m_capacityMinus16;
	hkBool m_isBufferAllocatedOnTheHeap;

	typedef hkUint32 TimerValue;

	struct Command
	{
		const char* m_commandAndMonitor;
	};

	struct TimerCommand : public Command
	{
		TimerValue m_time0;
		TimerValue m_time1;

		__forceinline void setTime()
		{
			m_time0 = static_cast<hkUint32>(__rdtsc());
		}
	};
};

class hkTimeFunctionHelper
{
public:
	__forceinline hkTimeFunctionHelper(hkMonitorStream* ptr) : m_streamPtr(ptr) {}
	__forceinline ~hkTimeFunctionHelper()
	{
		if (m_streamPtr->memoryAvailable())
		{
			hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>(m_streamPtr->getEnd());
			h->m_commandAndMonitor = "Et";
			h->setTime();
			m_streamPtr->setEnd(reinterpret_cast<char*>(h + 1));
		}
	}
	hkMonitorStream* m_streamPtr;
};

static __forceinline void hkTimerBeginBoneSpace(hkMonitorStream& stream)
{
	if (stream.memoryAvailable())
	{
		hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>(stream.getEnd());
		h->m_commandAndMonitor = "TtBone Space Deformer";
		h->setTime();
		stream.setEnd(reinterpret_cast<char*>(h + 1));
	}
}

struct hclVectorBuffer
{
	void* m_bufferStart;
	unsigned int m_numElements;
	unsigned char m_stride;
	unsigned int m_flags;
};

struct hclTriangleBuffer
{
	const void* m_bufferStart;
	unsigned int m_numElements;
	unsigned char m_stride;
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
	unsigned int m_currentShadowIndex;
};

struct hclBufferUtils
{
	static __forceinline hkVector4f& accessVectorSIMD(const hclVectorBuffer& buffer, unsigned int index)
	{
		return *hkAddByteOffset(static_cast<hkVector4f*>(buffer.m_bufferStart), index * buffer.m_stride);
	}
	static __forceinline void setVector(const hclVectorBuffer& buffer, unsigned int index, const hkVector4f& v)
	{
		hkFloat32* ptr = hkAddByteOffset(static_cast<hkFloat32*>(buffer.m_bufferStart), index * buffer.m_stride);
		v.store<3, HK_IO_NATIVE_ALIGNED>(ptr);
	}
};

namespace hclNSBoneSpaceDeformer
{
	struct IgnoreComponent
	{
		struct BlendData
		{
			__forceinline void transform(const hkMatrix4f&) {}
		};

		struct VertexData
		{
			__forceinline void initBlend() {}
			__forceinline void blend(BlendData&) {}
		};

		__forceinline IgnoreComponent(const hclVectorBuffer&, unsigned short, unsigned short) {}
		__forceinline void store(unsigned int, const hkVector4f&) const {}
		__forceinline void store(unsigned int, BlendData&) const {}
		__forceinline void store(unsigned int, VertexData&) const {}
		__forceinline void nextBatch() {}
	};

	struct BaseComponent
	{
		struct BlendData
		{
			hkVector4f m_component;

			__forceinline void transform(const hkMatrix4f& m)
			{
				m.transformDirection(m_component, m_component);
			}
		};

		struct VertexData
		{
			hkVector4f m_blendValue;

			__forceinline void initBlend()
			{
				m_blendValue.setZero();
			}

			__forceinline void blend(BlendData& blendData)
			{
				m_blendValue.add(blendData.m_component);
			}
		};
	};

	struct PackedBlockData
	{
		const hkPackedVector3* m_currentPacked;

		__forceinline PackedBlockData(const hkPackedVector3* packed) : m_currentPacked(packed) {}
		__forceinline void next() { ++m_currentPacked; }
		__forceinline void unpack(IgnoreComponent::BlendData&) {}
		__forceinline void unpack(BaseComponent::BlendData& blendData)
		{
			m_currentPacked->unpack(blendData.m_component);
		}
	};

	struct UnpackedBlockData
	{
		const hkVector4f* m_currentUnpacked;

		__forceinline UnpackedBlockData(const hkVector4f* unpacked) : m_currentUnpacked(unpacked) {}
		__forceinline void next() { ++m_currentUnpacked; }
		__forceinline void unpack(IgnoreComponent::BlendData&) {}
		__forceinline void unpack(BaseComponent::BlendData& blendData)
		{
			blendData.m_component = *m_currentUnpacked;
		}
	};

	struct SIMDComponent : public BaseComponent
	{
		const hclVectorBuffer& m_vectorBuffer;

		__forceinline SIMDComponent(const hclVectorBuffer& buffer, unsigned short, unsigned short)
			: m_vectorBuffer(buffer) {}

		__forceinline void store(unsigned int vertexIndex, VertexData& vertexData) const
		{
			hclBufferUtils::accessVectorSIMD(m_vectorBuffer, vertexIndex) = vertexData.m_blendValue;
		}

		__forceinline void store(unsigned int vertexIndex, BlendData& blendData) const
		{
			hclBufferUtils::accessVectorSIMD(m_vectorBuffer, vertexIndex) = blendData.m_component;
		}

		__forceinline void store(unsigned int vertexIndex, const hkVector4f& v) const
		{
			hclBufferUtils::accessVectorSIMD(m_vectorBuffer, vertexIndex) = v;
		}

		__forceinline void nextBatch() {}
	};

	struct FloatComponent : public BaseComponent
	{
		const hclVectorBuffer& m_vectorBuffer;

		__forceinline FloatComponent(const hclVectorBuffer& buffer, unsigned short, unsigned short)
			: m_vectorBuffer(buffer) {}

		__forceinline void store(unsigned int vertexIndex, VertexData& vertexData) const
		{
			hclBufferUtils::setVector(m_vectorBuffer, vertexIndex, vertexData.m_blendValue);
		}

		__forceinline void store(unsigned int vertexIndex, BlendData& blendData) const
		{
			hclBufferUtils::setVector(m_vectorBuffer, vertexIndex, blendData.m_component);
		}

		__forceinline void store(unsigned int vertexIndex, const hkVector4f& v) const
		{
			hclBufferUtils::setVector(m_vectorBuffer, vertexIndex, v);
		}

		__forceinline void nextBatch() {}
	};
}

class hclBoneSpaceDeformer
{
public:
	struct OneBlendEntryBlock
	{
		enum { NUM_VERTICES = 16, NUM_BONES = 1 };
		unsigned short m_vertexIndices[16];
		unsigned short m_boneIndices[16];
	};

	struct TwoBlendEntryBlock
	{
		enum { NUM_VERTICES = 8, NUM_BONES = 2 };
		unsigned short m_vertexIndices[8];
		unsigned short m_boneIndices[16];
	};

	struct ThreeBlendEntryBlock
	{
		enum { NUM_VERTICES = 5, NUM_BONES = 3 };
		unsigned short m_vertexIndices[5];
		unsigned short m_boneIndices[15];
		unsigned char m_padding[8];
	};

	struct FourBlendEntryBlock
	{
		enum { NUM_VERTICES = 4, NUM_BONES = 4 };
		unsigned short m_vertexIndices[4];
		unsigned short m_boneIndices[16];
		unsigned char m_padding[8];
	};

	struct LocalBlockUnpackedPN
	{
		hkVector4f m_localPosition[16];
		hkVector4f m_localNormal[16];
	};

	static __forceinline const hkVector4f* getLocalNormal(const LocalBlockUnpackedPN* b) { return b->m_localNormal; }
	static __forceinline const hkVector4f* getLocalTangent(const LocalBlockUnpackedPN*) { return 0; }
	static __forceinline const hkVector4f* getLocalBiTangent(const LocalBlockUnpackedPN*) { return 0; }

	hkArray<FourBlendEntryBlock, hkContainerHeapAllocator> m_fourBlendEntries;
	hkArray<ThreeBlendEntryBlock, hkContainerHeapAllocator> m_threeBlendEntries;
	hkArray<TwoBlendEntryBlock, hkContainerHeapAllocator> m_twoBlendEntries;
	hkArray<OneBlendEntryBlock, hkContainerHeapAllocator> m_oneBlendEntries;
	hkArray<unsigned char, hkContainerHeapAllocator> m_controlBytes;
	unsigned short m_startVertexIndex;
	unsigned short m_endVertexIndex;
	unsigned short m_batchSizeSpu;
	hkBool m_partialWrite;

	template <typename LOCAL_BLOCK, typename BLOCK_DATA, typename POS_COMP, typename NORM_COMP, typename TANG_COMP, typename BITANG_COMP, typename ENTRY_BLOCK>
	static __forceinline void _boneSpaceDeformBlock(
		const LOCAL_BLOCK* currentBlendValues,
		const ENTRY_BLOCK* currentBlendBlock,
		const hkMatrix4f* compositeMatrices,
		const POS_COMP& positionAccess,
		const NORM_COMP& normalAccess,
		const TANG_COMP& tangentAccess,
		const BITANG_COMP& biTangentAccess)
	{
		hkMath::prefetch128(currentBlendBlock);
		const hkVector4f* localPosition = currentBlendValues->m_localPosition;
		BLOCK_DATA normalBlock(getLocalNormal(currentBlendValues));
		BLOCK_DATA tangentBlock(getLocalTangent(currentBlendValues));
		BLOCK_DATA biTangentBlock(getLocalBiTangent(currentBlendValues));
		const hkUint16* boneIndices = currentBlendBlock->m_boneIndices;
		for (int i = 0; i < ENTRY_BLOCK::NUM_VERTICES; ++i)
		{
			const unsigned int vertexIndex = currentBlendBlock->m_vertexIndices[i];
			hkVector4f position;
			position.setZero();
			typename NORM_COMP::VertexData normal;
			normal.initBlend();
			typename TANG_COMP::VertexData tangent;
			tangent.initBlend();
			typename BITANG_COMP::VertexData biTangent;
			biTangent.initBlend();
			for (int j = 0; j < ENTRY_BLOCK::NUM_BONES; ++j)
			{
				const hkMatrix4f& m = compositeMatrices[*boneIndices];
				typename NORM_COMP::BlendData normalBlend;
				normalBlock.unpack(normalBlend);
				typename TANG_COMP::BlendData tangentBlend;
				tangentBlock.unpack(tangentBlend);
				typename BITANG_COMP::BlendData biTangentBlend;
				biTangentBlock.unpack(biTangentBlend);
				hkVector4f posTransformed;
				m.multiplyVector(*localPosition, posTransformed);
				normalBlend.transform(m);
				tangentBlend.transform(m);
				biTangentBlend.transform(m);
				position.add(posTransformed);
				normal.blend(normalBlend);
				tangent.blend(tangentBlend);
				biTangent.blend(biTangentBlend);
				++localPosition;
				normalBlock.next();
				tangentBlock.next();
				biTangentBlock.next();
				++boneIndices;
			}
			positionAccess.store(vertexIndex, position);
			normalAccess.store(vertexIndex, normal);
			tangentAccess.store(vertexIndex, tangent);
			biTangentAccess.store(vertexIndex, biTangent);
		}
	}

	template <typename LOCAL_BLOCK, typename BLOCK_DATA, typename POS_COMP, typename NORM_COMP, typename TANG_COMP, typename BITANG_COMP>
	static __forceinline void _boneSpaceDeformBlock4(
		const LOCAL_BLOCK* currentBlendValues,
		const FourBlendEntryBlock* currentBlendBlock,
		const hkMatrix4f* compositeMatrices,
		const POS_COMP& positionAccess,
		const NORM_COMP& normalAccess,
		const TANG_COMP& tangentAccess,
		const BITANG_COMP& biTangentAccess)
	{
		hkMath::prefetch128(currentBlendBlock);
		const hkVector4f* localPosition = currentBlendValues->m_localPosition;
		BLOCK_DATA normalBlock(getLocalNormal(currentBlendValues));
		BLOCK_DATA tangentBlock(getLocalTangent(currentBlendValues));
		BLOCK_DATA biTangentBlock(getLocalBiTangent(currentBlendValues));
		const hkUint16* boneIndices = currentBlendBlock->m_boneIndices;
		for (int i = 0; i < FourBlendEntryBlock::NUM_VERTICES; ++i)
		{
			const unsigned int vertexIndex = currentBlendBlock->m_vertexIndices[i];
			hkVector4f position;
			position.setZero();
			typename NORM_COMP::VertexData normal;
			normal.initBlend();
			typename TANG_COMP::VertexData tangent;
			tangent.initBlend();
			typename BITANG_COMP::VertexData biTangent;
			biTangent.initBlend();
			for (int j = 0; j < FourBlendEntryBlock::NUM_BONES; ++j)
			{
				const hkMatrix4f& m = compositeMatrices[*boneIndices];
				typename NORM_COMP::BlendData normalBlend;
				normalBlock.unpack(normalBlend);
				typename TANG_COMP::BlendData tangentBlend;
				tangentBlock.unpack(tangentBlend);
				typename BITANG_COMP::BlendData biTangentBlend;
				biTangentBlock.unpack(biTangentBlend);
				// Q14: explicit Havok column scheduling for normal and position transforms
				const hkVector4f col1 = m.getColumn<1>();
				{
					hkVector4f n = normalBlend.m_component;
					normalBlend.m_component.setMul(n.getComponent<1>(), col1);
					normalBlend.m_component.addMul(n.getComponent<0>(), m.getColumn<0>());
					normalBlend.m_component.addMul(n.getComponent<2>(), m.getColumn<2>());
				}
				hkVector4f posTransformed;
				{
					const hkVector4f& v = *localPosition;
					hkVector4f c0, c1, c2, c3;
					c1.setMul(v.getComponent<1>(), col1);
					c0.setMul(v.getComponent<0>(), m.getColumn<0>());
					c2.setMul(v.getComponent<2>(), m.getColumn<2>());
					c3.setMul(v.getComponent<3>(), m.getColumn<3>());
					c1.add(c0); c1.add(c2); posTransformed.setAdd(c1, c3);
				}
				tangentBlend.transform(m);
				biTangentBlend.transform(m);
				position.add(posTransformed);
				normal.blend(normalBlend);
				tangent.blend(tangentBlend);
				biTangent.blend(biTangentBlend);
				++localPosition;
				normalBlock.next();
				tangentBlock.next();
				biTangentBlock.next();
				++boneIndices;
			}
			positionAccess.store(vertexIndex, position);
			normalAccess.store(vertexIndex, normal);
			tangentAccess.store(vertexIndex, tangent);
			biTangentAccess.store(vertexIndex, biTangent);
		}
	}

	template <typename LOCAL_BLOCK, typename BLOCK_DATA, typename POS_COMP, typename NORM_COMP, typename TANG_COMP, typename BITANG_COMP>
	static __forceinline void _boneSpaceDeformOneBlendBlock(
		const LOCAL_BLOCK* currentBlendValues,
		const OneBlendEntryBlock* current1BlendBlock,
		const hkMatrix4f* compositeMatrices,
		const POS_COMP& positionAccess,
		const NORM_COMP& normalAccess,
		const TANG_COMP& tangentAccess,
		const BITANG_COMP& biTangentAccess)
	{
		hkMath::prefetch128(current1BlendBlock);
		const hkVector4f* localPosition = currentBlendValues->m_localPosition;
		BLOCK_DATA normalBlock(getLocalNormal(currentBlendValues));
		BLOCK_DATA tangentBlock(getLocalTangent(currentBlendValues));
		BLOCK_DATA biTangentBlock(getLocalBiTangent(currentBlendValues));
		const hkUint16* boneIndices = current1BlendBlock->m_boneIndices;
		for (int i = 0; i < 16; ++i)
		{
			const unsigned int vertexIndex = current1BlendBlock->m_vertexIndices[i];
			const hkMatrix4f& m = compositeMatrices[*boneIndices];
			typename NORM_COMP::BlendData normalBlend;
			normalBlock.unpack(normalBlend);
			typename TANG_COMP::BlendData tangentBlend;
			tangentBlock.unpack(tangentBlend);
			typename BITANG_COMP::BlendData biTangentBlend;
			biTangentBlock.unpack(biTangentBlend);
			hkVector4f posTransformed;
			m.multiplyVector(*localPosition, posTransformed);
			normalBlend.transform(m);
			tangentBlend.transform(m);
			biTangentBlend.transform(m);
			++localPosition;
			normalBlock.next();
			tangentBlock.next();
			biTangentBlock.next();
			++boneIndices;
			positionAccess.store(vertexIndex, posTransformed);
			normalAccess.store(vertexIndex, normalBlend);
			tangentAccess.store(vertexIndex, tangentBlend);
			biTangentAccess.store(vertexIndex, biTangentBlend);
		}
	}

	template <typename LOCAL_BLOCK, typename BLOCK_DATA, typename POS_COMP, typename NORM_COMP, typename TANG_COMP, typename BITANG_COMP>
	void _boneSpaceDeformCpu(
		const LOCAL_BLOCK* currentBlendValues,
		const hkMatrix4f* compositeMatrices,
		const hclBuffer& bufferOut) const;
};

template <>
void hclBoneSpaceDeformer::_boneSpaceDeformCpu<
	hclBoneSpaceDeformer::LocalBlockUnpackedPN,
	hclNSBoneSpaceDeformer::UnpackedBlockData,
	hclNSBoneSpaceDeformer::FloatComponent,
	hclNSBoneSpaceDeformer::FloatComponent,
	hclNSBoneSpaceDeformer::IgnoreComponent,
	hclNSBoneSpaceDeformer::IgnoreComponent>(
	const hclBoneSpaceDeformer::LocalBlockUnpackedPN* currentBlendValues,
	const hkMatrix4f* compositeMatrices,
	const hclBuffer& bufferOut) const
{
	typedef hclBoneSpaceDeformer::LocalBlockUnpackedPN LOCAL_BLOCK;
	typedef hclNSBoneSpaceDeformer::UnpackedBlockData BLOCK_DATA;
	typedef hclNSBoneSpaceDeformer::FloatComponent POS_COMP;
	typedef hclNSBoneSpaceDeformer::FloatComponent NORM_COMP;
	typedef hclNSBoneSpaceDeformer::IgnoreComponent TANG_COMP;
	typedef hclNSBoneSpaceDeformer::IgnoreComponent BITANG_COMP;
	hkMonitorStream* _timerStreamPtr = hkMonitorStream::getInstancePtr();
	hkTimerBeginBoneSpace(*_timerStreamPtr);
	hkTimeFunctionHelper _timerHelper(_timerStreamPtr);

	const hkUint8* controlByte = m_controlBytes.begin();
	const FourBlendEntryBlock* current4BlendBlock = m_fourBlendEntries.begin();
	const ThreeBlendEntryBlock* current3BlendBlock = m_threeBlendEntries.begin();
	const TwoBlendEntryBlock* current2BlendBlock = m_twoBlendEntries.begin();
	const OneBlendEntryBlock* current1BlendBlock = m_oneBlendEntries.begin();

	const int numBlocks = m_controlBytes.getSize();
	POS_COMP positionAccess(bufferOut.m_positions, m_startVertexIndex, m_batchSizeSpu);
	NORM_COMP normalAccess(bufferOut.m_normals, m_startVertexIndex, m_batchSizeSpu);
	TANG_COMP tangentAccess(bufferOut.m_tangents, m_startVertexIndex, m_batchSizeSpu);
	BITANG_COMP biTangentAccess(bufferOut.m_biTangents, m_startVertexIndex, m_batchSizeSpu);

	for (int i = 0; i < numBlocks; ++i)
	{
		hkMath::forcePrefetch<256>(currentBlendValues + 1);
		switch (*controlByte)
		{
		case 0:
			_boneSpaceDeformBlock4<LOCAL_BLOCK, BLOCK_DATA, POS_COMP, NORM_COMP, TANG_COMP, BITANG_COMP>(
				currentBlendValues, current4BlendBlock, compositeMatrices, positionAccess, normalAccess, tangentAccess, biTangentAccess);
			++currentBlendValues;
			hkMath::forcePrefetch<256>(++current4BlendBlock);
			break;
		case 1:
			_boneSpaceDeformBlock<LOCAL_BLOCK, BLOCK_DATA, POS_COMP, NORM_COMP, TANG_COMP, BITANG_COMP>(
				currentBlendValues, current3BlendBlock, compositeMatrices, positionAccess, normalAccess, tangentAccess, biTangentAccess);
			++currentBlendValues;
			hkMath::forcePrefetch<256>(++current3BlendBlock);
			break;
		case 2:
			_boneSpaceDeformBlock<LOCAL_BLOCK, BLOCK_DATA, POS_COMP, NORM_COMP, TANG_COMP, BITANG_COMP>(
				currentBlendValues, current2BlendBlock, compositeMatrices, positionAccess, normalAccess, tangentAccess, biTangentAccess);
			++currentBlendValues;
			hkMath::forcePrefetch<256>(++current2BlendBlock);
			break;
		case 3:
			_boneSpaceDeformOneBlendBlock<LOCAL_BLOCK, BLOCK_DATA, POS_COMP, NORM_COMP, TANG_COMP, BITANG_COMP>(
				currentBlendValues, current1BlendBlock, compositeMatrices, positionAccess, normalAccess, tangentAccess, biTangentAccess);
			++currentBlendValues;
			hkMath::forcePrefetch<256>(++current1BlendBlock);
			break;
		case 4:
			positionAccess.nextBatch();
			normalAccess.nextBatch();
			tangentAccess.nextBatch();
			biTangentAccess.nextBatch();
			break;
		default:
			break;
		}
		++controlByte;
	}
}
}   // namespace f4m_141e66750
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e66df0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141e66df0 {
// src: PC_PDB_2019 0x141e66df0
#define HK_DISABLE_MATH_CONSTRUCTORS

extern "C" {
	__declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
	extern unsigned long DAT_145b02f18;
}

class hkMonitorStream
{
public:
	static __forceinline hkMonitorStream* getInstancePtr()
	{
		return static_cast<hkMonitorStream*>(TlsGetValue(DAT_145b02f18));
	}

	__forceinline char* getEnd() { return m_end; }
	__forceinline char* getCapacityMinus16() { return m_capacityMinus16; }
	__forceinline hkBool memoryAvailable() { return getEnd() < getCapacityMinus16(); }
	__forceinline void setEnd(char* ptr) { m_end = ptr; }

	hkPadSpu<char*> m_start;
	hkPadSpu<char*> m_end;
	hkPadSpu<char*> m_capacity;
	hkPadSpu<char*> m_capacityMinus16;
	hkBool m_isBufferAllocatedOnTheHeap;

	typedef hkUint32 TimerValue;

	struct Command
	{
		const char* m_commandAndMonitor;
	};

	struct TimerCommand : public Command
	{
		TimerValue m_time0;
		TimerValue m_time1;

		__forceinline void setTime()
		{
			m_time0 = static_cast<hkUint32>(__rdtsc());
		}
	};
};

class hkTimeFunctionHelper
{
public:
	__forceinline hkTimeFunctionHelper(hkMonitorStream* ptr) : m_streamPtr(ptr) {}
	__forceinline ~hkTimeFunctionHelper()
	{
		if (m_streamPtr->memoryAvailable())
		{
			hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>(m_streamPtr->getEnd());
			h->m_commandAndMonitor = "Et";
			h->setTime();
			m_streamPtr->setEnd(reinterpret_cast<char*>(h + 1));
		}
	}
	hkMonitorStream* m_streamPtr;
};

static __forceinline void hkTimerBeginBoneSpace(hkMonitorStream& stream)
{
	if (stream.memoryAvailable())
	{
		hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>(stream.getEnd());
		h->m_commandAndMonitor = "TtBone Space Deformer";
		h->setTime();
		stream.setEnd(reinterpret_cast<char*>(h + 1));
	}
}

struct hclVectorBuffer
{
	void* m_bufferStart;
	unsigned int m_numElements;
	unsigned char m_stride;
	unsigned int m_flags;
};

struct hclTriangleBuffer
{
	const void* m_bufferStart;
	unsigned int m_numElements;
	unsigned char m_stride;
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
	unsigned int m_currentShadowIndex;
};

namespace hclNSBoneSpaceDeformer
{
	struct IgnoreComponent
	{
		struct BlendData
		{
			__forceinline void transform(const hkMatrix4f&) {}
		};

		struct VertexData
		{
			__forceinline void initBlend() {}
			__forceinline void blend(BlendData&) {}
		};

		__forceinline IgnoreComponent(const hclVectorBuffer&, unsigned short, unsigned short) {}
		__forceinline void store(unsigned int, const hkVector4f&) const {}
		__forceinline void store(unsigned int, BlendData&) const {}
		__forceinline void store(unsigned int, VertexData&) const {}
		__forceinline void nextBatch() {}
	};

	struct BaseComponent
	{
		struct BlendData
		{
			hkVector4f m_component;

			__forceinline void transform(const hkMatrix4f& m)
			{
				m.transformDirection(m_component, m_component);
			}
		};

		struct VertexData
		{
			hkVector4f m_blendValue;

			__forceinline void initBlend()
			{
				m_blendValue.setZero();
			}

			__forceinline void blend(BlendData& blendData)
			{
				m_blendValue.add(blendData.m_component);
			}
		};
	};

	struct PackedBlockData
	{
		const hkPackedVector3* m_currentPacked;

		__forceinline PackedBlockData(const hkPackedVector3* packed) : m_currentPacked(packed) {}
		__forceinline void next() { ++m_currentPacked; }
		__forceinline void unpack(IgnoreComponent::BlendData&) {}
		__forceinline void unpack(BaseComponent::BlendData& blendData)
		{
			m_currentPacked->unpack(blendData.m_component);
		}
	};

	struct UnpackedBlockData
	{
		const hkVector4f* m_currentUnpacked;

		__forceinline UnpackedBlockData(const hkVector4f* unpacked) : m_currentUnpacked(unpacked) {}
		__forceinline void next() { ++m_currentUnpacked; }
		__forceinline void unpack(IgnoreComponent::BlendData&) {}
		__forceinline void unpack(BaseComponent::BlendData& blendData)
		{
			blendData.m_component = *m_currentUnpacked;
		}
	};

	struct SIMDComponent : public BaseComponent
	{
		const hclVectorBuffer& m_vectorBuffer;

		__forceinline SIMDComponent(const hclVectorBuffer& buffer, unsigned short, unsigned short)
			: m_vectorBuffer(buffer) {}

		__forceinline void store(unsigned int vertexIndex, VertexData& vertexData) const
		{
			*hkAddByteOffset(static_cast<hkVector4f*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride) = vertexData.m_blendValue;
		}

		__forceinline void store(unsigned int vertexIndex, BlendData& blendData) const
		{
			*hkAddByteOffset(static_cast<hkVector4f*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride) = blendData.m_component;
		}

		__forceinline void store(unsigned int vertexIndex, const hkVector4f& v) const
		{
			*hkAddByteOffset(static_cast<hkVector4f*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride) = v;
		}

		__forceinline void nextBatch() {}
	};

	struct FloatComponent : public BaseComponent
	{
		const hclVectorBuffer& m_vectorBuffer;

		__forceinline FloatComponent(const hclVectorBuffer& buffer, unsigned short, unsigned short)
			: m_vectorBuffer(buffer) {}

		__forceinline void store(unsigned int vertexIndex, VertexData& vertexData) const
		{
			vertexData.m_blendValue.store<3, HK_IO_NATIVE_ALIGNED>(hkAddByteOffset(static_cast<hkFloat32*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride));
		}

		__forceinline void store(unsigned int vertexIndex, BlendData& blendData) const
		{
			blendData.m_component.store<3, HK_IO_NATIVE_ALIGNED>(hkAddByteOffset(static_cast<hkFloat32*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride));
		}

		__forceinline void store(unsigned int vertexIndex, const hkVector4f& v) const
		{
			v.store<3, HK_IO_NATIVE_ALIGNED>(hkAddByteOffset(static_cast<hkFloat32*>(m_vectorBuffer.m_bufferStart), vertexIndex * m_vectorBuffer.m_stride));
		}

		__forceinline void nextBatch() {}
	};
}

class hclBoneSpaceDeformer
{
public:
	struct OneBlendEntryBlock
	{
		enum { NUM_VERTICES = 16, NUM_BONES = 1 };
		unsigned short m_vertexIndices[16];
		unsigned short m_boneIndices[16];
	};

	struct TwoBlendEntryBlock
	{
		enum { NUM_VERTICES = 8, NUM_BONES = 2 };
		unsigned short m_vertexIndices[8];
		unsigned short m_boneIndices[16];
	};

	struct ThreeBlendEntryBlock
	{
		enum { NUM_VERTICES = 5, NUM_BONES = 3 };
		unsigned short m_vertexIndices[5];
		unsigned short m_boneIndices[15];
		unsigned char m_padding[8];
	};

	struct FourBlendEntryBlock
	{
		enum { NUM_VERTICES = 4, NUM_BONES = 4 };
		unsigned short m_vertexIndices[4];
		unsigned short m_boneIndices[16];
		unsigned char m_padding[8];
	};

	struct LocalBlockUnpackedPN
	{
		hkVector4f m_localPosition[16];
		hkVector4f m_localNormal[16];
	};

	static __forceinline const hkVector4f* getLocalNormal(const LocalBlockUnpackedPN* b) { return b->m_localNormal; }
	static __forceinline const hkVector4f* getLocalTangent(const LocalBlockUnpackedPN*) { return 0; }
	static __forceinline const hkVector4f* getLocalBiTangent(const LocalBlockUnpackedPN*) { return 0; }

	hkArray<FourBlendEntryBlock, hkContainerHeapAllocator> m_fourBlendEntries;
	hkArray<ThreeBlendEntryBlock, hkContainerHeapAllocator> m_threeBlendEntries;
	hkArray<TwoBlendEntryBlock, hkContainerHeapAllocator> m_twoBlendEntries;
	hkArray<OneBlendEntryBlock, hkContainerHeapAllocator> m_oneBlendEntries;
	hkArray<unsigned char, hkContainerHeapAllocator> m_controlBytes;
	unsigned short m_startVertexIndex;
	unsigned short m_endVertexIndex;
	unsigned short m_batchSizeSpu;
	hkBool m_partialWrite;

	template <typename LOCAL_BLOCK, typename BLOCK_DATA, typename POS_COMP, typename NORM_COMP, typename TANG_COMP, typename BITANG_COMP, typename ENTRY_BLOCK>
	static __forceinline void _boneSpaceDeformBlock(
		const LOCAL_BLOCK* currentBlendValues,
		const ENTRY_BLOCK* currentBlendBlock,
		const hkMatrix4f* compositeMatrices,
		const POS_COMP& positionAccess,
		const NORM_COMP& normalAccess,
		const TANG_COMP& tangentAccess,
		const BITANG_COMP& biTangentAccess)
	{
		hkMath::prefetch128(currentBlendBlock);
		const hkVector4f* localPosition = currentBlendValues->m_localPosition;
		BLOCK_DATA normalBlock(getLocalNormal(currentBlendValues));
		BLOCK_DATA tangentBlock(getLocalTangent(currentBlendValues));
		BLOCK_DATA biTangentBlock(getLocalBiTangent(currentBlendValues));
		const hkUint16* boneIndices = currentBlendBlock->m_boneIndices;
		for (int i = 0; i < ENTRY_BLOCK::NUM_VERTICES; ++i)
		{
			const unsigned int vertexIndex = currentBlendBlock->m_vertexIndices[i];
			hkVector4f position;
			position.setZero();
			typename NORM_COMP::VertexData normal;
			normal.initBlend();
			typename TANG_COMP::VertexData tangent;
			tangent.initBlend();
			typename BITANG_COMP::VertexData biTangent;
			biTangent.initBlend();
			for (int j = 0; j < ENTRY_BLOCK::NUM_BONES; ++j)
			{
				const hkMatrix4f& m = compositeMatrices[*boneIndices];
				typename NORM_COMP::BlendData normalBlend;
				normalBlock.unpack(normalBlend);
				typename TANG_COMP::BlendData tangentBlend;
				tangentBlock.unpack(tangentBlend);
				typename BITANG_COMP::BlendData biTangentBlend;
				biTangentBlock.unpack(biTangentBlend);
				hkVector4f posTransformed;
				m.multiplyVector(*localPosition, posTransformed);
				normalBlend.transform(m);
				tangentBlend.transform(m);
				biTangentBlend.transform(m);
				position.add(posTransformed);
				normal.blend(normalBlend);
				tangent.blend(tangentBlend);
				biTangent.blend(biTangentBlend);
				++localPosition;
				normalBlock.next();
				tangentBlock.next();
				biTangentBlock.next();
				++boneIndices;
			}
			positionAccess.store(vertexIndex, position);
			normalAccess.store(vertexIndex, normal);
			tangentAccess.store(vertexIndex, tangent);
			biTangentAccess.store(vertexIndex, biTangent);
		}
	}

	template <typename LOCAL_BLOCK, typename BLOCK_DATA, typename POS_COMP, typename NORM_COMP, typename TANG_COMP, typename BITANG_COMP>
	static __forceinline void _boneSpaceDeformOneBlendBlock(
		const LOCAL_BLOCK* currentBlendValues,
		const OneBlendEntryBlock* current1BlendBlock,
		const hkMatrix4f* compositeMatrices,
		const POS_COMP& positionAccess,
		const NORM_COMP& normalAccess,
		const TANG_COMP& tangentAccess,
		const BITANG_COMP& biTangentAccess)
	{
		hkMath::prefetch128(current1BlendBlock);
		const hkVector4f* localPosition = currentBlendValues->m_localPosition;
		BLOCK_DATA normalBlock(getLocalNormal(currentBlendValues));
		BLOCK_DATA tangentBlock(getLocalTangent(currentBlendValues));
		BLOCK_DATA biTangentBlock(getLocalBiTangent(currentBlendValues));
		const hkUint16* boneIndices = current1BlendBlock->m_boneIndices;
		for (int i = 0; i < 16; ++i)
		{
			const unsigned int vertexIndex = current1BlendBlock->m_vertexIndices[i];
			const hkMatrix4f& m = compositeMatrices[*boneIndices];
			typename NORM_COMP::BlendData normalBlend;
			normalBlock.unpack(normalBlend);
			typename TANG_COMP::BlendData tangentBlend;
			tangentBlock.unpack(tangentBlend);
			typename BITANG_COMP::BlendData biTangentBlend;
			biTangentBlock.unpack(biTangentBlend);
			hkVector4f posTransformed;
			m.multiplyVector(*localPosition, posTransformed);
			normalBlend.transform(m);
			tangentBlend.transform(m);
			biTangentBlend.transform(m);
			++localPosition;
			normalBlock.next();
			tangentBlock.next();
			biTangentBlock.next();
			++boneIndices;
			positionAccess.store(vertexIndex, posTransformed);
			normalAccess.store(vertexIndex, normalBlend);
			tangentAccess.store(vertexIndex, tangentBlend);
			biTangentAccess.store(vertexIndex, biTangentBlend);
		}
	}

	template <typename LOCAL_BLOCK, typename BLOCK_DATA, typename POS_COMP, typename NORM_COMP, typename TANG_COMP, typename BITANG_COMP>
	void _boneSpaceDeformCpu(
		const LOCAL_BLOCK* currentBlendValues,
		const hkMatrix4f* compositeMatrices,
		const hclBuffer& bufferOut) const;
};

template <>
void hclBoneSpaceDeformer::_boneSpaceDeformCpu<
	hclBoneSpaceDeformer::LocalBlockUnpackedPN,
	hclNSBoneSpaceDeformer::UnpackedBlockData,
	hclNSBoneSpaceDeformer::SIMDComponent,
	hclNSBoneSpaceDeformer::SIMDComponent,
	hclNSBoneSpaceDeformer::IgnoreComponent,
	hclNSBoneSpaceDeformer::IgnoreComponent>(
	const hclBoneSpaceDeformer::LocalBlockUnpackedPN* currentBlendValues,
	const hkMatrix4f* compositeMatrices,
	const hclBuffer& bufferOut) const
{
	typedef hclBoneSpaceDeformer::LocalBlockUnpackedPN LOCAL_BLOCK;
	typedef hclNSBoneSpaceDeformer::UnpackedBlockData BLOCK_DATA;
	typedef hclNSBoneSpaceDeformer::SIMDComponent POS_COMP;
	typedef hclNSBoneSpaceDeformer::SIMDComponent NORM_COMP;
	typedef hclNSBoneSpaceDeformer::IgnoreComponent TANG_COMP;
	typedef hclNSBoneSpaceDeformer::IgnoreComponent BITANG_COMP;
	hkMonitorStream* _timerStreamPtr = hkMonitorStream::getInstancePtr();
	hkTimerBeginBoneSpace(*_timerStreamPtr);
	hkTimeFunctionHelper _timerHelper(_timerStreamPtr);

	const hkUint8* controlByte = m_controlBytes.begin();
	const FourBlendEntryBlock* current4BlendBlock = m_fourBlendEntries.begin();
	const ThreeBlendEntryBlock* current3BlendBlock = m_threeBlendEntries.begin();
	const TwoBlendEntryBlock* current2BlendBlock = m_twoBlendEntries.begin();
	const OneBlendEntryBlock* current1BlendBlock = m_oneBlendEntries.begin();

	const int numBlocks = m_controlBytes.getSize();
	POS_COMP positionAccess(bufferOut.m_positions, m_startVertexIndex, m_batchSizeSpu);
	NORM_COMP normalAccess(bufferOut.m_normals, m_startVertexIndex, m_batchSizeSpu);
	TANG_COMP tangentAccess(bufferOut.m_tangents, m_startVertexIndex, m_batchSizeSpu);
	BITANG_COMP biTangentAccess(bufferOut.m_biTangents, m_startVertexIndex, m_batchSizeSpu);

	for (int i = 0; i < numBlocks; ++i)
	{
		hkMath::forcePrefetch<256>(currentBlendValues + 1);
		switch (*controlByte)
		{
		case 0:
			_boneSpaceDeformBlock<LOCAL_BLOCK, BLOCK_DATA, POS_COMP, NORM_COMP, TANG_COMP, BITANG_COMP>(
				currentBlendValues, current4BlendBlock, compositeMatrices, positionAccess, normalAccess, tangentAccess, biTangentAccess);
			++currentBlendValues;
			hkMath::forcePrefetch<256>(++current4BlendBlock);
			break;
		case 1:
			_boneSpaceDeformBlock<LOCAL_BLOCK, BLOCK_DATA, POS_COMP, NORM_COMP, TANG_COMP, BITANG_COMP>(
				currentBlendValues, current3BlendBlock, compositeMatrices, positionAccess, normalAccess, tangentAccess, biTangentAccess);
			++currentBlendValues;
			hkMath::forcePrefetch<256>(++current3BlendBlock);
			break;
		case 2:
			_boneSpaceDeformBlock<LOCAL_BLOCK, BLOCK_DATA, POS_COMP, NORM_COMP, TANG_COMP, BITANG_COMP>(
				currentBlendValues, current2BlendBlock, compositeMatrices, positionAccess, normalAccess, tangentAccess, biTangentAccess);
			++currentBlendValues;
			hkMath::forcePrefetch<256>(++current2BlendBlock);
			break;
		case 3:
			_boneSpaceDeformOneBlendBlock<LOCAL_BLOCK, BLOCK_DATA, POS_COMP, NORM_COMP, TANG_COMP, BITANG_COMP>(
				currentBlendValues, current1BlendBlock, compositeMatrices, positionAccess, normalAccess, tangentAccess, biTangentAccess);
			++currentBlendValues;
			hkMath::forcePrefetch<256>(++current1BlendBlock);
			break;
		case 4:
			positionAccess.nextBatch();
			normalAccess.nextBatch();
			tangentAccess.nextBatch();
			biTangentAccess.nextBatch();
			break;
		default:
			break;
		}
		++controlByte;
	}
}
}   // namespace f4m_141e66df0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
