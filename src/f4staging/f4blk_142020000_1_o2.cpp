// src/f4staging/f4blk_142020000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <emmintrin.h>

// @f4 0x142021170
namespace f4m_142021170 {
template <typename ArrayType>
struct hkBitFieldStorage
{
    ArrayType m_words;
    int m_numBits;
};

// Forced inline: Havok HK_FORCE_INLINE SSE2 hkMath::countBitsSet
static __forceinline int hkCountBitsSet(unsigned int value)
{
    const __m128i m1 = _mm_set1_epi8(0x55);
    const __m128i m2 = _mm_set1_epi8(0x33);
    const __m128i m4 = _mm_set1_epi8(0x0f);

    __m128i v = _mm_cvtsi32_si128(static_cast<int>(value));
    v = _mm_add_epi8(_mm_and_si128(v, m1), _mm_and_si128(_mm_srli_epi16(v, 1), m1));
    v = _mm_add_epi8(_mm_and_si128(v, m2), _mm_and_si128(_mm_srli_epi16(v, 2), m2));
    v = _mm_and_si128(_mm_add_epi8(v, _mm_srli_epi16(v, 4)), m4);
    __m128i acc = _mm_sad_epu8(v, _mm_setzero_si128());
    acc = _mm_add_epi32(_mm_shuffle_epi32(acc, _MM_SHUFFLE(1, 0, 3, 2)), acc);
    return _mm_cvtsi128_si32(acc);
}

template <typename Storage>
class hkBitFieldBase
{
public:
    static int countOnes(const unsigned int* words, int numBits)
    {
        int count = 0;
        int numShifts = (numBits - 1) & 31;
        unsigned int mask = ((~(~0u << numShifts)) << 1) | 1u;
        int numWords = (numBits + 31) >> 5;
        for (int i = numWords - 1; i >= 0; --i) {
            unsigned int c = words[i] & mask;
            mask = 0xffffffffu;
            count += hkCountBitsSet(c);
        }
        return count;
    }
};

typedef hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator> > > hkBitField;

struct hkbGeneratorPartitionInfo
{
    enum
    {
        MAX_NUM_BONES = 256,
        MAX_NUM_PARTITIONS = 32,
    };

    // Forced inline: Havok HK_FORCE_INLINE in hkbGeneratorPartitionInfo.inl
    __forceinline bool hasPartitions() const
    {
        return m_numMaxPartitions > 0;
    }

    // Forced inline: Havok HK_FORCE_INLINE in hkbGeneratorPartitionInfo.inl
    __forceinline bool isAllPartitions() const
    {
        return !hasPartitions() || ((short)hkBitField::countOnes(m_partitionMask, MAX_NUM_PARTITIONS) == m_numMaxPartitions);
    }

    // Forced inline: Havok HK_FORCE_INLINE in hkbGeneratorPartitionInfo.inl
    __forceinline bool hasSameNumBones(const hkbGeneratorPartitionInfo& info, short numBonesInOutput) const
    {
        return (isAllPartitions() && info.isAllPartitions()) || m_numBones == numBonesInOutput;
    }

    unsigned int m_boneMask[(MAX_NUM_BONES + 31) / 32];
    unsigned int m_partitionMask[(MAX_NUM_PARTITIONS + 31) / 32];
    short m_numBones;
    short m_numMaxPartitions;
};

class hkbNode;
class hkbBehaviorGraph;

struct hkbNodeChildInfo
{
    hkbNode* m_node;
    hkbNode* m_nodeClone;
    char m_ignoreEvents;
    char m_reset;
    char m_syncToParent;
    char m_stopped;
};

struct hkbNodeInfo
{
    hkbNode* m_nodeTemplate;
    hkbNode* m_nodeClone;
    hkbBehaviorGraph* m_behavior;
    hkbNode* m_rootwardmostParentClone;
    hkbNode* m_parentClone;
    hkArray<hkbNodeChildInfo> m_activeChildren;
    short m_index;
    unsigned char m_numParents;
    unsigned char m_countParents;
};

class hkbNode : public hkReferencedObject
{
public:
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22();

