// src/f4staging/f4blk_142560000_b_o2_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x14256bd40
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14256bd40 {
// The shared header's own switch: it declares the array base's and the heap allocator's constructors and destructors
// and the functor's const members, which the game's code uses.
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x14256bd40 (function name)
// src: PDB 1.10.155 (class, base, member, method and parameter names, layouts)

// src: PDB 1.10.155 (the string's memory policy, an empty base)
template <class Character, int MaxLength>
class DynamicMemoryManagementPol
{
};

// src: PDB 1.10.155 (base, members, the constructor from a string, the destructor and Set with their parameters);
// the constructor with the body of the game's own copy 0x140156dd0; a private stand-in until include/ has it
template <class Character, int MaxLength, template <class, int> class MemoryPolicy>
class BSStringT : private MemoryPolicy<Character, MaxLength>
{
public:
    BSStringT(const Character* apString) : pString(0), sLen(0), sMaxLen(0) { Set(apString, 0); }
    ~BSStringT();

    bool Set(const Character* apString, unsigned __int64 auiMaxLen);

private:
    Character* pString;
    unsigned short sLen;
    unsigned short sMaxLen;
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: the constructor with its reserve size,
// InitialReserve and its parameter); the constructor with the body of the game's own copy in this object
// (0x14256c0a0), InitialReserve as the template defines it
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    BSTArray(unsigned int aiReserveSize) { InitialReserve(aiReserveSize); }

private:
    bool InitialReserve(unsigned int aiReserveSize)
    {
        return BSTArrayBase::InitialReserve(BSTArrayAllocatorFunctor<BlockAllocator>(this), aiReserveSize, sizeof(T));
    }
};

namespace BSPlatform
{
// src: PDB 1.10.155 (members, the default constructor); a private stand-in until include/ has it
class BSBNetAccountInfo
{
public:
    BSBNetAccountInfo();

private:
    BSStringT<char, -1, DynamicMemoryManagementPol> sEmailAddress;
    BSStringT<char, -1, DynamicMemoryManagementPol> sUsername;
    bool bNewsOptIn;
    bool bCoppaCompliant;
    BSTArray<int, BSTArrayHeapAllocator> AcceptedLegalDocuments;
};

// An account with no e-mail address or user name, no news opt-in, not COPPA compliant, and room for ten accepted
// legal documents.
BSBNetAccountInfo::BSBNetAccountInfo()
    : sEmailAddress(""),
      sUsername(""),
      bNewsOptIn(false),
      bCoppaCompliant(false),
      AcceptedLegalDocuments(10)
{
}
}
}   // namespace f4m_14256bd40
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
