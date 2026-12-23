// src/f4staging/f4blk_141f50000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <new>
#include <intrin.h>

// @f4 0x141f51400
#pragma push_macro("g_vectorfConstants")
namespace f4m_141f51400 {
#define g_vectorfConstants DAT_143828450
extern void FUN_1416550a0(void *dst, const void *src, int bytes);
extern void FUN_1418a6e70(int numWeightsBones, float *weightsInOut);
class hkbGeneratorPartitionInfo {
public:
  hkbGeneratorPartitionInfo();
};
class hkbGeneratorOutput {
public:
  struct TrackHeader {
    short m_capacity, m_numData, m_dataOffset, m_elementSizeBytes;
    float m_onFraction;
    unsigned char m_flags, m_type;
  };
  struct Tracks {
    int m_sizeBytes, m_numTracks;
    int reserved[2];
    TrackHeader m_trackHeaders[1];
  };
  struct OutputSetup {
    int m_numBones, m_numRagdollBones, m_numAttributes, m_numHands,
        m_numFloatSlots, m_numTracks;
    struct {
      hkArray<unsigned> words;
      int numBits;
    } m_enabledTracks;
    OutputSetup()
        : m_numBones(0), m_numRagdollBones(0), m_numAttributes(0),
          m_numHands(0), m_numFloatSlots(0), m_numTracks(21) {
      m_enabledTracks.numBits = 0;
    }
  };
  Tracks *m_tracks;
  bool m_deleteTracks;
  hkbGeneratorOutput(const OutputSetup &);
  ~hkbGeneratorOutput() {
    if (m_deleteTracks) {
      Tracks *tracks = m_tracks;
      hkMemoryRouter::easyFree(hkMemoryRouter::getInstance().heap(), tracks);
    }
  }
  bool hasTrack(int i) const {
    return m_tracks->m_numTracks > i &&
           !(m_tracks->m_trackHeaders[i].m_flags & 16);
  }
  int numBones() const {
    return hasTrack(2) ? m_tracks->m_trackHeaders[2].m_numData : 0;
  }
  char *data(int i) const {
    return reinterpret_cast<char *>(m_tracks) +
           m_tracks->m_trackHeaders[i].m_dataOffset;
  }
  hkQsTransformf *pose() const {
    return reinterpret_cast<hkQsTransformf *>(data(2));
  }
  float *weights() const {
    return reinterpret_cast<float *>(pose() +
                                     m_tracks->m_trackHeaders[2].m_numData);
  }
  hkQsTransformf &transform(int i) const {
    return *reinterpret_cast<hkQsTransformf *>(data(i));
  }
  void setValid(int i) { m_tracks->m_trackHeaders[i].m_onFraction = 1.0f; }
};
class hkaSkeleton;
struct hkbCharacterSetup {
  char skeletonMappers[32];
  const hkaSkeleton *m_animationSkeleton;
};
struct hkbCharacter {
  char characterState[48];
  hkbGeneratorOutput *m_generatorOutput;
  char drivers[64];
  hkbCharacterSetup *m_setup;
};
class hkbContext {
public:
  hkbCharacter *m_character;
};
class hkbBlendingTransitionEffect {
  char state[312];

public:
  virtual void generate(const hkbContext &, const hkbGeneratorOutput **,
                        hkbGeneratorOutput &, float) const;
};
class hkbHoldFromBlendingTransitionEffect : public hkbBlendingTransitionEffect {
  mutable hkQsTransformf *m_heldFromPose;
  mutable int m_heldFromPoseSize;
  mutable hkQsTransformf m_heldWorldFromModel;
  mutable const hkaSkeleton *m_heldFromSkeleton;

public:
  virtual void generate(const hkbContext &, const hkbGeneratorOutput **,
                        hkbGeneratorOutput &, float) const;
};
// src: PC_PDB_2019 0x141f51400
void hkbHoldFromBlendingTransitionEffect::generate(
    const hkbContext &context, const hkbGeneratorOutput **activeChildrenOutput,
    hkbGeneratorOutput &output, float timeOffset) const {
  if (!m_heldFromSkeleton) {
    if (output.numBones() > 0) {
      m_heldFromSkeleton = context.m_character->m_setup->m_animationSkeleton;
      int n = output.numBones();
      if (m_heldFromPoseSize != n) {
        hkQsTransformf *oldPose = m_heldFromPose;
        hkMemoryRouter::easyFree(hkMemoryRouter::getInstance().heap(), oldPose);
        m_heldFromPose = static_cast<hkQsTransformf *>(
            hkMemoryRouter::easyAlloc(hkMemoryRouter::getInstance().heap(),
                                      n * sizeof(hkQsTransformf)));
        m_heldFromPoseSize = n;
      }
      FUN_1416550a0(m_heldFromPose,
                    context.m_character->m_generatorOutput->pose(),
                    n * sizeof(hkQsTransformf));
    }
    m_heldWorldFromModel = context.m_character->m_generatorOutput->transform(0);
  }
  const hkbGeneratorOutput *activeChildrenOutputB[2];
  hkbGeneratorOutput::OutputSetup setup;
  setup.m_numBones = m_heldFromPoseSize;
  hkbGeneratorOutput outputA(setup);
  if (outputA.hasTrack(2)) {
    FUN_1416550a0(outputA.pose(), m_heldFromPose,
                  m_heldFromPoseSize * sizeof(hkQsTransformf));
    float *w = outputA.weights();
    FUN_1418a6e70(m_heldFromPoseSize, w);
    w[m_heldFromPoseSize] = 1.0f;
    hkQsTransformf *pose = outputA.pose();
    int n = outputA.hasTrack(2)
                ? outputA.m_tracks->m_trackHeaders[2].m_numData + 1
                : 0;
    new (reinterpret_cast<float *>(
             pose + outputA.m_tracks->m_trackHeaders[2].m_numData) +
         ((n + 3) & ~3)) hkbGeneratorPartitionInfo;
    outputA.setValid(2);
  }
  outputA.transform(0) = m_heldWorldFromModel;
  outputA.setValid(0);
  if (outputA.hasTrack(1)) {
    outputA.transform(1).setIdentity();
    outputA.setValid(1);
  }
  activeChildrenOutputB[1] = &outputA;
  activeChildrenOutputB[0] = activeChildrenOutput[0];
  hkbBlendingTransitionEffect::generate(context, activeChildrenOutputB, output,
                                        0.0f);
}
}   // namespace f4m_141f51400
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141f51bc0
#pragma push_macro("HK_FORCE_INLINE")
namespace f4m_141f51bc0 {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (blockAlloc is slot 1)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
};
// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long DAT_145b02960;
// The allocators of one thread.  src: modding community (Buffout 4 PDB)
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960)); }
    hkMemoryAllocator& heap() { return *m_heap; }
    // The stack, temp and solver allocators before the heap.  src: reasoned
    uint8_t pad00[0x58];
    hkMemoryAllocator* m_heap;
};

// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject {
public:
    // Slot order: src: reasoned (deleteThisReferencedObject is slot 3)
    virtual ~hkReferencedObject();
    virtual void* getClassType();
    virtual void* __first_virtual_table_function__();
    virtual void deleteThisReferencedObject();

    // Havok objects come from the thread's heap.  src: reasoned
    void* operator new(size_t numBytes) { return hkMemoryRouter::getInstance().heap().blockAlloc((int)numBytes); }

    // Adds one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    HK_FORCE_INLINE void addReference()
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }
    // Drops one reference.  src: reasoned
    HK_FORCE_INLINE void removeReference()
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((newValue & 0xFFFF) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    union {
        long m_memSizeAndRefCount;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSize;
        };
    };
};

// A counted reference to a Havok object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkRefPtr {
public:
    hkRefPtr() : m_pntr(0) {}
    HK_FORCE_INLINE hkRefPtr(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
            rp.m_pntr->addReference();
        m_pntr = rp.m_pntr;
    }
    HK_FORCE_INLINE hkRefPtr& operator=(T* e)
    {
        if (e)
            e->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = e;
        return *this;
    }
    HK_FORCE_INLINE hkRefPtr& operator=(const hkRefPtr& rp)
    {
        if (rp.m_pntr)
            rp.m_pntr->addReference();
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = rp.m_pntr;
        return *this;
    }
    HK_FORCE_INLINE void setAndDontIncrementRefCount(T* e)
    {
        if (m_pntr && m_pntr != e)
            m_pntr->removeReference();
        m_pntr = e;
    }
    T* val() const { return m_pntr; }
    T* operator->() const { return m_pntr; }
    operator T*() const { return m_pntr; }
    T* m_pntr;
};

