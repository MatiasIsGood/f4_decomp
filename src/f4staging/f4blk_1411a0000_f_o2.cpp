// src/f4staging/f4blk_1411a0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1411af070
namespace f4m_1411af070 {
extern const char DAT_142d08f58[];  // "CombatPathDestinationLocation"
extern unsigned DAT_145a594f8;
extern unsigned DAT_145a594fc;
extern unsigned DAT_145ada0e8;
extern unsigned DAT_145ada0ec;

// CombatObjectBase::GenerateClassType  // src: PDB 1.10.155
extern unsigned int FUN_14108a550(const char* className);
// CombatPathRequestGeneric<CombatPathingGoalPolicyInvestigateLocation,
//                          CombatPathingSearchPolicyStandard>::GetClassType
extern unsigned int FUN_1411aec20();
// CombatSharedPathT<CombatPath>::GetClassType
extern unsigned int FUN_1408720a0();

// src: PDB 1.10.155
// GetClassType of the CombatPathT instantiation over CombatPathDestinationLocation.
// Combines the class-type ids of the destination, request and shared-path parts
// into the path template's own id; each id cache carries a guard flag in bit 0
// so the ids are generated once.
unsigned int FUN_1411af070() {
  unsigned int destinationType;

  if ((DAT_145ada0ec & 1) == 0) {
    DAT_145ada0ec |= 1;

    if ((DAT_145a594fc & 1) == 0) {
      DAT_145a594fc |= 1;
      DAT_145a594f8 = destinationType = FUN_14108a550(DAT_142d08f58);
    } else {
      destinationType = DAT_145a594f8;
    }

    unsigned int result = FUN_1411aec20() ^ FUN_1408720a0() ^ destinationType;
    DAT_145ada0e8 = result;
    return result;
  }

  return DAT_145ada0e8;
}
}   // namespace f4m_1411af070

// @f4 0x1411af100
namespace f4m_1411af100 {
extern uint32_t DAT_145ada0a4;
extern uint32_t DAT_145ada0a0;
extern uint32_t DAT_145a5ce34;
extern uint32_t DAT_145a5ce30;

uint32_t FUN_14108a550(const char* name);
uint32_t FUN_1411aed00();
uint32_t FUN_1408720a0();

// Lazily computes and caches a combined identifier.
uint32_t FUN_1411af100()
{
    if ((DAT_145ada0a4 & 1) == 0) {
        DAT_145ada0a4 |= 1;
        if ((DAT_145a5ce34 & 1) == 0) {
            DAT_145a5ce34 |= 1;
            DAT_145a5ce30 = FUN_14108a550("CombatPathDestinationNone");
        }
        uint32_t base = DAT_145a5ce30;
        uint32_t id = FUN_1411aed00() ^ FUN_1408720a0() ^ base;
        DAT_145ada0a0 = id;
        return id;
    }
    return DAT_145ada0a0;
}
}   // namespace f4m_1411af100

// @f4 0x1411af190
namespace f4m_1411af190 {
extern uint32_t DAT_145ada0cc;
extern uint32_t DAT_145ada0c8;
extern uint32_t DAT_145a5ce34;
extern uint32_t DAT_145a5ce30;

uint32_t FUN_14108a550(const char* name);
uint32_t FUN_1411aede0();
uint32_t FUN_1408720a0();

// Lazily computes and caches a combined identifier.
uint32_t FUN_1411af190()
{
    if ((DAT_145ada0cc & 1) == 0) {
        DAT_145ada0cc |= 1;
        if ((DAT_145a5ce34 & 1) == 0) {
            DAT_145a5ce34 |= 1;
            DAT_145a5ce30 = FUN_14108a550("CombatPathDestinationNone");
        }
        uint32_t base = DAT_145a5ce30;
        uint32_t id = FUN_1411aede0() ^ FUN_1408720a0() ^ base;
        DAT_145ada0c8 = id;
        return id;
    }
    return DAT_145ada0c8;
}
}   // namespace f4m_1411af190

