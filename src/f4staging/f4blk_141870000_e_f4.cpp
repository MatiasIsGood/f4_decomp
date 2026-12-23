// src/f4staging/f4blk_141870000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x14187e230
namespace f4m_14187e230 {
class hkMonitorStream;
extern hkThreadLocalData<hkMonitorStream *> DAT_145b02f18;
extern const char DAT_142c630d0[];
extern const char DAT_142dcc638[];
class hkMonitorStream {
public:
    struct Command { const char *m_command; };
    struct TimerCommand : Command {
        unsigned m_time0, m_time1;
    };
    hkPadSpu<char *> m_start, m_end, m_capacity, m_capacityMinus16;
    hkBool m_isBufferAllocatedOnTheHeap;
    static hkMonitorStream &getInstance() {
        return *DAT_145b02f18.getData();
    }
    void timer(const char *label) {
        if (m_end < m_capacityMinus16) {
            TimerCommand *command = reinterpret_cast<TimerCommand *>(m_end.val());
            command->m_command = label;
            command->m_time0 = static_cast<unsigned>(__rdtsc());
            m_end = reinterpret_cast<char *>(command + 1);
        }
    }
};

extern int FUN_1416ddfb0(int id, const char *description, const char *file, int line);

class hkbRigidBodyHandle;

class hkbSpatialQueryInterface {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void getNearbyRigidBodies(const hkVector4f &sensorPosWS, float maxDistance, unsigned collisionFilterInfo,
                                      hkArray<hkReferencedObject *> &rbsOut) const = 0;
    virtual void markForRead() const;
    virtual void unmarkForRead() const;
};

class hkbPhysicsInterfaceBase {
public:
    virtual void p0();
    char m_padP[8];
};

class hkbPhysicsInterface : public hkbPhysicsInterfaceBase, public hkbSpatialQueryInterface {
};

class hkbCharacter {
public:
    char m_pad[0x90];
    hkbSpatialQueryInterface *m_spatialQueryInterface;
    virtual void getNearbyRigidBodies(const hkVector4f &sensorPosWS, float maxDistance, hkbPhysicsInterface *physicsInterface,
                                      hkArray<hkReferencedObject *> &rigidBodies, unsigned collisionFilterInfo,
                                      bool excludeThisCharacter, bool inCharactersOnly);
private:
    void filterRigidBodyResults(hkbPhysicsInterface *physicsInterface, hkArray<hkReferencedObject *> &rbsInOut, bool excludeThisCharacter, bool inCharactersOnly);
};

// src: PC_PDB_2019 0x14187e230
void hkbCharacter::getNearbyRigidBodies(const hkVector4f &sensorPosWS, float maxDistance, hkbPhysicsInterface *physicsInterface,
                                        hkArray<hkReferencedObject *> &rigidBodies, unsigned collisionFilterInfo,
                                        bool excludeThisCharacter, bool inCharactersOnly) {
    hkbSpatialQueryInterface *query = m_spatialQueryInterface ? m_spatialQueryInterface : physicsInterface;
    if (query) {
        hkMonitorStream::getInstance().timer("Ttget nearby bodies");
        query->markForRead();
        query->getNearbyRigidBodies(sensorPosWS, maxDistance, collisionFilterInfo, rigidBodies);
        query->unmarkForRead();
        filterRigidBodyResults(physicsInterface, rigidBodies, excludeThisCharacter, inCharactersOnly);
        hkMonitorStream::getInstance().timer(DAT_142c630d0);
        return;
    }
    char text[512];
    hkErrStream stream(text, sizeof(text));
    stream << DAT_142dcc638;
    FUN_1416ddfb0(0xabbabf12, text, "Character\\hkbCharacter.cpp", 102);
}
}   // namespace f4m_14187e230

