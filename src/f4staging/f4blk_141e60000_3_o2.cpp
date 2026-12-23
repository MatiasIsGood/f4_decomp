// src/f4staging/f4blk_141e60000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141e63420
namespace f4m_141e63420 {
extern "C" {
    extern void* DAT_142e861d8[];
    void __fastcall FUN_141f80260(void* p, uint32_t id);
    void __fastcall FUN_1414b01e0(void* dst, const char* s);
}

struct _141e63420_Arr {
    void* data;
    uint32_t size;
    uint32_t cap;
    _141e63420_Arr() : data(0), size(0), cap(0x80000000u) {}
};

struct _141e63420_Base {
    void* vtbl;
    uint8_t pad08[8];
    uint8_t nameSlot[0x80];
    _141e63420_Base(uint32_t id) { FUN_141f80260(this, id); }
};

struct _141e63420_Mid : public _141e63420_Base {
    _141e63420_Mid(uint32_t id) : _141e63420_Base(id) {
        vtbl = DAT_142e861d8;
    }
};

struct _141e63420_Op : public _141e63420_Mid {
    _141e63420_Arr a1;
    _141e63420_Arr a2;

    // Constructs mesh operator with identifier, empty arrays, and operator name.
    // src: reasoned name
    _141e63420_Op();
};

_141e63420_Op::_141e63420_Op() : _141e63420_Mid(0x13) {
    FUN_1414b01e0(nameSlot, "Bone-Space Skin Operator (PN)");
}
}   // namespace f4m_141e63420

// @f4 0x141e63490
namespace f4m_141e63490 {
struct ArrayAllocator;
struct AllocatorVtable {void* slots[4];void (*FreeArray)(ArrayAllocator*,void*,unsigned);};
struct ArrayAllocator {AllocatorVtable* vtable;void FreeArray(void* data,unsigned size){vtable->FreeArray(this,data,size);}};
extern ArrayAllocator DAT_14382a4d0;
struct ArrayStorage {void* data;int count;unsigned capacity;void release(unsigned elementSize){unsigned cap=capacity;count=0;if((cap&0x80000000u)==0)DAT_14382a4d0.FreeArray(data,(cap&0x3fffffffu)*elementSize);data=0;capacity=0x80000000u;}};
extern void* DAT_142e861d8[];
struct Owner {void* vtable;unsigned long long unk008; unsigned long long unk010; unsigned long long unk018; unsigned long long unk020; unsigned long long unk028; unsigned long long unk030; unsigned long long unk038; unsigned long long unk040; unsigned long long unk048; unsigned long long unk050; unsigned long long unk058; unsigned long long unk060; unsigned long long unk068; unsigned long long unk070; unsigned long long unk078; unsigned long long unk080; unsigned long long unk088;  ArrayStorage first,second;void FUN_141f80330();void FUN_141e63490();};
void Owner::FUN_141e63490(){vtable=DAT_142e861d8;second.release(512);first.release(384);FUN_141f80330();}
}   // namespace f4m_141e63490

// @f4 0x141e63550
namespace f4m_141e63550 {
class hclBoneSpaceSkinPNOperator;

unsigned int FUN_141e63550(const hclBoneSpaceSkinPNOperator*)
{
    return 0x1u;
}
}   // namespace f4m_141e63550

// @f4 0x141e63560
namespace f4m_141e63560 {
unsigned char* FUN_141e63560(const void* context, unsigned char* value)
{
    *value = 0x1u;
    return value;
}
}   // namespace f4m_141e63560

// @f4 0x141e63570
namespace f4m_141e63570 {
extern "C" void FUN_141fb2580(void* self, void* arg, uint32_t count, uint32_t flag);

extern "C" void FUN_141e63570(void* self, void* arg)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    FUN_141fb2580(p + 0x38, arg, *reinterpret_cast<uint32_t*>(p + 0x30), 0);
    FUN_141fb2580(p + 0x38, arg, *reinterpret_cast<uint32_t*>(p + 0x30), 1);
}
}   // namespace f4m_141e63570

// @f4 0x141e635c0
namespace f4m_141e635c0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long DAT_145b02f18;

struct MonitorStream_141e635c0
{
    uint64_t unk00;
    char* end;
    uint64_t unk10;
    char* capacityEnd;
};

struct SkinParams_141e635c0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    char hasNormals;
    char unk21;
    uint16_t unk22;
    uint32_t unk24;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    char hasTangents;
};

struct Skinner_141e635c0;

