// src/f4staging/f4blk_1416f0000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "Setting.h"
#include "BSTArray.h"

// @f4 0x1416f5010
namespace f4m_1416f5010 {
// src: PC_PDB_2019 0x1416f5010
// `anonymous namespace'::SubGraphVariableSymbolMap::getExternal

extern const char DAT_142c4bb83[];

struct BSFixedString {
    BSFixedString(const char* s);
    ~BSFixedString();
    const char* data;
};

namespace BSCRC32 {
    void GenerateCRC(unsigned int& crc, uint64_t value, unsigned int seed);
}

struct IProvider {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual int getIndex() = 0;
};

struct ProviderHolder {
    char pad0[0x100];
    IProvider* provider;
};

struct NameArray {
    char pad0[0x30];
    const char* const* data;
    int count;
};

struct StringArrayHolder {
    char pad0[0x68];
    NameArray* array;
};

struct StringHolder {
    char pad0[0xc8];
    StringArrayHolder* names;
};

struct Node {
    const char* key;
    int value;
    char padC[4];
    Node* next;
};

struct Map {
    char pad0[0xc];
    uint32_t bucketCount;
    char pad10[0x8];
    Node* sentinel;
    char pad20[0x8];
    Node* buckets;
};

struct Table {
    char pad0[0x78];
    Map map;
};

struct SymbolTableHolder {
    char pad0[0x370];
    Table* table;
    Map* getMap() const { return table ? (Map*)((char*)table + 0x78) : 0; }
};

namespace {

struct SubGraphVariableSymbolMap {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual int getExternal(int aiInternalID) const;

    char pad8[0x28];
    SymbolTableHolder* symbols;
    StringHolder* strings;
    char pad40[0x8];
    ProviderHolder* provider;
};

// src: PC_PDB_2019 0x1416f5010
int SubGraphVariableSymbolMap::getExternal(int aiInternalID) const {
    int index = provider->provider ? provider->provider->getIndex() : aiInternalID;

    unsigned int crc;
    const char* variableName;
    StringArrayHolder* names = strings->names;
    if (names) {
        NameArray* array = names->array;
        if (array && index < array->count)
            variableName = (const char*)((uintptr_t)array->data[index] & ~(uintptr_t)1);
        else
            variableName = DAT_142c4bb83;
    } else {
        variableName = DAT_142c4bb83;
    }

    BSFixedString variableNameString(variableName);

    int result = -1;
    if (symbols->table && (Map*)((char*)symbols->table + 0x78)) {
        {
            Map* map = symbols->getMap();
            BSCRC32::GenerateCRC(crc, (uint64_t)variableNameString.data, 0);
            Node* buckets = map->buckets;
            if (buckets) {
                size_t hash = (size_t)crc & (size_t)(map->bucketCount - 1);
                Node* node = buckets + hash;
                if (node && node->next) {
                    const char* key = variableNameString.data;
                    Node* it = node;
                    while (it->key != key) {
                        it = it->next;
                        if (!it)
                            break;
                        if (it != map->sentinel)
                            continue;
                        it = 0;
                        break;
                    }
                    union { Node* nodePtr; uintptr_t bits; } hit;
                    hit.nodePtr = it;
                    if (hit.bits)
                        result = hit.nodePtr->value;
                }
            }
        }
    }

    return result;
}

} // namespace
}   // namespace f4m_1416f5010

// @f4 0x1416f5120
namespace f4m_1416f5120 {
class BSFixedString
{
public:
    BSFixedString(const char* apText);
    ~BSFixedString();

