// src/f4staging/f4blk_1414b0000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "hkAabb16.h"
#include <intrin.h>

// @f4 0x1414be430
namespace f4m_1414be430 {
// src: PC_PDB_2019 0x1414be430

struct hknpBodyId { unsigned int m_serialAndIndex; };

class hknpThreadSafetyCheck
{
public:
	void acquireWriteAccess();
	void releaseWriteAccess();
	void acquireReadAccess();
	void releaseReadAccess();
};

class hknpBodyManager
{
	friend class hknpWorld;
protected:
	void clearPendingAddLists();
public:

	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* unk38;
	void* unk40;
	void* unk48;
	void* unk50;
	void* unk58;
	void* unk60;
	void* unk68;
	void* unk70;
	void* unk78;
	void* unk80;
	void* unk88;
	void* unk90;
	void* unk98;
	void* unkA0;
	hkArray<hknpBodyId, hkContainerHeapAllocator> m_bodiesToAddAsActive;
	hkArray<hknpBodyId, hkContainerHeapAllocator> m_bodiesToAddAsInactive;
};

class hknpWorld : public hkReferencedObject
{
public:
	enum AdditionMode { START_DEACTIVATED = 0, DEFAULT_ADDITION = 1 };
	enum AdditionFlagsEnum { ACTIVATE_NEW_BODIES = 1 };
	typedef hkFlags<AdditionFlagsEnum, unsigned char> AdditionFlags;

	void addBodies(const hknpBodyId* ids, int numIds, AdditionMode mode, AdditionFlags flags);
	void commitAddBodies();

	hknpBodyManager m_bodyManager;
	void* unkC8;
	char unkD0;
	hknpThreadSafetyCheck& GetCheck() { return *(hknpThreadSafetyCheck*)((char*)this + 0x690); }
};

struct WriteScope
{
	__forceinline WriteScope(hknpThreadSafetyCheck& c) : m_check(&c) { m_check->acquireWriteAccess(); }
	__forceinline ~WriteScope() { m_check->releaseWriteAccess(); }
	hknpThreadSafetyCheck* m_check;
};

void hknpWorld::commitAddBodies()
{
	WriteScope ws(GetCheck());
	GetCheck().acquireReadAccess();
	GetCheck().releaseReadAccess();
	if (m_bodyManager.m_bodiesToAddAsActive.getSize())
		addBodies(m_bodyManager.m_bodiesToAddAsActive.begin(), m_bodyManager.m_bodiesToAddAsActive.getSize(), DEFAULT_ADDITION, AdditionFlags(0));
	if (m_bodyManager.m_bodiesToAddAsInactive.getSize())
		addBodies(m_bodyManager.m_bodiesToAddAsInactive.begin(), m_bodyManager.m_bodiesToAddAsInactive.getSize(), DEFAULT_ADDITION, AdditionFlags(1));
	m_bodyManager.clearPendingAddLists();
}
}   // namespace f4m_1414be430

// @f4 0x1414be4e0
namespace f4m_1414be4e0 {
extern unsigned long DAT_145b02f18;   // hkMonitorStream TLS slot
extern const char DAT_142dbb578;      // game's "TtFireBodyRemoved" monitor string (.rdata)
extern const char DAT_142c630d0;      // game's trailing monitor payload object (.rdata)


struct hknpBodyId
{
    unsigned int m_serialAndIndex;
};

struct hknpMotionId
{
    unsigned int m_serialAndIndex;
};

namespace hknpActivationMode
{
    enum Enum
    {
        KEEP_DEACTIVATED = 0,
        ACTIVATE = 1
    };
}

class hknpBody
{
public:
    float m_transform[16];
    enum FlagsEnum
    {
        IS_STATIC = 0x1,
        IS_ACTIVE = 0x8
    };

