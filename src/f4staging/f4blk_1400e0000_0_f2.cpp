// src/f4staging/f4blk_1400e0000_0_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x1400e0660
namespace f4m_1400e0660 {
class TESObjectCELL;
class TESObjectREFR;

template <unsigned int A, unsigned int B>
class BSUntypedPointerHandle {
public:
    uint32_t iPtr;
};

template <class T, class H>
class BSPointerHandle {
public:
    H handle;
};

class DoorTeleportData {
public:
    TESObjectCELL* pTransitionCell;                                             // 0x00
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hLinkedDoor;  // 0x08
    NiPoint3 position;                                                          // 0x0C
    NiPoint3 rotation;                                                          // 0x18
    unsigned char cFlags;                                                       // 0x24

    bool Compare(DoorTeleportData* apCompare);
};

// src: PC_PDB_2019 0x1400e0660
bool DoorTeleportData::Compare(DoorTeleportData* apCompare)
{
    if (hLinkedDoor.handle.iPtr != apCompare->hLinkedDoor.handle.iPtr
        || pTransitionCell != apCompare->pTransitionCell
        || position.x != apCompare->position.x
        || position.y != apCompare->position.y
        || position.z != apCompare->position.z
        || rotation.x != apCompare->rotation.x
        || rotation.y != apCompare->rotation.y
        || rotation.z != apCompare->rotation.z)
        return true;

    if (cFlags != apCompare->cFlags)
        return true;

    return false;
}
}   // namespace f4m_1400e0660