    const char* m_pData;
};

namespace BSCRC32
{
    void GenerateCRC(uint32_t& auiCRC, uint64_t auiData, uint32_t auiSeed);
}

struct VariableNameTable
{
    uint64_t m_kField00; uint64_t m_kField08; uint64_t m_kField10; uint64_t m_kField18;
    uint64_t m_kField20; uint64_t m_kField28;
    uintptr_t* m_pNames;
    int m_iCount;
};

struct BehaviorGraphData
{
    uint64_t m_kField00; uint64_t m_kField08; uint64_t m_kField10; uint64_t m_kField18;
    uint64_t m_kField20; uint64_t m_kField28; uint64_t m_kField30; uint64_t m_kField38;
    uint64_t m_kField40; uint64_t m_kField48; uint64_t m_kField50; uint64_t m_kField58;
    uint64_t m_kField60;
    VariableNameTable* m_pNameTable;
};

struct BehaviorGraphHolder
{
    uint64_t m_kField00; uint64_t m_kField08; uint64_t m_kField10; uint64_t m_kField18;
    uint64_t m_kField20; uint64_t m_kField28; uint64_t m_kField30; uint64_t m_kField38;
    uint64_t m_kField40; uint64_t m_kField48; uint64_t m_kField50; uint64_t m_kField58;
    uint64_t m_kField60; uint64_t m_kField68; uint64_t m_kField70; uint64_t m_kField78;
    uint64_t m_kField80; uint64_t m_kField88; uint64_t m_kField90; uint64_t m_kField98;
    uint64_t m_kFieldA0; uint64_t m_kFieldA8; uint64_t m_kFieldB0; uint64_t m_kFieldB8;
    uint64_t m_kFieldC0;
    BehaviorGraphData* m_pData;
};

extern "C" const char DAT_142c4bb83[];

struct BehaviorGraphRoot
{
    uint8_t m_kData[0x248];
    BehaviorGraphHolder* m_pHolder;

    const char* GetVariableName(int aiExternalID) const
    {
        if (m_pHolder && m_pHolder->m_pData && m_pHolder->m_pData->m_pNameTable)
        {
            VariableNameTable* pTable = m_pHolder->m_pData->m_pNameTable;
            if (aiExternalID >= 0 && aiExternalID < pTable->m_iCount)
                return reinterpret_cast<const char*>(pTable->m_pNames[aiExternalID] & ~static_cast<uintptr_t>(1));
        }
        return DAT_142c4bb83;
    }
};

struct VariableHashEntry
{
    const char* m_pKey;
    int m_iValue;
    int m_iPad;
    VariableHashEntry* m_pNext;
};

struct VariableHashTable
{
    uint64_t m_kField00;
    uint32_t m_kField08;
    uint32_t m_uiSize;
    uint64_t m_kField10;
    VariableHashEntry* m_pSentinel;
    uint64_t m_kField20;
    VariableHashEntry* m_pEntries;

    VariableHashEntry* Find(const BSFixedString& arKey) const
    {
        uint32_t uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<uint64_t>(arKey.m_pData), 0);
        if (!m_pEntries)
            return 0;
        VariableHashEntry* pEntry = &m_pEntries[uiHash & (m_uiSize - 1)];
        if (!pEntry || !pEntry->m_pNext)
            return 0;
        VariableHashEntry* pFound = 0;
        do
        {
            if (pEntry->m_pKey == arKey.m_pData)
            {
                pFound = pEntry;
                break;
            }
            pEntry = pEntry->m_pNext;
        } while (pEntry && pEntry != m_pSentinel);
        return pFound;
    }
};

class SymbolMapBase
{
public:
    virtual ~SymbolMapBase();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual int getInternal(int aiExternalID) const;
};

struct BehaviorGraphProvider
{
    uint8_t m_kData[0x100];
    SymbolMapBase* m_pInnerMap;
};

namespace
{
    class SubGraphVariableSymbolMap : public SymbolMapBase
    {
    public:
        virtual int getInternal(int aiExternalID) const;

        uint64_t m_kField08;
        uint64_t m_kField10;
        uint64_t m_kField18;
        uint64_t m_kField20;
        uint64_t m_kField28;
        BehaviorGraphRoot* m_pRoot;
        uint64_t m_kField38;
        VariableHashTable* m_pTable;
        BehaviorGraphProvider* m_pProvider;
    };

