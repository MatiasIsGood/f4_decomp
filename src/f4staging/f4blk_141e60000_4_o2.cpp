// src/f4staging/f4blk_141e60000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141e645b0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141e645b0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// Havok Cloth: bone-space skinning of one block of vertices (unpacked positions and normals).
// Original source file: Havok/Cloth/Cloth/Operator/BoneSpaceSkin/hclBoneSpaceSkinPNOperatorCpu.cpp

struct hclVectorBuffer
{
	hkUint8* m_buffer;
	hkUint32 m_numElements;
	hkUint8 m_stride;
};

namespace hclNSBoneSpaceDeformer
{
	struct BaseComponent
	{
	};

	// Writes the xyz floats of a vector into a vector buffer.
	struct FloatComponent : public BaseComponent
	{
		__forceinline void setVector(hkUint32 index, hkVector4fParameter v) const
		{
			v.store<3>((hkFloat32*)(m_vectorBuffer.m_buffer + m_vectorBuffer.m_stride * index));
		}

		const hclVectorBuffer& m_vectorBuffer;
	};

	// A component the operator does not write.
	struct IgnoreComponent
	{
		__forceinline void setVector(hkUint32 index, hkVector4fParameter v) const
		{
		}
	};

	// Normals in the local block are already unpacked.
	struct UnpackedBlockData
	{
		static __forceinline void unpackNormal(const hkVector4f& packed, hkVector4f& normalOut)
		{
			normalOut = packed;
		}
	};
}

class hclBoneSpaceDeformer
{
public:
	struct LocalBlockUnpackedPN
	{
		hkVector4f m_localPosition[16];
		hkVector4f m_localNormal[16];
	};

	struct FourBlendEntryBlock
	{
		enum { NUM_VERTICES = 4, NUM_BLEND_ENTRIES = 4 };
		hkUint16 m_vertexIndices[4];
		hkUint16 m_boneIndices[16];
		hkUint8 m_padding[8];
	};

	template <typename LOCAL_BLOCK, typename BLOCK_DATA, typename POSITION, typename NORMAL, typename TANGENT, typename BITANGENT, typename ENTRY_BLOCK>
	static void _boneSpaceDeformBlock(const LOCAL_BLOCK* currentBlendValues, const ENTRY_BLOCK* currentBlendBlock, const hkMatrix4f* compositeMatrices,
		const POSITION& positionAccess, const NORMAL& normalAccess, const TANGENT& tangentAccess, const BITANGENT& biTangentAccess);
};

