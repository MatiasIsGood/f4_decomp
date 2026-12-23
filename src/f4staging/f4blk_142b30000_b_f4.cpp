// src/f4staging/f4blk_142b30000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include <new>

// @f4 0x142b3b0b0
namespace f4m_142b3b0b0 {
// src: PC_PDB_2019 0x142b3b0b0: fMaxDistFromPathRadiusMult. One definition, two functions: its dynamic initializer 0x142b3b0b0 and its atexit
// destructor 0x142c02910.
SettingT<INISettingCollection> fMaxDistFromPathRadiusMult("fMaxDistFromPathRadiusMult:Pathfinding", 5.0f);
}   // namespace f4m_142b3b0b0

// @f4 0x142b3b190
namespace f4m_142b3b190 {
// src: PC_PDB_2019 0x142b3b190: fRotateTowardsPathThreshold. One definition, two functions: its dynamic initializer 0x142b3b190 and its atexit
// destructor 0x142c02990.
SettingT<INISettingCollection> fRotateTowardsPathThreshold("fRotateTowardsPathThreshold:Pathfinding", 5.0f);
}   // namespace f4m_142b3b190

// @f4 0x142b3b200
namespace f4m_142b3b200 {
// src: PC_PDB_2019 0x142b3b200: fShortPathRadiusMult. One definition, two functions: its dynamic initializer 0x142b3b200 and its atexit
// destructor 0x142c029d0.
SettingT<INISettingCollection> fShortPathRadiusMult("fShortPathRadiusMult:Pathfinding", 2.0f);
}   // namespace f4m_142b3b200

// @f4 0x142b3b320
namespace f4m_142b3b320 {
// src: PC_PDB_2019 0x142b3b320: uiMaxFailedUpdatesWaitingForPath. One definition, two functions: its dynamic initializer 0x142b3b320 and its atexit
// destructor 0x142c02a60.
SettingT<INISettingCollection> uiMaxFailedUpdatesWaitingForPath("uiMaxFailedUpdatesWaitingForPath:Pathfinding", 60u);
}   // namespace f4m_142b3b320

// @f4 0x142b3bcb0
namespace f4m_142b3bcb0 {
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
extern uint32_t DAT_1465949a0;
extern BSFixedString DAT_146594998;
extern void* DAT_146594980;
extern const void* DAT_1430325a0;
extern const void* DAT_1430325e0;
void FUN_142c03030();
void FUN_142c02e60();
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

// Dynamic initializer for AutoRegisterMovementAgentCreator<MovementPathManagerAgentStaticAvoider>.
// src: PC_PDB_2019 0x142b3bcb0
int InitMovementPathManagerAgentStaticAvoiderCreator_142b3bcb0() {
    {
        if ((DAT_1465949a0 & 1) == 0) {
            DAT_1465949a0 |= 1;
            new (&DAT_146594998) BSFixedString("Static Avoider");
            atexit(FUN_142c03030);
        }
        DAT_146594980 = const_cast<void*>(static_cast<const void*>(&DAT_1430325a0));
        void* creator = &DAT_146594980;
        BSTFactoryManager& mgr = FUN_140282470();
        InsertEntry(&mgr.table, DAT_146594998, creator);
        DAT_146594980 = const_cast<void*>(static_cast<const void*>(&DAT_1430325e0));
        MovementAgent::RegisterSaveType(18, DAT_146594998);
    }
    return atexit(FUN_142c02e60);
}
}   // namespace f4m_142b3bcb0