// @f4 0x1411af220
namespace f4m_1411af220 {
extern uint32_t DAT_145a594f8;
extern uint32_t DAT_145a594fc;
extern uint32_t DAT_145a59524;
extern uint32_t DAT_145a59528;
extern uint32_t DAT_145ada0e0;
extern uint32_t DAT_145ada0e4;

uint32_t FUN_1411aec20();
uint32_t FUN_14108a550(const char*);

uint32_t FUN_1411af220()
{
    if ((DAT_145ada0e4 & 1) == 0) {
        DAT_145ada0e4 |= 1;
        if ((DAT_145a59528 & 1) == 0) {
            DAT_145a59528 |= 1;
            DAT_145a59524 = FUN_14108a550("CombatCoveredPath");
        }
        uint32_t value = DAT_145a59524;
        if ((DAT_145a594fc & 1) == 0) {
            DAT_145a594fc |= 1;
            DAT_145a594f8 = FUN_14108a550("CombatPathDestinationLocation");
        }
        uint32_t value2 = DAT_145a594f8;
        DAT_145ada0e0 = FUN_1411aec20() ^ value2 ^ value;
    }
    return DAT_145ada0e0;
}
}   // namespace f4m_1411af220

// @f4 0x1411af2d0
namespace f4m_1411af2d0 {
extern uint32_t DAT_145a5ce30;
extern uint32_t DAT_145a5ce34;
extern uint32_t DAT_145a59524;
extern uint32_t DAT_145a59528;
extern uint32_t DAT_145ada098;
extern uint32_t DAT_145ada09c;

uint32_t FUN_1411aed00();
uint32_t FUN_14108a550(const char*);

uint32_t FUN_1411af2d0()
{
    if ((DAT_145ada09c & 1) == 0) {
        DAT_145ada09c |= 1;
        if ((DAT_145a59528 & 1) == 0) {
            DAT_145a59528 |= 1;
            DAT_145a59524 = FUN_14108a550("CombatCoveredPath");
        }
        uint32_t value = DAT_145a59524;
        if ((DAT_145a5ce34 & 1) == 0) {
            DAT_145a5ce34 |= 1;
            DAT_145a5ce30 = FUN_14108a550("CombatPathDestinationNone");
        }
        uint32_t value2 = DAT_145a5ce30;
        DAT_145ada098 = FUN_1411aed00() ^ value2 ^ value;
    }
    return DAT_145ada098;
}
}   // namespace f4m_1411af2d0

// @f4 0x1411af380
namespace f4m_1411af380 {
extern uint32_t DAT_145a5ce30;
extern uint32_t DAT_145a5ce34;
extern uint32_t DAT_145a59524;
extern uint32_t DAT_145a59528;
extern uint32_t DAT_145ada0c0;
extern uint32_t DAT_145ada0c4;

uint32_t FUN_1411aede0();
uint32_t FUN_14108a550(const char*);

uint32_t FUN_1411af380()
{
    if ((DAT_145ada0c4 & 1) == 0) {
        DAT_145ada0c4 |= 1;
        if ((DAT_145a59528 & 1) == 0) {
            DAT_145a59528 |= 1;
            DAT_145a59524 = FUN_14108a550("CombatCoveredPath");
        }
        uint32_t value = DAT_145a59524;
        if ((DAT_145a5ce34 & 1) == 0) {
            DAT_145a5ce34 |= 1;
            DAT_145a5ce30 = FUN_14108a550("CombatPathDestinationNone");
        }
        uint32_t value2 = DAT_145a5ce30;
        DAT_145ada0c0 = FUN_1411aede0() ^ value2 ^ value;
    }
    return DAT_145ada0c0;
}
}   // namespace f4m_1411af380

// @f4 0x1411af430
namespace f4m_1411af430 {
extern uint32_t DAT_145a594f8;
extern uint32_t DAT_145a594fc;
extern uint32_t DAT_145a594f0;
extern uint32_t DAT_145a594f4;
extern uint32_t DAT_145ada0d8;
extern uint32_t DAT_145ada0dc;

uint32_t FUN_1411aec20();
uint32_t FUN_14108a550(const char*);

uint32_t FUN_1411af430()
{
    if ((DAT_145ada0dc & 1) == 0) {
        DAT_145ada0dc |= 1;
        if ((DAT_145a594f4 & 1) == 0) {
            DAT_145a594f4 |= 1;
            DAT_145a594f0 = FUN_14108a550("CombatPath");
        }
        uint32_t value = DAT_145a594f0;
        if ((DAT_145a594fc & 1) == 0) {
            DAT_145a594fc |= 1;
            DAT_145a594f8 = FUN_14108a550("CombatPathDestinationLocation");
        }
        uint32_t value2 = DAT_145a594f8;
        DAT_145ada0d8 = FUN_1411aec20() ^ value2 ^ value;
    }
    return DAT_145ada0d8;
}
}   // namespace f4m_1411af430

