// src/f4staging/f4blk_141220000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141222050
namespace f4m_141222050 {
extern uint32_t DAT_145a594f8;
extern uint32_t DAT_145a594fc;
extern uint32_t DAT_145ada040;
extern uint32_t DAT_145ada044;
extern uint32_t DAT_145adaad0;
extern uint32_t DAT_145adaad4;

uint32_t FUN_140872020();
uint32_t FUN_14108a550(const char*);

uint32_t FUN_141222050()
{
    if ((DAT_145adaad4 & 1) == 0) {
        DAT_145adaad4 |= 1;
        if ((DAT_145ada044 & 1) == 0) {
            DAT_145ada044 |= 1;
            DAT_145ada040 = FUN_14108a550("CombatPathRequestRotatePath");
        }
        uint32_t value = DAT_145ada040;
        if ((DAT_145a594fc & 1) == 0) {
            DAT_145a594fc |= 1;
            DAT_145a594f8 = FUN_14108a550("CombatPathDestinationLocation");
        }
        uint32_t value2 = DAT_145a594f8;
        DAT_145adaad0 = FUN_140872020() ^ value2 ^ value;
    }
    return DAT_145adaad0;
}
}   // namespace f4m_141222050

// @f4 0x141222100
namespace f4m_141222100 {
extern const char DAT_142d08fa8[];  // "CombatPathDestinationActor"
extern const char DAT_142d7ab10[];  // "CombatPathRequestStandard"
extern unsigned DAT_145a59500;
extern unsigned DAT_145a59504;
extern unsigned DAT_145ada940;
extern unsigned DAT_145ada944;
extern unsigned DAT_145adaa10;
extern unsigned DAT_145adaa14;

extern unsigned int FUN_14108a550(const char* name);  // CombatObjectBase::GenerateClassType
extern unsigned int FUN_140872020();  // CombatSharedPathT<CombatCoveredPath>::GetClassType

// CombatPathT<CombatSharedPathT<CombatCoveredPath>,CombatPathRequestStandard,CombatPathDestinationActor>::GetClassType  // src: PDB 1.10.155
unsigned int FUN_141222100()
{
    if ((DAT_145adaa14 & 1u) == 0)
    {
        DAT_145adaa14 |= 1u;
        unsigned int classType;
        if ((DAT_145ada944 & 1u) == 0)
        {
            DAT_145ada944 |= 1u;
            classType = FUN_14108a550(DAT_142d7ab10);
            DAT_145ada940 = classType;
        }
        else
        {
            classType = DAT_145ada940;
        }
        unsigned int v1;
        if ((DAT_145a59504 & 1u) == 0)
        {
            DAT_145a59504 |= 1u;
            v1 = FUN_14108a550(DAT_142d08fa8);
            DAT_145a59500 = v1;
        }
        else
        {
            v1 = DAT_145a59500;
        }
        unsigned int result = classType ^ v1 ^ FUN_140872020();
        DAT_145adaa10 = result;
        return result;
    }
    return DAT_145adaa10;
}
}   // namespace f4m_141222100

// @f4 0x1412221b0
namespace f4m_1412221b0 {
extern uint32_t DAT_145a594f8;
extern uint32_t DAT_145a594fc;
extern uint32_t DAT_145ada940;
extern uint32_t DAT_145ada944;
extern uint32_t DAT_145ada9d0;
extern uint32_t DAT_145ada9d4;

uint32_t FUN_140872020();
uint32_t FUN_14108a550(const char*);

uint32_t FUN_1412221b0()
{
    if ((DAT_145ada9d4 & 1) == 0) {
        DAT_145ada9d4 |= 1;
        if ((DAT_145ada944 & 1) == 0) {
            DAT_145ada944 |= 1;
            DAT_145ada940 = FUN_14108a550("CombatPathRequestStandard");
        }
        uint32_t value = DAT_145ada940;
        if ((DAT_145a594fc & 1) == 0) {
            DAT_145a594fc |= 1;
            DAT_145a594f8 = FUN_14108a550("CombatPathDestinationLocation");
        }
        uint32_t value2 = DAT_145a594f8;
        DAT_145ada9d0 = FUN_140872020() ^ value2 ^ value;
    }
    return DAT_145ada9d0;
}
}   // namespace f4m_1412221b0

