// src/f4staging/f4blk_141010000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14101e050
namespace f4m_14101e050 {
extern uint32_t DAT_145ad753c;
extern uint32_t DAT_145ad7538;
extern uint32_t DAT_145a5ce34;
extern uint32_t DAT_145a5ce30;

uint32_t FUN_14108a550(const char* name);
uint32_t FUN_14101df70();
uint32_t FUN_140872020();

// Lazily computes and caches a combined identifier.
uint32_t FUN_14101e050()
{
    if ((DAT_145ad753c & 1) == 0) {
        DAT_145ad753c |= 1;
        if ((DAT_145a5ce34 & 1) == 0) {
            DAT_145a5ce34 |= 1;
            DAT_145a5ce30 = FUN_14108a550("CombatPathDestinationNone");
        }
        uint32_t base = DAT_145a5ce30;
        uint32_t id = FUN_14101df70() ^ FUN_140872020() ^ base;
        DAT_145ad7538 = id;
        return id;
    }
    return DAT_145ad7538;
}
}   // namespace f4m_14101e050

// @f4 0x14101e0e0
namespace f4m_14101e0e0 {
extern uint32_t DAT_145ad7534;
extern uint32_t DAT_145ad7530;
extern uint32_t DAT_145a5ce34;
extern uint32_t DAT_145a5ce30;

uint32_t FUN_14108a550(const char* name);
uint32_t FUN_14101df70();
uint32_t FUN_1408720a0();

// Lazily computes and caches a combined identifier.
uint32_t FUN_14101e0e0()
{
    if ((DAT_145ad7534 & 1) == 0) {
        DAT_145ad7534 |= 1;
        if ((DAT_145a5ce34 & 1) == 0) {
            DAT_145a5ce34 |= 1;
            DAT_145a5ce30 = FUN_14108a550("CombatPathDestinationNone");
        }
        uint32_t base = DAT_145a5ce30;
        uint32_t id = FUN_14101df70() ^ FUN_1408720a0() ^ base;
        DAT_145ad7530 = id;
        return id;
    }
    return DAT_145ad7530;
}
}   // namespace f4m_14101e0e0

// @f4 0x14101e170
namespace f4m_14101e170 {
// Hash a type name into a type id.
uint32_t FUN_14108a550(const char* name);
// The id of the path request part.
uint32_t FUN_14101df70();

// Function-local statics: this type's id, and the ids of its two template arguments (each with its guard bits).
extern uint32_t DAT_145ad7528;
extern uint32_t DAT_145ad752c;
extern uint32_t DAT_145a59524;
extern uint32_t DAT_145a59528;
extern uint32_t DAT_145a5ce30;
extern uint32_t DAT_145a5ce34;

inline uint32_t CoveredPathId14101e170()
{
    if ((DAT_145a59528 & 1) == 0)
    {
        DAT_145a59528 |= 1;
        DAT_145a59524 = FUN_14108a550("CombatCoveredPath");
    }
    return DAT_145a59524;
}

inline uint32_t DestinationNoneId14101e170()
{
    if ((DAT_145a5ce34 & 1) == 0)
    {
        DAT_145a5ce34 |= 1;
        DAT_145a5ce30 = FUN_14108a550("CombatPathDestinationNone");
    }
    return DAT_145a5ce30;
}

// src: string "CombatPathDestinationNone" - the type id of CombatPathT<CombatCoveredPath, ..., CombatPathDestinationNone>:
// the XOR of its parts' ids, computed once.
uint32_t FUN_14101e170()
{
    if ((DAT_145ad752c & 1) == 0)
    {
        DAT_145ad752c |= 1;
        uint32_t path = CoveredPathId14101e170();
        uint32_t destination = DestinationNoneId14101e170();
        DAT_145ad7528 = FUN_14101df70() ^ destination ^ path;
    }
    return DAT_145ad7528;
}
}   // namespace f4m_14101e170

