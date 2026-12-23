// src/f4staging/f4blk_141170000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <type_traits>

// @f4 0x14117d020
namespace f4m_14117d020 {
void FUN_141b10470(uint32_t* out, const void* src, uint32_t mode, uint32_t seed);
void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);

extern uint32_t DAT_145ad9bb4;
extern uint32_t DAT_145ad9bb0;
extern uint32_t DAT_145ad9ba4;
extern uint32_t DAT_145ad9ba0;
extern uint32_t DAT_145a5ce5c;
extern uint32_t DAT_145a5ce58;
extern "C" const char DAT_142d72230[];
extern "C" const char DAT_142d0ebb0[];
extern "C" const char DAT_142d0aaf8[];

inline uint32_t StringHash(const char* text)
{
    uint32_t hash = 0;
    FUN_141b10470(&hash, text, 0, 0);
    return hash;
}

inline uint32_t KeyHash(uint64_t key)
{
    uint32_t hash;
    FUN_141b10830(&hash, key, 0);
    return hash;
}

inline uint32_t GoalPolicy()
{
    if (!(DAT_145ad9ba4 & 1)) {
        DAT_145ad9ba4 |= 1;
        DAT_145ad9ba0 = StringHash(DAT_142d72230);
    }
    return DAT_145ad9ba0;
}

inline uint32_t SearchPolicy()
{
    if (!(DAT_145a5ce5c & 1)) {
        DAT_145a5ce5c |= 1;
        DAT_145a5ce58 = StringHash(DAT_142d0ebb0);
    }
    return DAT_145a5ce58;
}

uint32_t FUN_14117d020()
{
    if (!(DAT_145ad9bb4 & 1)) {
        DAT_145ad9bb4 |= 1;
        uint64_t key = ((uint64_t)GoalPolicy() << 32) | SearchPolicy();
        DAT_145ad9bb0 = StringHash(DAT_142d0aaf8) ^ KeyHash(key);
    }
    return DAT_145ad9bb0;
}
}   // namespace f4m_14117d020

// @f4 0x14117d130
namespace f4m_14117d130 {
void FUN_141b10470(uint32_t* out, const void* src, uint32_t mode, uint32_t seed);
void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);

extern uint32_t DAT_145ad9bac;
extern uint32_t DAT_145ad9ba8;
extern uint32_t DAT_145ad9b9c;
extern uint32_t DAT_145ad9b98;
extern uint32_t DAT_145a5ce5c;
extern uint32_t DAT_145a5ce58;
extern "C" const char DAT_142d71d90[];
extern "C" const char DAT_142d0ebb0[];
extern "C" const char DAT_142d0aaf8[];

inline uint32_t StringHash(const char* text)
{
    uint32_t hash = 0;
    FUN_141b10470(&hash, text, 0, 0);
    return hash;
}

inline uint32_t KeyHash(uint64_t key)
{
    uint32_t hash;
    FUN_141b10830(&hash, key, 0);
    return hash;
}

inline uint32_t GoalPolicy()
{
    if (!(DAT_145ad9b9c & 1)) {
        DAT_145ad9b9c |= 1;
        DAT_145ad9b98 = StringHash(DAT_142d71d90);
    }
    return DAT_145ad9b98;
}

inline uint32_t SearchPolicy()
{
    if (!(DAT_145a5ce5c & 1)) {
        DAT_145a5ce5c |= 1;
        DAT_145a5ce58 = StringHash(DAT_142d0ebb0);
    }
    return DAT_145a5ce58;
}

uint32_t FUN_14117d130()
{
    if (!(DAT_145ad9bac & 1)) {
        DAT_145ad9bac |= 1;
        uint64_t key = ((uint64_t)GoalPolicy() << 32) | SearchPolicy();
        DAT_145ad9ba8 = StringHash(DAT_142d0aaf8) ^ KeyHash(key);
    }
    return DAT_145ad9ba8;
}
}   // namespace f4m_14117d130

