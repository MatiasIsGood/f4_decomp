// src/f4staging/f4blk_1418b0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1418b1300
namespace f4m_1418b1300 {
class hkbVariableBindingSet;
class hkbEventPayload;
class hkbEventPropertyArray;
class hkbGeneratorSyncInfo;
struct hkbNodeInfo;

// src: Reasoned layouts from the binding cache, node metadata, and generator partition state.
class hkbBindable : public hkReferencedObject
{
public:
    hkRefPtr<hkbVariableBindingSet> m_variableBindingSet;
    hkArray<hkbBindable*, hkContainerHeapAllocator> m_cachedBindables;
    hkBool m_areBindablesCached;
};

class hkbNode : public hkbBindable
{
public:
    enum NodeType : unsigned char
    {
        NODE_TYPE_STATE_TAGGING_GENERATOR = 20
    };

    hkUlong m_userData;
    hkStringPtr m_name;
    hkUint16 m_id;
    hkUint8 m_cloneState;
    NodeType m_nodeType;
    hkBool m_isTemplate;
    hkbNodeInfo* m_nodeInfo;
};

// src: Reasoned layout from the partition and bone mask operations.
class hkbGeneratorPartitionInfo
{
public:
    hkUint32 m_boneMask[8];
    hkUint32 m_partitionMask;
    hkInt16 m_numBones;
    hkInt16 m_numMaxPartitions;
};

class hkbGenerator : public hkbNode
{
public:
    hkbGeneratorSyncInfo* m_syncInfo;
    hkbGeneratorPartitionInfo m_partitionInfo;
    hkReal m_localTime;
    hkBool m_isSyncInfoValid;
};

// src: Reasoned name for the event's ID, payload, and sender fields.
class hkbEvent
{
public:
    int m_id;
    hkbEventPayload* m_payload;
    const hkbNode* m_sender;
};

// src: PC_PDB_2019 0x1418b1300
class hkbStateMachine : public hkbGenerator
{
public:
    class TransitionInfoArray;
    class StateInfo : public hkbBindable
    {
    public:
        void setGenerator(hkbGenerator* generator);
        void addListener(class hkbStateListener* listener) throw(); // Q14: No unwind is needed for the local listener.

        hkArray<class hkbStateListener*, hkContainerHeapAllocator> m_listeners;
        hkRefPtr<hkbEventPropertyArray> m_enterNotifyEvents;
        hkRefPtr<hkbEventPropertyArray> m_exitNotifyEvents;
        hkRefPtr<TransitionInfoArray> m_transitions;
        hkRefPtr<hkbGenerator> m_generator;
    };

    hkbEvent m_eventToSendWhenStateOrTransitionChanges;
    hkRefPtr<class hkbCustomIdSelector> m_startStateIdSelector;
    int m_startStateId;
    int m_returnToPreviousStateEventId;
    int m_randomTransitionEventId;
    int m_transitionToNextHigherStateEventId;
    int m_transitionToNextLowerStateEventId;
    int m_syncVariableIndex;
    int m_currentStateId;
    hkBool m_wrapAroundStateId;
    char m_maxSimultaneousTransitions;
    signed char m_startStateMode;
    signed char m_selfTransitionMode;
    hkBool m_isActive;
    hkArray<StateInfo*, hkContainerHeapAllocator> m_states;
};

// src: RTTI and the state listener constructor.
class hkbStateListener : public hkReferencedObject
{
};

class BSiStateTaggingStateListener : public hkbStateListener
{
public:
    BSiStateTaggingStateListener(int enterStateTag, int exitStateTag) throw(); // Q14: The listener constructor does not throw.