// @f4 0x14101e220
namespace f4m_14101e220 {
extern uint32_t DAT_145a5ce30;
extern uint32_t DAT_145a5ce34;
extern uint32_t DAT_145a594f0;
extern uint32_t DAT_145a594f4;
extern uint32_t DAT_145ad7518;
extern uint32_t DAT_145ad751c;

uint32_t FUN_14101df70();
uint32_t FUN_14108a550(const char*);

uint32_t FUN_14101e220()
{
    if ((DAT_145ad751c & 1) == 0) {
        DAT_145ad751c |= 1;
        if ((DAT_145a594f4 & 1) == 0) {
            DAT_145a594f4 |= 1;
            DAT_145a594f0 = FUN_14108a550("CombatPath");
        }
        uint32_t value = DAT_145a594f0;
        if ((DAT_145a5ce34 & 1) == 0) {
            DAT_145a5ce34 |= 1;
            DAT_145a5ce30 = FUN_14108a550("CombatPathDestinationNone");
        }
        uint32_t value2 = DAT_145a5ce30;
        DAT_145ad7518 = FUN_14101df70() ^ value2 ^ value;
    }
    return DAT_145ad7518;
}
}   // namespace f4m_14101e220

// @f4 0x14101e2d0
namespace f4m_14101e2d0 {
void FUN_141b10470(uint32_t* out, const void* src, uint32_t mode, uint32_t seed);
void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);

extern uint32_t DAT_145ad7514;
extern uint32_t DAT_145ad7510;
extern uint32_t DAT_145ad74dc;
extern uint32_t DAT_145ad74d8;
extern uint32_t DAT_145a5ce5c;
extern uint32_t DAT_145a5ce58;
extern "C" const char DAT_142d5a4c8[];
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
    if (!(DAT_145ad74dc & 1)) {
        DAT_145ad74dc |= 1;
        DAT_145ad74d8 = StringHash(DAT_142d5a4c8);
    }
    return DAT_145ad74d8;
}

inline uint32_t SearchPolicy()
{
    if (!(DAT_145a5ce5c & 1)) {
        DAT_145a5ce5c |= 1;
        DAT_145a5ce58 = StringHash(DAT_142d0ebb0);
    }
    return DAT_145a5ce58;
}

uint32_t FUN_14101e2d0()
{
    if (!(DAT_145ad7514 & 1)) {
        DAT_145ad7514 |= 1;
        uint64_t key = ((uint64_t)GoalPolicy() << 32) | SearchPolicy();
        DAT_145ad7510 = StringHash(DAT_142d0aaf8) ^ KeyHash(key);
    }
    return DAT_145ad7510;
}
}   // namespace f4m_14101e2d0

