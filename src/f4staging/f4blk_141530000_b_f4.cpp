// src/f4staging/f4blk_141530000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14153b560
namespace f4m_14153b560 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern void* DAT_14382a4d0;

class hkBaseObject {
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject {
public:
    virtual ~hkReferencedObject() {}
    unsigned short m_memSizeAndFlags;
    short m_referenceCount;
};

struct hknpDynamicCompoundShapeTree {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class __declspec(novtable) hknpDynamicCompoundShapeData : public hkReferencedObject {
public:
    virtual ~hknpDynamicCompoundShapeData();
    hknpDynamicCompoundShapeTree m_aabbTree;
};

// src: PC_PDB_2019 0x14153b560
hknpDynamicCompoundShapeData::~hknpDynamicCompoundShapeData() {
    m_aabbTree.m_size = 0;
    if (m_aabbTree.m_capacityAndFlags >= 0) {
        reinterpret_cast<hkMemoryAllocator*>(&DAT_14382a4d0)->bufFree(
            m_aabbTree.m_data, (m_aabbTree.m_capacityAndFlags & 0x3fffffff) * 32);
    }
    m_aabbTree.m_data = 0;
    m_aabbTree.m_capacityAndFlags = static_cast<int>(0x80000000u);
}
}   // namespace f4m_14153b560
