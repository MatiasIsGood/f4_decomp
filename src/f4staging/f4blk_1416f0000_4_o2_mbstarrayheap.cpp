// src/f4staging/f4blk_1416f0000_4_o2_mbstarrayheap.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "hkPlanarPrelude.h"
#include "BSTArray_inst.h"
#include "BSFixedString.h"
#include <stdlib.h>

// @f4 0x1416f4c00
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_1416f4c00 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

class hkbStateMachine;

// src: PC_PDB_2019 (hkbSymbolIdMap, 0x30 bytes)
class hkbSymbolIdMap : public hkReferencedObject
{
public:
    virtual ~hkbSymbolIdMap();

    hkArray<int, hkContainerHeapAllocator> m_internalToExternalMap;             // 0x10
    hkPointerMap<int, int, hkContainerHeapAllocator> m_externalToInternalMap;   // 0x20
};

// src: PC_PDB_2019 (hkbNode: m_userData at its offset)
class hkbNode : public hkReferencedObject
{
public:
    uint8_t pad_010[0x30 - 0x10];
    hkUlong m_userData;   // 0x30
};

// src: PC_PDB_2019 (hkbBehaviorGraph: m_eventIdMap at its offset; getNodeClone is bound in the map)
class hkbBehaviorGraph : public hkbNode
{
public:
    hkbNode* getNodeClone(hkbNode* apTemplate) const;

    uint8_t pad_038[0xf0 - 0x38];
    hkRefPtr<hkbSymbolIdMap> m_eventIdMap;   // 0xf0
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: the allocation size with the local-buffer flag in its top bit, then
// the heap pointer or the local buffer); QBuffer: reasoned name, as the kit's BSTArrayHeapAllocator (verified sibling
// SetupNewSharedData 0x1416f5a50)
template <int N>
class BSTSmallArrayHeapAllocator
{
public:
    const void* QBuffer() const
    {
        return (uiAllocSize & 0x80000000) ? static_cast<const void*>(Buffer.LocalBuffer) : Buffer.pHeapBuffer;
    }

    unsigned int uiAllocSize;   // 00
    union
    {
        void* pHeapBuffer;
        char LocalBuffer[N];
    } Buffer;                   // 08
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>: the members this function uses)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(this->QBuffer())[auiIndex]; }
};

// src: PC_PDB_2019 (BSTTuple<T, U>)
template <class T, class U>
struct BSTTuple
{
    T First;
    U Second;
};

// src: PC_PDB_2019 (SharedBehaviorGraphData: pRootSubGraph at its offset)
struct SharedBehaviorGraphData
{
    uint8_t pad_000[0xc0];
    hkbBehaviorGraph* pRootSubGraph;   // c0
};

namespace
{
// src: PC_PDB_2019 (the three sub-graph symbol maps, as in the verified SetupNewSharedData 0x1416f5a50; only the base is
// used here)
class SubGraphEventSymbolMap : public hkbSymbolIdMap
{
};

class SubGraphVariableSymbolMap : public hkbSymbolIdMap
{
};

class SubGraphCharacterPropertySymbolMap : public hkbSymbolIdMap
{
};

// src: PC_PDB_2019 (SymbolMapCollection: the three maps, as in the verified 0x1416f5a50)
struct SymbolMapCollection
{
    hkRefPtr<SubGraphEventSymbolMap> spEventMap;                          // 00
    hkRefPtr<SubGraphVariableSymbolMap> spVariableMap;                    // 08
    hkRefPtr<SubGraphCharacterPropertySymbolMap> spCharacterPropertyMap;   // 10
};

typedef BSTTuple<const hkbBehaviorGraph*, SymbolMapCollection> SymbolMapTuple;

// src: PC_PDB_2019 (BehaviorGraphSwapData, 0x48 bytes: the sub-graph handle, the shared data and the symbol maps per
// sub-graph, as the verified 0x1416f5a50 and 0x1416f3a80)
struct BehaviorGraphSwapData
{
    unsigned __int64 uiSubgraphHandle;                                      // 00
    const SharedBehaviorGraphData* pSharedData;                             // 08
    BSTArray<SymbolMapTuple, BSTSmallArrayHeapAllocator<32> > SymbolMapsA;   // 10
    uint8_t pad_040[0x8];
};
}

// src: PC_PDB_2019 (BShkbAnimationGraphSwapData, 0x30 bytes)
struct BShkbAnimationGraphSwapData
{
    BSTArray<BehaviorGraphSwapData, BSTArrayHeapAllocator> SubBehaviorA;   // 00
    hkRefPtr<hkbStateMachine> spSwapStateMachineClone;                     // 18
    hkRefPtr<hkbBehaviorGraph> spLocalBehavior;                            // 20
    BSSpinLock& rInstanceDataLock;                                          // 28
};

