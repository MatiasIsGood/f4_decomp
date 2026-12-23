// src/f4staging/f4blk_141740000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1417418a0
namespace f4m_1417418a0 {
class hkbStateListener : public hkReferencedObject {};

template <class T>
struct hkLocalArray : hkArray<T>
{
    __forceinline hkLocalArray(int capacity) : m_initialCapacity(capacity)
    {
        if (capacity)
        {
            this->m_data = hkAllocateStack<T>(capacity);
        }
        else
        {
            this->m_data = 0;
        }
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }
    __forceinline ~hkLocalArray()
    {
        if (m_localMemory == this->m_data)
        {
            this->clear();
        }
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }

    T* m_localMemory;
    int m_initialCapacity;
};

class hkbBehaviorGraph {
  char graphState[0x120];
  hkPointerMap<hkbStateListener*, hkbStateListener*> *m_stateListenerTemplateToCloneMap;
  void discardUnusedStateListenerClones();
};

// src: PC_PDB_2019 0x1417418a0
void hkbBehaviorGraph::discardUnusedStateListenerClones() {
  if (!m_stateListenerTemplateToCloneMap) return;
  hkLocalArray<hkbStateListener*> unusedStateListeners(m_stateListenerTemplateToCloneMap->getSize());
  for (auto it = m_stateListenerTemplateToCloneMap->getIterator();
       m_stateListenerTemplateToCloneMap->isValid(it);
       it = m_stateListenerTemplateToCloneMap->getNext(it)) {
    hkbStateListener *clone = m_stateListenerTemplateToCloneMap->getValue(it);
    hkbStateListener *original = m_stateListenerTemplateToCloneMap->getKey(it);
    if (clone->getReferenceCount() == 1) {
      clone->removeReference();
      unusedStateListeners.pushBack(original);
    }
  }
  const int count = unusedStateListeners.getSize();
  for (int i = 0; i < count; ++i)
    m_stateListenerTemplateToCloneMap->remove(unusedStateListeners[i]);
}
}   // namespace f4m_1417418a0

// @f4 0x141741c70
namespace f4m_141741c70 {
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
    void timer(const char *name) throw() {
        TimerCommand *entry = m_end;
        if (entry < m_capacityMinus16) {
            entry->name = name;
            entry->ticks = static_cast<unsigned>(__rdtsc());
            m_end = entry + 1;
        }
    }
    static hkMonitorStream &getInstance() throw() {
        return *static_cast<hkMonitorStream *>(TlsGetValue(DAT_145b02f18));
    }
};

class hkbBehaviorGraph;
class hkbCharacter;
class hkbNode;

class hkbContext {
public:
    hkbCharacter *m_character;
    hkbBehaviorGraph *m_rootBehavior;
    mutable hkbBehaviorGraph *m_behavior;
};

struct hkbGeneratorSyncInfo {
    __forceinline void *operator new(hk_size_t nbytes) throw() {
        return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
    }
    hkbGeneratorSyncInfo() throw();
    void setUnsyncable() throw() {
        m_numSyncPoints = 0;
        m_duration = 0.0f;
        m_localTime = 0.0f;
        m_playbackSpeed = 1.0f;
        m_nativePlaybackSpeed = 1.0f;
        m_fraction = -1.0f;
    }
    char m_syncPoints[0x80];
    hkReal m_duration, m_localTime, m_playbackSpeed;
    hkInt8 m_numSyncPoints;
    hkBool m_isCyclic, m_isMirrored, m_isAdditive;
    char m_syncPointsOfInterval[0x10];
    hkReal m_fraction;
    hkReal m_nativePlaybackSpeed;
};

struct hkbNodeChildInfo {
    hkbNode *m_node;
    hkbNode *m_nodeClone;
    hkBool m_ignoreEvents, m_reset, m_syncToParent, m_stopped;
};
struct hkbNodeInfo {
    hkbNode *m_nodeTemplate;
    hkbNode *m_nodeClone;
    hkbBehaviorGraph *m_behavior;
    hkbNode *m_rootwardmostParentClone;
    hkbNode *m_parentClone;
    hkArray<hkbNodeChildInfo> m_activeChildren;
    hkInt16 m_index;
    hkUint8 m_numParents;
    hkUint8 m_countParents;
    hkInt8 m_flags;
    static bool bitSet(unsigned v, int bit) { return ((v >> bit) & 1) != 0; }
    bool isGenerator() const { return bitSet(m_flags, 1); }
};

