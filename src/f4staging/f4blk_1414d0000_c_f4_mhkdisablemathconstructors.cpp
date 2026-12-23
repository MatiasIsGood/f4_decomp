// src/f4staging/f4blk_1414d0000_c_f4_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1414dcb30
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1414dcb30 {
#define HK_DISABLE_MATH_CONSTRUCTORS 1

struct hkBitFieldValue
{
	enum Initialized
	{
		ZERO = 0,
		ONE = 1
	};

	enum Uninitialized
	{
		UNINITIALIZED
	};
};

template <class Storage>
struct hkBitFieldStorage
{
public:

	__forceinline hkBitFieldStorage()
	:	m_words(0)
	,	m_numBits(0)
	{}

	__forceinline hkBitFieldStorage(int startBit, int numBits)
	:	m_words((numBits + 31) >> 5)
	,	m_numBits(numBits)
	{
		(void)startBit;
		m_words.setSize((numBits + 31) >> 5);
	}

	__forceinline int getOffset() const { return 0; }
	__forceinline int getSize() const { return m_numBits; }

	Storage m_words;
	int m_numBits;
};

template <class Storage>
class hkBitFieldBase
{
public:

	__forceinline hkBitFieldBase() : m_storage() {}

	__forceinline hkBitFieldBase(int numBits, hkBitFieldValue::Initialized initialValue)
	:	m_storage(0, numBits)
	{
		assignAll(initialValue);
	}

	__forceinline void assignAll(int bitVal)
	{
		hkString::memSet4(m_storage.m_words.begin(), -bitVal, m_storage.m_words.getSize());
	}

	__forceinline int getSize() const { return m_storage.getSize(); }

	__forceinline int get(int index) const
	{
		const int wordIdx = (index >> 5) - m_storage.getOffset();
		return ((m_storage.m_words[wordIdx] >> (index & 31)) & 1);
	}

	__forceinline void set(int index)
	{
		const int wordIdx = (index >> 5) - m_storage.getOffset();
		m_storage.m_words[wordIdx] |= (1 << (index & 31));
	}

	__forceinline int bitCount() const
	{
		int count = 0;
		const hkUint32* words = m_storage.m_words.begin();
		const int numWords = m_storage.m_words.getSize();
		const int bitEnd = getSize() - 1;
		hkUint32 endMask = (~(-1 << (bitEnd & 31)) << 1) | 1;

		for (int ei = numWords - 1; ei >= 0; ei--, endMask = (hkUint32)-1)
		{
			count += hkMath::countBitsSet(words[ei] & endMask);
		}

		return count;
	}

	Storage m_storage;
};

class hkBitField : public hkBitFieldBase< hkBitFieldStorage< hkArray<hkUint32, hkContainerHeapAllocator> > >
{
public:

	typedef hkBitFieldBase< hkBitFieldStorage< hkArray<hkUint32, hkContainerHeapAllocator> > > Base;

	__forceinline hkBitField(int numBits, hkBitFieldValue::Initialized initialValue) : Base(numBits, initialValue) {}
};

template <typename T>
class hkLocalArray : public hkArray<T>
{
public:

	__forceinline hkLocalArray(int capacity)
	:	m_initialCapacity(capacity)
	{
		this->m_data = (capacity ? hkAllocateStack<T>(capacity) : 0);
		this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
		m_localMemory = this->m_data;
	}

	__forceinline ~hkLocalArray()
	{
		if (!wasReallocated())
		{
			hkArray<T>::clear();
		}
		hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
	}

	__forceinline hkBool wasReallocated() const
	{
		return m_localMemory != this->m_data;
	}

	T* m_localMemory;
	int m_initialCapacity;
};

class hknpShape : public hkReferencedObject
{
};

typedef unsigned int hknpCollisionFlags;

struct hknpSurfaceVelocity;

class hknpMaterial
{
public:

	enum TriggerType
	{
	};

	enum CombinePolicy
	{
	};

	enum MassChangerCategory
	{
	};

	hkStringPtr m_name;
	unsigned int m_isExclusive;
	hknpCollisionFlags m_flags;
	hkEnum<TriggerType, unsigned char> m_triggerType;
	hkUFloat8 m_triggerManifoldTolerance;
	hkHalf m_dynamicFriction;
	hkHalf m_staticFriction;
	hkHalf m_restitution;
	hkEnum<CombinePolicy, unsigned char> m_frictionCombinePolicy;
	hkEnum<CombinePolicy, unsigned char> m_restitutionCombinePolicy;
	hkHalf m_weldingTolerance;
	float m_maxContactImpulse;
	float m_fractionOfClippedImpulseToApply;
	hkEnum<MassChangerCategory, unsigned char> m_massChangerCategory;
	hkHalf m_massChangerHeavyObjectFactor;
	hkHalf m_softContactForceFactor;
	hkHalf m_softContactDampFactor;
	hkUFloat8 m_softContactSeperationVelocity;
	hknpSurfaceVelocity* m_surfaceVelocity;
	hkHalf m_disablingCollisionsBetweenCvxCvxDynamicObjectsDistance;
	unsigned __int64 m_userData;
	hkBool m_isShared;

	hknpMaterial();
	hknpMaterial(const hknpMaterial&);
	hknpMaterial& operator=(const hknpMaterial&);
};

class __declspec(align(16)) hknpMotionProperties
{
public:

	enum FlagsEnum
	{
	};

	unsigned int m_isExclusive;
	hkFlags<FlagsEnum, unsigned int> m_flags;
	float m_gravityFactor;
	float m_timeFactor;
	float m_maxLinearSpeed;
	float m_maxAngularSpeed;
	float m_linearDamping;
	float m_angularDamping;
	float m_solverStabilizationSpeedThreshold;
	float m_solverStabilizationSpeedReduction;
	float m_maxDistSqrd;
	float m_maxRotSqrd;
	float m_invBlockSize;
	short m_pathingUpperThreshold;
	short m_pathingLowerThreshold;
	unsigned char m_numDeactivationFrequencyPasses;
	unsigned char m_deactivationVelocityScaleSquare;
	unsigned char m_minimumPathingVelocityScaleSquare;
	unsigned char m_spikingVelocityScaleThresholdSquared;
	unsigned char m_minimumSpikingVelocityScaleSquared;
};

struct hknpBodyIdBaseDiscriminant;
struct hknpMotionIdBaseDiscriminant;
struct hknpBodyQualityIdBaseDiscriminant;
struct hknpMaterialIdBaseDiscriminant;
struct hknpMotionPropertiesIdBaseDiscriminant;

typedef hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant> hknpBodyId;
typedef hkHandle<unsigned int, 2147483647, hknpMotionIdBaseDiscriminant> hknpMotionId;
typedef hkHandle<unsigned char, 255, hknpBodyQualityIdBaseDiscriminant> hknpBodyQualityId;
typedef hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant> hknpMaterialId;
typedef hkHandle<unsigned short, 65535, hknpMotionPropertiesIdBaseDiscriminant> hknpMotionPropertiesId;

struct hknpMotionCinfo
{
	hknpMotionPropertiesId m_motionPropertiesId;
	hkBool m_enableDeactivation;
	float m_inverseMass;
	float m_massFactor;
	float m_maxLinearAccelerationDistancePerStep;
	float m_maxRotationToPreventTunneling;
	hkVector4f m_inverseInertiaLocal;
	hkVector4f m_centerOfMassWorld;
	hkQuaternionf m_orientation;
	hkVector4f m_linearVelocity;
	hkVector4f m_angularVelocity;
};

class hkLocalFrame;

struct hknpBodyCinfo
{
	const hknpShape* m_shape;
	hknpBodyId m_reservedBodyId;
	hknpMotionId m_motionId;
	hknpBodyQualityId m_qualityId;
	hknpMaterialId m_materialId;
	unsigned int m_collisionFilterInfo;
	hknpCollisionFlags m_flags;
	float m_collisionLookAheadDistance;
	hkStringPtr m_name;
	unsigned __int64 m_userData;
	hkVector4f m_position;
	hkQuaternionf m_orientation;
	unsigned char m_spuFlags;
	hkLocalFrame* m_localFrame;
};

class hkpConstraintData;

class hknpConstraintCinfo
{
public:

	hkpConstraintData* m_constraintData;
	hknpBodyId m_bodyA;
	hknpBodyId m_bodyB;
	unsigned char m_flags;
};

class hknpPhysicsSystemData : public hkReferencedObject
{
public:

	virtual void checkConsistency() const;

	void collapse();

	hkArray<hknpMaterial, hkContainerHeapAllocator> m_materials;
	hkArray<hknpMotionProperties, hkContainerHeapAllocator> m_motionProperties;
	hkArray<hknpMotionCinfo, hkContainerHeapAllocator> m_motionCinfos;
	hkArray<hknpBodyCinfo, hkContainerHeapAllocator> m_bodyCinfos;
	hkArray<hknpConstraintCinfo, hkContainerHeapAllocator> m_constraintCinfos;
	hkArray<hkRefPtr<const hkReferencedObject>, hkContainerHeapAllocator> m_referencedObjects;
	hkStringPtr m_name;
};

// src: PC_PDB_2019 0x1414dcb30
void hknpPhysicsSystemData::collapse()
{
	if (m_motionCinfos.getSize() > 0)
	{
		hkBitField motionBits(m_motionCinfos.getSize(), hkBitFieldValue::ZERO);

		for (int i = 0; i < m_bodyCinfos.getSize(); ++i)
		{
			if (m_bodyCinfos[i].m_motionId.isValid())
			{
				motionBits.set(m_bodyCinfos[i].m_motionId.value());
			}
		}

		if (motionBits.getSize() - motionBits.bitCount() > 0)
		{
			hkLocalArray<int> oldToNewMap(m_motionCinfos.getSize());
			hkArray<hknpMotionCinfo, hkContainerHeapAllocator> newMotionCinfos;

			for (int i = 0; i < motionBits.getSize(); ++i)
			{
				if (!motionBits.get(i))
				{
					oldToNewMap.pushBack(-1);
				}
				else
				{
					newMotionCinfos.pushBack(m_motionCinfos[i]);
					oldToNewMap.pushBack(newMotionCinfos.getSize() - 1);
				}
			}

			m_motionCinfos = newMotionCinfos;

			for (int i = 0; i < m_bodyCinfos.getSize(); ++i)
			{
				if (m_bodyCinfos[i].m_motionId.isValid())
				{
					m_bodyCinfos[i].m_motionId = hknpMotionId(oldToNewMap[m_bodyCinfos[i].m_motionId.value()]);
				}
			}
		}
	}

	if (m_materials.getSize() > 0)
	{
		hkBitField materialBits(m_materials.getSize(), hkBitFieldValue::ZERO);

		for (int i = 0; i < m_bodyCinfos.getSize(); ++i)
		{
			if (m_bodyCinfos[i].m_materialId.isValid())
			{
				materialBits.set(m_bodyCinfos[i].m_materialId.value());
			}
		}

		if (materialBits.getSize() - materialBits.bitCount() > 0)
		{
			hkLocalArray<int> oldToNewMap(m_materials.getSize());
			hkArray<hknpMaterial, hkContainerHeapAllocator> newMaterials;

			for (int i = 0; i < materialBits.getSize(); ++i)
			{
				if (!materialBits.get(i))
				{
					oldToNewMap.pushBack(-1);
				}
				else
				{
					newMaterials.pushBack(m_materials[i]);
					oldToNewMap.pushBack(newMaterials.getSize() - 1);
				}
			}

			m_materials = newMaterials;

			for (int i = 0; i < m_bodyCinfos.getSize(); ++i)
			{
				hknpBodyCinfo& bodyCinfo = m_bodyCinfos[i];
				if (bodyCinfo.m_materialId.isValid())
				{
					bodyCinfo.m_materialId = hknpMaterialId(oldToNewMap[bodyCinfo.m_materialId.value()]);
				}
			}
		}
	}

	if (m_motionProperties.getSize() > 0)
	{
		hkBitField motionPropertiesBits(m_motionProperties.getSize(), hkBitFieldValue::ZERO);

		for (int i = 0; i < m_motionCinfos.getSize(); ++i)
		{
			if (m_motionCinfos[i].m_motionPropertiesId.isValid())
			{
				motionPropertiesBits.set(m_motionCinfos[i].m_motionPropertiesId.value());
			}
		}

		if (motionPropertiesBits.getSize() - motionPropertiesBits.bitCount() > 0)
		{
			hkLocalArray<int> oldToNewMap(m_motionProperties.getSize());
			hkArray<hknpMotionProperties, hkContainerHeapAllocator> newMotionProperties;

			for (int i = 0; i < motionPropertiesBits.getSize(); ++i)
			{
				if (!motionPropertiesBits.get(i))
				{
					oldToNewMap.pushBack(-1);
				}
				else
				{
					newMotionProperties.pushBack(m_motionProperties[i]);
					oldToNewMap.pushBack(newMotionProperties.getSize() - 1);
				}
			}

			m_motionProperties = newMotionProperties;

			for (int i = 0; i < m_motionCinfos.getSize(); ++i)
			{
				hknpMotionCinfo& motionCinfo = m_motionCinfos[i];
				if (motionCinfo.m_motionPropertiesId.isValid())
				{
					motionCinfo.m_motionPropertiesId = hknpMotionPropertiesId(oldToNewMap[motionCinfo.m_motionPropertiesId.value()]);
				}
			}
		}
	}

	if (m_referencedObjects.getSize() > 0)
	{
		for (int i = 0; i < m_bodyCinfos.getSize(); ++i)
		{
			const int index = m_referencedObjects.indexOf(m_bodyCinfos[i].m_shape);
			if (index == -1)
			{
				m_referencedObjects.pushBack(m_bodyCinfos[i].m_shape);
			}
		}
	}
}
}   // namespace f4m_1414dcb30
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
