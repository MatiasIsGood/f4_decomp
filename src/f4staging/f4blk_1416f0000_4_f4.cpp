// src/f4staging/f4blk_1416f0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "hkPlanarPrelude.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <string.h>
#include <intrin.h>

// @f4 0x1416f4330
namespace f4m_1416f4330 {
// src: PC_PDB_2019 0x1416f4330
// The behavior-graph swap singleton's activate pass: clone the default generator into the animation graph's
// swap data, remember the graph being activated, and re-register every swapped generator with the state machine
// (or drop the swap when the entry is a swap target that no longer applies).

class hkbBehaviorGraph;
class hkbNode;
class hkbGenerator;
class hkbStateMachine;
class hkbCharacter;
class BShkbAnimationGraph;

class hkbContext
{
public:
    hkbCharacter* m_character;            // 00
    hkbBehaviorGraph* m_rootBehavior;     // 08
    hkbBehaviorGraph* m_behavior;         // 10
    void* m_nodeToIndexMap;               // 18
    void* m_eventQueue;                   // 20
    void* m_sharedEventQueue;             // 28
    void* m_generatorOutputListener;      // 30
    void* m_syncVariableSetup;            // 38
    bool m_eventTriggeredTransition;      // 40
    void* m_nodeIdToInternalState;        // 48
    void* m_physicsInterface;             // 50
    void* m_attachmentManager;            // 58
};

class hkbCharacter
{
public:
    char m_pad00[0x80];                   // 00
    hkbBehaviorGraph* m_pBehaviorGraph;   // 80
};

class hkbNodeInfo
{
public:
    char m_pad00[0x38];                   // 00
    unsigned __int64 m_name;              // 38
};

class hkbGenerator;

class hkbNode : public hkReferencedObject
{
public:
    char m_pad10[0x28];                   // 10
    unsigned __int64 m_name;              // 38
};

class hkbGenerator : public hkbNode
{
};

class BehaviorGraphSwapInstance
{
public:
    char m_pad00[0xc0];                   // 00
    hkbGenerator* m_pReplacement;         // c0
};

class hkbStateMachine : public hkbGenerator
{
public:
    void addState(int iStateId, hkbGenerator* pGenerator, const char* pName);   // 0x14189b350
};

class hkbBehaviorGraph : public hkReferencedObject
{
public:
    hkbNode* getOrCreateNodeClone(hkbContext const& arContext, hkbNode* pNode, bool bRecursive);   // 0x14173d8a0
};

struct BShkbAnimationGraphSwapData
{
    struct Entry
    {
        char m_pad00[8];                  // 00
        BehaviorGraphSwapInstance* m_pInstance;   // 08
        char m_pad10[0x31];               // 10
        bool m_bSwapTarget;               // 41
        char m_pad42[6];                  // 42
    };