// src: PC_PDB_2019 (BShkbAnimationGraph: pSwapData at its offset)
class BShkbAnimationGraph
{
public:
    uint8_t pad_000[0x3a0];
    BShkbAnimationGraphSwapData* pSwapData;   // 3a0
};

namespace BShkbAnimationGraphHelpers
{
BShkbAnimationGraph* GetGraphFromRootBehavior(const hkbBehaviorGraph& arRootBehavior);
}

class BSBehaviorGraphSwapSingleton
{
public:
    hkbSymbolIdMap* GetEventSymbolMapHelper(const hkbBehaviorGraph& arRootBehavior, hkbBehaviorGraph& arLocalTemplate);
};

// src: PC_PDB_2019 0x1416f4c00
hkbSymbolIdMap* BSBehaviorGraphSwapSingleton::GetEventSymbolMapHelper(const hkbBehaviorGraph& arRootBehavior, hkbBehaviorGraph& arLocalTemplate)
{
    hkbSymbolIdMap* pResult = 0;
    hkbNode* pClone = arRootBehavior.getNodeClone(&arLocalTemplate);
    if (pClone)
    {
        pResult = static_cast<hkbBehaviorGraph*>(pClone)->m_eventIdMap;
    }
    else
    {
        const BShkbAnimationGraph* pAnimationGraph = BShkbAnimationGraphHelpers::GetGraphFromRootBehavior(arRootBehavior);
        if (pAnimationGraph)
        {
            BShkbAnimationGraphSwapData* pSwapData = pAnimationGraph->pSwapData;
            if (pSwapData)
            {
                BSAutoLock<BSSpinLock> lock(pSwapData->rInstanceDataLock);
                const unsigned int uiCount = pSwapData->SubBehaviorA.size;
                bool bFound = false;
                for (unsigned int i = 0; !bFound && i < uiCount; ++i)
                {
                    const BehaviorGraphSwapData& rData = pSwapData->SubBehaviorA[i];
                    // src: reasoned (a local template's m_userData holds the root sub-graph it was loaded for)
                    if (rData.pSharedData &&
                        rData.pSharedData->pRootSubGraph == reinterpret_cast<hkbBehaviorGraph*>(arLocalTemplate.m_userData))
                    {
                        bFound = true;
                        unsigned int uiIndex = 0xFFFFFFFF;
                        const unsigned int uiMapCount = rData.SymbolMapsA.size;
                        for (unsigned int j = 0; j < uiMapCount && uiIndex == 0xFFFFFFFF; ++j)
                        {
                            if (&arLocalTemplate == rData.SymbolMapsA[j].First)
                                uiIndex = j;
                        }
                        if (uiIndex != 0xFFFFFFFF)
                            pResult = rData.SymbolMapsA[uiIndex].Second.spEventMap;
                        else
                            pResult = arLocalTemplate.m_eventIdMap;
                    }
                }
            }
        }
    }
    return pResult;
}
}   // namespace f4m_1416f4c00
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x1416f4eb0
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_1416f4eb0 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

namespace BSCRC32
{
// src: PC_PDB_2019 0x141b10830
void GenerateCRC(uint32_t& crc, uint64_t data, uint32_t seed);

// src: reasoned from CRC hashing of interned string handles
inline uint32_t GetStringHandleCRC(const BSFixedString& key)
{
    uint32_t hash;
    GenerateCRC(hash, reinterpret_cast<uint64_t>(key.pData), 0);
    return hash;
}
}

extern const char DAT_142c4bb83[];
extern uint32_t DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
extern "C" void FUN_142b57d10();
extern "C" void FUN_141b41d40(BSFixedString* string, const char* text);

// src: PC_PDB_2019 static initializer and destructor symbols
inline const BSFixedString& BSShaderDataEmptyPath()
{
    // Q14: Expand the shared empty-string initialization and its exit-time cleanup.
    if (!(DAT_1458d4178 & 1)) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, DAT_142c4bb83);
        atexit(FUN_142b57d10);
    }
    return DAT_1458d4170;
}

// src: RTTI and PC_PDB_2019 member names
class hkbSymbolIdMap : public hkReferencedObject
{
public:
    virtual int getExternal(int internalId) const;
    virtual int getInternal(int externalId) const;

private:
    hkArray<int, hkContainerHeapAllocator> m_externalToInternal;
    hkArray<int, hkContainerHeapAllocator> m_internalToExternal;
};

