// src/f4staging/f4blk_141730000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include "BSSpinLock.h"

// @f4 0x14173d280
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_14173d280 {
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
#undef hkSse_floatHalf
#undef hkSse_floatThree

class hkbGeneratorPartitionInfo;

class hkbGeneratorOutput
{
public:
    struct TrackHeader
    {
        short m_capacity;
        short m_numData;
        short m_dataOffset;
        short m_elementSizeBytes;
        float m_onFraction;
        unsigned char m_flags;
    };

    struct Tracks
    {
        int m_numBytes;
        int m_numTracks;
        char m_headerTail[8];
        TrackHeader m_tracks[3];
    };

    hkQsTransformf& getWorldFromModel()
    {
        return *reinterpret_cast<hkQsTransformf*>(reinterpret_cast<char*>(m_tracks) + m_tracks->m_tracks[0].m_dataOffset);
    }

    int getNumPoseBones() const
    {
        return hasPose() ? m_tracks->m_tracks[2].m_numData : 0;
    }

    hkQsTransformf* getPoseLocal()
    {
        return reinterpret_cast<hkQsTransformf*>(reinterpret_cast<char*>(m_tracks) + m_tracks->m_tracks[2].m_dataOffset);
    }

    Tracks* m_tracks;

private:
    bool hasPose() const
    {
        return m_tracks->m_numTracks > 2 && !(m_tracks->m_tracks[2].m_flags & 0x10);
    }
};

struct hkaBone;

class hkaSkeleton : public hkReferencedObject
{
public:
    hkStringPtr m_name;
    hkArray<short> m_parentIndices;
    hkArray<hkaBone> m_bones;
    hkArray<hkQsTransformf> m_referencePose;
};

class hkbCharacterSetup : public hkReferencedObject
{
public:
    char m_setupData[16];
    hkRefPtr<const hkaSkeleton> m_animationSkeleton;
};

class hkbCharacter : public hkReferencedObject
{
public:
    char m_characterData[32];
    hkbGeneratorOutput* m_generatorOutput;
    char m_characterState[64];
    hkRefPtr<hkbCharacterSetup> m_setup;
};

class hkbContext
{
public:
    hkbCharacter* m_character;
    class hkbBehaviorGraph* m_behavior;
    void* m_generateWorkingData;
};

class hkbGeneratorOutputUtils
{
public:
    static void forceDensePose(hkbGeneratorOutput& output, const hkQsTransformf* referencePose);
};

class hkbLodUtils
{
public:
    static void initPoseFromPartialPoseLocal(const hkbGeneratorOutput& output, const hkaSkeleton* skeleton,
                                             const hkbGeneratorPartitionInfo& partitionInfo,
                                             hkQsTransformf* poseLocal, int numBones);
};

class hkbBehaviorGraph
{
public:
    class GenerateWorkingData
    {
    public:
        char m_generationState[24];
        hkbContext* m_context;
        hkbGeneratorOutput* m_output;
        char m_nodeState[16];
        void* m_poseBuffer;
        char m_poseState[18];
        bool m_writePoseToCharacter;
    };

    void postGenerate(GenerateWorkingData& data);
};

// src: PC_PDB_2019 0x14173d280
void hkbBehaviorGraph::postGenerate(GenerateWorkingData& data)
{
    data.m_output->getWorldFromModel().m_rotation.normalize();
    const int numPoseBones = data.m_output->getNumPoseBones();
    const hkaSkeleton* skeleton = data.m_context->m_character->m_setup->m_animationSkeleton;
    if (numPoseBones > 0) {
        hkbGeneratorOutputUtils::forceDensePose(*data.m_output, skeleton->m_referencePose.begin());
        hkQsTransformf* pose = data.m_output->getPoseLocal();
        for (int bone = 0; bone < numPoseBones; ++bone) {
            pose[bone].m_rotation.normalize();
        }
    }
    if (data.m_writePoseToCharacter && numPoseBones > 0) {
        hkbGeneratorOutput& characterOutput = *data.m_context->m_character->m_generatorOutput;
        hkbGeneratorOutput& output = *data.m_output;
        const int numBones = skeleton->m_bones.getSize();
        hkbGeneratorOutput::Tracks& characterTracks = *characterOutput.m_tracks;
        hkbGeneratorOutput::Tracks& outputTracks = *output.m_tracks;
        const int outputPoseOffset = outputTracks.m_tracks[2].m_dataOffset;
        const int characterPoseOffset = characterTracks.m_tracks[2].m_dataOffset;
        char* poseData = reinterpret_cast<char*>(&outputTracks) + outputPoseOffset;
        hkQsTransformf* characterPose = reinterpret_cast<hkQsTransformf*>(
            reinterpret_cast<char*>(&characterTracks) + characterPoseOffset);
        int numWeights = outputTracks.m_numTracks > 2 && !(outputTracks.m_tracks[2].m_flags & 0x10) ?
            outputTracks.m_tracks[2].m_numData + 1 : 0;
        hkbGeneratorPartitionInfo& partitionInfo = *reinterpret_cast<hkbGeneratorPartitionInfo*>(poseData +
            (static_cast<hkLong>(numWeights + 3) & ~3LL) * sizeof(float) +
            outputTracks.m_tracks[2].m_numData * sizeof(hkQsTransformf));
        hkbLodUtils::initPoseFromPartialPoseLocal(output, skeleton, partitionInfo, characterPose, numBones);
    }
    data.m_context->m_generateWorkingData = 0;
    void* buffer = data.m_poseBuffer;
    if (buffer) {
        hkMemoryRouter::easyFree(hkMemoryRouter::getInstance().heap(), buffer);
        data.m_poseBuffer = 0;
    }
}
}   // namespace f4m_14173d280
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x14173d450
namespace f4m_14173d450 {
class hkbContext;
class hkbGenerator;
struct hkbNode;

struct hkbNodeInfo
{
    uint8_t pad00[0x48];
};

struct hkbNodeInfoArray
{
    hkbNodeInfo** m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkbBehaviorGraph
{
public:
    uint8_t pad00[224];
    hkbNodeInfoArray* m_activeNodes;

    hkbNode* getNodeClone(hkbGenerator* generatorTemplate) const;
    void setActiveGeneratorLocalTime(hkbContext const& context, hkbGenerator* generatorTemplate, float localTime);
    void setActiveGeneratorLocalTimeInternal(hkbContext const& context, hkbNodeInfo& info, float localTime);
};

extern "C" hkbNode* FUN_14173d880(hkbBehaviorGraph const* graph, hkbGenerator* generatorTemplate);
extern "C" void FUN_1417422c0(hkbBehaviorGraph* graph, hkbContext const& context, hkbNodeInfo* info, float localTime);

// src: PC_PDB_2019 0x14173d450
void hkbBehaviorGraph::setActiveGeneratorLocalTime(hkbContext const& context, hkbGenerator* generatorTemplate, float localTime)
{
    hkbNodeInfoArray* activeNodes;
    activeNodes = m_activeNodes;
    int index;
    index = 0;
    while (index < (&activeNodes->m_size)[0])
    {
        *(uint8_t*)((uint8_t*)(*(index + (&activeNodes->m_data)[0])) + 0x3c) &= 0xdf;
        activeNodes = m_activeNodes;
        index++;
    }

    FUN_1417422c0(this, context, *(hkbNodeInfo**)((uint8_t*)(FUN_14173d880(this, generatorTemplate)) + 0x48), localTime);

    activeNodes = m_activeNodes;
    index = 0;
    while (index < (&activeNodes->m_size)[0])
    {
        *(uint8_t*)((uint8_t*)(index[(&activeNodes->m_data)[0]]) + 0x3c) &= 0xdf;
        activeNodes = m_activeNodes;
        index++;
    }
}
}   // namespace f4m_14173d450

// @f4 0x14173d880
namespace f4m_14173d880 {
struct Owner_14173d880
{
    uint8_t unk00[0x118];        
    void* unk118;                
};

void* FUN_1416dc990(void* target, void* arg, int flags);

void* FUN_14173d880(Owner_14173d880* owner, void* arg)
{
    void* target = owner->unk118;
    if (target != 0)
        return FUN_1416dc990(target, arg, 0);
    return arg;
}
}   // namespace f4m_14173d880

// @f4 0x14173d8a0
namespace f4m_14173d8a0 {
class hkbNode;
class hkbBehaviorGraph;
class hkbCharacter;
class hkbContext {
public:
  hkbCharacter *m_character;
  hkbBehaviorGraph *m_rootBehavior;
  hkbBehaviorGraph *m_behavior;
};

struct hkbNodeChildInfo {
  hkbNode *m_node;
  hkbNode *m_nodeClone;
  hkBool m_ignoreEvents, m_reset, m_syncToParent, m_stopped;
};

struct hkbNodeInfo {
  __forceinline void *operator new(hk_size_t nbytes) {
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
  }
  hkbNodeInfo(hkbNode *nodeClone) {
    m_nodeTemplate = 0;
    m_nodeClone = nodeClone;
    m_behavior = 0;
    m_rootwardmostParentClone = 0;
    m_parentClone = 0;
    m_index = -1;
    m_numParents = 0;
    m_countParents = 0;
    m_flags = FLAG_NONE;
  }
  hkbNode *m_nodeTemplate;
  hkbNode *m_nodeClone;
  hkbBehaviorGraph *m_behavior;
  hkbNode *m_rootwardmostParentClone;
  hkbNode *m_parentClone;
  hkArray<hkbNodeChildInfo> m_activeChildren;
  hkInt16 m_index;
  hkUint8 m_numParents;
  hkUint8 m_countParents;
  enum Flags { FLAG_NONE = 0, FLAG_IS_GENERATOR = 1 << 1 };
  hkFlags<Flags, hkInt8> m_flags;
  void assignIsGenerator(bool isGenerator) {
    m_flags.setWithMask((hkInt8)((~((hkUint32)isGenerator - 1)) & FLAG_IS_GENERATOR), FLAG_IS_GENERATOR);
  }
};

class hkbBindable : public hkReferencedObject {
  class hkbVariableBindingSet *m_variableBindingSet;
  hkArray<hkbBindable *> m_cachedBindables;
  hkBool m_areBindablesCached, m_hasEnableChanged;
};
class hkbNode : public hkbBindable {
public:
  virtual void v20();
  virtual void v28(); virtual void v30(); virtual void v38(); virtual void v40(); virtual void v48();
  virtual void v50(); virtual void v58(); virtual void v60(); virtual void v68(); virtual void v70();
  virtual hkbNode *cloneNode(hkbBehaviorGraph *behavior) const;
  hkUint64 m_userData;
  hkStringPtr m_name;
  hkUint16 m_id;
  hkInt8 m_cloneState;
  hkUint8 m_type;
  hkbNodeInfo *m_nodeInfo;
  bool isGenerator() const { return m_type >= 1 && m_type < 64; }
  bool isTransitionEffect() const { return m_type >= 48 && m_type < 64; }
};

class hkbBehaviorGraph {
public:
  char m_pad[0x118];
  hkPointerMap<hkbNode *, hkbNode *> *m_nodeTemplateToCloneMap;
  char m_pad2[0x128 - 0x120];
  hkArray<hkbNode *> m_recentlyCreatedClones;
  hkbNode *getOrCreateNodeClone(const hkbContext &context, hkbNode *nodeTemplate, bool mightBeOrphan);
};

// src: PC_PDB_2019 0x14173d8a0
hkbNode *hkbBehaviorGraph::getOrCreateNodeClone(const hkbContext &context, hkbNode *nodeTemplate,
                                                bool mightBeOrphan) {
  hkbNode *nodeClone;
  if (m_nodeTemplateToCloneMap) {
    nodeClone = m_nodeTemplateToCloneMap->getWithDefault(nodeTemplate, 0);
    if (!nodeClone) {
      nodeClone = nodeTemplate->isTransitionEffect() ? nodeTemplate : nodeTemplate->cloneNode(this);
      m_nodeTemplateToCloneMap->insert(nodeTemplate, nodeClone);
      if (mightBeOrphan)
        m_recentlyCreatedClones.pushBack(nodeClone);
    }
  } else {
    nodeClone = nodeTemplate;
  }
  if (nodeClone->m_nodeInfo == 0)
    nodeClone->m_nodeInfo = new hkbNodeInfo(nodeClone);
  hkbNodeInfo *nodeInfo = nodeClone->m_nodeInfo;
  nodeInfo->m_nodeTemplate = nodeTemplate;
  nodeInfo->assignIsGenerator(nodeClone->isGenerator());
  nodeInfo->m_behavior = nodeClone->m_type == 1 ? (hkbBehaviorGraph *)nodeClone : context.m_behavior;
  return nodeClone;
}
}   // namespace f4m_14173d8a0

// @f4 0x14173db10
namespace f4m_14173db10 {
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void Slot1();
    virtual void Slot2();
    virtual void deleteThisReferencedObject();   // 0x18