    Entry* m_pEntries;                            // 00
    void* m_pUnk08;                               // 08
    unsigned int m_uiCount;                       // 10
    char m_pad14[4];                              // 14
    hkRefPtr<hkbStateMachine> m_pStateMachine;    // 18
    hkRefPtr<hkbBehaviorGraph> m_pBehavior;       // 20
    BSSpinLock* m_pLock;                          // 28
    char m_pad30[0x18];                           // 30
};

class BShkbAnimationGraph
{
public:
    char m_pad00[0x3a0];                          // 00
    BShkbAnimationGraphSwapData* m_pSwapData;     // 3a0
    char m_pad3a8[0x22];                          // 3a8
    bool m_bSwapDataChanged;                      // 3ca
};

class BSBehaviorGraphSwapGenerator
{
public:
    char m_pad00[0x90];                   // 00
    hkbNode* m_pDefaultGenerator;         // 90
};

namespace BShkbAnimationGraphHelpers
{
    BShkbAnimationGraph* GetGraphFromContext(hkbContext const& arContext);   // 0x141627da0
}

unsigned int FUN_1416f5450(BShkbAnimationGraph const& arGraph, BShkbAnimationGraphSwapData& arSwapData,
                           unsigned int uiIndex);   // 0x1416f5450

class IBehaviorGraphSwapSingleton
{
public:
    virtual ~IBehaviorGraphSwapSingleton();
    virtual void OnActivateImpl(hkbContext const& arContext, BSBehaviorGraphSwapGenerator& arSwapGenerator) = 0;
};

class IBehaviorGraphSymbolSwapSingleton
{
public:
    virtual ~IBehaviorGraphSymbolSwapSingleton();
};

class BSBehaviorGraphSwapSingleton : public IBehaviorGraphSwapSingleton, public IBehaviorGraphSymbolSwapSingleton
{
public:
    virtual ~BSBehaviorGraphSwapSingleton();

private:
    virtual void OnActivateImpl(hkbContext const& arContext, BSBehaviorGraphSwapGenerator& arSwapGenerator);
};

__forceinline hkbBehaviorGraph* GetRootBehavior(hkbContext const& arContext)
{
    if (arContext.m_rootBehavior)
        return arContext.m_rootBehavior;
    return arContext.m_character->m_pBehaviorGraph;
}

void BSBehaviorGraphSwapSingleton::OnActivateImpl(hkbContext const& arContext,
                                                  BSBehaviorGraphSwapGenerator& arSwapGenerator)
{
    hkbBehaviorGraph* pRoot = GetRootBehavior(arContext);
    BShkbAnimationGraph* pGraph = BShkbAnimationGraphHelpers::GetGraphFromContext(arContext);
    if (!pRoot || !pGraph)
        return;

    BShkbAnimationGraphSwapData* pSwapData = pGraph->m_pSwapData;
    if (!pSwapData)
        return;

    BSAutoLock<BSSpinLock> kLock(*pSwapData->m_pLock);

    pSwapData->m_pStateMachine = static_cast<hkbStateMachine*>(
        GetRootBehavior(arContext)->getOrCreateNodeClone(arContext, arSwapGenerator.m_pDefaultGenerator, false));
    pSwapData->m_pBehavior = arContext.m_behavior;

    if (pSwapData->m_pStateMachine)
    {
        for (unsigned int i = 0; i < pSwapData->m_uiCount; ++i)
        {
            if (!pSwapData->m_pEntries[i].m_pInstance)
                continue;
            if (!pSwapData->m_pEntries[i].m_pInstance->m_pReplacement)
                continue;

            if (pSwapData->m_pEntries[i].m_bSwapTarget && FUN_1416f5450(*pGraph, *pSwapData, i))
            {
                pGraph->m_bSwapDataChanged = true;
                continue;
            }

            hkbGenerator* pGen = pSwapData->m_pEntries[i].m_pInstance->m_pReplacement;
            pSwapData->m_pStateMachine->addState(i + 1, pGen, (const char*)(pGen->m_name & ~(unsigned __int64)1));
        }
    }
}
}   // namespace f4m_1416f4330

// @f4 0x1416f4700
namespace f4m_1416f4700 {
class hkbSymbolIdMap;

class hkbBehaviorGraph {
public:
    void setEventIdMap(hkbSymbolIdMap* eventIdMap);
    void setVariableIdMap(hkbSymbolIdMap* variableIdMap);
    void setCharacterPropertyIdMap(hkbSymbolIdMap* characterPropertyIdMap);

    char pad00[0x30];
    unsigned __int64 m_userData;
};

template <class T, unsigned N>
class BSTSmallArray {
public:
    unsigned int capacity;
    union {
        T* heap;
        unsigned char local[sizeof(T) * N];
    };
    unsigned int size;

    const T* GetData() const { return (capacity & 0x80000000) ? reinterpret_cast<const T*>(local) : heap; }
    const T& operator[](unsigned i) const { return GetData()[i]; }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](unsigned i) { return static_cast<T*>(this->data)[i]; }
};

struct BehaviorGraphSymbolMaps {
    const hkbBehaviorGraph* pSubBehaviorTemplate;
    hkbSymbolIdMap* pEventIdMap;
    hkbSymbolIdMap* pVariableIdMap;
    hkbSymbolIdMap* pCharacterPropertyIdMap;

    bool operator==(const hkbBehaviorGraph* const& apTemplate) const { return apTemplate == pSubBehaviorTemplate; }
};

struct SubgraphHandle {
    unsigned __int64 ulHandle;
};