    // src: PC_PDB_2019 0x1416f5120
    int SubGraphVariableSymbolMap::getInternal(int aiExternalID) const
    {
        BSFixedString variableName(m_pRoot->GetVariableName(aiExternalID));
        VariableHashEntry* pEntry = m_pTable->Find(variableName);
        if (pEntry)
        {
            int iSlot = pEntry->m_iValue;
            if (iSlot >= 0)
            {
                SymbolMapBase* pInnerMap = m_pProvider->m_pInnerMap;
                if (pInnerMap)
                    return pInnerMap->getInternal(iSlot);
            }
        }
        return -1;
    }
}
}   // namespace f4m_1416f5120

// @f4 0x1416f5320
namespace f4m_1416f5320 {
class BSFixedString {
public:
    BSFixedString(const char*);
    ~BSFixedString();
    const char* data;
};
namespace BSCRC32 { void GenerateCRC(unsigned int&, uint64_t, unsigned int); }
extern const char DAT_142c4bb83[];

struct hkbBehaviorGraphStringData {
    char pad00[0x40];
    hkArrayBase<hkStringPtr> m_characterPropertyNames;
};
struct hkbBehaviorGraphData {
    char pad00[0x68];
    hkbBehaviorGraphStringData* m_stringData;
};
class hkbSymbolIdMap : public hkReferencedObject {
public:
    virtual int getExternal(int) const;
    virtual int getInternal(int) const;
};
struct hkbBehaviorGraph {
    char pad00[0xc8];
    hkbBehaviorGraphData* m_data;
    char padD0[0x30];
    hkbSymbolIdMap* m_variableIdMap;
    hkbSymbolIdMap* m_characterPropertyIdMap;
};
struct BShkbAnimationGraph {
    char pad00[0x248];
    hkbBehaviorGraph* behaviorGraph;
    const char* characterPropertyName(int id) const {
        if (behaviorGraph && behaviorGraph->m_data && behaviorGraph->m_data->m_stringData) {
            const hkArrayBase<hkStringPtr>& names = behaviorGraph->m_data->m_stringData->m_characterPropertyNames;
            if (id >= 0 && id < names.getSize())
                return names[id].cString();
        }
        return DAT_142c4bb83;
    }
};

struct PropertyMap {
    struct Property { BSFixedString name; int id; };
    struct Entry { Property value; Entry* next; };
    char pad00[12];
    unsigned capacity;
    char pad10[8];
    Entry* sentinel;
    char pad20[8];
    Entry* entries;

    const Entry* find(const BSFixedString& name) const {
        unsigned hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(name.data), 0);
        const Entry* entry = entries ? &entries[(capacity - 1) & hash] : 0;
        if (!entry || !entry->next)
            return 0;
        do {
            if (entry->value.name.data == name.data)
                break;
            entry = entry->next;
            // Q14: A null link ends the loop; a non-null sentinel returns a miss directly.
            if (entry && entry == sentinel)
                return 0;
        } while (entry);
        return entry;
    }
};

namespace {
class SubGraphCharacterPropertySymbolMap : public hkbSymbolIdMap {
    char pad10[0x20];
    BShkbAnimationGraph* animationGraph;
    char pad38[8];
    PropertyMap* properties;
    hkbBehaviorGraph* parentGraph;
public:
    virtual int getInternal(int aiExternalID) const;
};
}

// src: PC_PDB_2019 0x1416f5320
int SubGraphCharacterPropertySymbolMap::getInternal(int aiExternalID) const
{
    BSFixedString characterPropertyName(animationGraph->characterPropertyName(aiExternalID));
    const PropertyMap::Entry* entry = properties->find(characterPropertyName);
    if (entry && entry->value.id >= 0 && parentGraph->m_variableIdMap)
        return parentGraph->m_characterPropertyIdMap->getInternal(entry->value.id);
    return -1;
}
}   // namespace f4m_1416f5320

// @f4 0x1416f56f0
namespace f4m_1416f56f0 {
// src: PC_PDB_2019 0x1416f56f0

struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};

class hkbStateMachine;

