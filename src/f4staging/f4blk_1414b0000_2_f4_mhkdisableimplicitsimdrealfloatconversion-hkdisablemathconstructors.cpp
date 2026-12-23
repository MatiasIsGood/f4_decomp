// src/f4staging/f4blk_1414b0000_2_f4_mhkdisableimplicitsimdrealfloatconversion-hkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1414b2f90
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1414b2f90 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

class hknpWorld;

// src: PDB 1.10.155
struct hknpBodyId
{
	int m_value;
};

// src: PDB 1.10.155
struct hknpMotionId
{
	int m_value;
};

// src: PDB 1.10.155
struct hknpActivationBehavior
{
	enum Enum
	{
		KEEP_DEACTIVATED = 0,   // src: reasoned
		ACTIVATE = 1            // src: reasoned
	};
};

// src: PDB 1.10.155 (Common/Base/Types/hkSignalSlots.h)
class hkSlot;

// src: PDB 1.10.155
class hkPtrAndInt
{
	public:
		enum
		{
			WALK_IN_PROGRESS = 1,   // a slot list is being walked
			CHANGE_PENDING = 2      // a slot was changed during the walk
		};

		hkSlot* getPtr() const { return (hkSlot*)(m_ptrAndInt & ~(hkUlong)3); }
		void setPtr(const hkSlot* slot) { m_ptrAndInt = (m_ptrAndInt & 3) | (hkUlong)slot; }

		hkUlong m_ptrAndInt;
};

// src: PDB 1.10.155
class hkSlot
{
	public:
		virtual ~hkSlot() {}
		virtual hkBool32 matchMethod(const void* methodData, int methodLength) const = 0;

		hkSlot* getNext() const { return m_next.getPtr(); }
		hkBool32 hasNoSubscription() const { return (hkUint8)(m_next.m_ptrAndInt & 3); }

		hkPtrAndInt m_next;   // 0x08
		void* m_object;       // 0x10
};

// src: PDB 1.10.155
template <typename TFirst, typename TSecond>
class hkSignal2
{
	public:
		class Slot : public hkSlot
		{
			public:
				virtual void call(TFirst arg1, TSecond arg2);
		};

		// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.hxx
		__forceinline void _fire(TFirst arg1, TSecond arg2)
		{
			m_slots.m_ptrAndInt &= ~(hkUlong)hkPtrAndInt::CHANGE_PENDING;
			m_slots.m_ptrAndInt |= hkPtrAndInt::WALK_IN_PROGRESS;

			hkPtrAndInt* prev = &m_slots;
			for (hkSlot* slot = m_slots.getPtr(); slot != 0; )
			{
				hkSlot* next = slot->getNext();
				if (slot->hasNoSubscription())
				{
					delete slot;
					prev->setPtr(next);
				}
				else
				{
					((Slot*)slot)->call(arg1, arg2);
					if (slot->hasNoSubscription())
					{
						delete slot;
						prev->setPtr(next);
					}
					else
					{
						prev = &slot->m_next;
					}
				}
				slot = next;
			}

			m_slots.m_ptrAndInt &= ~(hkUlong)3;
		}

		hkPtrAndInt m_slots;
};

// src: PDB 1.10.155
class hknpBody
{
	public:
		hkTransformf m_transform;              // 0x00, centre of mass (local) in the w components
		char m_unknown040[0x28];               // 0x40
		hknpMotionId m_motionId;               // 0x68
		char m_unknown06c[0x24];               // 0x6c
};

// src: PDB 1.10.155
class hknpMotion
{
	public:
		hkVector4f m_centerOfMassAndMassFactor;   // 0x00
		char m_unknown010[0x70];                  // 0x10
};

// src: PDB 1.10.155
class hknpBodyManager
{
	public:
		char m_unknown000[0x10];                                  // 0x00
		hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;     // 0x10
		char m_unknown020[0xa8];                                  // 0x20
};

// src: PDB 1.10.155
class hknpMotionManager
{
	public:
		char m_unknown000[0x8];                                   // 0x00
		hkArray<hknpMotion, hkContainerHeapAllocator> m_motions;  // 0x08
		char m_unknown018[0x30];                                  // 0x18
};

// src: PDB 1.10.155
class hknpThreadSafetyCheck
{
	public:
		void acquireWriteAccess();
		void releaseWriteAccess();
		void acquireReadAccess();
		void releaseReadAccess();

		char m_unknown000[0x40];
};


