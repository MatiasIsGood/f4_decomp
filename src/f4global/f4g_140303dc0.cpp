#include "f4_common.h"
#include "BSSimpleList.h"
#include <string.h>

class MemoryManager;
extern void FUN_141b0f450(char * apInstanceBuffer, unsigned int * apuiInitFence);
extern void * FUN_141b0efd0(MemoryManager *self, unsigned __int64 aSize, unsigned int auiAlignment, bool abAlignmentRequired);
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
};
extern const NiPoint3 DAT_145c08da0;

class BGSStaticCollection {
public:
    struct REF_COL_DATA {
        NiPoint3 location;
        NiPoint3 angle;
        float scale;
        REF_COL_DATA() : location(DAT_145c08da0), angle(DAT_145c08da0), scale(-1.0f) {}
        bool operator==(const REF_COL_DATA& rhs) const { return memcmp(this, &rhs, sizeof(REF_COL_DATA)) == 0; }
    };
};

template <>
class BSSimpleList<BGSStaticCollection::REF_COL_DATA> {
public:
    typedef BGSStaticCollection::REF_COL_DATA T;
    T m_item;
    BSSimpleList* m_pkNext;

    BSSimpleList(const T& item) : m_item(item), m_pkNext(0) {}
    static void* operator new(size_t n) {
        if (DAT_1438cce00 != 2) FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0((MemoryManager*)DAT_1438cc980, n, 0, false);
    }

    void AddHead(const T& item, BSSimpleList* (*apAllocateFn)(T, void*), void* apArg);
};

// src: PC_PDB_2019 0x140303dc0
void BSSimpleList<BGSStaticCollection::REF_COL_DATA>::AddHead(const T& item, BSSimpleList* (*apAllocateFn)(T, void*), void* apArg) {
    if (item == T())
        return;
    if (!(m_item == T())) {
        BSSimpleList* pNode;
        if (apAllocateFn)
            pNode = apAllocateFn(m_item, apArg);
        else
            pNode = new BSSimpleList(m_item);
        pNode->m_pkNext = m_pkNext;
        m_pkNext = pNode;
    }
    m_item = item;
}