void FUN_141e681d0(Skinner_141e635c0* self, void* bones, void* output, SkinParams_141e635c0* params);
void FUN_141e685f0(Skinner_141e635c0* self, void* bones, void* output, SkinParams_141e635c0* params);
void FUN_141e68a10(Skinner_141e635c0* self, void* bones, void* output, SkinParams_141e635c0* params);
void FUN_141e68e30(Skinner_141e635c0* self, void* bones, void* output, SkinParams_141e635c0* params);
void FUN_141e69250(Skinner_141e635c0* self, void* bones, void* output, SkinParams_141e635c0* params);
void FUN_141e69670(Skinner_141e635c0* self, void* bones, void* output, SkinParams_141e635c0* params);

struct Skinner_141e635c0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    void* indexedBones;
    int numIndices;
    uint32_t unk9c;
    void* bones;

    void FUN_141e635c0(void* output, SkinParams_141e635c0* params);
};

struct TimerCommand_141e635c0
{
    const char* m_commandAndMonitor;
    uint32_t m_time0;

    void setTime()
    {
        m_time0 = (uint32_t)__rdtsc();
    }
};

struct TimeBlock_141e635c0
{
    static void Mark(MonitorStream_141e635c0& stream, const char* name)
    {
        if (stream.end < stream.capacityEnd)
        {
            TimerCommand_141e635c0* h = reinterpret_cast<TimerCommand_141e635c0*>(stream.end);
            h->m_commandAndMonitor = name;
            h->setTime();
            stream.end = (char*)(h + 1);
        }
    }
};

void Skinner_141e635c0::FUN_141e635c0(void* output, SkinParams_141e635c0* params)
{
    MonitorStream_141e635c0& stream = *(MonitorStream_141e635c0*)TlsGetValue(DAT_145b02f18);
    TimeBlock_141e635c0::Mark(stream, "TtBone-Space Skin (PN)");

    int mode = ((params->hasNormals & 1) << 4) + (params->hasTangents & 1);
    if (numIndices > 0)
    {
        switch (mode)
        {
        case 0x10:
            FUN_141e68a10(this, indexedBones, output, params);
            break;
        case 0x11:
            FUN_141e685f0(this, indexedBones, output, params);
            break;
        default:
            FUN_141e681d0(this, indexedBones, output, params);
            break;
        }
    }
    else
    {
        switch (mode)
        {
        case 0x10:
            FUN_141e69670(this, bones, output, params);
            break;
        case 0x11:
            FUN_141e69250(this, bones, output, params);
            break;
        default:
            FUN_141e68e30(this, bones, output, params);
            break;
        }
    }

    TimeBlock_141e635c0::Mark(stream, "Et");
}
}   // namespace f4m_141e635c0

// @f4 0x141e63770
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141e63770 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// Havok Cloth: bone-space skinning of one block of vertices (positions and packed normals).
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

	// Normals in the local block are packed.
	struct PackedBlockData
	{
		static __forceinline void unpackNormal(const hkPackedVector3& packed, hkVector4f& normalOut)
		{
			packed.unpack(normalOut);
		}
	};
}

class hclBoneSpaceDeformer
{
public:
	struct LocalBlockPN
	{
		hkVector4f m_localPosition[16];
		hkPackedVector3 m_localNormal[16];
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

// src: PC_PDB_2019 0x141e63770
template <>
void hclBoneSpaceDeformer::_boneSpaceDeformBlock<hclBoneSpaceDeformer::LocalBlockPN, hclNSBoneSpaceDeformer::PackedBlockData,
	hclNSBoneSpaceDeformer::FloatComponent, hclNSBoneSpaceDeformer::FloatComponent, hclNSBoneSpaceDeformer::IgnoreComponent,
	hclNSBoneSpaceDeformer::IgnoreComponent, hclBoneSpaceDeformer::FourBlendEntryBlock>(
	const hclBoneSpaceDeformer::LocalBlockPN* currentBlendValues, const hclBoneSpaceDeformer::FourBlendEntryBlock* currentBlendBlock,
	const hkMatrix4f* compositeMatrices, const hclNSBoneSpaceDeformer::FloatComponent& positionAccess,
	const hclNSBoneSpaceDeformer::FloatComponent& normalAccess, const hclNSBoneSpaceDeformer::IgnoreComponent& tangentAccess,
	const hclNSBoneSpaceDeformer::IgnoreComponent& biTangentAccess)
{
	typedef hclBoneSpaceDeformer::FourBlendEntryBlock ENTRY_BLOCK;
	typedef hclNSBoneSpaceDeformer::PackedBlockData BLOCK_DATA;

	hkMath::prefetch128(currentBlendBlock);

	const hkVector4f* localPosition = currentBlendValues->m_localPosition;
	const hkPackedVector3* localNormal = currentBlendValues->m_localNormal;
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
}   // namespace f4m_141e63770
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e63910
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141e63910 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// Havok Cloth: bone-space skinning of one block of vertices (positions and packed normals).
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

