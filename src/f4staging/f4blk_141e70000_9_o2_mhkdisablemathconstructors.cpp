// src/f4staging/f4blk_141e70000_9_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141e79150
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141e79150 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hclVectorBuffer {
    hkUint8 *m_bufferStart;
    hkUint32 m_numElements;
    hkUint8 m_stride;
};

namespace hclNSBoneSpaceDeformer {
struct SIMDComponent {
    hclVectorBuffer *m_buffer;
    __forceinline void set(hkUint32 vertexIndex, const hkVector4f &value) const {
        *reinterpret_cast<hkVector4f *>(m_buffer->m_bufferStart + m_buffer->m_stride * vertexIndex) = value;
    }
};
struct FloatComponent {
    hclVectorBuffer *m_buffer;
    __forceinline void set(hkUint32 vertexIndex, const hkVector4f &value) const {
        value.store<3, HK_IO_NATIVE_ALIGNED>(
            reinterpret_cast<hkFloat32 *>(m_buffer->m_bufferStart + m_buffer->m_stride * vertexIndex));
    }
};
struct UnpackedBlockData {
    const hkVector4f *m_current;
    hkVector4f get() const { return *m_current; }
    void next() { ++m_current; }
};
} // namespace hclNSBoneSpaceDeformer

class hclBoneSpaceDeformer {
  public:
    struct LocalBlockUnpackedPNTB {
        hkVector4f m_localPosition[16];
        hkVector4f m_localNormal[16];
        hkVector4f m_localTangent[16];
        hkVector4f m_localBiTangent[16];
    };
    struct TwoBlendEntryBlock {
        enum { NUM_VERTICES = 8, NUM_BLENDS = 2 };
        hkUint16 m_vertexIndices[NUM_VERTICES];
        hkUint16 m_boneIndices[NUM_VERTICES * NUM_BLENDS];
    };
    struct BlendedPNTB {
        hkVector4f m_position;
        hkVector4f m_normal;
        hkVector4f m_tangent;
        hkVector4f m_biTangent;
    };
    template <class LocalBlock, class BlockData, class PositionAccess, class NormalAccess, class TangentAccess,
              class BiTangentAccess, class EntryBlock>
    static void _boneSpaceDeformBlock(const LocalBlock *currentBlendValues, const EntryBlock *currentBlendBlock,
                                      const hkMatrix4f *compositeMatrices, const PositionAccess &positionAccess,
                                      const NormalAccess &normalAccess, const TangentAccess &tangentAccess,
                                      const BiTangentAccess &biTangentAccess);
};

// src: PC_PDB_2019 0x141e79150
template <class LocalBlock, class BlockData, class PositionAccess, class NormalAccess, class TangentAccess,
          class BiTangentAccess, class EntryBlock>
void hclBoneSpaceDeformer::_boneSpaceDeformBlock(const LocalBlock *currentBlendValues,
                                                 const EntryBlock *currentBlendBlock,
                                                 const hkMatrix4f *compositeMatrices,
                                                 const PositionAccess &positionAccess,
                                                 const NormalAccess &normalAccess,
                                                 const TangentAccess &tangentAccess,
                                                 const BiTangentAccess &biTangentAccess) {
    _mm_prefetch(reinterpret_cast<const char *>(currentBlendBlock), _MM_HINT_NTA);
    const hkVector4f *localPosition = currentBlendValues->m_localPosition;
    BlockData localNormal = {currentBlendValues->m_localNormal};
    BlockData localTangent = {currentBlendValues->m_localTangent};
    BlockData localBiTangent = {currentBlendValues->m_localBiTangent};
    const hkUint16 *boneIndex = currentBlendBlock->m_boneIndices;
    for (int vertex = 0; vertex < EntryBlock::NUM_VERTICES; ++vertex) {
        const hkUint32 vertexIndex = currentBlendBlock->m_vertexIndices[vertex];
        hkVector4f position, normal, tangent, biTangent;
        position.setZero();
        normal.setZero();
        tangent.setZero();
        biTangent.setZero();
        for (int blend = 0; blend < EntryBlock::NUM_BLENDS; ++blend) {
            const hkVector4f blendNormal = localNormal.get();
            const hkVector4f blendTangent = localTangent.get();
            const hkVector4f blendBiTangent = localBiTangent.get();
            const hkMatrix4f &boneMatrix = compositeMatrices[*boneIndex];
            BlendedPNTB blended;
            boneMatrix.transformDirection(blendNormal, blended.m_normal);
            boneMatrix.transformDirection(blendTangent, blended.m_tangent);
            boneMatrix.transformDirection(blendBiTangent, blended.m_biTangent);
            boneMatrix.multiplyVector(*localPosition, blended.m_position);
            position.add(blended.m_position);
            normal.add(blended.m_normal);
            tangent.add(blended.m_tangent);
            biTangent.add(blended.m_biTangent);
            ++localPosition;
            localNormal.next();
            localTangent.next();
            localBiTangent.next();
            ++boneIndex;
        }
        positionAccess.set(vertexIndex, position);
        normalAccess.set(vertexIndex, normal);
        tangentAccess.set(vertexIndex, tangent);
        biTangentAccess.set(vertexIndex, biTangent);
    }
}

