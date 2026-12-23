// src/f4staging/f4blk_140100000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x140101000
namespace f4m_140101000 {
struct TESObjectREFR;
struct NiAVObject;

// One element of a cell's reference array: an intrusive object pointer.
struct NiPointerTESObjectREFR {
    TESObjectREFR* m_pObject;
};

// The data pointer and element count of the reference array, using the shared array base types.
struct CellReferenceArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Subset of TESObjectCELL used by this function.  // src: PDB 1.10.155
struct TESObjectCELL {
    char padding0[112];
    CellReferenceArray ReferencesA;
    char padding1[192 - 112 - sizeof(CellReferenceArray)];
    BSSpinLock kSpinLock;
};
static_assert(offsetof(TESObjectCELL, kSpinLock) == 192, "TESObjectCELL kSpinLock offset");

// The child list of a 3D node.  // src: PDB 1.10.155
struct NiNode {
    char padding0[0x128];
    NiAVObject** m_kChildren;
    char padding1[2];
    uint16_t m_usSize;
};

// The virtual table of an NiAVObject: SetAppCulled occupies slot 45.  // src: PDB 1.10.155
struct NiAVObjectVTable {
    void* reserved[45];
    void (*SetAppCulled)(NiAVObject*, bool);
};

struct NiAVObject {
    NiAVObjectVTable* vtable;
};

// Visitor used while walking the cell's references.  // src: PDB 1.10.155
struct SetCullMarkersFunctor {
    bool bCull;
};

NiNode* FUN_1403b30f0(TESObjectCELL* cell);                            // TESObjectCELL::Get3D
void FUN_1403bfdd0(TESObjectCELL* cell, bool cull);                    // TESObjectCELL::CullNonMarkerNodeMarkers
uint32_t FUN_140108650(SetCullMarkersFunctor* func, NiPointerTESObjectREFR* ref); // SetCullMarkersFunctor::operator()

namespace {

void SetCullCellMarkers(TESObjectCELL* arCell, bool abCull) // src: PC_PDB_2019 0x140101000
{
    NiNode* node = FUN_1403b30f0(arCell);
    int index;
    uint32_t status = 1;
    if (node != nullptr && 1 < node->m_usSize)
    {
        NiAVObject* object = node->m_kChildren[1];
        if (object != nullptr)
            object->vtable->SetAppCulled(object, abCull);
    }
    FUN_1403bfdd0(arCell, abCull);

    SetCullMarkersFunctor func;
    func.bCull = abCull;

    BSAutoLock<BSSpinLock> lock(arCell->kSpinLock);

    index = static_cast<int>(arCell->ReferencesA.base.size) - 1;
    if (index >= 0)
    {
        do
        {
            if (status != 1)
                break;
            NiPointerTESObjectREFR* refs = reinterpret_cast<NiPointerTESObjectREFR*>(arCell->ReferencesA.allocator.data);
            status = FUN_140108650(&func, &refs[static_cast<uint32_t>(index)]);
        } while (--index >= 0);
    }
}

} // namespace
}   // namespace f4m_140101000
