// src/f4staging/f4blk_141780000_8_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "hkAabb16.h"

// @f4 0x141788aa0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141788aa0 {
// src: PC_PDB_2019 0x141788aa0 hknpCachedVertexReader::readContactPointCache
//      (Havok/Physics/Physics/Collide/NarrowPhase/Detector/SignedDistanceField/hknpSignedDistanceFieldCollisionDetector.cpp:47-105)
// body: rebuilt from the retail listing and the PDB line map of this function; layouts from PC_PDB_2019;
//       hkBlockStream consumer inlines from Havok 2013.2 hkBlockStream.inl; the collision-cache accessors are the
//       inline members named in PC_PDB_2019 (hknpConvexConvexCollisionCache.inl, hknpCollisionQuery.inl), each of which
//       also compiles to the bytes of its own out-of-line copy in the game (addresses at each body).
// target: ?readContactPointCache@hknpCachedVertexReader@@QEAAXAEBVhknpSimulationThreadContext@@AEBVhknpModifierSharedData@@PEIAUhknpCdBody@@2GGAEAVhkSimdFloat32@@33@Z
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif

class hkBlockStreamAllocator;
class hkThreadLocalBlockStreamAllocator;
namespace hkBlockStreamBase
{
	struct Block;
	class Stream;
	struct Range;
}
struct hkPackedUnitVector8;
namespace hkcdGsk
{
	struct Cache;
}
struct hknpBodyId;
struct hknpBodyIdBaseDiscriminant;
class hknpBodyQuality;
struct hknpCollisionCache;
struct hknpCollisionCacheType;
struct hknpCollisionCacheDestructReason;
struct hknpCollisionFlags;
struct hknpCollisionQueryType;
struct hknpGskCollisionCache;
struct hknpManifoldCollisionCache;
struct hknpManifoldSolverInfo;
struct hknpMaterialId;
struct hknpMaterialIdBaseDiscriminant;
class hknpSignedDistanceFieldChildCollisionCache;
class hknpCollisionCacheConsumer;
class hknpSimulationThreadContext;
class hknpModifierSharedData;
struct hknpCdBody;
struct hknpCdBodyBase;
class hknpBody;
class hknpMotion;
class hknpMotionProperties;
class hknpModifierManager;
class hknpWorld;
class hknpShape;
class hknpShapeTagCodec;
class hknpMaterial;
struct hknpQueryFilterData;
class hknpCachedVertexReader;

struct hknpCollisionFlags : public hkFlags<void, int>
{
};

struct hkPackedUnitVector8
{
	unsigned int m_packed;
};

namespace hkcdGsk
{
	struct Cache
	{
		unsigned char m_vertexIds[4];
		unsigned char m_dimAb;
	};
}

struct hknpBodyIdBaseDiscriminant
{
};

struct hknpMaterialIdBaseDiscriminant
{
};

struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
	hknpBodyId() {}
	explicit hknpBodyId(int value) : hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>(value) {}
	hknpBodyId(const hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>& handle)
		: hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>(handle) {}
};

struct hknpMaterialId : public hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>
{
	hknpMaterialId() {}
	explicit hknpMaterialId(int value) : hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>(value) {}
	hknpMaterialId(const hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>& handle)
		: hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>(handle) {}
};

class hknpBodyQuality
{
public:
	enum FlagsEnum {};
	int m_priority;
	hkFlags<hknpBodyQuality::FlagsEnum, unsigned int> m_supportedFlags;
	hkFlags<hknpBodyQuality::FlagsEnum, unsigned int> m_requestedFlags;
	float m_contactCachingRelativeMovementThreshold;
};

struct hknpCollisionCacheType
{
	enum Enum {};
};

struct hknpCollisionCacheDestructReason
{
	enum Enum {};
};

struct hknpCollisionQueryType
{
	enum Enum
	{
		COLLISION_DETECTION = 5
	};
};