// @f4 0x14101e3e0
namespace f4m_14101e3e0 {
extern uint32_t DAT_145ad74d4, DAT_145ad74d0;
extern const char DAT_142d5a4b0[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatCoverLocation; caches the registered type ID.
uint32_t FUN_14101e3e0() {
    if (!(DAT_145ad74d4 & 1)) {
        DAT_145ad74d4 |= 1;
        return DAT_145ad74d0 = FUN_14108a550(DAT_142d5a4b0);
    }
    return DAT_145ad74d0;
}
}   // namespace f4m_14101e3e0

// @f4 0x14101e420
namespace f4m_14101e420 {
extern uint32_t DAT_145ad74c4, DAT_145ad74c0;
extern const char DAT_142d5a420[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatCoverSearch; caches the registered type ID.
uint32_t FUN_14101e420() {
    if (!(DAT_145ad74c4 & 1)) {
        DAT_145ad74c4 |= 1;
        return DAT_145ad74c0 = FUN_14108a550(DAT_142d5a420);
    }
    return DAT_145ad74c0;
}
}   // namespace f4m_14101e420

// @f4 0x14101e460
namespace f4m_14101e460 {
extern uint32_t DAT_145ad74f4, DAT_145ad74f0;
extern const char DAT_142d5a620[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatCoverSearchDebugData; caches the registered type ID.
uint32_t FUN_14101e460() {
    if (!(DAT_145ad74f4 & 1)) {
        DAT_145ad74f4 |= 1;
        return DAT_145ad74f0 = FUN_14108a550(DAT_142d5a620);
    }
    return DAT_145ad74f0;
}
}   // namespace f4m_14101e460

// @f4 0x14101e4a0
namespace f4m_14101e4a0 {
extern uint32_t DAT_145ad74cc, DAT_145ad74c8;
extern const char DAT_142d5a468[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatCoverSearchResult; caches the registered type ID.
uint32_t FUN_14101e4a0() {
    if (!(DAT_145ad74cc & 1)) {
        DAT_145ad74cc |= 1;
        return DAT_145ad74c8 = FUN_14108a550(DAT_142d5a468);
    }
    return DAT_145ad74c8;
}
}   // namespace f4m_14101e4a0

// @f4 0x14101e4e0
namespace f4m_14101e4e0 {
extern uint32_t DAT_145ad74e4, DAT_145ad74e0;
extern const char DAT_142d5a550[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatEnterCoverPathController; caches the registered type ID.
uint32_t FUN_14101e4e0() {
    if (!(DAT_145ad74e4 & 1)) {
        DAT_145ad74e4 |= 1;
        return DAT_145ad74e0 = FUN_14108a550(DAT_142d5a550);
    }
    return DAT_145ad74e0;
}
}   // namespace f4m_14101e4e0

// @f4 0x14101e520
namespace f4m_14101e520 {
extern uint32_t DAT_145ad74ec, DAT_145ad74e8;
extern const char DAT_142d5a5d0[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatMantlePathController; caches the registered type ID.
uint32_t FUN_14101e520() {
    if (!(DAT_145ad74ec & 1)) {
        DAT_145ad74ec |= 1;
        return DAT_145ad74e8 = FUN_14108a550(DAT_142d5a5d0);
    }
    return DAT_145ad74e8;
}
}   // namespace f4m_14101e520

// @f4 0x14101e560
namespace f4m_14101e560 {
extern unsigned int DAT_145ad74dc;
extern unsigned int DAT_145ad74d8;
void FUN_141b10470(unsigned int* crc, const char* text, int mode, unsigned int seed);

// src: string (CRC32 of "CombatPathingGoalPolicyFindCover", cached in a function-local static)
unsigned int GetTypeCRC_CombatPathingGoalPolicyFindCover()
{
    if (!(DAT_145ad74dc & 1))
    {
        DAT_145ad74dc |= 1;
        unsigned int crc = 0;
        FUN_141b10470(&crc, "CombatPathingGoalPolicyFindCover", 0, 0);
        DAT_145ad74d8 = crc;
    }
    return DAT_145ad74d8;
}
}   // namespace f4m_14101e560

// @f4 0x14101e620
namespace f4m_14101e620 {
struct MovementQuery
{
    uint8_t queryState[0x44];
    float scale;
    uint8_t rangeState[0x30];
    float baseCost;
    uint8_t costState[0x24];
    float distance;

    uint8_t FUN_141008880(float distance);
};

struct MovementEvaluator
{
    uint8_t evaluatorState[0x10];
    MovementQuery query;

