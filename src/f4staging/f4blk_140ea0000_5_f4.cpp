// src/f4staging/f4blk_140ea0000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"

// @f4 0x140ea53f0
namespace f4m_140ea53f0 {
// src: PC_PDB_2019 0x140ea53f0

extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* dest, size_t destsz, const void* src, size_t count);

namespace BSCRC32 {
    void GenerateCRC(uint32_t& a_crc, uint64_t a_val, uint32_t a_seed);
}

struct Entry_140ea53f0 {
    uint64_t key;
    uint64_t val;
    Entry_140ea53f0* next;
};

class Host_140ea53f0 {
public:
    void Remove_140ea53f0(uint64_t a_key);

    uint8_t m_unk00[0x630];
    BSSpinLock m_lock;
    uint8_t m_unk638[0x7fc - 0x638];
    uint32_t m_capacity;
    uint32_t m_freeCount;
    uint32_t m_unk804;
    Entry_140ea53f0* m_sentinel;
    uint64_t m_unk810;
    Entry_140ea53f0* m_entries;
};

void Host_140ea53f0::Remove_140ea53f0(uint64_t a_key) {
    BSAutoLock<BSSpinLock> guard(m_lock);
    uint32_t hash;
    BSCRC32::GenerateCRC(hash, a_key, 0);
    if (!m_entries) {
        return;
    }
    Entry_140ea53f0* entry = &m_entries[hash & (m_capacity - 1)];
    if (!entry->next) {
        return;
    }
    Entry_140ea53f0* prev = nullptr;
    do {
        if (entry->key == a_key) {
            Entry_140ea53f0* next = entry->next;
            if (next == m_sentinel) {
                if (prev) {
                    prev->next = m_sentinel;
                }
                entry->next = nullptr;
            } else {
                entry->next = nullptr;
                memcpy_s(entry, sizeof(Entry_140ea53f0), next, sizeof(Entry_140ea53f0));
                next->next = nullptr;
            }
            ++m_freeCount;
            break;
        }
        prev = entry;
        entry = entry->next;
    } while (entry != m_sentinel);
}
}   // namespace f4m_140ea53f0

// @f4 0x140ea54f0
namespace f4m_140ea54f0 {
class TESObjectREFR;
class Actor;
class BSPathingLockData;
namespace BSPathing { enum DOOR_LOCK_DISPOSITION { DLD_NONE = 0 }; }
class BSPathingLocation;
void FUN_1424891c0(BSPathingLocation*);
class BSPathingLocation {
public:
    char data[0x30];
    BSPathingLocation() {}
    ~BSPathingLocation() { FUN_1424891c0(this); }
};
class Pathing {
public:
    BSPathingLocation* FUN_140768620(BSPathingLocation* out, const TESObjectREFR* apRef);
    BSPathingLocation* FUN_140768570(BSPathingLocation* out, const Actor* apActor);
    float FUN_14076acd0(const BSPathingLocation* a, const BSPathingLocation* b, float f, BSPathingLockData* pLock, BSPathing::DOOR_LOCK_DISPOSITION e);
};
extern Pathing* DAT_1458cd038;
extern float DAT_142c48d68;
class Actor { public: char pad[0x10]; };
class PlayerCharacter : public Actor {
public:
    float GetTotalDistanceToTarget(TESObjectREFR* apTargetRef);
};
// src: PC_PDB_2019 0x140ea54f0
float PlayerCharacter::GetTotalDistanceToTarget(TESObjectREFR* apTargetRef)
{
    if (apTargetRef) {
        Pathing* pPathing = DAT_1458cd038;
        BSPathingLocation t, a;
        BSPathingLocation* pt = pPathing->FUN_140768620(&t, apTargetRef);
        float r = pPathing->FUN_14076acd0(pPathing->FUN_140768570(&a, this), pt, 0.0f, 0, BSPathing::DLD_NONE);
        return r;
    }
    return DAT_142c48d68;
}
}   // namespace f4m_140ea54f0
