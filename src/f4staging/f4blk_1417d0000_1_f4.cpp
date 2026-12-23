// src/f4staging/f4blk_1417d0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1417d1060
namespace f4m_1417d1060 {

// hkError::messageAssert (PC_PDB_2019 0x1416ddfb0; the symbol map has no name for it, so it is called by its address name)
int FUN_1416ddfb0(int id, const char* description, const char* file, int line);

// src: reasoned layout (the data object's reference-counted base: 16 bytes before the first PDB field)
class hkDataArrayImpl : public hkBaseObject
{
public:
    int m_count;
    int m_externalCount;
};

// src: PC_PDB_2019 (hkDataWorld, 16 bytes)
class hkDataWorld : public hkReferencedObject
{
};

// src: PC_PDB_2019 (hkDataWorldDict, the members up to the allocator)
class hkDataWorldDict : public hkDataWorld
{
public:
    struct ObjectTracker;

    ObjectTracker* m_tracker;           // 10
    hkMemoryAllocator* m_allocator;     // 18
};

// src: PC_PDB_2019 (VariableIntArrayImplementation)
struct VariableIntArrayImplementation : public hkDataArrayImpl
{
    hkDataWorldDict* m_world;           // 10
    int m_arrayType;                    // 18
    hkArrayBase<int> m_int32Array;      // 20
    hkArrayBase<__int64> m_int64Array;  // 30
    hkBool m_assigned;                  // 40

    void _reallocateArray();
};

// src: PC_PDB_2019 0x1417d1060
void VariableIntArrayImplementation::_reallocateArray()
{
    if (m_assigned)
    {
        char assertBuf[512];
        hkErrStream ostr(assertBuf, 512);
        ostr << "Converting DataObjectArray from 32-bit to 64-bit. If this is intended, always use 64-bit values";
        FUN_1416ddfb0(0x3599e1ed, assertBuf, "Data\\Dict\\hkDataObjectDict.cpp", 1511);
    }

    const hkArrayBase<int>& int32Array = m_int32Array;
    const int size = int32Array.getSize();
    m_int64Array._reserve(*m_world->m_allocator, size);
    m_int64Array.setSizeUnchecked(size);

    for (int i = 0; i < m_int32Array.getSize(); i++)
    {
        m_int64Array[i] = m_int32Array[i];
    }

    m_int32Array._clearAndDeallocate(*m_world->m_allocator);
    m_arrayType = 1;
}
}   // namespace f4m_1417d1060
