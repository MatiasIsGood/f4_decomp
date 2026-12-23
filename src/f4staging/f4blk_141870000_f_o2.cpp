// src/f4staging/f4blk_141870000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <cstdint>

// @f4 0x14187f090
namespace f4m_14187f090 {
struct Object;

struct Object
{
    uint8_t pad0[0xc0];
    void* mc0; // +0xc0
};


void* FUN_14187f090(Object* apArg1)
{
    return apArg1->mc0;
}
}   // namespace f4m_14187f090

// @f4 0x14187f0a0
namespace f4m_14187f0a0 {
extern void FUN_14187f150(uint64_t, uint64_t);

void FUN_14187f0a0(int64_t argument1,uint32_t *argument2,char argument3)
{
  int64_t value1;

  if (*(int64_t *)(argument1 + 0x48) == 0) {
    *argument2 = *argument2 & 0xffffffdf;
  }
  if ((*(int64_t *)(argument1 + 0x78) == 0) ||
     (value1 = *(int64_t *)(*(int64_t *)(argument1 + 0x78) + 0x40), value1 == 0)) {
    *argument2 = *argument2 & 0xffffffa5;
  }
  else {
    if (*(int64_t *)(value1 + 0x30) == 0) {
      *argument2 = *argument2 & 0xffffffef;
    }
    if (*(int64_t *)(value1 + 0x98) == 0) {
      *argument2 = *argument2 & 0xffffffbf;
    }
    if (*(int64_t *)(value1 + 0xa0) == 0) {
      *argument2 = *argument2 & 0xfffffff7;
    }
    if (*(int64_t *)(value1 + 0xb8) == 0) {
      *argument2 = *argument2 & 0xfffffffd;
    }
  }
  if (argument3 != '\0') {
    FUN_14187f150((uint64_t)(argument1), (uint64_t)(*argument2));
    return;
  }
  if (*(int64_t *)(argument1 + 0x40) == 0) {
    *argument2 = *argument2 & 0xffffffdf;
  }
  if (*(int64_t *)(argument1 + 0x50) == 0) {
    *argument2 = *argument2 & 0xffffffef;
  }
  if (*(int64_t *)(argument1 + 0x58) == 0) {
    *argument2 = *argument2 & 0xffffffbf;
  }
  if (*(int64_t *)(argument1 + 0x60) == 0) {
    *argument2 = *argument2 & 0xfffffff7;
  }
  if (*(int64_t *)(argument1 + 0x68) == 0) {
    *argument2 = *argument2 & 0xfffffffb;
  }
  if (*(int64_t *)(argument1 + 0x70) == 0) {
    *argument2 = *argument2 & 0xffffff7f;
  }
  return;
}
}   // namespace f4m_14187f0a0