// @f4 0x1411af4e0
namespace f4m_1411af4e0 {
// Lazily computes a combined identifier for combat-path message strings.
// The first call resolves the two string ids and caches their XOR; later
// calls return the cached value directly.

extern int DAT_145ada08c;
extern int DAT_145ada088;
extern int DAT_145a594f4;
extern int DAT_145a594f0;
extern int DAT_145a5ce34;
extern int DAT_145a5ce30;

int FUN_14108a550(const char* str);
int FUN_1411aed00();

int GetCombatPathId()  // src: reasoned - caches XOR of the two combat-path message ids
{
    if (!(DAT_145ada08c & 1)) {
        DAT_145ada08c |= 1;

        int combatPath;
        if (!(DAT_145a594f4 & 1)) {
            DAT_145a594f4 |= 1;
            combatPath = FUN_14108a550("CombatPath");
            DAT_145a594f0 = combatPath;
        } else {
            combatPath = DAT_145a594f0;
        }

        int destinationNone;
        if (!(DAT_145a5ce34 & 1)) {
            DAT_145a5ce34 |= 1;
            destinationNone = FUN_14108a550("CombatPathDestinationNone");
            DAT_145a5ce30 = destinationNone;
        } else {
            destinationNone = DAT_145a5ce30;
        }

        DAT_145ada088 = FUN_1411aed00() ^ destinationNone ^ combatPath;
    }
    return DAT_145ada088;
}
}   // namespace f4m_1411af4e0

// @f4 0x1411af590
namespace f4m_1411af590 {
extern uint32_t DAT_145ada0b4;
extern uint32_t DAT_145ada0b0;
extern uint32_t DAT_145a594f4;
extern uint32_t DAT_145a594f0;
extern uint32_t DAT_145a5ce34;
extern uint32_t DAT_145a5ce30;

uint32_t FUN_14108a550(const char* name);
uint32_t FUN_1411aede0();

inline uint32_t GetTypeHash(uint32_t& flags, uint32_t& hash, const char* name)
{
    if (!(flags & 1))
    {
        flags |= 1;
        hash = FUN_14108a550(name);
    }
    return hash;
}

uint32_t FUN_1411af590()
{
    if (!(DAT_145ada0b4 & 1))
    {
        DAT_145ada0b4 |= 1;
        const uint32_t path = GetTypeHash(DAT_145a594f4, DAT_145a594f0, "CombatPath");
        const uint32_t destination = GetTypeHash(DAT_145a5ce34, DAT_145a5ce30, "CombatPathDestinationNone");
        DAT_145ada0b0 = FUN_1411aede0() ^ destination ^ path;
    }
    return DAT_145ada0b0;
}
}   // namespace f4m_1411af590

