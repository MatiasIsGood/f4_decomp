// src/f4staging/f4blk_141ee0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141eeba90
namespace f4m_141eeba90 {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?setGenerator@hkbLayerGenerator@@QEAAXHPEAVhkbGenerator@@@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuBehavior/Behavior/hkbBehavior.h -Gd -TP
// source: Havok/Behavior/Behavior/Generator/Blender/Layer/hkbLayerGenerator.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
class hkClass;
class hkPseudoRandomGenerator;
class hkbBehaviorGraph;
class hkbBehaviorGraphData;
class hkbBindable;
class hkbBindableCollector;
class hkbBoneWeightArray;
class hkbContext;
class hkbGenerateNodesJob;
class hkbGenerator;
class hkbGeneratorPartitionInfo;
class hkbGeneratorSyncInfo;
class hkbLayer;
class hkbLayerGenerator;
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
class hkbLayerGenerator : public hkbGenerator
{
public:
	struct LayerInternalState;
	enum LayerFlagBits {};
	void setGenerator(int index, hkbGenerator * generator);
	hkArray<hkbLayer *,hkContainerHeapAllocator> m_layers;
	short m_indexOfSyncMasterChild;
	hkFlags<hkbLayerGenerator::LayerFlagBits,unsigned short> m_flags;
	int m_numActiveLayers;
	hkArray<hkbLayerGenerator::LayerInternalState,hkContainerHeapAllocator> m_layerInternalStates;
	hkBool m_initSync;
};
class hkbLayer : public hkbBindable
{
public:
	hkbLayer();
	hkbGenerator* m_generator;
	float m_weight;
	hkRefPtr<hkbBoneWeightArray> m_boneWeights;
	float m_fadeInDuration;
	float m_fadeOutDuration;
	int m_onEventId;
	int m_offEventId;
	hkBool m_onByDefault;
	hkBool m_useMotion;
	hkBool m_forceFullFadeDurations;
};
void hkbLayerGenerator::setGenerator(int index, hkbGenerator* generator)
{
    if (generator)
    {
        generator->addReference();
    }
    if (m_layers.getSize() <= index)
    {
        hkArray<hkbLayer*>& layers = m_layers;
        layers.setSize(index + 1, 0);
        layers[index] = new hkbLayer();
    }
    else
    {
        hkbLayer* layer = m_layers[index];
        if (layer->m_generator)
        {
            layer->m_generator->removeReference();
        }
    }
    m_layers[index]->m_generator = generator;
}
}   // namespace f4m_141eeba90

// @f4 0x141eebe80
namespace f4m_141eebe80 {
class hkFinishLoadedObjectFlag
{
public:
    int m_finishing;
};

template <class T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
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
    unsigned char m_storage[0x38];
};

class hkbLayer;
struct hkbLayerGenerator_LayerInternalState;

struct hkLayerInternalStates
{
    hkbLayerGenerator_LayerInternalState* m_data;
    int m_size;
    int m_capacityAndFlags;

    hkLayerInternalStates()
    {
        m_capacityAndFlags = 0x80000000;
        m_data = nullptr;
        m_size = 0;
    }
};

class hkbGenerator : public hkbNode
{
public:
    hkbGenerator(hkFinishLoadedObjectFlag flag);

    hkbGeneratorPartitionInfo m_partitionInfo;
};

class hkbLayerGenerator : public hkbGenerator
{
public:
    hkbLayerGenerator(hkFinishLoadedObjectFlag flag);

    hkArray<hkbLayer*> m_layers;
    short m_indexOfSyncMasterChild;
    unsigned short m_flags;
    int m_numActiveLayers;
    hkLayerInternalStates m_layerInternalStates;
    unsigned char m_initSync;
    unsigned char m_paddingB1_B8[0xb8 - 0xb1];
};

inline hkbGenerator::hkbGenerator(hkFinishLoadedObjectFlag flag)
    : hkbNode(flag)
{
}

// src: PC_PDB_2019 0x141eebe80
hkbLayerGenerator::hkbLayerGenerator(hkFinishLoadedObjectFlag flag)
    : hkbGenerator(flag)
{
    if (flag.m_finishing)
    {
        m_flagsByte = 0xa;
    }
}
}   // namespace f4m_141eebe80