// src: PC_PDB_2019 0x141e645b0
template <>
void hclBoneSpaceDeformer::_boneSpaceDeformBlock<hclBoneSpaceDeformer::LocalBlockUnpackedPN, hclNSBoneSpaceDeformer::UnpackedBlockData,
	hclNSBoneSpaceDeformer::FloatComponent, hclNSBoneSpaceDeformer::FloatComponent, hclNSBoneSpaceDeformer::IgnoreComponent,
	hclNSBoneSpaceDeformer::IgnoreComponent, hclBoneSpaceDeformer::FourBlendEntryBlock>(
	const hclBoneSpaceDeformer::LocalBlockUnpackedPN* currentBlendValues, const hclBoneSpaceDeformer::FourBlendEntryBlock* currentBlendBlock,
	const hkMatrix4f* compositeMatrices, const hclNSBoneSpaceDeformer::FloatComponent& positionAccess,
	const hclNSBoneSpaceDeformer::FloatComponent& normalAccess, const hclNSBoneSpaceDeformer::IgnoreComponent& tangentAccess,
	const hclNSBoneSpaceDeformer::IgnoreComponent& biTangentAccess)
{
	typedef hclBoneSpaceDeformer::FourBlendEntryBlock ENTRY_BLOCK;
	typedef hclNSBoneSpaceDeformer::UnpackedBlockData BLOCK_DATA;

	hkMath::prefetch128(currentBlendBlock);

	const hkVector4f* localPosition = currentBlendValues->m_localPosition;
	const hkVector4f* localNormal = currentBlendValues->m_localNormal;
	const hkUint16* boneIndex = currentBlendBlock->m_boneIndices;

	for (int v = 0; v < ENTRY_BLOCK::NUM_VERTICES; v++)
	{
		const int vertexIndex = currentBlendBlock->m_vertexIndices[v];

		hkVector4f position; position.setZero();
		hkVector4f normal; normal.setZero();

		for (int b = 0; b < ENTRY_BLOCK::NUM_BLEND_ENTRIES; b++, boneIndex++)
		{
			const hkMatrix4f& boneMatrix = compositeMatrices[*boneIndex];
			hkVector4f localNormalUnpacked;
			BLOCK_DATA::unpackNormal(localNormal[b], localNormalUnpacked);
			// Bone-space position (0) and normal (1) moved into model space by this bone.
			hkVector4f transformed[2];
			boneMatrix.transformDirection(localNormalUnpacked, transformed[1]);
			boneMatrix.multiplyVector(*localPosition, transformed[0]);
			position.add(transformed[0]);
			normal.add(transformed[1]);
			localPosition++;
		}
		// Each vertex owns NUM_BLEND_ENTRIES consecutive local normals.
		localNormal += ENTRY_BLOCK::NUM_BLEND_ENTRIES;

		positionAccess.setVector(vertexIndex, position);
		normalAccess.setVector(vertexIndex, normal);
		tangentAccess.setVector(vertexIndex, normal);
		biTangentAccess.setVector(vertexIndex, normal);
	}
}
}   // namespace f4m_141e645b0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e64720
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141e64720 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// Havok Cloth: bone-space skinning of one block of vertices (unpacked positions and normals).
// Original source file: Havok/Cloth/Cloth/Operator/BoneSpaceSkin/hclBoneSpaceSkinPNOperatorCpu.cpp

struct hclVectorBuffer
{
	hkUint8* m_buffer;
	hkUint32 m_numElements;
	hkUint8 m_stride;
};

namespace hclNSBoneSpaceDeformer
{
	struct BaseComponent
	{
	};

	// Writes the xyz floats of a vector into a vector buffer.
	struct FloatComponent : public BaseComponent
	{
		__forceinline void setVector(hkUint32 index, hkVector4fParameter v) const
		{
			v.store<3>((hkFloat32*)(m_vectorBuffer.m_buffer + m_vectorBuffer.m_stride * index));
		}

		const hclVectorBuffer& m_vectorBuffer;
	};

	// A component the operator does not write.
	struct IgnoreComponent
	{
		__forceinline void setVector(hkUint32 index, hkVector4fParameter v) const
		{
		}
	};

	// Normals in the local block are already unpacked.
	struct UnpackedBlockData
	{
		static __forceinline void unpackNormal(const hkVector4f& packed, hkVector4f& normalOut)
		{
			normalOut = packed;
		}
	};
}

class hclBoneSpaceDeformer
{
public:
	struct LocalBlockUnpackedPN
	{
		hkVector4f m_localPosition[16];
		hkVector4f m_localNormal[16];
	};

	struct ThreeBlendEntryBlock
	{
		enum { NUM_VERTICES = 5, NUM_BLEND_ENTRIES = 3 };
		hkUint16 m_vertexIndices[5];
		hkUint16 m_boneIndices[15];
		hkUint8 m_padding[8];
	};

	template <typename LOCAL_BLOCK, typename BLOCK_DATA, typename POSITION, typename NORMAL, typename TANGENT, typename BITANGENT, typename ENTRY_BLOCK>
	static void _boneSpaceDeformBlock(const LOCAL_BLOCK* currentBlendValues, const ENTRY_BLOCK* currentBlendBlock, const hkMatrix4f* compositeMatrices,
		const POSITION& positionAccess, const NORMAL& normalAccess, const TANGENT& tangentAccess, const BITANGENT& biTangentAccess);
};