extern void FUN_1414b0100(void *self) throw();
extern void FUN_1414b01c0(void *self) throw();
struct ErrorString {
    __forceinline ErrorString() throw() { FUN_1414b0100(this); }
    __forceinline ~ErrorString() throw() { FUN_1414b01c0(this); }
    char m_data[8];
};

class hkbNode {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12();
    virtual bool isValid(const hkbCharacter *character, ErrorString &errorString) const;
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21();
    virtual void v22(); virtual void v23(); virtual void v24();
    virtual void updateSync(const hkbContext &context);
    char m_pad[0x78 - 8];
    hkbGeneratorSyncInfo *m_syncInfo;
    __forceinline bool isValidSafe(const hkbCharacter *character, ErrorString &errorString) throw() {
        return isValid(character, errorString);
    }
    __forceinline void updateSyncSafe(const hkbContext &context) throw() { updateSync(context); }
    __forceinline hkbGeneratorSyncInfo &accessSyncInfo() throw() {
        if (!m_syncInfo)
            m_syncInfo = new hkbGeneratorSyncInfo();
        return *m_syncInfo;
    }
};

class hkbBehaviorGraph {
public:
    void updateSyncOnActiveNodes(const hkbContext &context);
    char m_pad[0xe0];
    hkArray<hkbNodeInfo *> *m_activeNodes;
    char m_pad2[0x1ae - 0xe8];
    hkBool m_checkNodeValidity;
};

// src: PC_PDB_2019 0x141741c70
void hkbBehaviorGraph::updateSyncOnActiveNodes(const hkbContext &context) {
    hkMonitorStream::getInstance().timer("TtupdateSyncOnActiveNodes");
    if (m_checkNodeValidity) {
        ErrorString errorString;
        const int numNodes = m_activeNodes->getSize();
        for (long long i = 0; i < numNodes; i++) {
            hkbNodeInfo *nodeInfo = m_activeNodes->begin()[i];
            if (nodeInfo->isGenerator()) {
                hkbNode *nodeClone = nodeInfo->m_nodeClone;
                if (nodeClone->isValidSafe(context.m_character, errorString)) {
                    context.m_behavior = nodeInfo->m_behavior;
                    nodeClone->updateSyncSafe(context);
                } else {
                    nodeClone->accessSyncInfo().setUnsyncable();
                }
            }
        }
    } else {
        ErrorString errorString;
        const int numNodes = m_activeNodes->getSize();
        for (long long i = 0; i < numNodes; i++) {
            hkbNodeInfo *nodeInfo = m_activeNodes->begin()[i];
            if (nodeInfo->isGenerator()) {
                hkbNode *nodeClone = nodeInfo->m_nodeClone;
                context.m_behavior = nodeInfo->m_behavior;
                nodeClone->updateSyncSafe(context);
            }
        }
    }
    context.m_behavior = 0;
    hkMonitorStream::getInstance().timer(DAT_142c630d0);
}
}   // namespace f4m_141741c70

// @f4 0x141741eb0
namespace f4m_141741eb0 {
// Copies bytes; the symbol map labels this wrapper as hkString::memSet.
void FUN_1416550a0(void* destination, const void* source, int numBytes);

class hkbGeneratorSyncInfo {
public:
    hkbGeneratorSyncInfo();

    void* operator new(hk_size_t bytes)
    {
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960));
        return router->heap().blockAlloc(static_cast<int>(bytes));
    }
    void operator delete(void* ptr, hk_size_t bytes)
    {
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960));
        router->heap().blockFree(ptr, static_cast<int>(bytes));
    }

    hkbGeneratorSyncInfo& operator=(const hkbGeneratorSyncInfo& other)
    {
        FUN_1416550a0(this, &other, sizeof(*this));
        m_isMirrored = false;
        return *this;
    }

