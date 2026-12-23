// src/f4staging/f4blk_142570000_0_o2_mbstarrayheap-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <utility>

// @f4 0x142570520
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_142570520 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
// The shared header's own switch: it declares the allocator functor's virtual destructor and const members, which
// the game's code uses (the functor's vtable reset after the addition).
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x142570520 (function name, parameter and local names)
// src: PDB 1.10.155 (class, base, member, method and parameter names, layouts)

// The heap allocator's accessors, which BSTArray.h declares, with the bodies of the game's own copies
// (0x140011fe0, 0x1400248d0); the game's code inlines them.// src: PDB 1.10.155 (the string's memory policy, an empty base)
template <class Character, int MaxLength>
class DynamicMemoryManagementPol
{
};

// src: PDB 1.10.155 (base, members, the copy constructor, the destructor, Set and QString with their parameters);
// the copy constructor and QString with the bodies of the game's own copies 0x1407edc40 and 0x14004f6c0; a private
// stand-in until include/ has it
template <class Character, int MaxLength, template <class, int> class MemoryPolicy>
class BSStringT : private MemoryPolicy<Character, MaxLength>
{
public:
    BSStringT(const BSStringT& arString) : pString(0), sLen(0), sMaxLen(0) { Set(arString.QString(), 0); }
    ~BSStringT();

    bool Set(const Character* apString, unsigned __int64 auiMaxLen);
    const Character* QString() const { return pString ? pString : ""; }

private:
    Character* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

namespace BSPlatform
{
// src: PDB 1.10.155 (members; the copy constructor is the compiler's); a private stand-in until include/ has it
class BNetImage
{
private:
    BSStringT<char, -1, DynamicMemoryManagementPol> sImageURL;
    unsigned __int64 uiImageSize;
};
}

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: QAllocSize and Add with its parameter); the
// inline member with its body as the template defines it
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    unsigned int QAllocSize() const { return BlockAllocator::QAllocSize(); }

    unsigned int Add(T&& amValue);
};

// The instance is written as its explicit specialization, because the checker binds no explicit instantiation of a
// class template's member; the body is the template's for this element. A slot is added at the end (growing the
// block when it is full) and the given image is moved into it; the slot's index is returned.
template <>
unsigned int BSTArray<BSPlatform::BNetImage, BSTArrayHeapAllocator>::Add(BSPlatform::BNetImage&& amValue)
{
    unsigned int index = AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(this), QAllocSize(),
                                          sizeof(BSPlatform::BNetImage));
    BSPlatform::BNetImage* ploc = static_cast<BSPlatform::BNetImage*>(QBuffer()) + index;
    new (ploc) BSPlatform::BNetImage(std::move(amValue));
    return index;
}
}   // namespace f4m_142570520
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
