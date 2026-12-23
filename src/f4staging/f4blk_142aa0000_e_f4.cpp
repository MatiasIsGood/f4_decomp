// src/f4staging/f4blk_142aa0000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x142aaed20
namespace f4m_142aaed20 {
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
extern uint32_t DAT_145ad3a38;
extern BSFixedString DAT_145ad3a30;
extern void* DAT_145ad3a00;
extern const void* DAT_142d47e28;
extern const void* DAT_142d47e68;
void FUN_142be5240();
void FUN_142be5230();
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

// Dynamic initializer for AutoRegisterMovementAgentCreator<MovementHandlerAgentPlayerControlsActionTrigger>.
// src: PC_PDB_2019 0x142aaed20
int InitMovementHandlerAgentPlayerControlsActionTriggerCreator_142aaed20() {
    {
        if ((DAT_145ad3a38 & 1) == 0) {
            DAT_145ad3a38 |= 1;
            new (&DAT_145ad3a30) BSFixedString("Player Controls Actions Trigger");
            atexit(FUN_142be5240);
        }
        DAT_145ad3a00 = const_cast<void*>(static_cast<const void*>(&DAT_142d47e28));
        void* creator = &DAT_145ad3a00;
        BSTFactoryManager& mgr = FUN_140282470();
        InsertEntry(&mgr.table, DAT_145ad3a30, creator);
        DAT_145ad3a00 = const_cast<void*>(static_cast<const void*>(&DAT_142d47e68));
        MovementAgent::RegisterSaveType(133, DAT_145ad3a30);
    }
    return atexit(FUN_142be5230);
}
}   // namespace f4m_142aaed20

// @f4 0x142aaefe0
namespace f4m_142aaefe0 {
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
extern uint32_t DAT_145ad3a98;
extern BSFixedString DAT_145ad3a90;
extern void* DAT_145ad3a60;
extern const void* DAT_142d48170;
extern const void* DAT_142d481b0;
void FUN_142be53b0();
void FUN_142be52e0();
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

// Dynamic initializer for AutoRegisterMovementAgentCreator<MovementHandlerAgentSprintActionTrigger>.
// src: PC_PDB_2019 0x142aaefe0
int InitMovementHandlerAgentSprintActionTriggerCreator_142aaefe0() {
    {
        if ((DAT_145ad3a98 & 1) == 0) {
            DAT_145ad3a98 |= 1;
            new (&DAT_145ad3a90) BSFixedString("Sprint Action Trigger");
            atexit(FUN_142be53b0);
        }
        DAT_145ad3a60 = const_cast<void*>(static_cast<const void*>(&DAT_142d48170));
        void* creator = &DAT_145ad3a60;
        BSTFactoryManager& mgr = FUN_140282470();
        InsertEntry(&mgr.table, DAT_145ad3a90, creator);
        DAT_145ad3a60 = const_cast<void*>(static_cast<const void*>(&DAT_142d481b0));
        MovementAgent::RegisterSaveType(134, DAT_145ad3a90);
    }
    return atexit(FUN_142be52e0);
}
}   // namespace f4m_142aaefe0