struct hknpCollisionCache
{
	hknpBodyId m_bodyA;
	hknpBodyId m_bodyB;
	hkEnum<hknpCollisionCacheType::Enum, unsigned char> m_type;
	unsigned char m_sizeDiv16;
	__declspec(align(2)) unsigned char m_scratch[0x2];
	unsigned short m_linearTim;
	hkFlags<hknpBodyQuality::FlagsEnum, unsigned short> m_qualityFlagsOrTriggerFlags;

	// src: PC_PDB_2019 hknpCollisionCache::getSizeInBytes (hknpCollisionCache.h:56); out-of-line copy 0x14175a690
	__forceinline int getSizeInBytes() const
	{
		return m_sizeDiv16 << 4;
	}
};

struct hknpGskCollisionCache : public hknpCollisionCache
{
	hkcdGsk::Cache m_gskCache;
	unsigned char m_propertyKeysUsed;
	hknpMaterialId m_shapeBmaterialId;
	unsigned int m_propertyOffsets;
	hkPackedUnitVector8 m_separatingNormal;
};

struct hknpManifoldSolverInfo
{
	enum FlagsEnum {};
	hkHalf m_frictionRhsMultiplier;
	unsigned char m_manifoldIndex;
	hkFlags<hknpManifoldSolverInfo::FlagsEnum, unsigned char> m_flags;
};

// src: PC_PDB_2019 hknpContactPointSolverProperties (hknpConvexConvexCollisionCache.inl:363-389);
//      out-of-line copies 0x1416d4f00, 0x1416d4e10, 0x1416d51c0, 0x1416d52e0
struct hknpContactPointSolverProperties
{
	__forceinline float* getImpulsesApplied()
	{
		return (float*)this;
	}

	__forceinline float* getDistanceOffsets(int numContactPoints)
	{
		return hkAddByteOffset((float*)this, getSizeOfBuffer(numContactPoints));
	}

	__forceinline float* getPrevFrameRhs(int numContactPoints)
	{
		return hkAddByteOffset((float*)this, 2 * getSizeOfBuffer(numContactPoints));
	}

	static __forceinline int getSizeOfBuffer(int numContactPoints)
	{
		return int(HK_NEXT_MULTIPLE_OF(4, numContactPoints) * sizeof(float));
	}
};

struct hknpManifoldCollisionCache : public hknpGskCollisionCache
{
	hknpManifoldSolverInfo m_manifoldSolverInfo;
	hknpCollisionFlags m_collisionFlags;
	hkBlockStreamBase::Block* m_contactJacobianBlock;
	unsigned short m_contactJacobianOffset;
	hkHalf m_friction;
	hkHalf m_staticFrictionExtra;
	hkHalf m_restitution;
	hkHalf m_maxImpulse;
	unsigned char m_fractionOfClippedImpulseToApply;
	unsigned char m_numContactPoints;
	__declspec(align(4)) unsigned char m_scratch2[0x4];
	hkVector4f m_integratedFrictionRhs;

	// src: PC_PDB_2019 hknpManifoldCollisionCache inline accessors (hknpConvexConvexCollisionCache.inl:119-131, 189-191,
	//      253-261, 286-288, 295-300); out-of-line copies 0x14177f450, 0x1416d5230, 0x1416d5220, 0x1416d50e0,
	//      0x1417889b0, 0x1416d52f0, 0x1416d4f10, 0x1416d4e20, 0x1416d51d0
	__forceinline int getNumContactPoints() const
	{
		return m_numContactPoints;
	}

	__forceinline int getPropertyOffset(hkUint8 key) const
	{
		int index = (m_propertyOffsets >> (key * 4)) & 0xf;
		return index * 4;
	}

	__forceinline int getPropertiesBufferOffset() const
	{
		return m_scratch[1] << 4;
	}

	__forceinline int getModifierPropertiesSize() const
	{
		int isFull = m_propertyKeysUsed & 1;

		int sizeIfNotFull = HK_NEXT_MULTIPLE_OF(16, getPropertyOffset(0));
		return isFull * 64 + (1 - isFull) * sizeIfNotFull;
	}

	__forceinline int getSolverPropertiesBufferOffset() const
	{
		return getPropertiesBufferOffset() + getModifierPropertiesSize();
	}