struct BehaviorGraphSwapData {
    SubgraphHandle handle;
    const void* pSharedData;
    BSTSmallArray<BehaviorGraphSymbolMaps, 1> SymbolMapsA;
    unsigned char ucUseCount;
    bool bWaitingForRemove;
    char flags[6];
};

struct BShkbAnimationGraphSwapData {
    BSTArray<BehaviorGraphSwapData, BSTArrayHeapAllocator> SubBehaviorA;
    void* spSwapStateMachineClone;
    void* spLocalBehavior;
    BSSpinLock* rInstanceDataLock;
};

class BShkbAnimationGraph {
public:
    char animationState[0x3a0];
    BShkbAnimationGraphSwapData* pSwapData;
};

namespace BShkbAnimationGraphHelpers {
BShkbAnimationGraph* GetGraphFromRootBehavior(const hkbBehaviorGraph& arRootBehavior);
}

extern bool FUN_1416f6170(const BehaviorGraphSwapData& arGraphSwapData, const hkbBehaviorGraph* apSubBehaviorRoot);

template <class T, class Predicate, class Allocator, class Value>
unsigned Find(const BSTArray<T, Allocator>& arArray, const Value& arValue, unsigned aiStartIndex, Predicate& arFunctor) {
    unsigned found = ~0u;
    const unsigned size = arArray.size;
    for (unsigned i = aiStartIndex; i < size && found == ~0u; ++i) {
        const T* entries = static_cast<const T*>(arArray.data);
        if (arFunctor(entries[i], arValue))
            found = i;
    }
    return found;
}

template <class T, unsigned N, class Value>
unsigned Find(const BSTSmallArray<T, N>& arArray, const Value& arValue, unsigned aiStartIndex) {
    unsigned found = ~0u;
    const unsigned size = arArray.size;
    for (unsigned i = aiStartIndex; i < size && found == ~0u; ++i) {
        if (arArray[i] == arValue)
            found = i;
    }
    return found;
}

class IBehaviorGraphSwapSingleton {
public:
    virtual ~IBehaviorGraphSwapSingleton();
};
class IBehaviorGraphSymbolSwapSingleton {
public:
    virtual ~IBehaviorGraphSymbolSwapSingleton();
};

class BSBehaviorGraphSwapSingleton : public IBehaviorGraphSwapSingleton, public IBehaviorGraphSymbolSwapSingleton {
    virtual void OnCloneImpl(const hkbBehaviorGraph& arRootBehavior, const hkbBehaviorGraph& arSubBehaviorTemplate, hkbBehaviorGraph& arSubBehaviorClone);
    char singletonBase[8];
};

// src: PC_PDB_2019 0x1416f4700
void BSBehaviorGraphSwapSingleton::OnCloneImpl(const hkbBehaviorGraph& arRootBehavior, const hkbBehaviorGraph& arSubBehaviorTemplate, hkbBehaviorGraph& arSubBehaviorClone)
{
    BShkbAnimationGraph* pGraph = BShkbAnimationGraphHelpers::GetGraphFromRootBehavior(arRootBehavior);
    if (pGraph) {
        BShkbAnimationGraphSwapData* pSwapData = pGraph->pSwapData;
        if (pSwapData) {
            BSAutoLock<BSSpinLock> lock(*pSwapData->rInstanceDataLock);
            const hkbBehaviorGraph* pSubBehaviorRoot = reinterpret_cast<const hkbBehaviorGraph*>(arSubBehaviorTemplate.m_userData);
            unsigned uiIndex = Find(pSwapData->SubBehaviorA, pSubBehaviorRoot, 0, FUN_1416f6170);
            if (uiIndex != ~0u) {
                const hkbBehaviorGraph* pTemplate = &arSubBehaviorTemplate;
                unsigned uiMapIndex = Find(pSwapData->SubBehaviorA[uiIndex].SymbolMapsA, pTemplate, 0);
                if (uiMapIndex != ~0u) {
                    arSubBehaviorClone.setEventIdMap(pSwapData->SubBehaviorA[uiIndex].SymbolMapsA[uiMapIndex].pEventIdMap);
                    arSubBehaviorClone.setVariableIdMap(pSwapData->SubBehaviorA[uiIndex].SymbolMapsA[uiMapIndex].pVariableIdMap);
                    arSubBehaviorClone.setCharacterPropertyIdMap(pSwapData->SubBehaviorA[uiIndex].SymbolMapsA[uiMapIndex].pCharacterPropertyIdMap);
                }
            }
        }
    }
}
}   // namespace f4m_1416f4700