    int iEnterStateTag;
    int iExitStateTag;
};

// src: RTTI and reasoned names for the wrapped generator and listener tags.
class BSiStateTaggingGenerator : public hkbGenerator
{
public:
    hkStringPtr sStateName;
    hkRefPtr<hkbGenerator> spGenerator;
    int iEnterStateTag;
    int iExitStateTag;
};

extern "C" const hkClass& FUN_1418bc700();

namespace
{
class iStateTaggingFunctor
{
protected:
    virtual hkbGenerator* CheckStateInfo(hkbStateMachine& arStateMachine, int aStateIndex);
};

// src: PC_PDB_2019 0x1418b1300
hkbGenerator* iStateTaggingFunctor::CheckStateInfo(hkbStateMachine& arStateMachine, int aStateIndex)
{
    hkbGenerator* generator = nullptr;
    if (aStateIndex >= 0 && aStateIndex < arStateMachine.m_states.getSize()) {
        hkbStateMachine::StateInfo* state = arStateMachine.m_states[aStateIndex];
        generator = state->m_generator;
        if (generator && generator->m_nodeType == hkbNode::NODE_TYPE_STATE_TAGGING_GENERATOR) {
            BSiStateTaggingGenerator* taggingGenerator = static_cast<BSiStateTaggingGenerator*>(generator);
            bool needsListener = true;
            for (int listenerIndex = 0;
                 listenerIndex < state->m_listeners.getSize() && needsListener;
                 ++listenerIndex) {
                hkbStateListener* listener = state->m_listeners[listenerIndex];
                needsListener = !listener || listener->getClassType() != &FUN_1418bc700();
            }

            if (needsListener) {
                hkRefPtr<hkbStateListener> newListener;
                newListener.setAndDontIncrementRefCount(
                    new BSiStateTaggingStateListener(taggingGenerator->iEnterStateTag,
                                                   taggingGenerator->iExitStateTag));
                state->addListener(newListener);
            }

            state->setGenerator(taggingGenerator->spGenerator);
            generator = taggingGenerator->spGenerator;
        }
    }
    return generator;
}
}
}   // namespace f4m_1418b1300

// @f4 0x1418b15d0
#pragma push_macro("g_vectorfConstants")
namespace f4m_1418b15d0 {
#define g_vectorfConstants DAT_143828450

struct hkStringMapOperations {};
extern hkUlong FUN_1417c8e30(const void *self, hkUlong key, hkUlong def) throw();
extern void FUN_1417c8ee0(void *self, hkUlong key, hkUlong val) throw();
extern unsigned int FUN_1416dca50(void *self, hkMemoryAllocator &alloc, hkUlong key, hkUlong val) throw();

struct hkbStringMapIntMap {
  hkUlong m_pad[3];
  int getWithDefault(const char *key, int def) const {
    return static_cast<int>(FUN_1417c8e30(this, (hkUlong)key, (hkUlong)def));
  }
  void insert(const char *key, int val) { FUN_1417c8ee0(this, (hkUlong)key, (hkUlong)val); }
};

extern void *FUN_1414b0120(void *self, const char *string) throw();
extern void *FUN_1414b0180(void *self, const void *other) throw();
extern void FUN_1414b01c0(void *self) throw();

struct hkbNamePtr {
  hkbNamePtr(const char *name) throw() { FUN_1414b0120(this, name); }
  hkbNamePtr(const hkbNamePtr &other) throw() { FUN_1414b0180(this, &other); }
  ~hkbNamePtr() throw() { FUN_1414b01c0(this); }
  const char *cString() const { return reinterpret_cast<const char *>(reinterpret_cast<hkUlong>(m_stringAndFlag) & ~static_cast<hkUlong>(1)); }
  const char *m_stringAndFlag;
};

struct hkbIdPointerMap {
  hkbIdPointerMap() : m_elem(0), m_numElems(0), m_hashMod(-1) {}
  void insert(int key, int val) { FUN_1416dca50(this, hkContainerHeapAllocator::s_alloc, key, val); }
  void *m_elem;
  int m_numElems;
  int m_hashMod;
};

class hkbSymbolIdMap : public hkReferencedObject {
public:
  __forceinline void *operator new(hk_size_t nbytes) {
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
  }
  hkbSymbolIdMap() {}
  hkArray<int> m_internalToExternalMap;
  hkbIdPointerMap m_externalToInternalMap;
};

class hkbSymbolLinker {
public:
  hkbSymbolIdMap *link(const char *const *symbolNames, int numSymbolNames);
  hkArray<hkbNamePtr> m_idToNameMap;
  hkbStringMapIntMap m_nameToIdMap;
};

// src: PC_PDB_2019 0x1418b15d0
hkbSymbolIdMap *hkbSymbolLinker::link(const char *const *symbolNames, int numSymbolNames) {
  hkbSymbolIdMap *map = new hkbSymbolIdMap();
  for (int i = 0; i < numSymbolNames; i++) {
    const char *name = symbolNames[i];
    int id = m_nameToIdMap.getWithDefault(name, -1);
    if (id == -1) {
      id = m_idToNameMap.getSize();
      {
        hkbNamePtr nameString(name);
        m_idToNameMap.pushBack(nameString);
      }
      m_nameToIdMap.insert(m_idToNameMap[id].cString(), id);
    }
    map->m_internalToExternalMap.pushBack(id);
    map->m_externalToInternalMap.insert(id, i);
  }
  return map;
}
}   // namespace f4m_1418b15d0
#pragma pop_macro("g_vectorfConstants")

