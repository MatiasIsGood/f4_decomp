// src/f4staging/f4blk_1417d0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1417dc3e0
namespace f4m_1417dc3e0 {
class hkClassNameRegistry : public hkReferencedObject
{
};

class hkPackfileData : public hkReferencedObject
{
};

struct hkDataObject_Handle
{
    void* p0;
    void* p1;
};

template <class K, class V>
class hkSerializeMultiMap
{
public:
    hkSerializeMultiMap() : m_freeChainStart(-1) {}

    hkArray<V> m_valueChain;
    hkMap<K, int> m_indexMap;
    int m_freeChainStart;
};

struct Copier
{
    struct PointerPatch
    {
        void* a;
        void* b;
    };
    struct LiveObjectInfo
    {
        void* a;
    };

    Copier(const hkClassNameRegistry* creg, unsigned int allocatedOnHeap, unsigned int destroyOnCopy);

    hkArray<hkDataObject_Handle> m_todos;
    hkSerializeMultiMap<hkDataObject_Handle, PointerPatch> m_pointerPatchesFromHandle;
    hkMap<hkDataObject_Handle, LiveObjectInfo> m_liveInfoFromHandle;
    hkArray<hkDataObject_Handle> m_copyStack;
    hkArray<hkVariant> m_postFinishObjects;
    hkRefPtr<const hkClassNameRegistry> m_classReg;
    hkRefPtr<hkPackfileData> m_trackedData;
    unsigned int m_allocatedOnHeap;
    unsigned int m_destroyOnCopy;
};

// src: PC_PDB_2019 0x1417dc3e0
Copier::Copier(const hkClassNameRegistry* creg, unsigned int allocatedOnHeap, unsigned int destroyOnCopy)
    : m_classReg(creg), m_allocatedOnHeap(allocatedOnHeap), m_destroyOnCopy(destroyOnCopy)
{
}
}   // namespace f4m_1417dc3e0
