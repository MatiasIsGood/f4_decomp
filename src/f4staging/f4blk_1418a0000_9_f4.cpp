// src/f4staging/f4blk_1418a0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1418a94a0
#pragma push_macro("g_vectorfConstants")
namespace f4m_1418a94a0 {
#define g_vectorfConstants DAT_143828450

extern const float DAT_142c48d60;

template <class T> class hkQueue {
public:
  hkQueue() throw();
  ~hkQueue() throw();
  char m_pad[0x20];
};
template<class T> class hkFixedArray {
protected:
  hkPadSpu<T*> m_data;
  hkPadSpu<int> m_size;
public:
  T *begin() const { return m_data.val(); }
};
template<class T> class hkLocalBuffer : public hkFixedArray<T> {
public:
  explicit hkLocalBuffer(int size) { m_data = hkAllocateStack<T>(size); m_size = size; }
  ~hkLocalBuffer() { hkDeallocateStack<T>(m_data.val(), m_size.val()); }
};
class hkbEvent;
class hkbGenerator;
class hkbBehaviorGraphData;
class hkbContext;
class hkbBehaviorGraph;
class hkaSkeletonMapper;
class hkbPhysicsInterface;

struct hkaBone;
class hkaSkeleton : public hkReferencedObject {
public:
  virtual ~hkaSkeleton();
  hkStringPtr m_name;
  hkArray<hkInt16> m_parentIndices;
  hkArray<hkaBone> m_bones;
};
class hkbRagdollInterface {
public:
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void v7();
  virtual void v8();
  virtual void v9();
  virtual const hkaSkeleton *getSkeleton() const throw();
};

template <class Array> struct hkBitFieldStorage {
  Array m_words;
  int m_numBits;
  hkBitFieldStorage() : m_numBits(0) {}
};
template <class Storage> class hkBitFieldBase {
  Storage m_storage;
};
class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<hkUint32> > > {};
class hkbGeneratorOutput {
public:
  struct OutputSetup {
    int m_numBones;
    int m_numRagdollBones, m_numAttributes, m_numHands, m_numFloatSlots;
    int m_numTracks;
    hkBitField m_enabledTracks;
    ~OutputSetup() throw() {}
    OutputSetup() throw() : m_numBones(0), m_numRagdollBones(0), m_numAttributes(0), m_numHands(0), m_numFloatSlots(0), m_numTracks(21) {}
  };
  enum TrackFlags { TRACK_CLEAR_MASK = 3, TRACK_VARIABLE_SIZE_MASK = 12 };
  struct TrackHeader {
    hkInt16 m_capacity, m_numData, m_dataOffset, m_elementSizeBytes;
    hkReal m_onFraction;
    hkFlags<TrackFlags, hkInt8> m_flags;
    hkInt8 m_type;
  };
  struct TrackMasterHeader { hkInt32 m_numBytes, m_numTracks; hkInt8 m_unused[8]; };
  struct Tracks {
    TrackMasterHeader m_masterHeader;
    TrackHeader m_trackHeaders[1];
  };
  hkbGeneratorOutput(const OutputSetup &setup) throw();
  ~hkbGeneratorOutput() throw() {
    if (m_deleteTracks) {
      void *p = m_tracks;
      hkMemoryRouter::easyFree(hkMemoryRouter::getInstance().heap(), p);
    }
  }
  void clearTracks() {
    int i = 0;
    if (i < m_tracks->m_masterHeader.m_numTracks) {
      hkInt32 offset = 0;
      do {
      ((TrackHeader *)((char *)m_tracks->m_trackHeaders + offset))->m_onFraction = 0.0f;
      ((TrackHeader *)((char *)m_tracks->m_trackHeaders + offset))->m_flags.clear(TRACK_CLEAR_MASK);
      if (((TrackHeader *)((char *)m_tracks->m_trackHeaders + offset))->m_flags.anyIsSet(TRACK_VARIABLE_SIZE_MASK))
        ((TrackHeader *)((char *)m_tracks->m_trackHeaders + offset))->m_numData = 0;
        i++;
        offset += sizeof(TrackHeader);
      } while (i < m_tracks->m_masterHeader.m_numTracks);
    }
  }
  const hkQsTransformf *poseLocal() const {
    return reinterpret_cast<const hkQsTransformf *>(reinterpret_cast<const char *>(m_tracks) +
                                                    m_tracks->m_trackHeaders[2].m_dataOffset);
  }
  const hkQsTransformf *worldFromModel() const {
    return reinterpret_cast<const hkQsTransformf *>(reinterpret_cast<const char *>(m_tracks) +
                                                    m_tracks->m_trackHeaders[0].m_dataOffset);
  }
  Tracks *m_tracks;
  bool m_deleteTracks;
};

class hkbCharacter;
class hkbBehaviorGraph : public hkReferencedObject {
public:
  hkbBehaviorGraph(hkbGenerator *generator, hkbBehaviorGraphData *data) throw();
  virtual ~hkbBehaviorGraph() throw();
  virtual void pad_a();
  virtual void pad_b();
  virtual void pad_c();
  virtual void activate(const hkbContext &context) throw();
  virtual void update(const hkbContext &context, float timestep) throw();
  virtual void deactivate(const hkbContext &context) throw();
  void generate(const hkbContext &context, hkbGeneratorOutput &output, bool setCharacterPose, float timeOffset,
                bool doUpdateActiveNodesFirst) throw();
  char m_pad[0x1b0 - 0x10];
};

struct hkbCharacterSetup {
  char m_pad[0x20];
  hkRefPtr<const hkaSkeleton> m_animationSkeleton;
  char m_pad2[0x30 - 0x28];
  hkRefPtr<hkaSkeletonMapper> m_animationToRagdollSkeletonMapper;
};
class hkbCharacter {
public:
  char m_pad[0x48];
  hkbRagdollInterface *m_ragdollInterface;
  char m_pad2[0x78 - 0x50];
  hkbCharacterSetup *m_setup;
  hkbBehaviorGraph *m_behaviorGraph;
  void setBehavior(hkbBehaviorGraph *newBehavior) throw();
};
struct BehaviorRef {
  hkbBehaviorGraph *m_p;
  BehaviorRef(hkbBehaviorGraph *p) throw() : m_p(p) {
    if (p)
      p->addReference();
  }
  ~BehaviorRef() throw() {
    if (m_p)
      m_p->removeReference();
  }
};
class hkbContext {
public:
  hkbCharacter *m_character;
  char m_pad[0x20 - 8];
  hkQueue<hkbEvent> *m_eventQueue;
  hkbPhysicsInterface *getPhysicsInterface() const throw();
};

class hkbRagdollUtils {
public:
  static void mapAnimationPoseLocalToRagdollPoseModel(const hkQsTransformf *animPoseLocal,
                                                      const hkaSkeletonMapper *animToRagdollMapper,
                                                      hkQsTransformf *ragdollPoseModel) throw();
  static float computeRagdollCenterOfMassFromModelPose(hkbPhysicsInterface *physicsInterface,
                                                       const hkbRagdollInterface *ragdollInterface,
                                                       const hkQsTransformf *modelPose,
                                                       const hkQsTransformf &worldFromModel,
                                                       hkVector4f &com) throw();
};

class hkbPhysicsUtils {
public:
  static void computeComVelocity(hkbGenerator *generator, hkbContext &context, hkReal time,
                                 hkReal deltaTimeForFiniteDifference, hkVector4f &comVelocity);
};

// src: PC_PDB_2019 0x1418a94a0
void hkbPhysicsUtils::computeComVelocity(hkbGenerator *generator, hkbContext &context, hkReal time,
                                         hkReal deltaTimeForFiniteDifference, hkVector4f &comVelocity) {
  hkQueue<hkbEvent> eventQueue;
  hkQueue<hkbEvent> *oldQueue = context.m_eventQueue;
  context.m_eventQueue = &eventQueue;
  hkbBehaviorGraph behavior(generator, 0);
  BehaviorRef oldBehavior(context.m_character->m_behaviorGraph);
  context.m_character->setBehavior(&behavior);
  behavior.activate(context);
  behavior.update(context, time);
  hkbPhysicsInterface *physicsInterface = context.getPhysicsInterface();
  if (context.m_character) {
    hkbRagdollInterface *ragdollInterface = context.m_character->m_ragdollInterface;
    if (ragdollInterface && physicsInterface) {
      hkbCharacterSetup *characterSetup = context.m_character->m_setup;
      int numPoseLocal = characterSetup->m_animationSkeleton->m_bones.getSize();
      int numRagdollBones = static_cast<hkInt16>(ragdollInterface->getSkeleton()->m_bones.getSize());
      hkLocalBuffer<hkQsTransformf> poseBuffer(numRagdollBones);
      hkQsTransformf *ragdollPoseModel = poseBuffer.begin();
      hkVector4f endCom, beginCom;
      hkbGeneratorOutput::OutputSetup setup;
      setup.m_numBones = numPoseLocal;
      hkbGeneratorOutput output(setup);
      behavior.generate(context, output, false, 0.0f, false);
      hkbRagdollUtils::mapAnimationPoseLocalToRagdollPoseModel(output.poseLocal(), characterSetup->m_animationToRagdollSkeletonMapper,
                                                               ragdollPoseModel);
      hkbRagdollUtils::computeRagdollCenterOfMassFromModelPose(physicsInterface, ragdollInterface, ragdollPoseModel,
                                                               *output.worldFromModel(), beginCom);
      behavior.update(context, deltaTimeForFiniteDifference);
      output.clearTracks();
      behavior.generate(context, output, false, 0.0f, false);
      hkbRagdollUtils::mapAnimationPoseLocalToRagdollPoseModel(output.poseLocal(), characterSetup->m_animationToRagdollSkeletonMapper,
                                                               ragdollPoseModel);
      hkbRagdollUtils::computeRagdollCenterOfMassFromModelPose(physicsInterface, ragdollInterface, ragdollPoseModel,
                                                               *output.worldFromModel(), endCom);
      behavior.deactivate(context);
      context.m_character->setBehavior(oldBehavior.m_p);
      hkVector4f displacement;
      displacement.setSub(endCom, beginCom);
      const float inverse = DAT_142c48d60 / deltaTimeForFiniteDifference;
      hkVector4f velocityScale; velocityScale.m_quad = _mm_set1_ps(inverse); comVelocity.setMul(velocityScale, displacement);
      context.m_eventQueue = oldQueue;

    }
  }
}
}   // namespace f4m_1418a94a0
#pragma pop_macro("g_vectorfConstants")

