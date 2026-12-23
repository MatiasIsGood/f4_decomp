// src/f4staging/f4blk_1417b0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x1417b7600
namespace f4m_1417b7600 {
typedef __m128 hkQuadReal;

template <int N>
struct hknpMxContactJacobianBase
{
	unsigned char m_data[336];
};

struct hkBlockStreamBlock
{
	unsigned char m_header[0x20];
	unsigned char m_data[0xfe0];

	void* begin() { return m_data; }
};

class hkBlockStreamBase
{
public:
	enum
	{
		BLOCK_DATA_SIZE = 0xfe0
	};

	class Writer
	{
	protected:
		void* allocateAndAccessNewBlock();

	public:
		void* m_blockStream;
		hkBlockStreamBlock* m_currentBlock;
		int m_currentByteLocation;
		int m_currentBlockNumElems;
		unsigned char pad18[0x28 - 0x18];

		__forceinline void* reserve(int numBytes)
		{
			const int byteLocation = m_currentByteLocation;
			if (byteLocation + numBytes <= BLOCK_DATA_SIZE)
			{
				return static_cast<unsigned char*>(m_currentBlock->begin()) + byteLocation;
			}
			return allocateAndAccessNewBlock();
		}

		__forceinline void advance(int numBytes)
		{
			m_currentByteLocation += numBytes;
			m_currentBlockNumElems++;
		}
	};
};

namespace hkString
{
	__forceinline void memCpy16NonEmpty(void* dst, const void* src, int numQuads)
	{
		const hkQuadReal* s = static_cast<const hkQuadReal*>(src);
		hkQuadReal* d = static_cast<hkQuadReal*>(dst);
		do
		{
			*d++ = *s++;
		} while (--numQuads > 0);
	}
}

template <class T>
class hkBlockStream : public hkBlockStreamBase
{
public:
	class Writer : public hkBlockStreamBase::Writer
	{
	public:
		template <class S>
		S* write16(const S* __restrict data, int numBytes);
	};
};

// src: PC_PDB_2019 0x1417b7600
template <class T>
template <class S>
S* hkBlockStream<T>::Writer::write16(const S* __restrict data, int numBytes)
{
	S* dst = static_cast<S*>(reserve(numBytes));
	hkString::memCpy16NonEmpty(dst, data, numBytes >> 4);
	advance(numBytes);
	return dst;
}

template hknpMxContactJacobianBase<1>* hkBlockStream<unsigned char>::Writer::write16<hknpMxContactJacobianBase<1> >(const hknpMxContactJacobianBase<1>* __restrict data, int numBytes);
}   // namespace f4m_1417b7600

// @f4 0x1417b7790
namespace f4m_1417b7790 {
struct ArenaBlock_1417b7790 {
    uint64_t unk00;      
    char* data;          
    int32_t offset;      
    int32_t count;       
};

struct ArenaOwner_1417b7790 {
    uint8_t unk000[0x810];
    ArenaBlock_1417b7790* block;  
};

void* FUN_14175e7b0(ArenaBlock_1417b7790* block);

int FUN_1417b7790(ArenaOwner_1417b7790* owner, int unused, void** out1, void** out2)
{
    ArenaBlock_1417b7790* block = owner->block;
    int32_t offset = block->offset;
    void* result;
    if (offset + 0x150 <= 0xfe0)
        result = block->data + 0x20 + offset;
    else
        result = FUN_14175e7b0(block);

    *out1 = result;
    *out2 = result;

    ArenaBlock_1417b7790* block2 = owner->block;
    block2->offset += 0x150;
    ++block2->count;
    return 0;
}
}   // namespace f4m_1417b7790