// src: PC_PDB_2019 0x141e64720
template <>
void hclBoneSpaceDeformer::_boneSpaceDeformBlock<hclBoneSpaceDeformer::LocalBlockUnpackedPN, hclNSBoneSpaceDeformer::UnpackedBlockData,
	hclNSBoneSpaceDeformer::FloatComponent, hclNSBoneSpaceDeformer::FloatComponent, hclNSBoneSpaceDeformer::IgnoreComponent,
	hclNSBoneSpaceDeformer::IgnoreComponent, hclBoneSpaceDeformer::ThreeBlendEntryBlock>(
	const hclBoneSpaceDeformer::LocalBlockUnpackedPN* currentBlendValues, const hclBoneSpaceDeformer::ThreeBlendEntryBlock* currentBlendBlock,
	const hkMatrix4f* compositeMatrices, const hclNSBoneSpaceDeformer::FloatComponent& positionAccess,
	const hclNSBoneSpaceDeformer::FloatComponent& normalAccess, const hclNSBoneSpaceDeformer::IgnoreComponent& tangentAccess,
	const hclNSBoneSpaceDeformer::IgnoreComponent& biTangentAccess)
{
	typedef hclBoneSpaceDeformer::ThreeBlendEntryBlock ENTRY_BLOCK;
	typedef hclNSBoneSpaceDeformer::UnpackedBlockData BLOCK_DATA;

	hkMath::prefetch128(currentBlendBlock);

	const hkVector4f* localPosition = currentBlendValues->m_localPosition;
	const hkVector4f* localNormal = currentBlendValues->m_localNormal;
	const hkUint16* boneIndex = currentBlendBlock->m_boneIndices;

	for (int v = 0; v < ENTRY_BLOCK::NUM_VERTICES; v++)
	{
		const int vertexIndex = currentBlendBlock->m_vertexIndices[v];

		hkVector4f position; position.setZero();
		hkVector4f normal; normal.setZero();

		for (int b = 0; b < ENTRY_BLOCK::NUM_BLEND_ENTRIES; b++, boneIndex++)
		{
			const hkMatrix4f& boneMatrix = compositeMatrices[*boneIndex];
			hkVector4f localNormalUnpacked;
			BLOCK_DATA::unpackNormal(localNormal[b], localNormalUnpacked);
			// Bone-space position (0) and normal (1) moved into model space by this bone.
			hkVector4f transformed[2];
			boneMatrix.transformDirection(localNormalUnpacked, transformed[1]);
			boneMatrix.multiplyVector(*localPosition, transformed[0]);
			position.add(transformed[0]);
			normal.add(transformed[1]);
			localPosition++;
		}
		// Each vertex owns NUM_BLEND_ENTRIES consecutive local normals.
		localNormal += ENTRY_BLOCK::NUM_BLEND_ENTRIES;

		positionAccess.setVector(vertexIndex, position);
		normalAccess.setVector(vertexIndex, normal);
		tangentAccess.setVector(vertexIndex, normal);
		biTangentAccess.setVector(vertexIndex, normal);
	}
}
}   // namespace f4m_141e64720
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e64890
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141e64890 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// Havok Cloth: bone-space skinning of one block of vertices (unpacked positions and normals).
// Original source file: Havok/Cloth/Cloth/Operator/BoneSpaceSkin/hclBoneSpaceSkinPNOperatorCpu.cpp

struct hclVectorBuffer
{
	hkUint8* m_buffer;
	hkUint32 m_numElements;
	hkUint8 m_stride;
};

namespace hclNSBoneSpaceDeformer
{
	struct BaseComponent
	{
	};

	// Writes the xyz floats of a vector into a vector buffer.
	struct FloatComponent : public BaseComponent
	{
		__forceinline void setVector(hkUint32 index, hkVector4fParameter v) const
		{
			v.store<3>((hkFloat32*)(m_vectorBuffer.m_buffer + m_vectorBuffer.m_stride * index));
		}

		const hclVectorBuffer& m_vectorBuffer;
	};

	// A component the operator does not write.
	struct IgnoreComponent
	{
		__forceinline void setVector(hkUint32 index, hkVector4fParameter v) const
		{
		}
	};

