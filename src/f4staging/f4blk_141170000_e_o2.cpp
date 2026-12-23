// src/f4staging/f4blk_141170000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14117ed50
namespace f4m_14117ed50 {
void FUN_14117cb20();

void FUN_14117ed50(void)
{
    FUN_14117cb20();
    return;
}
}   // namespace f4m_14117ed50

// @f4 0x14117ed60
namespace f4m_14117ed60 {
void FUN_14117cbb0();

void FUN_14117ed60(void)
{
    FUN_14117cbb0();
    return;
}
}   // namespace f4m_14117ed60

// @f4 0x14117ed70
namespace f4m_14117ed70 {
void FUN_14117cc40();

void FUN_14117ed70(void)
{
    FUN_14117cc40();
    return;
}
}   // namespace f4m_14117ed70

// @f4 0x14117ed80
namespace f4m_14117ed80 {
void FUN_14117ccd0();

void FUN_14117ed80(void)
{
    FUN_14117ccd0();
    return;
}
}   // namespace f4m_14117ed80

// @f4 0x14117ed90
namespace f4m_14117ed90 {
void FUN_14117cd60();

void FUN_14117ed90(void)
{
    FUN_14117cd60();
    return;
}
}   // namespace f4m_14117ed90

// @f4 0x14117eda0
namespace f4m_14117eda0 {
void FUN_14117ce10();

void FUN_14117eda0(void)
{
    FUN_14117ce10();
    return;
}
}   // namespace f4m_14117eda0

// @f4 0x14117edb0
namespace f4m_14117edb0 {
void FUN_14117cec0();

void FUN_14117edb0(void)
{
    FUN_14117cec0();
    return;
}
}   // namespace f4m_14117edb0

// @f4 0x14117edc0
namespace f4m_14117edc0 {
void FUN_14117cf70();

void FUN_14117edc0(void)
{
    FUN_14117cf70();
    return;
}
}   // namespace f4m_14117edc0

