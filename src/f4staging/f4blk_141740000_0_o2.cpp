// src/f4staging/f4blk_141740000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1417404a0
namespace f4m_1417404a0 {
typedef unsigned __int64 hkUlong;

template <class T, class Allocator>
class hkArray
{
public:
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }
    const T& operator[](int i) const { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkContainerHeapAllocator;

template <class KEY>
struct hkMapOperations;

// src: Havok (hkMapBase<KEY, VAL, OPS>)
template <class KEY, class VAL, class OPS>
class hkMapBase
{
public:
    VAL getWithDefault(KEY key, VAL def) const;

    void* m_elem;
    int m_numElems;
    int m_hashMod;
};

// src: Havok (hkMap<KEY, VAL, OPS, Allocator>)
template <class KEY, class VAL, class OPS, class Allocator>
class hkMap : public hkMapBase<KEY, VAL, OPS>
{
};

// src: Havok (hkPointerMap<K, V, Allocator>: pointer-sized keys and values over hkMap<hkUlong, hkUlong>)
template <class K, class V, class Allocator>
class hkPointerMap
{
public:
    V getWithDefault(K key, V def) const { return (V)m_map.getWithDefault(hkUlong(key), hkUlong(def)); }

    hkMap<hkUlong, hkUlong, hkMapOperations<hkUlong>, Allocator> m_map;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    unsigned int m_memSizeAndRefCount;  // 08
};

template <class T>
class hkRefPtr
{
public:
    operator T*() const { return m_pntr; }
    T* operator->() const { return m_pntr; }

    T* m_pntr;
};

class hkbContext;

// src: PC_PDB_2019 (class hkbEventBase / hkbEvent, 24 bytes)
class hkbEventBase
{
public:
    int getId() const { return m_id; }

    int m_id;            // 00
    void* m_payload;     // 08
};

class hkbEvent : public hkbEventBase
{
public:
    void* m_sender;      // 10
};

// src: PC_PDB_2019 (class hkbBehaviorGraph)
class hkbBehaviorGraph
{
public:
    // src: Havok (hkbBehaviorGraph::StateMachineInfo, 48 bytes; only the transition map is used here)
    struct StateMachineInfo
    {
        char unk00[0x18];
        hkPointerMap<int, short, hkContainerHeapAllocator>* m_eventToGlobalTransitionMap;  // 18
        char unk20[0x30 - 0x20];
    };

    // src: Havok (hkbBehaviorGraph::GlobalTransitionData)
    class GlobalTransitionData : public hkReferencedObject
    {
    public:
        hkArray<StateMachineInfo, hkContainerHeapAllocator> m_stateMachineInfos;                // 10
        char unk20[0x40 - 0x20];
        hkPointerMap<int, hkArray<int, hkContainerHeapAllocator>*, hkContainerHeapAllocator> m_eventToStateMachineInfoIndices;  // 40
    };

private:
    bool processGlobalTransition(const hkbContext& context, StateMachineInfo* smi, int toStateIndex);
    void processGlobalTransitions(const hkbContext& context, hkbEvent e);

public:
    char unk00[0xe8];
    hkRefPtr<GlobalTransitionData> m_globalTransitionData;  // e8
};

// src: PC_PDB_2019 0x1417404a0
void hkbBehaviorGraph::processGlobalTransitions(const hkbContext& context, hkbEvent e)
{
    if (m_globalTransitionData) {
        hkArray<int, hkContainerHeapAllocator>* smiIndices =
            m_globalTransitionData->m_eventToStateMachineInfoIndices.getWithDefault(e.getId(), 0);
        if (smiIndices) {
            for (int i = 0; i < smiIndices->getSize(); i++) {
                StateMachineInfo& smi = m_globalTransitionData->m_stateMachineInfos[(*smiIndices)[i]];
                int toStateIndex = smi.m_eventToGlobalTransitionMap->getWithDefault(e.getId(), -1);
                processGlobalTransition(context, &smi, toStateIndex);
            }
        }
    }
}
}   // namespace f4m_1417404a0

// @f4 0x141740570
namespace f4m_141740570 {
// src: PC_PDB_2019 0x141740570

class hkbContext;

template <typename T>
struct hkArrayStandIn
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    int getSize() const { return m_size; }
    T& operator[](int index) { return m_data[index]; }
};

class hkbBehaviorGraph
{
public:
    struct StateMachineInfo
    {
        void* m_stateMachine;
        void* m_unused08;
        hkArrayStandIn<short>* m_eventlessTransitions;
        char m_pad18[0x18];
    };

    struct GlobalTransitionData
    {
        void* m_vtable;
        int m_memSizeAndRefCount;
        hkArrayStandIn<StateMachineInfo> m_stateMachineInfos;
        hkArrayStandIn<int> m_eventlessStateMachineIndices;
    };

    char m_generatorBase[0xe8];
    GlobalTransitionData* m_globalTransitionData;

    void processEventlessGlobalTransitions(const hkbContext& context);

private:
    bool processGlobalTransition(const hkbContext& context, StateMachineInfo* info, int transitionIndex);
};

void hkbBehaviorGraph::processEventlessGlobalTransitions(const hkbContext& context)
{
    GlobalTransitionData* globalData = m_globalTransitionData;
    if (globalData)
    {
        for (int i = 0; i < globalData->m_eventlessStateMachineIndices.getSize(); i++)
        {
            StateMachineInfo* info = &m_globalTransitionData->m_stateMachineInfos[globalData->m_eventlessStateMachineIndices[i]];
            hkArrayStandIn<short>* transitions = info->m_eventlessTransitions;
            for (int j = 0; j < transitions->getSize(); j++)
            {
                if (processGlobalTransition(context, info, (*transitions)[j]))
                {
                    break;
                }
            }
        }
    }
}
}   // namespace f4m_141740570