private:
    struct SyncPoint {
        int m_id;
        float m_time;
    };
    struct ActiveInterval {
        SyncPoint m_start;
        SyncPoint m_end;
        float m_fraction;
    };

    SyncPoint m_syncPoints[16];
    float m_duration;
    float m_localTime;
    float m_playbackSpeed;
    char m_numSyncPoints;
    hkBool m_isCyclic;
    hkBool m_isMirrored;
    hkBool m_isAdditive;
    ActiveInterval m_activeInterval;
    float m_nativePlaybackSpeed;
};

class hkbReferencedGeneratorSyncInfo : public hkReferencedObject {
public:
    hkbGeneratorSyncInfo m_syncInfo;
};

class hkbNodeInternalStateInfo : public hkReferencedObject {
public:
    hkRefPtr<hkbReferencedGeneratorSyncInfo> m_syncInfo;
    hkStringPtr m_nodeName;
    hkRefPtr<hkReferencedObject> m_internalState;
};

class hkbVariableBindingSet;
struct hkbNodeInfo;

class hkbBindable : public hkReferencedObject {
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*> m_cachedBindables;
    hkBool m_areBindablesCached;
    hkBool m_hasEnableChanged;
};

class hkbNode : public hkbBindable {
public:
    hkUlong m_userData;
    hkStringPtr m_name;
    hkInt16 m_id;
    hkInt8 m_cloneState;
    hkUint8 m_type;
    hkbNodeInfo* m_nodeInfo;
};

struct hkbGeneratorPartitionInfo {
    hkUint32 m_boneMask[8];
    hkUint32 m_partitionMask[1];
    hkInt16 m_numBones;
    hkInt16 m_numMaxPartitions;
};

class hkbGenerator : public hkbNode {
public:
    hkbGeneratorSyncInfo& accessSyncInfo()
    {
        if (!m_syncInfo)
            m_syncInfo = new hkbGeneratorSyncInfo;
        return *m_syncInfo;
    }

private:
    hkbGeneratorPartitionInfo m_partitionInfo;
    hkbGeneratorSyncInfo* m_syncInfo;
    hkInt8 m_pad[4];
};

struct hkbNodeInfo {
    hkbNode* m_nodeTemplate;
    hkbNode* m_node;
    unsigned char m_traversalData[0x2c];
    hkInt8 m_flags;

    bool isGenerator() const
    {
        enum { GENERATOR_BIT = 1 };
        const hkUint32 flags = m_flags;
        return ((flags >> GENERATOR_BIT) & 1) != 0;
    }
};

class hkbStateMachine;
class hkPseudoRandomGenerator;
class hkbBehaviorGraphData;

class hkbBehaviorGraph : public hkbGenerator {
    void setSyncOnActiveNodes(hkPointerMap<short, const hkbNodeInternalStateInfo*>& nodeIdToInternalState);

    hkInt8 m_variableMode;
    hkArray<hkUint16> m_uniqueIdPool;
    hkPointerMap<short, hkbStateMachine*>* m_idToStateMachineTemplateMap;
    hkArray<int> m_mirroredExternalIdMap;
    hkPseudoRandomGenerator* m_pseudoRandomGenerator;
    hkRefPtr<hkbGenerator> m_rootGenerator;
    hkRefPtr<hkbBehaviorGraphData> m_data;
    const hkbBehaviorGraph* m_template;
    hkbGenerator* m_rootGeneratorClone;
    hkArray<hkbNodeInfo*>* m_activeNodes;
};

// src: PC_PDB_2019 0x141741eb0
void hkbBehaviorGraph::setSyncOnActiveNodes(hkPointerMap<short, const hkbNodeInternalStateInfo*>& nodeIdToInternalState)
{
    for (int i = 0; i < m_activeNodes->getSize(); ++i) {
        hkbNodeInfo* nodeInfo = (*m_activeNodes)[i];
        if (nodeInfo->isGenerator()) {
            const hkbNodeInternalStateInfo* state = nodeIdToInternalState.getWithDefault(nodeInfo->m_nodeTemplate->m_id, NULL);
            if (state) {
                hkbGenerator* generator = static_cast<hkbGenerator*>(nodeInfo->m_node);
                hkbGeneratorSyncInfo& syncInfo = generator->accessSyncInfo();
                syncInfo = state->m_syncInfo->m_syncInfo;
            }
        }
    }
}
}   // namespace f4m_141741eb0