    char m_bindablePad[0x30 - 0x10];
    unsigned long long m_userData;
    const char* m_name;
    unsigned short m_id;
    signed char m_cloneState;
    unsigned char m_type;
    hkbNodeInfo* m_nodeInfo;
};

class hkbGenerator : public hkbNode
{
public:
    virtual void generate() const = 0;
    virtual bool canRecycleOutput() const;

    // Forced inline: Havok HK_FORCE_INLINE in hkbGenerator.inl
    __forceinline const hkbGeneratorPartitionInfo& getPartitionInfo() const
    {
        return m_partitionInfo;
    }

    hkbGeneratorPartitionInfo m_partitionInfo;
    void* m_syncInfo;
    char m_pad[4];
};

// src: Havok Behavior SDK (hkbCpuUtils output recycling check)
bool canRecycleOutput(const hkbNodeInfo& nodeInfo, const void* workingData, short numBonesInOutput)
{
    const hkbGenerator* gen = static_cast<const hkbGenerator*>(nodeInfo.m_nodeClone);
    if (nodeInfo.m_activeChildren.getSize() > 0 || gen->m_type == 6) {
        if (gen->canRecycleOutput()) {
            const hkbGenerator* childGen = static_cast<const hkbGenerator*>(nodeInfo.m_activeChildren[0].m_nodeClone);
            if (childGen->m_nodeInfo->m_numParents == 1) {
                if (gen->getPartitionInfo().hasSameNumBones(childGen->getPartitionInfo(), numBonesInOutput)) {
                    return true;
                }
            }
        }
    }
    return false;
}
}   // namespace f4m_142021170

// @f4 0x142021230
namespace f4m_142021230 {
int FUN_1414b0240(void* obj);

float FUN_142021230(char* obj)
{
    int result = FUN_1414b0240(obj + 0xa0);
    return (float)(result != 0);
}
}   // namespace f4m_142021230

// @f4 0x1420212e0
namespace f4m_1420212e0 {
extern unsigned long DAT_145b02f18;
extern const char DAT_142c630d0[];
struct hkMonitorStream {
  struct TimerCommand {
    const char *name;
    unsigned ticks;
  };
  char *m_start;
  TimerCommand *m_end;
  char *m_capacity;
  TimerCommand *m_capacityMinus16;
  void timer(const char *name) {
    TimerCommand *entry = m_end;
    if (entry < m_capacityMinus16) {
      entry->name = name;
      entry->ticks = static_cast<unsigned>(__rdtsc());
      m_end = entry + 1;
    }
  }
  static hkMonitorStream &getInstance() {
    return *static_cast<hkMonitorStream *>(TlsGetValue(DAT_145b02f18));
  }
};
class hclClothInstance;
class hclSimClothInstance;
class hclConstraintSet {
public:
  void **vtable;
  void solve(hclSimClothInstance *sim, const hclClothInstance *cloth, int index,
             float strength, bool adapt) const {
    typedef void (*Solve)(const hclConstraintSet *, hclSimClothInstance *,
                          const hclClothInstance *, int, float, bool);
    reinterpret_cast<Solve>(vtable[9])(this, sim, cloth, index, strength,
                                       adapt);
  }
};
struct hclSimClothData {
  struct OverridableSimulationInfo {
    char settings[28];
    bool m_pinchDetectionEnabled;
  };
  char particleAndConstraintData[200];
  const hclConstraintSet **m_antiPinchConstraintSets;
  int m_numAntiPinchSets;
};
struct hclRuntimeCollidable {
  char shapeAndTransforms[128];
  bool m_pinchDetectionEnabled;
  char pinchData[15];
};
class hclSimClothInstance {
public:
  char objectHeader[16];
  hclSimClothData *m_simClothData;
  char simulationState[416];
  int m_runtimeCollidablesSize, m_runtimeCollidablesCapacity;
  hclRuntimeCollidable *m_runtimeCollidables;
  __forceinline int countPinchCollidables() const {
    int pinchCount = 0;
    for (int i = 0; i < m_runtimeCollidablesSize; ++i)
      if (m_runtimeCollidables[i].m_pinchDetectionEnabled)
        ++pinchCount;
    return pinchCount;
  }
  __forceinline bool usePinch() const {
    return getSimulationInfo().m_pinchDetectionEnabled &&
           countPinchCollidables() > 1;
  }
  const hclSimClothData::OverridableSimulationInfo &getSimulationInfo() const;
};
extern "C" void hclCheckKeycode();
extern "C" void hclProcessFlyingColors(char *);
extern char DAT_14657742b;
extern void FUN_142021600(hclSimClothInstance *);
extern void FUN_1420216e0(hclSimClothInstance *, bool, bool, bool, float);
extern void FUN_142025fc0(hclSimClothInstance *, float);
class hclSimulateOperator {
public:
  void _collideAndSolveTaskCpu(const hclClothInstance *, hclSimClothInstance *,
                               float) const;
};

// src: PC_PDB_2019 0x1420212e0
void hclSimulateOperator::_collideAndSolveTaskCpu(
    const hclClothInstance *clothInstance,
    hclSimClothInstance *simClothInstance, float timestep) const {
  if (!DAT_14657742b) {
    hclCheckKeycode();
    hclProcessFlyingColors(&DAT_14657742b);
    if (!DAT_14657742b)
      return;
  }
  hkMonitorStream::getInstance().timer("TtCollide And Solve");
  if (simClothInstance->usePinch()) {
    hkMonitorStream::getInstance().timer("TtzeroCachedContacts");
    FUN_142021600(simClothInstance);
    hkMonitorStream::getInstance().timer(DAT_142c630d0);
    hkMonitorStream::getInstance().timer("TtiterateCollidables pinch-enabled");
    FUN_1420216e0(simClothInstance, true, false, true, timestep);
    hkMonitorStream::getInstance().timer(DAT_142c630d0);
    hkMonitorStream::getInstance().timer("Ttsolve contacts");
    FUN_142025fc0(simClothInstance, timestep);
    hkMonitorStream::getInstance().timer(DAT_142c630d0);
    FUN_1420216e0(simClothInstance, false, true, false, timestep);
    for (int i = 0; i < simClothInstance->m_simClothData->m_numAntiPinchSets;
         ++i)
      simClothInstance->m_simClothData->m_antiPinchConstraintSets[i]->solve(
          simClothInstance, clothInstance, i, 1.0f, false);
  } else {
    FUN_1420216e0(simClothInstance, true, true, false, timestep);
  }
  hkMonitorStream::getInstance().timer(DAT_142c630d0);
}
}   // namespace f4m_1420212e0