// @f4 0x1411af640
namespace f4m_1411af640 {
extern "C" {
    extern uint32_t DAT_145ada07c;
    extern uint32_t DAT_145ada078;
    extern uint32_t DAT_145ada064;
    extern uint32_t DAT_145ada060;
    extern uint32_t DAT_145a5ce5c;
    extern uint32_t DAT_145a5ce58;
    void FUN_141b10470(uint32_t* outCrc, const char* str, uint32_t seed, uint32_t len);
    void FUN_141b10830(uint32_t* outHash, uint64_t val, uint32_t seed);
}

static __forceinline uint32_t GetPolicy1_1411af640() {
    if (!(DAT_145ada064 & 1)) {
        DAT_145ada064 |= 1;
        uint32_t v = 0;
        FUN_141b10470(&v, "CombatPathingGoalPolicyInvestigateLocation", 0, 0);
        DAT_145ada060 = v;
    }
    return DAT_145ada060;
}

static __forceinline uint32_t GetPolicy2_1411af640() {
    if (!(DAT_145a5ce5c & 1)) {
        DAT_145a5ce5c |= 1;
        uint32_t v = 0;
        FUN_141b10470(&v, "CombatPathingSearchPolicyStandard", 0, 0);
        DAT_145a5ce58 = v;
    }
    return DAT_145a5ce58;
}

static __forceinline uint32_t CalcStrCrc_1411af640(const char* s) {
    uint32_t h = 0;
    FUN_141b10470(&h, s, 0, 0);
    return h;
}

static __forceinline uint32_t CalcPairHash_1411af640(uint64_t x) {
    uint32_t h;
    FUN_141b10830(&h, x, 0);
    return h;
}

// Computes and caches the combined policy hash for CombatPathingGoalPolicyInvestigateLocation + CombatPathingSearchPolicyStandard.
// src: reasoned name
uint32_t GetPolicyHash_1411af640() {
    if (!(DAT_145ada07c & 1)) {
        DAT_145ada07c |= 1;
        uint64_t comb = ((uint64_t)GetPolicy1_1411af640() << 32) | GetPolicy2_1411af640();
        DAT_145ada078 = CalcStrCrc_1411af640("CombatPathingRequestGeneric") ^ CalcPairHash_1411af640(comb);
    }
    return DAT_145ada078;
}
}   // namespace f4m_1411af640

// @f4 0x1411af750
namespace f4m_1411af750 {
extern "C" {
    extern uint32_t DAT_145ada06c;
    extern uint32_t DAT_145ada068;
    extern uint32_t DAT_145ada04c;
    extern uint32_t DAT_145ada048;
    extern uint32_t DAT_145a5ce5c;
    extern uint32_t DAT_145a5ce58;
    void FUN_141b10470(uint32_t* outCrc, const char* str, uint32_t seed, uint32_t len);
    void FUN_141b10830(uint32_t* outHash, uint64_t val, uint32_t seed);
}

static __forceinline uint32_t GetPolicy1_1411af750() {
    if (!(DAT_145ada04c & 1)) {
        DAT_145ada04c |= 1;
        uint32_t v = 0;
        FUN_141b10470(&v, "CombatPathingGoalPolicySearch", 0, 0);
        DAT_145ada048 = v;
    }
    return DAT_145ada048;
}

static __forceinline uint32_t GetPolicy2_1411af750() {
    if (!(DAT_145a5ce5c & 1)) {
        DAT_145a5ce5c |= 1;
        uint32_t v = 0;
        FUN_141b10470(&v, "CombatPathingSearchPolicyStandard", 0, 0);
        DAT_145a5ce58 = v;
    }
    return DAT_145a5ce58;
}

static __forceinline uint32_t CalcStrCrc_1411af750(const char* s) {
    uint32_t h = 0;
    FUN_141b10470(&h, s, 0, 0);
    return h;
}

static __forceinline uint32_t CalcPairHash_1411af750(uint64_t x) {
    uint32_t h;
    FUN_141b10830(&h, x, 0);
    return h;
}

// Computes and caches the combined policy hash for CombatPathingGoalPolicySearch + CombatPathingSearchPolicyStandard.
// src: reasoned name
uint32_t GetPolicyHash_1411af750() {
    if (!(DAT_145ada06c & 1)) {
        DAT_145ada06c |= 1;
        uint64_t comb = ((uint64_t)GetPolicy1_1411af750() << 32) | GetPolicy2_1411af750();
        DAT_145ada068 = CalcStrCrc_1411af750("CombatPathingRequestGeneric") ^ CalcPairHash_1411af750(comb);
    }
    return DAT_145ada068;
}
}   // namespace f4m_1411af750

