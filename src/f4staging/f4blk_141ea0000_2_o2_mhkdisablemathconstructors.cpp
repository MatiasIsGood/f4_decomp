// src/f4staging/f4blk_141ea0000_2_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141ea21b0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141ea21b0 {
// src: PC_PDB_2019 0x141ea21b0
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hclVectorBuffer
{
	void* m_bufferStart;
	hkUint32 m_numElements;
	hkUint8 m_stride;
	hkUint32 m_flags;
};

namespace hclNSObjectSpaceDeformer
{
	struct BaseComponent
	{
		struct BlendData
		{
			hkVector4f m_component;

			__forceinline void transformPosition(const hkMatrix4f& m)
			{
				m.transformPosition(m_component, m_component);
			}

			__forceinline void transformDirection(const hkMatrix4f& m)
			{
				hkVector4f tmp;
				m.transformDirection(m_component, tmp);
				m_component = tmp;
			}
		};

	};

	struct SIMDComponent : public BaseComponent
	{
		const hclVectorBuffer& m_vectorBuffer;

		__forceinline SIMDComponent(const hclVectorBuffer& vecBuf, hkUint16, hkUint16)
			: m_vectorBuffer(vecBuf)
		{
		}

		__forceinline void store(hkUint16 vIndex, BaseComponent::BlendData& blendData) const
		{
			hkVector4f* ptr = reinterpret_cast<hkVector4f*>(
				reinterpret_cast<char*>(m_vectorBuffer.m_bufferStart) + static_cast<hkUlong>(vIndex) * m_vectorBuffer.m_stride);
			*ptr = blendData.m_component;
		}

	};

	struct FloatComponent : public BaseComponent
	{
		const hclVectorBuffer& m_vectorBuffer;

		__forceinline FloatComponent(const hclVectorBuffer& vecBuf, hkUint16, hkUint16)
			: m_vectorBuffer(vecBuf)
		{
		}

		__forceinline void store(hkUint16 vIndex, BaseComponent::BlendData& blendData) const
		{
			hkFloat32* ptr = hkAddByteOffset(static_cast<hkFloat32*>(m_vectorBuffer.m_bufferStart), vIndex * m_vectorBuffer.m_stride);
			blendData.m_component.store<3, HK_IO_BYTE_ALIGNED>(ptr);
		}

	};

	struct PackedBlockData
	{
		const hkPackedVector3* m_currentPacked;

		__forceinline PackedBlockData(const hkPackedVector3* currentPacked) : m_currentPacked(currentPacked) {}
		__forceinline void next() { ++m_currentPacked; }
		__forceinline void unpack(BaseComponent::BlendData& component) { m_currentPacked->unpack(component.m_component); }
	};

}

class hclObjectSpaceDeformer
{
public:
	struct TwoBlendEntryBlock
	{
		enum { NUM_BONES = 2 };
		hkUint16 m_vertexIndices[16];
		hkUint16 m_boneIndices[32];
		hkUint8 m_boneWeights[32];
	};

	struct LocalBlockPNTB
	{
		hkPackedVector3 m_localPosition[16];
		hkPackedVector3 m_localNormal[16];
		hkPackedVector3 m_localTangent[16];
		hkPackedVector3 m_localBiTangent[16];
		static __forceinline const hkPackedVector3* getNormal(const LocalBlockPNTB* b) { return b->m_localNormal; }
		static __forceinline const hkPackedVector3* getTangent(const LocalBlockPNTB* b) { return b->m_localTangent; }
		static __forceinline const hkPackedVector3* getBiTangent(const LocalBlockPNTB* b) { return b->m_localBiTangent; }
	};

	template <typename LocalBlock, typename BlockData, typename PositionComponent, typename NormalComponent, typename TangentComponent, typename BiTangentComponent, typename BlendBlock>
	static void __cdecl _objectSpaceDeformBlock(
		const LocalBlock* currentBlendValues,
		const BlendBlock* currentBlendBlock,
		const hkMatrix4f* compositeMatrices,
		const PositionComponent& positionAccess,
		const NormalComponent& normalAccess,
		const TangentComponent& tangentAccess,
		const BiTangentComponent& biTangentAccess);

};

template <typename LocalBlock, typename BlockData, typename PositionComponent, typename NormalComponent, typename TangentComponent, typename BiTangentComponent, typename BlendBlock>
void __cdecl hclObjectSpaceDeformer::_objectSpaceDeformBlock(
	const LocalBlock* currentBlendValues,
	const BlendBlock* currentBlendBlock,
	const hkMatrix4f* compositeMatrices,
	const PositionComponent& positionAccess,
	const NormalComponent& normalAccess,
	const TangentComponent& tangentAccess,
	const BiTangentComponent& biTangentAccess)
{
	hkMath::forcePrefetch<sizeof(BlendBlock)>(currentBlendBlock);
	BlockData posBlock(currentBlendValues->m_localPosition);
	BlockData normBlock(LocalBlock::getNormal(currentBlendValues));
	BlockData tanBlock(LocalBlock::getTangent(currentBlendValues));
	BlockData bitanBlock(LocalBlock::getBiTangent(currentBlendValues));

	const hkUint16* boneIndices = currentBlendBlock->m_boneIndices;
	const hkUint8* boneWeights = currentBlendBlock->m_boneWeights;
	hkVector4f oneOver255;
	oneOver255.setAll(1.0f / 255.0f);

	for (int v = 0; v < 16; ++v)
	{
		typename PositionComponent::BlendData posBlend;
		typename NormalComponent::BlendData normBlend;
		typename TangentComponent::BlendData tanBlend;
		typename BiTangentComponent::BlendData bitanBlend;

		posBlock.unpack(posBlend);
		normBlock.unpack(normBlend);
		tanBlock.unpack(tanBlend);
		bitanBlock.unpack(bitanBlend);

		const hkUint16 vertexIndex = currentBlendBlock->m_vertexIndices[v];

		hkMatrix4f blendMatrix;
		if (BlendBlock::NUM_BONES == 2)
		{
			hkIntVector weightsInt;
			weightsInt.loadNotAligned<1>(reinterpret_cast<const hkUint32*>(boneWeights));
			weightsInt.setSplit8To32(weightsInt);
			hkVector4f weights;
			weightsInt.convertU32ToF32(weights);
			weights.mul(oneOver255);
			const hkMatrix4f& c0 = compositeMatrices[boneIndices[0]];
			const hkMatrix4f& c1 = compositeMatrices[boneIndices[1]];
			blendMatrix.setMul(weights.getComponent<0>(), c0);
			hkMatrix4f tmp1;
			tmp1.setMul(weights.getComponent<1>(), c1);
			blendMatrix._add(tmp1);
		}
		else if (BlendBlock::NUM_BONES == 3)
		{
			hkVector4f weights;
			weights.set(static_cast<hkFloat32>(boneWeights[0]), static_cast<hkFloat32>(boneWeights[1]), static_cast<hkFloat32>(boneWeights[2]), 1.0f);
			weights.mul(oneOver255);
			const hkMatrix4f& c0 = compositeMatrices[boneIndices[0]];
			const hkMatrix4f& c1 = compositeMatrices[boneIndices[1]];
			const hkMatrix4f& c2 = compositeMatrices[boneIndices[2]];
			blendMatrix.setMul(weights.getComponent<0>(), c0);
			hkMatrix4f tmp1;
			tmp1.setMul(weights.getComponent<1>(), c1);
			hkMatrix4f tmp2;
			tmp2.setMul(weights.getComponent<2>(), c2);
			blendMatrix._add(tmp1);
			blendMatrix._add(tmp2);
		}
		else if (BlendBlock::NUM_BONES == 4)
		{
			hkIntVector weightsInt;
			weightsInt.loadNotAligned<1>(reinterpret_cast<const hkUint32*>(boneWeights));
			weightsInt.setSplit8To32(weightsInt);
			hkVector4f weights;
			weightsInt.convertU32ToF32(weights);
			weights.mul(oneOver255);
			const hkMatrix4f& c0 = compositeMatrices[boneIndices[0]];
			const hkMatrix4f& c1 = compositeMatrices[boneIndices[1]];
			const hkMatrix4f& c2 = compositeMatrices[boneIndices[2]];
			const hkMatrix4f& c3 = compositeMatrices[boneIndices[3]];
			blendMatrix.setMul(weights.getComponent<0>(), c0);
			hkMatrix4f tmp1;
			tmp1.setMul(weights.getComponent<1>(), c1);
			hkMatrix4f tmp2;
			tmp2.setMul(weights.getComponent<2>(), c2);
			hkMatrix4f tmp3;
			tmp3.setMul(weights.getComponent<3>(), c3);
			blendMatrix._add(tmp1);
			blendMatrix._add(tmp2);
			blendMatrix._add(tmp3);
		}

		boneIndices += BlendBlock::NUM_BONES;
		boneWeights += BlendBlock::NUM_BONES;

		posBlend.transformPosition(blendMatrix);
		normBlend.transformDirection(blendMatrix);
		tanBlend.transformDirection(blendMatrix);
		bitanBlend.transformDirection(blendMatrix);

		posBlock.next();
		normBlock.next();
		tanBlock.next();
		bitanBlock.next();

		positionAccess.store(vertexIndex, posBlend);
		normalAccess.store(vertexIndex, normBlend);
		tangentAccess.store(vertexIndex, tanBlend);
		biTangentAccess.store(vertexIndex, bitanBlend);
	}
}

