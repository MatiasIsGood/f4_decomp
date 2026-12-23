// src/f4staging/f4blk_141000000_5_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <new>

// @f4 0x141005690
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_141005690 {
// src: PC_PDB_2019 0x141005690 (name, locals, class layouts of CombatCoverMap, CombatCoverEdge,
// CombatCoverReservation, BSTScatterTableBase and BSTScatterTableEntry)
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

namespace BSCRC32 {
    void GenerateCRC(uint32_t& result, uint32_t data, uint32_t seed);   // src: PC_PDB_2019 0x141b107a0
}

// src: PC_PDB_2019 (CombatCoverEdge, 0x58 bytes; only the key is read here)
class CombatCoverEdge {
public:
    uint8_t pad00[0x4c];
    uint32_t uiCoverKey;                  // +0x4c
    uint16_t usCoverEdgeIndexArray[2];    // +0x50
    uint8_t pad54[4];
};

class CombatCoverReservation {
public:
    bool ValidateCoverEdge();             // src: PC_PDB_2019 0x141004900

    CombatCoverEdge CoverEdge;
};

// src: PC_PDB_2019 BSTScatterTableEntry<unsigned int,CombatCoverReservation *,BSTScatterTableDefaultKVStorage>
struct CoverMapEntry {
    uint32_t Key;
    CombatCoverReservation* Value;
    CoverMapEntry* pNext;
};

// An entry before the end whose chain link is null is a free slot.
static bool IsEmptySlot(const CoverMapEntry* entry, const CoverMapEntry* end)
{
    return entry < end && !entry->pNext;
}

struct NoOpPreviousValueFunctor {};
struct CoverMapTable;

// BSTScatterTableKernel<...CombatCoverReservation *...>::SetAt<NoOpPreviousValueFunctor>  src: PC_PDB_2019 0x1410063d0
bool FUN_1410063d0(CoverMapTable* table, CoverMapEntry* entries, uint32_t hash, const uint32_t& key,
                   CombatCoverReservation* const& value, NoOpPreviousValueFunctor& functor);
// BSTScatterTableBase<...CombatCoverReservation *...>::Rehash  src: PC_PDB_2019 0x141007800
void FUN_141007800(CoverMapTable* table);

// src: PC_PDB_2019 BSTScatterTableBase<...CombatCoverReservation *...> (0x28 bytes)
struct CoverMapTable {
    static uint32_t CalculateHash(uint32_t key)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }

    void Insert(uint32_t key, CombatCoverReservation* value)
    {
        uint32_t hash = CalculateHash(key);
        NoOpPreviousValueFunctor functor;
        while (!FUN_1410063d0(this, pTable, hash, key, value, functor))
            FUN_141007800(this);
    }

    uint32_t pad00;
    uint32_t uiSize;                      // +0x04
    uint32_t uiFree;                      // +0x08
    uint32_t uiLastFree;                  // +0x0c
    CoverMapEntry* pTerminator;           // +0x10
    uint64_t pad18;
    CoverMapEntry* pTable;                // +0x20
};

// BSScrapArray<CombatCoverReservation *>
struct ReservationArray : BSScrapArrayAllocator, BSTArrayBase {
    ~ReservationArray()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
    CombatCoverReservation** begin()
    {
        CombatCoverReservation** first;
        if (!size)
            first = 0;
        else
            first = static_cast<CombatCoverReservation**>(data);
        return first;
    }
    CombatCoverReservation** end()
    {
        CombatCoverReservation** last;
        if (!size)
            last = 0;
        else
            last = static_cast<CombatCoverReservation**>(data) + size;
        return last;
    }
    void Add(CombatCoverReservation* const& item)
    {
        uint32_t index = AddUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), capacity,
                                          sizeof(CombatCoverReservation*));
        if (index != 0xffffffff)
            new (static_cast<CombatCoverReservation**>(data) + index) CombatCoverReservation*(item);
    }
};

// src: PC_PDB_2019 CombatCoverMap (0x40 bytes)
class CombatCoverMap {
public:
    void ValidateCoverEdges();

    void* pad00;                          // BSTSingletonSDM base
    void* pad08;                          // BSTHashMap head
    CoverMapTable CoverMap;               // +0x10
    void* Lock;                           // +0x38 BSReadWriteLock
};

void CombatCoverMap::ValidateCoverEdges()
{
    ReservationArray updatedReservationArray;
    CoverMapTable* coverMap = &CoverMap;

    // Walk the cover map; reservations whose edge changed are taken out and re-inserted under their new key below.
    CoverMapEntry* entry = 0;
    CoverMapEntry* tableEnd = 0;
    if (coverMap->pTable) {
        tableEnd = coverMap->pTable + coverMap->uiSize;
        entry = coverMap->pTable;
        while (IsEmptySlot(entry, tableEnd))
            ++entry;
    }

    while (entry != (coverMap->pTable ? coverMap->pTable + coverMap->uiSize : 0)) {
        CombatCoverReservation* reservation = 0;
        if (entry)
            reservation = entry->Value;
        if (reservation->ValidateCoverEdge()) {
            updatedReservationArray.Add(reservation);
            // Remove the entry at the walk position (the table's inline erase).
            if (entry) {
                CoverMapEntry* next = entry->pNext;
                if (next) {
                    CoverMapEntry* freed;
                    if (next == coverMap->pTerminator) {
                        // last in its chain: unlink it from the chain that starts at its home bucket
                        uint32_t hash;
                        BSCRC32::GenerateCRC(hash, entry->Key, 0);
                        CoverMapEntry* prev = &coverMap->pTable[hash & (coverMap->uiSize - 1)];
                        if (prev != entry) {
                            while (prev->pNext != entry)
                                prev = prev->pNext;
                            prev->pNext = coverMap->pTerminator;
                        }
                        freed = entry;
                        ++entry;
                    } else {
                        // pull the chain's next entry into this slot; stay here unless that entry was already visited
                        entry->Key = next->Key;
                        entry->Value = next->Value;
                        entry->pNext = next->pNext;
                        freed = next;
                        if (next < entry)
                            ++entry;
                    }
                    freed->pNext = 0;
                    ++coverMap->uiFree;
                }
                while (IsEmptySlot(entry, tableEnd))
                    ++entry;
            }
        } else {
            do {
                ++entry;
            } while (entry < tableEnd && !entry->pNext);
        }
    }

    // Re-insert under the current cover key, growing the table until the insert succeeds.
    for (CombatCoverReservation* reservation : updatedReservationArray)
        coverMap->Insert(reservation->CoverEdge.uiCoverKey, reservation);
}
}   // namespace f4m_141005690
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