// @f4 0x1418b1790
namespace f4m_1418b1790 {
// src: PC_PDB_2019 0x1418b1790 (hkbSymbolLinker::link, Havok/Behavior/Behavior/Linker/hkbSymbolLinker.cpp)
// Copies the symbol names into a scratch buffer of plain C strings on the thread's LIFO stack and links those.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

extern unsigned long DAT_145b02960;   // hkMemoryRouter::s_memoryRouter (TLS slot of the thread's router)

// src: Havok (hkLifoAllocator)
class hkLifoAllocator
{
public:
    void* fastBlockAlloc(int numBytes)
    {
        void* p = m_cur;
        void* next = (char*)p + numBytes;
        if (numBytes <= m_slabSize && next <= m_end)
        {
            m_cur = next;
            return p;
        }
        return allocateFromNewSlab(numBytes);
    }

    void fastBlockFree(void* p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && (char*)p + numBytes == m_cur && m_firstNonLifoEnd != p)
            m_cur = p;
        else
            slowBlockFree(p, numBytes);
    }

protected:
    void* allocateFromNewSlab(int numBytes);
    void slowBlockFree(void* p, int numBytes);

public:
    void* m_vtable;              // 00
    void* m_impl;                // 08
    int m_slabSize;              // 10
    void* m_cur;                 // 18
    void* m_end;                 // 20
    void* m_firstNonLifoEnd;     // 28
};

// src: Havok (hkMemoryRouter, one per thread, found through a TLS slot; its LIFO stack comes first)
class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(DAT_145b02960); }
    hkLifoAllocator& stack() { return m_stack; }

    hkLifoAllocator m_stack;   // 00
};

// src: Havok (hkAllocateStack / hkDeallocateStack)
template <class T>
inline T* hkAllocateStack(int n)
{
    hkLifoAllocator& stack = hkMemoryRouter::getInstance().stack();
    return (T*)stack.fastBlockAlloc((n * (int)sizeof(T) + 127) & ~127);
}

template <class T>
inline void hkDeallocateStack(T* p, int n)
{
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, (n * (int)sizeof(T) + 127) & ~127);
}

// src: Havok (hkLocalBuffer<T>, a scratch buffer taken from the thread's LIFO allocator)
template <class T>
class hkLocalBuffer
{
public:
    hkLocalBuffer(int n) : m_size(n) { m_p = hkAllocateStack<T>(n); }
    ~hkLocalBuffer() { hkDeallocateStack(m_p, m_size); }

    T& operator[](int i) { return m_p[i]; }
    T* begin() { return m_p; }

    T* m_p;       // 00
    int m_size;   // 08
};

// src: Havok (hkStringPtr; bit 0 of the pointer is the "owned" flag)
class hkStringPtr
{
public:
    const char* cString() const { return (const char*)((unsigned __int64)m_stringAndFlag & ~(unsigned __int64)1); }

    const char* m_stringAndFlag;
};

class hkbSymbolIdMap;

// src: PC_PDB_2019 (hkbSymbolLinker)
class hkbSymbolLinker
{
public:
    hkbSymbolIdMap* link(const char* const* symbolNames, int numSymbolNames);
    hkbSymbolIdMap* link(const hkStringPtr* symbolNames, int numSymbolNames);
};

hkbSymbolIdMap* hkbSymbolLinker::link(const hkStringPtr* symbolNames, int numSymbolNames)
{
    hkLocalBuffer<const char*> names(numSymbolNames);
    for (int i = 0; i < numSymbolNames; i++)
    {
        names[i] = symbolNames[i].cString();
    }
    return link(names.begin(), numSymbolNames);
}
}   // namespace f4m_1418b1790

