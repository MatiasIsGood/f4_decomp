// src/f4staging/f4blk_1418c0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1418cb0f0
namespace f4m_1418cb0f0 {
// src: PDB 1.10.155
extern const hkQuadFloat32 DAT_143828480;   // g_vectorfConstants[3]: {1, 1, 1, 1}

// A skeleton the foot IK driver runs on; only the parent list is used here. // src: PDB 1.10.155
struct hkaSkeleton : public hkReferencedObject
{
    hkStringPtr m_name;                                         // 0x10
    hkArray<hkInt16, hkContainerHeapAllocator> m_parentIndices; // 0x18
};

// True when the first three components are finite and have unit length within epsilon.
__forceinline bool isUnitAxis3(const hkVector4f& axis, hkFloat32 epsilon)
{
    if (!axis.isOk3())
        return false;
    const hkSimdFloat32 lenZero = axis.lengthSquared3() - hkSimdFloat32::convert(DAT_143828480);
    hkSimdFloat32 absLenZero;
    absLenZero.setAbs(lenZero);
    return absLenZero < hkSimdFloat32::fromFloat(epsilon);
}

// Configuration of the foot IK driver. // src: PDB 1.10.155
struct hkbFootIkDriverInfo : public hkReferencedObject
{
    // One foot: the three leg bones, the knee axis and the ankle height limits. // src: PDB 1.10.155
    struct __declspec(align(16)) Leg
    {
        hkVector4f m_kneeAxisLS;          // 0x00
        hkVector4f m_footEndLS;           // 0x10
        float m_footPlantedAnkleHeightMS; // 0x20
        float m_footRaisedAnkleHeightMS;  // 0x24
        float m_maxAnkleHeightMS;         // 0x28
        float m_minAnkleHeightMS;         // 0x2c
        float m_maxKneeAngleDegrees;      // 0x30
        float m_minKneeAngleDegrees;      // 0x34
        float m_maxAnkleAngleDegrees;     // 0x38
        hkInt16 m_hipIndex;               // 0x3c
        hkInt16 m_hipSiblingIndex;        // 0x3e
        hkInt16 m_kneeIndex;              // 0x40
        hkInt16 m_kneeSiblingIndex;       // 0x42
        hkInt16 m_ankleIndex;             // 0x44
    };

    hkArray<Leg, hkContainerHeapAllocator> m_legs; // 0x10
};

// Checks that every configured leg is complete, unique, has a normalized knee axis, sane ankle height
// limits and a bone chain that runs ankle -> knee -> hip inside the skeleton.
// src: PC_PDB_2019 0x1418cb0f0
bool FUN_1418cb0f0(const hkbFootIkDriverInfo* self, const hkaSkeleton* skeleton, hkStringPtr& errorString)
{
    const __int64 numLegs = self->m_legs.getSize();
    for (__int64 legIndex = 0; legIndex < numLegs; ++legIndex)
    {
        const hkbFootIkDriverInfo::Leg& leg = self->m_legs.begin()[legIndex];
        if (leg.m_ankleIndex < 0 || leg.m_kneeIndex < 0 || leg.m_hipIndex < 0)
        {
            errorString = "You must specify the three bones for each leg.";
            return false;
        }

        if (leg.m_ankleIndex == leg.m_kneeIndex || leg.m_kneeIndex == leg.m_hipIndex ||
            leg.m_hipIndex == leg.m_ankleIndex)
        {
            errorString = "You must specify unique bone indices for the three bones.";
            return false;
        }

        if (!isUnitAxis3(leg.m_kneeAxisLS, 1e-4f))
        {
            errorString = "The kneeAxisLS must be normalized.";
            return false;
        }

        if (leg.m_minKneeAngleDegrees >= leg.m_maxKneeAngleDegrees)
        {
            errorString = "The maxKneeAngleDegrees must be greater than the minKneeAngleDegrees.";
            return false;
        }

        if (!(leg.m_footPlantedAnkleHeightMS >= leg.m_minAnkleHeightMS) ||
            leg.m_footPlantedAnkleHeightMS > leg.m_maxAnkleHeightMS)
        {
            errorString = "The footPlantedAnkleHeightMS must be between minAnkleHeightMS and maxAnkleHeightMS.";
            return false;
        }

        if (!(leg.m_footRaisedAnkleHeightMS >= leg.m_minAnkleHeightMS) ||
            leg.m_footRaisedAnkleHeightMS > leg.m_maxAnkleHeightMS)
        {
            errorString = "The footRaisedAnkleHeightMS must be between minAnkleHeightMS and maxAnkleHeightMS.";
            return false;
        }

        if (leg.m_footPlantedAnkleHeightMS > leg.m_footRaisedAnkleHeightMS)
        {
            errorString = "The footPlantedAnkleHeightMS cannot be greater than the footRaisedAnkleHeightMS.";
            return false;
        }

        if (skeleton != nullptr)
        {
            int kneeDepth = -1;
            int hipDepth = -1;
            int depth = 0;
            hkInt16 boneIndex = leg.m_ankleIndex;
            while (boneIndex != -1)
            {
                if (boneIndex >= skeleton->m_parentIndices.getSize())
                {
                    errorString = "The selected bones are not contained in the assigned skeleton.";
                    return false;
                }
                if (boneIndex == leg.m_kneeIndex)
                    kneeDepth = depth;
                if (boneIndex == leg.m_hipIndex)
                    hipDepth = depth;
                boneIndex = skeleton->m_parentIndices[boneIndex];
                ++depth;
            }
            if (kneeDepth <= 0 || hipDepth <= 0 || kneeDepth >= hipDepth)
            {
                errorString = "The bones are out of order.  The hip must be rootward of the knee and the knee must "
                              "be rootward of the ankle.";
                return false;
            }
        }
    }
    return true;
}
}   // namespace f4m_1418cb0f0