// @f4 0x1411af860
namespace f4m_1411af860 {
// addr: 0x1411af860
// src: reasoned name

extern unsigned int DAT_145ada074;
extern unsigned int DAT_145ada070;
extern unsigned int DAT_145ada05c;
extern unsigned int DAT_145ada058;
extern unsigned int DAT_145a5ce5c;
extern unsigned int DAT_145a5ce58;

union VolatileWord1411af860 {
    unsigned int plain;
    volatile unsigned int vol;
};

void FUN_141b10470(unsigned int* out, const char* str, unsigned int, unsigned int);
void FUN_141b10830(unsigned int* out, unsigned long long key, unsigned int);

unsigned int FUN_1411af860()
{
    if (!(DAT_145ada074 & 1)) {
        DAT_145ada074 |= 1;

        unsigned int l1;
        VolatileWord1411af860 vo;

        unsigned int hash1;
        if (!(DAT_145ada05c & 1)) {
            DAT_145ada05c |= 1;
            l1 = 0;
            FUN_141b10470(&l1, "CombatPathingGoalPolicySearchWander", 0, 0);
            hash1 = l1;
            DAT_145ada058 = hash1;
        } else {
            hash1 = DAT_145ada058;
        }

        unsigned long long combined;
        if (!(DAT_145a5ce5c & 1)) {
            DAT_145a5ce5c |= 1;
            vo.plain = 0;
            FUN_141b10470(&vo.plain, "CombatPathingSearchPolicyStandard", 0, 0);
            unsigned int hash2 = vo.plain;
            DAT_145a5ce58 = hash2;
            combined = ((unsigned long long)hash1 << 32) | hash2;
        } else {
            unsigned int hash2 = DAT_145a5ce58;
            combined = ((unsigned long long)hash1 << 32) | hash2;
        }

        l1 = 0;
        FUN_141b10470(&l1, "CombatPathingRequestGeneric", 0, 0);
        unsigned int hash3 = l1;

        FUN_141b10830(&vo.plain, combined, 0);
        unsigned int result = vo.vol ^ hash3;
        DAT_145ada070 = result;
        return result;
    }
    return DAT_145ada070;
}
}   // namespace f4m_1411af860