// @f4 0x14187f150
#pragma push_macro("g_vectorfConstants")
namespace f4m_14187f150 {
#define g_vectorfConstants DAT_143828450

class hkbCharacter;
class hkbRagdollInterface;

class hkbRagdollDriver : public hkReferencedObject {
public:
  hkbRagdollDriver(hkbCharacter *character, bool useRagdoll) throw();
  void setRagdollInterface(hkbRagdollInterface *ragdollInterface) throw();
  char m_pad[0xc0 - 0x10];
};
class hkbCharacterControllerDriver : public hkReferencedObject {
public:
  hkbCharacterControllerDriver() throw();
  char m_pad[0x90 - 0x10];
};
class hkbFootIkDriver : public hkReferencedObject {
public:
  hkbFootIkDriver() throw();
  char m_pad[0x80 - 0x10];
};
class hkbHandIkDriver : public hkReferencedObject {
public:
  hkbHandIkDriver() throw();
  char m_pad[0x28 - 0x10];
};
class hkbDockingDriver : public hkReferencedObject {
public:
  hkbDockingDriver() throw() {
    m_first.setIdentity();
    m_second.setIdentity();
  }
  hkRefPtr<hkReferencedObject> m_object;
  char m_pad0[0x20 - 0x18];
  hkQsTransformf m_first;
  hkQsTransformf m_second;
  char m_pad1[0x120 - 0x80];
};

class hkbCharacter {
public:
  void ensureDriversSupportCapabilities(int capabilities) const;

private:
  char m_pad[0x40];
  mutable hkRefPtr<hkbRagdollDriver> m_ragdollDriver;
  hkbRagdollInterface *m_ragdollInterface;
  mutable hkRefPtr<hkbCharacterControllerDriver> m_characterControllerDriver;
  mutable hkRefPtr<hkbFootIkDriver> m_footIkDriver;
  mutable hkRefPtr<hkbHandIkDriver> m_handIkDriver;
  mutable hkRefPtr<hkbDockingDriver> m_dockingDriver;
};

// src: PC_PDB_2019 0x14187f150
void hkbCharacter::ensureDriversSupportCapabilities(int capabilities) const {
  if (!(capabilities & 0x20)) {
    m_ragdollDriver = 0;
  } else if (!m_ragdollDriver) {
    hkbRagdollDriver *driver = new hkbRagdollDriver(const_cast<hkbCharacter *>(this), true);
    m_ragdollDriver.setAndDontIncrementRefCount(driver);
    driver->setRagdollInterface(m_ragdollInterface);
  }
  if (!(capabilities & 0x10)) {
    m_characterControllerDriver = 0;
  } else if (!m_characterControllerDriver) {
    m_characterControllerDriver.setAndDontIncrementRefCount(new hkbCharacterControllerDriver());
  }
  if (!(capabilities & 0x40)) {
    m_footIkDriver = 0;
  } else if (!m_footIkDriver) {
    m_footIkDriver.setAndDontIncrementRefCount(new hkbFootIkDriver());
  }
  if (!(capabilities & 8)) {
    m_handIkDriver = 0;
  } else if (!m_handIkDriver) {
    m_handIkDriver.setAndDontIncrementRefCount(new hkbHandIkDriver());
  }
  if (!(capabilities & 4)) {
    m_dockingDriver = 0;
  } else if (!m_dockingDriver) {
    m_dockingDriver.setAndDontIncrementRefCount(new hkbDockingDriver());
  }
}
}   // namespace f4m_14187f150
#pragma pop_macro("g_vectorfConstants")

// @f4 0x14187f5f0
namespace f4m_14187f5f0 {
class hkaBone;
class hkaBoneAttachment;
class hkaMirroredSkeleton;
class hkaSkeletonMapper;
class hkbAnimationBindingSet;
class hkbBehaviorGraph;
class hkbCharacterControllerCinfo;
class hkbCharacterControllerDriver;
class hkbCharacterPropertyInfo;
class hkbCharacterStringData;
class hkbDockingDriver;
class hkbEventQueue;
class hkbFootIkDriver;
class hkbFootIkDriverInfo;
class hkbHandIkDriver;
class hkbHandIkDriverInfo;
class hkbMirroredSkeletonInfo;
class hkbPhysicsInterface;
class hkbProjectAssetManager;
class hkbProjectData;
class hkbRagdollDriver;
class hkbSpatialQueryInterface;
class hkbSymbolIdMap;
class hkbVariableValueSet;
class hkbWorld;

// src: RTTI, with member names inferred from their use.
class hkaSkeleton : public hkReferencedObject
{
public:
    hkStringPtr m_name;
    hkArray<short> m_parentIndices;
    hkArray<hkaBone> m_bones;
};

// src: RTTI, with virtual names from the ragdoll implementations.
class hkbRagdollInterface : public hkReferencedObject
{
public:
    virtual bool isInWorld() const = 0;
    virtual hkbRagdollInterface* clone() const = 0;
    virtual void scaleBy(float scale) = 0;
    virtual hkReferencedObject* getRigidBodyOfBone(int boneIndex) const = 0;
    virtual hkReferencedObject* getConstraintOfBone(int boneIndex) const = 0;
    virtual void updateConstraints() = 0;
    virtual const hkaSkeleton* getSkeleton() const = 0;
};

// src: reasoned layout from controller setup and character data usage.
struct hkbCharacterControllerSetup
{
    float m_capsuleHeight;
    float m_capsuleRadius;
    unsigned int m_collisionFilterInfo;
    hkRefPtr<hkbCharacterControllerCinfo> m_characterControllerCinfo;
};

// src: RTTI, with member names inferred from character setup usage.
class hkbCharacterData : public hkReferencedObject
{
public:
    hkbCharacterControllerSetup m_characterControllerInfo;
    hkVector4 m_modelUpMS;
    hkVector4 m_modelForwardMS;
    hkVector4 m_modelRightMS;
    hkArray<hkbCharacterPropertyInfo> m_characterPropertyInfos;
    hkArray<hkStringPtr> m_characterPropertyNames;
    hkArray<int> m_numBonesPerLod;
    hkRefPtr<hkbVariableValueSet> m_characterPropertyValues;
    hkRefPtr<hkbFootIkDriverInfo> m_footIkDriverInfo;
    hkRefPtr<hkbHandIkDriverInfo> m_handIkDriverInfo;
    hkRefPtr<hkbCharacterStringData> m_stringData;
    hkRefPtr<hkbMirroredSkeletonInfo> m_mirroredSkeletonInfo;
    hkArray<hkaBoneAttachment> m_boneAttachments;
    hkArray<hkRefPtr<hkReferencedObject> > m_characterPropertyObjects;
    float m_scale;
    int m_characterControllerFlags;
    int m_characterFlags;
    short m_numHands;
    short m_numFloatSlots;
};

// src: RTTI, with member names inferred from character setup usage.
class hkbCharacterSetup : public hkReferencedObject
{
public:
    hkArray<hkRefPtr<hkaSkeletonMapper> > m_retargetingSkeletonMappers;
    hkRefPtr<const hkaSkeleton> m_animationSkeleton;
    hkRefPtr<const hkaSkeleton> m_ragdollSkeleton;
    hkRefPtr<const hkaSkeleton> m_unscaledSkeleton;
    hkRefPtr<hkaMirroredSkeleton> m_mirroredSkeleton;
    hkRefPtr<hkbCharacterData> m_data;
};

// src: reasoned layout from the enabled track bit storage.
class hkBitField
{
    hkArray<unsigned int> m_words;
    int m_numBits;
};

// src: PC_PDB_2019 0x14187f5f0
class hkbGeneratorOutput
{
public:
    struct OutputSetup
    {
        int m_numBones;
        int m_numRagdollBones;
        int m_numAttributes;
        int m_numHands;
        int m_numFloatSlots;
        int m_numTracks;
        hkBitField m_enabledTracks;
    };
};

// src: PC_PDB_2019 0x14187f5f0
class hkbCharacter : public hkReferencedObject
{
    // src: reasoned names from the output counts each capability enables.
    enum Capability
    {
        CAPABILITY_ANIMATION = 1,
        CAPABILITY_HAND_IK = 8,
        CAPABILITY_RAGDOLL = 0x20
    };