// @f4 0x1418cb3e0
namespace f4m_1418cb3e0 {
extern "C" void* DAT_142dc2218;
extern "C" void* DAT_142dd0378;
void FUN_1418bb520(void*, int);
void FUN_141872490(void*);

struct hkbNode {
    void* vftable;
    uint8_t pad08[0x48];

    hkbNode(int type)
    {
        FUN_1418bb520(this, type);
    }
};

struct hkbGeneratorPartitionInfo {
    uint8_t data[0x28];

    hkbGeneratorPartitionInfo(int)
    {
        FUN_141872490(this);
    }
};

struct hkbGenerator : hkbNode {
    hkbGeneratorPartitionInfo m_partitionInfo;
    void* m78;
    uint8_t pad80[0x8];

    hkbGenerator(int type)
        : hkbNode(type)
        , m_partitionInfo((vftable = &DAT_142dc2218, 0))
    {
        m78 = 0;
    }
};

struct hkArray {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;

    hkArray()
        : m_data(0)
        , m_size(0)
        , m_capacityAndFlags(0x80000000)
    {
    }
};

struct M9C {
    uint8_t v;
    M9C() : v(0) {}
};

struct MDC {
    uint16_t v;
    MDC() : v(0) {}
};

struct FUN_1418cb3e0 : hkbGenerator {
    void* m88;
    int32_t m90;
    float m94;
    int16_t m98;
    uint16_t m9a;
    M9C m9c;
    hkArray ma0;
    hkArray mb0;
    hkArray mc0;
    void* md0;
    int32_t md8;
    MDC mdc;

    FUN_1418cb3e0();
};

FUN_1418cb3e0::FUN_1418cb3e0()
    : hkbGenerator(3)
    , m88((vftable = &DAT_142dd0378, (void*)0))
    , m90(0)
    , m94(1.0f)
    , m98(-1)
    , m9a(0)
    , m9c()
    , md0(0)
    , md8(0)
    , mdc()
{
}
}   // namespace f4m_1418cb3e0

// @f4 0x1418cb880
namespace f4m_1418cb880 {
class hkbBindable;

class hkbBindableCollector {
public:
    virtual void collectBindable(hkbBindable* bindable) = 0;
};

class hkbBindable {
public:
    virtual ~hkbBindable();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void collectBindables(hkbBindableCollector& collector);

    uint8_t bindableData[0x28];
};

template <class T>
struct hkArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
    int32_t getSize() const { return m_size; }
    T& operator[](int32_t i) { return m_data[i]; }
};

class hkbBlenderGeneratorChild : public hkbBindable {
};

class hkbGenerator : public hkbBindable {
public:
    uint8_t generatorData[0x88 - 0x30];
};