template void hclObjectSpaceDeformer::_objectSpaceDeformBlock<
	hclObjectSpaceDeformer::LocalBlockPNTB,
	hclNSObjectSpaceDeformer::PackedBlockData,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclObjectSpaceDeformer::TwoBlendEntryBlock>(
	const hclObjectSpaceDeformer::LocalBlockPNTB*,
	const hclObjectSpaceDeformer::TwoBlendEntryBlock*,
	const hkMatrix4f*,
	const hclNSObjectSpaceDeformer::SIMDComponent&,
	const hclNSObjectSpaceDeformer::SIMDComponent&,
	const hclNSObjectSpaceDeformer::FloatComponent&,
	const hclNSObjectSpaceDeformer::FloatComponent&);
}   // namespace f4m_141ea21b0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141ea24e0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141ea24e0 {
// src: PC_PDB_2019 0x141ea24e0
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hclVectorBuffer
{
	void* m_bufferStart;
	hkUint32 m_numElements;
	hkUint8 m_stride;
	hkUint32 m_flags;
};

namespace hclNSObjectSpaceDeformer
{
	struct BaseComponent
	{
		struct BlendData
		{
			hkVector4f m_component;

			__forceinline void transformPosition(const hkMatrix4f& m)
			{
				m.transformPosition(m_component, m_component);
			}

			__forceinline void transformDirection(const hkMatrix4f& m)
			{
				m.transformDirection(m_component, m_component);
			}
		};

		struct VertexData
		{
			hkVector4f m_blendValue;
		};
	};

	struct SIMDComponent : public BaseComponent
	{
		const hclVectorBuffer& m_vectorBuffer;

		__forceinline SIMDComponent(const hclVectorBuffer& vecBuf, hkUint16, hkUint16)
			: m_vectorBuffer(vecBuf)
		{
		}

		__forceinline void store(hkUint16 vIndex, BaseComponent::BlendData& blendData) const
		{
			hkVector4f* ptr = reinterpret_cast<hkVector4f*>(
				reinterpret_cast<char*>(m_vectorBuffer.m_bufferStart) + static_cast<hkUlong>(vIndex) * m_vectorBuffer.m_stride);
			*ptr = blendData.m_component;
		}

		__forceinline void nextBatch() {}
	};

	struct FloatComponent : public BaseComponent
	{
		const hclVectorBuffer& m_vectorBuffer;

		__forceinline FloatComponent(const hclVectorBuffer& vecBuf, hkUint16, hkUint16)
			: m_vectorBuffer(vecBuf)
		{
		}

		__forceinline void store(hkUint16 vIndex, BaseComponent::BlendData& blendData) const
		{
			hkFloat32* ptr = hkAddByteOffset(static_cast<hkFloat32*>(m_vectorBuffer.m_bufferStart), vIndex * m_vectorBuffer.m_stride);
			blendData.m_component.store<3, HK_IO_BYTE_ALIGNED>(ptr);
		}

		__forceinline void nextBatch() {}
	};

	struct IgnoreComponent
	{
		struct BlockData
		{
			__forceinline BlockData(const hkPackedVector3*) {}
			__forceinline BlockData(const hkVector4f*) {}
			__forceinline void next() {}
		};

		struct BlendData
		{
			__forceinline void transformPosition(const hkMatrix4f&) {}
			__forceinline void transformDirection(const hkMatrix4f&) {}
		};

		struct VertexData {};

		__forceinline IgnoreComponent(const hclVectorBuffer&, hkUint16, hkUint16) {}
		__forceinline void store(hkUint16, BlendData&) const {}
		__forceinline void nextBatch() {}
	};

	struct PackedBlockData
	{
		const hkPackedVector3* m_currentPacked;

		__forceinline PackedBlockData(const hkPackedVector3* currentPacked) : m_currentPacked(currentPacked) {}
		__forceinline void next() { ++m_currentPacked; }
		__forceinline void unpack(BaseComponent::BlendData& component) { m_currentPacked->unpack(component.m_component); }
		__forceinline void unpack(IgnoreComponent::BlendData&) {}
	};

	struct UnpackedBlockData
	{
		const hkVector4f* m_currentUnpacked;

		__forceinline UnpackedBlockData(const hkVector4f* currentUnpacked) : m_currentUnpacked(currentUnpacked) {}
		__forceinline void next() { ++m_currentUnpacked; }
		__forceinline void unpack(BaseComponent::BlendData& component) { component.m_component = *m_currentUnpacked; }
		__forceinline void unpack(IgnoreComponent::BlendData&) {}
	};
}

class hclObjectSpaceDeformer
{
public:
	struct FourBlendEntryBlock
	{
		enum { NUM_BONES = 4 };
		hkUint16 m_vertexIndices[16];
		hkUint16 m_boneIndices[64];
		hkUint8 m_boneWeights[64];
	};

	struct ThreeBlendEntryBlock
	{
		enum { NUM_BONES = 3 };
		hkUint16 m_vertexIndices[16];
		hkUint16 m_boneIndices[48];
		hkUint8 m_boneWeights[48];
	};

	struct TwoBlendEntryBlock
	{
		enum { NUM_BONES = 2 };
		hkUint16 m_vertexIndices[16];
		hkUint16 m_boneIndices[32];
		hkUint8 m_boneWeights[32];
	};

	struct OneBlendEntryBlock
	{
		enum { NUM_BONES = 1 };
		hkUint16 m_vertexIndices[16];
		hkUint16 m_boneIndices[16];
	};

	struct LocalBlockP
	{
		hkPackedVector3 m_localPosition[16];
		static __forceinline const hkPackedVector3* getNormal(const LocalBlockP*) { return 0; }
		static __forceinline const hkPackedVector3* getTangent(const LocalBlockP*) { return 0; }
		static __forceinline const hkPackedVector3* getBiTangent(const LocalBlockP*) { return 0; }
	};

