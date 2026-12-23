// src/f4staging/f4blk_142b30000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "Setting.h"

// @f4 0x142b3e200
namespace f4m_142b3e200 {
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
extern uint32_t DAT_146594dc0;
extern BSFixedString DAT_146594db8;
extern void* DAT_146594db0;
extern const void* DAT_1430347f8;
extern const void* DAT_143034838;
void FUN_142c039f0();
void FUN_142c039e0();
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

// Dynamic initializer for AutoRegisterMovementAgentCreator<MovementHandlerAgentSpeedPassThrough>.
// src: PC_PDB_2019 0x142b3e200
int InitMovementHandlerAgentSpeedPassThroughCreator_142b3e200() {
    {
        if ((DAT_146594dc0 & 1) == 0) {
            DAT_146594dc0 |= 1;
            new (&DAT_146594db8) BSFixedString("Speed Pass Through");
            atexit(FUN_142c039f0);
        }
        DAT_146594db0 = const_cast<void*>(static_cast<const void*>(&DAT_1430347f8));
        void* creator = &DAT_146594db0;
        BSTFactoryManager& mgr = FUN_140282470();
        InsertEntry(&mgr.table, DAT_146594db8, creator);
        DAT_146594db0 = const_cast<void*>(static_cast<const void*>(&DAT_143034838));
        MovementAgent::RegisterSaveType(7, DAT_146594db8);
    }
    return atexit(FUN_142c039e0);
}
}   // namespace f4m_142b3e200

// @f4 0x142b3e3c0
namespace f4m_142b3e3c0 {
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
extern uint32_t DAT_146594df0;
extern BSFixedString DAT_146594de8;
extern void* DAT_146594de0;
extern const void* DAT_143034948;
extern const void* DAT_143034988;
void FUN_142c03a10();
void FUN_142c03a00();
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

// Dynamic initializer for AutoRegisterMovementAgentCreator<MovementHandlerAgentAnglePassThrough>.
// src: PC_PDB_2019 0x142b3e3c0
int InitMovementHandlerAgentAnglePassThroughCreator_142b3e3c0() {
    {
        if ((DAT_146594df0 & 1) == 0) {
            DAT_146594df0 |= 1;
            new (&DAT_146594de8) BSFixedString("Angle Pass Through");
            atexit(FUN_142c03a10);
        }
        DAT_146594de0 = const_cast<void*>(static_cast<const void*>(&DAT_143034948));
        void* creator = &DAT_146594de0;
        BSTFactoryManager& mgr = FUN_140282470();
        InsertEntry(&mgr.table, DAT_146594de8, creator);
        DAT_146594de0 = const_cast<void*>(static_cast<const void*>(&DAT_143034988));
        MovementAgent::RegisterSaveType(4, DAT_146594de8);
    }
    return atexit(FUN_142c03a00);
}
}   // namespace f4m_142b3e3c0

// @f4 0x142b3e580
namespace f4m_142b3e580 {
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
extern uint32_t DAT_146594e20;
extern BSFixedString DAT_146594e18;
extern void* DAT_146594e10;
extern const void* DAT_143034a98;
extern const void* DAT_143034ad8;
void FUN_142c03a30();
void FUN_142c03a20();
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

// Dynamic initializer for AutoRegisterMovementAgentCreator<MovementHandlerAgentDirectionPassThrough>.
// src: PC_PDB_2019 0x142b3e580
int InitMovementHandlerAgentDirectionPassThroughCreator_142b3e580() {
    {
        if ((DAT_146594e20 & 1) == 0) {
            DAT_146594e20 |= 1;
            new (&DAT_146594e18) BSFixedString("Direction Pass Through");
            atexit(FUN_142c03a30);
        }
        DAT_146594e10 = const_cast<void*>(static_cast<const void*>(&DAT_143034a98));
        void* creator = &DAT_146594e10;
        BSTFactoryManager& mgr = FUN_140282470();
        InsertEntry(&mgr.table, DAT_146594e18, creator);
        DAT_146594e10 = const_cast<void*>(static_cast<const void*>(&DAT_143034ad8));
        MovementAgent::RegisterSaveType(5, DAT_146594e18);
    }
    return atexit(FUN_142c03a20);
}
}   // namespace f4m_142b3e580

// @f4 0x142b3e700
namespace f4m_142b3e700 {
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
extern uint32_t DAT_146594e38;
extern BSFixedString DAT_146594e30;
extern void* DAT_146594e28;
extern const void* DAT_143034bd8;
extern const void* DAT_143034c18;
void FUN_142c03a50();
void FUN_142c03a40();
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

// Dynamic initializer for AutoRegisterMovementAgentCreator<MovementHandlerAgentStrafing>.
// src: PC_PDB_2019 0x142b3e700
int InitMovementHandlerAgentStrafingCreator_142b3e700() {
    {
        if ((DAT_146594e38 & 1) == 0) {
            DAT_146594e38 |= 1;
            new (&DAT_146594e30) BSFixedString("Strafing Controller");
            atexit(FUN_142c03a50);
        }
        DAT_146594e28 = const_cast<void*>(static_cast<const void*>(&DAT_143034bd8));
        void* creator = &DAT_146594e28;
        BSTFactoryManager& mgr = FUN_140282470();
        InsertEntry(&mgr.table, DAT_146594e30, creator);
        DAT_146594e28 = const_cast<void*>(static_cast<const void*>(&DAT_143034c18));
        MovementAgent::RegisterSaveType(8, DAT_146594e30);
    }
    return atexit(FUN_142c03a40);
}
}   // namespace f4m_142b3e700