class hkbBehaviorGraph : public hkReferencedObject {
public:
    // The global transition data shared by a behavior graph's state machines.
    class GlobalTransitionData : public hkReferencedObject {
    public:
        hkArray<void*> m_transitions;
        hkArray<void*> m_wildcardTransitions;
        hkPointerMap<void*, int> m_stateMachineToIndexMap;
        hkPointerMap<void*, int> m_templateToIndexMap;
        hkPointerMap<void*, int> m_stateMachineTemplateToIndexMap;
    };

    void setGlobalTransitionData(GlobalTransitionData* apGlobalTransitionData);

    char cPad10[0xe8 - 0x10];
    hkRefPtr<GlobalTransitionData> m_globalTransitionData;   // 0xe8
};

typedef hkbBehaviorGraph::GlobalTransitionData GlobalTransitionData;
typedef hkPointerMap<void*, int> TemplateMap;

struct hkbCharacter {
    char cPad00[0x80];
    hkRefPtr<hkbBehaviorGraph> m_behaviorGraph;              // 0x80
};

// The state machine templates of a behavior project (only the parts used here).
struct StateMachineTemplates {
    char cPad00[0xc0];
    void* pTemplates;                                         // 0xc0
    char cPadC8[0xe0 - 0xc8];
    char kTemplateSet[8];                                     // 0xe0
};

namespace BShkbHkxDB {
    struct ProjectDBData {
        char cPad00[0x30];
        char kTemplateSet[0x170 - 0x30];                      // 0x30
        char kGlobalTransitionCache[8];                       // 0x170
    };
}

class BShkbAnimationGraph {
public:
    char cPad00[0x1c8];
    hkbCharacter CharacterInstance;                           // 0x1c8
    char cPad250[0x370 - 0x1c8 - sizeof(hkbCharacter)];
    BShkbHkxDB::ProjectDBData* pProjectDBData;                // 0x370
};

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }
    uint32_t GetSize() const { return size; }
};

namespace {
    struct BehaviorGraphSwapData {
        uint64_t uiPad00;
        StateMachineTemplates* pTemplates;                    // 0x08
        char cPad10[0x48 - 0x10];
    };
}

// `anonymous namespace'::CopyCachedGlobalTransitionDataIntoCurrent
void FUN_1416f62d0(void* apCache, GlobalTransitionData* apData, void* apUnknown1, void* apUnknown2, bool abUnknown);
// `anonymous namespace'::InitializeGlobalTransitionDataForSwapStates
void FUN_1416f6850(GlobalTransitionData* apData, const BSTArray<BehaviorGraphSwapData, BSTArrayHeapAllocator>& arStateA,
                   hkbStateMachine* apStateMachineClone);
// `anonymous namespace'::AddStateMachineTemplateToMap
void FUN_1416f6c40(void* apTemplateSet, TemplateMap* apMap);

struct IDDQueueCollection {
    virtual bool QueueingEnabled();
};
extern IDDQueueCollection* DAT_145a73d10;   // IDDQueueCollection::pInstanceS

struct GlobalTransitionDataCleanupQueue;
void FUN_1416fba60(void* apQueue, const hkRefPtr<GlobalTransitionData>& arItem);   // QueueWithOverflow::Push
void FUN_1416fa2a0(GlobalTransitionDataCleanupQueue* apQueue, const hkRefPtr<GlobalTransitionData>& arItem);   // CleanupQueue::CleanupNow

// CleanupQueue<GlobalTransitionDataQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>
struct GlobalTransitionDataCleanupQueue {
    // Queues an item for cleanup, or cleans up at once when the queue collection is not queueing.
    void Add(const hkRefPtr<GlobalTransitionData>& arItem) {
        if (DAT_145a73d10->QueueingEnabled()) {
            MemoryContextScope kPushScope(0x73);
            FUN_1416fba60(kQueue, arItem);
        } else {
            FUN_1416fa2a0(this, arItem);
        }
    }

    char cPad00[0x80];
    char kQueue[8];                                           // 0x80: QueueWithOverflow<hkRefPtr<GlobalTransitionData>,64>
};
extern GlobalTransitionDataCleanupQueue* DAT_145b03598;     // CleanupQueue<...>::pinstanceS