	struct LocalBlockPN
	{
		hkPackedVector3 m_localPosition[16];
		hkPackedVector3 m_localNormal[16];
		static __forceinline const hkPackedVector3* getNormal(const LocalBlockPN* b) { return b->m_localNormal; }
		static __forceinline const hkPackedVector3* getTangent(const LocalBlockPN*) { return 0; }
		static __forceinline const hkPackedVector3* getBiTangent(const LocalBlockPN*) { return 0; }
	};

	struct LocalBlockPNT
	{
		hkPackedVector3 m_localPosition[16];
		hkPackedVector3 m_localNormal[16];
		hkPackedVector3 m_localTangent[16];
		static __forceinline const hkPackedVector3* getNormal(const LocalBlockPNT* b) { return b->m_localNormal; }
		static __forceinline const hkPackedVector3* getTangent(const LocalBlockPNT* b) { return b->m_localTangent; }
		static __forceinline const hkPackedVector3* getBiTangent(const LocalBlockPNT*) { return 0; }
	};

	struct LocalBlockPNTB
	{
		hkPackedVector3 m_localPosition[16];
		hkPackedVector3 m_localNormal[16];
		hkPackedVector3 m_localTangent[16];
		hkPackedVector3 m_localBiTangent[16];
		static __forceinline const hkPackedVector3* getNormal(const LocalBlockPNTB* b) { return b->m_localNormal; }
		static __forceinline const hkPackedVector3* getTangent(const LocalBlockPNTB* b) { return b->m_localTangent; }
		static __forceinline const hkPackedVector3* getBiTangent(const LocalBlockPNTB* b) { return b->m_localBiTangent; }
	};

	struct LocalBlockUnpackedP
	{
		hkVector4f m_localPosition[16];
		static __forceinline const hkVector4f* getNormal(const LocalBlockUnpackedP*) { return 0; }
		static __forceinline const hkVector4f* getTangent(const LocalBlockUnpackedP*) { return 0; }
		static __forceinline const hkVector4f* getBiTangent(const LocalBlockUnpackedP*) { return 0; }
	};

	struct LocalBlockUnpackedPN
	{
		hkVector4f m_localPosition[16];
		hkVector4f m_localNormal[16];
		static __forceinline const hkVector4f* getNormal(const LocalBlockUnpackedPN* b) { return b->m_localNormal; }
		static __forceinline const hkVector4f* getTangent(const LocalBlockUnpackedPN*) { return 0; }
		static __forceinline const hkVector4f* getBiTangent(const LocalBlockUnpackedPN*) { return 0; }
	};

	struct LocalBlockUnpackedPNT
	{
		hkVector4f m_localPosition[16];
		hkVector4f m_localNormal[16];
		hkVector4f m_localTangent[16];
		static __forceinline const hkVector4f* getNormal(const LocalBlockUnpackedPNT* b) { return b->m_localNormal; }
		static __forceinline const hkVector4f* getTangent(const LocalBlockUnpackedPNT* b) { return b->m_localTangent; }
		static __forceinline const hkVector4f* getBiTangent(const LocalBlockUnpackedPNT*) { return 0; }
	};

	struct LocalBlockUnpackedPNTB
	{
		hkVector4f m_localPosition[16];
		hkVector4f m_localNormal[16];
		hkVector4f m_localTangent[16];
		hkVector4f m_localBiTangent[16];
		static __forceinline const hkVector4f* getNormal(const LocalBlockUnpackedPNTB* b) { return b->m_localNormal; }
		static __forceinline const hkVector4f* getTangent(const LocalBlockUnpackedPNTB* b) { return b->m_localTangent; }
		static __forceinline const hkVector4f* getBiTangent(const LocalBlockUnpackedPNTB* b) { return b->m_localBiTangent; }
	};

	template <typename LocalBlock, typename BlockData, typename PositionComponent, typename NormalComponent, typename TangentComponent, typename BiTangentComponent, typename BlendBlock>
	static void __cdecl _objectSpaceDeformBlock(
		const LocalBlock* currentBlendValues,
		const BlendBlock* currentBlendBlock,
		const hkMatrix4f* compositeMatrices,
		const PositionComponent& positionAccess,
		const NormalComponent& normalAccess,
		const TangentComponent& tangentAccess,
		const BiTangentComponent& biTangentAccess);

	template <typename LocalBlock, typename BlockData, typename PositionComponent, typename NormalComponent, typename TangentComponent, typename BiTangentComponent>
	static void __cdecl _objectSpaceDeformOneBlendBlock(
		const LocalBlock* currentBlendValues,
		const OneBlendEntryBlock* current1BlendBlock,
		const hkMatrix4f* compositeMatrices,
		const PositionComponent& positionAccess,
		const NormalComponent& normalAccess,
		const TangentComponent& tangentAccess,
		const BiTangentComponent& biTangentAccess);
};

namespace hclNSObjectSpaceDeformer
{
	template <typename BlendBlock>
	struct BlendTraits;

	template <>
	struct BlendTraits<hclObjectSpaceDeformer::TwoBlendEntryBlock>
	{
		static __forceinline const hkMatrix4f& getMatrix(
			const hkUint16*& boneIndices,
			const hkUint8*& boneWeights,
			const hkMatrix4f* compositeMatrices,
			hkMatrix4f& blendMatrix,
			hkVector4fParameter oneOver255)
		{
			const hkMatrix4f& c0 = compositeMatrices[boneIndices[0]];
			const hkMatrix4f& c1 = compositeMatrices[boneIndices[1]];
			hkIntVector weightsInt;
			weightsInt.loadNotAligned<1>(reinterpret_cast<const hkUint32*>(boneWeights));
			weightsInt.setSplit8To32(weightsInt);
			hkVector4f weights;
			weightsInt.convertU32ToF32(weights);
			weights.mul(oneOver255);
			blendMatrix.setMul(weights.getComponent<0>(), c0);
			hkMatrix4f tmp1;
			tmp1.setMul(weights.getComponent<1>(), c1);
			blendMatrix._add(tmp1);
			return blendMatrix;
		}
		static __forceinline const hkUint16* initBones(const hclObjectSpaceDeformer::TwoBlendEntryBlock* b) { return b->m_boneIndices; }
		static __forceinline const hkUint8* initWeights(const hclObjectSpaceDeformer::TwoBlendEntryBlock* b) { return b->m_boneWeights; }
		static __forceinline void advance(const hkUint16*& boneIndices, const hkUint8*& boneWeights) { boneIndices += 2; boneWeights += 2; }
	};

	template <>
	struct BlendTraits<hclObjectSpaceDeformer::ThreeBlendEntryBlock>
	{
		static __forceinline const hkMatrix4f& getMatrix(
			const hkUint16*& boneIndices,
			const hkUint8*& boneWeights,
			const hkMatrix4f* compositeMatrices,
			hkMatrix4f& blendMatrix,
			hkVector4fParameter oneOver255)
		{
			const hkMatrix4f& c0 = compositeMatrices[boneIndices[0]];
			const hkMatrix4f& c1 = compositeMatrices[boneIndices[1]];
			const hkMatrix4f& c2 = compositeMatrices[boneIndices[2]];
			hkVector4f weights;
			weights.set(static_cast<hkFloat32>(boneWeights[0]), static_cast<hkFloat32>(boneWeights[1]), static_cast<hkFloat32>(boneWeights[2]), 1.0f);
			weights.mul(oneOver255);
			blendMatrix.setMul(weights.getComponent<0>(), c0);
			hkMatrix4f tmp1;
			tmp1.setMul(weights.getComponent<1>(), c1);
			hkMatrix4f tmp2;
			tmp2.setMul(weights.getComponent<2>(), c2);
			blendMatrix._add(tmp1);
			blendMatrix._add(tmp2);
			return blendMatrix;
		}
		static __forceinline const hkUint16* initBones(const hclObjectSpaceDeformer::ThreeBlendEntryBlock* b) { return b->m_boneIndices; }
		static __forceinline const hkUint8* initWeights(const hclObjectSpaceDeformer::ThreeBlendEntryBlock* b) { return b->m_boneWeights; }
		static __forceinline void advance(const hkUint16*& boneIndices, const hkUint8*& boneWeights) { boneIndices += 3; boneWeights += 3; }
	};

