// src/f4staging/f4blk_1418a0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1418a7060
namespace f4m_1418a7060 {
// src: PC_PDB_2019 0x1418a7060

extern "C" __declspec(dllimport) void* TlsGetValue(unsigned long);

extern unsigned DAT_145b02960;

// Container heap allocator singleton (hkContainerHeapAllocator::s_alloc). // src: PDB 1.10.155
struct AllocatorVTable
{
    void (*unk00)();
    void (*unk08)();
    void (*unk10)();
    void (*unk18)();
    void (*bufFree)(void* allocator, void* block, unsigned int byteCount);
};

struct HeapAllocator
{
    AllocatorVTable* vtable;
};

extern HeapAllocator DAT_14382a4d0;

template<typename T>
struct hkArrayBase
{
    T*        m_data;            // +00
    int       m_size;            // +08
    int       m_capacityAndFlags;// +0C
};

template<typename T>
struct hkLocalArray : hkArrayBase<T>  // src: PDB 1.10.155
{
    T*        m_localMemory;     // +10
    int       m_initialCapacity; // +18

    ~hkLocalArray();
};

struct hkLifoAllocator
{
    void*         pad0;          // +00
    void*         pad8;          // +08
    int           m_slabSize;    // +10
    void*         m_cur;         // +18
    void*         m_end;         // +20
    void*         m_firstNonLifoEnd; // +28
};

extern void FUN_141507190(hkLifoAllocator* allocator, char* ptr, int size);

template<>
hkLocalArray<float>::~hkLocalArray()  // src: PC_PDB_2019 0x1418a7060
{
    float* m_localMemory = this->m_localMemory;
    if (m_localMemory == this->m_data)
        this->m_size = 0;

    int v3 = (4 * this->m_initialCapacity + 127) & 0xFFFFFF80;
    hkLifoAllocator* allocator = (hkLifoAllocator*)TlsGetValue(DAT_145b02960);
    int alignedSize = (v3 + 15) & 0xFFFFFFF0;

    if (v3 > allocator->m_slabSize || (char*)m_localMemory + alignedSize != allocator->m_cur || allocator->m_firstNonLifoEnd == m_localMemory)
        FUN_141507190(allocator, (char*)m_localMemory, alignedSize);
    else
        allocator->m_cur = m_localMemory;

    int m_capacityAndFlags = this->m_capacityAndFlags;
    this->m_size = 0;

    if (m_capacityAndFlags >= 0)
    {
        DAT_14382a4d0.vtable->bufFree(&DAT_14382a4d0, this->m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 4);
    }

    this->m_data = nullptr;
    this->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_1418a7060

// @f4 0x1418a7160
namespace f4m_1418a7160 {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?addCharacterPropertyToRagdollRigidBodies@hkbRagdollUtils@@SAXPEAVhkbPhysicsInterface@@PEAVhkbCharacter@@GPEAHH@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuBehavior/Utilities/hkbUtilities.h -Gd -TP
// source: Havok/Behavior/Utilities/Physics/hkbRagdollUtils.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
template<class T0> class hkBitFieldBase;
template<class T0> struct hkBitFieldStorage;
template<class T0, class T1> class hkCachedHashMap;
template<class T0> class hkQueue;
template<class T0, class T1> class hkStorageStringMap;
template<class T0, class T1> class hkStringMap;
class hkBitField;
class hkCriticalSection;
class hkPseudoRandomGenerator;
struct hkStringMapOperations;
class hkaBoneAttachment;
class hkaMirroredSkeleton;
class hkaRaycastInterface;
class hkaSkeleton;
class hkaSkeletonMapper;
class hkbAnimationBindingSet;
class hkbAnimationBindingWithTriggers;
class hkbAssetBundle;
class hkbAssetLoader;
class hkbAttachmentManager;
class hkbBehaviorGraph;
class hkbBehaviorGraphData;
class hkbBindable;
class hkbCharacter;
class hkbCharacterController;
class hkbCharacterControllerDriver;
class hkbCharacterData;
class hkbCharacterSetup;
class hkbDockingDriver;
class hkbDockingTarget;
class hkbEvent;
class hkbEventBase;
class hkbEventPayload;
class hkbEventQueue;
class hkbFootIkDriver;
class hkbGenerateNodesJob;
class hkbGenerator;
class hkbGeneratorOutput;
class hkbGeneratorPartitionInfo;
class hkbGeneratorSyncInfo;
class hkbHandIkDriver;
class hkbNode;
struct hkbNodeInfo;
struct hkbNodePartitionInfo;
class hkbPhysicsInterface;
class hkbProjectAssetManager;
class hkbProjectData;
class hkbProjectStringData;
class hkbRagdollController;
class hkbRagdollDriver;
class hkbRagdollInterface;
class hkbRagdollUtils;
class hkbSceneModifier;
class hkbScriptAssetLoader;
class hkbSharedEventQueue;
class hkbSpatialQueryInterface;
class hkbStateListener;
class hkbStateMachine;
class hkbSymbolIdMap;
class hkbSymbolLinker;
class hkbTransitionEffect;
class hkbUnloadedAnimationListener;
class hkbVariableBindingSet;
class hkbVariableValueSet;
class hkbWorld;
struct hkbWorldEnums;
struct hkbWorldFromModelModeData;
class hkbWorldListener;
enum hkbNodeType {};
class hkbRagdollUtils
{
public:
	static void addCharacterPropertyToRagdollRigidBodies(hkbPhysicsInterface * physicsInterface, hkbCharacter * character, unsigned short propertyKey, int * rigidBodyIndices, int numRigidBodyIndices);
};
class hkaRaycastInterface
{
public:
	virtual ~hkaRaycastInterface();
};
class hkbSpatialQueryInterface : public hkaRaycastInterface
{
public:
};
class hkbPhysicsInterface : public hkReferencedObject, public hkbSpatialQueryInterface
{
public:
	virtual void createRagdollInterface();   // slot 4 (name from the exe vtable + PDB; signature not needed here)
	virtual void createCharacterController();   // slot 5 (name from the exe vtable + PDB; signature not needed here)
	virtual void createRagdollController();   // slot 6 (name from the exe vtable + PDB; signature not needed here)
	virtual void isRigidBodyInWorld();   // slot 7 (name from the exe vtable + PDB; signature not needed here)
	virtual void isCollisionEnabled();   // slot 8 (name from the exe vtable + PDB; signature not needed here)
	virtual void getGravity();   // slot 9 (name from the exe vtable + PDB; signature not needed here)
	virtual void step();   // slot 10 (name from the exe vtable + PDB; signature not needed here)
	virtual void endFrame();   // slot 11 (name from the exe vtable + PDB; signature not needed here)
	virtual void getRigidBodyCenterOfMassImpl();   // slot 12 (name from the exe vtable + PDB; signature not needed here)
	virtual void setRigidBodyTransformImpl();   // slot 13 (name from the exe vtable + PDB; signature not needed here)
	virtual void getRigidBodyTransformImpl();   // slot 14 (name from the exe vtable + PDB; signature not needed here)
	virtual void getRigidBodyFutureTransformImpl();   // slot 15 (name from the exe vtable + PDB; signature not needed here)
	virtual void getRigidBodyLocalFrameImpl();   // slot 16 (name from the exe vtable + PDB; signature not needed here)
	virtual void setRigidBodyLinearVelocityImpl();   // slot 17 (name from the exe vtable + PDB; signature not needed here)
	virtual void getRigidBodyLinearVelocityImpl();   // slot 18 (name from the exe vtable + PDB; signature not needed here)
	virtual void setRigidBodyAngularVelocityImpl();   // slot 19 (name from the exe vtable + PDB; signature not needed here)
	virtual void getRigidBodyAngularVelocityImpl();   // slot 20 (name from the exe vtable + PDB; signature not needed here)
	virtual void getRigidBodyTypeImpl();   // slot 21 (name from the exe vtable + PDB; signature not needed here)
	virtual void setRigidBodyTypeImpl();   // slot 22 (name from the exe vtable + PDB; signature not needed here)
	virtual void getRigidBodyCollisionFilterInfoImpl();   // slot 23 (name from the exe vtable + PDB; signature not needed here)
	virtual void setRigidBodyCollisionFilterInfoImpl();   // slot 24 (name from the exe vtable + PDB; signature not needed here)
	virtual void disableRigidBodyCollisionImpl();   // slot 25 (name from the exe vtable + PDB; signature not needed here)
	virtual void getRigidBodyPropertyImpl();   // slot 26 (name from the exe vtable + PDB; signature not needed here)
	virtual void setRigidBodyPropertyImpl(hkReferencedObject* rigidBody, unsigned short propertyKey, hkbCharacter* character);   // slot 27, name from hkbnpPhysicsInterface's vtable
};
class hkbCharacter : public hkReferencedObject
{
public:
	hkArray<hkbCharacter *,hkContainerHeapAllocator> m_nearbyCharacters;
	unsigned __int64 m_userData;
	short m_currentLod;
	short m_numTracksInLod;
	hkbGeneratorOutput* m_generatorOutput;
	hkStringPtr m_name;
	hkRefPtr<hkbRagdollDriver> m_ragdollDriver;
	hkRefPtr<hkbRagdollInterface> m_ragdollInterface;
	hkRefPtr<hkbCharacterControllerDriver> m_characterControllerDriver;
	hkRefPtr<hkbFootIkDriver> m_footIkDriver;
	hkRefPtr<hkbHandIkDriver> m_handIkDriver;
	hkRefPtr<hkbDockingDriver> m_dockingDriver;
	hkRefPtr<hkReferencedObject> m_aiControlDriver;
	hkRefPtr<hkbCharacterSetup> m_setup;
	hkRefPtr<hkbBehaviorGraph> m_behaviorGraph;
	hkRefPtr<hkbProjectData> m_projectData;
	hkRefPtr<hkbAnimationBindingSet> m_animationBindingSet;
	hkbSpatialQueryInterface* m_spatialQueryInterface;
	hkbWorld* m_world;
	hkArray<hkaBoneAttachment *,hkContainerHeapAllocator> m_boneAttachments;
	hkbEventQueue* m_eventQueue;
	void* m_characterLuaState;
	hkbProjectAssetManager* m_assetManager;
	int m_capabilities;
	int m_effectiveCapabilities;
};
class hkLocalFrame;
class hkaBone;
class hkaSkeleton : public hkReferencedObject
{
public:
    struct LocalFrameOnBone;
    struct Partition;
    // havok/source/animation/animation/rig/hkaskeleton.h:41  (size 0x10)
    struct LocalFrameOnBone
    {
        hkRefPtr<hkLocalFrame> m_localFrame;   // 0x0
        short m_boneIndex;   // 0x8
    };
    // havok/source/animation/animation/rig/hkaskeleton.h:57  (size 0x10)
    struct Partition
    {
        hkStringPtr m_name;   // 0x0
        short m_startBoneIndex;   // 0x8
        short m_numBones;   // 0xa
    };
    hkStringPtr m_name;   // 0x10
    hkArray<short,hkContainerHeapAllocator> m_parentIndices;   // 0x18
    hkArray<hkaBone,hkContainerHeapAllocator> m_bones;   // 0x28
    hkArray<hkQsTransformf,hkContainerHeapAllocator> m_referencePose;   // 0x38
    hkArray<float,hkContainerHeapAllocator> m_referenceFloats;   // 0x48
    hkArray<hkStringPtr,hkContainerHeapAllocator> m_floatSlots;   // 0x58
    hkArray<hkaSkeleton::LocalFrameOnBone,hkContainerHeapAllocator> m_localFrames;   // 0x68
    hkArray<hkaSkeleton::Partition,hkContainerHeapAllocator> m_partitions;   // 0x78
};
class hkaBone
{
public:
    hkStringPtr m_name;   // 0x0
    hkBool m_lockTranslation;   // 0x8
};
class hkbRagdollInterface : public hkReferencedObject
{
public:
	virtual void isInWorld();   // slot 4 (name from the exe vtable + PDB; signature not needed here)
	virtual void clone();   // slot 5 (name from the exe vtable + PDB; signature not needed here)
	virtual void scaleBy();   // slot 6 (name from the exe vtable + PDB; signature not needed here)
	virtual hkReferencedObject* getRigidBodyOfBone(int boneIndex);
	virtual void getConstraintOfBone();   // slot 8 (name from the exe vtable + PDB; signature not needed here)
	virtual void updateConstraints();   // slot 9 (name from the exe vtable + PDB; signature not needed here)
	virtual const hkaSkeleton* getSkeleton();
};
void hkbRagdollUtils::addCharacterPropertyToRagdollRigidBodies(hkbPhysicsInterface * physicsInterface, hkbCharacter * character, unsigned short propertyKey, int * rigidBodyIndices, int numRigidBodyIndices)
{
    hkbRagdollInterface* ragdollInterface = character->m_ragdollInterface;
    if (rigidBodyIndices)
    {
        for (int i = 0; i < numRigidBodyIndices; i++)
        {
            hkReferencedObject* rigidBody = ragdollInterface->getRigidBodyOfBone(rigidBodyIndices[i]);
            if (rigidBody)
            {
                physicsInterface->setRigidBodyPropertyImpl(rigidBody, propertyKey, character);
            }
        }
    }
    else
    {
        for (int i = 0; i < (short)ragdollInterface->getSkeleton()->m_bones.getSize(); i++)
        {
            hkReferencedObject* rigidBody = ragdollInterface->getRigidBodyOfBone(i);
            if (rigidBody)
            {
                physicsInterface->setRigidBodyPropertyImpl(rigidBody, propertyKey, character);
            }
        }
    }
}
}   // namespace f4m_1418a7160

// @f4 0x1418a7d00
namespace f4m_1418a7d00 {
// hkbRagdollUtils::getRigidBodiesInRagdoll
// src: PC_PDB_2019 0x1418a7d00

class hkReferencedObject;

struct hkbRagdollSkeleton {
    char  pad00[0x28];
    hkArray<void*> m_bones;  // 28
};

class hkbRagdollInterface {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual hkReferencedObject* getRigidBodyOfBone(int boneIndex) const;  // 38
    virtual void v08();
    virtual void v09();
    virtual const hkbRagdollSkeleton* getSkeleton() const;  // 50
};

class hkbPhysicsInterface {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual hkBool isRigidBodyInWorld(hkReferencedObject* rb);              // 38
    virtual hkBool isCollisionEnabled(unsigned int a, unsigned int b);      // 40
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual unsigned int getCollisionFilterInfo(hkReferencedObject* rb);    // B8
};

class hkbRagdollUtils {
public:
    static void getRigidBodiesInRagdoll(hkbPhysicsInterface* physicsInterface, const hkbRagdollInterface* ragdoll,
                                        unsigned int filterInfo,
                                        hkArray<hkReferencedObject*, hkContainerHeapAllocator>& rigidBodies,
                                        bool onlyInWorld);
};

void hkbRagdollUtils::getRigidBodiesInRagdoll(hkbPhysicsInterface* physicsInterface, const hkbRagdollInterface* ragdoll,
                                              unsigned int filterInfo,
                                              hkArray<hkReferencedObject*, hkContainerHeapAllocator>& rigidBodies,
                                              bool onlyInWorld)
{
    rigidBodies.clear();
    for (int i = 0; i < hkInt16(ragdoll->getSkeleton()->m_bones.getSize()); i++) {
        hkReferencedObject* rb = ragdoll->getRigidBodyOfBone(i);
        if (rb != 0) {
            if (!onlyInWorld || physicsInterface->isRigidBodyInWorld(rb)) {
                unsigned int rbInfo = physicsInterface->getCollisionFilterInfo(rb);
                if (physicsInterface->isCollisionEnabled(filterInfo, rbInfo)) {
                    rigidBodies.pushBack(rb);
                }
            }
        }
    }
}
}   // namespace f4m_1418a7d00

// @f4 0x1418a7e00
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_1418a7e00 {
#define hkSse_floatHalf DAT_142db9eb0
#define hkSse_floatThree DAT_142db9ea0
#define g_vectorfConstants DAT_143828450

class hkaBone;

class hkaSkeleton
{
public:
    char m_pad0[0x18];
    hkArray<short> m_parentIndices;
    hkArray<hkaBone> m_bones;
};

class hkbPhysicsInterface
{
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void setRigidBodyTransform(hkReferencedObject* rb, const hkQsTransformf& transform);
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void setLinearVelocity(hkReferencedObject* rb, const hkVector4f& velocity);
    virtual void slot18();
    virtual void setAngularVelocity(hkReferencedObject* rb, const hkVector4f& velocity);
};

class hkbRagdollInterface
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual hkReferencedObject* getRigidBodyOfBone(int index) const;
    virtual void v8();
    virtual void v9();
    virtual const hkaSkeleton* getSkeleton() const;
};

class hkbRagdollUtils
{
public:
    static void setPoseAndVelocitiesModelSpace(hkbPhysicsInterface* physicsInterface, hkbRagdollInterface* ragdollInterface,
                                               const hkQsTransformf* poseModelSpaceA, int poseModelSpaceASize,
                                               const hkQsTransformf& worldFromModelA, const hkQsTransformf* poseModelSpaceB,
                                               int poseModelSpaceBSize, const hkQsTransformf& worldFromModelB, hkReal timestep);
};

// src: PC_PDB_2019 0x1418a7e00
void hkbRagdollUtils::setPoseAndVelocitiesModelSpace(hkbPhysicsInterface* physicsInterface, hkbRagdollInterface* ragdollInterface,
                                                     const hkQsTransformf* poseModelSpaceA, int poseModelSpaceASize,
                                                     const hkQsTransformf& worldFromModelA, const hkQsTransformf* poseModelSpaceB,
                                                     int poseModelSpaceBSize, const hkQsTransformf& worldFromModelB, hkReal timestep)
{
    const hkaSkeleton* skeleton = ragdollInterface->getSkeleton();
    const int numBones = static_cast<hkInt16>(skeleton->m_bones.getSize());
    const hkReal invTimestep = 1.0f / timestep;
    for (int i = 0; i < numBones; i++)
    {
        hkReferencedObject* rigidBody = ragdollInterface->getRigidBodyOfBone(i);
        if (rigidBody)
        {
            hkQsTransformf transformA;
            transformA.setMul(worldFromModelA, poseModelSpaceA[i]);
            transformA.m_rotation.normalize();
            hkQsTransformf transformB;
            transformB.setMul(worldFromModelB, poseModelSpaceB[i]);
            transformB.m_rotation.normalize();
            physicsInterface->setRigidBodyTransform(rigidBody, transformB);

            hkVector4f linearVelocity;
            linearVelocity.setSub(transformB.getTranslation(), transformA.getTranslation());
            linearVelocity.mul(hkSimdFloat32(invTimestep));
            physicsInterface->setLinearVelocity(rigidBody, linearVelocity);

            hkQuaternionf quatDif;
            quatDif.setMulInverse(transformB.getRotation(), transformA.getRotation());
            quatDif.normalize();
            hkVector4f angularVelocity;
            if (!quatDif.hasValidAxis())
            {
                angularVelocity.setZero();
            }
            else
            {
                hkReal angle = quatDif.getAngleSr().getReal();
                hkReal speed = angle * invTimestep;
                hkVector4f axis;
                quatDif.getAxis(axis);
                angularVelocity.setMul(hkSimdFloat32(speed), axis);
            }
            physicsInterface->setAngularVelocity(rigidBody, angularVelocity);
        }
    }
}
}   // namespace f4m_1418a7e00
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
