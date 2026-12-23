// src/f4staging/f4blk_141e70000_2_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141e72240
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141e72240 {
// src: PC_PDB_2019 0x141e72240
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

	struct LocalBlockUnpackedPNT
	{
		hkVector4f m_localPosition[16];
		hkVector4f m_localNormal[16];
		hkVector4f m_localTangent[16];
	};

	static __forceinline const hkVector4f* getLocalNormal(const LocalBlockUnpackedPNT* b) { return b->m_localNormal; }
	static __forceinline const hkVector4f* getLocalTangent(const LocalBlockUnpackedPNT* b) { return b->m_localTangent; }
	static __forceinline const hkVector4f* getLocalBiTangent(const LocalBlockUnpackedPNT*) { return 0; }

	template <typename LOCAL_BLOCK, typename BLOCK_DATA, typename POS_COMP, typename NORM_COMP, typename TANG_COMP, typename BITANG_COMP>
	static void _boneSpaceDeformOneBlendBlock(
		const LOCAL_BLOCK* currentBlendValues,
		const OneBlendEntryBlock* current1BlendBlock,
		const hkMatrix4f* compositeMatrices,
		const POS_COMP& positionAccess,
		const NORM_COMP& normalAccess,
		const TANG_COMP& tangentAccess,
		const BITANG_COMP& biTangentAccess);
};

template <typename LOCAL_BLOCK, typename BLOCK_DATA, typename POS_COMP, typename NORM_COMP, typename TANG_COMP, typename BITANG_COMP>
void hclBoneSpaceDeformer::_boneSpaceDeformOneBlendBlock(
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

template void hclBoneSpaceDeformer::_boneSpaceDeformOneBlendBlock<
	hclBoneSpaceDeformer::LocalBlockUnpackedPNT,
	hclNSBoneSpaceDeformer::UnpackedBlockData,
	hclNSBoneSpaceDeformer::SIMDComponent,
	hclNSBoneSpaceDeformer::SIMDComponent,
	hclNSBoneSpaceDeformer::SIMDComponent,
	hclNSBoneSpaceDeformer::IgnoreComponent>(
	const hclBoneSpaceDeformer::LocalBlockUnpackedPNT*,
	const hclBoneSpaceDeformer::OneBlendEntryBlock*,
	const hkMatrix4f*,
	const hclNSBoneSpaceDeformer::SIMDComponent&,
	const hclNSBoneSpaceDeformer::SIMDComponent&,
	const hclNSBoneSpaceDeformer::SIMDComponent&,
	const hclNSBoneSpaceDeformer::IgnoreComponent&);
}   // namespace f4m_141e72240
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e723c0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141e723c0 {
// src: PC_PDB_2019 0x141e723c0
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
	struct OneBlendEntryBlock
	{
		enum { NUM_VERTICES = 16, NUM_BONES = 1 };
		unsigned short m_vertexIndices[16];
		unsigned short m_boneIndices[16];
	};

	struct LocalBlockUnpackedPNT
	{
		hkVector4f m_localPosition[16];
		hkVector4f m_localNormal[16];
		hkVector4f m_localTangent[16];
	};

	static __forceinline const hkVector4f* getLocalNormal(const LocalBlockUnpackedPNT* b) { return b->m_localNormal; }
	static __forceinline const hkVector4f* getLocalTangent(const LocalBlockUnpackedPNT* b) { return b->m_localTangent; }
	static __forceinline const hkVector4f* getLocalBiTangent(const LocalBlockUnpackedPNT*) { return 0; }

	template <typename LOCAL_BLOCK, typename BLOCK_DATA, typename POS_COMP, typename NORM_COMP, typename TANG_COMP, typename BITANG_COMP>
	static void _boneSpaceDeformOneBlendBlock(
		const LOCAL_BLOCK* currentBlendValues,
		const OneBlendEntryBlock* current1BlendBlock,
		const hkMatrix4f* compositeMatrices,
		const POS_COMP& positionAccess,
		const NORM_COMP& normalAccess,
		const TANG_COMP& tangentAccess,
		const BITANG_COMP& biTangentAccess);
};