	template <>
	struct BlendTraits<hclObjectSpaceDeformer::FourBlendEntryBlock>
	{
		static __forceinline const hkMatrix4f& getMatrix(
			const hkUint16*& boneIndices,
			const hkUint8*& boneWeights,
			const hkMatrix4f* compositeMatrices,
			hkMatrix4f& blendMatrix,
			hkVector4fParameter oneOver255)
		{
			const hkMatrix4f& c0 = compositeMatrices[boneIndices[0]];
			const hkMatrix4f& c1 = compositeMatrices[boneIndices[1]];
			const hkMatrix4f& c2 = compositeMatrices[boneIndices[2]];
			const hkMatrix4f& c3 = compositeMatrices[boneIndices[3]];
			hkIntVector weightsInt;
			weightsInt.loadNotAligned<1>(reinterpret_cast<const hkUint32*>(boneWeights));
			weightsInt.setSplit8To32(weightsInt);
			hkVector4f weights;
			weightsInt.convertU32ToF32(weights);
			weights.mul(oneOver255);
			blendMatrix.setMul(weights.getComponent<0>(), c0);
			hkMatrix4f tmp1;
			tmp1.setMul(weights.getComponent<1>(), c1);
			hkMatrix4f tmp2;
			tmp2.setMul(weights.getComponent<2>(), c2);
			hkMatrix4f tmp3;
			tmp3.setMul(weights.getComponent<3>(), c3);
			blendMatrix._add(tmp1);
			blendMatrix._add(tmp2);
			blendMatrix._add(tmp3);
			return blendMatrix;
		}
		static __forceinline const hkUint16* initBones(const hclObjectSpaceDeformer::FourBlendEntryBlock* b) { return b->m_boneIndices; }
		static __forceinline const hkUint8* initWeights(const hclObjectSpaceDeformer::FourBlendEntryBlock* b) { return b->m_boneWeights; }
		static __forceinline void advance(const hkUint16*& boneIndices, const hkUint8*& boneWeights) { boneIndices += 4; boneWeights += 4; }
	};
}


template <typename LocalBlock, typename BlockData, typename PositionComponent, typename NormalComponent, typename TangentComponent, typename BiTangentComponent, typename BlendBlock>
void __cdecl hclObjectSpaceDeformer::_objectSpaceDeformBlock(
	const LocalBlock* currentBlendValues,
	const BlendBlock* currentBlendBlock,
	const hkMatrix4f* compositeMatrices,
	const PositionComponent& positionAccess,
	const NormalComponent& normalAccess,
	const TangentComponent& tangentAccess,
	const BiTangentComponent& biTangentAccess)
{
	hkMath::forcePrefetch<sizeof(BlendBlock)>(currentBlendBlock);
	BlockData posBlock(currentBlendValues->m_localPosition);
	BlockData normBlock(LocalBlock::getNormal(currentBlendValues));
	BlockData tanBlock(LocalBlock::getTangent(currentBlendValues));
	BlockData bitanBlock(LocalBlock::getBiTangent(currentBlendValues));
	const hkUint16* boneIndices = hclNSObjectSpaceDeformer::BlendTraits<BlendBlock>::initBones(currentBlendBlock);
	const hkUint8* boneWeights = hclNSObjectSpaceDeformer::BlendTraits<BlendBlock>::initWeights(currentBlendBlock);
	hkVector4f oneOver255;
	oneOver255.setAll(1.0f / 255.0f);
	for (int v = 0; v < 16; ++v)
	{
		typename PositionComponent::BlendData posBlend;
		typename NormalComponent::BlendData normBlend;
		typename TangentComponent::BlendData tanBlend;
		typename BiTangentComponent::BlendData bitanBlend;
		posBlock.unpack(posBlend);
		normBlock.unpack(normBlend);
		tanBlock.unpack(tanBlend);
		bitanBlock.unpack(bitanBlend);
		const hkUint16 vertexIndex = currentBlendBlock->m_vertexIndices[v];
		hkMatrix4f tempMatrix;
		const hkMatrix4f& blendMatrix = hclNSObjectSpaceDeformer::BlendTraits<BlendBlock>::getMatrix(boneIndices, boneWeights, compositeMatrices, tempMatrix, oneOver255);
		hclNSObjectSpaceDeformer::BlendTraits<BlendBlock>::advance(boneIndices, boneWeights);
		posBlend.transformPosition(blendMatrix);
		normBlend.transformDirection(blendMatrix);
		tanBlend.transformDirection(blendMatrix);
		bitanBlend.transformDirection(blendMatrix);
		posBlock.next();
		normBlock.next();
		tanBlock.next();
		bitanBlock.next();
		positionAccess.store(vertexIndex, posBlend);
		normalAccess.store(vertexIndex, normBlend);
		tangentAccess.store(vertexIndex, tanBlend);
		biTangentAccess.store(vertexIndex, bitanBlend);
	}
}

template <typename LocalBlock, typename BlockData, typename PositionComponent, typename NormalComponent, typename TangentComponent, typename BiTangentComponent>
void __cdecl hclObjectSpaceDeformer::_objectSpaceDeformOneBlendBlock(
	const LocalBlock* currentBlendValues,
	const OneBlendEntryBlock* current1BlendBlock,
	const hkMatrix4f* compositeMatrices,
	const PositionComponent& positionAccess,
	const NormalComponent& normalAccess,
	const TangentComponent& tangentAccess,
	const BiTangentComponent& biTangentAccess)
{
	hkMath::forcePrefetch<sizeof(OneBlendEntryBlock)>(current1BlendBlock);
	const hkUint16* boneIndices = current1BlendBlock->m_boneIndices;
	BlockData posBlock(currentBlendValues->m_localPosition);
	BlockData normBlock(LocalBlock::getNormal(currentBlendValues));
	BlockData tanBlock(LocalBlock::getTangent(currentBlendValues));
	BlockData bitanBlock(LocalBlock::getBiTangent(currentBlendValues));

	for (int v = 0; v < 16; ++v)
	{
		const hkUint16 vertexIndex = current1BlendBlock->m_vertexIndices[v];
		const hkMatrix4f& blendMatrix = compositeMatrices[*boneIndices];

		typename PositionComponent::BlendData posBlend;
		typename NormalComponent::BlendData normBlend;
		typename TangentComponent::BlendData tanBlend;
		typename BiTangentComponent::BlendData bitanBlend;

		posBlock.unpack(posBlend);
		normBlock.unpack(normBlend);
		tanBlock.unpack(tanBlend);
		bitanBlock.unpack(bitanBlend);

		posBlend.transformPosition(blendMatrix);
		normBlend.transformDirection(blendMatrix);
		tanBlend.transformDirection(blendMatrix);
		bitanBlend.transformDirection(blendMatrix);

		posBlock.next();
		normBlock.next();
		tanBlock.next();
		bitanBlock.next();

		++boneIndices;

		positionAccess.store(vertexIndex, posBlend);
		normalAccess.store(vertexIndex, normBlend);
		tangentAccess.store(vertexIndex, tanBlend);
		biTangentAccess.store(vertexIndex, bitanBlend);
	}
}