    hkFlags<FlagsEnum, hkUint32> m_flags;
    hkUint32 m_collisionFilterInfo;
    const void* m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id;
    hknpBodyId m_nextAttachedBodyId;
    hknpMotionId m_motionId;
    hkUint32 m_broadPhaseId;
    hkUint8 m_unk70[0x20];
    hkBool32 isStatic() const { return m_flags.anyIsSet(IS_STATIC); }
    hkBool32 isActive() const { return m_flags.anyIsSet(IS_ACTIVE); }
    bool isStaticB() const { return m_flags.anyIsSet(IS_STATIC) != 0; }
    bool isActiveB() const { return m_flags.anyIsSet(IS_ACTIVE) != 0; }
    hkBool32 isAddedToWorld() const { return m_broadPhaseId != 0xffffffff; }
    bool isAddedToWorldB() const { return m_broadPhaseId != 0xffffffff; }
    hkBool isStaticH() const { return m_flags.anyIsSet(IS_STATIC) != 0; }
    hkBool isActiveH() const { return m_flags.anyIsSet(IS_ACTIVE) != 0; }
    hkBool isStaticOrActiveH() const { return m_flags.anyIsSet(IS_STATIC | IS_ACTIVE) != 0; }
    hkBool isAddedToWorldH() const { return m_broadPhaseId != 0xffffffff; }
    hkBool32 isAddedToWorldInc() const { return m_broadPhaseId + 1; }
};

namespace hknpBSBroadPhaseConfigUtil
{
    unsigned char getBroadphaseLayerAsActive(const hknpBody& body);
}

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();

    hkUint64 m_unk00;
};

class hknpDeactivationManager
{
public:
    void markBodyForActivation(hknpBodyId bodyId);
};

class hknpBroadPhase
{
public:
    virtual ~hknpBroadPhase();
    virtual void addBodies(const hknpBodyId* ids, int numIds, hknpBody* bodies);
    virtual void removeBodies(const hknpBodyId* ids, int numIds, hknpBody* bodies);
};

class hkMonitorStream
{
public:
    struct TimerCommand
    {
        const char* m_commandAndMonitor;
        hkUint32 m_time0;
        hkUint32 m_time1;
    };

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
};

class hkSlot
{
public:
    virtual ~hkSlot();
    virtual bool matchMethod(const void* method, int size);
    virtual void call(class hknpWorld* world, hknpBodyId bodyId);

    hkUlong m_next;
};

struct hknpScheduledBodyChange
{
    hknpBodyId m_bodyId;
    hkFlags<int, hkUint16> m_scheduledBodyFlags;
    hkUint16 m_unk06;
    int m_pendingAddIndex;
};

class hknpWorld
{
public:
    void removeBodies(const hknpBodyId* bodyIds, int numBodies, hknpActivationMode::Enum activationMode);
    void activateBodiesInAabb(const hkAabb16& aabb, unsigned int collisionFilterInfo, unsigned char broadPhaseLayer);

protected:
    void unregisterBodyAtActiveList(hknpBody* body);

public:
    hkUint64 m_unk00[4];
    hkArray<hknpBody> m_bodies;                                    // m_bodyManager.m_bodies
    hkUint8 m_unk30[0x68];
    hkArray<hknpScheduledBodyChange> m_scheduledBodyChanges;      // m_bodyManager
    hkArray<int> m_scheduledBodyChangeIndices;                     // m_bodyManager
    hkArray<hknpBodyId> m_bodiesToAddAsActive;                     // m_bodyManager
    hkArray<hknpBodyId> m_bodiesToAddAsInactive;                   // m_bodyManager
    hkUint8 m_unkd8[0xa0];
    hknpBroadPhase* m_broadPhase;
    hkUint8 m_unk180[0x318];
    hkUint8 m_deactivationEnabled;
    hknpDeactivationManager* m_deactivationManager;
    hkUint8 m_unk4a8[0x38];
    hkUlong m_bodyRemovedSlots;                                        // m_signals.m_bodyRemoved
    hkUint8 m_unk4e8[0x1a8];
    hknpThreadSafetyCheck m_threadSafetyCheck;
};

class hknpWorldEx : public hknpWorld
{
public:
    void removeActiveMotionIfNoAddedBodies(hknpMotionId motionId);
};