	// Normals in the local block are already unpacked.
	struct UnpackedBlockData
	{
		static __forceinline void unpackNormal(const hkVector4f& packed, hkVector4f& normalOut)
		{
			normalOut = packed;
		}
	};
}

class hclBoneSpaceDeformer
{
public:
	struct LocalBlockUnpackedPN
	{
		hkVector4f m_localPosition[16];
		hkVector4f m_localNormal[16];
	};

	struct TwoBlendEntryBlock
	{
		enum { NUM_VERTICES = 8, NUM_BLEND_ENTRIES = 2 };
		hkUint16 m_vertexIndices[8];
		hkUint16 m_boneIndices[16];
	};

	template <typename LOCAL_BLOCK, typename BLOCK_DATA, typename POSITION, typename NORMAL, typename TANGENT, typename BITANGENT, typename ENTRY_BLOCK>
	static void _boneSpaceDeformBlock(const LOCAL_BLOCK* currentBlendValues, const ENTRY_BLOCK* currentBlendBlock, const hkMatrix4f* compositeMatrices,
		const POSITION& positionAccess, const NORMAL& normalAccess, const TANGENT& tangentAccess, const BITANGENT& biTangentAccess);
};

// src: PC_PDB_2019 0x141e64890
template <>
void hclBoneSpaceDeformer::_boneSpaceDeformBlock<hclBoneSpaceDeformer::LocalBlockUnpackedPN, hclNSBoneSpaceDeformer::UnpackedBlockData,
	hclNSBoneSpaceDeformer::FloatComponent, hclNSBoneSpaceDeformer::FloatComponent, hclNSBoneSpaceDeformer::IgnoreComponent,
	hclNSBoneSpaceDeformer::IgnoreComponent, hclBoneSpaceDeformer::TwoBlendEntryBlock>(
	const hclBoneSpaceDeformer::LocalBlockUnpackedPN* currentBlendValues, const hclBoneSpaceDeformer::TwoBlendEntryBlock* currentBlendBlock,
	const hkMatrix4f* compositeMatrices, const hclNSBoneSpaceDeformer::FloatComponent& positionAccess,
	const hclNSBoneSpaceDeformer::FloatComponent& normalAccess, const hclNSBoneSpaceDeformer::IgnoreComponent& tangentAccess,
	const hclNSBoneSpaceDeformer::IgnoreComponent& biTangentAccess)
{
	typedef hclBoneSpaceDeformer::TwoBlendEntryBlock ENTRY_BLOCK;
	typedef hclNSBoneSpaceDeformer::UnpackedBlockData BLOCK_DATA;

	hkMath::prefetch128(currentBlendBlock);

	const hkVector4f* localPosition = currentBlendValues->m_localPosition;
	const hkVector4f* localNormal = currentBlendValues->m_localNormal;
	const hkUint16* boneIndex = currentBlendBlock->m_boneIndices;

	for (int v = 0; v < ENTRY_BLOCK::NUM_VERTICES; v++)
	{
		const int vertexIndex = currentBlendBlock->m_vertexIndices[v];

		hkVector4f position; position.setZero();
		hkVector4f normal; normal.setZero();

		for (int b = 0; b < ENTRY_BLOCK::NUM_BLEND_ENTRIES; b++, boneIndex++)
		{
			const hkMatrix4f& boneMatrix = compositeMatrices[*boneIndex];
			hkVector4f localNormalUnpacked;
			BLOCK_DATA::unpackNormal(localNormal[b], localNormalUnpacked);
			// Bone-space position (0) and normal (1) moved into model space by this bone.
			hkVector4f transformed[2];
			boneMatrix.transformDirection(localNormalUnpacked, transformed[1]);
			boneMatrix.multiplyVector(*localPosition, transformed[0]);
			position.add(transformed[0]);
			normal.add(transformed[1]);
			localPosition++;
		}
		// Each vertex owns NUM_BLEND_ENTRIES consecutive local normals.
		localNormal += ENTRY_BLOCK::NUM_BLEND_ENTRIES;

		positionAccess.setVector(vertexIndex, position);
		normalAccess.setVector(vertexIndex, normal);
		tangentAccess.setVector(vertexIndex, normal);
		biTangentAccess.setVector(vertexIndex, normal);
	}
}
}   // namespace f4m_141e64890
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e64e20
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141e64e20 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// Havok Cloth: bone-space skinning of one block of vertices (unpacked positions and normals).
// Original source file: Havok/Cloth/Cloth/Operator/BoneSpaceSkin/hclBoneSpaceSkinPNOperatorCpu.cpp

