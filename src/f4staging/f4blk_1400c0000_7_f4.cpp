// src/f4staging/f4blk_1400c0000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "Setting.h"
#include "BSExtraData.h"
#include "BSTArray_inst.h"

// @f4 0x1400c7a00
namespace f4m_1400c7a00 {
// The memory-context guard: entering saves the thread's current context and
// installs the given one, leaving restores the saved one.
// src: PDB 1.10.155 (the enumerator)
enum MEM_CONTEXT
{
	MC_GAME_EXTRADATA = 0x5e
};

// src: PDB 1.10.155 (the member and the four methods)
class AutoMemContext
{
public:
	AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
	{
		Enter(memContext, overridable, apFile, aiLine);
	}

	~AutoMemContext()
	{
		Leave();
	}

	void Enter(MEM_CONTEXT memContext, bool, const char*, int)
	{
		iOldMemContext = (MEM_CONTEXT)DAT_146a8c9c0;
		DAT_146a8c9c0 = (uint32_t)memContext;
	}

	void Leave()
	{
		DAT_146a8c9c0 = iOldMemContext;
	}

	MEM_CONTEXT iOldMemContext;
};

// A Havok local array: storage from the memory router's stack allocator for
// the initial capacity, falling back to the heap allocator when it grows.
// src: PDB 1.10.155 (the two members, the constructor, wasReallocated and the destructor)
template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
	hkLocalArray(int capacity) : m_initialCapacity(capacity)
	{
		this->m_data = (capacity ? hkAllocateStack<T>(capacity) : (T*)0);
		this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
		m_localMemory = this->m_data;
	}

	~hkLocalArray()
	{
		if (!wasReallocated())
		{
			hkArray<T>::clear();
		}
		hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
	}

	hkBool wasReallocated() const
	{
		return m_localMemory != this->m_data;
	}

	T* m_localMemory;
	int m_initialCapacity;
};

class NiRTTI;
class NiNode;

// src: PDB 1.10.155 (the virtual slots up to IsNode, by their names)
class NiObject
{
public:
	virtual ~NiObject();
	virtual void DeleteThis();
	virtual const NiRTTI* GetRTTI() const;
	virtual NiNode* IsNode();
	virtual const NiNode* IsNode() const;
};

// src: PDB 1.10.155 (the base chain only)
class NiObjectNET : public NiObject
{
};

// src: PDB 1.10.155 (the base chain only)
class NiAVObject : public NiObjectNET
{
};

// src: PDB 1.10.155 (the base chain only)
class NiNode : public NiAVObject
{
};

// src: PDB 1.10.155 (the base and the scene-object member)
class NiCollisionObject : public NiObject
{
public:
	uint8_t unknown008[8];
	NiAVObject* m_pkSceneObject; // +0x10
};

class hknpBody;
class hknpMotion;
class hknpShape;
class hknpBSWorld;
class hknpWorld;
class hknpMotionManager;

// src: PDB 1.10.155 (the discriminant type names of the three id handles)
struct hknpBodyIdBaseDiscriminant {};
struct hknpMotionIdBaseDiscriminant {};
struct hknpMotionPropertiesIdBaseDiscriminant {};

// src: PDB 1.10.155 (the handle base and the two constructors)
struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
	hknpBodyId() {}
	explicit hknpBodyId(int i) : hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>(i) {}
};

// src: PDB 1.10.155 (the handle base and the two constructors)
struct hknpMotionId : public hkHandle<unsigned int, 2147483647, hknpMotionIdBaseDiscriminant>
{
	hknpMotionId() {}
	explicit hknpMotionId(int i) : hkHandle<unsigned int, 2147483647, hknpMotionIdBaseDiscriminant>(i) {}
};

// src: PDB 1.10.155 (the handle base and the enumerators)
struct hknpMotionPropertiesId : public hkHandle<unsigned short, 65535, hknpMotionPropertiesIdBaseDiscriminant>
{
	enum Preset
	{
		INVALID = 0xffff,
		PRESET_STATIC = 0,
		PRESET_DYNAMIC = 1,
		PRESET_KEYFRAMED = 2,
		PRESET_FROZEN = 3,
		PRESET_DEBRIS = 4,
		NUM_PRESETS = 5
	};
};