    void getOutputSetupInternal(hkbGeneratorOutput::OutputSetup& setup) const;
    void computeOutputTracks(hkbGeneratorOutput::OutputSetup& setup) const;

    hkArray<hkbCharacter*> m_nearbyCharacters;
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
    hkArray<hkaBoneAttachment*> m_boneAttachments;
    hkbEventQueue* m_eventQueue;
    void* m_characterLuaState;
    hkbProjectAssetManager* m_assetManager;
    int m_capabilities;
    int m_effectiveCapabilities;
};

extern "C" int FUN_14173ccc0(const hkbBehaviorGraph* behaviorGraph);

// src: PC_PDB_2019 0x14187f5f0
void hkbCharacter::getOutputSetupInternal(hkbGeneratorOutput::OutputSetup& setup) const
{
    setup.m_numBones = 0;
    setup.m_numRagdollBones = 0;
    setup.m_numAttributes = 0;
    setup.m_numHands = 0;
    setup.m_numFloatSlots = 0;
    computeOutputTracks(setup);

    if (m_setup)
    {
        if (m_setup->m_animationSkeleton)
        {
            int numBones;
            if (m_currentLod != -1 && m_setup->m_data)
                numBones = m_setup->m_data->m_numBonesPerLod[m_currentLod];
            else
                numBones = m_setup->m_animationSkeleton->m_bones.getSize();

            setup.m_numBones = numBones;
            if (!(m_effectiveCapabilities & CAPABILITY_ANIMATION))
                setup.m_numBones = hkMath::min2(numBones, 1);
        }

        if (m_setup->m_data)
        {
            if (m_effectiveCapabilities & CAPABILITY_HAND_IK)
                setup.m_numHands = m_setup->m_data->m_numHands;

            setup.m_numFloatSlots = m_setup->m_data->m_numFloatSlots;
        }
    }

    if (m_ragdollInterface && (m_effectiveCapabilities & CAPABILITY_RAGDOLL))
        setup.m_numRagdollBones = static_cast<short>(m_ragdollInterface->getSkeleton()->m_bones.getSize());

    if (m_behaviorGraph)
        setup.m_numAttributes = FUN_14173ccc0(m_behaviorGraph);
}
}   // namespace f4m_14187f5f0