// @f4 0x1411af970
namespace f4m_1411af970 {
extern uint32_t DAT_145ada044, DAT_145ada040;
extern const char DAT_142d74df0[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatPathRequestRotatePath; caches the registered type ID.
uint32_t FUN_1411af970() {
    if (!(DAT_145ada044 & 1)) {
        DAT_145ada044 |= 1;
        return DAT_145ada040 = FUN_14108a550(DAT_142d74df0);
    }
    return DAT_145ada040;
}
}   // namespace f4m_1411af970

// @f4 0x1411af9b0
namespace f4m_1411af9b0 {
extern unsigned int DAT_145ada064;
extern unsigned int DAT_145ada060;
void FUN_141b10470(unsigned int* crc, const char* text, int mode, unsigned int seed);

// src: string (CRC32 of "CombatPathingGoalPolicyInvestigateLocation", cached in a function-local static)
unsigned int GetTypeCRC_CombatPathingGoalPolicyInvestigateLocation()
{
    if (!(DAT_145ada064 & 1))
    {
        DAT_145ada064 |= 1;
        unsigned int crc = 0;
        FUN_141b10470(&crc, "CombatPathingGoalPolicyInvestigateLocation", 0, 0);
        DAT_145ada060 = crc;
    }
    return DAT_145ada060;
}
}   // namespace f4m_1411af9b0

// @f4 0x1411afa00
namespace f4m_1411afa00 {
extern unsigned int DAT_145ada04c;
extern unsigned int DAT_145ada048;
void FUN_141b10470(unsigned int* crc, const char* text, int mode, unsigned int seed);

// src: string (CRC32 of "CombatPathingGoalPolicySearch", cached in a function-local static)
unsigned int GetTypeCRC_CombatPathingGoalPolicySearch()
{
    if (!(DAT_145ada04c & 1))
    {
        DAT_145ada04c |= 1;
        unsigned int crc = 0;
        FUN_141b10470(&crc, "CombatPathingGoalPolicySearch", 0, 0);
        DAT_145ada048 = crc;
    }
    return DAT_145ada048;
}
}   // namespace f4m_1411afa00

// @f4 0x1411afa50
namespace f4m_1411afa50 {
extern unsigned int DAT_145ada05c;
extern unsigned int DAT_145ada058;
void FUN_141b10470(unsigned int* crc, const char* text, int mode, unsigned int seed);

// src: string (CRC32 of "CombatPathingGoalPolicySearchWander", cached in a function-local static)
unsigned int GetTypeCRC_CombatPathingGoalPolicySearchWander()
{
    if (!(DAT_145ada05c & 1))
    {
        DAT_145ada05c |= 1;
        unsigned int crc = 0;
        FUN_141b10470(&crc, "CombatPathingGoalPolicySearchWander", 0, 0);
        DAT_145ada058 = crc;
    }
    return DAT_145ada058;
}
}   // namespace f4m_1411afa50

// @f4 0x1411afaa0
namespace f4m_1411afaa0 {
extern unsigned int DAT_145ada054;
extern unsigned int DAT_145ada050;
void FUN_141b10470(unsigned int* crc, const char* text, int mode, unsigned int seed);

// src: string (CRC32 of "CombatSearchLockData", cached in a function-local static)
unsigned int GetTypeCRC_CombatSearchLockData()
{
    if (!(DAT_145ada054 & 1))
    {
        DAT_145ada054 |= 1;
        unsigned int crc = 0;
        FUN_141b10470(&crc, "CombatSearchLockData", 0, 0);
        DAT_145ada050 = crc;
    }
    return DAT_145ada050;
}
}   // namespace f4m_1411afaa0

// @f4 0x1411afb40
namespace f4m_1411afb40 {
struct ScopedOffsetEntry
{
    void* owner;
    uint32_t offset;
};

struct ScopedOffsetTable
{
    char* base;
    uint64_t unk08;
    uint32_t sizeAndFlags;
    uint32_t unk14;
    ScopedOffsetEntry* entries;
};

struct ScopedOffsetContext
{
    char unk000[0x128];
    ScopedOffsetTable* table;
    uint64_t index;
};

extern __declspec(thread) ScopedOffsetContext* DAT_146a8c8f0;

// src: reasoned name (returns the current thread's entry address within its offset table)
char* GetThreadScopedEntryAddress_1411afb40()
{
    ScopedOffsetContext* context = DAT_146a8c8f0;
    ScopedOffsetTable* table = context->table;
    uint64_t index = context->index;
    ScopedOffsetEntry* entries;
    if (table->sizeAndFlags & 0x80000000)
        entries = (ScopedOffsetEntry*)&table->entries;
    else
        entries = table->entries;
    return table->base + entries[(uint32_t)index].offset;
}
}   // namespace f4m_1411afb40

// @f4 0x1411afb90
namespace f4m_1411afb90 {
// Three floats copied as a block.
struct FUN_1411afb90_Point
{
    uint32_t x, y, z; // float bits
};

// Reasoned: copies the point at 0x3c out; returns true.
struct FUN_1411afb90_Object
{
    bool FUN_1411afb90(FUN_1411afb90_Point* out) const;

