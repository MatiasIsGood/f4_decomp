// src/f4staging/f4blk_142aa0000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x142aaf3f0
namespace f4m_142aaf3f0 {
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
extern uint32_t DAT_145ad3af8;
extern BSFixedString DAT_145ad3af0;
extern void* DAT_145ad3ac0;
extern const void* DAT_142d483e8;
extern const void* DAT_142d48428;
void FUN_142be54a0();
void FUN_142be5450();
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

// Dynamic initializer for AutoRegisterMovementAgentCreator<MovementHandlerAgentStairsHelper>.
// src: PC_PDB_2019 0x142aaf3f0
int InitMovementHandlerAgentStairsHelperCreator_142aaf3f0() {
    {
        if ((DAT_145ad3af8 & 1) == 0) {
            DAT_145ad3af8 |= 1;
            new (&DAT_145ad3af0) BSFixedString("Stairs Helper");
            atexit(FUN_142be54a0);
        }
        DAT_145ad3ac0 = const_cast<void*>(static_cast<const void*>(&DAT_142d483e8));
        void* creator = &DAT_145ad3ac0;
        BSTFactoryManager& mgr = FUN_140282470();
        InsertEntry(&mgr.table, DAT_145ad3af0, creator);
        DAT_145ad3ac0 = const_cast<void*>(static_cast<const void*>(&DAT_142d48428));
        MovementAgent::RegisterSaveType(135, DAT_145ad3af0);
    }
    return atexit(FUN_142be5450);
}
}   // namespace f4m_142aaf3f0

// @f4 0x142aaf700
namespace f4m_142aaf700 {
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
extern uint32_t DAT_145ad3b38;
extern BSFixedString DAT_145ad3b30;
extern void* DAT_145ad3b28;
extern const void* DAT_142d486b8;
extern const void* DAT_142d486f8;
void FUN_142be54d0();
void FUN_142be54c0();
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

// Dynamic initializer for AutoRegisterMovementAgentCreator<MovementPlannerAgentDirectControl>.
// src: PC_PDB_2019 0x142aaf700
int InitMovementPlannerAgentDirectControlCreator_142aaf700() {
    {
        if ((DAT_145ad3b38 & 1) == 0) {
            DAT_145ad3b38 |= 1;
            new (&DAT_145ad3b30) BSFixedString("Planner Direct Control");
            atexit(FUN_142be54d0);
        }
        DAT_145ad3b28 = const_cast<void*>(static_cast<const void*>(&DAT_142d486b8));
        void* creator = &DAT_145ad3b28;
        BSTFactoryManager& mgr = FUN_140282470();
        InsertEntry(&mgr.table, DAT_145ad3b30, creator);
        DAT_145ad3b28 = const_cast<void*>(static_cast<const void*>(&DAT_142d486f8));
        MovementAgent::RegisterSaveType(136, DAT_145ad3b30);
    }
    return atexit(FUN_142be54c0);
}
}   // namespace f4m_142aaf700

// @f4 0x142aaf970
namespace f4m_142aaf970 {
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
extern uint32_t DAT_145ad3b98;
extern BSFixedString DAT_145ad3b90;
extern void* DAT_145ad3b68;
extern const void* DAT_142d489e0;
extern const void* DAT_142d48a20;
void FUN_142be5710();
void FUN_142be5580();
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

// Dynamic initializer for AutoRegisterMovementAgentCreator<MovementPlannerAgentWarp>.
// src: PC_PDB_2019 0x142aaf970
int InitMovementPlannerAgentWarpCreator_142aaf970() {
    {
        if ((DAT_145ad3b98 & 1) == 0) {
            DAT_145ad3b98 |= 1;
            new (&DAT_145ad3b90) BSFixedString("FailSafe Warp");
            atexit(FUN_142be5710);
        }
        DAT_145ad3b68 = const_cast<void*>(static_cast<const void*>(&DAT_142d489e0));
        void* creator = &DAT_145ad3b68;
        BSTFactoryManager& mgr = FUN_140282470();
        InsertEntry(&mgr.table, DAT_145ad3b90, creator);
        DAT_145ad3b68 = const_cast<void*>(static_cast<const void*>(&DAT_142d48a20));
        MovementAgent::RegisterSaveType(139, DAT_145ad3b90);
    }
    return atexit(FUN_142be5580);
}
}   // namespace f4m_142aaf970

// @f4 0x142aafee0
namespace f4m_142aafee0 {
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
extern uint32_t DAT_145ad3bf8;
extern BSFixedString DAT_145ad3bf0;
extern void* DAT_145ad3bc8;
extern const void* DAT_142d48d58;
extern const void* DAT_142d48d98;
void FUN_142be57d0();
void FUN_142be57c0();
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

// Dynamic initializer for AutoRegisterMovementAgentCreator<MovementTweenerAgentNodeFollower>.
// src: PC_PDB_2019 0x142aafee0
int InitMovementTweenerAgentNodeFollowerCreator_142aafee0() {
    {
        if ((DAT_145ad3bf8 & 1) == 0) {
            DAT_145ad3bf8 |= 1;
            new (&DAT_145ad3bf0) BSFixedString("Node Follower");
            atexit(FUN_142be57d0);
        }
        DAT_145ad3bc8 = const_cast<void*>(static_cast<const void*>(&DAT_142d48d58));
        void* creator = &DAT_145ad3bc8;
        BSTFactoryManager& mgr = FUN_140282470();
        InsertEntry(&mgr.table, DAT_145ad3bf0, creator);
        DAT_145ad3bc8 = const_cast<void*>(static_cast<const void*>(&DAT_142d48d98));
        MovementAgent::RegisterSaveType(141, DAT_145ad3bf0);
    }
    return atexit(FUN_142be57c0);
}
}   // namespace f4m_142aafee0