template void hclBoneSpaceDeformer::_boneSpaceDeformBlock<
    hclBoneSpaceDeformer::LocalBlockUnpackedPNTB, hclNSBoneSpaceDeformer::UnpackedBlockData,
    hclNSBoneSpaceDeformer::SIMDComponent, hclNSBoneSpaceDeformer::SIMDComponent,
    hclNSBoneSpaceDeformer::FloatComponent, hclNSBoneSpaceDeformer::FloatComponent,
    hclBoneSpaceDeformer::TwoBlendEntryBlock>(
    const hclBoneSpaceDeformer::LocalBlockUnpackedPNTB *, const hclBoneSpaceDeformer::TwoBlendEntryBlock *,
    const hkMatrix4f *, const hclNSBoneSpaceDeformer::SIMDComponent &, const hclNSBoneSpaceDeformer::SIMDComponent &,
    const hclNSBoneSpaceDeformer::FloatComponent &, const hclNSBoneSpaceDeformer::FloatComponent &);
}   // namespace f4m_141e79150
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e793d0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141e793d0 {
// src: PC_PDB_2019 0x141e793d0
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hclVectorBuffer
{
	void* m_bufferStart;
	unsigned int m_numElements;
	unsigned char m_stride;
	unsigned int m_flags;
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

		__forceinline void store(unsigned int, const hkVector4f&) const {}
		__forceinline void store(unsigned int, BlendData&) const {}
		__forceinline void store(unsigned int, VertexData&) const {}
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
	};

	struct FloatComponent : public BaseComponent
	{
		const hclVectorBuffer& m_vectorBuffer;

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
	};
}

class hclBoneSpaceDeformer
{
public:
	struct FourBlendEntryBlock
	{
		enum { NUM_VERTICES = 4, NUM_BONES = 4 };
		unsigned short m_vertexIndices[4];
		unsigned short m_boneIndices[16];
		unsigned char m_padding[8];
	};

	struct LocalBlockUnpackedPNTB
	{
		hkVector4f m_localPosition[16];
		hkVector4f m_localNormal[16];
		hkVector4f m_localTangent[16];
		hkVector4f m_localBiTangent[16];
	};

	static __forceinline const hkVector4f* getLocalNormal(const LocalBlockUnpackedPNTB* b) { return b->m_localNormal; }
	static __forceinline const hkVector4f* getLocalTangent(const LocalBlockUnpackedPNTB* b) { return b->m_localTangent; }
	static __forceinline const hkVector4f* getLocalBiTangent(const LocalBlockUnpackedPNTB* b) { return b->m_localBiTangent; }

	template <typename LOCAL_BLOCK, typename BLOCK_DATA, typename POS_COMP, typename NORM_COMP, typename TANG_COMP, typename BITANG_COMP, typename ENTRY_BLOCK>
	static void _boneSpaceDeformBlock(
		const LOCAL_BLOCK* currentBlendValues,
		const ENTRY_BLOCK* currentBlendBlock,
		const hkMatrix4f* compositeMatrices,
		const POS_COMP& positionAccess,
		const NORM_COMP& normalAccess,
		const TANG_COMP& tangentAccess,
		const BITANG_COMP& biTangentAccess);
};