    uint8_t             unk00[0x3c];
    FUN_1411afb90_Point point; // 0x3c
};

bool FUN_1411afb90_Object::FUN_1411afb90(FUN_1411afb90_Point* out) const
{
    *out = point;
    return true;
}
}   // namespace f4m_1411afb90

// @f4 0x1411afbb0
namespace f4m_1411afbb0 {
extern void FUN_141b10470(uint32_t* hash, const char* string, int unk1, int unk2);
extern uint32_t DAT_145ada064;
extern uint32_t DAT_145ada060;

// the path request's data ahead of its goal policy base.  src: reasoned
struct CombatPathRequestData_1411afbb0 {
    char data[0x1d0];
};

// the goal policy base subobject.  src: reasoned (named by the type string below)
struct CombatPathingGoalPolicy_1411afbb0 {
    uint32_t unk00;
};

struct CombatPathRequest_1411afbb0 : CombatPathRequestData_1411afbb0, CombatPathingGoalPolicy_1411afbb0 {
};

// src: reasoned name (returns the "CombatPathingGoalPolicyInvestigateLocation" base when asked for that type id)
CombatPathingGoalPolicy_1411afbb0* GetGoalPolicy_1411afbb0(CombatPathRequest_1411afbb0* request, uint32_t typeID)
{
    if (!(DAT_145ada064 & 1)) {
        DAT_145ada064 |= 1;
        uint32_t hash = 0;
        FUN_141b10470(&hash, "CombatPathingGoalPolicyInvestigateLocation", 0, 0);
        DAT_145ada060 = hash;
    }
    CombatPathingGoalPolicy_1411afbb0* policy = 0;
    if (DAT_145ada060 == typeID) policy = request;
    return policy;
}
}   // namespace f4m_1411afbb0

// @f4 0x1411afc30
namespace f4m_1411afc30 {
extern void FUN_141b10470(uint32_t* hash, const char* string, int unk1, int unk2);
extern uint32_t DAT_145ada064;
extern uint32_t DAT_145ada060;

// the path request's data ahead of its goal policy base.  src: reasoned
struct CombatPathRequestData_1411afc30 {
    char data[0x1d0];
};

// the goal policy base subobject.  src: reasoned (named by the type string below)
struct CombatPathingGoalPolicy_1411afc30 {
    uint32_t unk00;
};

struct CombatPathRequest_1411afc30 : CombatPathRequestData_1411afc30, CombatPathingGoalPolicy_1411afc30 {
};

// src: reasoned name (returns the "CombatPathingGoalPolicyInvestigateLocation" base when asked for that type id)
CombatPathingGoalPolicy_1411afc30* GetGoalPolicy_1411afc30(CombatPathRequest_1411afc30* request, uint32_t typeID)
{
    if (!(DAT_145ada064 & 1)) {
        DAT_145ada064 |= 1;
        uint32_t hash = 0;
        FUN_141b10470(&hash, "CombatPathingGoalPolicyInvestigateLocation", 0, 0);
        DAT_145ada060 = hash;
    }
    CombatPathingGoalPolicy_1411afc30* policy = 0;
    if (DAT_145ada060 == typeID) policy = request;
    return policy;
}
}   // namespace f4m_1411afc30

// @f4 0x1411afcb0
namespace f4m_1411afcb0 {
// src: reasoned name
extern "C" uint32_t DAT_145ada04c;
extern "C" uint32_t DAT_145ada048;

// src: reasoned name
extern "C" void FUN_141b10470(uint32_t* result, const char* name, uint32_t flags, uint32_t extra);

// The combat pathing object.  src: reasoned name
struct PathingObject {
    char pad00[0x1d0];
};

// Returns the search goal attached to the object, when the policy id matches.
void* FUN_1411afcb0(PathingObject* self, uint32_t type)
{
    if ((DAT_145ada04c & 1) == 0) {
        DAT_145ada04c |= 1;
        uint32_t id = 0;
        FUN_141b10470(&id, "CombatPathingGoalPolicySearch", 0, 0);
        DAT_145ada048 = id;
    }

    if (DAT_145ada048 != type || self == NULL)
        return NULL;

    return (char*)self + 0x1d0;
}
}   // namespace f4m_1411afcb0

// @f4 0x1411afd30
namespace f4m_1411afd30 {
// CombatNavmeshSearchT<CombatPathingGoalPolicySearch,CombatPathingSearchPolicyStandard>::GetGoalPolicy  // src: PDB 1.10.155

struct CombatPathingGoalPolicySearch;  // src: PDB 1.10.155

struct CombatNavmeshSearchT  // src: PDB 1.10.155
{
    char pad[0x1d0];
};

extern const char DAT_142d74fc8[];  // "CombatPathingGoalPolicySearch"
extern unsigned DAT_145ada048;
extern unsigned DAT_145ada04c;

unsigned __fastcall FUN_141b10470(unsigned *crcOut, const char *str, unsigned flags, unsigned seed);  // BSCRC32::GenerateCRC  // src: PDB 1.10.155

CombatPathingGoalPolicySearch* __fastcall FUN_1411afd30(CombatNavmeshSearchT *self, unsigned int auiType)
{
    unsigned int v4;
    if ((DAT_145ada04c & 1) == 0)
    {
        unsigned int auiTypea = 0;
        DAT_145ada04c |= 1u;
        FUN_141b10470(&auiTypea, DAT_142d74fc8, 0, 0);
        v4 = auiTypea;
        DAT_145ada048 = auiTypea;
    }
    else
    {
        v4 = DAT_145ada048;
    }
    if (v4 == auiType && self != nullptr)
        return (CombatPathingGoalPolicySearch*)((char*)self + 0x1d0);
    else
        return nullptr;
}
}   // namespace f4m_1411afd30

// @f4 0x1411afdb0
namespace f4m_1411afdb0 {
extern void FUN_141b10470(uint32_t* hash, const char* string, int unk1, int unk2);
extern uint32_t DAT_145ada05c;
extern uint32_t DAT_145ada058;

// the path request's data ahead of its goal policy base.  src: reasoned
struct CombatPathRequestData_1411afdb0 {
    char data[0x1d0];
};

// the goal policy base subobject.  src: reasoned (named by the type string below)
struct CombatPathingGoalPolicy_1411afdb0 {
    uint32_t unk00;
};

struct CombatPathRequest_1411afdb0 : CombatPathRequestData_1411afdb0, CombatPathingGoalPolicy_1411afdb0 {
};

// src: reasoned name (returns the "CombatPathingGoalPolicySearchWander" base when asked for that type id)
CombatPathingGoalPolicy_1411afdb0* GetGoalPolicy_1411afdb0(CombatPathRequest_1411afdb0* request, uint32_t typeID)
{
    if (!(DAT_145ada05c & 1)) {
        DAT_145ada05c |= 1;
        uint32_t hash = 0;
        FUN_141b10470(&hash, "CombatPathingGoalPolicySearchWander", 0, 0);
        DAT_145ada058 = hash;
    }
    CombatPathingGoalPolicy_1411afdb0* policy = 0;
    if (DAT_145ada058 == typeID) policy = request;
    return policy;
}
}   // namespace f4m_1411afdb0

// @f4 0x1411afe30
namespace f4m_1411afe30 {
extern void FUN_141b10470(uint32_t* hash, const char* string, int unk1, int unk2);
extern uint32_t DAT_145ada05c;
extern uint32_t DAT_145ada058;

// the path request's data ahead of its goal policy base.  src: reasoned
struct CombatPathRequestData_1411afe30 {
    char data[0x1d0];
};

// the goal policy base subobject.  src: reasoned (named by the type string below)
struct CombatPathingGoalPolicy_1411afe30 {
    uint32_t unk00;
};

struct CombatPathRequest_1411afe30 : CombatPathRequestData_1411afe30, CombatPathingGoalPolicy_1411afe30 {
};

// src: reasoned name (returns the "CombatPathingGoalPolicySearchWander" base when asked for that type id)
CombatPathingGoalPolicy_1411afe30* GetGoalPolicy_1411afe30(CombatPathRequest_1411afe30* request, uint32_t typeID)
{
    if (!(DAT_145ada05c & 1)) {
        DAT_145ada05c |= 1;
        uint32_t hash = 0;
        FUN_141b10470(&hash, "CombatPathingGoalPolicySearchWander", 0, 0);
        DAT_145ada058 = hash;
    }
    CombatPathingGoalPolicy_1411afe30* policy = 0;
    if (DAT_145ada058 == typeID) policy = request;
    return policy;
}
}   // namespace f4m_1411afe30

// @f4 0x1411affa0
namespace f4m_1411affa0 {
struct Object
{
    uint8_t pad0[0x18];
    int field;
};

Object* FUN_1411b5f90();

int FUN_1411affa0()
{
    Object* obj = FUN_1411b5f90();
    return obj->field;
}
}   // namespace f4m_1411affa0

// @f4 0x1411affc0
namespace f4m_1411affc0 {
struct Entry_1411affc0
{
    char pad00[6];
    uint16_t slots[3];      // 0x06
    char pad0c[12];
};

struct Table_1411affc0
{
    char pad00[0x28];
    Entry_1411affc0* entries;   // 0x28

    uint32_t FUN_1411affc0(uint16_t index);
};

uint32_t Table_1411affc0::FUN_1411affc0(uint16_t index)
{
    uint8_t count = 0;
    const uint16_t* p = entries[index].slots;
    for (uint64_t n = 3; n != 0; --n, ++p)
        if (*p != 0xffff) ++count;
    return count;
}
}   // namespace f4m_1411affc0
