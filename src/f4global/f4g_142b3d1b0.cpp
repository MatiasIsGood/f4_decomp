#include "f4_common.h"
#include <new>

class BSFixedString {
public:
    const char* data;
    BSFixedString(const char* str);
};

namespace BSCRC32 {
void GenerateCRC(uint32_t& outCrc, uint64_t value, uint32_t seed);
}

class MovementAgent {
public:
    static void RegisterSaveType(uint8_t saveType, const BSFixedString& name);
};

struct NoOpPreviousValueFunctor {
    uint8_t dummy;
};

struct BSTScatterTable {
    uint8_t pad[0x618];
    void* entries;
};

struct BSTFactoryManager {
    uint64_t pad;
    BSTScatterTable table;
};

extern "C" {
extern uint32_t DAT_146594cf0;
extern BSFixedString DAT_146594ce8;
extern void* DAT_146594cd8;
extern const void* DAT_143033f30;
extern const void* DAT_143033f70;
void FUN_142c03620();
void FUN_142c03450();
int atexit(void (*func)(void));
BSTFactoryManager& FUN_140282470();
bool FUN_1402816e0(BSTScatterTable* table, void* entries, uint32_t hash, const BSFixedString& key, void* const& value, NoOpPreviousValueFunctor& functor);
void FUN_140282630(BSTScatterTable* table);
}

static inline uint32_t HashFixedString(const BSFixedString& str) {
    uint32_t crc;
    BSCRC32::GenerateCRC(crc, reinterpret_cast<uint64_t>(str.data), 0);
    return crc;
}

static inline void InsertEntry(BSTScatterTable* table, const BSFixedString& key, void* const& value) {
    uint32_t hash = HashFixedString(key);
    NoOpPreviousValueFunctor functor;
    while (!FUN_1402816e0(table, table->entries, hash, key, value, functor)) {
        FUN_140282630(table);
    }
}

// Dynamic initializer for AutoRegisterMovementAgentCreator<MovementAgentPathFollowerFlight>.
// src: PC_PDB_2019 0x142b3d1b0
int InitMovementAgentPathFollowerFlightCreator_142b3d1b0() {
    {
        if ((DAT_146594cf0 & 1) == 0) {
            DAT_146594cf0 |= 1;
            new (&DAT_146594ce8) BSFixedString("Path Follower Flight");
            atexit(FUN_142c03620);
        }
        DAT_146594cd8 = const_cast<void*>(static_cast<const void*>(&DAT_143033f30));
        void* creator = &DAT_146594cd8;
        BSTFactoryManager& mgr = FUN_140282470();
        InsertEntry(&mgr.table, DAT_146594ce8, creator);
        DAT_146594cd8 = const_cast<void*>(static_cast<const void*>(&DAT_143033f70));
        MovementAgent::RegisterSaveType(12, DAT_146594ce8);
    }
    return atexit(FUN_142c03450);
}