// @f4 0x142021600
namespace f4m_142021600 {
class hclSimClothData:public hkReferencedObject {
public:unsigned char simulationData[280];unsigned short m_minPinchedParticleIndex,m_maxPinchedParticleIndex;
};
struct hclContactPointSet {
    struct ContactPoint;
    ContactPoint* m_contactPoints;unsigned short* m_particleIndices;
    hkBool* m_contactEnabled;hkBool* m_particlePinched;char* m_contactPinchPriority;int m_numContactPoints;
};
class hclSimClothInstance:public hkReferencedObject {
public:const hclSimClothData* m_simClothData;unsigned char simulationState[368];hclContactPointSet m_contactPointSet;
};
// src: PC_PDB_2019 0x142021600
void _zeroCachedContacts(hclSimClothInstance* simClothInstance) {
    const hclSimClothData* data=simClothInstance->m_simClothData;
    hkVector4f* enabled=reinterpret_cast<hkVector4f*>(simClothInstance->m_contactPointSet.m_contactEnabled);
    unsigned short count=static_cast<unsigned short>(data->m_maxPinchedParticleIndex-data->m_minPinchedParticleIndex+1);
    unsigned int paddedCount=count+15;
    int quads=paddedCount>>4;
    hkVector4f zero=hkVector4f::getZero();
    for(int i=quads-1;i>=0;--i)*enabled++=zero;
    zero=hkVector4f::getZero();
    hkVector4f* pinched=reinterpret_cast<hkVector4f*>(simClothInstance->m_contactPointSet.m_particlePinched);
    for(int i=quads-1;i>=0;--i)*pinched++=zero;
    hkString::memSet4(simClothInstance->m_contactPointSet.m_contactPinchPriority,-1,(paddedCount&~15u)/4);
}
}   // namespace f4m_142021600