template void hclObjectSpaceDeformer::_objectSpaceDeformBlock<
	hclObjectSpaceDeformer::LocalBlockPNTB,
	hclNSObjectSpaceDeformer::PackedBlockData,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclObjectSpaceDeformer::FourBlendEntryBlock>(
	const hclObjectSpaceDeformer::LocalBlockPNTB*,
	const hclObjectSpaceDeformer::FourBlendEntryBlock*,
	const hkMatrix4f*,
	const hclNSObjectSpaceDeformer::SIMDComponent&,
	const hclNSObjectSpaceDeformer::FloatComponent&,
	const hclNSObjectSpaceDeformer::FloatComponent&,
	const hclNSObjectSpaceDeformer::FloatComponent&);
}   // namespace f4m_141ea24e0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141ea28f0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141ea28f0 {
// src: PC_PDB_2019 0x141ea28f0
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hclVectorBuffer
{
	void* m_bufferStart;
	hkUint32 m_numElements;
	hkUint8 m_stride;
	hkUint32 m_flags;
};

namespace hclNSObjectSpaceDeformer
{
	struct BaseComponent
	{
		struct BlendData
		{
			hkVector4f m_component;

			__forceinline void transformPosition(const hkMatrix4f& m)
			{
				m.transformPosition(m_component, m_component);
			}

			__forceinline void transformDirection(const hkMatrix4f& m)
			{
				m.transformDirection(m_component, m_component);
			}
		};

	};

	struct SIMDComponent : public BaseComponent
	{
		const hclVectorBuffer& m_vectorBuffer;

		__forceinline SIMDComponent(const hclVectorBuffer& vecBuf, hkUint16, hkUint16)
			: m_vectorBuffer(vecBuf)
		{
		}

		__forceinline void store(hkUint16 vIndex, BaseComponent::BlendData& blendData) const
		{
			hkVector4f* ptr = reinterpret_cast<hkVector4f*>(
				reinterpret_cast<char*>(m_vectorBuffer.m_bufferStart) + static_cast<hkUlong>(vIndex) * m_vectorBuffer.m_stride);
			*ptr = blendData.m_component;
		}

	};

	struct FloatComponent : public BaseComponent
	{
		const hclVectorBuffer& m_vectorBuffer;

		__forceinline FloatComponent(const hclVectorBuffer& vecBuf, hkUint16, hkUint16)
			: m_vectorBuffer(vecBuf)
		{
		}

		__forceinline void store(hkUint16 vIndex, BaseComponent::BlendData& blendData) const
		{
			hkFloat32* ptr = hkAddByteOffset(static_cast<hkFloat32*>(m_vectorBuffer.m_bufferStart), vIndex * m_vectorBuffer.m_stride);
			blendData.m_component.store<3, HK_IO_BYTE_ALIGNED>(ptr);
		}

	};

	struct PackedBlockData
	{
		const hkPackedVector3* m_currentPacked;

		__forceinline PackedBlockData(const hkPackedVector3* currentPacked) : m_currentPacked(currentPacked) {}
		__forceinline void next() { ++m_currentPacked; }
		__forceinline void unpack(BaseComponent::BlendData& component) { m_currentPacked->unpack(component.m_component); }
	};

}

class hclObjectSpaceDeformer
{
public:
	struct ThreeBlendEntryBlock
	{
		enum { NUM_BONES = 3 };
		hkUint16 m_vertexIndices[16];
		hkUint16 m_boneIndices[48];
		hkUint8 m_boneWeights[48];
	};

	struct LocalBlockPNTB
	{
		hkPackedVector3 m_localPosition[16];
		hkPackedVector3 m_localNormal[16];
		hkPackedVector3 m_localTangent[16];
		hkPackedVector3 m_localBiTangent[16];
		static __forceinline const hkPackedVector3* getNormal(const LocalBlockPNTB* b) { return b->m_localNormal; }
		static __forceinline const hkPackedVector3* getTangent(const LocalBlockPNTB* b) { return b->m_localTangent; }
		static __forceinline const hkPackedVector3* getBiTangent(const LocalBlockPNTB* b) { return b->m_localBiTangent; }
	};

	template <typename LocalBlock, typename BlockData, typename PositionComponent, typename NormalComponent, typename TangentComponent, typename BiTangentComponent, typename BlendBlock>
	static void __cdecl _objectSpaceDeformBlock(
		const LocalBlock* currentBlendValues,
		const BlendBlock* currentBlendBlock,
		const hkMatrix4f* compositeMatrices,
		const PositionComponent& positionAccess,
		const NormalComponent& normalAccess,
		const TangentComponent& tangentAccess,
		const BiTangentComponent& biTangentAccess);

};

template <typename LocalBlock, typename BlockData, typename PositionComponent, typename NormalComponent, typename TangentComponent, typename BiTangentComponent, typename BlendBlock>
void __cdecl hclObjectSpaceDeformer::_objectSpaceDeformBlock(
	const LocalBlock* currentBlendValues,
	const BlendBlock* currentBlendBlock,
	const hkMatrix4f* compositeMatrices,
	const PositionComponent& positionAccess,
	const NormalComponent& normalAccess,
	const TangentComponent& tangentAccess,
	const BiTangentComponent& biTangentAccess)
{
	hkMath::forcePrefetch<sizeof(BlendBlock)>(currentBlendBlock);
	BlockData posBlock(currentBlendValues->m_localPosition);
	BlockData normBlock(LocalBlock::getNormal(currentBlendValues));
	BlockData tanBlock(LocalBlock::getTangent(currentBlendValues));
	BlockData bitanBlock(LocalBlock::getBiTangent(currentBlendValues));

	const hkUint16* boneIndices = currentBlendBlock->m_boneIndices;
	const hkUint8* boneWeights = currentBlendBlock->m_boneWeights;
	hkVector4f oneOver255;
	oneOver255.setAll(1.0f / 255.0f);
	hkIntVector zero;
	zero.setZero();

	for (int v = 0; v < 16; ++v)
	{
		typename PositionComponent::BlendData posBlend;
		typename NormalComponent::BlendData normBlend;
		typename TangentComponent::BlendData tanBlend;
		typename BiTangentComponent::BlendData bitanBlend;

		posBlock.unpack(posBlend);
		normBlock.unpack(normBlend);
		tanBlock.unpack(tanBlend);
		bitanBlock.unpack(bitanBlend);

		const hkUint16 vertexIndex = currentBlendBlock->m_vertexIndices[v];

		hkMatrix4f blendMatrix;
		if (BlendBlock::NUM_BONES == 2)
		{
			const hkMatrix4f& c0 = compositeMatrices[boneIndices[0]];
			const hkMatrix4f& c1 = compositeMatrices[boneIndices[1]];
			hkIntVector weightsInt;
			weightsInt.loadNotAligned<1>(reinterpret_cast<const hkUint32*>(boneWeights));
			weightsInt.setCombineHead8To16(zero, weightsInt);
			weightsInt.setCombineHead16To32(zero, weightsInt);
			hkVector4f weights;
			weightsInt.convertU32ToF32(weights);
			weights.mul(oneOver255);
			blendMatrix.setMul(weights.getComponent<0>(), c0);
			hkMatrix4f tmp1;
			tmp1.setMul(weights.getComponent<1>(), c1);
			blendMatrix._add(tmp1);
		}
		else if (BlendBlock::NUM_BONES == 3)
		{
			const hkMatrix4f& c0 = compositeMatrices[boneIndices[0]];
			const hkMatrix4f& c1 = compositeMatrices[boneIndices[1]];
			const hkMatrix4f& c2 = compositeMatrices[boneIndices[2]];
			hkVector4f weights;
			weights.set(static_cast<hkFloat32>(boneWeights[0]), static_cast<hkFloat32>(boneWeights[1]), static_cast<hkFloat32>(boneWeights[2]), 1.0f);
			weights.mul(oneOver255);
			blendMatrix.setMul(weights.getComponent<0>(), c0);
			hkMatrix4f tmp1;
			tmp1.setMul(weights.getComponent<1>(), c1);
			hkMatrix4f tmp2;
			tmp2.setMul(weights.getComponent<2>(), c2);
			blendMatrix._add(tmp1);
			blendMatrix._add(tmp2);
		}
		else if (BlendBlock::NUM_BONES == 4)
		{
			const hkMatrix4f& c0 = compositeMatrices[boneIndices[0]];
			const hkMatrix4f& c1 = compositeMatrices[boneIndices[1]];
			const hkMatrix4f& c2 = compositeMatrices[boneIndices[2]];
			const hkMatrix4f& c3 = compositeMatrices[boneIndices[3]];
			hkIntVector weightsInt;
			weightsInt.loadNotAligned<1>(reinterpret_cast<const hkUint32*>(boneWeights));
			weightsInt.setCombineHead8To16(zero, weightsInt);
			weightsInt.setCombineHead16To32(zero, weightsInt);
			hkVector4f weights;
			weightsInt.convertU32ToF32(weights);
			weights.mul(oneOver255);
			blendMatrix.setMul(weights.getComponent<0>(), c0);
			hkMatrix4f tmp1;
			tmp1.setMul(weights.getComponent<1>(), c1);
			hkMatrix4f tmp2;
			tmp2.setMul(weights.getComponent<2>(), c2);
			hkMatrix4f tmp3;
			tmp3.setMul(weights.getComponent<3>(), c3);
			blendMatrix._add(tmp1);
			blendMatrix._add(tmp2);
			blendMatrix._add(tmp3);
		}

		boneIndices += BlendBlock::NUM_BONES;
		boneWeights += BlendBlock::NUM_BONES;

		posBlend.transformPosition(blendMatrix);
		normBlend.transformDirection(blendMatrix);
		tanBlend.transformDirection(blendMatrix);
		bitanBlend.transformDirection(blendMatrix);

		posBlock.next();
		normBlock.next();
		tanBlock.next();
		bitanBlock.next();

		positionAccess.store(vertexIndex, posBlend);
		normalAccess.store(vertexIndex, normBlend);
		tangentAccess.store(vertexIndex, tanBlend);
		biTangentAccess.store(vertexIndex, bitanBlend);
	}
}