// @f4 0x142b3e880
namespace f4m_142b3e880 {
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
extern uint32_t DAT_146594e68;
extern BSFixedString DAT_146594e60;
extern void* DAT_146594e58;
extern const void* DAT_143034dc8;
extern const void* DAT_143034e08;
void FUN_142c03af0();
void FUN_142c03a60();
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

// Dynamic initializer for AutoRegisterMovementAgentCreator<MovementPlannerAgentNavmeshBounds>.
// src: PC_PDB_2019 0x142b3e880
int InitMovementPlannerAgentNavmeshBoundsCreator_142b3e880() {
    {
        if ((DAT_146594e68 & 1) == 0) {
            DAT_146594e68 |= 1;
            new (&DAT_146594e60) BSFixedString("NavMesh Bounds");
            atexit(FUN_142c03af0);
        }
        DAT_146594e58 = const_cast<void*>(static_cast<const void*>(&DAT_143034dc8));
        void* creator = &DAT_146594e58;
        BSTFactoryManager& mgr = FUN_140282470();
        InsertEntry(&mgr.table, DAT_146594e60, creator);
        DAT_146594e58 = const_cast<void*>(static_cast<const void*>(&DAT_143034e08));
        MovementAgent::RegisterSaveType(15, DAT_146594e60);
    }
    return atexit(FUN_142c03a60);
}
}   // namespace f4m_142b3e880

// @f4 0x142b3eb80
namespace f4m_142b3eb80 {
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
extern uint32_t DAT_146594ea8;
extern BSFixedString DAT_146594ea0;
extern void* DAT_146594e98;
extern const void* DAT_143034f58;
extern const void* DAT_143034f98;
void FUN_142c03c10();
void FUN_142c03b00();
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

// Dynamic initializer for AutoRegisterMovementAgentCreator<MovementPathManagerAgentAvoidBox>.
// src: PC_PDB_2019 0x142b3eb80
int InitMovementPathManagerAgentAvoidBoxCreator_142b3eb80() {
    {
        if ((DAT_146594ea8 & 1) == 0) {
            DAT_146594ea8 |= 1;
            new (&DAT_146594ea0) BSFixedString("Avoid Box");
            atexit(FUN_142c03c10);
        }
        DAT_146594e98 = const_cast<void*>(static_cast<const void*>(&DAT_143034f58));
        void* creator = &DAT_146594e98;
        BSTFactoryManager& mgr = FUN_140282470();
        InsertEntry(&mgr.table, DAT_146594ea0, creator);
        DAT_146594e98 = const_cast<void*>(static_cast<const void*>(&DAT_143034f98));
        MovementAgent::RegisterSaveType(16, DAT_146594ea0);
    }
    return atexit(FUN_142c03b00);
}
}   // namespace f4m_142b3eb80

// @f4 0x142b3eca0
namespace f4m_142b3eca0 {
// src: PC_PDB_2019 0x142b3eca0: bAvoidBoxTriggersFailure. One definition, two functions: its dynamic initializer 0x142b3eca0 and its atexit
// destructor 0x142c03b10.
SettingT<INISettingCollection> bAvoidBoxTriggersFailure("bAvoidBoxTriggersFailure:Pathfinding", false);
}   // namespace f4m_142b3eca0

// @f4 0x142b3ed00
namespace f4m_142b3ed00 {
// src: PC_PDB_2019 0x142b3ed00: bUseActorAvoidBox. One definition, two functions: its dynamic initializer 0x142b3ed00 and its atexit
// destructor 0x142c03b50.
SettingT<INISettingCollection> bUseActorAvoidBox("bUseActorAvoidBox:Pathfinding", true);
}   // namespace f4m_142b3ed00

// @f4 0x142b3ef00
namespace f4m_142b3ef00 {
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
extern uint32_t DAT_146594ed8;
extern BSFixedString DAT_146594ed0;
extern void* DAT_146594ec8;
extern const void* DAT_1430353a0;
extern const void* DAT_1430353e0;
void FUN_142c03c30();
void FUN_142c03c20();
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

// Dynamic initializer for AutoRegisterMovementAgentCreator<MovementStateTweener>.
// src: PC_PDB_2019 0x142b3ef00
int InitMovementStateTweenerCreator_142b3ef00() {
    {
        if ((DAT_146594ed8 & 1) == 0) {
            DAT_146594ed8 |= 1;
            new (&DAT_146594ed0) BSFixedString("Untweened Movement State");
            atexit(FUN_142c03c30);
        }
        DAT_146594ec8 = const_cast<void*>(static_cast<const void*>(&DAT_1430353a0));
        void* creator = &DAT_146594ec8;
        BSTFactoryManager& mgr = FUN_140282470();
        InsertEntry(&mgr.table, DAT_146594ed0, creator);
        DAT_146594ec8 = const_cast<void*>(static_cast<const void*>(&DAT_1430353e0));
        MovementAgent::RegisterSaveType(1, DAT_146594ed0);
    }
    return atexit(FUN_142c03c20);
}
}   // namespace f4m_142b3ef00
