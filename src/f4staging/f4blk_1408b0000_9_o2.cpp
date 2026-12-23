// src/f4staging/f4blk_1408b0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <cstdint>

// @f4 0x1408b90d0
namespace f4m_1408b90d0 {
extern uint32_t DAT_145a5ce4c;
extern const char DAT_142d0eb70[];
extern uint32_t DAT_145a5ce48;
uint32_t FUN_14108a550(const void* argument);

uint32_t FUN_1408b90d0()
{
    if ((DAT_145a5ce4c & 1) == 0) {
        DAT_145a5ce4c |= 1;
        DAT_145a5ce48 = FUN_14108a550(DAT_142d0eb70);
    }
    return DAT_145a5ce48;
}
}   // namespace f4m_1408b90d0

// @f4 0x1408b9110
namespace f4m_1408b9110 {
extern uint32_t DAT_145a5ce34;
extern const char DAT_142d0e8d8[];
extern uint32_t DAT_145a5ce30;
uint32_t FUN_14108a550(const void* argument);

uint32_t FUN_1408b9110()
{
    if ((DAT_145a5ce34 & 1) == 0) {
        DAT_145a5ce34 |= 1;
        DAT_145a5ce30 = FUN_14108a550(DAT_142d0e8d8);
    }
    return DAT_145a5ce30;
}
}   // namespace f4m_1408b9110

// @f4 0x1408b9150
namespace f4m_1408b9150 {
// Hashes an engine name string to its 32-bit identifier.
int FUN_14108a550(const char* name);

extern int DAT_145a5ce3c; // one-time guard for the cached identifier
extern int DAT_145a5ce38; // cached identifier of the "CoveredPath" name

// src: unknown name; caches the identifier of the "CoveredPath" name
int FUN_1408b9150()
{
    if (!(DAT_145a5ce3c & 1)) {
        DAT_145a5ce3c |= 1;
        DAT_145a5ce38 = FUN_14108a550("CoveredPath");
    }
    return DAT_145a5ce38;
}
}   // namespace f4m_1408b9150

// @f4 0x1408b9190
namespace f4m_1408b9190 {
extern int DAT_145a5ce64;
extern int DAT_145a5ce60;
void FUN_141b10470(void*, const char*, int, int);

int FUN_1408b9190()
{
    if ((DAT_145a5ce64 & 1) == 0)
    {
        DAT_145a5ce64 = DAT_145a5ce64 | 1;
        int result = 0;
        FUN_141b10470(&result, "CombatPathingGoalPolicyCovered", 0, 0);
        DAT_145a5ce60 = result;
    }
    return DAT_145a5ce60;
}
}   // namespace f4m_1408b9190

// @f4 0x1408b91e0
namespace f4m_1408b91e0 {
uint32_t* FUN_141b10470(uint32_t* id, const char* name, void* unk1, void* unk2);  // looks the type name up

extern uint32_t DAT_145a5ce54;  // initialization flags of the cached id below (bit 0 once computed)
extern uint32_t DAT_145a5ce50;  // the cached type id

// src: STRING "CombatPathingGoalPolicyLocation" (the type name looked up once and cached); reasoned name for the rest. Returns the id of the
// type, computing it the first time.
uint32_t FUN_1408b91e0()
{
    uint32_t id;
    if (!(DAT_145a5ce54 & 1)) {
        DAT_145a5ce54 |= 1;
        id = 0;
        FUN_141b10470(&id, "CombatPathingGoalPolicyLocation", 0, 0);
        DAT_145a5ce50 = id;
    }
    return DAT_145a5ce50;
}
}   // namespace f4m_1408b91e0

// @f4 0x1408b9230
namespace f4m_1408b9230 {
uint32_t* FUN_141b10470(uint32_t* id, const char* name, void* unk1, void* unk2);  // looks the type name up

extern uint32_t DAT_145a5ce44;  // initialization flags of the cached id below (bit 0 once computed)
extern uint32_t DAT_145a5ce40;  // the cached type id

// src: STRING "CombatPathingRequestCovered" (the type name looked up once and cached); reasoned name for the rest. Returns the id of the
// type, computing it the first time.
uint32_t FUN_1408b9230()
{
    uint32_t id;
    if (!(DAT_145a5ce44 & 1)) {
        DAT_145a5ce44 |= 1;
        id = 0;
        FUN_141b10470(&id, "CombatPathingRequestCovered", 0, 0);
        DAT_145a5ce40 = id;
    }
    return DAT_145a5ce40;
}
}   // namespace f4m_1408b9230

// @f4 0x1408b9280
namespace f4m_1408b9280 {
void FUN_141b10470(uint32_t* crc, const char* text, uint32_t length, uint32_t flags);

extern uint32_t DAT_145a5ce6c;
extern uint32_t DAT_145a5ce68;

// CRC of a type name.
inline uint32_t NameCRC(const char* name)
{
    uint32_t crc = 0;
    FUN_141b10470(&crc, name, 0, 0);
    return crc;
}

// Type ID of CombatPathingSearchPolicyCovered, computed on first use.
uint32_t FUN_1408b9280()
{
    if (!(DAT_145a5ce6c & 1))
    {
        DAT_145a5ce6c |= 1;
        DAT_145a5ce68 = NameCRC("CombatPathingSearchPolicyCovered");
    }
    return DAT_145a5ce68;
}
}   // namespace f4m_1408b9280

