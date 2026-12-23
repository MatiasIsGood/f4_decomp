// src/f4staging/f4blk_1418a0000_7_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x1418a7250
namespace f4m_1418a7250 {
// src: PC_PDB_2019 0x1418a7250

typedef float				hkReal;
typedef int					hkInt32;
typedef short				hkInt16;
typedef unsigned __int64	hkUint64;

struct hkContainerHeapAllocator
{
};

class hkReferencedObject
{
public:
	virtual ~hkReferencedObject();
	hkInt16	m_memSizeAndFlags;
	hkInt16	m_referenceCount;
};

template< typename T, typename Allocator = hkContainerHeapAllocator >
class hkArray
{
public:
	hkInt32	m_size;
	hkInt32	m_capacityAndFlags;
	T*		m_data;

	int getSize() const { return m_size; }
	T& operator[]( int index ) const { return m_data[ index ]; }
};

template< typename T >
class hkRefPtr
{
public:
	T* m_pntr;

	operator T*() const { return m_pntr; }
};

class hkVector4
{
public:
	__m128 m_quad;

	void mul( hkReal scale ) { m_quad = _mm_mul_ps( m_quad, _mm_set1_ps( scale ) ); }
};

class hkQuaternion
{
public:
	__m128 m_vec;
};

class hkQsTransformf
{
public:
	hkVector4		m_translation;	// 0x00
	hkQuaternion	m_rotation;		// 0x10
	hkVector4		m_scale;		// 0x20
};

typedef char* hkStringPtr;

class hkaSkeleton : public hkReferencedObject
{
public:
	hkStringPtr											m_name;				// 0x10
	hkArray< hkInt16, hkContainerHeapAllocator >		m_parentIndices;	// 0x18
	hkUint64											m_reserved;			// 0x28
	hkArray< hkQsTransformf, hkContainerHeapAllocator >	m_referencePose;	// 0x30
};

class hkaSkeletonMapper : public hkReferencedObject
{
public:
	hkArray< hkQsTransformf, hkContainerHeapAllocator >	m_poseA;	// 0x10
	hkArray< hkQsTransformf, hkContainerHeapAllocator >	m_poseB;	// 0x20
};

class hkbRagdollInterface : public hkReferencedObject
{
public:
	virtual void initRagdoll( hkaSkeleton* ragdollSkeleton ) = 0;
	virtual void getRagdollPose( hkQsTransformf* poseOut ) const = 0;
	virtual void setRagdollPose( const hkQsTransformf* poseIn ) = 0;
	virtual void getRagdollVelocities( hkVector4* linearOut, hkVector4* angularOut ) const = 0;
	virtual bool isRagdollActive() const = 0;
	virtual void scaleRagdoll( hkReal scale ) = 0;	// vtable offset 0x30
};

class hkbCharacterSetup : public hkReferencedObject
{
public:
	hkArray< hkRefPtr< hkaSkeletonMapper >, hkContainerHeapAllocator >	m_retargetingSkeletonMappers;		// 0x10
	hkRefPtr< hkaSkeleton >												m_animationSkeleton;				// 0x20
	hkRefPtr< hkaSkeletonMapper >										m_ragdollToAnimationSkeletonMapper;	// 0x28
	hkRefPtr< hkaSkeletonMapper >										m_animationToRagdollSkeletonMapper;	// 0x30
};

class hkaSampleAndCombineUtils
{
public:
	static void scaleTranslations( hkReal scale, hkQsTransformf* pose, hkInt32 numTransforms );
};

class hkaSkeletonMapperUtils
{
public:
	static void scaleMapping( hkaSkeletonMapper& mapping, hkReal scale );
};

class hkbRagdollUtils
{
public:
	static void scaleCharacter( hkbCharacterSetup& setup, hkbRagdollInterface* ragdollInterface, hkaSkeleton* ragdollSkeleton, hkReal oldScaleFactor, hkReal newScaleFactor );
};

// Scale a character from one uniform scale factor to another: the animation skeleton's reference pose, the ragdoll
// skeleton's reference pose, the ragdoll itself and both skeleton mappers all move to the new factor.
void hkbRagdollUtils::scaleCharacter( hkbCharacterSetup& setup, hkbRagdollInterface* ragdollInterface, hkaSkeleton* ragdollSkeleton, hkReal oldScaleFactor, hkReal newScaleFactor )
{
	hkaSkeleton* const animationSkeleton = setup.m_animationSkeleton;
	if ( !animationSkeleton )
	{
		return;
	}
	if ( newScaleFactor == oldScaleFactor )
	{
		return;
	}

	const hkReal scaleFactor = newScaleFactor / oldScaleFactor;

	hkaSampleAndCombineUtils::scaleTranslations( scaleFactor, animationSkeleton->m_referencePose.m_data, animationSkeleton->m_referencePose.m_size );

	if ( animationSkeleton->m_referencePose.m_size > 0 )
	{
		animationSkeleton->m_referencePose[ 0 ].m_scale.mul( scaleFactor );
	}

	if ( !ragdollInterface )
	{
		return;
	}

	hkaSampleAndCombineUtils::scaleTranslations( scaleFactor, ragdollSkeleton->m_referencePose.m_data, ragdollSkeleton->m_referencePose.m_size );
	ragdollInterface->scaleRagdoll( scaleFactor );

	hkaSkeletonMapper* const ragdollToAnimationSkeletonMapper = setup.m_ragdollToAnimationSkeletonMapper;
	hkaSkeletonMapper* const animationToRagdollSkeletonMapper = setup.m_animationToRagdollSkeletonMapper;

	if ( ragdollToAnimationSkeletonMapper )
	{
		hkaSkeletonMapperUtils::scaleMapping( *ragdollToAnimationSkeletonMapper, scaleFactor );
	}
	if ( animationToRagdollSkeletonMapper )
	{
		hkaSkeletonMapperUtils::scaleMapping( *animationToRagdollSkeletonMapper, scaleFactor );
	}
}
}   // namespace f4m_1418a7250