struct hclVectorBuffer
{
	hkUint8* m_buffer;
	hkUint32 m_numElements;
	hkUint8 m_stride;
};

namespace hclNSBoneSpaceDeformer
{
	struct BaseComponent
	{
	};

	// Writes the xyz floats of a vector into a vector buffer.
	struct FloatComponent : public BaseComponent
	{
		__forceinline void setVector(hkUint32 index, hkVector4fParameter v) const
		{
			v.store<3>((hkFloat32*)(m_vectorBuffer.m_buffer + m_vectorBuffer.m_stride * index));
		}

		const hclVectorBuffer& m_vectorBuffer;
	};

	// Writes all four lanes of a vector into a 16-byte aligned vector buffer.
	struct SIMDComponent : public BaseComponent
	{
		__forceinline void setVector(hkUint32 index, hkVector4fParameter v) const
		{
			*(hkVector4f*)(m_vectorBuffer.m_buffer + m_vectorBuffer.m_stride * index) = v;
		}

		const hclVectorBuffer& m_vectorBuffer;
	};

	// A component the operator does not write.
	struct IgnoreComponent
	{
		__forceinline void setVector(hkUint32 index, hkVector4fParameter v) const
		{
		}
	};

	// Normals in the local block are already unpacked.
	struct UnpackedBlockData
	{
		static __forceinline void unpackNormal(const hkVector4f& packed, hkVector4f& normalOut)
		{
			normalOut = packed;
		}
	};
}

class hclBoneSpaceDeformer
{
public:
	struct LocalBlockUnpackedPN
	{
		hkVector4f m_localPosition[16];
		hkVector4f m_localNormal[16];
	};

	struct FourBlendEntryBlock
	{
		enum { NUM_VERTICES = 4, NUM_BLEND_ENTRIES = 4 };
		hkUint16 m_vertexIndices[4];
		hkUint16 m_boneIndices[16];
		hkUint8 m_padding[8];
	};

	template <typename LOCAL_BLOCK, typename BLOCK_DATA, typename POSITION, typename NORMAL, typename TANGENT, typename BITANGENT, typename ENTRY_BLOCK>
	static void _boneSpaceDeformBlock(const LOCAL_BLOCK* currentBlendValues, const ENTRY_BLOCK* currentBlendBlock, const hkMatrix4f* compositeMatrices,
		const POSITION& positionAccess, const NORMAL& normalAccess, const TANGENT& tangentAccess, const BITANGENT& biTangentAccess);
};

