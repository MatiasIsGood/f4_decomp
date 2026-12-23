// src/f4staging/f4blk_141e80000_9_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141e89110
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141e89110 {
// src: PC_PDB_2019 0x141e89110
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

	struct IgnoreComponent
	{
		struct BlendData
		{
			__forceinline void transformPosition(const hkMatrix4f&) {}
			__forceinline void transformDirection(const hkMatrix4f&) {}
		};

		__forceinline IgnoreComponent(const hclVectorBuffer&, hkUint16, hkUint16) {}
		__forceinline void store(hkUint16, BlendData&) const {}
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
	struct OneBlendEntryBlock
	{
		enum { NUM_BONES = 1 };
		hkUint16 m_vertexIndices[16];
		hkUint16 m_boneIndices[16];
	};

	struct LocalBlockUnpackedP
	{
		hkVector4f m_localPosition[16];
		static __forceinline const hkVector4f* getNormal(const LocalBlockUnpackedP*) { return 0; }
		static __forceinline const hkVector4f* getTangent(const LocalBlockUnpackedP*) { return 0; }
		static __forceinline const hkVector4f* getBiTangent(const LocalBlockUnpackedP*) { return 0; }
	};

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

template void hclObjectSpaceDeformer::_objectSpaceDeformOneBlendBlock<
	hclObjectSpaceDeformer::LocalBlockUnpackedP,
	hclNSObjectSpaceDeformer::UnpackedBlockData,
	hclNSObjectSpaceDeformer::SIMDComponent,
	hclNSObjectSpaceDeformer::IgnoreComponent,
	hclNSObjectSpaceDeformer::IgnoreComponent,
	hclNSObjectSpaceDeformer::IgnoreComponent>(
	const hclObjectSpaceDeformer::LocalBlockUnpackedP*,
	const hclObjectSpaceDeformer::OneBlendEntryBlock*,
	const hkMatrix4f*,
	const hclNSObjectSpaceDeformer::SIMDComponent&,
	const hclNSObjectSpaceDeformer::IgnoreComponent&,
	const hclNSObjectSpaceDeformer::IgnoreComponent&,
	const hclNSObjectSpaceDeformer::IgnoreComponent&);
}   // namespace f4m_141e89110
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
