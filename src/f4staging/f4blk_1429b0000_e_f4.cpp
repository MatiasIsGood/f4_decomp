// src/f4staging/f4blk_1429b0000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1429be800
namespace f4m_1429be800 {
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
extern uint32_t DAT_1458e1488;
extern BSFixedString DAT_1458e1480;
extern void* DAT_1458e1478;
extern const void* DAT_142c69088;
extern const void* DAT_142c690c8;
void FUN_142b61800();
void FUN_142b617e0();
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

// Dynamic initializer for AutoRegisterMovementAgentCreator<MovementHandlerAgentAnimationDriven>.
// src: PC_PDB_2019 0x1429be800
int InitMovementHandlerAgentAnimationDrivenCreator_1429be800() {
    {
        if ((DAT_1458e1488 & 1) == 0) {
            DAT_1458e1488 |= 1;
            new (&DAT_1458e1480) BSFixedString("Animation Driven Handler Agent");
            atexit(FUN_142b61800);
        }
        DAT_1458e1478 = const_cast<void*>(static_cast<const void*>(&DAT_142c69088));
        void* creator = &DAT_1458e1478;
        BSTFactoryManager& mgr = FUN_140282470();
        InsertEntry(&mgr.table, DAT_1458e1480, creator);
        DAT_1458e1478 = const_cast<void*>(static_cast<const void*>(&DAT_142c690c8));
        MovementAgent::RegisterSaveType(130, DAT_1458e1480);
    }
    return atexit(FUN_142b617e0);
}
}   // namespace f4m_1429be800

// @f4 0x1429bea20
namespace f4m_1429bea20 {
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
extern uint32_t DAT_1458e1af0;
extern BSFixedString DAT_1458e1ae8;
extern void* DAT_1458e1ae0;
extern const void* DAT_142c691d8;
extern const void* DAT_142c69218;
void FUN_142b618a0();
void FUN_142b61890();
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

// Dynamic initializer for AutoRegisterMovementAgentCreator<MovementHandlerAgentGraphDrivenAnimationDriven>.
// src: PC_PDB_2019 0x1429bea20
int InitMovementHandlerAgentGraphDrivenAnimationDrivenCreator_1429bea20() {
    {
        if ((DAT_1458e1af0 & 1) == 0) {
            DAT_1458e1af0 |= 1;
            new (&DAT_1458e1ae8) BSFixedString("Graph Driven Animation Driven Handler Agent");
            atexit(FUN_142b618a0);
        }
        DAT_1458e1ae0 = const_cast<void*>(static_cast<const void*>(&DAT_142c691d8));
        void* creator = &DAT_1458e1ae0;
        BSTFactoryManager& mgr = FUN_140282470();
        InsertEntry(&mgr.table, DAT_1458e1ae8, creator);
        DAT_1458e1ae0 = const_cast<void*>(static_cast<const void*>(&DAT_142c69218));
        MovementAgent::RegisterSaveType(131, DAT_1458e1ae8);
    }
    return atexit(FUN_142b61890);
}
}   // namespace f4m_1429bea20

// @f4 0x1429bed50
namespace f4m_1429bed50 {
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
extern uint32_t DAT_1458e1b38;
extern BSFixedString DAT_1458e1b30;
extern void* DAT_1458e1b28;
extern const void* DAT_142c695d8;
extern const void* DAT_142c69618;
void FUN_142b61af0();
void FUN_142b61960();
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

// Dynamic initializer for AutoRegisterMovementAgentCreator<MovementHandlerAgentPlayerControls>.
// src: PC_PDB_2019 0x1429bed50
int InitMovementHandlerAgentPlayerControlsCreator_1429bed50() {
    {
        if ((DAT_1458e1b38 & 1) == 0) {
            DAT_1458e1b38 |= 1;
            new (&DAT_1458e1b30) BSFixedString("Player Controls");
            atexit(FUN_142b61af0);
        }
        DAT_1458e1b28 = const_cast<void*>(static_cast<const void*>(&DAT_142c695d8));
        void* creator = &DAT_1458e1b28;
        BSTFactoryManager& mgr = FUN_140282470();
        InsertEntry(&mgr.table, DAT_1458e1b30, creator);
        DAT_1458e1b28 = const_cast<void*>(static_cast<const void*>(&DAT_142c69618));
        MovementAgent::RegisterSaveType(128, DAT_1458e1b30);
    }
    return atexit(FUN_142b61960);
}
}   // namespace f4m_1429bed50