template <typename LOCAL_BLOCK, typename BLOCK_DATA, typename POS_COMP, typename NORM_COMP, typename TANG_COMP, typename BITANG_COMP, typename ENTRY_BLOCK>
void hclBoneSpaceDeformer::_boneSpaceDeformBlock(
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

template void hclBoneSpaceDeformer::_boneSpaceDeformBlock<
	hclBoneSpaceDeformer::LocalBlockUnpackedPNTB,
	hclNSBoneSpaceDeformer::UnpackedBlockData,
	hclNSBoneSpaceDeformer::SIMDComponent,
	hclNSBoneSpaceDeformer::FloatComponent,
	hclNSBoneSpaceDeformer::FloatComponent,
	hclNSBoneSpaceDeformer::FloatComponent,
	hclBoneSpaceDeformer::FourBlendEntryBlock>(
	const hclBoneSpaceDeformer::LocalBlockUnpackedPNTB*,
	const hclBoneSpaceDeformer::FourBlendEntryBlock*,
	const hkMatrix4f*,
	const hclNSBoneSpaceDeformer::SIMDComponent&,
	const hclNSBoneSpaceDeformer::FloatComponent&,
	const hclNSBoneSpaceDeformer::FloatComponent&,
	const hclNSBoneSpaceDeformer::FloatComponent&);
}   // namespace f4m_141e793d0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e79640
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141e79640 {
// src: PC_PDB_2019 0x141e79640
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hclVectorBuffer
{
	void* m_bufferStart;
	unsigned int m_numElements;
	unsigned char m_stride;
	unsigned int m_flags;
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

		__forceinline void store(unsigned int, const hkVector4f&) const {}
		__forceinline void store(unsigned int, BlendData&) const {}
		__forceinline void store(unsigned int, VertexData&) const {}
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
	};

	struct FloatComponent : public BaseComponent
	{
		const hclVectorBuffer& m_vectorBuffer;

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
	};
}

class hclBoneSpaceDeformer
{
public:
	struct ThreeBlendEntryBlock
	{
		enum { NUM_VERTICES = 5, NUM_BONES = 3 };
		unsigned short m_vertexIndices[5];
		unsigned short m_boneIndices[15];
		unsigned char m_padding[8];
	};

	struct LocalBlockUnpackedPNTB
	{
		hkVector4f m_localPosition[16];
		hkVector4f m_localNormal[16];
		hkVector4f m_localTangent[16];
		hkVector4f m_localBiTangent[16];
	};

	static __forceinline const hkVector4f* getLocalNormal(const LocalBlockUnpackedPNTB* b) { return b->m_localNormal; }
	static __forceinline const hkVector4f* getLocalTangent(const LocalBlockUnpackedPNTB* b) { return b->m_localTangent; }
	static __forceinline const hkVector4f* getLocalBiTangent(const LocalBlockUnpackedPNTB* b) { return b->m_localBiTangent; }

	template <typename LOCAL_BLOCK, typename BLOCK_DATA, typename POS_COMP, typename NORM_COMP, typename TANG_COMP, typename BITANG_COMP, typename ENTRY_BLOCK>
	static void _boneSpaceDeformBlock(
		const LOCAL_BLOCK* currentBlendValues,
		const ENTRY_BLOCK* currentBlendBlock,
		const hkMatrix4f* compositeMatrices,
		const POS_COMP& positionAccess,
		const NORM_COMP& normalAccess,
		const TANG_COMP& tangentAccess,
		const BITANG_COMP& biTangentAccess);
};

template <typename LOCAL_BLOCK, typename BLOCK_DATA, typename POS_COMP, typename NORM_COMP, typename TANG_COMP, typename BITANG_COMP, typename ENTRY_BLOCK>
void hclBoneSpaceDeformer::_boneSpaceDeformBlock(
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

template void hclBoneSpaceDeformer::_boneSpaceDeformBlock<
	hclBoneSpaceDeformer::LocalBlockUnpackedPNTB,
	hclNSBoneSpaceDeformer::UnpackedBlockData,
	hclNSBoneSpaceDeformer::SIMDComponent,
	hclNSBoneSpaceDeformer::FloatComponent,
	hclNSBoneSpaceDeformer::FloatComponent,
	hclNSBoneSpaceDeformer::FloatComponent,
	hclBoneSpaceDeformer::ThreeBlendEntryBlock>(
	const hclBoneSpaceDeformer::LocalBlockUnpackedPNTB*,
	const hclBoneSpaceDeformer::ThreeBlendEntryBlock*,
	const hkMatrix4f*,
	const hclNSBoneSpaceDeformer::SIMDComponent&,
	const hclNSBoneSpaceDeformer::FloatComponent&,
	const hclNSBoneSpaceDeformer::FloatComponent&,
	const hclNSBoneSpaceDeformer::FloatComponent&);
}   // namespace f4m_141e79640
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e798b0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141e798b0 {
// src: PC_PDB_2019 0x141e798b0
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hclVectorBuffer
{
	void* m_bufferStart;
	unsigned int m_numElements;
	unsigned char m_stride;
	unsigned int m_flags;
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

		__forceinline void store(unsigned int, const hkVector4f&) const {}
		__forceinline void store(unsigned int, BlendData&) const {}
		__forceinline void store(unsigned int, VertexData&) const {}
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
	};

	struct FloatComponent : public BaseComponent
	{
		const hclVectorBuffer& m_vectorBuffer;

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
	};
}

class hclBoneSpaceDeformer
{
public:
	struct TwoBlendEntryBlock
	{
		enum { NUM_VERTICES = 8, NUM_BONES = 2 };
		unsigned short m_vertexIndices[8];
		unsigned short m_boneIndices[16];
	};