// @f4 0x141222260
namespace f4m_141222260 {
extern uint32_t DAT_145ada990;
extern uint32_t DAT_145ada994;
extern uint32_t DAT_145ada940;
extern uint32_t DAT_145ada944;
extern uint32_t DAT_145ada9f0;
extern uint32_t DAT_145ada9f4;

uint32_t FUN_140872020();
uint32_t FUN_14108a550(const char*);

uint32_t FUN_141222260()
{
    if ((DAT_145ada9f4 & 1) == 0) {
        DAT_145ada9f4 |= 1;
        if ((DAT_145ada944 & 1) == 0) {
            DAT_145ada944 |= 1;
            DAT_145ada940 = FUN_14108a550("CombatPathRequestStandard");
        }
        uint32_t value = DAT_145ada940;
        if ((DAT_145ada994 & 1) == 0) {
            DAT_145ada994 |= 1;
            DAT_145ada990 = FUN_14108a550("CombatPathDestinationRef");
        }
        uint32_t value2 = DAT_145ada990;
        DAT_145ada9f0 = FUN_140872020() ^ value2 ^ value;
    }
    return DAT_145ada9f0;
}
}   // namespace f4m_141222260

// @f4 0x141222310
namespace f4m_141222310 {
extern uint32_t DAT_145a594f8;
extern uint32_t DAT_145a594fc;
extern uint32_t DAT_145ada958;
extern uint32_t DAT_145ada95c;
extern uint32_t DAT_145adaab0;
extern uint32_t DAT_145adaab4;

uint32_t FUN_140872020();
uint32_t FUN_14108a550(const char*);

uint32_t FUN_141222310()
{
    if ((DAT_145adaab4 & 1) == 0) {
        DAT_145adaab4 |= 1;
        if ((DAT_145ada95c & 1) == 0) {
            DAT_145ada95c |= 1;
            DAT_145ada958 = FUN_14108a550("CombatPathRequestStraightPath");
        }
        uint32_t value = DAT_145ada958;
        if ((DAT_145a594fc & 1) == 0) {
            DAT_145a594fc |= 1;
            DAT_145a594f8 = FUN_14108a550("CombatPathDestinationLocation");
        }
        uint32_t value2 = DAT_145a594f8;
        DAT_145adaab0 = FUN_140872020() ^ value2 ^ value;
    }
    return DAT_145adaab0;
}
}   // namespace f4m_141222310

// @f4 0x1412223c0
namespace f4m_1412223c0 {
extern uint32_t DAT_145ada988;
extern uint32_t DAT_145ada98c;
extern uint32_t DAT_145ada950;
extern uint32_t DAT_145ada954;
extern uint32_t DAT_145adaa70;
extern uint32_t DAT_145adaa74;

uint32_t FUN_140872020();
uint32_t FUN_14108a550(const char*);

uint32_t FUN_1412223c0()
{
    if ((DAT_145adaa74 & 1) == 0) {
        DAT_145adaa74 |= 1;
        if ((DAT_145ada954 & 1) == 0) {
            DAT_145ada954 |= 1;
            DAT_145ada950 = FUN_14108a550("CombatPathRequestWeightedMultiGoal");
        }
        uint32_t value = DAT_145ada950;
        if ((DAT_145ada98c & 1) == 0) {
            DAT_145ada98c |= 1;
            DAT_145ada988 = FUN_14108a550("CombatPathDestinationLocations");
        }
        uint32_t value2 = DAT_145ada988;
        DAT_145adaa70 = FUN_140872020() ^ value2 ^ value;
    }
    return DAT_145adaa70;
}
}   // namespace f4m_1412223c0