// @f4 0x1417b7800
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1417b7800 {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// Layout header for hknpMxContactSolverSetup::BuildConfig::_init (0x1417b7800, 305 bytes). Inline this text into the source; keep the shared include.
//
// decorated:  ?_init@BuildConfig@hknpMxContactSolverSetup@@QEAAXPEBVhknpMotion@@0@Z
// signature:  public: void __cdecl hknpMxContactSolverSetup::BuildConfig::_init(class hknpMotion const *,class hknpMotion const *)
// params:     hknpMotion const * motionA, hknpMotion const * motionB
// locals:     g_vectorfConstants  (names only: the PDB facts carry no local types)
// inlined:    _resetAvgPoint, convertQuaternionToRotation
// object:     hknpMxContactSolver.obj  (module hknpMxContactSolver.obj, compiler 17.0.61219.0, build_diff relocations only, tier high)
// source:     Havok/Physics/Internal/Dynamics/Solver/Contact/Mx/hknpMxContactSolver.cpp
// flags:      -Zi -W4 -WX -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Internal/hknpInternal.h -Gd -TP
// NOTE:       this unit is /fp:fast WITHOUT /EHsc (no C++ exception handling): check with those flags
// defines:    _WINDOWS WIN32 _WIN32 NDEBUG _LIB _ALLOW_ITERATOR_DEBUG_LEVEL_MISMATCH HK_PHYSICS_BUILD HK_DISABLE_MATH_CONSTRUCTORS HK_DISABLE_OLD_VECTOR4_INTERFACE HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION _UNICODE UNICODE
// class hdr:  Havok/physics/internal/dynamics/solver/contact/mx/hknpmxcontactsolversetup.h:45
// types:      5 defined here, 3 forward-declared, 0 enums
// Every field below is at its PDB offset; the checks at the end generate no code.

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

struct hknpBodyId;
struct hknpBodyIdBaseDiscriminant;
class hknpMotion;
struct hknpMotionPropertiesId;
struct hknpMotionPropertiesIdBaseDiscriminant;
class hknpMxContactSolverSetup;
struct hknpSolverIdDiscriminant;
// Havok/physics/internal/dynamics/solver/contact/mx/hknpmxcontactsolversetup.h:20  (size 0x1)
class hknpMxContactSolverSetup
{
public:
    struct BuildConfig;
    // Havok/physics/internal/dynamics/solver/contact/mx/hknpmxcontactsolversetup.h:45  (size 0xa0)
    struct BuildConfig
    {
        void _init(hknpMotion const * motionA, hknpMotion const * motionB);   // the target
        hkRotationf m_wRmotionA;   // 0x0
        hkRotationf m_wRmotionB;   // 0x30
        unsigned int m_mergeFriction;   // 0x60
        int m_numPoints;   // 0x64
        float m_previousImpulses;   // 0x68
        hkVector4f m_contactAvgPosition;   // 0x70
        hkVector4f m_contactAvgNormal;   // 0x80
        hkVector4f m_M2;   // 0x90
    };
};
// havok/source/physics/physics/dynamics/body/hknpbodyid.h:18  (size 0x4)
struct hknpBodyId : public hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>
{
};
// havok/source/physics/physics/dynamics/motion/hknpmotionpropertiesid.h:18  (size 0x2)
struct hknpMotionPropertiesId : public hkHandle<unsigned short,65535,hknpMotionPropertiesIdBaseDiscriminant>
{
};
// havok/source/physics/physics/dynamics/motion/hknpmotion.h:39  (size 0x80)
class hknpMotion
{
public:
    hkVector4f m_centerOfMassAndMassFactor;   // 0x0
    hkQuaternionf m_orientation;   // 0x10
    hkHalf m_inverseInertia[4];   // 0x20
    hknpBodyId m_firstAttachedBodyId;   // 0x28
    hkHandle<unsigned int,2147483647,hknpSolverIdDiscriminant> m_solverId;   // 0x2c
    hkHalf m_linearVelocityCage[3];   // 0x30
    hkHalf m_integrationFactor;   // 0x36
    hknpMotionPropertiesId m_motionPropertiesId;   // 0x38
    hkHalf m_maxLinearAccelerationDistancePerStep;   // 0x3a
    hkHalf m_maxRotationToPreventTunneling;   // 0x3c
    unsigned char m_cellIndex;   // 0x3e
    unsigned char m_spaceSplitterWeight;   // 0x3f
    hkVector4f m_linearVelocity;   // 0x40
    hkVector4f m_angularVelocity;   // 0x50
    hkVector4f m_previousStepLinearVelocity;   // 0x60
    hkVector4f m_previousStepAngularVelocity;   // 0x70
};


extern __declspec(align(16)) const hkUint32 DAT_142dba820[4];
extern __declspec(align(16)) const hkUint32 DAT_142dba810[4];

inline void quatToRot(const hkQuaternionf& qi, hkRotationf& rotationOut)
{
    const hkQuadFloat32 xyzw = qi.m_vec.m_quad;
    const hkQuadFloat32 xyzw2 = _mm_add_ps(xyzw, xyzw);
    hkQuadFloat32 tmp2 = _mm_shuffle_ps(xyzw, xyzw, (((1) << 6) | ((0) << 4) | ((0) << 2) | ((1))));
    hkQuadFloat32 tmp3 = _mm_shuffle_ps(xyzw2, xyzw2, (((2) << 6) | ((2) << 4) | ((1) << 2) | ((1))));
    tmp2 = _mm_mul_ps(tmp2, tmp3);
    hkQuadFloat32 tmp4 = _mm_shuffle_ps(xyzw, xyzw, (((3) << 6) | ((3) << 4) | ((3) << 2) | ((2))));
    hkQuadFloat32 tmp5 = _mm_shuffle_ps(xyzw2, xyzw2, (((0) << 6) | ((1) << 4) | ((2) << 2) | ((2))));
    tmp4 = _mm_mul_ps(tmp4, tmp5);
    hkQuadFloat32 tmp1 = _mm_mul_ss(xyzw, xyzw2);
    hkQuadFloat32 tmp6 = g_vectorfConstants[HK_QUADREAL_1000];
    tmp6 = _mm_sub_ss(tmp6, tmp1);
    tmp6 = _mm_sub_ss(tmp6, tmp2);
    tmp2 = _mm_xor_ps(tmp2, *(const hkQuadFloat32*)&DAT_142dba810);
    tmp4 = _mm_xor_ps(tmp4, *(const hkQuadFloat32*)&DAT_142dba820);
    tmp4 = _mm_add_ss(tmp4, g_vectorfConstants[HK_QUADREAL_1000]);
    tmp3 = _mm_sub_ps(tmp4, tmp2);
    rotationOut.setColumn<0>((const hkVector4f&)tmp3);
    tmp2 = _mm_move_ss(tmp2, tmp1);
    tmp4 = _mm_xor_ps(tmp4, *(const hkQuadFloat32*)&DAT_142dba810);
    tmp4 = _mm_sub_ps(tmp4, tmp2);
    tmp4 = _mm_shuffle_ps(tmp4, tmp4, (((2) << 6) | ((3) << 4) | ((0) << 2) | ((1))));
    rotationOut.setColumn<1>((const hkVector4f&)tmp4);
    tmp3 = _mm_movehl_ps(tmp3, tmp4);
    tmp3 = _mm_shuffle_ps(tmp3, tmp6, (((2) << 6) | ((0) << 4) | ((3) << 2) | ((1))));
    rotationOut.setColumn<2>((const hkVector4f&)tmp3);
}

void hknpMxContactSolverSetup::BuildConfig::_init(hknpMotion const * motionA, hknpMotion const * motionB)
{
    m_mergeFriction = 0;
    quatToRot(motionA->m_orientation, m_wRmotionA);
    quatToRot(motionB->m_orientation, m_wRmotionB);
    m_numPoints = 1;
    m_previousImpulses = 0.0f;
    m_contactAvgPosition.setZero();
    m_M2.setZero();
    m_contactAvgNormal.setZero();
}
}   // namespace f4m_1417b7800
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1417b7dc0
namespace f4m_1417b7dc0 {
__declspec(align(16)) struct MxJacobianElement_1417b7dc0
{
    int unk00;                                  
    int unk04;                                  
    int unk08;                                  
    int unk0c;                                  
};

struct JacobianSorter_1417b7dc0
{
    MxJacobianElement_1417b7dc0 elements[128];  
    int searchOffset;                           
    int numOpenElements;                        
};

// src: PC_PDB_2019 0x1417b7dc0
void FUN_1417b7dc0(JacobianSorter_1417b7dc0* sorter, int startIndex, int numElementsToFlush)
{
    int numElems = sorter->numOpenElements;
    if (numElementsToFlush == 0)
        return;

    int end = startIndex + numElementsToFlush;
    MxJacobianElement_1417b7dc0* first = &sorter->elements[startIndex];
    MxJacobianElement_1417b7dc0* cursor = first;
    int k = startIndex;
    for (; k < end; k++)
    {
        cursor->unk00 = 0;
        cursor++;
    }

    MxJacobianElement_1417b7dc0* dst = first;
    for (; k < numElems; k++)
    {
        *dst++ = *cursor++;
    }

    sorter->numOpenElements = numElems - numElementsToFlush;
}
}   // namespace f4m_1417b7dc0