	struct LocalBlockUnpackedPNTB
	{
		hkVector4f m_localPosition[16];
		hkVector4f m_localNormal[16];
		hkVector4f m_localTangent[16];
		hkVector4f m_localBiTangent[16];
	};

	static __forceinline const hkVector4f* getLocalNormal(const LocalBlockUnpackedPNTB* b) { return b->m_localNormal; }
	static __forceinline const hkVector4f* getLocalTangent(const LocalBlockUnpackedPNTB* b) { return b->m_localTangent; }
	static __forceinline const hkVector4f* getLocalBiTangent(const LocalBlockUnpackedPNTB* b) { return b->m_localBiTangent; }

	template <typename LOCAL_BLOCK, typename BLOCK_DATA, typename POS_COMP, typename NORM_COMP, typename TANG_COMP, typename BITANG_COMP, typename ENTRY_BLOCK>
	static void _boneSpaceDeformBlock(
		const LOCAL_BLOCK* currentBlendValues,
		const ENTRY_BLOCK* currentBlendBlock,
		const hkMatrix4f* compositeMatrices,
		const POS_COMP& positionAccess,
		const NORM_COMP& normalAccess,
		const TANG_COMP& tangentAccess,
		const BITANG_COMP& biTangentAccess);
};

template <typename LOCAL_BLOCK, typename BLOCK_DATA, typename POS_COMP, typename NORM_COMP, typename TANG_COMP, typename BITANG_COMP, typename ENTRY_BLOCK>
void hclBoneSpaceDeformer::_boneSpaceDeformBlock(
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

template void hclBoneSpaceDeformer::_boneSpaceDeformBlock<
	hclBoneSpaceDeformer::LocalBlockUnpackedPNTB,
	hclNSBoneSpaceDeformer::UnpackedBlockData,
	hclNSBoneSpaceDeformer::SIMDComponent,
	hclNSBoneSpaceDeformer::FloatComponent,
	hclNSBoneSpaceDeformer::FloatComponent,
	hclNSBoneSpaceDeformer::FloatComponent,
	hclBoneSpaceDeformer::TwoBlendEntryBlock>(
	const hclBoneSpaceDeformer::LocalBlockUnpackedPNTB*,
	const hclBoneSpaceDeformer::TwoBlendEntryBlock*,
	const hkMatrix4f*,
	const hclNSBoneSpaceDeformer::SIMDComponent&,
	const hclNSBoneSpaceDeformer::FloatComponent&,
	const hclNSBoneSpaceDeformer::FloatComponent&,
	const hclNSBoneSpaceDeformer::FloatComponent&);
}   // namespace f4m_141e798b0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e79b20
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141e79b20 {
// src: PC_PDB_2019 0x141e79b20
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

	struct LocalBlockPNTB
	{
		hkVector4f m_localPosition[16];
		hkPackedVector3 m_localNormal[16];
		hkPackedVector3 m_localTangent[16];
		hkPackedVector3 m_localBiTangent[16];
	};

	static __forceinline const hkPackedVector3* getLocalNormal(const LocalBlockPNTB* b) { return b->m_localNormal; }
	static __forceinline const hkPackedVector3* getLocalTangent(const LocalBlockPNTB* b) { return b->m_localTangent; }
	static __forceinline const hkPackedVector3* getLocalBiTangent(const LocalBlockPNTB* b) { return b->m_localBiTangent; }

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
	hclBoneSpaceDeformer::LocalBlockPNTB,
	hclNSBoneSpaceDeformer::PackedBlockData,
	hclNSBoneSpaceDeformer::FloatComponent,
	hclNSBoneSpaceDeformer::FloatComponent,
	hclNSBoneSpaceDeformer::FloatComponent,
	hclNSBoneSpaceDeformer::FloatComponent>(
	const hclBoneSpaceDeformer::LocalBlockPNTB* currentBlendValues,
	const hkMatrix4f* compositeMatrices,
	const hclBuffer& bufferOut) const
{
	typedef hclBoneSpaceDeformer::LocalBlockPNTB LOCAL_BLOCK;
	typedef hclNSBoneSpaceDeformer::PackedBlockData BLOCK_DATA;
	typedef hclNSBoneSpaceDeformer::FloatComponent POS_COMP;
	typedef hclNSBoneSpaceDeformer::FloatComponent NORM_COMP;
	typedef hclNSBoneSpaceDeformer::FloatComponent TANG_COMP;
	typedef hclNSBoneSpaceDeformer::FloatComponent BITANG_COMP;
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
}   // namespace f4m_141e79b20
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