// @f4 0x141222470
namespace f4m_141222470 {
extern uint32_t DAT_145ada998;
extern uint32_t DAT_145ada99c;
extern uint32_t DAT_145ada950;
extern uint32_t DAT_145ada954;
extern uint32_t DAT_145adaa90;
extern uint32_t DAT_145adaa94;

uint32_t FUN_140872020();
uint32_t FUN_14108a550(const char*);

uint32_t FUN_141222470()
{
    if ((DAT_145adaa94 & 1) == 0) {
        DAT_145adaa94 |= 1;
        if ((DAT_145ada954 & 1) == 0) {
            DAT_145ada954 |= 1;
            DAT_145ada950 = FUN_14108a550("CombatPathRequestWeightedMultiGoal");
        }
        uint32_t value = DAT_145ada950;
        if ((DAT_145ada99c & 1) == 0) {
            DAT_145ada99c |= 1;
            DAT_145ada998 = FUN_14108a550("CombatPathDestinationRefs");
        }
        uint32_t value2 = DAT_145ada998;
        DAT_145adaa90 = FUN_140872020() ^ value2 ^ value;
    }
    return DAT_145adaa90;
}
}   // namespace f4m_141222470

// @f4 0x141222520
namespace f4m_141222520 {

extern uint32_t DAT_145adabdc;
extern uint32_t DAT_145adabd8;
extern uint32_t DAT_145ada9a4;
extern uint32_t DAT_145ada9a0;

uint32_t FUN_14108a550(const char* name);
uint32_t FUN_1412218b0();
uint32_t FUN_1408720a0();

// Lazily computes and caches a combined identifier.
uint32_t FUN_141222520()
{
    if ((DAT_145adabdc & 1) == 0) {
        DAT_145adabdc |= 1;
        if ((DAT_145ada9a4 & 1) == 0) {
            DAT_145ada9a4 |= 1;
            DAT_145ada9a0 = FUN_14108a550("CombatPathDestinationFollowActor");
        }
        uint32_t base = DAT_145ada9a0;
        uint32_t id = FUN_1412218b0() ^ FUN_1408720a0() ^ base;
        DAT_145adabd8 = id;
        return id;
    }
    return DAT_145adabd8;
}
}   // namespace f4m_141222520

// @f4 0x1412225b0
namespace f4m_1412225b0 {
extern uint32_t DAT_145a59500;
extern uint32_t DAT_145a59504;
extern uint32_t DAT_145ada960;
extern uint32_t DAT_145ada964;
extern uint32_t DAT_145adab28;
extern uint32_t DAT_145adab2c;

uint32_t FUN_1408720a0();
uint32_t FUN_14108a550(const char*);

uint32_t FUN_1412225b0()
{
    if ((DAT_145adab2c & 1) == 0) {
        DAT_145adab2c |= 1;
        if ((DAT_145ada964 & 1) == 0) {
            DAT_145ada964 |= 1;
            DAT_145ada960 = FUN_14108a550("CombatPathRequestFlight");
        }
        uint32_t value = DAT_145ada960;
        if ((DAT_145a59504 & 1) == 0) {
            DAT_145a59504 |= 1;
            DAT_145a59500 = FUN_14108a550("CombatPathDestinationActor");
        }
        uint32_t value2 = DAT_145a59500;
        DAT_145adab28 = FUN_1408720a0() ^ value2 ^ value;
    }
    return DAT_145adab28;
}
}   // namespace f4m_1412225b0

// @f4 0x141222660
namespace f4m_141222660 {
extern uint32_t DAT_145a594f8;
extern uint32_t DAT_145a594fc;
extern uint32_t DAT_145ada960;
extern uint32_t DAT_145ada964;
extern uint32_t DAT_145adaae8;
extern uint32_t DAT_145adaaec;

uint32_t FUN_1408720a0();
uint32_t FUN_14108a550(const char*);

uint32_t FUN_141222660()
{
    if ((DAT_145adaaec & 1) == 0) {
        DAT_145adaaec |= 1;
        if ((DAT_145ada964 & 1) == 0) {
            DAT_145ada964 |= 1;
            DAT_145ada960 = FUN_14108a550("CombatPathRequestFlight");
        }
        uint32_t value = DAT_145ada960;
        if ((DAT_145a594fc & 1) == 0) {
            DAT_145a594fc |= 1;
            DAT_145a594f8 = FUN_14108a550("CombatPathDestinationLocation");
        }
        uint32_t value2 = DAT_145a594f8;
        DAT_145adaae8 = FUN_1408720a0() ^ value2 ^ value;
    }
    return DAT_145adaae8;
}
}   // namespace f4m_141222660

