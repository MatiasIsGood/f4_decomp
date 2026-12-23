// src/f4staging/f4blk_141950000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14195f7d0
namespace f4m_14195f7d0 {
// hkcdTreeQueriesStacks::Dynamic<64, SlotPair<...> >::Dynamic(int), 133 bytes.
// src: PDB 1.10.155

extern unsigned long DAT_145b02960;   // hkMemoryRouter's thread-local slot

// A query slot: the pair of tree pointers the stack hands out (16 bytes).
struct hkcdTreeQueriesSlotPair
{
    void* m_treeA;
    void* m_treeB;
};

// The dynamic stack object: an hkArray-shaped header, the current slot and the slot count.
struct hkcdTreeQueriesDynamicStack
{
    hkcdTreeQueriesSlotPair* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkcdTreeQueriesSlotPair* m_cur;
    int m_capacity;
};

void* FUN_14195f7d0(hkcdTreeQueriesDynamicStack* self, int numSlots)
{
    int capacity = numSlots > 64 ? numSlots : 64;

    hkcdTreeQueriesSlotPair* slots = 0;
    self->m_data = slots;
    self->m_size = 0;
    self->m_capacityAndFlags = hkArrayBase<hkcdTreeQueriesSlotPair>::DONT_DEALLOCATE_FLAG;
    self->m_capacity = capacity;

    if (capacity != 0)
    {
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960));
        int numBytes = (capacity * static_cast<int>(sizeof(hkcdTreeQueriesSlotPair)) + 127) & ~127;
        slots = static_cast<hkcdTreeQueriesSlotPair*>(router->stack().fastBlockAlloc(numBytes));
    }

    self->m_data = slots;
    self->m_cur = slots;
    self->m_capacityAndFlags = capacity | hkArrayBase<hkcdTreeQueriesSlotPair>::DONT_DEALLOCATE_FLAG;
    return self;
}
}   // namespace f4m_14195f7d0