	__forceinline hknpContactPointSolverProperties* getSolverProperties() const
	{
		return (hknpContactPointSolverProperties*)hkAddByteOffsetConst(this, getSolverPropertiesBufferOffset());
	}

	__forceinline float* getImpulsesApplied() const
	{
		return getSolverProperties()->getImpulsesApplied();
	}

	__forceinline float* getDistanceOffsets() const
	{
		return getSolverProperties()->getDistanceOffsets(m_numContactPoints);
	}

	__forceinline float* getPreviousFrameRhs() const
	{
		return getSolverProperties()->getPrevFrameRhs(m_numContactPoints);
	}

	void fireManifoldDestroyed(
		const hknpSimulationThreadContext& tl,
		const hknpModifierSharedData& sharedData,
		const hknpCdBodyBase& cdBodyA,
		const hknpCdBodyBase& cdBodyB,
		hknpCollisionCacheDestructReason::Enum reason);
};

class hknpSignedDistanceFieldChildCollisionCache : public hknpManifoldCollisionCache
{
public:
	unsigned short m_vertexIds[4];
	unsigned short m_shapeTag;
	unsigned char m_padding4[6];
};

namespace hkBlockStreamBase
{
	class Reader
	{
	protected:
		const Block* m_currentBlock;
		const char* m_currentByteLocation;
		int m_numElementsToReadInOtherBlocks;
		int m_numElementsToReadInThisBlock;
	};

	class Consumer : public Reader
	{
	protected:
		Stream* m_blockStream;
		int m_numElementsToFreeInThisBlock;
		hkThreadLocalBlockStreamAllocator* m_allocator;

		__forceinline const void* consumeAndAccessNext(int thisElemSize)
		{
			int numElementsToReadInThisBlock = m_numElementsToReadInThisBlock - 1;
			const char* nextLocation = hkAddByteOffsetConst((const char*)m_currentByteLocation, thisElemSize);
			m_numElementsToReadInThisBlock = numElementsToReadInThisBlock;
			if (numElementsToReadInThisBlock > 0)
			{
				m_currentByteLocation = nextLocation;
				return (const void*)nextLocation;
			}
			else
			{
				const void* data = freeAndAdvanceToNewBlock();
				return data;
			}
		}

		const void* freeAndAdvanceToNewBlock();
	};
}

template <typename T>
class hkBlockStream
{
public:
	class Consumer : public hkBlockStreamBase::Consumer
	{
	public:
		__forceinline const T* consumeAndAccessNext(int thisElemSize)
		{
			return (const T*)hkBlockStreamBase::Consumer::consumeAndAccessNext(thisElemSize);
		}

		__forceinline const T* consumeAndAccessNext(const T* __restrict data)
		{
			return consumeAndAccessNext(data->getSizeInBytes());
		}
	};
};

class hknpCollisionCacheConsumer : public hkBlockStream<hknpCollisionCache>::Consumer
{
};

class hknpBody
{
public:
	hkTransformf m_transform;
	hknpCollisionFlags m_flags;
	unsigned int m_collisionFilterInfo;
	const hknpShape* m_shape;
	hkAabb16 m_aabb;
	hknpBodyId m_id;
	hknpBodyId m_nextAttachedBodyId;
	unsigned int m_motionId;
	unsigned int m_broadPhaseId;
	hknpMaterialId m_materialId;
	unsigned char m_pad_72[0x16];
	unsigned __int64 m_userData;
};

struct hknpQueryFilterData
{
	hknpMaterialId m_materialId;
	hkPadSpu<unsigned int> m_collisionFilterInfo;
	hkPadSpu<unsigned __int64> m_userData;

	// src: PC_PDB_2019 hknpQueryFilterData (hknpCollisionQuery.inl:47-49 and 52-56); out-of-line copies 0x14176dd50, 0x140644730
	__forceinline hknpQueryFilterData(const hknpBody& body)
	{
		setFromBody(body);
	}

	__forceinline void setFromBody(const hknpBody& body)
	{
		m_materialId = body.m_materialId;
		m_collisionFilterInfo = body.m_collisionFilterInfo;
		m_userData = body.m_userData;
	}
};