// @f4 0x1416f48e0
namespace f4m_1416f48e0 {
class hkbNode {
public:
  char pad00[0x30];
  unsigned __int64 m_userData;
};
class hkbBehaviorGraph : public hkbNode {
public:
  hkbNode *getNodeTemplate(const hkbNode *nodeClone) const;
};
class hkbCharacter {
public:
  char pad00[0x80];
  hkbBehaviorGraph *m_behaviorGraph;
};
class hkbContext {
public:
  hkbBehaviorGraph *getRootBehavior() const {
    return m_rootBehavior != 0 ? m_rootBehavior : m_character->m_behaviorGraph;
  }
  hkbCharacter *m_character;
  hkbBehaviorGraph *m_rootBehavior;
};

struct SubgraphHandle {
  unsigned __int64 ulHandle;
};
struct SubgraphIdentifier {
  unsigned __int64 ulIdentifier;
};
struct BSSubGraphActivationUpdate {
  SubgraphIdentifier IdentifierC;
  bool bActivatedC;
};
template <class T> class BSTEventSource {
public:
  void Notify(const T &arEvent);
};

struct BehaviorGraphSwapData {
  SubgraphHandle handle;
  const void *pSharedData;
  char symbolMapStorage[0x30];
  unsigned char ucUseCount;
  bool bWaitingForRemove;
  char flags[6];
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {};

struct BShkbAnimationGraphSwapData {
  BSTArray<BehaviorGraphSwapData, BSTArrayHeapAllocator> SubBehaviorA;
  void *spSwapStateMachineClone;
  void *spLocalBehavior;
  BSSpinLock *rInstanceDataLock;
};

class BShkbAnimationGraph {
public:
  char animationState[0x118];
  BSTEventSource<BSSubGraphActivationUpdate> SubGraphActivationSource;   // 0x118
  char pad[0x3a0 - 0x118 - 1];
  BShkbAnimationGraphSwapData *pSwapData;
};

namespace BShkbAnimationGraphHelpers {
BShkbAnimationGraph *GetGraphFromContext(const hkbContext &arContext);
}
namespace BSBehaviorGraphSwapUtils {
bool ConvertFromSubGraphHandleToID(const SubgraphHandle &arulHandle, SubgraphIdentifier &arIdentifier);
}
extern bool FUN_1416f6170(const BehaviorGraphSwapData &arGraphSwapData, const hkbBehaviorGraph *apSubBehaviorRoot);
extern void FUN_1414a5bd0(SubgraphIdentifier *self);

template <class T, class Predicate, class Allocator, class Value>
unsigned Find(const BSTArray<T, Allocator> &arArray, const Value &arValue, unsigned aiStartIndex,
              Predicate &arFunctor) {
  unsigned found = ~0u;
  const unsigned size = arArray.size;
  for (unsigned i = aiStartIndex; i < size && found == ~0u; ++i) {
    const T *entries = static_cast<const T *>(arArray.data);
    if (arFunctor(entries[i], arValue))
      found = i;
  }
  return found;
}

class IBehaviorGraphSwapSingleton {
public:
  virtual ~IBehaviorGraphSwapSingleton();
};
class IBehaviorGraphSymbolSwapSingleton {
public:
  virtual ~IBehaviorGraphSymbolSwapSingleton();
};
class BSBehaviorGraphSwapSingleton : public IBehaviorGraphSwapSingleton, public IBehaviorGraphSymbolSwapSingleton {
public:
  virtual void OnSubBehaviorActivateImpl(const hkbContext &arContext, hkbBehaviorGraph &arSubBehavior);
  char singletonBase[8];
};

// src: PC_PDB_2019 0x1416f48e0
void BSBehaviorGraphSwapSingleton::OnSubBehaviorActivateImpl(const hkbContext &arContext,
                                                             hkbBehaviorGraph &arSubBehavior) {
  BShkbAnimationGraph *pGraph = BShkbAnimationGraphHelpers::GetGraphFromContext(arContext);
  hkbBehaviorGraph *pRoot = arContext.getRootBehavior();
  const hkbBehaviorGraph *pTemplate =
      static_cast<const hkbBehaviorGraph *>(pRoot ? pRoot->getNodeTemplate(&arSubBehavior) : 0);
  BShkbAnimationGraphSwapData *pSwapData = pGraph ? pGraph->pSwapData : 0;
  if (pTemplate && pTemplate == reinterpret_cast<const hkbBehaviorGraph *>(arSubBehavior.m_userData) && pSwapData) {
    BSAutoLock<BSSpinLock> lock(*pSwapData->rInstanceDataLock);
    unsigned uiIndex = Find(pSwapData->SubBehaviorA, pTemplate, 0, FUN_1416f6170);
    SubgraphIdentifier identifier;
    FUN_1414a5bd0(&identifier);
    if (uiIndex != ~0u) {
      const BehaviorGraphSwapData *entries = static_cast<const BehaviorGraphSwapData *>(pSwapData->SubBehaviorA.data);
      if (BSBehaviorGraphSwapUtils::ConvertFromSubGraphHandleToID(entries[uiIndex].handle, identifier) && pGraph) {
        BSSubGraphActivationUpdate event;
        event.IdentifierC = identifier;
        event.bActivatedC = true;
        pGraph->SubGraphActivationSource.Notify(event);
      }
    }
  }
}
}   // namespace f4m_1416f48e0

// @f4 0x1416f4a50
namespace f4m_1416f4a50 {
class hkbNode {
public:
    char pad00[0x30];
    unsigned __int64 m_userData;
};

class hkbBehaviorGraph : public hkbNode {
public:
    hkbNode* getNodeTemplate(const hkbNode* nodeClone) const;
};

class hkbCharacter {
public:
    char pad00[0x80];
    hkbBehaviorGraph* m_behaviorGraph;
};

class hkbContext {
public:
    hkbCharacter* m_character;
    hkbBehaviorGraph* m_behavior;
};

template <class T, unsigned N>
class BSTSmallArray {
public:
    unsigned int capacity;
    union {
        T* heap;
        unsigned char local[sizeof(T) * N];
    };
    unsigned int size;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](unsigned i) { return static_cast<T*>(this->data)[i]; }
};

struct SubgraphHandle {
    unsigned __int64 ulHandle;
};

struct SubgraphIdentifier {
    unsigned __int64 ulIdentifier;
};
extern void FUN_1414a5bd0(SubgraphIdentifier* self);

struct BSSubGraphActivationUpdate {
    SubgraphIdentifier identifier;
    bool bActivated;
};

struct BehaviorGraphSwapData {
    SubgraphHandle handle;
    const void* pSharedData;
    BSTSmallArray<void*, 4> SymbolMapsA;
    unsigned char ucUseCount;
    bool bWaitingForRemove;
    char flags[6];
};

struct BShkbAnimationGraphSwapData {
    BSTArray<BehaviorGraphSwapData, BSTArrayHeapAllocator> SubBehaviorA;
    void* spSwapStateMachineClone;
    void* spLocalBehavior;
    BSSpinLock* rInstanceDataLock;
};

template <class E>
class BSTEventSource {
    char eventSourceState[0x58];
public:
    void Notify(const E& arEvent);
};

class BShkbAnimationGraph {
public:
    char animationState[0x118];
    BSTEventSource<BSSubGraphActivationUpdate> SubGraphActivationUpdateEvent;
    char animationState2[0x3a0 - 0x118 - 0x58];
    BShkbAnimationGraphSwapData* pSwapData;
};

namespace BShkbAnimationGraphHelpers {
BShkbAnimationGraph* GetGraphFromContext(const hkbContext& arContext);
}

namespace BSBehaviorGraphSwapUtils {
bool ConvertFromSubGraphHandleToID(const SubgraphHandle& arulHandle, SubgraphIdentifier& arIdentifier);
}

extern bool FUN_1416f6170(const BehaviorGraphSwapData& arGraphSwapData, const hkbBehaviorGraph* apSubBehaviorRoot);

template <class T, class Predicate, class Allocator, class Value>
unsigned Find(const BSTArray<T, Allocator>& arArray, const Value& arValue, unsigned aiStartIndex, Predicate& arFunctor) {
    unsigned found = ~0u;
    const unsigned size = arArray.size;
    for (unsigned i = aiStartIndex; i < size && found == ~0u; ++i) {
        const T* entries = static_cast<const T*>(arArray.data);
        if (arFunctor(entries[i], arValue))
            found = i;
    }
    return found;
}

class IBehaviorGraphSwapSingleton {
public:
    virtual ~IBehaviorGraphSwapSingleton();
};
class IBehaviorGraphSymbolSwapSingleton {
public:
    virtual ~IBehaviorGraphSymbolSwapSingleton();
};

class BSBehaviorGraphSwapSingleton : public IBehaviorGraphSwapSingleton, public IBehaviorGraphSymbolSwapSingleton {
    virtual void OnSubBehaviorDeactivateImpl(const hkbContext& arContext, hkbBehaviorGraph& arSubBehavior);
    char singletonBase[8];
};

// src: PC_PDB_2019 0x1416f4a50
void BSBehaviorGraphSwapSingleton::OnSubBehaviorDeactivateImpl(const hkbContext& arContext, hkbBehaviorGraph& arSubBehavior)
{
    BShkbAnimationGraph* pGraph = BShkbAnimationGraphHelpers::GetGraphFromContext(arContext);
    hkbBehaviorGraph* pRootBehavior = arContext.m_behavior ? arContext.m_behavior : arContext.m_character->m_behaviorGraph;
    const hkbBehaviorGraph* pTemplate = pRootBehavior ? static_cast<const hkbBehaviorGraph*>(pRootBehavior->getNodeTemplate(&arSubBehavior)) : 0;
    BShkbAnimationGraphSwapData* pSwapData = pGraph ? pGraph->pSwapData : 0;
    if (pTemplate && pTemplate == reinterpret_cast<const hkbBehaviorGraph*>(arSubBehavior.m_userData) && pSwapData) {
        BSAutoLock<BSSpinLock> lock(*pSwapData->rInstanceDataLock);
        unsigned uiIndex = Find(pSwapData->SubBehaviorA, pTemplate, 0, FUN_1416f6170);
        SubgraphIdentifier identifier;
        FUN_1414a5bd0(&identifier);
        if (uiIndex != ~0u) {
            BehaviorGraphSwapData* pEntries = static_cast<BehaviorGraphSwapData*>(pSwapData->SubBehaviorA.data);
            if (BSBehaviorGraphSwapUtils::ConvertFromSubGraphHandleToID(pEntries[uiIndex].handle, identifier) && pGraph) {
                BSSubGraphActivationUpdate event = { identifier, false };
                pGraph->SubGraphActivationUpdateEvent.Notify(event);
            }
        }
    }
}
}   // namespace f4m_1416f4a50