	// Normals in the local block are packed.
	struct PackedBlockData
	{
		static __forceinline void unpackNormal(const hkPackedVector3& packed, hkVector4f& normalOut)
		{
			packed.unpack(normalOut);
		}
	};
}

class hclBoneSpaceDeformer
{
public:
	struct LocalBlockPN
	{
		hkVector4f m_localPosition[16];
		hkPackedVector3 m_localNormal[16];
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

// src: PC_PDB_2019 0x141e63910
template <>
void hclBoneSpaceDeformer::_boneSpaceDeformBlock<hclBoneSpaceDeformer::LocalBlockPN, hclNSBoneSpaceDeformer::PackedBlockData,
	hclNSBoneSpaceDeformer::FloatComponent, hclNSBoneSpaceDeformer::FloatComponent, hclNSBoneSpaceDeformer::IgnoreComponent,
	hclNSBoneSpaceDeformer::IgnoreComponent, hclBoneSpaceDeformer::ThreeBlendEntryBlock>(
	const hclBoneSpaceDeformer::LocalBlockPN* currentBlendValues, const hclBoneSpaceDeformer::ThreeBlendEntryBlock* currentBlendBlock,
	const hkMatrix4f* compositeMatrices, const hclNSBoneSpaceDeformer::FloatComponent& positionAccess,
	const hclNSBoneSpaceDeformer::FloatComponent& normalAccess, const hclNSBoneSpaceDeformer::IgnoreComponent& tangentAccess,
	const hclNSBoneSpaceDeformer::IgnoreComponent& biTangentAccess)
{
	typedef hclBoneSpaceDeformer::ThreeBlendEntryBlock ENTRY_BLOCK;
	typedef hclNSBoneSpaceDeformer::PackedBlockData BLOCK_DATA;

	hkMath::prefetch128(currentBlendBlock);

	const hkVector4f* localPosition = currentBlendValues->m_localPosition;
	const hkPackedVector3* localNormal = currentBlendValues->m_localNormal;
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
}   // namespace f4m_141e63910
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141e63ab0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141e63ab0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// Havok Cloth: bone-space skinning of one block of vertices (positions and packed normals).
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

	// Normals in the local block are packed.
	struct PackedBlockData
	{
		static __forceinline void unpackNormal(const hkPackedVector3& packed, hkVector4f& normalOut)
		{
			packed.unpack(normalOut);
		}
	};
}

class hclBoneSpaceDeformer
{
public:
	struct LocalBlockPN
	{
		hkVector4f m_localPosition[16];
		hkPackedVector3 m_localNormal[16];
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

// src: PC_PDB_2019 0x141e63ab0
template <>
void hclBoneSpaceDeformer::_boneSpaceDeformBlock<hclBoneSpaceDeformer::LocalBlockPN, hclNSBoneSpaceDeformer::PackedBlockData,
	hclNSBoneSpaceDeformer::FloatComponent, hclNSBoneSpaceDeformer::FloatComponent, hclNSBoneSpaceDeformer::IgnoreComponent,
	hclNSBoneSpaceDeformer::IgnoreComponent, hclBoneSpaceDeformer::TwoBlendEntryBlock>(
	const hclBoneSpaceDeformer::LocalBlockPN* currentBlendValues, const hclBoneSpaceDeformer::TwoBlendEntryBlock* currentBlendBlock,
	const hkMatrix4f* compositeMatrices, const hclNSBoneSpaceDeformer::FloatComponent& positionAccess,
	const hclNSBoneSpaceDeformer::FloatComponent& normalAccess, const hclNSBoneSpaceDeformer::IgnoreComponent& tangentAccess,
	const hclNSBoneSpaceDeformer::IgnoreComponent& biTangentAccess)
{
	typedef hclBoneSpaceDeformer::TwoBlendEntryBlock ENTRY_BLOCK;
	typedef hclNSBoneSpaceDeformer::PackedBlockData BLOCK_DATA;

	hkMath::prefetch128(currentBlendBlock);

	const hkVector4f* localPosition = currentBlendValues->m_localPosition;
	const hkPackedVector3* localNormal = currentBlendValues->m_localNormal;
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
}   // namespace f4m_141e63ab0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