// @f4 0x1408b92d0
namespace f4m_1408b92d0 {
uint32_t* FUN_141b10470(uint32_t* id, const char* name, void* unk1, void* unk2);  // looks the type name up

extern uint32_t DAT_145a5ce5c;  // initialization flags of the cached id below (bit 0 once computed)
extern uint32_t DAT_145a5ce58;  // the cached type id

// src: STRING "CombatPathingSearchPolicyStandard" (the type name looked up once and cached); reasoned name for the rest. Returns the id of the
// type, computing it the first time.
uint32_t FUN_1408b92d0()
{
    uint32_t id;
    if (!(DAT_145a5ce5c & 1)) {
        DAT_145a5ce5c |= 1;
        id = 0;
        FUN_141b10470(&id, "CombatPathingSearchPolicyStandard", 0, 0);
        DAT_145a5ce58 = id;
    }
    return DAT_145a5ce58;
}
}   // namespace f4m_1408b92d0

// @f4 0x1408b93b0
namespace f4m_1408b93b0 {
extern "C" {
void FUN_141b10470(uint32_t* out, const void* s, uint32_t a, uint32_t b);
extern const uint8_t DAT_142d0ed88[];
extern uint32_t DAT_145a5ce64;
extern uint32_t DAT_145a5ce60;
}

void* FUN_1408b93b0(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(DAT_145a5ce64 & 1)) {
        DAT_145a5ce64 |= 1;
        uint32_t tmp = 0;
        FUN_141b10470(&tmp, DAT_142d0ed88, 0, 0);
        val = tmp;
        DAT_145a5ce60 = val;
    } else {
        val = DAT_145a5ce60;
    }
    if (val == id && obj) {
        return obj + 0x1d0;
    }
    return nullptr;
}
}   // namespace f4m_1408b93b0

// @f4 0x1408b9430
namespace f4m_1408b9430 {
extern "C" {
void FUN_141b10470(uint32_t* out, const void* s, uint32_t a, uint32_t b);
extern const uint8_t DAT_142d0ed88[];
extern uint32_t DAT_145a5ce64;
extern uint32_t DAT_145a5ce60;
}

void* FUN_1408b9430(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(DAT_145a5ce64 & 1)) {
        DAT_145a5ce64 |= 1;
        uint32_t tmp = 0;
        FUN_141b10470(&tmp, DAT_142d0ed88, 0, 0);
        val = tmp;
        DAT_145a5ce60 = val;
    } else {
        val = DAT_145a5ce60;
    }
    if (val == id && obj) {
        return obj + 464;
    }
    return nullptr;
}
}   // namespace f4m_1408b9430

// @f4 0x1408b94b0
namespace f4m_1408b94b0 {
extern "C" {
void FUN_141b10470(uint32_t* out, const void* s, uint32_t a, uint32_t b);
extern const uint8_t DAT_142d0ed88[];
extern uint32_t DAT_145a5ce64;
extern uint32_t DAT_145a5ce60;
}

void* FUN_1408b94b0(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(DAT_145a5ce64 & 1)) {
        DAT_145a5ce64 |= 1;
        uint32_t tmp = 0;
        FUN_141b10470(&tmp, DAT_142d0ed88, 0, 0);
        val = tmp;
        DAT_145a5ce60 = val;
    } else {
        val = DAT_145a5ce60;
    }
    if (val == id && obj) {
        return obj + 464;
    }
    return nullptr;
}
}   // namespace f4m_1408b94b0

// @f4 0x1408b9530
namespace f4m_1408b9530 {
struct CombatPathingGoalPolicyLocation;

extern uint32_t DAT_145a5ce54;
extern uint32_t DAT_145a5ce50;

void FUN_141b10470(uint32_t* hash, const char* name, uint32_t caseMode, uint32_t seed);

inline uint32_t LocationPolicyId()
{
    if (!(DAT_145a5ce54 & 1))
    {
        DAT_145a5ce54 |= 1;
        uint32_t hash = 0;
        FUN_141b10470(&hash, "CombatPathingGoalPolicyLocation", 0, 0);
        DAT_145a5ce50 = hash;
        return hash;
    }
    return DAT_145a5ce50;
}

struct CombatNavmeshSearch
{
    CombatPathingGoalPolicyLocation* LocationPolicy()
    {
        const size_t locationPolicyOffset = 0x1d0;
        return reinterpret_cast<CombatPathingGoalPolicyLocation*>(
            reinterpret_cast<uint8_t*>(this) + locationPolicyOffset);
    }


};

CombatPathingGoalPolicyLocation* FUN_1408b9530(CombatNavmeshSearch* search, uint32_t policyId)
{
    if (LocationPolicyId() == policyId && search)
        return search->LocationPolicy();
    return 0;
}
}   // namespace f4m_1408b9530

// @f4 0x1408b95b0
namespace f4m_1408b95b0 {
extern "C" {
void FUN_141b10470(uint32_t* out, const void* s, uint32_t a, uint32_t b);
extern const uint8_t DAT_142d0eb90[];
extern uint32_t DAT_145a5ce54;
extern uint32_t DAT_145a5ce50;
}

void* FUN_1408b95b0(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(DAT_145a5ce54 & 1)) {
        DAT_145a5ce54 |= 1;
        uint32_t tmp = 0;
        FUN_141b10470(&tmp, DAT_142d0eb90, 0, 0);
        val = tmp;
        DAT_145a5ce50 = val;
    } else {
        val = DAT_145a5ce50;
    }
    if (val == id && obj) {
        return obj + 464;
    }
    return nullptr;
}
}   // namespace f4m_1408b95b0