// @f4 0x1416f4da0
namespace f4m_1416f4da0 {
// (anonymous)::SubGraphEventSymbolMap::getExternal (0x1416f4da0): maps a sub graph's internal event id to the project's
// event id through the event's name; -1 when the project does not know it.

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey, 0);
        return uiHash;
    }
};

template <>
struct BSTScatterTableDefaultHashPolicy<BSFixedString>
{
    unsigned int operator()(const BSFixedString& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)akKey.pData, 0);
        return uiHash;
    }
};

inline bool operator==(const BSFixedString& arLhs, const BSFixedString& arRhs) { return arLhs.pData == arRhs.pData; }

template <>
struct BSTScatterTableDefaultHashPolicy<unsigned int>
{
    unsigned int operator()(const unsigned int& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    __forceinline bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    template <class> friend class BSTScatterTableKernel;

    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    entry_type* FindIn(entry_type* apEntries, unsigned int uiHash, const key_type& kKey) const
    {
        entry_type* pFound = 0;
        if (apEntries)
        {
            entry_type* pEntry = &apEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

public:
    template <class V>
    __forceinline bool GetValueData(const key_type& kKey, unsigned __int64 aulData, V& rValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, aulData, 0);
        return GetValueImpl(kKey, uiHash, rValue);
    }

protected:

    template <class V>
    __forceinline bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindIn(pEntries, uiHash, kKey);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

private:
    void Rehash();

protected:
    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}


template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor
    {
    };

    entry_type* GetNewEntry(entry_type* apEntries);

    template <class F>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor);