// src: PC_PDB_2019 0x1414be4e0
void hknpWorld::removeBodies(const hknpBodyId* bodyIds, int numBodies, hknpActivationMode::Enum activationMode)
{
    struct WriteGuard {
        hknpThreadSafetyCheck* check;
        WriteGuard(hknpThreadSafetyCheck* c) : check(c) { check->acquireWriteAccess(); check->acquireReadAccess(); check->releaseReadAccess(); check->acquireReadAccess(); check->releaseReadAccess(); }
        ~WriteGuard() { check->acquireReadAccess(); check->releaseReadAccess(); check->releaseWriteAccess(); }
    };
    WriteGuard guard(&m_threadSafetyCheck);

    int numRemovedFromBroadPhase = 0;
    for (int i = 0; i < numBodies; i++)
    {
        hknpBodyId bodyId = bodyIds[i];
        int changeIndex = m_scheduledBodyChangeIndices[bodyId.m_serialAndIndex];
        if (changeIndex != 0x7fffffff)
        {
            hknpScheduledBodyChange& change = m_scheduledBodyChanges[changeIndex];
            if (change.m_scheduledBodyFlags.anyIsSet(5))
            {
                hkArray<hknpBodyId>& list = change.m_scheduledBodyFlags.anyIsSet(1) ? m_bodiesToAddAsActive : m_bodiesToAddAsInactive;
                int last = list.getSize() - 1;
                int index = change.m_pendingAddIndex;
                if (index != last)
                {
                    hknpBodyId lastId = list[last];
                    m_scheduledBodyChanges[m_scheduledBodyChangeIndices[lastId.m_serialAndIndex]].m_pendingAddIndex = index;
                    list[index] = lastId;
                }
                list.popBack();
                change.m_pendingAddIndex = 0x7fffffff;
                change.m_scheduledBodyFlags.clear(5);
                continue;
            }
        }

        hknpBody& body = m_bodies[bodyId.m_serialAndIndex];
        if (!body.isAddedToWorldInc())
            continue;

        numRemovedFromBroadPhase++;

        if (m_bodyRemovedSlots & ~hkUlong(3))
        {
            hkMonitorStream& stream = *static_cast<hkMonitorStream*>(TlsGetValue(DAT_145b02f18));
            if (stream.m_end < stream.m_capacityMinus16)
            {
                hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(stream.m_end);
                h->m_commandAndMonitor = &DAT_142dbb578;
                h->m_time0 = hkUint32(__rdtsc());
                stream.m_end = reinterpret_cast<char*>(h + 1);
            }

            m_bodyRemovedSlots &= ~hkUlong(2);
            m_bodyRemovedSlots |= 1;
            hkUlong* prevNext = &m_bodyRemovedSlots;
            for (hkSlot* slot = reinterpret_cast<hkSlot*>(m_bodyRemovedSlots & ~hkUlong(3)); slot; )
            {
                hkSlot* next = reinterpret_cast<hkSlot*>(slot->m_next & ~hkUlong(3));
                if (hkUint32(slot->m_next) & 3)
                {
                    delete slot;
                    *prevNext = hkUlong(*prevNext & 3) | hkUlong(next);
                }
                else
                {
                    slot->call(this, bodyId);
                    if (hkUint32(slot->m_next) & 3)
                    {
                        delete slot;
                        *prevNext = hkUlong(*prevNext & 3) | hkUlong(next);
                    }
                    else
                    {
                        prevNext = &slot->m_next;
                    }
                }
                slot = next;
            }
            m_bodyRemovedSlots &= ~hkUlong(3);

            if (stream.m_end < stream.m_capacityMinus16)
            {
                hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(stream.m_end);
                h->m_commandAndMonitor = &DAT_142c630d0;
                h->m_time0 = hkUint32(__rdtsc());
                stream.m_end = reinterpret_cast<char*>(h + 1);
            }
        }

        hkUint32 rawFlags = body.m_flags.get(0xffffffff);
        union { hkUint32 m_all; hkUint8 m_bytes[4]; } sel;
        sel.m_all = rawFlags & 9;
        hkUint8 masked = sel.m_bytes[0];
        if (!masked)
        {
            if (m_deactivationEnabled != masked)
                m_deactivationManager->markBodyForActivation(bodyId);
        }
        else if (rawFlags & 1)
        {
            if (activationMode == hknpActivationMode::ACTIVATE)
                activateBodiesInAabb(body.m_aabb, body.m_collisionFilterInfo, hknpBSBroadPhaseConfigUtil::getBroadphaseLayerAsActive(body));
        }
        else
        {
            unregisterBodyAtActiveList(&body);
        }
    }

    if (numRemovedFromBroadPhase > 0)
        m_broadPhase->removeBodies(bodyIds, numBodies, m_bodies.begin());

    for (int i = 0; i < numBodies; i++)
    {
        hknpBody& body = m_bodies[bodyIds[i].m_serialAndIndex];
        body.m_broadPhaseId = 0xffffffff;
        hkUint32* fp = reinterpret_cast<hkUint32*>(&body.m_flags);
        hkUint32 f = *fp;
        f ^= (f & 0x40000u);
        f |= 0x400u;
        *fp = f;
        static_cast<hknpWorldEx*>(this)->removeActiveMotionIfNoAddedBodies(body.m_motionId);
    }

}
}   // namespace f4m_1414be4e0