// @f4 0x1418b1e20
namespace f4m_1418b1e20 {
class hkbBehaviorGraphStringData : public hkReferencedObject
{
public:
    virtual ~hkbBehaviorGraphStringData();
    virtual const hkClass* getClassType() const;

    hkArray<hkStringPtr> m_eventNames;
    hkArray<hkStringPtr> m_attributeNames;
    hkArray<hkStringPtr> m_variableNames;
    hkArray<hkStringPtr> m_characterPropertyNames;
};

class hkbBehaviorGraphData : public hkReferencedObject
{
public:
    hkbBehaviorGraphData();
    void setStringData(hkbBehaviorGraphStringData* stringData);
    hkbBehaviorGraphStringData* getStringData() const { return m_stringData.val(); }

private:
    unsigned char m_attributeVariableAndEventData[0x50];
    unsigned char m_initialVariableValues[8];
    hkRefPtr<hkbBehaviorGraphStringData> m_stringData;
};

class hkbBehaviorGraph
{
public:
    void setData(hkbBehaviorGraphData* data);
    hkbBehaviorGraphData* getData() const { return m_data.val(); }

private:
    unsigned char m_generatorAndGraphState[0xc8];
    hkRefPtr<hkbBehaviorGraphData> m_data;
};

class hkbBehaviorLinkingUtils
{
public:
    static void allocateBehaviorDataAndStringData(hkbBehaviorGraph& graph);
};

static_assert(sizeof(hkbBehaviorGraphData) == 0x70, "Behavior graph data layout");
static_assert(sizeof(hkbBehaviorGraphStringData) == 0x50, "Behavior graph string data layout");

// src: PC_PDB_2019 0x1418b1e20
void hkbBehaviorLinkingUtils::allocateBehaviorDataAndStringData(hkbBehaviorGraph& graph)
{
    hkbBehaviorGraphData* data = graph.getData();
    if (!data) {
        data = new hkbBehaviorGraphData;
        graph.setData(data);
        data->removeReference();
    }
    if (!data->getStringData()) {
        hkbBehaviorGraphStringData* stringData = new hkbBehaviorGraphStringData;
        data->setStringData(stringData);
        stringData->removeReference();
    }
}
}   // namespace f4m_1418b1e20

// @f4 0x1418b1f80
namespace f4m_1418b1f80 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int32_t size);
    virtual void blockFree(void* memory, int32_t size);
    virtual void* bufAlloc(int32_t& size);
    virtual void bufFree(void* memory, int32_t size);
};

extern hkMemoryAllocator DAT_14382a4d0;
void FUN_1414d7200(hkMemoryAllocator* allocator, void* array, int32_t elementSize);

template<class T> struct hkArray {
    __forceinline hkArray() : data(0), size(0), capacityAndFlags(0x80000000) {}
    __forceinline ~hkArray() {
        size = 0;
        if ((capacityAndFlags & 0x80000000) == 0) {
            hkMemoryAllocator* allocator = &DAT_14382a4d0;
            allocator->bufFree(data, (capacityAndFlags & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
    }
    __forceinline void pushBack(const T& element) {
        if (size == (capacityAndFlags & 0x3fffffff)) {
            FUN_1414d7200(&DAT_14382a4d0, this, sizeof(T));
        }
        data[size] = element;
        size++;
    }

    T* data;
    int32_t size;
    int32_t capacityAndFlags;
};

struct PhysicsWorld {
    uint8_t unk00[0x68];
    void* bodies;
};

struct PhysicsSystem;
void FUN_1418b2070(hkArray<PhysicsSystem*>* systems, void* a, void* b, void* c, void* d);

struct PhysicsSystem {
    void FUN_1418b1f80(void* a, void* b, void* c, void* d);

    uint8_t unk00[0xc8];
    PhysicsWorld* world;
};

// Runs the batch operation on this system alone.
void PhysicsSystem::FUN_1418b1f80(void* a, void* b, void* c, void* d) {
    if (world && world->bodies) {
        hkArray<PhysicsSystem*> systems;
        systems.pushBack(this);
        FUN_1418b2070(&systems, a, b, c, d);
    }
}
}   // namespace f4m_1418b1f80
