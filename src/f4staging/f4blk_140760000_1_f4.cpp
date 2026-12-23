// src/f4staging/f4blk_140760000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140761ee0
namespace f4m_140761ee0 {
// src: PC_PDB_2019 0x140761ee0
// Shared/Pathfinding/Obstacle/NavMeshObstacleManager.cpp

// BSTArrayHeapAllocator::BSTArrayHeapAllocator and BSTArrayBase::BSTArrayBase (not declared in BSTArray.h yet; see there)
void FUN_141b10fd0(BSTArrayHeapAllocator* pAllocator);
void FUN_141b10d00(BSTArrayBase* pBase);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // The real constructor runs both base constructors; they are called by placeholder (see BSTArray.h).
    // __assume stands in for base-subobject construction, which never null-checks this.
    BSTArray()
    {
        __assume(this != 0);
        FUN_141b10fd0(this);
        FUN_141b10d00(this);
    }
};

extern unsigned int DAT_145c08e70;  // NiRefObject::ms_uiObjects

class NiRefObject
{
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(reinterpret_cast<long*>(&DAT_145c08e70)); }
    virtual ~NiRefObject();

    unsigned int m_uiRefCount;
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

class BSNavmeshObstacleData;

class BSNavmeshReferenceObstacleArray : public NiRefObject
{
public:
    BSNavmeshReferenceObstacleArray();
    virtual ~BSNavmeshReferenceObstacleArray();

    unsigned int SourceFormID;
    float SourceScale;
    BSTArray<NiPointer<BSNavmeshObstacleData>, BSTArrayHeapAllocator> Obstacles;
};

BSNavmeshReferenceObstacleArray::BSNavmeshReferenceObstacleArray() : SourceFormID(0xFFFFFFFF), SourceScale(1.0f)
{
}
}   // namespace f4m_140761ee0
