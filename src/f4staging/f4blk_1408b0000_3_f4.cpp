// src/f4staging/f4blk_1408b0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1408b3b40
namespace f4m_1408b3b40 {
void FUN_141b10fc0(BSTArrayBase* base);

// BSTArrayBase with its out-of-line destructor (not declared in the shared header yet).
struct BSTArrayBaseOwner : BSTArrayBase
{
    ~BSTArrayBaseOwner() { FUN_141b10fc0(this); }
};

class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacityAndLocal;
};

template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetData() { return (uiCapacityAndLocal & 0x80000000) ? aLocal : pHeap; }

    union
    {
        void* pHeap;
        char aLocal[N];
    };
};

template <class T, unsigned int N>
class BSTSmallArray
{
public:
    ~BSTSmallArray()
    {
        if (allocator.GetData())
        {
            allocator.Deallocate();
            base.size = 0;
        }
    }

    BSTSmallArrayHeapAllocator<sizeof(T) * N> allocator;
    BSTArrayBaseOwner base;
};

class CombatObjectBase
{
public:
    virtual ~CombatObjectBase();

    unsigned int uiRefCount;
};

class __declspec(novtable) CombatObject : public CombatObjectBase
{
public:
    virtual ~CombatObject() {}
};

namespace CombatMathUtilities {

struct GenericShape
{
    char shapeData[0x20];
};

class ShapeCollection
{
public:
    BSTSmallArray<GenericShape, 10> ShapesA;
};

}

class __declspec(novtable) CombatPathingSearchArea : public CombatObject, public CombatMathUtilities::ShapeCollection
{
public:
    virtual ~CombatPathingSearchArea();
};

// src: PC_PDB_2019 0x1408b3b40
CombatPathingSearchArea::~CombatPathingSearchArea()
{
}
}   // namespace f4m_1408b3b40
