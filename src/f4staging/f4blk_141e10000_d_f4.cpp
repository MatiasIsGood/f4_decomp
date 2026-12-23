// src/f4staging/f4blk_141e10000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141e1d260
namespace f4m_141e1d260 {
// Private types: not yet in the shared headers.
class hknpBSWorld;

void FUN_141d6d890(hknpBSWorld* world);
void FUN_141d6d8b0(hknpBSWorld* world);
void FUN_141d6d8f0(hknpBSWorld* world);

extern __declspec(thread) bool DAT_146a8d539;

class bhkWorldWriteLock {
public:
    enum LockType {
        LOCK_READ,
        LOCK_WRITE,
        LOCK_NONE
    };

    bhkWorldWriteLock(hknpBSWorld* world) : m_world(world), m_type(LOCK_WRITE)
    {
        if (!DAT_146a8d539) {
            FUN_141d6d890(m_world);
        } else {
            m_world = 0;
            m_type = LOCK_NONE;
        }
    }

    ~bhkWorldWriteLock()
    {
        if (m_world) {
            if (m_type == LOCK_READ) {
                FUN_141d6d8f0(m_world);
            } else {
                FUN_141d6d8b0(m_world);
            }
        }
    }

    hknpBSWorld* m_world;
    LockType m_type;
};

class hknpBSWorld : public hkReferencedObject {
};

class hknpCharacterRigidBody : public hkReferencedObject {
public:
    struct ContactPointInfo {
        hkUint8 m_storage[0x40];
    };

    virtual ~hknpCharacterRigidBody();

    hkUint32 m_bodyId;
    hkUint8 m_pad14[0xc];
    hknpBSWorld* m_world;
    hkUint8 m_pad28[0x58];
};

class hknpBSCharacterRigidBody : public hknpCharacterRigidBody {
public:
    virtual ~hknpBSCharacterRigidBody();
    void removeWorldSubscriptions();

    hkArray<ContactPointInfo> StairContactA;
    hkArray<ContactPointInfo> DynamicBodyContactA;
    void* m_userData;
    bool m_subscribedToWorld;
    void* pDeferredCommands;
};

// src: PC_PDB_2019 0x141e1d260
hknpBSCharacterRigidBody::~hknpBSCharacterRigidBody()
{
    if (m_world) {
        bhkWorldWriteLock lock(m_world);
        if (m_world) {
            if (m_subscribedToWorld) {
                removeWorldSubscriptions();
            }
            m_world->removeReference();
            m_world = 0;
        }
        m_bodyId = 0x7fffffff;
    }
}
}   // namespace f4m_141e1d260

// @f4 0x141e1d4a0
namespace f4m_141e1d4a0 {
// src: Havok 2014.1.0 SDK, Common/Base/Container/LocalArray/hkLocalArray.h
template <typename T>
class hkLocalArray : public hkArray<T>
{
	public:

		__forceinline hkLocalArray(int capacity)
			: m_initialCapacity(capacity)
		{
			this->m_data = (capacity ? hkAllocateStack<T>(capacity) : 0);
			this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
			m_localMemory = this->m_data;
		}