// src: PC_PDB_2019 0x141e64e20
template <>
void hclBoneSpaceDeformer::_boneSpaceDeformBlock<hclBoneSpaceDeformer::LocalBlockUnpackedPN, hclNSBoneSpaceDeformer::UnpackedBlockData,
	hclNSBoneSpaceDeformer::SIMDComponent, hclNSBoneSpaceDeformer::FloatComponent, hclNSBoneSpaceDeformer::IgnoreComponent,
	hclNSBoneSpaceDeformer::IgnoreComponent, hclBoneSpaceDeformer::FourBlendEntryBlock>(
	const hclBoneSpaceDeformer::LocalBlockUnpackedPN* currentBlendValues, const hclBoneSpaceDeformer::FourBlendEntryBlock* currentBlendBlock,
	const hkMatrix4f* compositeMatrices, const hclNSBoneSpaceDeformer::SIMDComponent& positionAccess,
	const hclNSBoneSpaceDeformer::FloatComponent& normalAccess, const hclNSBoneSpaceDeformer::IgnoreComponent& tangentAccess,
	const hclNSBoneSpaceDeformer::IgnoreComponent& biTangentAccess)
{
	typedef hclBoneSpaceDeformer::FourBlendEntryBlock ENTRY_BLOCK;
	typedef hclNSBoneSpaceDeformer::UnpackedBlockData BLOCK_DATA;

	hkMath::prefetch128(currentBlendBlock);

	const hkVector4f* localPosition = currentBlendValues->m_localPosition;
	const hkVector4f* localNormal = currentBlendValues->m_localNormal;
	const hkUint16* boneIndex = currentBlendBlock->m_boneIndices;

	for (int v = 0; v < ENTRY_BLOCK::NUM_VERTICES; v++)
	{
		const int vertexIndex = currentBlendBlock->m_vertexIndices[v];

		hkVector4f position; position.setZero();
		hkVector4f normal; normal.setZero();

		for (int b = 0; b < ENTRY_BLOCK::NUM_BLEND_ENTRIES; b++, boneIndex++)
		{
			const hkMatrix4f& boneMatrix = compositeMatrices[*boneIndex];
			hkVector4f localNormalUnpacked;
			BLOCK_DATA::unpackNormal(localNormal[b], localNormalUnpacked);
			// Bone-space position (0) and normal (1) moved into model space by this bone.
			hkVector4f transformed[2];
			boneMatrix.transformDirection(localNormalUnpacked, transformed[1]);
			boneMatrix.multiplyVector(*localPosition, transformed[0]);
			position.add(transformed[0]);
			normal.add(transformed[1]);
			localPosition++;
		}
		// Each vertex owns NUM_BLEND_ENTRIES consecutive local normals.
		localNormal += ENTRY_BLOCK::NUM_BLEND_ENTRIES;

		positionAccess.setVector(vertexIndex, position);
		normalAccess.setVector(vertexIndex, normal);
		tangentAccess.setVector(vertexIndex, normal);
		biTangentAccess.setVector(vertexIndex, normal);
	}
}
}   // namespace f4m_141e64e20
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e64f90
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141e64f90 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// Havok Cloth: bone-space skinning of one block of vertices (unpacked positions and normals).
// Original source file: Havok/Cloth/Cloth/Operator/BoneSpaceSkin/hclBoneSpaceSkinPNOperatorCpu.cpp

struct hclVectorBuffer
{
	hkUint8* m_buffer;
	hkUint32 m_numElements;
	hkUint8 m_stride;
};

namespace hclNSBoneSpaceDeformer
{
	struct BaseComponent
	{
	};

	// Writes the xyz floats of a vector into a vector buffer.
	struct FloatComponent : public BaseComponent
	{
		__forceinline void setVector(hkUint32 index, hkVector4fParameter v) const
		{
			v.store<3>((hkFloat32*)(m_vectorBuffer.m_buffer + m_vectorBuffer.m_stride * index));
		}

		const hclVectorBuffer& m_vectorBuffer;
	};

	// Writes all four lanes of a vector into a 16-byte aligned vector buffer.
	struct SIMDComponent : public BaseComponent
	{
		__forceinline void setVector(hkUint32 index, hkVector4fParameter v) const
		{
			*(hkVector4f*)(m_vectorBuffer.m_buffer + m_vectorBuffer.m_stride * index) = v;
		}

		const hclVectorBuffer& m_vectorBuffer;
	};

	// A component the operator does not write.
	struct IgnoreComponent
	{
		__forceinline void setVector(hkUint32 index, hkVector4fParameter v) const
		{
		}
	};

	// Normals in the local block are already unpacked.
	struct UnpackedBlockData
	{
		static __forceinline void unpackNormal(const hkVector4f& packed, hkVector4f& normalOut)
		{
			normalOut = packed;
		}
	};
}

class hclBoneSpaceDeformer
{
public:
	struct LocalBlockUnpackedPN
	{
		hkVector4f m_localPosition[16];
		hkVector4f m_localNormal[16];
	};

