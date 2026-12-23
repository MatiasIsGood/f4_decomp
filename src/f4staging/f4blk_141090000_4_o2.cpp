// src/f4staging/f4blk_141090000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x141094960
namespace f4m_141094960 {
struct KeyedEntry {
    uint64_t unk00;
    uint64_t unk08;
    void* key;
};

struct KeyedArray {
    KeyedEntry* data;
    uint64_t unk08;
    uint32_t size;
};

void FUN_141096d70(KeyedArray* array, uint32_t index);

struct KeyedList {
    uint64_t unk00;
    KeyedArray entries;
};

// Removes the entry for key; true when the list is then empty.
bool FUN_141094960(KeyedList* list, void* key) {
    for (uint32_t i = 0; i < list->entries.size; ++i) {
        if (list->entries.data[i].key == key) {
            FUN_141096d70(&list->entries, i);
            break;
        }
    }
    return list->entries.size == 0;
}
}   // namespace f4m_141094960

// @f4 0x141094be0
namespace f4m_141094be0 {
struct CombatTargetLocationAngle  // src: PDB 1.10.155
{
    unsigned int fAngle;
    unsigned int fWidth;
    unsigned int fStart;
    unsigned int fEnd;
};

struct CombatTargetLocation  // src: PDB 1.10.155
{
    unsigned char pad[0x10];
    unsigned int uiTargetID;
};

struct CombatTargetArc : CombatTargetLocationAngle  // src: PDB 1.10.155
{
    CombatTargetLocation* pTargetLocation;
};

struct CombatTargetArcArray  // src: PDB 1.10.155 (BSTArray<CombatTargetArc,BSTArrayHeapAllocator>)
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct CombatTargetReservation  // src: PDB 1.10.155
{
    unsigned int uiTargetID;
    CombatTargetArcArray ArcArray;
};

// Returns the angle reserved for the given actor, if any.  // src: PDB 1.10.155
char FUN_141094be0(CombatTargetReservation* self, unsigned int* ahActor, CombatTargetLocationAngle& arAngle)
{
    unsigned int iSize = self->ArcArray.base.size;
    for (unsigned int i = 0; i < iSize; ++i)
    {
        CombatTargetArc* pArc = (CombatTargetArc*)self->ArcArray.allocator.data + i;
        CombatTargetLocation* pTarget = pArc->pTargetLocation;
        if (pTarget != nullptr && pTarget->uiTargetID == *ahActor)
        {
            CombatTargetLocationAngle angle = *pArc;
            arAngle = angle;
            return true;
        }
    }
    return false;
}
}   // namespace f4m_141094be0

// @f4 0x141094ee0
namespace f4m_141094ee0 {
class Actor;

template <uint32_t Bits, uint32_t Offset>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : handle(other.handle) {}
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {};

class CombatTargetLocation {
public:
    uint8_t pad0[0x10];
    uint32_t hOwner;
    int32_t uiTargetID;
    uint8_t pad18[0x20];
};

struct CombatTargetArc {
    uint8_t pad0[0x10];
    CombatTargetLocation* location;

    bool IsReservedBy(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor) const {
        return location && location->hOwner == ahActor.handle;
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};

class CombatTargetReservation {
public:
    uint32_t uiTargetID;
    int32_t pad04;
    BSTArray<CombatTargetArc, BSTArrayHeapAllocator> ArcArray;

    CombatTargetLocation* GetReservedTargetLocation(
        BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor) const;
};

// src: PC_PDB_2019 0x141094ee0
CombatTargetLocation* CombatTargetReservation::GetReservedTargetLocation(
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahActor) const {
    uint32_t foundIndex;
    foundIndex = 0xFFFFFFFFu;
    for (unsigned int i = 0; i < ArcArray.size && 0xFFFFFFFFu == foundIndex; ++i) {
        CombatTargetArc* arcs = static_cast<CombatTargetArc*>(ArcArray.data);
        if (arcs[i].IsReservedBy(ahActor)) {
            foundIndex = i;
        }
    }
    return foundIndex < 0xFFFFFFFFu ? static_cast<CombatTargetArc*>(ArcArray.data)[foundIndex].location : nullptr;
}
}   // namespace f4m_141094ee0
