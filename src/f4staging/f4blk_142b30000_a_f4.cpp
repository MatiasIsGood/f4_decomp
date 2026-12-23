// src/f4staging/f4blk_142b30000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "Setting.h"

// @f4 0x142b3a100
namespace f4m_142b3a100 {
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
extern uint32_t DAT_146594760;
extern BSFixedString DAT_146594758;
extern void* DAT_146594750;
extern const void* DAT_14302f7e0;
extern const void* DAT_14302f820;
void FUN_142c02630();
void FUN_142c025d0();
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

// Dynamic initializer for AutoRegisterMovementArbiterCreator<MovementTweenerArbiter>.
// src: PC_PDB_2019 0x142b3a100
int InitMovementTweenerArbiterCreator_142b3a100() {
    {
        if ((DAT_146594760 & 1) == 0) {
            DAT_146594760 |= 1;
            new (&DAT_146594758) BSFixedString("Tweener Arbiter");
            atexit(FUN_142c02630);
        }
        DAT_146594750 = const_cast<void*>(static_cast<const void*>(&DAT_14302f7e0));
        void* creator = &DAT_146594750;
        BSTFactoryManager& mgr = FUN_140f2f950();
        InsertEntry(&mgr.table, DAT_146594758, creator);
        DAT_146594750 = const_cast<void*>(static_cast<const void*>(&DAT_14302f820));
        MovementArbiter::RegisterSaveType(4, DAT_146594758);
    }
    return atexit(FUN_142c025d0);
}
}   // namespace f4m_142b3a100

// @f4 0x142b3a380
namespace f4m_142b3a380 {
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
extern uint32_t DAT_1465947b0;
extern BSFixedString DAT_1465947a8;
extern void* DAT_146594790;
extern const void* DAT_14302f9b8;
extern const void* DAT_14302f9f8;
void FUN_142c026b0();
void FUN_142c02660();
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

// Dynamic initializer for AutoRegisterMovementAgentCreator<MovementTweenerAgentFixedDelta>.
// src: PC_PDB_2019 0x142b3a380
int InitMovementTweenerAgentFixedDeltaCreator_142b3a380() {
    {
        if ((DAT_1465947b0 & 1) == 0) {
            DAT_1465947b0 |= 1;
            new (&DAT_1465947a8) BSFixedString("Fixed Delta");
            atexit(FUN_142c026b0);
        }
        DAT_146594790 = const_cast<void*>(static_cast<const void*>(&DAT_14302f9b8));
        void* creator = &DAT_146594790;
        BSTFactoryManager& mgr = FUN_140282470();
        InsertEntry(&mgr.table, DAT_1465947a8, creator);
        DAT_146594790 = const_cast<void*>(static_cast<const void*>(&DAT_14302f9f8));
        MovementAgent::RegisterSaveType(19, DAT_1465947a8);
    }
    return atexit(FUN_142c02660);
}
}   // namespace f4m_142b3a380

// @f4 0x142b3a6f0
namespace f4m_142b3a6f0 {
// src: PC_PDB_2019 0x142b3a6f0: bWarnIfHighLevelSearchFailsS. One definition, two functions: its dynamic initializer 0x142b3a6f0 and its atexit
// destructor 0x142c026c0.
SettingT<INISettingCollection> bWarnIfHighLevelSearchFailsS("bWarnIfHighLevelSearchFails:Pathfinding", false);
}   // namespace f4m_142b3a6f0

// @f4 0x142b3a8f0
namespace f4m_142b3a8f0 {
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
extern uint32_t DAT_146594858;
extern BSFixedString DAT_146594850;
extern void* DAT_146594848;
extern const void* DAT_143030200;
extern const void* DAT_143030240;
void FUN_142c02790();
void FUN_142c02770();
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

// Dynamic initializer for AutoRegisterMovementArbiterCreator<MovementPathManagerArbiter>.
// src: PC_PDB_2019 0x142b3a8f0
int InitMovementPathManagerArbiterCreator_142b3a8f0() {
    {
        if ((DAT_146594858 & 1) == 0) {
            DAT_146594858 |= 1;
            new (&DAT_146594850) BSFixedString("Path Manager Arbiter");
            atexit(FUN_142c02790);
        }
        DAT_146594848 = const_cast<void*>(static_cast<const void*>(&DAT_143030200));
        void* creator = &DAT_146594848;
        BSTFactoryManager& mgr = FUN_140f2f950();
        InsertEntry(&mgr.table, DAT_146594850, creator);
        DAT_146594848 = const_cast<void*>(static_cast<const void*>(&DAT_143030240));
        MovementArbiter::RegisterSaveType(1, DAT_146594850);
    }
    return atexit(FUN_142c02770);
}
}   // namespace f4m_142b3a8f0

// @f4 0x142b3ab10
namespace f4m_142b3ab10 {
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
extern uint32_t DAT_1465948a8;
extern BSFixedString DAT_1465948a0;
extern void* DAT_146594898;
extern const void* DAT_143030408;
extern const void* DAT_143030448;
void FUN_142c02810();
void FUN_142c027c0();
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

// Dynamic initializer for AutoRegisterMovementAgentCreator<MovementAgentActorState>.
// src: PC_PDB_2019 0x142b3ab10
int InitMovementAgentActorStateCreator_142b3ab10() {
    {
        if ((DAT_1465948a8 & 1) == 0) {
            DAT_1465948a8 |= 1;
            new (&DAT_1465948a0) BSFixedString("Actor State");
            atexit(FUN_142c02810);
        }
        DAT_146594898 = const_cast<void*>(static_cast<const void*>(&DAT_143030408));
        void* creator = &DAT_146594898;
        BSTFactoryManager& mgr = FUN_140282470();
        InsertEntry(&mgr.table, DAT_1465948a0, creator);
        DAT_146594898 = const_cast<void*>(static_cast<const void*>(&DAT_143030448));
        MovementAgent::RegisterSaveType(10, DAT_1465948a0);
    }
    return atexit(FUN_142c027c0);
}
}   // namespace f4m_142b3ab10

// @f4 0x142b3ae40
namespace f4m_142b3ae40 {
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
extern uint32_t DAT_1465948f8;
extern BSFixedString DAT_1465948f0;
extern void* DAT_1465948e8;
extern const void* DAT_143030c40;
extern const void* DAT_143030c80;
void FUN_142c02a50();
void FUN_142c02840();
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

// Dynamic initializer for AutoRegisterMovementAgentCreator<MovementAgentPathFollowerStandard>.
// src: PC_PDB_2019 0x142b3ae40
int InitMovementAgentPathFollowerStandardCreator_142b3ae40() {
    {
        if ((DAT_1465948f8 & 1) == 0) {
            DAT_1465948f8 |= 1;
            new (&DAT_1465948f0) BSFixedString("Path Follower");
            atexit(FUN_142c02a50);
        }
        DAT_1465948e8 = const_cast<void*>(static_cast<const void*>(&DAT_143030c40));
        void* creator = &DAT_1465948e8;
        BSTFactoryManager& mgr = FUN_140282470();
        InsertEntry(&mgr.table, DAT_1465948f0, creator);
        DAT_1465948e8 = const_cast<void*>(static_cast<const void*>(&DAT_143030c80));
        MovementAgent::RegisterSaveType(13, DAT_1465948f0);
    }
    return atexit(FUN_142c02840);
}
}   // namespace f4m_142b3ae40