// @f4 0x14117d240
namespace f4m_14117d240 {
extern uint32_t DAT_145ad9b94, DAT_145ad9b90;
extern const char DAT_142d71c88[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatDisableActionController; caches the registered type ID.
uint32_t FUN_14117d240() {
    if (!(DAT_145ad9b94 & 1)) {
        DAT_145ad9b94 |= 1;
        return DAT_145ad9b90 = FUN_14108a550(DAT_142d71c88);
    }
    return DAT_145ad9b90;
}
}   // namespace f4m_14117d240

// @f4 0x14117d280
namespace f4m_14117d280 {
extern unsigned int DAT_145ad9ba4;
extern unsigned int DAT_145ad9ba0;
void FUN_141b10470(unsigned int* crc, const char* text, int mode, unsigned int seed);

// src: string (CRC32 of "CombatPathingGoalPolicyFindValidLocation", cached in a function-local static)
unsigned int GetTypeCRC_CombatPathingGoalPolicyFindValidLocation()
{
    if (!(DAT_145ad9ba4 & 1))
    {
        DAT_145ad9ba4 |= 1;
        unsigned int crc = 0;
        FUN_141b10470(&crc, "CombatPathingGoalPolicyFindValidLocation", 0, 0);
        DAT_145ad9ba0 = crc;
    }
    return DAT_145ad9ba0;
}
}   // namespace f4m_14117d280

// @f4 0x14117d2d0
namespace f4m_14117d2d0 {
extern unsigned int DAT_145ad9b9c;
extern unsigned int DAT_145ad9b98;
void FUN_141b10470(unsigned int* crc, const char* text, int mode, unsigned int seed);

// src: string (CRC32 of "CombatPathingGoalPolicyReturnToCombatArea", cached in a function-local static)
unsigned int GetTypeCRC_CombatPathingGoalPolicyReturnToCombatArea()
{
    if (!(DAT_145ad9b9c & 1))
    {
        DAT_145ad9b9c |= 1;
        unsigned int crc = 0;
        FUN_141b10470(&crc, "CombatPathingGoalPolicyReturnToCombatArea", 0, 0);
        DAT_145ad9b98 = crc;
    }
    return DAT_145ad9b98;
}
}   // namespace f4m_14117d2d0

// @f4 0x14117d360
namespace f4m_14117d360 {
struct NavmeshSearch;

struct FindValidLocationPolicy {
    NavmeshSearch* search;
};

struct NavmeshSearch {
    std::aligned_storage<0x1d0, 8>::type searchState;
    FindValidLocationPolicy goalPolicy;
};

extern uint32_t DAT_145ad9ba4;
extern uint32_t DAT_145ad9ba0;
void FUN_141b10470(uint32_t* hash, const char* name, uint32_t seed, uint32_t flags);

inline uint32_t FindValidLocationId()
{
    const uint32_t guard = DAT_145ad9ba4;
    if (!(guard & 1)) {
        DAT_145ad9ba4 = guard | 1;
        uint32_t hash = 0;
        FUN_141b10470(&hash, "CombatPathingGoalPolicyFindValidLocation", 0, 0);
        DAT_145ad9ba0 = hash;
        return hash;
    }
    return DAT_145ad9ba0;
}

FindValidLocationPolicy* FUN_14117d360(NavmeshSearch* search, uint32_t policyId)
{
    if (FindValidLocationId() == policyId && search)
        return &search->goalPolicy;
    return 0;
}
}   // namespace f4m_14117d360

// @f4 0x14117d3e0
namespace f4m_14117d3e0 {
extern void FUN_141b10470(uint32_t* hash, const char* string, int unk1, int unk2);
extern uint32_t DAT_145ad9ba4;
extern uint32_t DAT_145ad9ba0;

// the path request's data ahead of its goal policy base.  src: reasoned
struct CombatPathRequestData_14117d3e0 {
    char data[0x1d0];
};

// the goal policy base subobject.  src: reasoned (named by the type string below)
struct CombatPathingGoalPolicy_14117d3e0 {
    uint32_t unk00;
};

struct CombatPathRequest_14117d3e0 : CombatPathRequestData_14117d3e0, CombatPathingGoalPolicy_14117d3e0 {
};

// src: reasoned name (returns the "CombatPathingGoalPolicyFindValidLocation" base when asked for that type id)
CombatPathingGoalPolicy_14117d3e0* GetGoalPolicy_14117d3e0(CombatPathRequest_14117d3e0* request, uint32_t typeID)
{
    if (!(DAT_145ad9ba4 & 1)) {
        DAT_145ad9ba4 |= 1;
        uint32_t hash = 0;
        FUN_141b10470(&hash, "CombatPathingGoalPolicyFindValidLocation", 0, 0);
        DAT_145ad9ba0 = hash;
    }
    CombatPathingGoalPolicy_14117d3e0* policy = 0;
    if (DAT_145ad9ba0 == typeID) policy = request;
    return policy;
}
}   // namespace f4m_14117d3e0

// @f4 0x14117d460
namespace f4m_14117d460 {
extern void FUN_141b10470(uint32_t* hash, const char* string, int unk1, int unk2);
extern uint32_t DAT_145ad9b9c;
extern uint32_t DAT_145ad9b98;

// the path request's data ahead of its goal policy base.  src: reasoned
struct CombatPathRequestData_14117d460 {
    char data[0x1d0];
};

// the goal policy base subobject.  src: reasoned (named by the type string below)
struct CombatPathingGoalPolicy_14117d460 {
    uint32_t unk00;
};

struct CombatPathRequest_14117d460 : CombatPathRequestData_14117d460, CombatPathingGoalPolicy_14117d460 {
};

// src: reasoned name (returns the "CombatPathingGoalPolicyReturnToCombatArea" base when asked for that type id)
CombatPathingGoalPolicy_14117d460* GetGoalPolicy_14117d460(CombatPathRequest_14117d460* request, uint32_t typeID)
{
    if (!(DAT_145ad9b9c & 1)) {
        DAT_145ad9b9c |= 1;
        uint32_t hash = 0;
        FUN_141b10470(&hash, "CombatPathingGoalPolicyReturnToCombatArea", 0, 0);
        DAT_145ad9b98 = hash;
    }
    CombatPathingGoalPolicy_14117d460* policy = 0;
    if (DAT_145ad9b98 == typeID) policy = request;
    return policy;
}
}   // namespace f4m_14117d460

// @f4 0x14117d4e0
namespace f4m_14117d4e0 {
extern void FUN_141b10470(uint32_t* hash, const char* string, int unk1, int unk2);
extern uint32_t DAT_145ad9b9c;
extern uint32_t DAT_145ad9b98;

// the path request's data ahead of its goal policy base.  src: reasoned
struct CombatPathRequestData_14117d4e0 {
    char data[0x1d0];
};

// the goal policy base subobject.  src: reasoned (named by the type string below)
struct CombatPathingGoalPolicy_14117d4e0 {
    uint32_t unk00;
};

struct CombatPathRequest_14117d4e0 : CombatPathRequestData_14117d4e0, CombatPathingGoalPolicy_14117d4e0 {
};

// src: reasoned name (returns the "CombatPathingGoalPolicyReturnToCombatArea" base when asked for that type id)
CombatPathingGoalPolicy_14117d4e0* GetGoalPolicy_14117d4e0(CombatPathRequest_14117d4e0* request, uint32_t typeID)
{
    if (!(DAT_145ad9b9c & 1)) {
        DAT_145ad9b9c |= 1;
        uint32_t hash = 0;
        FUN_141b10470(&hash, "CombatPathingGoalPolicyReturnToCombatArea", 0, 0);
        DAT_145ad9b98 = hash;
    }
    CombatPathingGoalPolicy_14117d4e0* policy = 0;
    if (DAT_145ad9b98 == typeID) policy = request;
    return policy;
}
}   // namespace f4m_14117d4e0

// @f4 0x14117d560
namespace f4m_14117d560 {
struct HashEntry_14117d560
{
    uint64_t value;     // 00
    HashEntry_14117d560* next;    // 08
};

struct HashTable_14117d560
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry_14117d560* FUN_14117d560(HashTable_14117d560* table, HashEntry_14117d560* entries)
{
    HashEntry_14117d560* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry_14117d560* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace f4m_14117d560