// @f4 0x14187e500
namespace f4m_14187e500 {
class hkbCharacter;
class hkbGeneratorOutput;
class hkbRagdollDriver;
class hkbRagdollInterface;
class hkbCharacterControllerDriver;
class hkbFootIkDriver;
class hkbHandIkDriver;
class hkbDockingDriver;
class hkbCharacterSetup;
class hkbProjectData;
class hkbAnimationBindingSet;
class hkbSpatialQueryInterface;
class hkaBoneAttachment;
class hkbEventQueue;
class hkbProjectAssetManager;

class hkbBindable : public hkReferencedObject
{
};

class hkbNode : public hkbBindable
{
};

class hkbGenerator : public hkbNode
{
};

class hkbBehaviorGraph : public hkbGenerator
{
};

class hkbWorldListener
{
public:
    virtual ~hkbWorldListener() {}                                                                  // 00
    virtual void characterAddedCallback(hkbCharacter* character) {}                                 // 08
    virtual void characterRemovedCallback(hkbCharacter* character) {}                               // 10
    // src: reasoned name (called when a character's behavior graph is replaced, with the old graph)
    virtual void behaviorChangedCallback(hkbCharacter* character, hkbBehaviorGraph* oldBehavior) {}   // 18
};

class hkbWorld
{
public:
    const hkArray<hkbWorldListener*, hkContainerHeapAllocator>& getListeners() const;
};

class hkbCharacter : public hkReferencedObject
{
public:
    void setBehavior(hkbBehaviorGraph* newBehavior);

private:
    void refreshOutput();

public:
    hkArray<hkbCharacter*, hkContainerHeapAllocator> m_nearbyCharacters;   // 10
    hkUlong m_userData;                                                    // 20
    hkInt16 m_currentLod;                                                  // 28
    hkInt16 m_numTracksInLod;                                              // 2a
    hkbGeneratorOutput* m_generatorOutput;                                 // 30
    hkStringPtr m_name;                                                    // 38
    hkRefPtr<hkbRagdollDriver> m_ragdollDriver;                            // 40
    hkRefPtr<hkbRagdollInterface> m_ragdollInterface;                      // 48
    hkRefPtr<hkbCharacterControllerDriver> m_characterControllerDriver;    // 50
    hkRefPtr<hkbFootIkDriver> m_footIkDriver;                              // 58
    hkRefPtr<hkbHandIkDriver> m_handIkDriver;                              // 60
    hkRefPtr<hkbDockingDriver> m_dockingDriver;                            // 68
    hkRefPtr<hkReferencedObject> m_aiControlDriver;                        // 70
    hkRefPtr<hkbCharacterSetup> m_setup;                                   // 78
    hkRefPtr<hkbBehaviorGraph> m_behaviorGraph;                            // 80
    hkRefPtr<hkbProjectData> m_projectData;                                // 88
    hkRefPtr<hkbAnimationBindingSet> m_animationBindingSet;                // 90
    hkbSpatialQueryInterface* m_spatialQueryInterface;                     // 98
    hkbWorld* m_world;                                                     // a0
    hkArray<hkaBoneAttachment*, hkContainerHeapAllocator> m_boneAttachments;   // a8
    hkbEventQueue* m_eventQueue;                                           // b8
    void* m_characterLuaState;                                             // c0
    hkbProjectAssetManager* m_assetManager;                                // c8
    int m_capabilities;                                                    // d0
    int m_effectiveCapabilities;                                           // d4
};

// src: PC_PDB_2019 0x14187e500
void hkbCharacter::setBehavior(hkbBehaviorGraph* newBehavior)
{
    // Keep the old graph alive until the listeners have been told about the change.
    hkRefPtr<hkbBehaviorGraph> oldBehavior = m_behaviorGraph;
    m_behaviorGraph = newBehavior;

    if (m_world)
    {
        for (int i = 0; i < m_world->getListeners().getSize(); i++)
        {
            m_world->getListeners()[i]->behaviorChangedCallback(this, oldBehavior);
        }
    }

    refreshOutput();
}
}   // namespace f4m_14187e500

// @f4 0x14187e8a0
namespace f4m_14187e8a0 {
class hkbCharacter;
class hkbPhysicsInterface;
class hkbAttachmentManager;
class hkbBehaviorGraphInternalState;
class hkbWorld;

class hkbContext
{
public:
    hkbContext(hkbCharacter* character, hkbPhysicsInterface* physicsInterface = 0, hkbAttachmentManager* attachmentManager = 0);
    ~hkbContext();

private:
    char m_data[0x58];
};

class hkbWorldListener
{
public:
    virtual ~hkbWorldListener() {}
    virtual void characterAddedCallback(hkbCharacter* character) {}
    virtual void characterRemovedCallback(hkbCharacter* character) {}
    virtual void characterBehaviorChangedCallback(hkbCharacter* character, class hkbBehaviorGraph* oldBehavior) {}
    virtual void activeNodesChangedCallback(hkbCharacter* character) {}
    virtual void characterActivatedCallback(hkbCharacter* character) {}
};

class hkbWorld
{
public:
    const hkArray<hkbWorldListener*>& getListeners() const;
    hkbPhysicsInterface* getPhysicsInterface() const { return m_physicsInterface; }
    hkbAttachmentManager* getAttachmentManager() const { return m_attachmentManager; }

private:
    char m_pad[0xf0];
    hkbAttachmentManager* m_attachmentManager;
    hkbPhysicsInterface* m_physicsInterface;
};

class hkbBehaviorGraph
{
public:
    void activateWithInternalState(const hkbContext& context, const hkbBehaviorGraphInternalState& internalState);