struct hknpWriteAccessGuard
{
	hknpThreadSafetyCheck& m_check;
	hknpWriteAccessGuard(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireWriteAccess(); }
	~hknpWriteAccessGuard() { m_check.releaseWriteAccess(); }
};
struct hknpReadAccessGuard
{
	hknpThreadSafetyCheck& m_check;
	hknpReadAccessGuard(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
	~hknpReadAccessGuard() { m_check.releaseReadAccess(); }
};

// src: PDB 1.10.155
struct hknpWorldSignals
{
	char m_unknown000[0x88];                                  // 0x000
	hkSignal2<hknpWorld*, hknpBodyId> m_bodyChanged;          // 0x088 src: reasoned
	char m_unknown090[0x58];                                  // 0x090
};

// src: PDB 1.10.155
class hknpWorld : public hkReferencedObject
{
	public:
		enum PivotLocation
		{
			PIVOT_BODY_POSITION = 0,     // src: reasoned
			PIVOT_CENTER_OF_MASS = 1     // src: reasoned
		};

		void setBodyOrientation(hknpBodyId bodyId, const hkQuaternionf& orientation, PivotLocation pivot, hknpActivationBehavior::Enum activationBehavior);

	protected:
		void updateMotionAndAttachedBodiesAfterModifyingTransform(hknpBodyId bodyId, const hkQuaternionf* orientation, PivotLocation pivot, hknpActivationBehavior::Enum activationBehavior);

	public:
		hknpBodyManager m_bodyManager;                      // 0x010
		hknpMotionManager m_motionManager;                  // 0x0d8
		char m_unknown120[0x390];                           // 0x120
		hknpWorldSignals m_signals;                         // 0x4b0
		char m_unknown598[0xf8];                            // 0x598
		hknpThreadSafetyCheck m_threadSafetyCheck;          // 0x690
};

// src: PC_PDB_2019 0x1414b2f90
void hknpWorld::setBodyOrientation(hknpBodyId bodyId, const hkQuaternionf& orientation, PivotLocation pivot, hknpActivationBehavior::Enum activationBehavior)
{
	hknpWriteAccessGuard guard(m_threadSafetyCheck);
	{
		hknpReadAccessGuard readGuard(m_threadSafetyCheck);
	}
	hknpBody& body = m_bodyManager.m_bodies[bodyId.m_value];

	hkRotationf orientationMatrix;
	orientationMatrix.set(orientation);

	hkTransformf transform;
	transform = body.m_transform;
	if (!transform.getRotation().isApproximatelyEqualSimd(orientationMatrix, hkSimdFloat32::getConstant<HK_QUADREAL_EPS>()))
	{
		transform.setRotation(orientationMatrix);

		if (pivot == PIVOT_CENTER_OF_MASS)
		{
			const hknpMotionId motionId = body.m_motionId;
			const hknpMotion* motion;
			{
				hknpReadAccessGuard motionGuard(m_threadSafetyCheck);
				motion = &m_motionManager.m_motions[motionId.m_value];
			}
			hkVector4f massCenterLocal;
			const hkSimdFloat32 massCenterX = body.m_transform.getColumn<0>().getComponent<3>(); // Q14: first local centre-of-mass component, kept for the bytes (the PDB lists no such local); without the three, 597 B as well but two vector registers swap
			const hkSimdFloat32 massCenterY = body.m_transform.getColumn<1>().getComponent<3>(); // Q14: second local centre-of-mass component, kept for the bytes (the PDB lists no such local)
			const hkSimdFloat32 massCenterZ = body.m_transform.getColumn<2>().getComponent<3>(); // Q14: third local centre-of-mass component, kept for the bytes (the PDB lists no such local)
			massCenterLocal.set(massCenterX, massCenterY, massCenterZ, massCenterZ);

			hkVector4f massCenterPostRotationWorldSpace;
			massCenterPostRotationWorldSpace.setTransformedPos(transform, massCenterLocal);
			massCenterPostRotationWorldSpace.sub(motion->m_centerOfMassAndMassFactor);
			transform.getTranslation().sub(massCenterPostRotationWorldSpace);
		}

		// The w components of the body transform hold the local centre of mass: keep them.
		hkTransformf newTransform; // Q14: spliced transform holding the new axes with the body's own fourth components, kept for the bytes (the PDB lists no such local); written directly into the body 597 B as well but the stores schedule differently, splicing into the copied transform instead 629 B
		newTransform.getColumn(1).setXYZ_W(transform.getColumn<1>(), body.m_transform.getColumn<1>());
		newTransform.getColumn(2).setXYZ_W(transform.getColumn<2>(), body.m_transform.getColumn<2>());
		newTransform.getColumn(3).setXYZ_W(transform.getColumn<3>(), body.m_transform.getColumn<3>());
		newTransform.getColumn(0).setXYZ_W(transform.getColumn<0>(), body.m_transform.getColumn<0>());
		body.m_transform = newTransform;

		updateMotionAndAttachedBodiesAfterModifyingTransform(bodyId, &orientation, pivot, activationBehavior);
		m_signals.m_bodyChanged._fire(this, bodyId);
	}
}
}   // namespace f4m_1414b2f90
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