// @f4 0x1414be860
namespace f4m_1414be860 {
// Havok dynamics world (Physics2012/Dynamics/World/hknpWorld.cpp): destroying bodies
// that were created by the world.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

extern const char DAT_142c630d0[];   // "Et"
extern const char DAT_142dbb590[];   // "TtFireBodyDestroyed"
extern unsigned char DAT_14382a1de;  // hknpBody::s_isShapeReferenceCountingEnabled
extern unsigned DAT_145b02f18;       // hkMonitorStream__m_instance.m_slotID

class hknpWorld;
class hknpBody;
class hknpMotion;
class hknpShape;
class hknpShapeSignals;
class hknpShapeManager;
class hknpMotionManager;
class hknpDeactivationManager;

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
struct hknpSolverIdDiscriminant;
typedef hkHandle<unsigned int, 2147483647, hknpSolverIdDiscriminant> hknpSolverId;

// src: PDB 1.10.155
struct hknpActivationMode
{
	enum Enum
	{
		KEEP_DEACTIVATED = 0x0,
		ACTIVATE = 0x1
	};
};

// src: PDB 1.10.155
struct hknpCollisionFlags : hkFlags<void, int>
{
	enum Enum
	{
		USER_FLAG_3 = 0x80000,
		MASK_INTERNAL_BODY_FLAGS = 0xF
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
		hkUint32 getInt() const { return hkUint32(m_ptrAndInt) & 3; }
		void setPtr(const hkSlot* slot) { m_ptrAndInt = hkUlong(getInt()) | (hkUlong)slot; }

		hkUlong m_ptrAndInt;
};

// src: PDB 1.10.155
class hkSlot
{
	public:
		virtual ~hkSlot() {}
		virtual hkBool32 matchMethod(const void* methodData, int methodLength) const = 0;

		hkSlot* getNext() const { return m_next.getPtr(); }
		hkBool32 hasNoSubscription() const { return m_next.getInt() != 0; }

		hkPtrAndInt m_next;   // 0x08
		void* m_object;       // 0x10
};

// src: PDB 1.10.155 (Common/Base/Monitor/hkMonitorStream.h)
class hkMonitorStream
{
	public:
		struct TimerCommand
		{
			const char* m_commandAndMonitor;   // 0x00
			unsigned int m_time0;              // 0x08
			unsigned int m_time1;              // 0x0c
		};

		static hkMonitorStream* getInstance() { return (hkMonitorStream*)TlsGetValue(DAT_145b02f18); }

		char* getEnd() const { return m_end; }
		char* getCapacityMinus16() const { return m_capacityMinus16; }
		void setEnd(char* end) { m_end = end; }

		char* m_start;             // 0x00
		char* m_end;               // 0x08
		char* m_capacity;          // 0x10
		char* m_capacityMinus16;   // 0x18
};

// src: PDB 1.10.155
template <typename ARG1, typename ARG2>
class hkSignal2
{
	public:
		class Slot : public hkSlot
		{
			public:
				virtual void call(ARG1 arg1, ARG2 arg2);
		};

		__forceinline void _fire(ARG1 arg1, ARG2 arg2)
		{
			if (m_slots.getPtr() == 0)
				return;

			hkMonitorStream& mStream = *hkMonitorStream::getInstance();

			if (mStream.getEnd() < mStream.getCapacityMinus16())
			{
				hkMonitorStream::TimerCommand* command = (hkMonitorStream::TimerCommand*)mStream.getEnd();
				command->m_commandAndMonitor = DAT_142dbb590;
				command->m_time0 = (unsigned int)__rdtsc();
				mStream.setEnd((char*)&command[1]);
			}

			m_slots.m_ptrAndInt &= ~(hkUlong)hkPtrAndInt::CHANGE_PENDING;
			m_slots.m_ptrAndInt |= hkPtrAndInt::WALK_IN_PROGRESS;

			hkPtrAndInt* prev = &m_slots;
			hkSlot* slot = m_slots.getPtr();
			if (slot != 0)
			{
				do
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
				while (slot != 0);
			}

			m_slots.m_ptrAndInt &= ~(hkUlong)3;

			if (mStream.getEnd() < mStream.getCapacityMinus16())
			{
				hkMonitorStream::TimerCommand* endCommand = (hkMonitorStream::TimerCommand*)mStream.getEnd();
				endCommand->m_commandAndMonitor = DAT_142c630d0;
				endCommand->m_time0 = (unsigned int)__rdtsc();
				mStream.setEnd((char*)&endCommand[1]);
			}
		}