class hkbVariableBindingSet : public hkReferencedObject {
};
// An object whose properties can be bound to behavior variables.  src: modding community (Buffout 4 PDB)
class hkbBindable : public hkReferencedObject {
public:
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;  // +10
    uint8_t m_cachedBindables[0x10];                       // +18
    bool m_areBindablesCached;                             // +28
    bool m_hasEnableChanges;                               // +29
};
// A node of a behavior graph.  src: modding community (Buffout 4 PDB)
class hkbNode : public hkbBindable {
protected:
    // src: PC_PDB_2019 (bound name)
    hkbNode(const hkbNode& other);
public:
    uint64_t m_userData;    // +30
    const char* m_name;     // +38
    uint8_t pad40[0x10];
};
// A node that changes the pose or the character.  src: modding community (Buffout 4 PDB)
class hkbModifier : public hkbNode {
protected:
    hkbModifier(const hkbModifier& other) : hkbNode(other), m_enable(other.m_enable) {}
public:
    bool m_enable;          // +50
};
class hkbEventPayload : public hkReferencedObject {
};
// An event with its payload.  src: modding community (Buffout 4 PDB)
class hkbEventBase {
public:
    HK_FORCE_INLINE hkbEventBase(int id) { m_id = id; }
    int m_id;
    hkRefPtr<hkbEventPayload> m_payload;
};
class hkbEventProperty : public hkbEventBase {
public:
    HK_FORCE_INLINE hkbEventProperty(const hkbEventProperty& other) : hkbEventBase(other.m_id) { m_payload = other.m_payload.val(); }
};
// A list of bones.  src: modding community (Buffout 4 PDB)
class hkbBoneIndexArray : public hkbBindable {
public:
    // src: PC_PDB_2019 (bound name)
    hkbBoneIndexArray(const hkbBoneIndexArray& other);
    uint8_t m_boneIndices[0x10];
};
// How a generator's bones are split between partitions.  src: modding community (Buffout 4 PDB)
class hkbGeneratorPartitionInfo {
public:
    // src: PC_PDB_2019 (bound name)
    hkbGeneratorPartitionInfo();
    uint8_t pad00[0x28];
};
// A node that makes a pose.  src: modding community (Buffout 4 PDB)
class hkbGenerator : public hkbNode {
protected:
    hkbGenerator(const hkbGenerator& other) : hkbNode(other), m_syncInfo(0) {}
public:
    hkbGeneratorPartitionInfo m_partitionInfo;  // +50
    void* m_syncInfo;                           // +78
    uint64_t pad80;
};
// Pins chosen bones of one generator's pose to another's.  src: PC_PDB_2019 (class name, field names and types)
class hkbPinBonesGenerator : public hkbGenerator {
public:
    // src: PC_PDB_2019 0x141f51bc0
    hkbPinBonesGenerator(const hkbPinBonesGenerator& pinBoneGen);

    hkRefPtr<hkbGenerator> m_referenceFrameGenerator;  // +88
    hkRefPtr<hkbGenerator> m_pinnedGenerator;          // +90
    hkRefPtr<hkbBoneIndexArray> m_boneIndices;         // +98
    float m_fraction;                                  // +A0
};

// Copies the generator; a bone list with bindings gets its own copy.  src: PC_PDB_2019 0x141f51bc0
hkbPinBonesGenerator::hkbPinBonesGenerator(const hkbPinBonesGenerator& pinBoneGen) :
    hkbGenerator(pinBoneGen), m_referenceFrameGenerator(pinBoneGen.m_referenceFrameGenerator),
    m_pinnedGenerator(pinBoneGen.m_pinnedGenerator), m_fraction(1.0f)
{
    if (pinBoneGen.m_boneIndices) {
        if (!pinBoneGen.m_boneIndices->m_variableBindingSet)
            m_boneIndices = pinBoneGen.m_boneIndices;
        else
            m_boneIndices.setAndDontIncrementRefCount(new hkbBoneIndexArray(*pinBoneGen.m_boneIndices));
    }
}
}   // namespace f4m_141f51bc0
#pragma pop_macro("HK_FORCE_INLINE")
