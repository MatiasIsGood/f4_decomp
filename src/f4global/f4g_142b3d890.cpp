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
extern uint32_t DAT_146594d58;
extern BSFixedString DAT_146594d50;
extern void* DAT_146594d40;
extern const void* DAT_1430344b8;
extern const void* DAT_1430344f8;
void FUN_142c03660();
void FUN_142c03670();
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

// Dynamic initializer for AutoRegisterMovementAgentCreator<MovementAgentActorAvoider>.
// src: PC_PDB_2019 0x142b3d890
int InitMovementAgentActorAvoiderCreator_142b3d890() {
    {
        if ((DAT_146594d58 & 1) == 0) {
            DAT_146594d58 |= 1;
            new (&DAT_146594d50) BSFixedString("Actor Avoider");
            atexit(FUN_142c03660);
        }
        DAT_146594d40 = const_cast<void*>(static_cast<const void*>(&DAT_1430344b8));
        void* creator = &DAT_146594d40;
        BSTFactoryManager& mgr = FUN_140282470();
        InsertEntry(&mgr.table, DAT_146594d50, creator);
        DAT_146594d40 = const_cast<void*>(static_cast<const void*>(&DAT_1430344f8));
        MovementAgent::RegisterSaveType(11, DAT_146594d50);
    }
    return atexit(FUN_142c03670);
}
