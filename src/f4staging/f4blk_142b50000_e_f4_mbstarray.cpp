// src/f4staging/f4blk_142b50000_e_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x142b5ed40
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_142b5ed40 {
// The destructor of a static object, written out as the function the compiler generates, because the checker binds only placeholders.
// The object is Workshop's RootNode, the root of the workshop menu's node tree.
// The shared header's own switch: it declares the array base's and the heap allocator's destructors, which the game's
// code calls.
#define BSTARRAY_SPECIAL_MEMBERS

// src: PDB 1.10.155 (class, member, method and parameter names, layouts)

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types; its destructor destroys the items and frees the
// block); DestructItems' instance has no map name of its own and is declared under its placeholder
template <class T, class BlockAllocator>
class BSTArray : public BlockAllocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (this->data)
        {
            FUN_140241c30(0, size);
            this->Deallocate();
            size = 0;
        }
    }

private:
    // BSTArray::DestructItems (src: PDB 1.10.155)
    void FUN_140241c30(unsigned int aiStartIndex, unsigned int aiCount);
};

// src: PDB 1.10.155 (ClearArray and its parameters)
template <class T, class BlockAllocator>
void ClearArray(BSTArray<T*, BlockAllocator>& arArray, bool abFreeMemory);

class BGSKeyword;
class BGSConstructibleObject;
class TESForm;

namespace Workshop
{
// src: PDB 1.10.155 (members, the destructor, Clear); a private stand-in until include/ has it
class WorkshopMenuNode
{
public:
    ~WorkshopMenuNode() { Clear(); }

    // Empties the node: its keyword, parent, recipe, place and selection, and its children, which are deleted.
    void Clear()
    {
        pFilterKeyword = 0;
        pParent = 0;
        pRecipe = 0;
        uiRow = 0;
        uiColumn = 0;
        bSelected = false;
        if (ChildA.size > 0)
            ClearArray(ChildA, true);
    }

    BGSKeyword* pFilterKeyword;
    WorkshopMenuNode* pParent;
    BSTArray<WorkshopMenuNode*, BSTArrayHeapAllocator> ChildA;
    BGSConstructibleObject* pRecipe;
    BGSConstructibleObject* pSourceFormListRecipe;
    TESForm* pForm;
    unsigned int uiUniqueID;
    unsigned short uiRow;
    unsigned short uiColumn;
    bool bSelected;
};
}

// RootNode (src: PDB 1.10.155), Workshop's static root of the menu tree: the shared map does not name it. The file that
// defines the object places it on a 16-byte boundary (the compiler's placement of a static object of 80 bytes), which
// its own destructor relies on; the declaration states that alignment.
extern __declspec(align(16)) Workshop::WorkshopMenuNode DAT_1458e0850;

// Workshop's dynamic atexit destructor for RootNode (src: PDB 1.10.155): it destroys the object.
void FUN_142b5ed40()
{
    DAT_1458e0850.~WorkshopMenuNode();
}
}   // namespace f4m_142b5ed40
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x142b5ef00
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_142b5ef00 {
// The destructor of a static object, written out as the function the compiler generates, because the checker binds only placeholders.
// The object is Workshop's RootNode, the root of the workshop menu's node tree.
// The shared header's own switch: it declares the array base's and the heap allocator's destructors, which the game's
// code calls.
#define BSTARRAY_SPECIAL_MEMBERS

// src: PDB 1.10.155 (class, member, method and parameter names, layouts)

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types; its destructor destroys the items and frees the
// block); DestructItems' instance has no map name of its own and is declared under its placeholder
template <class T, class BlockAllocator>
class BSTArray : public BlockAllocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (this->data)
        {
            FUN_140241c30(0, size);
            this->Deallocate();
            size = 0;
        }
    }

private:
    // BSTArray::DestructItems (src: PDB 1.10.155)
    void FUN_140241c30(unsigned int aiStartIndex, unsigned int aiCount);
};

// src: PDB 1.10.155 (ClearArray and its parameters)
template <class T, class BlockAllocator>
void ClearArray(BSTArray<T*, BlockAllocator>& arArray, bool abFreeMemory);

class BGSKeyword;
class BGSConstructibleObject;
class TESForm;

namespace Workshop
{
// src: PDB 1.10.155 (members, the destructor, Clear); a private stand-in until include/ has it
class WorkshopMenuNode
{
public:
    ~WorkshopMenuNode() { Clear(); }

    // Empties the node: its keyword, parent, recipe, place and selection, and its children, which are deleted.
    void Clear()
    {
        pFilterKeyword = 0;
        pParent = 0;
        pRecipe = 0;
        uiRow = 0;
        uiColumn = 0;
        bSelected = false;
        if (ChildA.size > 0)
            ClearArray(ChildA, true);
    }

    BGSKeyword* pFilterKeyword;
    WorkshopMenuNode* pParent;
    BSTArray<WorkshopMenuNode*, BSTArrayHeapAllocator> ChildA;
    BGSConstructibleObject* pRecipe;
    BGSConstructibleObject* pSourceFormListRecipe;
    TESForm* pForm;
    unsigned int uiUniqueID;
    unsigned short uiRow;
    unsigned short uiColumn;
    bool bSelected;
};
}

// RootNode (src: PDB 1.10.155), Workshop's static root of the menu tree: the shared map does not name it. The file that
// defines the object places it on a 16-byte boundary (the compiler's placement of a static object of 80 bytes), which
// its own destructor relies on; the declaration states that alignment.
extern __declspec(align(16)) Workshop::WorkshopMenuNode DAT_1458e08a0;

// Workshop's dynamic atexit destructor for RootNode (src: PDB 1.10.155): it destroys the object.
void FUN_142b5ef00()
{
    DAT_1458e08a0.~WorkshopMenuNode();
}
}   // namespace f4m_142b5ef00
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