		__forceinline ~hkLocalArray()
		{
			if (wasReallocated() != true)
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

// src: Havok 2014.1.0 SDK, Common/Base/Types/Physics/hkStepInfo.h
class hkStepInfo
{
	public:

		hkStepInfo() {}

		hkStepInfo(hkTime startTime, hkTime endTime)
		{
			set(startTime, endTime);
		}

		void set(hkTime startTime, hkTime endTime)
		{
			m_startTime = startTime;
			m_endTime = endTime;
			m_deltaTime = endTime - startTime;
			m_invDeltaTime = m_deltaTime == 0.0f ? 0.0f : 1.0f / m_deltaTime;
		}

	public:

		hkPadSpu<hkTime> m_startTime;
		hkPadSpu<hkTime> m_endTime;
		hkPadSpu<hkReal> m_deltaTime;
		hkPadSpu<hkReal> m_invDeltaTime;
};

struct hkContactPoint
{
	hkVector4f position;
	hkVector4f separatingNormal;
};

class hknpShape;
class hknpWorld;
class hknpCharacterRigidBodyListener;
class hknpEventHandlerInput;
class hknpEvent;

typedef hkUint32 hknpBodyId;

struct hknpCharacterSurfaceInfo
{
	enum SupportedState
	{
	};

	hkBool m_isSurfaceDynamic;
	hkEnum<SupportedState, unsigned char> m_supportedState;
	float m_surfaceDistanceExcess;
	hkVector4f m_surfaceNormal;
	hkVector4f m_surfaceVelocity;
};

class hknpCharacterRigidBody : public hkReferencedObject
{
	public:

		enum ContactType
		{
		};

		struct ContactPointInfo
		{
			ContactPointInfo()
				: m_characterShapeKey(static_cast<hkUint32>(-1)), m_otherBodyShapeKey(static_cast<hkUint32>(-1))
			{
			}

			hkContactPoint m_contactPoint;
			hknpBodyId m_otherBodyId;
			float m_stickyFactor;
			hkUint32 m_characterShapeKey;
			hkUint32 m_otherBodyShapeKey;
			hkEnum<ContactType, unsigned char> m_contactType;
			hkDebugOnlyMember<hkBool> m_debugWasOtherBodyRemoved;
		};

		virtual ~hknpCharacterRigidBody();
		virtual void onCollisionDetected(const hknpEventHandlerInput&, const hknpEvent&);
		virtual void checkSupport(const hkStepInfo&, hknpCharacterSurfaceInfo&) const;
		virtual hknpCharacterSurfaceInfo::SupportedState findSupportingContacts(const hkStepInfo&, hkArray<int, hkContainerHeapAllocator>&) const;
		virtual void getGround(const hkArray<int, hkContainerHeapAllocator>&, hknpCharacterSurfaceInfo&) const;

	protected:

		hknpCharacterSurfaceInfo::SupportedState findSupportingContacts(const hkStepInfo&, hkArray<int, hkContainerHeapAllocator>&, const hkArray<ContactPointInfo, hkContainerHeapAllocator>&) const;
		void getGround(const hkArray<int, hkContainerHeapAllocator>&, hknpCharacterSurfaceInfo&, const hkArray<ContactPointInfo, hkContainerHeapAllocator>&) const;

	public:

		hknpBodyId m_bodyId;
		const hknpShape* m_shape;
		hknpWorld* m_world;
		hkRefPtr<hknpCharacterRigidBodyListener> m_listener;
		hkVector4f m_up;
		float m_maxSlopeCosine;
		float m_maxSpeedForSimplexSolver;
		float m_supportDistance;
		float m_hardSupportDistance;
		hkVector4f m_acceleration;
		float m_maxForce;
		hkArray<ContactPointInfo, hkContainerHeapAllocator> m_manifold;
};

class bhkCharRigidBodyManager
{
	public:

		struct ThreadLocalCharRBDeferredCmds;
};

class hknpBSCharacterRigidBody : public hknpCharacterRigidBody
{
	public:

		virtual hknpCharacterSurfaceInfo::SupportedState findSupportingContacts(const hkStepInfo&, hkArray<int, hkContainerHeapAllocator>&) const;
		virtual void getGround(const hkArray<int, hkContainerHeapAllocator>&, hknpCharacterSurfaceInfo&) const;

		hkArray<ContactPointInfo, hkContainerHeapAllocator> StairContactA;
		hkArray<ContactPointInfo, hkContainerHeapAllocator> DynamicBodyContactA;
		void* m_userData;
		bool m_subscribedToWorld;
		bhkCharRigidBodyManager::ThreadLocalCharRBDeferredCmds* pDeferredCommands;
};

// src: PC_PDB_2019 0x141e1d4a0
hknpCharacterSurfaceInfo::SupportedState hknpBSCharacterRigidBody::findSupportingContacts(const hkStepInfo& stepInfo, hkArray<int, hkContainerHeapAllocator>& contactIndicesOut) const
{
	hkLocalArray<hknpCharacterRigidBody::ContactPointInfo> localManifold(m_manifold.getSize() + StairContactA.getSize());
	localManifold.setSize(m_manifold.getSize() + StairContactA.getSize());
	hkArrayBase<hknpCharacterRigidBody::ContactPointInfo>::copy(localManifold.begin(), m_manifold.begin(), m_manifold.getSize());
	hkArrayBase<hknpCharacterRigidBody::ContactPointInfo>::copy(localManifold.begin() + m_manifold.getSize(), StairContactA.begin(), StairContactA.getSize());
	return hknpCharacterRigidBody::findSupportingContacts(stepInfo, contactIndicesOut, localManifold);
}
}   // namespace f4m_141e1d4a0

// @f4 0x141e1db20
namespace f4m_141e1db20 {
// src: Havok 2014.1.0 SDK, Common/Base/Container/LocalArray/hkLocalArray.h
template <typename T>
class hkLocalArray : public hkArray<T>
{
	public:

		__forceinline hkLocalArray(int capacity)
			: m_initialCapacity(capacity)
		{
			this->m_data = (capacity ? hkAllocateStack<T>(capacity) : 0);
			this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
			m_localMemory = this->m_data;
		}