void FUN_1416f56f0(const BShkbAnimationGraph& arAnimationGraphC,
                   const BSTArray<BehaviorGraphSwapData, BSTArrayHeapAllocator>& arStateA,
                   hkRefPtr<hkbStateMachine>& aspStateMachineClone) {
    MemoryContextScope kScope(0x73);
    hkbBehaviorGraph* pBehaviorGraph = arAnimationGraphC.CharacterInstance.m_behaviorGraph;
    if (pBehaviorGraph) {
        hkRefPtr<GlobalTransitionData> spData;
        spData.setAndDontIncrementRefCount(new GlobalTransitionData());

        BShkbHkxDB::ProjectDBData* pDBData = arAnimationGraphC.pProjectDBData;
        void* pCache = pDBData ? pDBData->kGlobalTransitionCache : 0;
        if (pCache)
            FUN_1416f62d0(pCache, spData, 0, 0, true);

        FUN_1416f6850(spData, arStateA, aspStateMachineClone);

        pDBData = arAnimationGraphC.pProjectDBData;
        void* pTemplateSet = pDBData ? pDBData->kTemplateSet : 0;
        if (pTemplateSet)
            FUN_1416f6c40(pTemplateSet, &spData->m_stateMachineTemplateToIndexMap);

        for (uint32_t i = 0; i < arStateA.GetSize(); ++i) {
            StateMachineTemplates* pTemplates = arStateA[i].pTemplates;
            if (pTemplates && pTemplates->pTemplates)
                FUN_1416f6c40(pTemplates->kTemplateSet, &spData->m_stateMachineTemplateToIndexMap);
        }

        if (DAT_145a73d10) {
            hkRefPtr<GlobalTransitionData> spoldGloblaTransitionData(pBehaviorGraph->m_globalTransitionData.val());
            // the queue gets a plain copy of the pointer; the reference is held by spoldGloblaTransitionData
            GlobalTransitionData* pOld = spoldGloblaTransitionData;
            if (spoldGloblaTransitionData)
                DAT_145b03598->Add(reinterpret_cast<const hkRefPtr<GlobalTransitionData>&>(pOld));
        }

        pBehaviorGraph->setGlobalTransitionData(spData);
    }
}
}   // namespace f4m_1416f56f0

// @f4 0x1416f5dd0
namespace f4m_1416f5dd0 {
// src: PC_PDB_2019 0x1416f5dd0

class BSFixedString
{
public:
    void const* pData;   // 0x0

    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(BSFixedString const& arOther);
};

class hkaSkeleton : public hkReferencedObject
{
};

class hkaAnimation : public hkReferencedObject
{
public:
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual30();
    virtual void UnknownVirtual38();
    virtual void UnknownVirtual40();
    virtual void UnknownVirtual48();
    virtual void UnknownVirtual50();
    virtual void UnknownVirtual58();
    virtual void UnknownVirtual60();
    virtual void UnknownVirtual68();
    virtual void UnknownVirtual70();
    virtual void UnknownVirtual78();
    virtual void UnknownVirtual80();
    virtual void UnknownVirtual88();
    virtual bool UnknownVirtual90() const;
    virtual const hkaSkeleton* getSkeleton() const;   // 98
    virtual void UnknownVirtualA0(hkaSkeleton* apSkeleton);
};

class hkaAnimationBinding : public hkReferencedObject
{
public:
    const char*            m_originalSkeletonName;   // 0x10
    hkRefPtr<hkaAnimation> m_animation;              // 0x18
};

class hkbAnimationBindingWithTriggers : public hkReferencedObject
{
public:
    hkRefPtr<hkaAnimationBinding> m_binding;   // 0x10
};

class hkbCharacterSetup : public hkReferencedObject
{
public:
    hkArray<void*>        m_retargetingSkeletonMappers;   // 0x10
    hkRefPtr<hkaSkeleton> m_animationSkeleton;            // 0x20
};

class hkbCharacter : public hkReferencedObject
{
public:
    unsigned char               m_pad10[0x68];
    hkRefPtr<hkbCharacterSetup> m_setup;   // 0x78
};

class BShkbAnimationGraph
{
public:
    unsigned char m_pad0[0x1c8];
    hkbCharacter  CharacterInstance;   // 0x1c8
};

struct BSTSmartPointerHavokRefCount
{
    static void Acquire(hkReferencedObject* apObject) { apObject->addReference(); }
    static void Release(hkReferencedObject* apObject) { apObject->removeReference(); }
};

template<class T, class RefCount>
class BSTSmartPointer
{
public:
    explicit BSTSmartPointer(T* apPtr = 0) : pPtr(apPtr)
    {
        if (pPtr)
            RefCount::Acquire(pPtr);
    }
    ~BSTSmartPointer()
    {
        if (pPtr)
            RefCount::Release(pPtr);
    }
    BSTSmartPointer& operator=(BSTSmartPointer const& arOther)
    {
        if (arOther.pPtr != pPtr)
        {
            T* pOld = pPtr;
            T* pNew = arOther.pPtr;
            if (pNew)
                RefCount::Acquire(pNew);
            pPtr = pNew;
            if (pOld)
                RefCount::Release(pOld);
        }
        return *this;
    }
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }

    T* pPtr;   // 0x0
};

struct BindingEntry
{
    BSFixedString                             first;    // 0x00
    BSTSmartPointer<hkbAnimationBindingWithTriggers, BSTSmartPointerHavokRefCount> second;   // 0x08
    BindingEntry*                             pNext;    // 0x10
};

class BindingMap
{
public:
    unsigned char m_pad[0xc];
    unsigned int  uiCapacity;   // 0x0c
    unsigned char m_pad2[0x18];
    BindingEntry* pEntries;     // 0x28
};

namespace
{
void SetAnimationSkeletons(BShkbAnimationGraph const& arAnimationGraph, BindingMap const& arAnimationBindingMap)
{
    BindingEntry* pEntry = 0;
    BindingEntry* pEnd = 0;
    if (arAnimationBindingMap.pEntries)
    {
        pEntry = arAnimationBindingMap.pEntries;
        pEnd = arAnimationBindingMap.pEntries + arAnimationBindingMap.uiCapacity;
        while (arAnimationBindingMap.pEntries && pEntry < pEnd && !pEntry->pNext)
            ++pEntry;
    }

    while (pEntry != (arAnimationBindingMap.pEntries ? arAnimationBindingMap.pEntries + arAnimationBindingMap.uiCapacity : 0))
    {
        // the smart pointers are released before moving to the next entry
        {
            BSTSmartPointer<hkbAnimationBindingWithTriggers, BSTSmartPointerHavokRefCount> spBinding;
            if (pEntry)
                spBinding = pEntry->second;
            hkbCharacterSetup* pSetup = arAnimationGraph.CharacterInstance.m_setup;
            hkRefPtr<hkaSkeleton> spSkeleton(pSetup ? pSetup->m_animationSkeleton : hkRefPtr<hkaSkeleton>());
            if (spBinding && spBinding->m_binding && spBinding->m_binding->m_animation
                && spBinding->m_binding->m_animation->UnknownVirtual90())
            {
                if (spSkeleton)
                {
                    const hkaSkeleton* pSkeleton = spBinding->m_binding->m_animation->getSkeleton();
                    if (pSkeleton)
                    {
                        hkRefPtr<const hkaSkeleton> spCurrent(pSkeleton);
                        if (spCurrent != spSkeleton)
                        {
                            BSFixedString bindingName;
                            if (pEntry)
                                bindingName = pEntry->first;
                        }
                    }
                    else
                    {
                        spBinding->m_binding->m_animation->UnknownVirtualA0(spSkeleton);
                    }
                }
            }
        }

        do
        {
            ++pEntry;
        } while (pEntry < pEnd && !pEntry->pNext);
    }
}
}
}   // namespace f4m_1416f5dd0
