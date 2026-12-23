// src/f4staging/f4blk_1425f0000_4_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <type_traits>
#include <stdint.h>
#include <thread>
#include <chrono>

// @f4 0x1425f4290
namespace f4m_1425f4290 {
// src: reasoned names from the identifier lookup and fallback.
struct EntryIdentifier
{
    std::aligned_storage<sizeof(uint32_t), 4>::type valueStorage;
    bool present;

    ~EntryIdentifier() { present = false; }

    bool operator==(uint32_t identifier) const
    {
        return present ? *reinterpret_cast<const uint32_t*>(&valueStorage) == identifier : false;
    }
};

struct EntryPayload;

struct LookupEntry
{
    std::aligned_storage<0x178, 8>::type metadata;
    std::aligned_storage<0xD418, 8>::type payload;

    EntryIdentifier FUN_1425f4790() const;
};

struct EntryCatalog
{
    std::aligned_storage<0x1A5A0, 8>::type catalogState;
    size_t entryCount;
    LookupEntry* entries;

    EntryPayload* FUN_1425f4290(uint32_t identifier);
};

void FUN_1425ee650(int level, const char* message);

extern void* DAT_1465a22c8;
extern int DAT_1438b09d4;
extern int DAT_1438b09d8;
extern const char DAT_14304cca0[];

// src: reasoned identifier lookup with first-entry fallback.
EntryPayload* EntryCatalog::FUN_1425f4290(uint32_t identifier)
{
    LookupEntry* entry = entries;
    LookupEntry* end = entry + entryCount;
    for (; entry != end; ++entry) {
        if (entry->FUN_1425f4790() == identifier) {
            return entry ? reinterpret_cast<EntryPayload*>(&entry->payload) : nullptr;
        }
    }

    if (DAT_1465a22c8 && DAT_1438b09d4 <= 5 && DAT_1438b09d8 >= 0)
        FUN_1425ee650(5, DAT_14304cca0);

    LookupEntry* fallback = entries;
    return fallback ? reinterpret_cast<EntryPayload*>(&fallback->payload) : nullptr;
}
}   // namespace f4m_1425f4290

// @f4 0x1425f4ae0
namespace f4m_1425f4ae0 {
struct WaitObj {
    uint8_t pad0[0xd448];
    int32_t sleepMs;
};

extern "C" bool FUN_142642890(WaitObj*);

extern "C" void FUN_1425f4ae0(WaitObj* self) {
    while (!FUN_142642890(self)) {
        std::this_thread::sleep_for(std::chrono::milliseconds(self->sleepMs));
    }
}
}   // namespace f4m_1425f4ae0