// src: PDB 1.10.155 (the members used and the size, 0x90)
class hknpBody
{
public:
	uint8_t unknown000[0x40];
	unsigned int m_flags; // +0x40 (hknpCollisionFlags)
	const hknpShape* m_shape; // +0x48
	uint8_t unknown050[0x10];
	hknpBodyId m_id; // +0x60
	hknpBodyId m_nextAttachedBodyId; // +0x64
	hknpMotionId m_motionId; // +0x68
	uint8_t unknown06c[0x90 - 0x6c];
};

// src: PDB 1.10.155 (the member used and the size, 0x80)
class hknpMotion
{
public:
	uint8_t unknown000[0x38];
	hknpMotionPropertiesId m_motionPropertiesId; // +0x38
	uint8_t unknown03a[0x80 - 0x3a];
};

// src: PDB 1.10.155 (the two access methods and the size, 0x38)
class hknpThreadSafetyCheck
{
public:
	void acquireReadAccess();
	void releaseReadAccess();

	// src: PDB 1.10.155 (the scoped accessor and its reference member; access 0 is the read access)
	template <int ACCESS>
	struct Accessor
	{
		Accessor(hknpThreadSafetyCheck& owner) : m_owner(owner) { m_owner.acquireReadAccess(); }
		~Accessor() { m_owner.releaseReadAccess(); }

		hknpThreadSafetyCheck& m_owner;
	};

	uint8_t unknown000[0x38];
};

// src: PDB 1.10.155 (the body array, the getter and the size, 0xc8)
class hknpBodyManager
{
public:
	hknpWorld* m_world; // +0x00
	hknpMotionManager* m_motionManager; // +0x08
	hkArray<hknpBody> m_bodies;
	uint8_t unknown020[0xc8 - 0x20];

	const hknpBody& getBody(hknpBodyId bodyId) const
	{
		return m_bodies[(int)bodyId.m_value];
	}
};

// src: PDB 1.10.155 (the body-manager pointer, the motion array and the size, 0x48)
class hknpMotionManager
{
public:
	hknpBodyManager* m_bodyManager; // +0x00
	hkArray<hknpMotion> m_motions; // +0x08
	uint8_t unknown018[0x48 - 0x18];
};

// src: PDB 1.10.155 (the managers and the thread-safety check at their offsets, the enumerators, getBodyUnchecked and getMotion, the size, 0x6d0)
class hknpWorld : public hkReferencedObject
{
public:
	enum UpdateMassPropertiesMode
	{
		REBUILD_MASS_PROPERTIES = 0,
		UPDATE_MASS_PROPERTIES = 1,
		KEEP_MASS_PROPERTIES = 2
	};

	enum RebuildMassPropertiesMode
	{
		REBUILD_NOW = 0,
		REBUILD_DELAYED = 1
	};

	void rebuildMotionMassProperties(hknpMotionId motionId, RebuildMassPropertiesMode mode);

	const hknpBody& getBodyUnchecked(hknpBodyId bodyId) const
	{
		hknpThreadSafetyCheck::Accessor<0> accessor(m_threadSafetyCheck);
		return m_bodyManager.getBody(bodyId);
	}

	const hknpMotion& getMotion(hknpMotionId motionId) const
	{
		hknpThreadSafetyCheck::Accessor<0> accessor(m_threadSafetyCheck);
		return m_motionManager.m_motions[(int)motionId.m_value];
	}

	hknpBodyManager m_bodyManager; // +0x10
	hknpMotionManager m_motionManager; // +0xd8
	uint8_t unknown120[0x690 - 0x120];
	mutable hknpThreadSafetyCheck m_threadSafetyCheck; // +0x690
	uint8_t unknown6c8[8];
};

// src: PDB 1.10.155 (the derived class and the methods used here, by their names)
class hknpBSWorld : public hknpWorld
{
public:
	void FUN_141d6d8d0(); // hknpBSWorld::markForRead
	void FUN_141d6d890(); // hknpBSWorld::markForWrite
	void FUN_141d6d8b0(); // hknpBSWorld::unmarkForWrite
	void FUN_141d6d8f0(); // hknpBSWorld::unmarkForRead
	void FUN_141d6d850(const hknpBodyId* bodies, int size, hknpWorld::UpdateMassPropertiesMode mode); // hknpBSWorld::detachBodies

	void setBodyMass(hknpBodyId bodyId, float mass);
	void rebuildBodyCollisionCaches(hknpBodyId bodyId);
	hknpMotion& accessMotion(hknpMotionId motionId);
};

extern __declspec(thread) bool DAT_146a8d539;