// @f4 0x1418a9e00
namespace f4m_1418a9e00 {
class hkFinishLoadedObjectFlag
{
public:
    int m_finishing;
};

class hkbNode
{
public:
    hkbNode(hkFinishLoadedObjectFlag flag);
    virtual ~hkbNode();

    unsigned char m_padding08_43[0x43 - 0x08];
    unsigned char m_flagsByte;
    unsigned char m_padding44_50[0x50 - 0x44];
};

class hkbGeneratorPartitionInfo
{
public:
    hkbGeneratorPartitionInfo();
    unsigned char m_padding[0x38];
};

class hkbGenerator : public hkbNode
{
public:
    hkbGenerator(hkFinishLoadedObjectFlag flag);

    hkbGeneratorPartitionInfo m_partitionInfo;
};

inline hkbGenerator::hkbGenerator(hkFinishLoadedObjectFlag flag)
    : hkbNode(flag)
{
}

class hkStringPtr
{
public:
    hkStringPtr(hkFinishLoadedObjectFlag flag);
    const char* m_string;
};

class hkbBehaviorReferenceGenerator : public hkbGenerator
{
public:
    hkbBehaviorReferenceGenerator(hkFinishLoadedObjectFlag flag);

    hkStringPtr m_behaviorName;
};

// src: PC_PDB_2019 0x1418a9e00
hkbBehaviorReferenceGenerator::hkbBehaviorReferenceGenerator(hkFinishLoadedObjectFlag flag)
    : hkbGenerator(flag)
    , m_behaviorName(flag)
{
    if (flag.m_finishing)
        m_flagsByte = 2;
}
}   // namespace f4m_1418a9e00