    // Copies out the key's value; false when the key is not there.
    template <class V>
    bool GetAt(const entry_type* apEntries, unsigned int auiHash, const key_type& akKey, V& arValue) const;

    template <class V>
    __forceinline bool GetAt(const key_type& akKey, V& arValue) const
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        return GetAt(this->pEntries, uiHash, akKey, arValue);
    }

    // Removes whatever entry the key has.
    struct AlwaysMatchFunctor
    {
    };

    __forceinline void Remove(const key_type& akKey)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        AlwaysMatchFunctor kFunctor;
        ConditionalRemoveAt(this->pEntries, uiHash, akKey, kFunctor);
    }

    // Hands the removed value to the caller.
    struct AlwaysMatchExtractValueFunctor
    {
        explicit AlwaysMatchExtractValueFunctor(value_type* apValue) : pValue(apValue) {}

        value_type* pValue;
    };

    template <class F>
    bool ConditionalRemoveAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, F& arFunctor);

    __forceinline void RemoveAtData(const key_type& akKey, unsigned __int64 aulData, value_type& arValue)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, aulData, 0);
        AlwaysMatchExtractValueFunctor kFunctor(&arValue);
        ConditionalRemoveAt(this->pEntries, uiHash, akKey, kFunctor);
    }

    __forceinline void RemoveAtHash(const key_type& akKey, unsigned int auiHash, value_type& arValue)
    {
        AlwaysMatchExtractValueFunctor kFunctor(&arValue);
        ConditionalRemoveAt(this->pEntries, auiHash, akKey, kFunctor);
    }

    __forceinline value_type RemoveAndGet(const key_type& akKey)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        value_type kValue;
        AlwaysMatchExtractValueFunctor kFunctor(&kValue);
        ConditionalRemoveAt(this->pEntries, uiHash, akKey, kFunctor);
        return kValue;
    }

    __forceinline void RemoveAt(const key_type& akKey, value_type& arValue)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        AlwaysMatchExtractValueFunctor kFunctor(&arValue);
        ConditionalRemoveAt(this->pEntries, uiHash, akKey, kFunctor);
    }

    __forceinline void SetAt(const key_type& akKey, const value_type& akValue)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        NoOpPreviousValueFunctor kFunctor;
        while (!SetAt(this->pEntries, uiHash, akKey, akValue, kFunctor))
            this->Rehash();
    }
};