// src: PC_PDB_2019 type and setEventIdMap
class hkbBehaviorGraph : public hkReferencedObject
{
public:
    uint64_t unknown_010;
    uint64_t unknown_018;
    uint64_t unknown_020;
    uint64_t unknown_028;
    uint64_t unknown_030;
    uint64_t unknown_038;
    uint64_t unknown_040;
    uint64_t unknown_048;
    uint64_t unknown_050;
    uint64_t unknown_058;
    uint64_t unknown_060;
    uint64_t unknown_068;
    uint64_t unknown_070;
    uint64_t unknown_078;
    uint64_t unknown_080;
    uint64_t unknown_088;
    uint64_t unknown_090;
    uint64_t unknown_098;
    uint64_t unknown_0a0;
    uint64_t unknown_0a8;
    uint64_t unknown_0b0;
    uint64_t unknown_0b8;
    uint64_t unknown_0c0;
    uint64_t unknown_0c8;
    uint64_t unknown_0d0;
    uint64_t unknown_0d8;
    uint64_t unknown_0e0;
    uint64_t unknown_0e8;
    hkRefPtr<hkbSymbolIdMap> m_eventIdMap;

    const hkbSymbolIdMap* getEventIdMap() const { return m_eventIdMap; }
};

namespace BShkbHkxDB
{
// src: PC_PDB_2019 BeginPopulateHandles and layout inferred from event name lookup
class ProjectDBData
{
public:
    uint64_t unknown_000;
    uint64_t unknown_008;
    uint64_t unknown_010;
    uint64_t unknown_018;
    uint64_t unknown_020;
    uint64_t unknown_028;
    uint64_t unknown_030;
    uint64_t unknown_038;
    uint64_t unknown_040;
    uint64_t unknown_048;
    uint64_t unknown_050;
    uint64_t unknown_058;
    uint64_t unknown_060;
    uint64_t unknown_068;
    uint64_t unknown_070;
    uint64_t unknown_078;
    uint64_t unknown_080;
    uint64_t unknown_088;
    uint64_t unknown_090;
    uint64_t unknown_098;
    uint64_t unknown_0a0;
    uint64_t unknown_0a8;
    uint64_t unknown_0b0;
    uint64_t unknown_0b8;
    uint64_t unknown_0c0;
    uint64_t unknown_0c8;
    uint64_t unknown_0d0;
    BSTArray<BSFixedString, BSTArrayHeapAllocator> EventNamesA;
};
}