// The scoped world access lock: marks the world for read or write access
// unless deferred commands are active, in which case it stays out of the way.
// Our stand-in: the PDB has no class for the inlined mark and unmark calls.
class bhkWorldLock
{
public:
	enum LockType
	{
		kRead = 0,
		kWrite = 1,
		kNone = 2
	};

	void Lock()
	{
		if (eType == kRead)
			pWorld->FUN_141d6d8d0();
		else
			pWorld->FUN_141d6d890();
	}

	bhkWorldLock(hknpBSWorld* apWorld, LockType aeType) : pWorld(apWorld), eType(aeType)
	{
		if (!DAT_146a8d539)
		{
			if (pWorld)
				Lock();
		}
		else
		{
			pWorld = 0;
			eType = kNone;
		}
	}

	~bhkWorldLock()
	{
		if (pWorld)
		{
			if (eType == kRead)
				pWorld->FUN_141d6d8f0();
			else
				pWorld->FUN_141d6d8b0();
		}
	}

	hknpBSWorld* pWorld;
	LockType eType;
};

// src: PDB 1.10.155 (the flag word at 0x18, as a gap)
class bhkNPCollisionObjectBase : public NiCollisionObject
{
public:
	uint8_t unknown018[8]; // m_uFlags (+0x18)
};

// src: PDB 1.10.155 (the methods used, the system index and the size, 0x30)
class bhkNPCollisionObject : public bhkNPCollisionObjectBase
{
public:
	hknpBSWorld* FUN_141d7f880() const; // bhkNPCollisionObject::AccessWorld
	const hknpBody* GetBody() const;
	static bhkNPCollisionObject* Getbhk(const hknpBody& body);
	float GetMassFromSystemData() const;
	bool SetMass(float mass);
	void SetMotionType(hknpMotionPropertiesId::Preset preset) const;

	uint8_t unknown020[8]; // spSystem (+0x20)
	unsigned int uiSystemBodyIdx; // +0x28
};

// src: PDB 1.10.155 (the queue method used)
class TaskQueueInterface
{
public:
	void QueueBreakableParticleFX(unsigned int materialId, NiNode& node);
};

extern TaskQueueInterface* DAT_145ac64f0;

namespace bhkUtilFunctions
{
	void AttachBodies(hknpBSWorld& world, hknpBodyId bodyId, const hkLocalArray<hknpBodyId>& bodies);
	float ComputeAttachedBodySystemMass(const hknpBSWorld& world, hknpBodyId bodyId);
	unsigned int GetMaterialForShape(const hknpShape* shape, unsigned int materialId);
}

namespace BSVisit
{
	enum BSVisitControl
	{
	};
}

// The lambda of this function, written out as the closure the compiler
// generates (its two captures), because only placeholder names bind for the
// traversal call.
// src: PDB 1.10.155 (the two reference members; the closure's own name is the compiler's)
struct BreakOffBodyLambda
{
	hkLocalArray<hknpBodyId>& attachedBodiesA;
	hkLocalArray<hknpBodyId>& attachedChildBodyA;
};

BSVisit::BSVisitControl FUN_1400d0c00(NiAVObject* object, const BreakOffBodyLambda& lambda); // BSVisit::TraverseScenegraphNPCollision

// src: PDB 1.10.155 (the method and the health array at 0x18, the size, 0x30)
class ExtraObjectBreakable : public BSExtraData
{
public:
	void BreakOffBody(bhkNPCollisionObject& arColObj) const;

	BSTArray<float, BSTArrayHeapAllocator> BodyHealthA; // +0x18
};