    float FUN_14101e620();
};

float MovementEvaluator::FUN_14101e620()
{
    const float scaledCost = query.scale * 0.0f + query.baseCost;
    const uint8_t extraCost = query.FUN_141008880(query.distance);
    return static_cast<float>(extraCost) + scaledCost;
}
}   // namespace f4m_14101e620

// @f4 0x14101e670
namespace f4m_14101e670 {
struct Vec3_14101e670 {
    float x, y, z;
    Vec3_14101e670 operator+(const Vec3_14101e670& o) const
    {
        Vec3_14101e670 r = {x + o.x, y + o.y, z + o.z};
        return r;
    }
    Vec3_14101e670 operator-(const Vec3_14101e670& o) const
    {
        Vec3_14101e670 r = {x - o.x, y - o.y, z - o.z};
        return r;
    }
    Vec3_14101e670 operator*(float s) const
    {
        Vec3_14101e670 r = {x * s, y * s, z * s};
        return r;
    }
    float Dot(const Vec3_14101e670& o) const { return y * o.y + x * o.x + z * o.z; }
};

struct Plane_14101e670 {
    unsigned char pad0[0x18];
    Vec3_14101e670 pos;     // 0x18
    unsigned char pad1[0x3c - 0x24];
    Vec3_14101e670 dir;     // 0x3c
};

int FUN_14101e670(Plane_14101e670* self, float t, const Vec3_14101e670* point)
{
    Vec3_14101e670 p = self->dir * t + self->pos;
    Vec3_14101e670 d = *point - p;
    return self->dir.Dot(d) > 0.0f;
}
}   // namespace f4m_14101e670

// @f4 0x14101e700
namespace f4m_14101e700 {
extern void FUN_141b10470(uint32_t* hash, const char* string, int unk1, int unk2);
extern uint32_t DAT_145ad74dc;
extern uint32_t DAT_145ad74d8;

// the path request's data ahead of its goal policy base.  src: reasoned
struct CombatPathRequestData_14101e700 {
    char data[0x1d0];
};

// the goal policy base subobject.  src: reasoned (named by the type string below)
struct CombatPathingGoalPolicy_14101e700 {
    uint32_t unk00;
};

struct CombatPathRequest_14101e700 : CombatPathRequestData_14101e700, CombatPathingGoalPolicy_14101e700 {
};

// src: reasoned name (returns the "CombatPathingGoalPolicyFindCover" base when asked for that type id)
CombatPathingGoalPolicy_14101e700* GetGoalPolicy_14101e700(CombatPathRequest_14101e700* request, uint32_t typeID)
{
    if (!(DAT_145ad74dc & 1)) {
        DAT_145ad74dc |= 1;
        uint32_t hash = 0;
        FUN_141b10470(&hash, "CombatPathingGoalPolicyFindCover", 0, 0);
        DAT_145ad74d8 = hash;
    }
    CombatPathingGoalPolicy_14101e700* policy = 0;
    if (DAT_145ad74d8 == typeID) policy = request;
    return policy;
}
}   // namespace f4m_14101e700

// @f4 0x14101e780
namespace f4m_14101e780 {
// Navmesh A* search that carries a goal policy and a search policy as base
// classes; GetGoalPolicy hands out the goal-policy base of a typed search.
// src: PDB 1.10.155

class CombatPathingGoalPolicyFindCover
{
public:
    void* spCoverSearch;  // NiPointer<CombatCoverSearch>
};

class CombatPathingSearchPolicyStandard
{
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT
{
public:
    GoalPolicy* GetGoalPolicy(unsigned int auiType);

private:
    char pad_0000[0x1d0];  // CombatNavmeshSearch base subobject
    GoalPolicy goalPolicy;  // +0x1d0
};

extern const char DAT_142d5a4c8[];  // "CombatPathingGoalPolicyFindCover"
extern unsigned DAT_145ad74d8;      // class-type id of the goal policy
extern unsigned DAT_145ad74dc;      // one-time init guard of the class-type id

unsigned __fastcall FUN_141b10470(unsigned* crcOut, const char* text, unsigned flags, unsigned seed);  // BSCRC32::GenerateCRC  // src: PDB 1.10.155

template <class GoalPolicy, class SearchPolicy>
GoalPolicy* CombatNavmeshSearchT<GoalPolicy, SearchPolicy>::GetGoalPolicy(unsigned int auiType)
{
    unsigned int classType;

    if ((DAT_145ad74dc & 1) == 0)
    {
        unsigned int auiCRC = 0;
        DAT_145ad74dc |= 1u;
        FUN_141b10470(&auiCRC, DAT_142d5a4c8, 0, 0);
        classType = auiCRC;
        DAT_145ad74d8 = auiCRC;
    }
    else
    {
        classType = DAT_145ad74d8;
    }

    if (classType == auiType && this != nullptr)
        return &this->goalPolicy;
    else
        return nullptr;
}

template class CombatNavmeshSearchT<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>;
}   // namespace f4m_14101e780

// @f4 0x14101e800
namespace f4m_14101e800 {
// Applies the vector.  src: reasoned name
extern "C" void FUN_141b8f780(void* aVec);

// The vector.  src: reasoned name
struct Vec3
{
    float x;   // 0x00
    float y;   // 0x04
    float z;   // 0x08
};

// The object.  src: reasoned name
struct Self
{
    char pad000[0x30];
    float m_f30;   // 0x30
    float m_f34;   // 0x34
    float m_f38;   // 0x38
};

// Applies the negated position.
// src: reasoned name
void FUN_14101e800(Self* self)
{
    Vec3 v;
    v.x = -self->m_f30;
    v.y = -self->m_f34;
    v.z = -self->m_f38;
    FUN_141b8f780(&v);
}
}   // namespace f4m_14101e800