// src: PC_PDB_2019 0x1418cb880
class hkbBlenderGenerator : public hkbGenerator {
public:
    virtual void collectBindables(hkbBindableCollector& collector);

    float m_referencePoseWeightThreshold;
    float m_blendParameter;
    float m_minCyclicBlendParameter;
    float m_maxCyclicBlendParameter;
    int16_t m_indexOfSyncMasterChild;
    int16_t m_flags;
    bool m_subtractLastChild;
    hkArray<hkbBlenderGeneratorChild*> m_children;
};

void hkbBlenderGenerator::collectBindables(hkbBindableCollector& collector)
{
    collector.collectBindable(this);
    int32_t numChildren = m_children.getSize();
    for (int32_t i = 0; i < numChildren; i++) {
        m_children[i]->collectBindables(collector);
    }
}
}   // namespace f4m_1418cb880

// @f4 0x1418cb900
namespace f4m_1418cb900 {
// src: PC_PDB_2019 0x1418cb900 (hkbBlenderGenerator::activate, Havok/Behavior/Behavior/Generator/Blender/hkbBlenderGenerator.cpp)
// Resets the blend interval, sizes the per-child internal states to the child count and clears them, then asks the
// behavior graph to update its active nodes if the children's active flags changed.

class hkMemoryAllocator;

// src: Havok (hkResult)
struct hkResult
{
    hkResult() {}

    int m_enum;
};

// src: Havok (hkArrayUtil)
class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

// src: Havok (hkString::memSet), called by placeholder: the shared map binds another name here
void FUN_1416550c0(void* dst, int c, int n);

extern hkMemoryAllocator DAT_14382a4d0;   // hkContainerHeapAllocator::s_alloc

// src: Havok (hkArray<T, hkContainerHeapAllocator>)
template <class T>
class hkArray
{
public:
    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    T* begin() { return m_data; }

    void reserveExactly(int n)
    {
        if (getCapacity() < n)
            hkArrayUtil::_reserve(DAT_14382a4d0, this, n, sizeof(T));
    }

    void reserve(int n)
    {
        if (getCapacity() < n)
        {
            int cap2 = 2 * getCapacity();
            int newCapacity = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(DAT_14382a4d0, this, newCapacity, sizeof(T));
        }
    }

    void setSize(int n)
    {
        reserve(n);
        m_size = n;
    }

    T* m_data;               // 00
    int m_size;              // 08
    int m_capacityAndFlags;  // 0c
};

class hkbContext;

// src: Havok (hkBool)
class hkBool
{
public:
    hkBool& operator=(bool b) { m_bool = b ? 1 : 0; return *this; }

    char m_bool;
};

// src: Havok (hkbNode)
class hkbNode
{
public:
    virtual ~hkbNode();
};

// src: Havok (hkbGenerator)
class hkbGenerator : public hkbNode
{
public:
    char unk08[0xa0 - 0x08];
};

// src: Havok (hkbBehaviorGraph)
class hkbBehaviorGraph
{
public:
    void requestUpdateActiveNodes(const hkbContext& context, hkbNode* node, bool activeNodesChanged);
};

// src: Havok (hkbCharacter)
class hkbCharacter
{
public:
    char unk00[0x80];
    hkbBehaviorGraph* m_behaviorGraph;   // 80
};

// src: Havok (hkbContext)
class hkbContext
{
public:
    hkbBehaviorGraph* getRootBehavior() const { return m_rootBehavior ? m_rootBehavior : m_character->m_behaviorGraph; }

    hkbCharacter* m_character;           // 00
    hkbBehaviorGraph* m_rootBehavior;    // 08
    hkbBehaviorGraph* m_behavior;        // 10
};

class hkbBlenderGeneratorChild;

// src: PC_PDB_2019 (hkbBlenderGenerator)
class hkbBlenderGenerator : public hkbGenerator
{
public:
    // src: Havok (hkbBlenderGenerator::ChildInternalState)
    struct ChildInternalState
    {
        bool m_isActive;
        bool m_syncNextFrame;
    };

    virtual void activate(const hkbContext& context);

private:
    bool updateChildrenActiveFlags();

public:

    hkArray<hkbBlenderGeneratorChild*> m_children;                // a0
    hkArray<ChildInternalState> m_childrenInternalStates;         // b0
    hkArray<short> m_sortedChildren;                              // c0
    float m_endIntervalWeight;                                    // d0
    int m_numActiveChildren;                                      // d4
    short m_beginIntervalIndex;                                   // d8
    short m_endIntervalIndex;                                     // da
    hkBool m_initSync;                                              // dc
    hkBool m_doSubtractiveBlend;                                    // dd
};

void hkbBlenderGenerator::activate(const hkbContext& context)
{
    m_beginIntervalIndex = 0;
    m_endIntervalIndex = 0;
    m_endIntervalWeight = 0.0f;
    m_initSync = true;

    int numChildren = m_children.getSize();
    m_childrenInternalStates.reserveExactly(numChildren);
    m_childrenInternalStates.setSize(numChildren);
    FUN_1416550c0(m_childrenInternalStates.begin(), 0, numChildren * sizeof(ChildInternalState));

    if (updateChildrenActiveFlags())
        context.getRootBehavior()->requestUpdateActiveNodes(context, this, true);
}
}   // namespace f4m_1418cb900

// @f4 0x1418cbb50
namespace f4m_1418cbb50 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// hkContainerHeapAllocator::s_alloc
extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

template <class T, class Allocator>
class hkArray {
public:
    enum {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = int(0x80000000)
    };

    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    T& operator[](int i) { return m_data[i]; }

    void releaseMemory() {
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0) {
            Allocator::get().bufFree(m_data, getCapacity() * int(sizeof(T)));
        }
    }

    void clearAndDeallocate() {
        m_size = 0;
        releaseMemory();
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkBool {
public:
    char m_bool;

    hkBool& operator=(bool b) {
        m_bool = static_cast<char>(b);
        return *this;
    }
};

class hkbContext;
class hkbBlenderGeneratorChild;

class hkbGenerator {
public:
    virtual ~hkbGenerator();

    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    void* pUnknown78;
    void* pUnknown80;
};

class hkbBlenderGenerator : public hkbGenerator {
public:
    struct ChildInternalState {
        hkBool m_isActive;
        hkBool m_syncNextFrame;
    };

    virtual void deactivate(const hkbContext& context);

    float m_referencePoseWeightThreshold;
    float m_blendParameter;
    float m_minCyclicBlendParameter;
    float m_maxCyclicBlendParameter;
    short m_indexOfSyncMasterChild;
    short m_flags;
    hkBool m_subtractLastChild;
    hkArray<hkbBlenderGeneratorChild*, hkContainerHeapAllocator> m_children;
    hkArray<ChildInternalState, hkContainerHeapAllocator> m_childrenInternalStates;
    hkArray<short, hkContainerHeapAllocator> m_sortedChildren;
    float m_endIntervalWeight;
    int m_numActiveChildren;
};

// src: PC_PDB_2019 0x1418cbb50
void hkbBlenderGenerator::deactivate(const hkbContext& context) {
    m_sortedChildren.clearAndDeallocate();
    const int numChildren = m_childrenInternalStates.getSize();
    for (int i = 0; i < numChildren; i++) {
        m_childrenInternalStates[i].m_isActive = false;
    }
    m_numActiveChildren = 0;
}
}   // namespace f4m_1418cbb50

// @f4 0x1418cbbf0
namespace f4m_1418cbbf0 {
struct Object;

struct Object
{
    uint8_t pad0[0xa8];
    int ma8; // +0xa8
    uint8_t padac[0x28];
    int md4; // +0xd4
};


int FUN_1418cbbf0(Object* apArg1, unsigned char apArg2)
{
    if ((apArg2 & 1) != 0)
    {
        return apArg1->md4;
    }
    return apArg1->ma8;
}
}   // namespace f4m_1418cbbf0

// @f4 0x1418cbc10
namespace f4m_1418cbc10 {
class hkbNode;
struct hkbNodeChildInfo
{
    hkbNode* m_node;
    hkbNode* m_nodeClone;
    hkBool m_ignoreEvents;
    hkBool m_reset;
    hkBool m_syncToParent;
    hkBool m_stopped;
    hkbNodeChildInfo() : m_node(0), m_nodeClone(0), m_ignoreEvents(false), m_reset(false), m_syncToParent(false), m_stopped(false) {}
};

class hkbNode
{
public:
    struct ChildrenInfo
    {
        hkArray<hkbNodeChildInfo>& m_childInfos;
    };
};

class hkbBlenderGeneratorChild
{
public:
    char m_childPad[0x30];
    hkbNode* m_generator;
};

class hkbBlenderGenerator : public hkbNode
{
public:
    struct ChildInternalState
    {
        hkBool m_isActive;
        hkBool m_syncNextFrame;
    };
    virtual void getChildren(int flags, ChildrenInfo& childrenInfo);