// src: PC_PDB_2019 0x1400c7a00
void ExtraObjectBreakable::BreakOffBody(bhkNPCollisionObject& arColObj) const
{
	AutoMemContext autoMemContext(MC_GAME_EXTRADATA, false, __FILE__, __LINE__);

	NiAVObject* pSceneObject = arColObj.m_pkSceneObject;
	hknpBSWorld* pWorld = arColObj.FUN_141d7f880();
	bhkWorldLock worldLock(pWorld, bhkWorldLock::kWrite);

	hkLocalArray<hknpBodyId> attachedBodiesA(BodyHealthA.size);

	const hknpBody* pBody = arColObj.GetBody();
	if (pBody)
	{
		const hknpBody* pCurrentBody = pBody;
		while (pCurrentBody->m_nextAttachedBodyId != pBody->m_id)
		{
			attachedBodiesA.pushBack(pCurrentBody->m_nextAttachedBodyId);
			pCurrentBody = &pWorld->getBodyUnchecked(pCurrentBody->m_nextAttachedBodyId);
		}
	}

	bool bChanged = false;
	bool bStaticOrKeyframed = pBody ? (pBody->m_flags & 5) != 0 : false;

	if (attachedBodiesA.getSize() != 0)
	{
		hkLocalArray<hknpBodyId> attachedChildBodyA(BodyHealthA.size);

		BreakOffBodyLambda lambda = { attachedBodiesA, attachedChildBodyA };
		FUN_1400d0c00(pSceneObject, lambda);

		attachedChildBodyA.pushBack(pBody->m_id);

		for (hknpBodyId* pAttachedBody = attachedBodiesA.begin(); pAttachedBody != attachedBodiesA.end(); ++pAttachedBody)
		{
			hknpBodyId bodyId = *pAttachedBody; // kept for the bytes; 1682 B with it (exact), 1681 B without
			if (attachedChildBodyA.indexOf(bodyId) == -1)
			{
				bChanged = true;
				pWorld->FUN_141d6d850(attachedChildBodyA.begin(), attachedChildBodyA.getSize(), attachedChildBodyA.getSize() > 1 ? hknpWorld::KEEP_MASS_PROPERTIES : hknpWorld::REBUILD_MASS_PROPERTIES);
				attachedChildBodyA.popBack();

				if (attachedChildBodyA.getSize() != 0)
				{
					bhkUtilFunctions::AttachBodies(*pWorld, pBody->m_id, attachedChildBodyA);
				}
				else
				{
					bhkNPCollisionObject* pBhkObject = bhkNPCollisionObject::Getbhk(*pBody);
					if (pBhkObject)
						pBhkObject->SetMass(pBhkObject->GetMassFromSystemData());
				}

				for (hknpBodyId* pAttachedBody2 = attachedBodiesA.begin(); pAttachedBody2 != attachedBodiesA.end(); ++pAttachedBody2)
				{
					hknpBodyId bodyId = *pAttachedBody2;
					if (attachedChildBodyA.indexOf(bodyId) == -1)
					{
						if (bodyId == pBody->m_id)
							continue;
						if (bodyId == hknpBodyId(0x7fffffff))
							break;

						const hknpBody& body = pWorld->getBodyUnchecked(bodyId);
						if ((body.m_flags & 5) == 0)
						{
							pWorld->rebuildMotionMassProperties(body.m_motionId, hknpWorld::REBUILD_NOW);
							pWorld->setBodyMass(bodyId, bhkUtilFunctions::ComputeAttachedBodySystemMass(*pWorld, bodyId));
						}
						break;
					}
				}
				break;
			}
		}
	}

	if (pBody && bStaticOrKeyframed)
	{
		arColObj.SetMotionType(hknpMotionPropertiesId::PRESET_DYNAMIC);

		if (!bChanged && attachedBodiesA.getSize() != 0)
		{
			pWorld->FUN_141d6d850(attachedBodiesA.begin(), attachedBodiesA.getSize(), hknpWorld::KEEP_MASS_PROPERTIES);
			bhkUtilFunctions::AttachBodies(*pWorld, pBody->m_id, attachedBodiesA);
		}
		else
		{
			pWorld->rebuildMotionMassProperties(pBody->m_motionId, hknpWorld::REBUILD_NOW);
			pWorld->setBodyMass(pBody->m_id, bhkUtilFunctions::ComputeAttachedBodySystemMass(*pWorld, pBody->m_id));
		}

		if (NiNode* pNode = pSceneObject->IsNode())
		{
			TaskQueueInterface* pTaskQueue = DAT_145ac64f0; // kept for the bytes: the global is read before the material call; 1682 B with it (exact), 1679 B without
			pTaskQueue->QueueBreakableParticleFX(bhkUtilFunctions::GetMaterialForShape(pBody->m_shape, -1), *pNode);
		}

		if (pWorld)
		{
			pWorld->rebuildBodyCollisionCaches(pBody->m_id);

			const hknpMotion& motion = pWorld->getMotion(pBody->m_motionId);
			if (motion.m_motionPropertiesId.m_value == hknpMotionPropertiesId::PRESET_KEYFRAMED)
				pWorld->accessMotion(pBody->m_motionId).m_motionPropertiesId.m_value = hknpMotionPropertiesId::PRESET_DYNAMIC;
		}
	}
}
}   // namespace f4m_1400c7a00