    void removeReference()
    {
        if (m_memSizeAndFlags)
        {
            long expected;
            long updated;
            do
            {
                expected = *(long*)&m_referenceCount;
                updated = (((expected - 1) ^ expected) & 0xffff) ^ expected;
            } while (_InterlockedCompareExchange((long*)&m_referenceCount, updated, expected) != expected);
            if ((updated & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }

    uint16_t m_referenceCount;      // 0x08
    uint16_t m_memSizeAndFlags;     // 0x0a
};

struct hkResult
{
    int m_enum;
};

template <class K, class V, class Ops>
class hkMapBase
{
public:
    V getWithDefault(K key, V def) const;
    hkResult remove(K key);
};

template <class K> struct hkMapOperations {};

typedef hkMapBase<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64> > hkNodeMap;

class hkbNode : public hkReferencedObject
{
public:
    char pad10[0x42 - 0x10];
    signed char m_cloneState;       // 0x42
};

class hkbBehaviorGraph
{
public:
    void deleteNodeClone(hkbNode* nodeTemplate) const;

    char pad00[0x118];
    hkNodeMap* m_nodeTemplateToCloneMap;    // 0x118
};

// src: PC_PDB_2019 0x14173db10
void hkbBehaviorGraph::deleteNodeClone(hkbNode* nodeTemplate) const
{
    if (m_nodeTemplateToCloneMap)
    {
        hkbNode* clone = (hkbNode*)m_nodeTemplateToCloneMap->getWithDefault((unsigned __int64)nodeTemplate, 0);
        m_nodeTemplateToCloneMap->remove((unsigned __int64)nodeTemplate);
        clone->removeReference();
    }
    else if (nodeTemplate->m_cloneState == 2)
    {
        nodeTemplate->removeReference();
    }
}
}   // namespace f4m_14173db10

// @f4 0x14173dbe0
namespace f4m_14173dbe0 {
int64_t FUN_14173dbe0(int64_t argument1,int64_t argument2)
{
  if ((*(int64_t *)(argument1 + 0x118) == 0) || (*(char *)(argument2 + 0x42) == '\x01')) {
    return argument2;
  }
  return **(int64_t **)(argument2 + 0x48);
}
}   // namespace f4m_14173dbe0

// @f4 0x14173de90
namespace f4m_14173de90 {
struct Object;

struct Object
{
    uint8_t pad0[0xe8];
    void* me8; // +0xe8
};



struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    int m8; // +0x8
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void FUN_14173de90(Object* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        HkAddReference(apArg2);
    }
    if (apArg1->me8 != 0)
    {
        HkRemoveReference(apArg1->me8);
    }
    apArg1->me8 = apArg2;
}
}   // namespace f4m_14173de90

// @f4 0x14173df20
namespace f4m_14173df20 {
struct Object;

struct Object
{
    uint8_t pad0[0xe8];
    void* me8; // +0xe8
};


void* FUN_14173df20(Object* apArg1)
{
    return apArg1->me8;
}
}   // namespace f4m_14173df20

// @f4 0x14173df30
namespace f4m_14173df30 {
class Object_1417386a0;

class Allocator_14173df30 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Object_1417386a0 DAT_14382a4d0;

struct ValueBuffer_14173df30 {
    void* data;
    uint32_t unk08;
    int32_t count;
};

struct Owner_14173df30 {
    uint8_t unk00[0x40];
    uint16_t flag;
};

void FUN_1417427e0(Owner_14173df30* owner, void* tag, ValueBuffer_14173df30* buffer);

void FUN_14173df30(Owner_14173df30* owner, void* tag)
{
    if (owner->flag != 0)
        return;

    ValueBuffer_14173df30 buffer;
    buffer.data = 0;
    buffer.unk08 = 0;
    buffer.count = static_cast<int32_t>(0x80000000u);

    FUN_1417427e0(owner, tag, &buffer);

    int32_t count = buffer.count;
    buffer.unk08 = 0;
    if (count < 0)
        return;

    uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
    Allocator_14173df30* allocator = reinterpret_cast<Allocator_14173df30*>(&DAT_14382a4d0);
    allocator->unk20(buffer.data, bytes);
}
}   // namespace f4m_14173df30

// @f4 0x14173dfa0
namespace f4m_14173dfa0 {
typedef decltype(((BSSpinLock*)0)->lockCount) SharedCount_14173dfa0;

union Object_14173dfa0 {
    int fast;                          
    SharedCount_14173dfa0 shared;      
};

struct Stack_14173dfa0 {
    uint8_t unk00[0x90];      
    uint16_t* freeList;       
    Object_14173dfa0 count;    
    uint8_t unk9c[0x10c];     
    uint16_t nextId;          
};

uint16_t FUN_14173dfa0(Stack_14173dfa0* stack)
{
    if (stack->count.fast == 0) {
        return stack->nextId++;
    }

    int index = stack->count.shared;
    uint16_t* list = stack->freeList;
    uint16_t result = list[index - 1];
    stack->count.shared = index - 1;
    return result;
}
}   // namespace f4m_14173dfa0

// @f4 0x14173dff0
namespace f4m_14173dff0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

class hkbBehaviorGraph;

struct hkbNode
{
    uint8_t unknown000[0x40];
    uint16_t unknown040;
};

uint16_t FUN_14173dff0(const hkbBehaviorGraph* object, const hkbNode* parentNode)
{
    uint16_t value = parentNode->unknown040;
    return 0xfbff - ++value;
}
}   // namespace f4m_14173dff0