template <typename LOCAL_BLOCK, typename BLOCK_DATA, typename POS_COMP, typename NORM_COMP, typename TANG_COMP, typename BITANG_COMP>
void hclBoneSpaceDeformer::_boneSpaceDeformOneBlendBlock(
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

template void hclBoneSpaceDeformer::_boneSpaceDeformOneBlendBlock<
	hclBoneSpaceDeformer::LocalBlockUnpackedPNT,
	hclNSBoneSpaceDeformer::UnpackedBlockData,
	hclNSBoneSpaceDeformer::SIMDComponent,
	hclNSBoneSpaceDeformer::SIMDComponent,
	hclNSBoneSpaceDeformer::FloatComponent,
	hclNSBoneSpaceDeformer::IgnoreComponent>(
	const hclBoneSpaceDeformer::LocalBlockUnpackedPNT*,
	const hclBoneSpaceDeformer::OneBlendEntryBlock*,
	const hkMatrix4f*,
	const hclNSBoneSpaceDeformer::SIMDComponent&,
	const hclNSBoneSpaceDeformer::SIMDComponent&,
	const hclNSBoneSpaceDeformer::FloatComponent&,
	const hclNSBoneSpaceDeformer::IgnoreComponent&);
}   // namespace f4m_141e723c0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e72540
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141e72540 {
// src: PC_PDB_2019 0x141e72540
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
	struct OneBlendEntryBlock
	{
		enum { NUM_VERTICES = 16, NUM_BONES = 1 };
		unsigned short m_vertexIndices[16];
		unsigned short m_boneIndices[16];
	};

	struct LocalBlockUnpackedPNT
	{
		hkVector4f m_localPosition[16];
		hkVector4f m_localNormal[16];
		hkVector4f m_localTangent[16];
	};

	static __forceinline const hkVector4f* getLocalNormal(const LocalBlockUnpackedPNT* b) { return b->m_localNormal; }
	static __forceinline const hkVector4f* getLocalTangent(const LocalBlockUnpackedPNT* b) { return b->m_localTangent; }
	static __forceinline const hkVector4f* getLocalBiTangent(const LocalBlockUnpackedPNT*) { return 0; }

	template <typename LOCAL_BLOCK, typename BLOCK_DATA, typename POS_COMP, typename NORM_COMP, typename TANG_COMP, typename BITANG_COMP>
	static void _boneSpaceDeformOneBlendBlock(
		const LOCAL_BLOCK* currentBlendValues,
		const OneBlendEntryBlock* current1BlendBlock,
		const hkMatrix4f* compositeMatrices,
		const POS_COMP& positionAccess,
		const NORM_COMP& normalAccess,
		const TANG_COMP& tangentAccess,
		const BITANG_COMP& biTangentAccess);
};

template <typename LOCAL_BLOCK, typename BLOCK_DATA, typename POS_COMP, typename NORM_COMP, typename TANG_COMP, typename BITANG_COMP>
void hclBoneSpaceDeformer::_boneSpaceDeformOneBlendBlock(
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

template void hclBoneSpaceDeformer::_boneSpaceDeformOneBlendBlock<
	hclBoneSpaceDeformer::LocalBlockUnpackedPNT,
	hclNSBoneSpaceDeformer::UnpackedBlockData,
	hclNSBoneSpaceDeformer::SIMDComponent,
	hclNSBoneSpaceDeformer::FloatComponent,
	hclNSBoneSpaceDeformer::FloatComponent,
	hclNSBoneSpaceDeformer::IgnoreComponent>(
	const hclBoneSpaceDeformer::LocalBlockUnpackedPNT*,
	const hclBoneSpaceDeformer::OneBlendEntryBlock*,
	const hkMatrix4f*,
	const hclNSBoneSpaceDeformer::SIMDComponent&,
	const hclNSBoneSpaceDeformer::FloatComponent&,
	const hclNSBoneSpaceDeformer::FloatComponent&,
	const hclNSBoneSpaceDeformer::IgnoreComponent&);
}   // namespace f4m_141e72540
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
