// src/f4staging/f4blk_140c00000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140c04160
namespace f4m_140c04160 {
void FUN_141b10fd0(BSTArrayHeapAllocator*);
void FUN_141b10d00(BSTArrayBase*);
template<class T> class PipboyElementArray {
public:
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    PipboyElementArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }
};
template<class T> struct NiPointer { T* pObject; NiPointer() : pObject(0) {} };
struct PipboyMapTraits {};
struct PipboyHashPolicy {};
class PipboyMapKernel : public PipboyMapTraits, public PipboyHashPolicy {
public:
    unsigned int uiSize, uiFree, uiLastFree;
    void* pTerminator;
    PipboyMapKernel(void* terminator) : uiSize(0), uiFree(0), uiLastFree(0), pTerminator(terminator) {}
};
struct PipboyMapAllocator {};
class PipboyScatterTable : public PipboyMapKernel, public PipboyMapAllocator {
public:
    void* pTable;
    PipboyScatterTable(void* terminator) : PipboyMapKernel(terminator), pTable(0) {}
};
struct PipboyHashMapTraits {};
class PipboyIdSet : public PipboyHashMapTraits, public PipboyScatterTable {
public:
    PipboyIdSet(void* terminator) : PipboyScatterTable(terminator) {}
};
class PipboyValue {
public:
    virtual ~PipboyValue();
    unsigned int uiId;
    bool IsDirtyToGame, IsDirtyToCompanion;
    PipboyValue* pParentValue;
    PipboyValue(unsigned __int64 parentValue);
};
extern unsigned int DAT_1436d13e4;
class PipboyArray : public PipboyValue {
public:
    PipboyElementArray<PipboyValue*> Elements;
    PipboyIdSet AddedElementsIds;
    PipboyElementArray<unsigned int> RemovedElementIds;
    bool bNewlyCreated;
    PipboyArray(PipboyValue* apParent);
    virtual ~PipboyArray();
};
// src: PC_PDB_2019 0x140c04160
PipboyArray::PipboyArray(PipboyValue* apParent)
    : PipboyValue(reinterpret_cast<unsigned __int64>(apParent)), AddedElementsIds(&DAT_1436d13e4)
{
    bNewlyCreated = true;
}


}   // namespace f4m_140c04160

// @f4 0x140c041d0
namespace f4m_140c041d0 {
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

template <class T>
class BSTArray
{
public:
    ~BSTArray()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
        FUN_141b11250(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class BSTScatterTableBaseUInt;
void FUN_1400ab2d0(BSTScatterTableBaseUInt* table);

// The scatter table behind BSTSet<unsigned int>; its destructor is out of line.
class BSTScatterTableBaseUInt
{
public:
    ~BSTScatterTableBaseUInt() { FUN_1400ab2d0(this); }

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiGood;
    void* pSentinel;
    void* pAllocator;
    void* pEntries;
};

class BSTSetUInt
{
public:
    unsigned __int64 uiPolicy;
    BSTScatterTableBaseUInt table;
};

class PipboyValue
{
public:
    virtual ~PipboyValue();

    unsigned int uiID;
    bool bIsDirtyGame;
    bool bIsDirtyFrontEnd;
    PipboyValue* pParentValue;
};

class PipboyArray : public PipboyValue
{
public:
    virtual ~PipboyArray();

    void Clear();

    BSTArray<PipboyValue*> Elements;
    BSTSetUInt AddedElementsIds;
    BSTArray<unsigned int> RemovedElementIds;
    bool bNewlyCreated;
};

// src: PC_PDB_2019 0x140c041d0
PipboyArray::~PipboyArray()
{
    Clear();
}
}   // namespace f4m_140c041d0