// @f4 0x1417b7e50
namespace f4m_1417b7e50 {
// src: PC_PDB_2019 0x1417b7e50

typedef struct { int m_value; } hknpCollisionFlags;

typedef struct { char pad[0x40]; int m_collisionFlags; } hknpBody;
typedef struct { char pad[0xc]; int m_flags; } hknpMaterial;

typedef struct {
    hknpBody const* m_body;
    void const* m_quality;
    void const* m_motion;
    void const* m_rootShape;
    hknpMaterial const* m_material;
    unsigned int m_shapeKey;
} hknpCdBodyBase;

class hknpModifierManager {
    char m_pad[0x5f0];
public:
    int m_globalBodyFlags;
    hknpCollisionFlags getCombinedBodyFlagsSafe(hknpCdBodyBase const& a, hknpCdBodyBase const& b) const;
};

static inline hknpCollisionFlags _getCombinedBodyFlags(hknpCdBodyBase const& a, hknpCdBodyBase const& b) {
    unsigned int f = (a.m_body ? a.m_body->m_collisionFlags : 0u)
                   | (b.m_body ? b.m_body->m_collisionFlags : 0u);
    hknpCollisionFlags r; r.m_value = (int)f; return r;
}
hknpCollisionFlags hknpModifierManager::getCombinedBodyFlagsSafe(hknpCdBodyBase const& a, hknpCdBodyBase const& b) const
{
    hknpCollisionFlags bf = _getCombinedBodyFlags(a, b);
    unsigned int matA = a.m_material ? a.m_material->m_flags : 0u;
    unsigned int matB = b.m_material ? b.m_material->m_flags : 0u;
    unsigned int combined = (unsigned int)m_globalBodyFlags | matA | matB | (unsigned int)bf.m_value;
    hknpCollisionFlags r; r.m_value = (int)combined; return r;
}
}   // namespace f4m_1417b7e50