// @f4 0x14187f6e0
namespace f4m_14187f6e0 {
struct Object_14187f6e0 {
    char pad00[0x30];
    void* pTarget;
};

void FUN_14187ec60(Object_14187f6e0* object);

void FUN_14187f6e0(Object_14187f6e0* object)
{
    if (object->pTarget != 0)
        FUN_14187ec60(object);
}
}   // namespace f4m_14187f6e0

// @f4 0x14187f700
namespace f4m_14187f700 {
class hkbCharacter;

class hkbPhysLockBase {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void lock() throw();
    virtual void unlock() throw();
};

class hkbPhysicsInterface {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25();
    virtual void getCharacterFromRigidBody(hkbCharacter** out, void* rb, int flags) const;
    char m_pad[8];
    hkbPhysLockBase m_lock;
};

class hkbCharacter {
public:
    void filterRigidBodyResults(hkbPhysicsInterface* physicsInterface, hkArray<void*>& rbsInOut, bool excludeThisCharacter, bool inCharactersOnly);
};

// src: PC_PDB_2019 0x14187f700
void hkbCharacter::filterRigidBodyResults(hkbPhysicsInterface* physicsInterface, hkArray<void*>& rbsInOut, bool excludeThisCharacter, bool inCharactersOnly)
{
    if ((excludeThisCharacter || inCharactersOnly) && physicsInterface)
    {
        physicsInterface->m_lock.lock();
        for (int i = rbsInOut.getSize() - 1; i >= 0; --i)
        {
            if (rbsInOut[i] == 0)
            {
                rbsInOut.removeAt(i);
            }
            else
            {
                hkbCharacter* c;
                physicsInterface->getCharacterFromRigidBody(&c, rbsInOut[i], 0x1400);
                if ((excludeThisCharacter && c == this) || (inCharactersOnly && c == 0))
                {
                    rbsInOut.removeAt(i);
                }
            }
        }
        physicsInterface->m_lock.unlock();
    }
}
}   // namespace f4m_14187f700

// @f4 0x14187f800
namespace f4m_14187f800 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct Object_14187f800;
struct hkbCharacter;
struct Object3_14187f800;
struct Object4_14187f800;

struct Object_14187f800
{
    uint8_t pad0[0x14];
    int m14; // +0x14
    unsigned char m18; // +0x18
};

struct hkbCharacter
{
    void computeOutputTracks(Object_14187f800* setup) const;
    uint8_t pad0[0xd4];
    unsigned char md4; // +0xd4
};

struct Object3_14187f800
{
    Object4_14187f800* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
    int m10; // +0x10
};

struct Object4_14187f800
{
    int m0; // +0x0
};

extern unsigned char DAT_14382a4d0[];
void* FUN_140fa0db0(void*, int, int, int);
void* FUN_1414d7140(void*, void*, Object3_14187f800*, int, int);

// src: PC_PDB_2019 0x14187f800
void hkbCharacter::computeOutputTracks(Object_14187f800* setup) const
{
    __int64 tmp;
    setup->m14 = 0;
    FUN_140fa0db0(&setup->m18, 0, 0 + 0x17, 0);
    Object3_14187f800* value4 = (Object3_14187f800*)&setup->m18;
    if ((this->md4 & 0x80) != 0)
    {
        Object3_14187f800* sub = (Object3_14187f800*)&setup->m18;
        Object4_14187f800* value3 = sub->m0;
        setup->m14 = 0x17;
        value3->m0 |= 0x600000;
        value4 = sub;
    }
    if ((this->md4 & 0x40) != 0)
    {
        if (setup->m14 == 0)
        {
            setup->m14 = 0x15;
        }
        value4->m0->m0 |= 0x100000;
    }
    if ((this->md4 & 0x20) != 0)
    {
        if (setup->m14 == 0)
        {
            setup->m14 = 0x14;
        }
        value4->m0->m0 |= 0xfe000;
    }
    if ((this->md4 & 0x10) != 0)
    {
        if (setup->m14 == 0)
        {
            setup->m14 = 0xd;
        }
        value4->m0->m0 |= 0x1000;
    }
    if ((this->md4 & 8) != 0)
    {
        if (setup->m14 == 0)
        {
            setup->m14 = 0xc;
        }
        value4->m0->m0 |= 0xf00;
    }
    if ((this->md4 & 4) != 0)
    {
        if (setup->m14 == 0)
        {
            setup->m14 = 8;
        }
        value4->m0->m0 |= 0x80;
    }
    if (setup->m14 == 0)
    {
        setup->m14 = 7;
    }
    value4->m0->m0 |= 0x7f;
    int value11 = setup->m14 + 0x1f;
    value4->m10 = setup->m14;
    if (((int)(value4->mc & 0x3fffffff)) < (value11 >> 5))
    {
        FUN_1414d7140(&tmp, DAT_14382a4d0, value4, ((value11 >> 5) < ((int)((value4->mc & 0x3fffffff) + (value4->mc & 0x3fffffff))) ? (value4->mc & 0x3fffffff) + (value4->mc & 0x3fffffff) : value11 >> 5), 4);
    }
    value4->m8 = value11 >> 5;
}
}   // namespace f4m_14187f800