    char m_pad[0x1aa];
    hkBool m_isActive;
};

class hkbCharacter
{
public:
    void activateWithInternalState(const hkbBehaviorGraphInternalState& internalState);
    void allocateOutput();
    __forceinline hkbPhysicsInterface* physOrNull() const { if (m_world == 0) return 0; return m_world->getPhysicsInterface(); }
    __forceinline hkbAttachmentManager* attOrNull() const { if (m_world == 0) return 0; return m_world->getAttachmentManager(); }

    char m_pad0[0x30];
    void* m_generatorOutput;
    char m_pad1[0x80 - 0x38];
    hkbBehaviorGraph* m_behaviorGraph;
    char m_pad2[0xa0 - 0x88];
    hkbWorld* m_world;
};

// src: PC_PDB_2019 0x14187e8a0
void hkbCharacter::activateWithInternalState(const hkbBehaviorGraphInternalState& internalState)
{
    if (m_behaviorGraph && !m_behaviorGraph->m_isActive)
    {
        hkbContext context(this, physOrNull(), attOrNull());
        m_behaviorGraph->activateWithInternalState(context, internalState);

        hkbWorld* world = m_world;
        if (world)
        {
            for (int i = 0; i < world->getListeners().getSize(); ++i)
            {
                world->getListeners()[i]->characterActivatedCallback(this);
            }
        }
    }
    if (!m_generatorOutput)
    {
        allocateOutput();
    }
}
}   // namespace f4m_14187e8a0

// @f4 0x14187ebb0
namespace f4m_14187ebb0 {
// src: PC_PDB_2019 0x14187ebb0

class __declspec(align(4)) hkbEvent {
public:
	int m_id;
	int m_padding;
	__int64 m_data;
	void* m_sender;
	hkbEvent(const hkbEvent& other) : m_id(other.m_id), m_data(other.m_data), m_sender(other.m_sender) {}
};

class hkbCharacter;
class hkbContext;
class hkbPhysicsInterface;
class hkbAttachmentManager;
class hkbBehaviorGraph;

class hkbContext {
public:
	hkbContext(hkbCharacter*, hkbPhysicsInterface*, hkbAttachmentManager*) throw();
	~hkbContext() throw();
	char m_storage[0x60];
};

class hkbNode {
public:
	virtual void slot0() = 0;
	virtual void slot1() = 0;
	virtual void slot2() = 0;
	virtual void slot3() = 0;
	virtual void slot4() = 0;
	virtual void slot5() = 0;
	virtual void slot6() = 0;
	virtual void slot7() = 0;
	virtual void slot8() = 0;
	virtual void handleEvent(const hkbContext&, hkbEvent) = 0;
};

class hkbBehaviorGraph : public hkbNode {
public:
	char m_padding[0x1aa - 8];
	bool m_active;
};

class hkbProjectData {
public:
	char m_padding[0xf0];
	void* m_attachmentManager;
	void* m_physicsInterface;
};

class hkbCharacter {
public:
	char m_padding[128];
	hkbBehaviorGraph* m_behaviorGraph;
	char m_padding2[160 - 136];
	hkbProjectData* m_projectData;

	void handleEvent(hkbEvent e);
};

void hkbCharacter::handleEvent(hkbEvent e) {
	if (!m_behaviorGraph || !m_behaviorGraph->m_active)
		return;

	hkbProjectData* project = m_projectData;
	hkbPhysicsInterface* physics = nullptr;
	hkbAttachmentManager* attachment = nullptr;
	if (project) {
		attachment = static_cast<hkbAttachmentManager*>(project->m_attachmentManager);
		physics = static_cast<hkbPhysicsInterface*>(project->m_physicsInterface);
	}

	hkbContext context(this, physics, attachment);
	m_behaviorGraph->handleEvent(context, e);
}
}   // namespace f4m_14187ebb0