template void hclObjectSpaceDeformer::_objectSpaceDeformBlock<
	hclObjectSpaceDeformer::LocalBlockPNTB,
	hclNSObjectSpaceDeformer::PackedBlockData,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclObjectSpaceDeformer::ThreeBlendEntryBlock>(
	const hclObjectSpaceDeformer::LocalBlockPNTB*,
	const hclObjectSpaceDeformer::ThreeBlendEntryBlock*,
	const hkMatrix4f*,
	const hclNSObjectSpaceDeformer::SIMDComponent&,
	const hclNSObjectSpaceDeformer::FloatComponent&,
	const hclNSObjectSpaceDeformer::FloatComponent&,
	const hclNSObjectSpaceDeformer::FloatComponent&);
}   // namespace f4m_141ea28f0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141ea2ca0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141ea2ca0 {
// src: PC_PDB_2019 0x141ea2ca0
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hclVectorBuffer
{
	void* m_bufferStart;
	hkUint32 m_numElements;
	hkUint8 m_stride;
	hkUint32 m_flags;
};

namespace hclNSObjectSpaceDeformer
{
	struct BaseComponent
	{
		struct BlendData
		{
			hkVector4f m_component;

			__forceinline void transformPosition(const hkMatrix4f& m)
			{
				m.transformPosition(m_component, m_component);
			}

			__forceinline void transformDirection(const hkMatrix4f& m)
			{
				hkVector4f tmp;
				m.transformDirection(m_component, tmp);
				m_component = tmp;
			}
		};

	};

	struct SIMDComponent : public BaseComponent
	{
		const hclVectorBuffer& m_vectorBuffer;

		__forceinline SIMDComponent(const hclVectorBuffer& vecBuf, hkUint16, hkUint16)
			: m_vectorBuffer(vecBuf)
		{
		}

		__forceinline void store(hkUint16 vIndex, BaseComponent::BlendData& blendData) const
		{
			hkVector4f* ptr = reinterpret_cast<hkVector4f*>(
				reinterpret_cast<char*>(m_vectorBuffer.m_bufferStart) + static_cast<hkUlong>(vIndex) * m_vectorBuffer.m_stride);
			*ptr = blendData.m_component;
		}

	};

	struct FloatComponent : public BaseComponent
	{
		const hclVectorBuffer& m_vectorBuffer;

		__forceinline FloatComponent(const hclVectorBuffer& vecBuf, hkUint16, hkUint16)
			: m_vectorBuffer(vecBuf)
		{
		}

		__forceinline void store(hkUint16 vIndex, BaseComponent::BlendData& blendData) const
		{
			hkFloat32* ptr = hkAddByteOffset(static_cast<hkFloat32*>(m_vectorBuffer.m_bufferStart), vIndex * m_vectorBuffer.m_stride);
			blendData.m_component.store<3, HK_IO_BYTE_ALIGNED>(ptr);
		}

	};

	struct PackedBlockData
	{
		const hkPackedVector3* m_currentPacked;

		__forceinline PackedBlockData(const hkPackedVector3* currentPacked) : m_currentPacked(currentPacked) {}
		__forceinline void next() { ++m_currentPacked; }
		__forceinline void unpack(BaseComponent::BlendData& component) { m_currentPacked->unpack(component.m_component); }
	};

}

class hclObjectSpaceDeformer
{
public:
	struct TwoBlendEntryBlock
	{
		enum { NUM_BONES = 2 };
		hkUint16 m_vertexIndices[16];
		hkUint16 m_boneIndices[32];
		hkUint8 m_boneWeights[32];
	};

	struct LocalBlockPNTB
	{
		hkPackedVector3 m_localPosition[16];
		hkPackedVector3 m_localNormal[16];
		hkPackedVector3 m_localTangent[16];
		hkPackedVector3 m_localBiTangent[16];
		static __forceinline const hkPackedVector3* getNormal(const LocalBlockPNTB* b) { return b->m_localNormal; }
		static __forceinline const hkPackedVector3* getTangent(const LocalBlockPNTB* b) { return b->m_localTangent; }
		static __forceinline const hkPackedVector3* getBiTangent(const LocalBlockPNTB* b) { return b->m_localBiTangent; }
	};

	template <typename LocalBlock, typename BlockData, typename PositionComponent, typename NormalComponent, typename TangentComponent, typename BiTangentComponent, typename BlendBlock>
	static void __cdecl _objectSpaceDeformBlock(
		const LocalBlock* currentBlendValues,
		const BlendBlock* currentBlendBlock,
		const hkMatrix4f* compositeMatrices,
		const PositionComponent& positionAccess,
		const NormalComponent& normalAccess,
		const TangentComponent& tangentAccess,
		const BiTangentComponent& biTangentAccess);

};