class hknpMaterial
{
public:
	unsigned __int64 m_data[10];
};

class hknpShapeTagCodec : public hkReferencedObject
{
public:
	enum Type {};
	hkEnum<hknpShapeTagCodec::Type, unsigned char> m_type;

	virtual void overrideInitialFilterData(
		hknpCollisionQueryType::Enum queryType,
		const hknpBody* body,
		const hknpShape* rootShape,
		hknpQueryFilterData* filterDataOut) const = 0;

	virtual void decode(
		unsigned short shapeTag,
		hknpCollisionQueryType::Enum queryType,
		const hknpBody* body,
		const hknpShape* rootShape,
		const hknpShape* parentShape,
		unsigned int shapeKeyInParent,
		const hknpShape* shape,
		hknpQueryFilterData* filterDataOut) const = 0;
};

struct hknpCdBodyBase
{
	const hknpBody* m_body;
	const hknpBodyQuality* m_quality;
	const hknpMotion* m_motion;
	const hknpShape* m_rootShape;
	const hknpMaterial* m_material;
	unsigned int m_shapeKey;
};

struct hknpCdBody : public hknpCdBodyBase
{
	const hknpShape* m_leafShape;
	const hkTransformf* m_transform;
};

class hknpSimulationThreadContext
{
public:
	hkPadSpu<hknpWorld*> m_world;
	hkPadSpu<const hknpBodyQuality*> m_qualities;
	hkPadSpu<unsigned int> m_numQualities;
	hkPadSpu<const hknpMaterial*> m_materials;
	hkPadSpu<unsigned int> m_numMaterials;
	hkPadSpu<const hknpMotionProperties*> m_motionProperties;
	hkPadSpu<hknpModifierManager*> m_modifierManager;
	hkPadSpu<const hknpShapeTagCodec*> m_shapeTagCodec;
};

class hknpCachedVertexReader
{
public:
	hknpSignedDistanceFieldChildCollisionCache* m_currentCache;
	hkBool m_cacheWasCopied;
	int m_nextVertexIndex;
	hknpCollisionCacheConsumer* m_srcChildCacheConsumer;

	void readContactPointCache(
		const hknpSimulationThreadContext& tl,
		const hknpModifierSharedData& sharedData,
		hknpCdBody* __restrict cdBodyA,
		hknpCdBody* __restrict cdBodyB,
		unsigned short vertexId,
		unsigned short shapeTagB,
		hkSimdFloat32& lastFrameImpulseOut,
		hkSimdFloat32& distanceOffsetOut,
		hkSimdFloat32& prevFrameRhsOut);
};