// @f4 0x1417b7f20
namespace f4m_1417b7f20 {
template <int N>
struct hknpMxContactJacobianBase;

struct hknpCsContactJacWriter
{
    uintptr_t m_stream;
    uint8_t* m_currentBlock;
    int32_t m_blockOffset;
    int32_t m_blockCount;
};

extern "C" void* FUN_14175e7b0(hknpCsContactJacWriter* writer);

struct hknpMxJacobianSorter
{
    struct MxJacobianElement
    {
        int32_t m_numJacUsed;
        uint32_t m_usedBodiesHashCode;
        hknpMxContactJacobianBase<1>* m_jacs;

        int FUN_1417b7f20(uint32_t bodyIdsHashCode, int time, hknpCsContactJacWriter* __restrict jacWriter, hknpMxContactJacobianBase<1>** jacOut, hknpMxContactJacobianBase<1>** __restrict jacOnPpuOut);
    };
};

int hknpMxJacobianSorter::MxJacobianElement::FUN_1417b7f20(uint32_t bodyIdsHashCode, int time, hknpCsContactJacWriter* __restrict jacWriter, hknpMxContactJacobianBase<1>** jacOut, hknpMxContactJacobianBase<1>** __restrict jacOnPpuOut)
{
    m_usedBodiesHashCode = bodyIdsHashCode;
    m_numJacUsed = 1;

    int32_t offset = jacWriter->m_blockOffset;
    hknpMxContactJacobianBase<1>* jacobians;

    if (offset + 0x150 <= 0xfe0)
    {
        jacobians = (hknpMxContactJacobianBase<1>*)((uint8_t*)jacWriter->m_currentBlock + 0x20 + offset);
    }
    else
    {
        jacobians = (hknpMxContactJacobianBase<1>*)FUN_14175e7b0(jacWriter);
    }

    jacWriter->m_blockOffset += 0x150;
    jacWriter->m_blockCount++;

    *jacOut = jacobians;
    *jacOnPpuOut = jacobians;
    m_jacs = jacobians;

    return 0;
}
}   // namespace f4m_1417b7f20