template <typename LocalBlock, typename BlockData, typename PositionComponent, typename NormalComponent, typename TangentComponent, typename BiTangentComponent, typename BlendBlock>
void __cdecl hclObjectSpaceDeformer::_objectSpaceDeformBlock(
	const LocalBlock* currentBlendValues,
	const BlendBlock* currentBlendBlock,
	const hkMatrix4f* compositeMatrices,
	const PositionComponent& positionAccess,
	const NormalComponent& normalAccess,
	const TangentComponent& tangentAccess,
	const BiTangentComponent& biTangentAccess)
{
	hkMath::forcePrefetch<sizeof(BlendBlock)>(currentBlendBlock);
	BlockData posBlock(currentBlendValues->m_localPosition);
	BlockData normBlock(LocalBlock::getNormal(currentBlendValues));
	BlockData tanBlock(LocalBlock::getTangent(currentBlendValues));
	BlockData bitanBlock(LocalBlock::getBiTangent(currentBlendValues));

	const hkUint16* boneIndices = currentBlendBlock->m_boneIndices;
	const hkUint8* boneWeights = currentBlendBlock->m_boneWeights;

	for (int v = 0; v < 16; ++v)
	{
		typename PositionComponent::BlendData posBlend;
		typename NormalComponent::BlendData normBlend;
		typename TangentComponent::BlendData tanBlend;
		typename BiTangentComponent::BlendData bitanBlend;

		posBlock.unpack(posBlend);
		normBlock.unpack(normBlend);
		tanBlock.unpack(tanBlend);
		bitanBlock.unpack(bitanBlend);

		const hkUint16 vertexIndex = currentBlendBlock->m_vertexIndices[v];

		hkMatrix4f blendMatrix;
		if (BlendBlock::NUM_BONES == 2)
		{
			const hkMatrix4f& c0 = compositeMatrices[boneIndices[0]];
			const hkMatrix4f& c1 = compositeMatrices[boneIndices[1]];
			hkIntVector weightsInt;
			weightsInt.loadNotAligned<1>(reinterpret_cast<const hkUint32*>(boneWeights));
			weightsInt.setSplit8To32(weightsInt);
			hkVector4f weights;
			weightsInt.convertU32ToF32(weights);
			hkVector4f oneOver255;
			oneOver255.setAll(1.0f / 255.0f);
			weights.mul(oneOver255);
			blendMatrix.setMul(weights.getComponent<0>(), c0);
			hkMatrix4f tmp1;
			tmp1.setMul(weights.getComponent<1>(), c1);
			blendMatrix._add(tmp1);
		}
		else if (BlendBlock::NUM_BONES == 3)
		{
			const hkMatrix4f& c0 = compositeMatrices[boneIndices[0]];
			const hkMatrix4f& c1 = compositeMatrices[boneIndices[1]];
			const hkMatrix4f& c2 = compositeMatrices[boneIndices[2]];
			hkVector4f weights;
			weights.set(static_cast<hkFloat32>(boneWeights[0]), static_cast<hkFloat32>(boneWeights[1]), static_cast<hkFloat32>(boneWeights[2]), 1.0f);
			hkVector4f oneOver255;
			oneOver255.setAll(1.0f / 255.0f);
			weights.mul(oneOver255);
			blendMatrix.setMul(weights.getComponent<0>(), c0);
			hkMatrix4f tmp1;
			tmp1.setMul(weights.getComponent<1>(), c1);
			hkMatrix4f tmp2;
			tmp2.setMul(weights.getComponent<2>(), c2);
			blendMatrix._add(tmp1);
			blendMatrix._add(tmp2);
		}
		else if (BlendBlock::NUM_BONES == 4)
		{
			const hkMatrix4f& c0 = compositeMatrices[boneIndices[0]];
			const hkMatrix4f& c1 = compositeMatrices[boneIndices[1]];
			const hkMatrix4f& c2 = compositeMatrices[boneIndices[2]];
			const hkMatrix4f& c3 = compositeMatrices[boneIndices[3]];
			hkIntVector weightsInt;
			weightsInt.loadNotAligned<1>(reinterpret_cast<const hkUint32*>(boneWeights));
			weightsInt.setSplit8To32(weightsInt);
			hkVector4f weights;
			weightsInt.convertU32ToF32(weights);
			hkVector4f oneOver255;
			oneOver255.setAll(1.0f / 255.0f);
			weights.mul(oneOver255);
			blendMatrix.setMul(weights.getComponent<0>(), c0);
			hkMatrix4f tmp1;
			tmp1.setMul(weights.getComponent<1>(), c1);
			hkMatrix4f tmp2;
			tmp2.setMul(weights.getComponent<2>(), c2);
			hkMatrix4f tmp3;
			tmp3.setMul(weights.getComponent<3>(), c3);
			blendMatrix._add(tmp1);
			blendMatrix._add(tmp2);
			blendMatrix._add(tmp3);
		}

		boneIndices += BlendBlock::NUM_BONES;
		boneWeights += BlendBlock::NUM_BONES;

		posBlend.transformPosition(blendMatrix);
		normBlend.transformDirection(blendMatrix);
		tanBlend.transformDirection(blendMatrix);
		bitanBlend.transformDirection(blendMatrix);

		posBlock.next();
		normBlock.next();
		tanBlock.next();
		bitanBlock.next();

		positionAccess.store(vertexIndex, posBlend);
		normalAccess.store(vertexIndex, normBlend);
		tangentAccess.store(vertexIndex, tanBlend);
		biTangentAccess.store(vertexIndex, bitanBlend);
	}
}

template void hclObjectSpaceDeformer::_objectSpaceDeformBlock<
	hclObjectSpaceDeformer::LocalBlockPNTB,
	hclNSObjectSpaceDeformer::PackedBlockData,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclObjectSpaceDeformer::TwoBlendEntryBlock>(
	const hclObjectSpaceDeformer::LocalBlockPNTB*,
	const hclObjectSpaceDeformer::TwoBlendEntryBlock*,
	const hkMatrix4f*,
	const hclNSObjectSpaceDeformer::SIMDComponent&,
	const hclNSObjectSpaceDeformer::FloatComponent&,
	const hclNSObjectSpaceDeformer::FloatComponent&,
	const hclNSObjectSpaceDeformer::FloatComponent&);
}   // namespace f4m_141ea2ca0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141ea2fe0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141ea2fe0 {
// src: PC_PDB_2019 0x141ea2fe0
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hclVectorBuffer
{
	void* m_bufferStart;
	hkUint32 m_numElements;
	hkUint8 m_stride;
	hkUint32 m_flags;
};

namespace hclNSObjectSpaceDeformer
{
	struct BaseComponent
	{
		struct BlendData
		{
			hkVector4f m_component;

			__forceinline void transformPosition(const hkMatrix4f& m)
			{
				m.transformPosition(m_component, m_component);
			}

			__forceinline void transformDirection(const hkMatrix4f& m)
			{
				m.transformDirection(m_component, m_component);
			}
		};

	};

	struct FloatComponent : public BaseComponent
	{
		const hclVectorBuffer& m_vectorBuffer;

		__forceinline FloatComponent(const hclVectorBuffer& vecBuf, hkUint16, hkUint16)
			: m_vectorBuffer(vecBuf)
		{
		}

		__forceinline void store(hkUint16 vIndex, BaseComponent::BlendData& blendData) const
		{
			hkFloat32* ptr = hkAddByteOffset(static_cast<hkFloat32*>(m_vectorBuffer.m_bufferStart), vIndex * m_vectorBuffer.m_stride);
			blendData.m_component.store<3, HK_IO_BYTE_ALIGNED>(ptr);
		}

	};

	struct UnpackedBlockData
	{
		const hkVector4f* m_currentUnpacked;

		__forceinline UnpackedBlockData(const hkVector4f* currentUnpacked) : m_currentUnpacked(currentUnpacked) {}
		__forceinline void next() { ++m_currentUnpacked; }
		__forceinline void unpack(BaseComponent::BlendData& component) { component.m_component = *m_currentUnpacked; }
	};
}