	struct ThreeBlendEntryBlock
	{
		enum { NUM_VERTICES = 5, NUM_BLEND_ENTRIES = 3 };
		hkUint16 m_vertexIndices[5];
		hkUint16 m_boneIndices[15];
		hkUint8 m_padding[8];
	};

	template <typename LOCAL_BLOCK, typename BLOCK_DATA, typename POSITION, typename NORMAL, typename TANGENT, typename BITANGENT, typename ENTRY_BLOCK>
	static void _boneSpaceDeformBlock(const LOCAL_BLOCK* currentBlendValues, const ENTRY_BLOCK* currentBlendBlock, const hkMatrix4f* compositeMatrices,
		const POSITION& positionAccess, const NORMAL& normalAccess, const TANGENT& tangentAccess, const BITANGENT& biTangentAccess);
};

// src: PC_PDB_2019 0x141e64f90
template <>
void hclBoneSpaceDeformer::_boneSpaceDeformBlock<hclBoneSpaceDeformer::LocalBlockUnpackedPN, hclNSBoneSpaceDeformer::UnpackedBlockData,
	hclNSBoneSpaceDeformer::SIMDComponent, hclNSBoneSpaceDeformer::FloatComponent, hclNSBoneSpaceDeformer::IgnoreComponent,
	hclNSBoneSpaceDeformer::IgnoreComponent, hclBoneSpaceDeformer::ThreeBlendEntryBlock>(
	const hclBoneSpaceDeformer::LocalBlockUnpackedPN* currentBlendValues, const hclBoneSpaceDeformer::ThreeBlendEntryBlock* currentBlendBlock,
	const hkMatrix4f* compositeMatrices, const hclNSBoneSpaceDeformer::SIMDComponent& positionAccess,
	const hclNSBoneSpaceDeformer::FloatComponent& normalAccess, const hclNSBoneSpaceDeformer::IgnoreComponent& tangentAccess,
	const hclNSBoneSpaceDeformer::IgnoreComponent& biTangentAccess)
{
	typedef hclBoneSpaceDeformer::ThreeBlendEntryBlock ENTRY_BLOCK;
	typedef hclNSBoneSpaceDeformer::UnpackedBlockData BLOCK_DATA;

	hkMath::prefetch128(currentBlendBlock);

	const hkVector4f* localPosition = currentBlendValues->m_localPosition;
	const hkVector4f* localNormal = currentBlendValues->m_localNormal;
	const hkUint16* boneIndex = currentBlendBlock->m_boneIndices;

	for (int v = 0; v < ENTRY_BLOCK::NUM_VERTICES; v++)
	{
		const int vertexIndex = currentBlendBlock->m_vertexIndices[v];

		hkVector4f position; position.setZero();
		hkVector4f normal; normal.setZero();

		for (int b = 0; b < ENTRY_BLOCK::NUM_BLEND_ENTRIES; b++, boneIndex++)
		{
			const hkMatrix4f& boneMatrix = compositeMatrices[*boneIndex];
			hkVector4f localNormalUnpacked;
			BLOCK_DATA::unpackNormal(localNormal[b], localNormalUnpacked);
			// Bone-space position (0) and normal (1) moved into model space by this bone.
			hkVector4f transformed[2];
			boneMatrix.transformDirection(localNormalUnpacked, transformed[1]);
			boneMatrix.multiplyVector(*localPosition, transformed[0]);
			position.add(transformed[0]);
			normal.add(transformed[1]);
			localPosition++;
		}
		// Each vertex owns NUM_BLEND_ENTRIES consecutive local normals.
		localNormal += ENTRY_BLOCK::NUM_BLEND_ENTRIES;

		positionAccess.setVector(vertexIndex, position);
		normalAccess.setVector(vertexIndex, normal);
		tangentAccess.setVector(vertexIndex, normal);
		biTangentAccess.setVector(vertexIndex, normal);
	}
}
}   // namespace f4m_141e64f90
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