// Stores the value under the key; false when the table must grow first.
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor)
{
    if (!apEntries)
        return false;
    entry_type* pBucket = &apEntries[auiHash & (this->uiCapacity - 1)];
    if (!pBucket->pNext)
    {
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
        pBucket->pNext = this->pSentinel;
        --this->uiFree;
        return true;
    }
    entry_type* pEntry = pBucket;
    do
    {
        if (pEntry->kKey == akKey)
        {
            pEntry->kValue = akValue;
            return true;
        }
        pEntry = pEntry->pNext;
    } while (pEntry != this->pSentinel);

    entry_type* pFree = GetNewEntry(apEntries);
    if (!pFree)
        return false;
    entry_type* pHome = &apEntries[typename Traits::hash_policy()(pBucket->kKey) & (this->uiCapacity - 1)];
    if (pBucket == pHome)
    {
        pFree->kKey = akKey;
        pFree->kValue = akValue;
        pFree->pNext = pBucket->pNext;
        pBucket->pNext = pFree;
    }
    else
    {
        entry_type* pPrev = pHome;
        while (pPrev->pNext != pBucket)
            pPrev = pPrev->pNext;
        memcpy_s(pFree, sizeof(entry_type), pBucket, sizeof(entry_type));
        pPrev->pNext = pFree;
        pBucket->pNext = this->pSentinel;
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
    }
    return true;
}

