// src/f4staging/f4blk_141000000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x141009a60
namespace f4m_141009a60 {
// BSTArrayBase::~BSTArrayBase  // src: PC_PDB_2019 0x141b10fc0
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: PC_PDB_2019 0x141b11250
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// A BSTArray of plain items on the game heap: the destructor frees the block, then runs the base destructors.
// src: PC_PDB_2019 (class name BSTArray)
struct HeapArray : BSTArrayHeapAllocator, BSTArrayBase {
    ~HeapArray()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
        FUN_141b11250(this);
    }
};

// The base of Gamebryo's reference-counted objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// A counted reference to a NiRefObject.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};



// src: PC_PDB_2019 (class name); layout src: reasoned (the destructor's code)
class CombatCoverSearchData {
public:
    ~CombatCoverSearchData();
    uint8_t pad00[0x58];
    HeapArray unk58;  // BSTArray  src: reasoned (offset)
    NiPointer<NiRefObject> unk70;  // src: reasoned (offset)
};

// Destroys the members in reverse order.  src: PC_PDB_2019 0x141009a60
CombatCoverSearchData::~CombatCoverSearchData()
{
}
}   // namespace f4m_141009a60
