// src/f4staging/f4blk_140270000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140279ac0
namespace f4m_140279ac0 {
extern const float DAT_1436de54c;

// src: RTTI
class hknpSphereShape
{
public:
	char pad00[0x14];
	float m_convexRadius;
};

// src: PC_PDB_2019 FlexCollisionGeometry
union FlexCollisionGeometry
{
	struct
	{
		float mRadius;
	} mSphere;
	struct
	{
		void* mMesh;
		float mScale;
	} mTriMesh;
};

// src: PC_PDB_2019 BSTArray<FlexCollisionGeometry,NVFlex::PinnedArrayAllocator>
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	uint32_t Grow()
	{
		BSTArrayAllocatorFunctor<Allocator> functor(this);
		return AddUninitialized(functor, this->uiAllocSize, sizeof(T));
	}

	T& operator[](uint32_t auiIndex)
	{
		return static_cast<T*>(this->pBuffer)[auiIndex];
	}
};

namespace NVFlex
{
	// src: PC_PDB_2019 NVFlex::PinnedArrayAllocator
	class PinnedArrayAllocator
	{
	public:
		void* pBuffer;
		unsigned int uiAllocSize;
	};

	// src: PC_PDB_2019 NVFlex::CollisionObjectInfo
	struct CollisionObjectInfo
	{
		uint32_t ng;
		uint32_t ns;
		uint32_t g0;
		uint32_t s0;
		uint32_t idx;
		uint32_t bodyId;
		bool keepInCache;
		bool isStatic;
	};

	void convertSphereShape(const hknpSphereShape& shape, float scale, bool bodyIsInCache, CollisionObjectInfo& objectInfo, BSTArray<FlexCollisionGeometry, PinnedArrayAllocator>& geometries, BSTArray<int, PinnedArrayAllocator>& flags);
}

// src: PC_PDB_2019 0x140279ac0
void NVFlex::convertSphereShape(const hknpSphereShape& shape, float scale, bool bodyIsInCache, CollisionObjectInfo& objectInfo, BSTArray<FlexCollisionGeometry, PinnedArrayAllocator>& geometries, BSTArray<int, PinnedArrayAllocator>& flags)
{
	const uint32_t shapeIndex = objectInfo.s0 + objectInfo.ns++;
	const uint32_t geometryIndex = objectInfo.g0 + objectInfo.ng;

	if (!bodyIsInCache)
	{
		geometries.Grow();
		flags.Grow();
		++objectInfo.ng;

		FlexCollisionGeometry g;
		g.mSphere.mRadius =scale * shape.m_convexRadius * DAT_1436de54c;
		geometries[geometryIndex] = g;
		flags[shapeIndex] = 0;
	}
}
}   // namespace f4m_140279ac0