		__forceinline ~hkLocalArray()
		{
			if (wasReallocated() != true)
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

// src: Havok 2014.1.0 SDK, Common/Base/Types/Physics/hkStepInfo.h
class hkStepInfo
{
	public:

		hkStepInfo() {}

		hkStepInfo(hkTime startTime, hkTime endTime)
		{
			set(startTime, endTime);
		}

		void set(hkTime startTime, hkTime endTime)
		{
			m_startTime = startTime;
			m_endTime = endTime;
			m_deltaTime = endTime - startTime;
			m_invDeltaTime = m_deltaTime == 0.0f ? 0.0f : 1.0f / m_deltaTime;
		}

	public:

		hkPadSpu<hkTime> m_startTime;
		hkPadSpu<hkTime> m_endTime;
		hkPadSpu<hkReal> m_deltaTime;
		hkPadSpu<hkReal> m_invDeltaTime;
};

struct hkContactPoint
{
	hkVector4f position;
	hkVector4f separatingNormal;
};

class hknpShape;
class hknpWorld;
class hknpCharacterRigidBodyListener;
class hknpEventHandlerInput;
class hknpEvent;

typedef hkUint32 hknpBodyId;

struct hknpCharacterSurfaceInfo
{
	enum SupportedState
	{
	};

	hkBool m_isSurfaceDynamic;
	hkEnum<SupportedState, unsigned char> m_supportedState;
	float m_surfaceDistanceExcess;
	hkVector4f m_surfaceNormal;
	hkVector4f m_surfaceVelocity;
};

class hknpCharacterRigidBody : public hkReferencedObject
{
	public:

		enum ContactType
		{
		};

		struct ContactPointInfo
		{
			ContactPointInfo()
				: m_characterShapeKey(static_cast<hkUint32>(-1)), m_otherBodyShapeKey(static_cast<hkUint32>(-1))
			{
			}

			hkContactPoint m_contactPoint;
			hknpBodyId m_otherBodyId;
			float m_stickyFactor;
			hkUint32 m_characterShapeKey;
			hkUint32 m_otherBodyShapeKey;
			hkEnum<ContactType, unsigned char> m_contactType;
			hkDebugOnlyMember<hkBool> m_debugWasOtherBodyRemoved;
		};

		virtual ~hknpCharacterRigidBody();
		virtual void onCollisionDetected(const hknpEventHandlerInput&, const hknpEvent&);
		virtual void checkSupport(const hkStepInfo&, hknpCharacterSurfaceInfo&) const;
		virtual hknpCharacterSurfaceInfo::SupportedState findSupportingContacts(const hkStepInfo&, hkArray<int, hkContainerHeapAllocator>&) const;
		virtual void getGround(const hkArray<int, hkContainerHeapAllocator>&, hknpCharacterSurfaceInfo&) const;

	protected:

		hknpCharacterSurfaceInfo::SupportedState findSupportingContacts(const hkStepInfo&, hkArray<int, hkContainerHeapAllocator>&, const hkArray<ContactPointInfo, hkContainerHeapAllocator>&) const;
		void getGround(const hkArray<int, hkContainerHeapAllocator>&, hknpCharacterSurfaceInfo&, const hkArray<ContactPointInfo, hkContainerHeapAllocator>&) const;

	public:

		hknpBodyId m_bodyId;
		const hknpShape* m_shape;
		hknpWorld* m_world;
		hkRefPtr<hknpCharacterRigidBodyListener> m_listener;
		hkVector4f m_up;
		float m_maxSlopeCosine;
		float m_maxSpeedForSimplexSolver;
		float m_supportDistance;
		float m_hardSupportDistance;
		hkVector4f m_acceleration;
		float m_maxForce;
		hkArray<ContactPointInfo, hkContainerHeapAllocator> m_manifold;
};

class bhkCharRigidBodyManager
{
	public:

		struct ThreadLocalCharRBDeferredCmds;
};

class hknpBSCharacterRigidBody : public hknpCharacterRigidBody
{
	public:

		virtual hknpCharacterSurfaceInfo::SupportedState findSupportingContacts(const hkStepInfo&, hkArray<int, hkContainerHeapAllocator>&) const;
		virtual void getGround(const hkArray<int, hkContainerHeapAllocator>&, hknpCharacterSurfaceInfo&) const;

		hkArray<ContactPointInfo, hkContainerHeapAllocator> StairContactA;
		hkArray<ContactPointInfo, hkContainerHeapAllocator> DynamicBodyContactA;
		void* m_userData;
		bool m_subscribedToWorld;
		bhkCharRigidBodyManager::ThreadLocalCharRBDeferredCmds* pDeferredCommands;
};

// src: PC_PDB_2019 0x141e1db20
void hknpBSCharacterRigidBody::getGround(const hkArray<int, hkContainerHeapAllocator>& contactIndices, hknpCharacterSurfaceInfo& ground) const
{
	hkLocalArray<hknpCharacterRigidBody::ContactPointInfo> localManifold(m_manifold.getSize() + StairContactA.getSize());
	localManifold.setSize(m_manifold.getSize() + StairContactA.getSize());
	hkArrayBase<hknpCharacterRigidBody::ContactPointInfo>::copy(localManifold.begin(), m_manifold.begin(), m_manifold.getSize());
	hkArrayBase<hknpCharacterRigidBody::ContactPointInfo>::copy(localManifold.begin() + m_manifold.getSize(), StairContactA.begin(), StairContactA.getSize());
	hknpCharacterRigidBody::getGround(contactIndices, ground, localManifold);
}
}   // namespace f4m_141e1db20