// @f4 0x14187f950
#pragma push_macro("g_vectorfConstants")
namespace f4m_14187f950 {
#define g_vectorfConstants DAT_143828450

extern void FUN_1416550a0(void *dst, const void *src, int n) throw();

class hkbGeneratorOutput {
public:
  struct OutputSetup {
    int m_numPoseLocal;
    int m_a, m_b, m_c, m_d;
    int m_numTracks;
    hkArray<int> m_extra;
    int m_e;
    OutputSetup() throw() : m_numPoseLocal(0), m_a(0), m_b(0), m_c(0), m_d(0), m_numTracks(0), m_e(0) {}
  };
  struct TrackHeader {
    hkInt16 m_capacity, m_numData, m_dataOffset, m_elementSizeBytes;
    hkReal m_onFraction;
    hkInt8 m_flags, m_type;
  };
  struct Tracks {
    hkInt32 m_numBytes, m_numTracks;
    hkInt8 m_unused[8];
    TrackHeader m_trackHeaders[1];
  };
  __forceinline void *operator new(hk_size_t nbytes) { return hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(hkbGeneratorOutput)); }
  __forceinline void operator delete(void *p, hk_size_t nbytes) { hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hkbGeneratorOutput)); }
  hkbGeneratorOutput(const OutputSetup &setup) throw();
  ~hkbGeneratorOutput() throw() {
    if (m_deleteTracks) {
      void *p = m_tracks;
      hkMemoryRouter::easyFree(hkMemoryRouter::getInstance().heap(), p);
    }
  }
  bool hasTrack(int id) const {
    return m_tracks->m_numTracks > id && !(m_tracks->m_trackHeaders[id].m_flags & 16);
  }
  int numPoseLocal() const {
    return hasTrack(2) ? m_tracks->m_trackHeaders[2].m_numData : 0;
  }
  hkQsTransformf *poseLocal() const {
    return reinterpret_cast<hkQsTransformf *>(reinterpret_cast<char *>(m_tracks) + m_tracks->m_trackHeaders[2].m_dataOffset);
  }
  hkQsTransformf *worldFromModel() const {
    return reinterpret_cast<hkQsTransformf *>(reinterpret_cast<char *>(m_tracks) + m_tracks->m_trackHeaders[0].m_dataOffset);
  }
  Tracks *m_tracks;
  bool m_deleteTracks;
};

extern void FUN_14188a3b0(hkbGeneratorOutput &output) throw();

struct hkaSkeletonX { char pad[0x30]; int m_numBones; char pad2[4]; hkQsTransformf *m_referencePose; };
struct hkbCharacterSetupX { char pad[0x20]; hkaSkeletonX *m_skeleton; };

class hkbCharacter {
public:
  char pad0[0x30];
  hkbGeneratorOutput *m_generatorOutput;
  char pad1[0x40];
  hkbCharacterSetupX *m_setup;
  void allocateOutputInternal(hkbGeneratorOutput::OutputSetup &setup);
};