class hclObjectSpaceDeformer
{
public:
	struct FourBlendEntryBlock
	{
		enum { NUM_BONES = 4 };
		hkUint16 m_vertexIndices[16];
		hkUint16 m_boneIndices[64];
		hkUint8 m_boneWeights[64];
	};

	struct LocalBlockUnpackedPNTB
	{
		hkVector4f m_localPosition[16];
		hkVector4f m_localNormal[16];
		hkVector4f m_localTangent[16];
		hkVector4f m_localBiTangent[16];
		static __forceinline const hkVector4f* getNormal(const LocalBlockUnpackedPNTB* b) { return b->m_localNormal; }
		static __forceinline const hkVector4f* getTangent(const LocalBlockUnpackedPNTB* b) { return b->m_localTangent; }
		static __forceinline const hkVector4f* getBiTangent(const LocalBlockUnpackedPNTB* b) { return b->m_localBiTangent; }
	};

	template <typename LocalBlock, typename BlockData, typename PositionComponent, typename NormalComponent, typename TangentComponent, typename BiTangentComponent, typename BlendBlock>
	static void __cdecl _objectSpaceDeformBlock(
		const LocalBlock* currentBlendValues,
		const BlendBlock* currentBlendBlock,
		const hkMatrix4f* compositeMatrices,
		const PositionComponent& positionAccess,
		const NormalComponent& normalAccess,
		const TangentComponent& tangentAccess,
		const BiTangentComponent& biTangentAccess);

};

template <typename LocalBlock, typename BlockData, typename PositionComponent, typename NormalComponent, typename TangentComponent, typename BiTangentComponent, typename BlendBlock>
void __cdecl hclObjectSpaceDeformer::_objectSpaceDeformBlock(
	const LocalBlock* currentBlendValues,
	const BlendBlock* currentBlendBlock,
	const hkMatrix4f* compositeMatrices,
	const PositionComponent& positionAccess,
	const NormalComponent& normalAccess,
	const TangentComponent& tangentAccess,
	const BiTangentComponent& biTangentAccess)
{
	hkMath::forcePrefetch<sizeof(BlendBlock)>(currentBlendBlock);
	BlockData posBlock(currentBlendValues->m_localPosition);
	BlockData normBlock(LocalBlock::getNormal(currentBlendValues));
	BlockData tanBlock(LocalBlock::getTangent(currentBlendValues));
	BlockData bitanBlock(LocalBlock::getBiTangent(currentBlendValues));

	const hkUint16* boneIndices = currentBlendBlock->m_boneIndices;
	const hkUint8* boneWeights = currentBlendBlock->m_boneWeights;
	hkVector4f oneOver255;
	oneOver255.setAll(1.0f / 255.0f);

	for (int v = 0; v < 16; ++v)
	{
		typename PositionComponent::BlendData posBlend;
		typename NormalComponent::BlendData normBlend;
		typename TangentComponent::BlendData tanBlend;
		typename BiTangentComponent::BlendData bitanBlend;

		posBlock.unpack(posBlend);
		normBlock.unpack(normBlend);
		tanBlock.unpack(tanBlend);
		bitanBlock.unpack(bitanBlend);

		const hkUint16 vertexIndex = currentBlendBlock->m_vertexIndices[v];

		hkMatrix4f blendMatrix;
		if (BlendBlock::NUM_BONES == 2)
		{
			hkIntVector weightsInt;
			weightsInt.loadNotAligned<1>(reinterpret_cast<const hkUint32*>(boneWeights));
			weightsInt.setSplit8To32(weightsInt);
			hkVector4f weights;
			weightsInt.convertU32ToF32(weights);
			weights.mul(oneOver255);
			const hkMatrix4f& c0 = compositeMatrices[boneIndices[0]];
			const hkMatrix4f& c1 = compositeMatrices[boneIndices[1]];
			blendMatrix.setMul(weights.getComponent<0>(), c0);
			hkMatrix4f tmp1;
			tmp1.setMul(weights.getComponent<1>(), c1);
			blendMatrix._add(tmp1);
		}
		else if (BlendBlock::NUM_BONES == 3)
		{
			hkVector4f weights;
			weights.set(static_cast<hkFloat32>(boneWeights[0]), static_cast<hkFloat32>(boneWeights[1]), static_cast<hkFloat32>(boneWeights[2]), 1.0f);
			weights.mul(oneOver255);
			const hkMatrix4f& c0 = compositeMatrices[boneIndices[0]];
			const hkMatrix4f& c1 = compositeMatrices[boneIndices[1]];
			const hkMatrix4f& c2 = compositeMatrices[boneIndices[2]];
			blendMatrix.setMul(weights.getComponent<0>(), c0);
			hkMatrix4f tmp1;
			tmp1.setMul(weights.getComponent<1>(), c1);
			hkMatrix4f tmp2;
			tmp2.setMul(weights.getComponent<2>(), c2);
			blendMatrix._add(tmp1);
			blendMatrix._add(tmp2);
		}
		else if (BlendBlock::NUM_BONES == 4)
		{
			hkIntVector weightsInt;
			weightsInt.loadNotAligned<1>(reinterpret_cast<const hkUint32*>(boneWeights));
			weightsInt.setSplit8To32(weightsInt);
			hkVector4f weights;
			weightsInt.convertU32ToF32(weights);
			weights.mul(oneOver255);
			const hkMatrix4f& c0 = compositeMatrices[boneIndices[0]];
			const hkMatrix4f& c1 = compositeMatrices[boneIndices[1]];
			const hkMatrix4f& c2 = compositeMatrices[boneIndices[2]];
			const hkMatrix4f& c3 = compositeMatrices[boneIndices[3]];
			blendMatrix.setMul(weights.getComponent<0>(), c0);
			hkMatrix4f tmp1;
			tmp1.setMul(weights.getComponent<1>(), c1);
			hkMatrix4f tmp2;
			tmp2.setMul(weights.getComponent<2>(), c2);
			hkMatrix4f tmp3;
			tmp3.setMul(weights.getComponent<3>(), c3);
			blendMatrix._add(tmp1);
			blendMatrix._add(tmp2);
			blendMatrix._add(tmp3);
		}

		boneIndices += BlendBlock::NUM_BONES;
		boneWeights += BlendBlock::NUM_BONES;

		posBlend.transformPosition(blendMatrix);
		normBlend.transformDirection(blendMatrix);
		tanBlend.transformDirection(blendMatrix);
		bitanBlend.transformDirection(blendMatrix);

		posBlock.next();
		normBlock.next();
		tanBlock.next();
		bitanBlock.next();

		positionAccess.store(vertexIndex, posBlend);
		normalAccess.store(vertexIndex, normBlend);
		tangentAccess.store(vertexIndex, tanBlend);
		biTangentAccess.store(vertexIndex, bitanBlend);
	}
}

template void hclObjectSpaceDeformer::_objectSpaceDeformBlock<
	hclObjectSpaceDeformer::LocalBlockUnpackedPNTB,
	hclNSObjectSpaceDeformer::UnpackedBlockData,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclNSObjectSpaceDeformer::FloatComponent,
	hclObjectSpaceDeformer::FourBlendEntryBlock>(
	const hclObjectSpaceDeformer::LocalBlockUnpackedPNTB*,
	const hclObjectSpaceDeformer::FourBlendEntryBlock*,
	const hkMatrix4f*,
	const hclNSObjectSpaceDeformer::FloatComponent&,
	const hclNSObjectSpaceDeformer::FloatComponent&,
	const hclNSObjectSpaceDeformer::FloatComponent&,
	const hclNSObjectSpaceDeformer::FloatComponent&);
}   // namespace f4m_141ea2fe0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