    char m_pad0[0x98 - 8];
    hkInt16 m_indexOfSyncMasterChild;
    hkInt16 m_flags;
    char m_pad1[0xa0 - 0x9c];
    hkArray<hkbBlenderGeneratorChild*> m_children;
    hkArray<ChildInternalState> m_childrenInternalStates;
};

// src: PC_PDB_2019 0x1418cbc10
void hkbBlenderGenerator::getChildren(int flags, ChildrenInfo& childrenInfo)
{
    const bool syncAll = (m_flags & 1) && (flags & 1);
    const int n = m_children.getSize();
    int count = 0;
    unsigned int activeOnly = flags & 1;
    if (activeOnly && m_childrenInternalStates.getSize() != m_children.getSize())
    {
        return;
    }
    for (int i = 0; i < n; ++i)
    {
        if (activeOnly && !m_childrenInternalStates.begin()[i].m_isActive)
        {
            continue;
        }
        if (!m_children.begin()[i]->m_generator)
        {
            continue;
        }
        childrenInfo.m_childInfos.setSize(count + 1);
        childrenInfo.m_childInfos[count].m_node = m_children.begin()[i]->m_generator;
        bool sync;
        if (syncAll)
        {
            sync = true;
        }
        else
        {
            sync = (i == m_indexOfSyncMasterChild);
        }
        childrenInfo.m_childInfos[count].m_syncToParent = sync;
        count++;
    }
}
}   // namespace f4m_1418cbc10

// @f4 0x1418cbea0
namespace f4m_1418cbea0 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void FUN_1418cb4b0(uint64_t, uint64_t);

void FUN_1418cbea0(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0xe0));
  if (value1 == 0) {
    return;
  }
  FUN_1418cb4b0((uint64_t)(value1), (uint64_t)(argument1));
  return;
}
}   // namespace f4m_1418cbea0

// @f4 0x1418cbef0
namespace f4m_1418cbef0 {
// addr: 0x1418cbef0
// src: reasoned; forwards a blender generator's generate call to the shared blending routine

class hkbBlenderGenerator;
class hkbGeneratorOutput;
class hkQsTransformf;
class hkaSkeleton;

struct TrackHeader_1418cbef0 {
    char pad00[0x14];
    int16_t dataOffset;
};

struct Tracks_1418cbef0 {
    TrackHeader_1418cbef0* header;
};

struct Rig_1418cbef0 {
    char pad00[0x38];
    const hkQsTransformf* referencePose;
};

struct Setup_1418cbef0 {
    char pad00[0x20];
    Rig_1418cbef0* skeleton;
};

struct ContextData_1418cbef0 {
    char pad00[0x30];
    Tracks_1418cbef0* tracks;
    char pad38[0x40];
    Setup_1418cbef0* setup;
};

struct Context_1418cbef0 {
    ContextData_1418cbef0* data;
};

class UtilsBase_1418cbef0 {
};

class hkbBlenderGeneratorUtils : public UtilsBase_1418cbef0
{
public:
    static void generateInternal(const hkbBlenderGenerator& gen, const hkbGeneratorOutput** childOutputs, hkbGeneratorOutput& output, const hkQsTransformf& worldFromModel, const hkaSkeleton* skeleton, const hkQsTransformf* referencePose);
};

void FUN_1418cbef0(const hkbBlenderGenerator& gen, const Context_1418cbef0& context, const hkbGeneratorOutput** childOutputs, hkbGeneratorOutput& output)
{
    ContextData_1418cbef0* data = context.data;
    Tracks_1418cbef0* tracks = data->tracks;
    Rig_1418cbef0* skeleton = data->setup->skeleton;
    hkbBlenderGeneratorUtils::generateInternal(gen, childOutputs, output, *(const hkQsTransformf*)((char*)tracks->header + tracks->header->dataOffset), (const hkaSkeleton*)skeleton, skeleton->referencePose);
}
}   // namespace f4m_1418cbef0
