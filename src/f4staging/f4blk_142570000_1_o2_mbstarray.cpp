// src/f4staging/f4blk_142570000_1_o2_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1425712d0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1425712d0 {
#define BSTARRAY_SPECIAL_MEMBERS

class DynamicMemoryManagementPol;

template <class Char, int MaxLength, class Policy>
class BSStringT {
    Char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

template <class T>
class BSTArrayConstIterator {
public:
    explicit BSTArrayConstIterator(const T* position) : pCurrent(position) {}
    BSTArrayConstIterator(const BSTArrayConstIterator& other) : pCurrent(other.pCurrent) {}
    const T* pCurrent;
};

template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T> {
public:
    explicit BSTArrayIterator(T* position) : BSTArrayConstIterator<T>(position) {}
    BSTArrayIterator(const BSTArrayIterator& other) : BSTArrayConstIterator<T>(other) {}
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> aWhere);
    unsigned GetIndex(BSTArrayIterator<T> aWhere) const {
        return static_cast<unsigned>(aWhere.pCurrent - static_cast<const T*>(data));
    }
    void Remove(unsigned index, unsigned count);
    BSTArrayIterator<T> FUN_140b7a660();
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> String;

// src: PC_PDB_2019 0x1425712d0
template <>
BSTArrayIterator<String> BSTArray<String, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<String> aWhere)
{
    const unsigned index = GetIndex(aWhere);
    Remove(index, 1);
    if (size == 0)
        return FUN_140b7a660();
    return BSTArrayIterator<String>(static_cast<String*>(data) + index);
}
}   // namespace f4m_1425712d0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
