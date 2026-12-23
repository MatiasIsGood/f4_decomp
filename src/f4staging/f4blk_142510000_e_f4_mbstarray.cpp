// src/f4staging/f4blk_142510000_e_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"

// @f4 0x14251ec90
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14251ec90 {
#define BSTARRAY_SPECIAL_MEMBERS

class BSPathingStreamRead;
class BSNavmeshInfo;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {};

class BSPathingLOSGridCell {
public:
    virtual ~BSPathingLOSGridCell();
    virtual void Read(BSPathingStreamRead& stream);
    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    BSPathingLOSGridCell() { bAllSeen = false; pNavMeshInfo = 0; iNavMeshGridCellIndex = ~0u; }
    bool bAllSeen;
    BSTArray<char, BSTArrayHeapAllocator> SeenTriangleList;
    BSNavmeshInfo* pNavMeshInfo;
    unsigned int iNavMeshGridCellIndex;
};

class BSPathingStream {
public:
    template <class T> class Trait {
    public:
        static bool Read(BSPathingStreamRead& arStream, T& arpRetGridCell);
    };
};

// src: PC_PDB_2019 0x14251ec90
template <> bool BSPathingStream::Trait<BSPathingLOSGridCell*>::Read(BSPathingStreamRead& arStream, BSPathingLOSGridCell*& arpRetGridCell)
{
    arpRetGridCell = new BSPathingLOSGridCell;
    arpRetGridCell->Read(arStream);
    return true;
}
}   // namespace f4m_14251ec90
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