// src: PC_PDB_2019 0x14187f950
void hkbCharacter::allocateOutputInternal(hkbGeneratorOutput::OutputSetup &setup)
{
  if (m_setup && m_setup->m_skeleton) {
    setup.m_numPoseLocal = m_setup->m_skeleton->m_numBones;
  }
  hkbGeneratorOutput *output = new hkbGeneratorOutput(setup);
  FUN_14188a3b0(*output);
  if (m_generatorOutput == 0) {
    output->worldFromModel()->setIdentity();
  }
  if (m_generatorOutput == 0 || m_generatorOutput->numPoseLocal() == 0) {
    if (setup.m_numPoseLocal > 0) {
      FUN_1416550a0(output->poseLocal(), m_setup->m_skeleton->m_referencePose, output->numPoseLocal() * 0x30);
    }
  }
  if (m_generatorOutput) {
    *output->worldFromModel() = *m_generatorOutput->worldFromModel();
    const int newCount = output->numPoseLocal();
    const int oldCount = m_generatorOutput->numPoseLocal();
    FUN_1416550a0(output->poseLocal(), m_generatorOutput->poseLocal(), (oldCount < newCount ? oldCount : newCount) * 0x30);
    delete m_generatorOutput;
  }
  m_generatorOutput = output;
}
}   // namespace f4m_14187f950
#pragma pop_macro("g_vectorfConstants")

// @f4 0x14187fe90
namespace f4m_14187fe90 {
void FUN_1414b0120(void* object, int flags);

extern const char DAT_142dcc618;

struct BoneAttachment_14187fe90 {
    const void* vtable;         
    uint32_t flags;             
    uint8_t unk0c[4];           
    uint8_t unk10[0x50];        
    uint64_t slot60;            
    uint8_t unk68[8];           
    int16_t unk70;              
};

BoneAttachment_14187fe90* FUN_14187fe90(BoneAttachment_14187fe90* object)
{
    const void* vtable = &DAT_142dcc618;
    object->flags = 0xffff0001u;
    object->vtable = vtable;
    FUN_1414b0120(&object->unk10, 0);
    object->slot60 = 0;
    FUN_1414b0120(&object->unk68, 0);
    object->unk70 = -1;
    return object;
}
}   // namespace f4m_14187fe90

// @f4 0x14187ff40
namespace f4m_14187ff40 {
// src: PC_PDB_2019 0x140060630 (twin 0x14187ff40)

struct hkMemoryAllocator_14187ff40 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_14187ff40 {
    uint64_t f;
};

template <typename T>
struct hkArray_14187ff40 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14187ff40*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14187ff40<Elem_14187ff40>;
}   // namespace f4m_14187ff40

// @f4 0x14187ffa0
namespace f4m_14187ffa0 {
// src: PC_PDB_2019 0x14187ffa0
// hkArray<hkbCharacter*, hkContainerHeapAllocator>::~hkArray

class hkbCharacter;

// The allocator interface containers are released through; deallocate is the
// fifth virtual slot.
class hkMemoryAllocator
{
public:
    virtual void* BlockAlloc(int numBytes);              // 0x00
    virtual void  BlockFree(void* p, int numBytes);      // 0x08
    virtual void* BufAlloc(int& reqNumBytesInOut);       // 0x10
    virtual void  BufFree(void* p, int numBytes);        // 0x18
    virtual void  Deallocate(void* p, int numBytes);     // 0x20
};

class hkContainerHeapAllocator : public hkMemoryAllocator
{
public:
    static hkContainerHeapAllocator& GetInstance();
};

extern hkContainerHeapAllocator DAT_14382a4d0;   // the shared container heap

inline hkContainerHeapAllocator& hkContainerHeapAllocator::GetInstance()
{
    return DAT_14382a4d0;
}

template <typename T, typename Alloc>
class hkArray
{
public:
    enum
    {
        DontDeallocateFlag = (int)0x80000000,
        CapacityMask       = 0x3fffffff
    };

    ~hkArray()
    {
        int flags = m_capacityAndFlags;

        m_size = 0;

        if (flags >= 0)
        {
            // Owning array: hand the backing store back to the allocator.
            int numBytes = (flags & CapacityMask) * (int)sizeof(T);
            Alloc::GetInstance().Deallocate(m_data, numBytes);
            m_data = 0;
            m_capacityAndFlags = DontDeallocateFlag;
        }
        else
        {
            // Borrowed memory: nothing to hand back, just clear the array.
            m_data = 0;
            m_capacityAndFlags = DontDeallocateFlag;
        }
    }

private:
    T*   m_data;              // 0x00
    int  m_size;              // 0x08
    int  m_capacityAndFlags;  // 0x0c
};

void FUN_14187ffa0(hkArray<hkbCharacter*, hkContainerHeapAllocator>* array)
{
    // hkArray's destructor is inline; it is invoked here.
    array->~hkArray();
}
}   // namespace f4m_14187ffa0