// @f4 0x141222710
namespace f4m_141222710 {
extern uint32_t DAT_145ada990;
extern uint32_t DAT_145ada994;
extern uint32_t DAT_145ada960;
extern uint32_t DAT_145ada964;
extern uint32_t DAT_145adab08;
extern uint32_t DAT_145adab0c;

uint32_t FUN_1408720a0();
uint32_t FUN_14108a550(const char*);

uint32_t FUN_141222710()
{
    if ((DAT_145adab0c & 1) == 0) {
        DAT_145adab0c |= 1;
        if ((DAT_145ada964 & 1) == 0) {
            DAT_145ada964 |= 1;
            DAT_145ada960 = FUN_14108a550("CombatPathRequestFlight");
        }
        uint32_t value = DAT_145ada960;
        if ((DAT_145ada994 & 1) == 0) {
            DAT_145ada994 |= 1;
            DAT_145ada990 = FUN_14108a550("CombatPathDestinationRef");
        }
        uint32_t value2 = DAT_145ada990;
        DAT_145adab08 = FUN_1408720a0() ^ value2 ^ value;
    }
    return DAT_145adab08;
}
}   // namespace f4m_141222710

// @f4 0x1412227c0
namespace f4m_1412227c0 {
extern uint32_t DAT_145a5ce30;
extern uint32_t DAT_145a5ce34;
extern uint32_t DAT_145ada980;
extern uint32_t DAT_145ada984;
extern uint32_t DAT_145adaba8;
extern uint32_t DAT_145adabac;

uint32_t FUN_1408720a0();
uint32_t FUN_14108a550(const char*);

uint32_t FUN_1412227c0()
{
    if ((DAT_145adabac & 1) == 0) {
        DAT_145adabac |= 1;
        if ((DAT_145ada984 & 1) == 0) {
            DAT_145ada984 |= 1;
            DAT_145ada980 = FUN_14108a550("CombatPathRequestFlyingAttack");
        }
        uint32_t value = DAT_145ada980;
        if ((DAT_145a5ce34 & 1) == 0) {
            DAT_145a5ce34 |= 1;
            DAT_145a5ce30 = FUN_14108a550("CombatPathDestinationNone");
        }
        uint32_t value2 = DAT_145a5ce30;
        DAT_145adaba8 = FUN_1408720a0() ^ value2 ^ value;
    }
    return DAT_145adaba8;
}
}   // namespace f4m_1412227c0

// @f4 0x141222870
namespace f4m_141222870 {
extern uint32_t DAT_145a5ce30;
extern uint32_t DAT_145a5ce34;
extern uint32_t DAT_145ada978;
extern uint32_t DAT_145ada97c;
extern uint32_t DAT_145adab88;
extern uint32_t DAT_145adab8c;

uint32_t FUN_1408720a0();
uint32_t FUN_14108a550(const char*);

uint32_t FUN_141222870()
{
    if ((DAT_145adab8c & 1) == 0) {
        DAT_145adab8c |= 1;
        if ((DAT_145ada97c & 1) == 0) {
            DAT_145ada97c |= 1;
            DAT_145ada978 = FUN_14108a550("CombatPathRequestHover");
        }
        uint32_t value = DAT_145ada978;
        if ((DAT_145a5ce34 & 1) == 0) {
            DAT_145a5ce34 |= 1;
            DAT_145a5ce30 = FUN_14108a550("CombatPathDestinationNone");
        }
        uint32_t value2 = DAT_145a5ce30;
        DAT_145adab88 = FUN_1408720a0() ^ value2 ^ value;
    }
    return DAT_145adab88;
}
}   // namespace f4m_141222870

