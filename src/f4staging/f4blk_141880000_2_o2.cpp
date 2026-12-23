// src/f4staging/f4blk_141880000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x1418821c0
namespace f4m_1418821c0 {
uint64_t FUN_141883230(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t FUN_1416dc710(uint64_t, uint64_t);
uint64_t FUN_1416dc570(uint64_t);

extern unsigned char DAT_14382a4d0[];

uint64_t FUN_1418821c0(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint32_t value2;
        uint32_t value3;
    };
    LocalHelperState1 localState1;
    localState1.value3 = 0xffffffffu;
    localState1.value1 = static_cast<uint64_t>(0);
    localState1.value2 = 0;
    FUN_141883230(arg1, arg2, arg3, arg4, reinterpret_cast<uintptr_t>(&localState1));
    FUN_1416dc710(reinterpret_cast<uintptr_t>(&localState1), reinterpret_cast<uintptr_t>(DAT_14382a4d0));
    const uint64_t callResult3 = FUN_1416dc570(reinterpret_cast<uintptr_t>(&localState1));
    return callResult3;
}
}   // namespace f4m_1418821c0

// @f4 0x141882210
namespace f4m_141882210 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long DAT_145b02f18;
extern "C" char DAT_142c630d0[];

struct ProfileEvent {
    const char* name;
    unsigned int ticks;
};

struct ProfileLog {
    unsigned __int64 unk00;
    ProfileEvent* current;
    unsigned __int64 unk10;
    ProfileEvent* end;
};

struct hkContainerHeapAllocator {};
struct hkbNodeInfo {
    unsigned char m_data[0x3a];
    unsigned char m_flags3a;
    unsigned char m_pad3b;
    unsigned char m_flags3c;
    unsigned char m_pad[3];
};

template <class T, class A>
class hkArray {
public:
    T* m_data;
    int m_size;
    int m_capacity;
};

class hkbNode;

struct hkbCharacter {
    unsigned char m_pad[0x80];
    class hkbBehaviorGraph* m_behaviorGraph;
};

class hkbBehaviorGraph {
public:
    unsigned char m_pad[0xc0];
    hkbNode* m_rootNode;
    hkbNode* getNodeClone(hkbNode* node) const;
};

class hkbContext {
public:
    hkbCharacter* m_character;
    hkbBehaviorGraph* m_rootBehavior;
};

struct hkbUtils {
    static void collectActiveNodes(hkbContext const& context, hkArray<hkbNodeInfo*, hkContainerHeapAllocator>& nodeClonesOut);
private:
    static void collectActiveNodesInternal(hkbContext const& context, hkbNode* node, hkArray<hkbNodeInfo*, hkContainerHeapAllocator>& nodeClonesOut);
};

// src: PC_PDB_2019 0x141882210
void hkbUtils::collectActiveNodes(hkbContext const& context, hkArray<hkbNodeInfo*, hkContainerHeapAllocator>& nodeClonesOut)
{
    ProfileLog* log = (ProfileLog*)TlsGetValue(DAT_145b02f18);
    if (log->current < log->end) {
        ProfileEvent* event = log->current;
        event->name = "TtcollectActiveNodes";
        event->ticks = (unsigned int)__rdtsc();
        log->current = event + 1;
    }

    hkbBehaviorGraph* graph = context.m_rootBehavior;
    if (!graph)
        graph = context.m_character->m_behaviorGraph;
    hkbNode* clone = graph->getNodeClone(graph->m_rootNode);
    collectActiveNodesInternal(context, clone, nodeClonesOut);

    hkbNodeInfo* last = nodeClonesOut.m_data[nodeClonesOut.m_size - 1];
    last->m_flags3c &= ~0x08;
    last->m_flags3a = 1;

    int size = nodeClonesOut.m_size;
    last = nodeClonesOut.m_data[size - 1];
    last->m_flags3c &= ~0x20;

    for (int i = size - 2; i >= 0; --i)
        nodeClonesOut.m_data[i]->m_flags3c &= ~0x20;

    log = (ProfileLog*)TlsGetValue(DAT_145b02f18);
    if (log->current < log->end) {
        ProfileEvent* event = log->current;
        event->name = DAT_142c630d0;
        event->ticks = (unsigned int)__rdtsc();
        log->current = event + 1;
    }
}
}   // namespace f4m_141882210

// @f4 0x141882fb0
namespace f4m_141882fb0 {
class hkbSymbolIdMap : public hkReferencedObject
{
public:
    virtual int getExternal(int internal) const;
    virtual int getInternal(int external) const;
};

class hkbUtils
{
public:
    static void applyIdMap(const hkbSymbolIdMap* idMap, const hkPointerMap<int, bool>& symbolsIn, hkPointerMap<int, bool>& symbolsOut, bool externalToInternal);
};

// src: PC_PDB_2019 0x141882fb0
void hkbUtils::applyIdMap(const hkbSymbolIdMap* idMap, const hkPointerMap<int, bool>& symbolsIn, hkPointerMap<int, bool>& symbolsOut, bool externalToInternal)
{
    hkPointerMap<int, bool>::Iterator it = symbolsIn.getIterator();
    while (symbolsIn.isValid(it))
    {
        int id = symbolsIn.getKey(it);
        if (idMap)
        {
            id = externalToInternal ? idMap->getInternal(id) : idMap->getExternal(id);
        }
        if (!idMap || id >= 0)
        {
            symbolsOut.insert(id, true);
        }
        it = symbolsIn.getNext(it);
    }
}
}   // namespace f4m_141882fb0
