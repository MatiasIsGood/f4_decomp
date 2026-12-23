// src/f4staging/f4blk_141e60000_c_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141e6c1e0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141e6c1e0 {
// src: PC_PDB_2019 0x141e6c1e0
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
	struct ThreeBlendEntryBlock
	{
		enum { NUM_VERTICES = 5, NUM_BONES = 3 };
		unsigned short m_vertexIndices[5];
		unsigned short m_boneIndices[15];
		unsigned char m_padding[8];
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
	hclBoneSpaceDeformer::LocalBlockUnpackedPNT,
	hclNSBoneSpaceDeformer::UnpackedBlockData,
	hclNSBoneSpaceDeformer::SIMDComponent,
	hclNSBoneSpaceDeformer::SIMDComponent,
	hclNSBoneSpaceDeformer::SIMDComponent,
	hclNSBoneSpaceDeformer::IgnoreComponent,
	hclBoneSpaceDeformer::ThreeBlendEntryBlock>(
	const hclBoneSpaceDeformer::LocalBlockUnpackedPNT*,
	const hclBoneSpaceDeformer::ThreeBlendEntryBlock*,
	const hkMatrix4f*,
	const hclNSBoneSpaceDeformer::SIMDComponent&,
	const hclNSBoneSpaceDeformer::SIMDComponent&,
	const hclNSBoneSpaceDeformer::SIMDComponent&,
	const hclNSBoneSpaceDeformer::IgnoreComponent&);
}   // namespace f4m_141e6c1e0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e6c3d0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141e6c3d0 {
// src: PC_PDB_2019 0x141e6c3d0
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
	struct TwoBlendEntryBlock
	{
		enum { NUM_VERTICES = 8, NUM_BONES = 2 };
		unsigned short m_vertexIndices[8];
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
	hclBoneSpaceDeformer::LocalBlockUnpackedPNT,
	hclNSBoneSpaceDeformer::UnpackedBlockData,
	hclNSBoneSpaceDeformer::SIMDComponent,
	hclNSBoneSpaceDeformer::SIMDComponent,
	hclNSBoneSpaceDeformer::SIMDComponent,
	hclNSBoneSpaceDeformer::IgnoreComponent,
	hclBoneSpaceDeformer::TwoBlendEntryBlock>(
	const hclBoneSpaceDeformer::LocalBlockUnpackedPNT*,
	const hclBoneSpaceDeformer::TwoBlendEntryBlock*,
	const hkMatrix4f*,
	const hclNSBoneSpaceDeformer::SIMDComponent&,
	const hclNSBoneSpaceDeformer::SIMDComponent&,
	const hclNSBoneSpaceDeformer::SIMDComponent&,
	const hclNSBoneSpaceDeformer::IgnoreComponent&);
}   // namespace f4m_141e6c3d0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e6c5c0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141e6c5c0 {
// src: PC_PDB_2019 0x141e6c5c0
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

	struct LocalBlockUnpackedPNT
	{
		hkVector4f m_localPosition[16];
		hkVector4f m_localNormal[16];
		hkVector4f m_localTangent[16];
	};

	static __forceinline const hkVector4f* getLocalNormal(const LocalBlockUnpackedPNT* b) { return b->m_localNormal; }
	static __forceinline const hkVector4f* getLocalTangent(const LocalBlockUnpackedPNT* b) { return b->m_localTangent; }
	static __forceinline const hkVector4f* getLocalBiTangent(const LocalBlockUnpackedPNT*) { return 0; }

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
	hclBoneSpaceDeformer::LocalBlockUnpackedPNT,
	hclNSBoneSpaceDeformer::UnpackedBlockData,
	hclNSBoneSpaceDeformer::SIMDComponent,
	hclNSBoneSpaceDeformer::SIMDComponent,
	hclNSBoneSpaceDeformer::FloatComponent,
	hclNSBoneSpaceDeformer::IgnoreComponent,
	hclBoneSpaceDeformer::FourBlendEntryBlock>(
	const hclBoneSpaceDeformer::LocalBlockUnpackedPNT*,
	const hclBoneSpaceDeformer::FourBlendEntryBlock*,
	const hkMatrix4f*,
	const hclNSBoneSpaceDeformer::SIMDComponent&,
	const hclNSBoneSpaceDeformer::SIMDComponent&,
	const hclNSBoneSpaceDeformer::FloatComponent&,
	const hclNSBoneSpaceDeformer::IgnoreComponent&);
}   // namespace f4m_141e6c5c0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e6c7c0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141e6c7c0 {
// src: PC_PDB_2019 0x141e6c7c0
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

	struct LocalBlockUnpackedPNT
	{
		hkVector4f m_localPosition[16];
		hkVector4f m_localNormal[16];
		hkVector4f m_localTangent[16];
	};

	static __forceinline const hkVector4f* getLocalNormal(const LocalBlockUnpackedPNT* b) { return b->m_localNormal; }
	static __forceinline const hkVector4f* getLocalTangent(const LocalBlockUnpackedPNT* b) { return b->m_localTangent; }
	static __forceinline const hkVector4f* getLocalBiTangent(const LocalBlockUnpackedPNT*) { return 0; }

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
	hclBoneSpaceDeformer::LocalBlockUnpackedPNT,
	hclNSBoneSpaceDeformer::UnpackedBlockData,
	hclNSBoneSpaceDeformer::SIMDComponent,
	hclNSBoneSpaceDeformer::SIMDComponent,
	hclNSBoneSpaceDeformer::FloatComponent,
	hclNSBoneSpaceDeformer::IgnoreComponent,
	hclBoneSpaceDeformer::ThreeBlendEntryBlock>(
	const hclBoneSpaceDeformer::LocalBlockUnpackedPNT*,
	const hclBoneSpaceDeformer::ThreeBlendEntryBlock*,
	const hkMatrix4f*,
	const hclNSBoneSpaceDeformer::SIMDComponent&,
	const hclNSBoneSpaceDeformer::SIMDComponent&,
	const hclNSBoneSpaceDeformer::FloatComponent&,
	const hclNSBoneSpaceDeformer::IgnoreComponent&);
}   // namespace f4m_141e6c7c0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e6c9c0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141e6c9c0 {
// src: PC_PDB_2019 0x141e6c9c0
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

	struct LocalBlockUnpackedPNT
	{
		hkVector4f m_localPosition[16];
		hkVector4f m_localNormal[16];
		hkVector4f m_localTangent[16];
	};

	static __forceinline const hkVector4f* getLocalNormal(const LocalBlockUnpackedPNT* b) { return b->m_localNormal; }
	static __forceinline const hkVector4f* getLocalTangent(const LocalBlockUnpackedPNT* b) { return b->m_localTangent; }
	static __forceinline const hkVector4f* getLocalBiTangent(const LocalBlockUnpackedPNT*) { return 0; }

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
	hclBoneSpaceDeformer::LocalBlockUnpackedPNT,
	hclNSBoneSpaceDeformer::UnpackedBlockData,
	hclNSBoneSpaceDeformer::SIMDComponent,
	hclNSBoneSpaceDeformer::SIMDComponent,
	hclNSBoneSpaceDeformer::FloatComponent,
	hclNSBoneSpaceDeformer::IgnoreComponent,
	hclBoneSpaceDeformer::TwoBlendEntryBlock>(
	const hclBoneSpaceDeformer::LocalBlockUnpackedPNT*,
	const hclBoneSpaceDeformer::TwoBlendEntryBlock*,
	const hkMatrix4f*,
	const hclNSBoneSpaceDeformer::SIMDComponent&,
	const hclNSBoneSpaceDeformer::SIMDComponent&,
	const hclNSBoneSpaceDeformer::FloatComponent&,
	const hclNSBoneSpaceDeformer::IgnoreComponent&);
}   // namespace f4m_141e6c9c0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e6cbc0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141e6cbc0 {
// src: PC_PDB_2019 0x141e6cbc0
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

	struct LocalBlockUnpackedPNT
	{
		hkVector4f m_localPosition[16];
		hkVector4f m_localNormal[16];
		hkVector4f m_localTangent[16];
	};

	static __forceinline const hkVector4f* getLocalNormal(const LocalBlockUnpackedPNT* b) { return b->m_localNormal; }
	static __forceinline const hkVector4f* getLocalTangent(const LocalBlockUnpackedPNT* b) { return b->m_localTangent; }
	static __forceinline const hkVector4f* getLocalBiTangent(const LocalBlockUnpackedPNT*) { return 0; }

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
	hclBoneSpaceDeformer::LocalBlockUnpackedPNT,
	hclNSBoneSpaceDeformer::UnpackedBlockData,
	hclNSBoneSpaceDeformer::SIMDComponent,
	hclNSBoneSpaceDeformer::FloatComponent,
	hclNSBoneSpaceDeformer::FloatComponent,
	hclNSBoneSpaceDeformer::IgnoreComponent,
	hclBoneSpaceDeformer::FourBlendEntryBlock>(
	const hclBoneSpaceDeformer::LocalBlockUnpackedPNT*,
	const hclBoneSpaceDeformer::FourBlendEntryBlock*,
	const hkMatrix4f*,
	const hclNSBoneSpaceDeformer::SIMDComponent&,
	const hclNSBoneSpaceDeformer::FloatComponent&,
	const hclNSBoneSpaceDeformer::FloatComponent&,
	const hclNSBoneSpaceDeformer::IgnoreComponent&);
}   // namespace f4m_141e6cbc0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e6cdc0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141e6cdc0 {
// src: PC_PDB_2019 0x141e6cdc0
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

	struct LocalBlockUnpackedPNT
	{
		hkVector4f m_localPosition[16];
		hkVector4f m_localNormal[16];
		hkVector4f m_localTangent[16];
	};

	static __forceinline const hkVector4f* getLocalNormal(const LocalBlockUnpackedPNT* b) { return b->m_localNormal; }
	static __forceinline const hkVector4f* getLocalTangent(const LocalBlockUnpackedPNT* b) { return b->m_localTangent; }
	static __forceinline const hkVector4f* getLocalBiTangent(const LocalBlockUnpackedPNT*) { return 0; }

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
	hclBoneSpaceDeformer::LocalBlockUnpackedPNT,
	hclNSBoneSpaceDeformer::UnpackedBlockData,
	hclNSBoneSpaceDeformer::SIMDComponent,
	hclNSBoneSpaceDeformer::FloatComponent,
	hclNSBoneSpaceDeformer::FloatComponent,
	hclNSBoneSpaceDeformer::IgnoreComponent,
	hclBoneSpaceDeformer::ThreeBlendEntryBlock>(
	const hclBoneSpaceDeformer::LocalBlockUnpackedPNT*,
	const hclBoneSpaceDeformer::ThreeBlendEntryBlock*,
	const hkMatrix4f*,
	const hclNSBoneSpaceDeformer::SIMDComponent&,
	const hclNSBoneSpaceDeformer::FloatComponent&,
	const hclNSBoneSpaceDeformer::FloatComponent&,
	const hclNSBoneSpaceDeformer::IgnoreComponent&);
}   // namespace f4m_141e6cdc0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e6cfc0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141e6cfc0 {
// src: PC_PDB_2019 0x141e6cfc0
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

	struct LocalBlockUnpackedPNT
	{
		hkVector4f m_localPosition[16];
		hkVector4f m_localNormal[16];
		hkVector4f m_localTangent[16];
	};

	static __forceinline const hkVector4f* getLocalNormal(const LocalBlockUnpackedPNT* b) { return b->m_localNormal; }
	static __forceinline const hkVector4f* getLocalTangent(const LocalBlockUnpackedPNT* b) { return b->m_localTangent; }
	static __forceinline const hkVector4f* getLocalBiTangent(const LocalBlockUnpackedPNT*) { return 0; }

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
	hclBoneSpaceDeformer::LocalBlockUnpackedPNT,
	hclNSBoneSpaceDeformer::UnpackedBlockData,
	hclNSBoneSpaceDeformer::SIMDComponent,
	hclNSBoneSpaceDeformer::FloatComponent,
	hclNSBoneSpaceDeformer::FloatComponent,
	hclNSBoneSpaceDeformer::IgnoreComponent,
	hclBoneSpaceDeformer::TwoBlendEntryBlock>(
	const hclBoneSpaceDeformer::LocalBlockUnpackedPNT*,
	const hclBoneSpaceDeformer::TwoBlendEntryBlock*,
	const hkMatrix4f*,
	const hclNSBoneSpaceDeformer::SIMDComponent&,
	const hclNSBoneSpaceDeformer::FloatComponent&,
	const hclNSBoneSpaceDeformer::FloatComponent&,
	const hclNSBoneSpaceDeformer::IgnoreComponent&);
}   // namespace f4m_141e6cfc0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
