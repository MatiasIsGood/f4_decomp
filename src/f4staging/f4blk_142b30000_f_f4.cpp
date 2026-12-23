// src/f4staging/f4blk_142b30000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x142b3f0c0
namespace f4m_142b3f0c0 {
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
extern uint32_t DAT_146594f08;
extern BSFixedString DAT_146594f00;
extern void* DAT_146594ef8;
extern const void* DAT_1430355f0;
extern const void* DAT_143035630;
void FUN_142c03c50();
void FUN_142c03c40();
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

// Dynamic initializer for AutoRegisterMovementAgentCreator<MovementStateFollowPath>.
// src: PC_PDB_2019 0x142b3f0c0
int InitMovementStateFollowPathCreator_142b3f0c0() {
    {
        if ((DAT_146594f08 & 1) == 0) {
            DAT_146594f08 |= 1;
            new (&DAT_146594f00) BSFixedString("Path Following Movement State");
            atexit(FUN_142c03c50);
        }
        DAT_146594ef8 = const_cast<void*>(static_cast<const void*>(&DAT_1430355f0));
        void* creator = &DAT_146594ef8;
        BSTFactoryManager& mgr = FUN_140282470();
        InsertEntry(&mgr.table, DAT_146594f00, creator);
        DAT_146594ef8 = const_cast<void*>(static_cast<const void*>(&DAT_143035630));
        MovementAgent::RegisterSaveType(0, DAT_146594f00);
    }
    return atexit(FUN_142c03c40);
}
}   // namespace f4m_142b3f0c0

// @f4 0x142b3f280
namespace f4m_142b3f280 {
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
extern uint32_t DAT_146594f38;
extern BSFixedString DAT_146594f30;
extern void* DAT_146594f28;
extern const void* DAT_143035778;
extern const void* DAT_1430357b8;
void FUN_142c03cb0();
void FUN_142c03c60();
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

// Dynamic initializer for AutoRegisterMovementAgentCreator<MovementTweenerAgentTargetPosAndVel>.
// src: PC_PDB_2019 0x142b3f280
int InitMovementTweenerAgentTargetPosAndVelCreator_142b3f280() {
    {
        if ((DAT_146594f38 & 1) == 0) {
            DAT_146594f38 |= 1;
            new (&DAT_146594f30) BSFixedString("Target Pos and Vel");
            atexit(FUN_142c03cb0);
        }
        DAT_146594f28 = const_cast<void*>(static_cast<const void*>(&DAT_143035778));
        void* creator = &DAT_146594f28;
        BSTFactoryManager& mgr = FUN_140282470();
        InsertEntry(&mgr.table, DAT_146594f30, creator);
        DAT_146594f28 = const_cast<void*>(static_cast<const void*>(&DAT_1430357b8));
        MovementAgent::RegisterSaveType(20, DAT_146594f30);
    }
    return atexit(FUN_142c03c60);
}
}   // namespace f4m_142b3f280

// @f4 0x142b3f4c0
namespace f4m_142b3f4c0 {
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
extern uint32_t DAT_146594f68;
extern BSFixedString DAT_146594f60;
extern void* DAT_146594f58;
extern const void* DAT_143035920;
extern const void* DAT_143035960;
void FUN_142c03cd0();
void FUN_142c03cc0();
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

// Dynamic initializer for AutoRegisterMovementAgentCreator<MovementHandlerAgentStorePlannerOutput>.
// src: PC_PDB_2019 0x142b3f4c0
int InitMovementHandlerAgentStorePlannerOutputCreator_142b3f4c0() {
    {
        if ((DAT_146594f68 & 1) == 0) {
            DAT_146594f68 |= 1;
            new (&DAT_146594f60) BSFixedString("Store Planner Output");
            atexit(FUN_142c03cd0);
        }
        DAT_146594f58 = const_cast<void*>(static_cast<const void*>(&DAT_143035920));
        void* creator = &DAT_146594f58;
        BSTFactoryManager& mgr = FUN_140282470();
        InsertEntry(&mgr.table, DAT_146594f60, creator);
        DAT_146594f58 = const_cast<void*>(static_cast<const void*>(&DAT_143035960));
        MovementAgent::RegisterSaveType(21, DAT_146594f60);
    }
    return atexit(FUN_142c03cc0);
}
}   // namespace f4m_142b3f4c0

// @f4 0x142b3f6c0
namespace f4m_142b3f6c0 {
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
extern uint32_t DAT_146594fa0;
extern BSFixedString DAT_146594f98;
extern void* DAT_146594f88;
extern const void* DAT_143035aa8;
extern const void* DAT_143035ae8;
void FUN_142c03e70();
void FUN_142c03ce0();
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

// Dynamic initializer for AutoRegisterMovementAgentCreator<MovementHandlerAgentStandard>.
// src: PC_PDB_2019 0x142b3f6c0
int InitMovementHandlerAgentStandardCreator_142b3f6c0() {
    {
        if ((DAT_146594fa0 & 1) == 0) {
            DAT_146594fa0 |= 1;
            new (&DAT_146594f98) BSFixedString("Standard Handler Agent");
            atexit(FUN_142c03e70);
        }
        DAT_146594f88 = const_cast<void*>(static_cast<const void*>(&DAT_143035aa8));
        void* creator = &DAT_146594f88;
        BSTFactoryManager& mgr = FUN_140282470();
        InsertEntry(&mgr.table, DAT_146594f98, creator);
        DAT_146594f88 = const_cast<void*>(static_cast<const void*>(&DAT_143035ae8));
        MovementAgent::RegisterSaveType(22, DAT_146594f98);
    }
    return atexit(FUN_142c03ce0);
}
}   // namespace f4m_142b3f6c0

// @f4 0x142b3fdb0
namespace f4m_142b3fdb0 {
// The imported constructor of std::locale::id (msvcp110), declared out of line so the call goes through the import.
namespace std
{
    class locale
    {
    public:
        class id
        {
        public:
            __declspec(dllimport) id(unsigned __int64 aVal = 0);
            unsigned __int64 _Id;
        };
    };
}

// Dynamic initializer of a std::locale::id object (a facet's static id), constructed with value 0.
// Which facet's id it is cannot be read from the code. Name unknown.
extern std::locale::id DAT_145a73898;

void FUN_142b3fdb0()
{
    new (&DAT_145a73898) std::locale::id(0);
}
}   // namespace f4m_142b3fdb0