// @f4 0x14117edd0
namespace f4m_14117edd0 {
// FUN_14117edd0: the first entry in [a_begin, a_end) whose pointer at +0x08 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry_14117edd0 {
    uint64_t unk00;  // 00
    void*    value;  // 08
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty_14117edd0(const Entry_14117edd0* a_it, const Entry_14117edd0* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry_14117edd0* FUN_14117edd0(Entry_14117edd0* a_begin, Entry_14117edd0* a_end)
{
    while (IsEmpty_14117edd0(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace f4m_14117edd0

// @f4 0x14117edf0
namespace f4m_14117edf0 {
// Forward declarations
struct CombatPathT_CombatSharedPathT_CombatCoveredPath; // src: PDB 1.10.155

unsigned __fastcall FUN_14108a550(const char *aName); // CombatObjectBase::GenerateClassType // src: PDB 1.10.155

extern const char DAT_142d0e8d8[]; // "CombatPathDestinationNone"
extern unsigned DAT_145a5ce30;
extern unsigned DAT_145a5ce34;

CombatPathT_CombatSharedPathT_CombatCoveredPath *__fastcall FUN_14117edf0(
    CombatPathT_CombatSharedPathT_CombatCoveredPath *thisPtr,
    unsigned int auiType) // src: PDB 1.10.155
{
    unsigned int ClassType; // src: PDB 1.10.155

    if ((DAT_145a5ce34 & 1) == 0)
    {
        DAT_145a5ce34 |= 1u;
        ClassType = FUN_14108a550(DAT_142d0e8d8);
        DAT_145a5ce30 = ClassType;
    }
    else
    {
        ClassType = DAT_145a5ce30;
    }
    if (ClassType == auiType && thisPtr != nullptr)
        return (CombatPathT_CombatSharedPathT_CombatCoveredPath *)((char *)thisPtr + 0x108);
    else
        return nullptr;
}
}   // namespace f4m_14117edf0

// @f4 0x14117ee60
namespace f4m_14117ee60 {
extern "C" {
    extern uint32_t DAT_145a594fc;
    extern uint32_t DAT_145a594f8;
    uint32_t FUN_14108a550(const char* name);
}

struct _Base_14117ee60 {
    uint8_t unk00[0x130];
};

struct _Derived_14117ee60 : _Base_14117ee60 {
    uint32_t dummy;
};

// Looks up cached RTTI/type id for "CombatPathDestinationLocation" and casts obj with offset adjustment.
// src: reasoned name
// src: RTTI
_Derived_14117ee60* Cast_14117ee60(void* obj, uint32_t typeId) {
    uint32_t guard = DAT_145a594fc;
    uint32_t id;
    if (!(guard & 1)) {
        DAT_145a594fc = guard | 1;
        id = FUN_14108a550("CombatPathDestinationLocation");
        DAT_145a594f8 = id;
    } else {
        id = DAT_145a594f8;
    }
    return (id == typeId && obj) ? (_Derived_14117ee60*)((uint8_t*)obj + 0x130) : 0;
}
}   // namespace f4m_14117ee60

// @f4 0x14117eed0
namespace f4m_14117eed0 {
extern int DAT_145a5ce34;
extern int DAT_145a5ce30;
int FUN_14108a550(const char*);

void* FUN_14117eed0(void* a1, int a2)
{
    int& flag = DAT_145a5ce34;
    if ((flag & 1) == 0)
    {
        flag = flag | 1;
        int result = FUN_14108a550("CombatPathDestinationNone");
        DAT_145a5ce30 = result;
    }
    if (DAT_145a5ce30 == a2 && a1 != nullptr)
    {
        return static_cast<char*>(a1) + 0xd0;
    }
    return nullptr;
}
}   // namespace f4m_14117eed0

// @f4 0x14117ef40
namespace f4m_14117ef40 {
uint32_t FUN_14108a550(const char* name);

// The once-only flag and the value of the type number below.  In the game they belong to a function-local static;
// here they are named by address so that they bind to the game's own.
extern uint32_t DAT_145a594fc;
extern uint32_t DAT_145a594f8;

// The destination part of a combat path.  src: RTTI
class CombatPathDestinationLocation {
public:
    // The number that stands for this type, looked up by name the first time it is asked for.
    static uint32_t GetTypeID()
    {
        if (!(DAT_145a594fc & 1)) {
            DAT_145a594fc |= 1;
            DAT_145a594f8 = FUN_14108a550("CombatPathDestinationLocation");
        }
        return DAT_145a594f8;
    }

    uint64_t unk00;
};

// The parts of the path that come before the destination.
class CombatPathFirstParts {
public:
    virtual ~CombatPathFirstParts();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
};

// A combat path put together from its parts.  src: RTTI (CombatPathT)
class CombatPathT : public CombatPathFirstParts, public CombatPathDestinationLocation {
public:
    void* FUN_14117ef40(uint32_t typeID);
};

// Gives the path's destination part when asked for by its type number, else null.
void* CombatPathT::FUN_14117ef40(uint32_t typeID)
{
    if (CombatPathDestinationLocation::GetTypeID() == typeID) {
        return static_cast<CombatPathDestinationLocation*>(this);
    }
    return 0;
}
}   // namespace f4m_14117ef40

// @f4 0x14117efb0
namespace f4m_14117efb0 {
extern int DAT_145a5ce34;
extern int DAT_145a5ce30;
int FUN_14108a550(const char*);

void* FUN_14117efb0(void* a1, int a2)
{
    int& flag = DAT_145a5ce34;
    if ((flag & 1) == 0)
    {
        flag = flag | 1;
        int result = FUN_14108a550("CombatPathDestinationNone");
        DAT_145a5ce30 = result;
    }
    if (DAT_145a5ce30 == a2 && a1 != nullptr)
    {
        return static_cast<char*>(a1) + 0xb0;
    }
    return nullptr;
}
}   // namespace f4m_14117efb0
