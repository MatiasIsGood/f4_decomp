// src/f4staging/f4blk_140ce0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"

// @f4 0x140ce3500
namespace f4m_140ce3500 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) target->Unlock();
    }
    BSSpinLock* target;
};

struct Entry140ce3500 {
    uint32_t key;
    uint32_t val;
    Entry140ce3500* next;
};

struct Self140ce3500 {
    uint8_t unk0[0x0c];
    uint32_t capacity;
    uint64_t unk10;
    Entry140ce3500* sentinel;
    uint64_t unk20;
    Entry140ce3500* entries;
    uint8_t unk30[0x90 - 0x30];
    BSSpinLock lock;
};

extern void FUN_141b107a0(uint32_t* out, uint32_t key, uint32_t seed);

bool FUN_140ce3500(Self140ce3500* self, uint32_t key) {
    LockGuard guard(&self->lock);
    uint32_t h;
    FUN_141b107a0(&h, key, 0);
    Entry140ce3500* found = 0;
    if (self->entries) {
        Entry140ce3500* e = &self->entries[h & (self->capacity - 1)];
        if (e && e->next) {
            do {
                if (e->key == key) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != self->sentinel);
        }
    }
    return found != 0;
}
}   // namespace f4m_140ce3500

// @f4 0x140ce3bc0
namespace f4m_140ce3bc0 {
// src: PC_PDB_2019 0x140ce3bc0

extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* dest, size_t destsz, const void* src, size_t count);

namespace BSCRC32 {
    void GenerateCRC(uint32_t& a_crc, uint32_t a_val, uint32_t a_seed);
}

struct Entry_140ce3bc0 {
    uint32_t key;
    uint32_t pad;
    Entry_140ce3bc0* next;
};

class Host_140ce3bc0 {
public:
    bool Remove_140ce3bc0(uint32_t a_key);

    uint8_t m_unk00[0x0c];
    uint32_t m_capacity;
    uint32_t m_freeCount;
    uint32_t m_unk14;
    Entry_140ce3bc0* m_sentinel;
    uint64_t m_unk20;
    Entry_140ce3bc0* m_entries;
    uint8_t m_unk30[0x90 - 0x30];
    BSSpinLock m_lock;
};

bool Host_140ce3bc0::Remove_140ce3bc0(uint32_t a_key) {
    BSAutoLock<BSSpinLock> guard(m_lock);
    uint32_t hash;
    BSCRC32::GenerateCRC(hash, a_key, 0);
    bool removed = false;
    if (m_entries) {
        Entry_140ce3bc0* entry = &m_entries[hash & (m_capacity - 1)];
        if (entry->next) {
            Entry_140ce3bc0* prev = nullptr;
            do {
                if (entry->key == a_key) {
                    Entry_140ce3bc0* next = entry->next;
                    removed = true;
                    if (next == m_sentinel) {
                        if (prev) {
                            prev->next = m_sentinel;
                        }
                        entry->next = nullptr;
                    } else {
                        entry->next = nullptr;
                        memcpy_s(entry, sizeof(Entry_140ce3bc0), next, sizeof(Entry_140ce3bc0));
                        next->next = nullptr;
                    }
                    ++m_freeCount;
                    break;
                }
                prev = entry;
                entry = entry->next;
            } while (entry != m_sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_140ce3bc0