		hkPtrAndInt m_slots;
};

// src: PDB 1.10.155
class hknpShape : public hkReferencedObject
{
	public:
		virtual int getType();
		virtual int calcSize();
		virtual void calcAabb(const hkTransformf* transform, void* aabb);
		virtual hknpShapeSignals* getMutationSignals() const;
};

// src: PDB 1.10.155
class hknpBody
{
	public:
		hkTransformf m_transform;              // 0x00
		hknpCollisionFlags m_flags;            // 0x40
		unsigned int m_collisionFilterInfo;    // 0x44
		const hknpShape* m_shape;              // 0x48
		char m_unknown050[0x10];               // 0x50
		hknpBodyId m_id;                       // 0x60
		hknpBodyId m_nextAttachedBodyId;       // 0x64
		hknpMotionId m_motionId;               // 0x68
		char m_unknown06c[0x24];               // 0x6c
};

// src: PDB 1.10.155
class hknpMotion
{
	public:
		hkVector4f m_centerOfMassAndMassFactor;   // 0x00
		hkQuaternionf m_orientation;              // 0x10
		hkHalf m_inverseInertia[4];               // 0x20
		hknpBodyId m_firstAttachedBodyId;         // 0x28
		hknpSolverId m_solverId;                  // 0x2c
		char m_unknown030[0x50];                  // 0x30
};

// src: PDB 1.10.155
class hknpBodyManager
{
	public:
		enum
		{
			INVALID_BODY_INDEX = 0x7FFFFFFF
		};

		// src: PDB 1.10.155
		struct ScheduledBodyChange
		{
			enum ScheduledBodyFlagsEnum
			{
				ADD_ACTIVE = 0x1,
				ADD_INACTIVE = 0x4,
				REBUILD_MASS_PROPERTIES = 0x8,
				REMOVE = 0x10,          // src: reasoned
				MOVED_STATIC = 0x20
			};

			hknpBodyId m_bodyId;                                              // 0x00
			hkFlags<ScheduledBodyFlagsEnum, unsigned short> m_scheduledBodyFlags; // 0x04
			unsigned int m_pendingAddIndex;                                   // 0x08

			void clear();
		};

		char m_unknown000[0x10];                                                 // 0x00
		hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;                    // 0x10
		char m_unknown020[0x3c];                                                 // 0x20
		unsigned int m_numMarkedBodies;                                          // 0x5c
		char m_unknown060[0x28];                                                 // 0x60
		hkArray<ScheduledBodyChange, hkContainerHeapAllocator> m_scheduledBodyChanges;  // 0x88
		hkArray<unsigned int, hkContainerHeapAllocator> m_scheduledBodyChangeIndices;   // 0x98
		char m_unknown0a8[0x20];                                                 // 0xa8
};

// src: PDB 1.10.155
class hknpMotionManager
{
	public:
		void removeActiveMotion(hknpMotion& motion, hknpMotionId motionId);

		char m_unknown000[0x8];                                             // 0x00
		hkArray<hknpMotion, hkContainerHeapAllocator> m_motions;            // 0x08
		char m_unknown018[0x30];                                            // 0x18
};

// src: PDB 1.10.155
class hknpShapeManager
{
	public:
		void deregisterBodyWithMutableShape(hknpBody& body);

		char m_unknown000[0x80];
};

// src: PDB 1.10.155
class hknpDeactivationManager
{
	public:
		void removeInvalidBodiesFromNewActivatedBodiesList();
};

// src: PDB 1.10.155
class hknpThreadSafetyCheck
{
	public:
		void acquireWriteAccess();
		void releaseWriteAccess();