// src: RTTI and project database access
class BShkbAnimationGraph
{
public:
    const BSTArray<BSFixedString, BSTArrayHeapAllocator>* QEventNameA() const
    {
        return pProjectDBData ? &pProjectDBData->EventNamesA : nullptr;
    }

private:
    uint64_t unknown_000;
    uint64_t unknown_008;
    uint64_t unknown_010;
    uint64_t unknown_018;
    uint64_t unknown_020;
    uint64_t unknown_028;
    uint64_t unknown_030;
    uint64_t unknown_038;
    uint64_t unknown_040;
    uint64_t unknown_048;
    uint64_t unknown_050;
    uint64_t unknown_058;
    uint64_t unknown_060;
    uint64_t unknown_068;
    uint64_t unknown_070;
    uint64_t unknown_078;
    uint64_t unknown_080;
    uint64_t unknown_088;
    uint64_t unknown_090;
    uint64_t unknown_098;
    uint64_t unknown_0a0;
    uint64_t unknown_0a8;
    uint64_t unknown_0b0;
    uint64_t unknown_0b8;
    uint64_t unknown_0c0;
    uint64_t unknown_0c8;
    uint64_t unknown_0d0;
    uint64_t unknown_0d8;
    uint64_t unknown_0e0;
    uint64_t unknown_0e8;
    uint64_t unknown_0f0;
    uint64_t unknown_0f8;
    uint64_t unknown_100;
    uint64_t unknown_108;
    uint64_t unknown_110;
    uint64_t unknown_118;
    uint64_t unknown_120;
    uint64_t unknown_128;
    uint64_t unknown_130;
    uint64_t unknown_138;
    uint64_t unknown_140;
    uint64_t unknown_148;
    uint64_t unknown_150;
    uint64_t unknown_158;
    uint64_t unknown_160;
    uint64_t unknown_168;
    uint64_t unknown_170;
    uint64_t unknown_178;
    uint64_t unknown_180;
    uint64_t unknown_188;
    uint64_t unknown_190;
    uint64_t unknown_198;
    uint64_t unknown_1a0;
    uint64_t unknown_1a8;
    uint64_t unknown_1b0;
    uint64_t unknown_1b8;
    uint64_t unknown_1c0;
    uint64_t unknown_1c8;
    uint64_t unknown_1d0;
    uint64_t unknown_1d8;
    uint64_t unknown_1e0;
    uint64_t unknown_1e8;
    uint64_t unknown_1f0;
    uint64_t unknown_1f8;
    uint64_t unknown_200;
    uint64_t unknown_208;
    uint64_t unknown_210;
    uint64_t unknown_218;
    uint64_t unknown_220;
    uint64_t unknown_228;
    uint64_t unknown_230;
    uint64_t unknown_238;
    uint64_t unknown_240;
    uint64_t unknown_248;
    uint64_t unknown_250;
    uint64_t unknown_258;
    uint64_t unknown_260;
    uint64_t unknown_268;
    uint64_t unknown_270;
    uint64_t unknown_278;
    uint64_t unknown_280;
    uint64_t unknown_288;
    uint64_t unknown_290;
    uint64_t unknown_298;
    uint64_t unknown_2a0;
    uint64_t unknown_2a8;
    uint64_t unknown_2b0;
    uint64_t unknown_2b8;
    uint64_t unknown_2c0;
    uint64_t unknown_2c8;
    uint64_t unknown_2d0;
    uint64_t unknown_2d8;
    uint64_t unknown_2e0;
    uint64_t unknown_2e8;
    uint64_t unknown_2f0;
    uint64_t unknown_2f8;
    uint64_t unknown_300;
    uint64_t unknown_308;
    uint64_t unknown_310;
    uint64_t unknown_318;
    uint64_t unknown_320;
    uint64_t unknown_328;
    uint64_t unknown_330;
    uint64_t unknown_338;
    uint64_t unknown_340;
    uint64_t unknown_348;
    uint64_t unknown_350;
    uint64_t unknown_358;
    uint64_t unknown_360;
    uint64_t unknown_368;
    const BShkbHkxDB::ProjectDBData* pProjectDBData;
};

namespace
{
// src: reasoned from the interned string keys and collision chains
struct EventSymbolTable
{
    struct Entry
    {
        BSFixedString key;
        int eventId;
        const Entry* next;
    };

    uint64_t unknown_000;
    uint32_t unknown_008;
    uint32_t capacity;
    uint32_t freeEntries;
    uint32_t lastFreeEntry;
    const Entry* sentinel;
    uint64_t unknown_020;
    const Entry* entries;

    const Entry* Find(const BSFixedString& key, uint32_t hash) const
    {
        const Entry* found = nullptr;
        if (entries) {
            const Entry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key.pData == key.pData) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }
};

// src: RTTI and PC_PDB_2019 getExternal and getInternal
class SubGraphEventSymbolMap : public hkbSymbolIdMap
{
public:
    virtual int getExternal(int aiInternalID) const;
    virtual int getInternal(int aiExternalID) const;

private:
    const BShkbAnimationGraph& rAnimationGraph;
    const hkbBehaviorGraph& rTemplateSubGraphRoot;
    const EventSymbolTable& rmSubGraphNameToEventID;
    hkRefPtr<hkbBehaviorGraph> pTemplateGraphToReinterpret;
};

// src: PC_PDB_2019 0x1416f4eb0
int SubGraphEventSymbolMap::getInternal(int aiExternalID) const
{
    const BSFixedString& eventName =
        rAnimationGraph.QEventNameA() && aiExternalID >= 0 &&
                aiExternalID < static_cast<int>(rAnimationGraph.QEventNameA()->size)
            ? static_cast<const BSFixedString*>(rAnimationGraph.QEventNameA()->QBuffer())[
                  static_cast<unsigned int>(aiExternalID)]
            : BSShaderDataEmptyPath();

    const EventSymbolTable& symbols = rmSubGraphNameToEventID;
    const EventSymbolTable::Entry* found = symbols.Find(eventName, BSCRC32::GetStringHandleCRC(eventName));
    if (!found) {
        return -1;
    }

    const int eventId = found->eventId;
    if (eventId < 0) {
        return -1;
    }

    const hkbSymbolIdMap* eventIdMap = pTemplateGraphToReinterpret->getEventIdMap();
    if (eventIdMap == nullptr) {
        return found->eventId;
    }
    return eventIdMap->getInternal(eventId);
}
}
}   // namespace f4m_1416f4eb0
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
