// src/f4staging/f4blk_142930000_6_o2_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <new>
#include "BSTArray.h"

// @f4 0x142936000
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_142936000 {
#define BSTARRAY_SPECIAL_MEMBERS

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    const char* pString;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
private:
    void ConstructDefaultItems(uint32_t auiIndex, uint32_t auiCount)
    {
        T* pItem = static_cast<T*>(this->data) + auiIndex;
        for (uint32_t i = 0; i < auiCount; ++i, ++pItem)
            new (pItem) T();
    }
};

struct FffMorphS
{
    FffMorphS() : cType(2) {}
    BSFixedString kName;
    unsigned char cType;
};

struct FffTriStatMorphS : public FffMorphS
{
    FffTriStatMorphS() { cType = 1; }
    void* pUnk10;
    BSTArray<unsigned int, BSTArrayHeapAllocator> kVertices;
};

// src: PC_PDB_2019 0x142936000
template class BSTArray<FffTriStatMorphS, BSTArrayHeapAllocator>;
}   // namespace f4m_142936000
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
