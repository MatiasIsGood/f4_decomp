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

class MovementArbiter {
public:
    static void RegisterSaveType(uint8_t saveType, const BSFixedString& name);
};

struct NoOpPreviousValueFunctor {
    uint8_t dummy;
};

struct BSTScatterTable {
    uint8_t pad[0x318];
    void* entries;
};

struct BSTFactoryManager {
    uint64_t pad;
    BSTScatterTable table;
};

extern "C" {
extern uint32_t DAT_146594c70;
extern BSFixedString DAT_146594c68;
extern void* DAT_146594c58;
extern const void* DAT_143033898;
extern const void* DAT_1430338d8;
void FUN_142c03410();
void FUN_142c032f0();
int atexit(void (*func)(void));
BSTFactoryManager& FUN_140f2f950();
bool FUN_1424e86e0(BSTScatterTable* table, void* entries, uint32_t hash, const BSFixedString& key, void* const& value, NoOpPreviousValueFunctor& functor);
void FUN_1424e95b0(BSTScatterTable* table);
}

static inline uint32_t HashFixedString(const BSFixedString& str) {
    uint32_t crc;
    BSCRC32::GenerateCRC(crc, reinterpret_cast<uint64_t>(str.data), 0);
    return crc;
}

static inline void InsertEntry(BSTScatterTable* table, const BSFixedString& key, void* const& value) {
    uint32_t hash = HashFixedString(key);
    NoOpPreviousValueFunctor functor;
    while (!FUN_1424e86e0(table, table->entries, hash, key, value, functor)) {
        FUN_1424e95b0(table);
    }
}

// Dynamic initializer for AutoRegisterMovementArbiterCreator<MovementPlannerArbiter>.
// src: PC_PDB_2019 0x142b3cc10
int InitMovementPlannerArbiterCreator_142b3cc10() {
    {
        if ((DAT_146594c70 & 1) == 0) {
            DAT_146594c70 |= 1;
            new (&DAT_146594c68) BSFixedString("Planner Arbiter");
            atexit(FUN_142c03410);
        }
        DAT_146594c58 = const_cast<void*>(static_cast<const void*>(&DAT_143033898));
        void* creator = &DAT_146594c58;
        BSTFactoryManager& mgr = FUN_140f2f950();
        InsertEntry(&mgr.table, DAT_146594c68, creator);
        DAT_146594c58 = const_cast<void*>(static_cast<const void*>(&DAT_1430338d8));
        MovementArbiter::RegisterSaveType(2, DAT_146594c68);
    }
    return atexit(FUN_142c032f0);
}
