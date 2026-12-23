// src/f4staging/f4blk_1418c0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1418ccc80
namespace f4m_1418ccc80 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
};


void FUN_1418ccc80(Object* apArg1)
{
    apArg1->vf25();
}
}   // namespace f4m_1418ccc80

// @f4 0x1418ccc90
namespace f4m_1418ccc90 {
class hkbBlenderGenerator
{
public:
    virtual void startEcho(float echoDuration);

    char m_generatorBase[0xCC];
    int m_numActiveChildren;
    short m_beginIntervalIndex;
    short m_endIntervalIndex;
    bool m_initSync;
    bool m_doSubtractiveBlend;
};

// Echoes are not blended: just resync the children on the next update.
// src: PC_PDB_2019 0x1418ccc90
void hkbBlenderGenerator::startEcho(float echoDuration)
{
    m_initSync = true;
}
}   // namespace f4m_1418ccc90

// @f4 0x1418ccca0
namespace f4m_1418ccca0 {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?setGenerator@hkbBlenderGenerator@@QEAAXHPEAVhkbGenerator@@@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuBehavior/Behavior/hkbBehavior.h -Gd -TP
// source: Havok/Behavior/Behavior/Generator/Blender/hkbBlenderGenerator.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
class hkClass;
class hkPseudoRandomGenerator;
class hkbBehaviorGraph;
class hkbBehaviorGraphData;
class hkbBindable;
class hkbBindableCollector;
class hkbBlenderGenerator;
class hkbBlenderGeneratorChild;
class hkbBoneWeightArray;
class hkbContext;
class hkbGenerateNodesJob;
class hkbGenerator;
class hkbGeneratorPartitionInfo;
class hkbGeneratorSyncInfo;
class hkbNode;
struct hkbNodeChildInfo;
struct hkbNodeInfo;
struct hkbNodePartitionInfo;
class hkbStateListener;
class hkbStateMachine;
class hkbSymbolIdMap;
struct hkbSyncVariableSetup;
class hkbVariableBindingSet;
class hkbVariableValueSet;
enum hkbNodeType {};
class hkbGeneratorPartitionInfo
{
public:
	unsigned int m_boneMask[8];
	unsigned int m_partitionMask[1];
	short m_numBones;
	short m_numMaxPartitions;
};
class hkbBindable : public hkReferencedObject
{
public:
	hkbBindable() throw() : m_variableBindingSet(0), m_areBindablesCached(false), m_hasEnableChanged(false) {}
	hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
	hkArray<hkbBindable *,hkContainerHeapAllocator> m_cachedBindables;
	hkBool m_areBindablesCached;
	hkBool m_hasEnableChanged;
};
class hkbNode : public hkbBindable
{
public:
	enum CloneState {};
	unsigned __int64 m_userData;
	hkStringPtr m_name;
	unsigned short m_id;
	hkEnum<hkbNode::CloneState,signed char> m_cloneState;
	hkEnum<hkbNodeType,unsigned char> m_type;
	hkbNodeInfo* m_nodeInfo;
};
class hkbGenerator : public hkbNode
{
public:
	hkbGeneratorPartitionInfo m_partitionInfo;
	hkbGeneratorSyncInfo* m_syncInfo;
	char m_pad[4];
};
class hkbBlenderGenerator : public hkbGenerator
{
public:
	struct ChildInternalState;
	void setGenerator(int index, hkbGenerator * generator);
	float m_referencePoseWeightThreshold;
	float m_blendParameter;
	float m_minCyclicBlendParameter;
	float m_maxCyclicBlendParameter;
	short m_indexOfSyncMasterChild;
	short m_flags;
	hkBool m_subtractLastChild;
	hkArray<hkbBlenderGeneratorChild *,hkContainerHeapAllocator> m_children;
	hkArray<hkbBlenderGenerator::ChildInternalState,hkContainerHeapAllocator> m_childrenInternalStates;
	hkArray<short,hkContainerHeapAllocator> m_sortedChildren;
	float m_endIntervalWeight;
	int m_numActiveChildren;
	short m_beginIntervalIndex;
	short m_endIntervalIndex;
	hkBool m_initSync;
	hkBool m_doSubtractiveBlend;
};
class hkbVariableBindingSet : public hkReferencedObject
{
public:
	struct Binding;
	hkArray<hkbVariableBindingSet::Binding,hkContainerHeapAllocator> m_bindings;
	int m_indexOfBindingToEnable;
	hkBool m_hasOutputBinding;
	hkBool m_initializedOffsets;
};
class hkbBlenderGeneratorChild : public hkbBindable
{
public:
	hkbBlenderGeneratorChild() throw() : m_generator(0), m_boneWeights(0), m_weight(1.0f), m_worldFromModelWeight(1.0f) {}
	hkbGenerator* m_generator;
	hkRefPtr<hkbBoneWeightArray> m_boneWeights;
	float m_weight;
	float m_worldFromModelWeight;
	unsigned char pad_0048[0x8];
};
class hkbBoneWeightArray : public hkbBindable
{
public:
	hkArray<float,hkContainerHeapAllocator> m_boneWeights;
};
typedef hkbVariableBindingSet hkbVariableBindingSet_t;
typedef hkbBoneWeightArray hkbBoneWeightArray_t;
void hkbBlenderGenerator::setGenerator(int index, hkbGenerator* generator)
{
    if (generator)
    {
        generator->addReference();
    }
    if (m_children.getSize() <= index)
    {
        m_children.setSize(index + 1, 0);
        m_children[index] = new hkbBlenderGeneratorChild();
    }
    else
    {
        hkbGenerator* old = m_children[index]->m_generator;
        if (old)
        {
            old->removeReference();
        }
    }
    m_children[index]->m_generator = generator;
}
}   // namespace f4m_1418ccca0