		char m_unknown000[0x40];
};

// src: PDB 1.10.155
struct hknpWorldSignals
{
	char m_unknown000[0x38];                                        // 0x000
	hkSignal2<hknpWorld*, hknpBodyId> m_bodyDestroyed;              // 0x038
	char m_unknown040[0x120];                                       // 0x040
};

// src: PDB 1.10.155
class hknpWorld : public hkReferencedObject
{
	public:
		void destroyBodies(const hknpBodyId* bodyIds, int numBodies, hknpActivationMode::Enum activationMode);
		void removeBodies(const hknpBodyId* bodyIds, int numBodies, hknpActivationMode::Enum activationMode);

	protected:
		void removeBodyFromMotion(hknpBody* body);

	public:
		hknpBodyManager m_bodyManager;                      // 0x010
		hknpMotionManager m_motionManager;                  // 0x0d8
		char m_unknown120[0x380];                           // 0x120
		hknpDeactivationManager* m_deactivationManager;     // 0x4a0
		char m_unknown4a8[0x8];                             // 0x4a8
		hknpWorldSignals m_signals;                         // 0x4b0
		hknpShapeManager m_shapeManager;                    // 0x610
		hknpThreadSafetyCheck m_threadSafetyCheck;          // 0x690
};

// src: PC_PDB_2019 0x1414be860
class hknpWriteAccessScope
{
	public:
		__forceinline hknpWriteAccessScope(hknpThreadSafetyCheck* check) : m_check(check) { m_check->acquireWriteAccess(); }
		__forceinline ~hknpWriteAccessScope() { m_check->releaseWriteAccess(); }
		hknpThreadSafetyCheck* m_check;
};

void hknpWorld::destroyBodies(const hknpBodyId* bodyIds, int numBodies, hknpActivationMode::Enum activationMode)
{
	hknpWriteAccessScope accessScope(&m_threadSafetyCheck);
	removeBodies(bodyIds, numBodies, activationMode);

	for (int bodyIndex = 0; bodyIndex < numBodies; ++bodyIndex)
	{
		hknpBodyId bodyId = bodyIds[bodyIndex];
		hknpBody* body = &m_bodyManager.m_bodies[bodyId.m_value];

		// A body with a mutable shape is registered with the shape manager unless it
		// was flagged when it was registered.
		if (body->m_shape->getMutationSignals() != 0 && (body->m_flags.get() & hknpCollisionFlags::USER_FLAG_3) == 0)
		{
			m_shapeManager.deregisterBodyWithMutableShape(*body);
		}

		m_signals.m_bodyDestroyed._fire(this, bodyId);

		hknpMotionId motionId = body->m_motionId;
		if (motionId.m_value != 0)
		{
			hknpMotion* motion = &m_motionManager.m_motions[motionId.m_value];

			if (body->m_nextAttachedBodyId.m_value == bodyId.m_value && motion->m_solverId.isValid())
			{
				m_motionManager.removeActiveMotion(*motion, motionId);
			}

			removeBodyFromMotion(body);
		}

		body = &m_bodyManager.m_bodies[bodyId.m_value];
		body->m_flags.clear(hknpCollisionFlags::MASK_INTERNAL_BODY_FLAGS);

		const hknpShape* shape = body->m_shape;
		if (shape != 0 && DAT_14382a1de)
		{
			shape->removeReference();
		}

		unsigned int* changeIndex = &m_bodyManager.m_scheduledBodyChangeIndices[bodyId.m_value];
		hknpBodyManager::ScheduledBodyChange* change;
		if (*changeIndex != hknpBodyManager::INVALID_BODY_INDEX)
		{
			change = &m_bodyManager.m_scheduledBodyChanges[*changeIndex];
		}
		else
		{
			*changeIndex = m_bodyManager.m_scheduledBodyChanges.getSize();
			change = &m_bodyManager.m_scheduledBodyChanges.expandOne();
			change->clear();
			change->m_bodyId = bodyId;
		}

		change->m_scheduledBodyFlags.orWith(hknpBodyManager::ScheduledBodyChange::REMOVE);
		++m_bodyManager.m_numMarkedBodies;
	}

	m_deactivationManager->removeInvalidBodiesFromNewActivatedBodiesList();
}
}   // namespace f4m_1414be860
