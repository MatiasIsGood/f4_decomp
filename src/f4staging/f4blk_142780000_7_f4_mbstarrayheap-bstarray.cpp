// src/f4staging/f4blk_142780000_7_f4_mbstarrayheap-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <utility>

// @f4 0x142787350
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_142787350 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
// The shared header's own switch: it declares the allocator functor's virtual destructor and const members, which
// the game's code uses (the functor built for the insertion).
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x142787350 (function name, parameter names)
// src: PDB 1.10.155 (class, member, method, parameter and enumerator names, layouts)

// The heap allocator's accessors, which BSTArray.h declares, with the bodies of the game's own copies
// (0x140011fe0, 0x1400248d0); the game's code inlines them.




namespace BSScript
{
class IComplexType;

// src: PDB 1.10.155 (the type union, the constructors and the assignment, with the bodies of the game's own copies
// 0x1404dd1a0, 0x1404dd190 and 0x14054b410); a private stand-in until include/ has it
class TypeInfo
{
public:
    enum RawType
    {
        NONE = 0
    };

    TypeInfo()
    {
        uData.pComplexTypeInfo = 0;
        uData.eRawType = NONE;
    }

    TypeInfo(const TypeInfo& arOther) { uData.pComplexTypeInfo = arOther.uData.pComplexTypeInfo; }

    TypeInfo& operator=(const TypeInfo& arOther)
    {
        uData.pComplexTypeInfo = arOther.uData.pComplexTypeInfo;
        return *this;
    }

private:
    union
    {
        RawType eRawType;
        IComplexType* pComplexTypeInfo;
    } uData;
};

// src: PDB 1.10.155 (members, the default and move constructors and Swap with their parameters, with the bodies of
// the game's own copies 0x1404dd1b0, 0x140549a30 and 0x140551700); a private stand-in until include/ has it
class Variable
{
public:
    Variable() : uiValue(0) {}
    Variable(Variable&& arOther) : uiValue(0) { Swap(arOther); }

    void Swap(Variable& arOther)
    {
        std::swap(arOther.VarType, VarType);
        std::swap(arOther.uiValue, uiValue);
    }

private:
    TypeInfo VarType;
    unsigned __int64 uiValue;
};
}

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: QAllocSize, Insert and InsertUninitialized with
// their parameters); the inline members with their bodies as the template defines them
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    unsigned int QAllocSize() const { return BlockAllocator::QAllocSize(); }

    bool Insert(unsigned int aiIndex, T&& amValue);

private:
    bool InsertUninitialized(unsigned int aiIndex)
    {
        return BSTArrayBase::InsertUninitialized(BSTArrayAllocatorFunctor<BlockAllocator>(this), this->QBuffer(),
                                                 QAllocSize(), aiIndex, sizeof(T));
    }
};

// The instance is written as its explicit specialization, because the checker binds no explicit instantiation of a
// class template's member; the body is the template's for this element. A slot is opened at the given index
// (growing the block when it is full) and the given variable is moved into it; the result says whether it was.
template <>
bool BSTArray<BSScript::Variable, BSTArrayHeapAllocator>::Insert(unsigned int aiIndex, BSScript::Variable&& amValue)
{
    bool result = InsertUninitialized(aiIndex);
    if (result)
        new (static_cast<BSScript::Variable*>(QBuffer()) + aiIndex) BSScript::Variable(std::move(amValue));
    return result;
}
}   // namespace f4m_142787350
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