template <class Key, class Value>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                      BSTScatterTableDefaultHashPolicy<Key>,
                                                                      BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                      8> >
{
public:
    bool FUN_141352f40(const Key& akKey);     // BSTHashMapBase<...>::Remove
};

// A key string built through the engine's BSFixedString constructor and destructor.
class KeyString : public BSFixedString
{
public:
    explicit KeyString(const char* apString) { FUN_141b41d40(apString); }
    ~KeyString() { FUN_141b41e60(); }

    void FUN_141b41d40(const char* apString);   // BSFixedString::BSFixedString(const char*)
    void FUN_141b41e60();                       // BSFixedString::~BSFixedString()
};

extern const char DAT_142c4bb83[];   // ""

class hkbBehaviorGraphStringData
{
public:
    // the event names: an hkArray of hkStringPtr, each a char pointer whose low bit is an ownership flag
    const char* GetEventName(int i) const { return reinterpret_cast<const char*>(reinterpret_cast<unsigned __int64>(m_eventNames[i]) & ~1ull); }

    char cPad00[0x10];
    const char** m_eventNames;              // 10
    int m_eventNamesSize;                   // 18
    int m_eventNamesCapacityAndFlags;       // 1c
};

class hkbBehaviorGraphData
{
public:
    char cPad00[0x68];
    hkbBehaviorGraphStringData* m_stringData;   // 68
};

class hkbBehaviorGraph
{
public:
    char cPad000[0xc8];
    hkbBehaviorGraphData* m_data;               // c8
};

class hkbSymbolIdMap;

class hkbSymbolMap
{
public:
    virtual ~hkbSymbolMap();
    virtual void Vfunc08();
    virtual void Vfunc10();
    virtual void Vfunc18();
    virtual int getExternal(int aiInternalID) const;     // 20
};

class hkbProjectData
{
public:
    char cPad000[0xf0];
    hkbSymbolMap* m_eventIdMap;                 // f0
};

namespace BShkbHkxDB
{
    struct ProjectDBData
    {
        char cPad000[0xa8];
        BSTHashMap<BSFixedString, int> kEventNameToID;     // a8
    };
}

class BShkbAnimationGraph
{
public:
    BShkbHkxDB::ProjectDBData* GetProjectDBData() const { return pProjectDBData; }
    BSTHashMap<BSFixedString, int>* GetEventNameMap() const { return pProjectDBData ? &pProjectDBData->kEventNameToID : 0; }

    char cPad000[0x370];
    BShkbHkxDB::ProjectDBData* pProjectDBData;      // 370
};

namespace
{
    class SubGraphEventSymbolMap : public hkbSymbolMap
    {
    public:
        virtual int getExternal(int aiInternalID) const;

        const BSTHashMap<BSFixedString, int>* GetEventMap() const
        {
            BShkbHkxDB::ProjectDBData* pData = pGraph->pProjectDBData;
            return pData ? &pData->kEventNameToID : 0;
        }

        char cPad08[0x28];
        BShkbAnimationGraph* pGraph;            // 30
        hkbBehaviorGraph* pBehaviorGraph;       // 38
        char cPad40[0x8];
        hkbProjectData* pProjectData;           // 48
    };
}

// src: PC_PDB_2019 0x1416f4da0
int SubGraphEventSymbolMap::getExternal(int aiInternalID) const
{
    const int* const& rpID = &aiInternalID;
    int iID = *rpID;
    if (pProjectData->m_eventIdMap)
        iID = pProjectData->m_eventIdMap->getExternal(*rpID);
    const char* pName;
    hkbBehaviorGraphData* pData = pBehaviorGraph->m_data;
    hkbBehaviorGraphStringData* pStrings;
    if (pData && (pStrings = pData->m_stringData) != 0 && iID < pStrings->m_eventNamesSize)
        pName = pStrings->GetEventName(iID);
    else
        pName = DAT_142c4bb83;
    KeyString eventName(pName);
    int iResult = -1;
    if (pGraph->GetEventNameMap())
        pGraph->GetEventNameMap()->GetValue(eventName, iResult);
    return iResult;
}
}   // namespace f4m_1416f4da0