// @f4 0x141222920
namespace f4m_141222920 {
extern uint32_t DAT_145a594f8;
extern uint32_t DAT_145a594fc;
extern uint32_t DAT_145ada970;
extern uint32_t DAT_145ada974;
extern uint32_t DAT_145adab68;
extern uint32_t DAT_145adab6c;

uint32_t FUN_1408720a0();
uint32_t FUN_14108a550(const char*);

uint32_t FUN_141222920()
{
    if ((DAT_145adab6c & 1) == 0) {
        DAT_145adab6c |= 1;
        if ((DAT_145ada974 & 1) == 0) {
            DAT_145ada974 |= 1;
            DAT_145ada970 = FUN_14108a550("CombatPathRequestLanding");
        }
        uint32_t value = DAT_145ada970;
        if ((DAT_145a594fc & 1) == 0) {
            DAT_145a594fc |= 1;
            DAT_145a594f8 = FUN_14108a550("CombatPathDestinationLocation");
        }
        uint32_t value2 = DAT_145a594f8;
        DAT_145adab68 = FUN_1408720a0() ^ value2 ^ value;
    }
    return DAT_145adab68;
}
}   // namespace f4m_141222920

// @f4 0x1412229d0
namespace f4m_1412229d0 {
extern uint32_t DAT_145ada988;
extern uint32_t DAT_145ada98c;
extern uint32_t DAT_145ada948;
extern uint32_t DAT_145ada94c;
extern uint32_t DAT_145adaa28;
extern uint32_t DAT_145adaa2c;

uint32_t FUN_1408720a0();
uint32_t FUN_14108a550(const char*);

uint32_t FUN_1412229d0()
{
    if ((DAT_145adaa2c & 1) == 0) {
        DAT_145adaa2c |= 1;
        if ((DAT_145ada94c & 1) == 0) {
            DAT_145ada94c |= 1;
            DAT_145ada948 = FUN_14108a550("CombatPathRequestMultiGoal");
        }
        uint32_t value = DAT_145ada948;
        if ((DAT_145ada98c & 1) == 0) {
            DAT_145ada98c |= 1;
            DAT_145ada988 = FUN_14108a550("CombatPathDestinationLocations");
        }
        uint32_t value2 = DAT_145ada988;
        DAT_145adaa28 = FUN_1408720a0() ^ value2 ^ value;
    }
    return DAT_145adaa28;
}
}   // namespace f4m_1412229d0

// @f4 0x141222a80
namespace f4m_141222a80 {
extern uint32_t DAT_145ada998;
extern uint32_t DAT_145ada99c;
extern uint32_t DAT_145ada948;
extern uint32_t DAT_145ada94c;
extern uint32_t DAT_145adaa48;
extern uint32_t DAT_145adaa4c;

uint32_t FUN_1408720a0();
uint32_t FUN_14108a550(const char*);

uint32_t FUN_141222a80()
{
    if ((DAT_145adaa4c & 1) == 0) {
        DAT_145adaa4c |= 1;
        if ((DAT_145ada94c & 1) == 0) {
            DAT_145ada94c |= 1;
            DAT_145ada948 = FUN_14108a550("CombatPathRequestMultiGoal");
        }
        uint32_t value = DAT_145ada948;
        if ((DAT_145ada99c & 1) == 0) {
            DAT_145ada99c |= 1;
            DAT_145ada998 = FUN_14108a550("CombatPathDestinationRefs");
        }
        uint32_t value2 = DAT_145ada998;
        DAT_145adaa48 = FUN_1408720a0() ^ value2 ^ value;
    }
    return DAT_145adaa48;
}
}   // namespace f4m_141222a80