void hknpCachedVertexReader::readContactPointCache(
	const hknpSimulationThreadContext& tl,
	const hknpModifierSharedData& sharedData,
	hknpCdBody* __restrict cdBodyA,
	hknpCdBody* __restrict cdBodyB,
	unsigned short vertexId,
	unsigned short shapeTagB,
	hkSimdFloat32& lastFrameImpulseOut,
	hkSimdFloat32& distanceOffsetOut,
	hkSimdFloat32& prevFrameRhsOut)
{
	hknpSignedDistanceFieldChildCollisionCache* __restrict currentCache = m_currentCache;
	int nextVertexIndex = m_nextVertexIndex;

	while (currentCache)
	{
		if (nextVertexIndex >= currentCache->getNumContactPoints())
		{
			if (!m_cacheWasCopied)
			{
				const hknpShape* parentShapeB = cdBodyB->m_rootShape;

				hknpQueryFilterData decodedShapeTagDataB(*cdBodyB->m_body);
				tl.m_shapeTagCodec->overrideInitialFilterData(
					hknpCollisionQueryType::COLLISION_DETECTION,
					cdBodyB->m_body,
					cdBodyB->m_rootShape,
					&decodedShapeTagDataB);
				tl.m_shapeTagCodec->decode(
					shapeTagB,
					hknpCollisionQueryType::COLLISION_DETECTION,
					cdBodyB->m_body,
					cdBodyB->m_rootShape,
					parentShapeB,
					cdBodyB->m_shapeKey,
					0,
					&decodedShapeTagDataB);
				cdBodyB->m_material = &tl.m_materials[decodedShapeTagDataB.m_materialId.value()];
				currentCache->fireManifoldDestroyed(
					tl, sharedData, *cdBodyA, *cdBodyB, (hknpCollisionCacheDestructReason::Enum)3);
			}
			m_cacheWasCopied = false;
			currentCache = const_cast<hknpSignedDistanceFieldChildCollisionCache*>(
				static_cast<const hknpSignedDistanceFieldChildCollisionCache*>(
					m_srcChildCacheConsumer->consumeAndAccessNext(m_currentCache)));
			m_currentCache = currentCache;
			m_nextVertexIndex = nextVertexIndex = 0;
			continue;
		}

		const int cachedVertexId = m_currentCache->m_vertexIds[nextVertexIndex];
		if (vertexId < cachedVertexId)
		{
			break;
		}

		if (vertexId == cachedVertexId)
		{
			lastFrameImpulseOut.load<1>(&currentCache->getImpulsesApplied()[nextVertexIndex]);
			distanceOffsetOut.load<1>(&currentCache->getDistanceOffsets()[nextVertexIndex]);
			prevFrameRhsOut.load<1>(&currentCache->getPreviousFrameRhs()[nextVertexIndex]);
			m_nextVertexIndex = nextVertexIndex + 1;
			return;
		}

		nextVertexIndex++;
	}

	lastFrameImpulseOut.setZero();
	distanceOffsetOut.setZero();
	prevFrameRhsOut.setZero();
}
}   // namespace f4m_141788aa0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141788d70
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141788d70 {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// body: rebuilt from the listing and PDB layouts (no SDK source for hknp); the quad-fill and word-fill loops follow the shape of hkString::memSet4 / memClear16 in Havok 2014 hkString.inl:141-158 (counted down, pointer walk); no HK_FORCE_INLINE function copied
// target: ?setNumContactPoints@hknpManifoldCollisionCache@@QEAAXH_N@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Physics/hknpPhysics.h -Gd -TP
// source: Havok/Physics/Physics/Collide/NarrowPhase/Detector/SignedDistanceField/hknpSignedDistanceFieldCollisionDetector.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
class hkBlockStreamAllocator;
namespace hkBlockStreamBase {
	struct Block;
}
namespace hkBlockStreamBase {
	class Stream;
}
struct hkPackedUnitVector8;
namespace hkcdGsk {
	struct Cache;
}
struct hknpBodyId;
struct hknpBodyIdBaseDiscriminant;
class hknpBodyQuality;
struct hknpCollisionCache;
struct hknpCollisionCacheType;
struct hknpCollisionFlags;
struct hknpGskCollisionCache;
struct hknpManifoldCollisionCache;
struct hknpManifoldSolverInfo;
struct hknpMaterialId;
struct hknpMaterialIdBaseDiscriminant;
struct hknpCollisionFlags : public hkFlags<void,int>
{
};
struct hkPackedUnitVector8
{
	unsigned int m_packed;
};
namespace hkcdGsk {
	struct Cache
	{
		unsigned char m_vertexIds[4];
		unsigned char m_dimAb;
	};
}
struct hknpBodyId : public hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>
{
	hknpBodyId() {}
	explicit hknpBodyId(int value) : hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>(value) {}
	hknpBodyId(const hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>& handle) : hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>(handle) {}
};
class hknpBodyQuality
{
public:
	enum FlagsEnum {};
	int m_priority;
	hkFlags<hknpBodyQuality::FlagsEnum,unsigned int> m_supportedFlags;
	hkFlags<hknpBodyQuality::FlagsEnum,unsigned int> m_requestedFlags;
	float m_contactCachingRelativeMovementThreshold;
};
struct hknpCollisionCacheType
{
	enum Enum {};
};
struct hknpCollisionCache
{
	hknpBodyId m_bodyA;
	hknpBodyId m_bodyB;
	hkEnum<hknpCollisionCacheType::Enum,unsigned char> m_type;
	unsigned char m_sizeDiv16;
	__declspec(align(2)) unsigned char m_scratch[0x2];
	unsigned short m_linearTim;
	hkFlags<hknpBodyQuality::FlagsEnum,unsigned short> m_qualityFlagsOrTriggerFlags;
};
struct hknpMaterialId : public hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>
{
	hknpMaterialId() {}
	explicit hknpMaterialId(int value) : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>(value) {}
	hknpMaterialId(const hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>& handle) : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>(handle) {}
};
struct hknpGskCollisionCache : public hknpCollisionCache
{
	hkcdGsk::Cache m_gskCache;
	unsigned char m_propertyKeysUsed;
	hknpMaterialId m_shapeBmaterialId;
	unsigned int m_propertyOffsets;
	hkPackedUnitVector8 m_separatingNormal;
};
struct hknpManifoldSolverInfo
{
	enum FlagsEnum {};
	hkHalf m_frictionRhsMultiplier;
	unsigned char m_manifoldIndex;
	hkFlags<hknpManifoldSolverInfo::FlagsEnum,unsigned char> m_flags;
};
struct hknpManifoldCollisionCache : public hknpGskCollisionCache
{
	void setNumContactPoints(int numContacts, bool keepImpulses);
	hknpManifoldSolverInfo m_manifoldSolverInfo;
	hknpCollisionFlags m_collisionFlags;
	hkBlockStreamBase::Block* m_contactJacobianBlock;
	unsigned short m_contactJacobianOffset;
	hkHalf m_friction;
	hkHalf m_staticFrictionExtra;
	hkHalf m_restitution;
	hkHalf m_maxImpulse;
	unsigned char m_fractionOfClippedImpulseToApply;
	unsigned char m_numContactPoints;
	__declspec(align(4)) unsigned char m_scratch2[0x4];
	hkVector4f m_integratedFrictionRhs;
};
struct hknpBodyIdBaseDiscriminant
{
};
struct hknpMaterialIdBaseDiscriminant
{
};
extern const hkVector4f DAT_143828470;

inline int hkl_impulseOffset(const hknpManifoldCollisionCache* c) throw()
{
    const int propertyBytes = ((c->m_propertyOffsets & 0xf) * 4 + 15) & ~15;
    const int hasKeys = c->m_propertyKeysUsed & 1;
    return (c->m_scratch[1] + hasKeys * 4) * 16 + (1 - hasKeys) * propertyBytes;
}

void hknpManifoldCollisionCache::setNumContactPoints(int numContacts, bool keepImpulses)
{
    if (keepImpulses)
    {
        const int oldNum = m_numContactPoints;
        m_numContactPoints = (hkUint8)numContacts;
        if (numContacts > oldNum)
        {
            hkString::memSet4(((float*)((hkUint8*)this + hkl_impulseOffset(this))) + oldNum, 0, numContacts - oldNum);
        }
        hkVector4f* dst = (hkVector4f*)((hkUint8*)this + hkl_impulseOffset(this) + ((m_numContactPoints + 3) & ~3) * 4);
        const hkVector4f v = DAT_143828470;
        for (int i = (((numContacts + 3) & ~3) * 8 >> 4) - 1; i >= 0; i--)
        {
            *(dst++) = v;
        }
    }
    else
    {
        m_numContactPoints = (hkUint8)numContacts;
        hkVector4f* dst = (hkVector4f*)((hkUint8*)this + hkl_impulseOffset(this));
        const hkVector4f v = DAT_143828470;
        for (int i = ((((hkUint8)numContacts + 3) & ~3) * 12 >> 4) - 1; i >= 0; i--)
        {
            *(dst++) = v;
        }
    }
    {
        const int propertyBytes = ((m_propertyOffsets & 0xf) * 4 + 15) & ~15;
        const int hasKeys = m_propertyKeysUsed & 1;
        const int n12 = ((m_numContactPoints + 3) & ~3) * 12;
        const int keyed = hasKeys << 6;
        m_sizeDiv16 = (hkUint8)((unsigned int)((1 - hasKeys) * propertyBytes + n12 + (m_scratch[1] << 4) + keyed) >> 4);
    }
}
}   // namespace f4m_141788d70
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