// @f4 0x141222b30
namespace f4m_141222b30 {
extern uint32_t DAT_145a594f8;
extern uint32_t DAT_145a594fc;
extern uint32_t DAT_145ada968;
extern uint32_t DAT_145ada96c;
extern uint32_t DAT_145adab48;
extern uint32_t DAT_145adab4c;

uint32_t FUN_1408720a0();
uint32_t FUN_14108a550(const char*);

uint32_t FUN_141222b30()
{
    if ((DAT_145adab4c & 1) == 0) {
        DAT_145adab4c |= 1;
        if ((DAT_145ada96c & 1) == 0) {
            DAT_145ada96c |= 1;
            DAT_145ada968 = FUN_14108a550("CombatPathRequestOrbit");
        }
        uint32_t value = DAT_145ada968;
        if ((DAT_145a594fc & 1) == 0) {
            DAT_145a594fc |= 1;
            DAT_145a594f8 = FUN_14108a550("CombatPathDestinationLocation");
        }
        uint32_t value2 = DAT_145a594f8;
        DAT_145adab48 = FUN_1408720a0() ^ value2 ^ value;
    }
    return DAT_145adab48;
}
}   // namespace f4m_141222b30

// @f4 0x141222be0
namespace f4m_141222be0 {
extern uint32_t DAT_145a594f8;
extern uint32_t DAT_145a594fc;
extern uint32_t DAT_145ada040;
extern uint32_t DAT_145ada044;
extern uint32_t DAT_145adaac8;
extern uint32_t DAT_145adaacc;

uint32_t FUN_1408720a0();
uint32_t FUN_14108a550(const char*);

uint32_t FUN_141222be0()
{
    if ((DAT_145adaacc & 1) == 0) {
        DAT_145adaacc |= 1;
        if ((DAT_145ada044 & 1) == 0) {
            DAT_145ada044 |= 1;
            DAT_145ada040 = FUN_14108a550("CombatPathRequestRotatePath");
        }
        uint32_t value = DAT_145ada040;
        if ((DAT_145a594fc & 1) == 0) {
            DAT_145a594fc |= 1;
            DAT_145a594f8 = FUN_14108a550("CombatPathDestinationLocation");
        }
        uint32_t value2 = DAT_145a594f8;
        DAT_145adaac8 = FUN_1408720a0() ^ value2 ^ value;
    }
    return DAT_145adaac8;
}
}   // namespace f4m_141222be0

// @f4 0x141222c90
namespace f4m_141222c90 {
extern uint32_t DAT_145adaa0c;
extern uint32_t DAT_145adaa08;
extern uint32_t DAT_145ada944;
extern uint32_t DAT_145ada940;
extern uint32_t DAT_145a59504;
extern uint32_t DAT_145a59500;

uint32_t FUN_14108a550(const char* name);
uint32_t FUN_1408720a0();

inline uint32_t GetTypeId(uint32_t& guard, uint32_t& cachedId, const char* name)
{
    if (!(guard & 1))
    {
        guard |= 1;
        cachedId = FUN_14108a550(name);
    }
    return cachedId;
}

uint32_t FUN_141222c90()
{
    if (!(DAT_145adaa0c & 1))
    {
        DAT_145adaa0c |= 1;
        const uint32_t requestId = GetTypeId(DAT_145ada944, DAT_145ada940, "CombatPathRequestStandard");
        const uint32_t destinationId = GetTypeId(DAT_145a59504, DAT_145a59500, "CombatPathDestinationActor");
        DAT_145adaa08 = FUN_1408720a0() ^ destinationId ^ requestId;
    }
    return DAT_145adaa08;
}
}   // namespace f4m_141222c90

// @f4 0x141222d40
namespace f4m_141222d40 {
extern uint32_t DAT_145a594f8;
extern uint32_t DAT_145a594fc;
extern uint32_t DAT_145ada940;
extern uint32_t DAT_145ada944;
extern uint32_t DAT_145ada9c8;
extern uint32_t DAT_145ada9cc;

uint32_t FUN_1408720a0();
uint32_t FUN_14108a550(const char*);

uint32_t FUN_141222d40()
{
    if ((DAT_145ada9cc & 1) == 0) {
        DAT_145ada9cc |= 1;
        if ((DAT_145ada944 & 1) == 0) {
            DAT_145ada944 |= 1;
            DAT_145ada940 = FUN_14108a550("CombatPathRequestStandard");
        }
        uint32_t value = DAT_145ada940;
        if ((DAT_145a594fc & 1) == 0) {
            DAT_145a594fc |= 1;
            DAT_145a594f8 = FUN_14108a550("CombatPathDestinationLocation");
        }
        uint32_t value2 = DAT_145a594f8;
        DAT_145ada9c8 = FUN_1408720a0() ^ value2 ^ value;
    }
    return DAT_145ada9c8;
}
}   // namespace f4m_141222d40

// @f4 0x141222df0
namespace f4m_141222df0 {
extern uint32_t DAT_145ada990;
extern uint32_t DAT_145ada994;
extern uint32_t DAT_145ada940;
extern uint32_t DAT_145ada944;
extern uint32_t DAT_145ada9e8;
extern uint32_t DAT_145ada9ec;

uint32_t FUN_1408720a0();
uint32_t FUN_14108a550(const char*);

uint32_t FUN_141222df0()
{
    if ((DAT_145ada9ec & 1) == 0) {
        DAT_145ada9ec |= 1;
        if ((DAT_145ada944 & 1) == 0) {
            DAT_145ada944 |= 1;
            DAT_145ada940 = FUN_14108a550("CombatPathRequestStandard");
        }
        uint32_t value = DAT_145ada940;
        if ((DAT_145ada994 & 1) == 0) {
            DAT_145ada994 |= 1;
            DAT_145ada990 = FUN_14108a550("CombatPathDestinationRef");
        }
        uint32_t value2 = DAT_145ada990;
        DAT_145ada9e8 = FUN_1408720a0() ^ value2 ^ value;
    }
    return DAT_145ada9e8;
}
}   // namespace f4m_141222df0

// @f4 0x141222ea0
namespace f4m_141222ea0 {
extern uint32_t DAT_145a594f8;
extern uint32_t DAT_145a594fc;
extern uint32_t DAT_145ada958;
extern uint32_t DAT_145ada95c;
extern uint32_t DAT_145adaaa8;
extern uint32_t DAT_145adaaac;

uint32_t FUN_1408720a0();
uint32_t FUN_14108a550(const char*);

uint32_t FUN_141222ea0()
{
    if ((DAT_145adaaac & 1) == 0) {
        DAT_145adaaac |= 1;
        if ((DAT_145ada95c & 1) == 0) {
            DAT_145ada95c |= 1;
            DAT_145ada958 = FUN_14108a550("CombatPathRequestStraightPath");
        }
        uint32_t value = DAT_145ada958;
        if ((DAT_145a594fc & 1) == 0) {
            DAT_145a594fc |= 1;
            DAT_145a594f8 = FUN_14108a550("CombatPathDestinationLocation");
        }
        uint32_t value2 = DAT_145a594f8;
        DAT_145adaaa8 = FUN_1408720a0() ^ value2 ^ value;
    }
    return DAT_145adaaa8;
}
}   // namespace f4m_141222ea0

// @f4 0x141222f50
namespace f4m_141222f50 {
extern uint32_t DAT_145ada988;
extern uint32_t DAT_145ada98c;
extern uint32_t DAT_145ada950;
extern uint32_t DAT_145ada954;
extern uint32_t DAT_145adaa68;
extern uint32_t DAT_145adaa6c;

uint32_t FUN_1408720a0();
uint32_t FUN_14108a550(const char*);

uint32_t FUN_141222f50()
{
    if ((DAT_145adaa6c & 1) == 0) {
        DAT_145adaa6c |= 1;
        if ((DAT_145ada954 & 1) == 0) {
            DAT_145ada954 |= 1;
            DAT_145ada950 = FUN_14108a550("CombatPathRequestWeightedMultiGoal");
        }
        uint32_t value = DAT_145ada950;
        if ((DAT_145ada98c & 1) == 0) {
            DAT_145ada98c |= 1;
            DAT_145ada988 = FUN_14108a550("CombatPathDestinationLocations");
        }
        uint32_t value2 = DAT_145ada988;
        DAT_145adaa68 = FUN_1408720a0() ^ value2 ^ value;
    }
    return DAT_145adaa68;
}
}   // namespace f4m_141222f50
