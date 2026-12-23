// src/f4staging/f4blk_141220000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141223000
namespace f4m_141223000 {

extern uint32_t DAT_145ada998;
extern uint32_t DAT_145ada99c;
extern uint32_t DAT_145ada950;
extern uint32_t DAT_145ada954;
extern uint32_t DAT_145adaa88;
extern uint32_t DAT_145adaa8c;

uint32_t FUN_1408720a0();
uint32_t FUN_14108a550(const char*);

uint32_t FUN_141223000()
{
    if ((DAT_145adaa8c & 1) == 0) {
        DAT_145adaa8c |= 1;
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
        DAT_145adaa88 = FUN_1408720a0() ^ value2 ^ value;
    }
    return DAT_145adaa88;
}
}   // namespace f4m_141223000

// @f4 0x1412230b0
namespace f4m_1412230b0 {

extern uint32_t DAT_145ada9a0;
extern uint32_t DAT_145ada9a4;
extern uint32_t DAT_145a59524;
extern uint32_t DAT_145a59528;
extern uint32_t DAT_145adabd0;
extern uint32_t DAT_145adabd4;

uint32_t FUN_1412218b0();
uint32_t FUN_14108a550(const char*);

uint32_t FUN_1412230b0()
{
    if ((DAT_145adabd4 & 1) == 0) {
        DAT_145adabd4 |= 1;
        if ((DAT_145a59528 & 1) == 0) {
            DAT_145a59528 |= 1;
            DAT_145a59524 = FUN_14108a550("CombatCoveredPath");
        }
        uint32_t value = DAT_145a59524;
        if ((DAT_145ada9a4 & 1) == 0) {
            DAT_145ada9a4 |= 1;
            DAT_145ada9a0 = FUN_14108a550("CombatPathDestinationFollowActor");
        }
        uint32_t value2 = DAT_145ada9a0;
        DAT_145adabd0 = FUN_1412218b0() ^ value2 ^ value;
    }
    return DAT_145adabd0;
}
}   // namespace f4m_1412230b0

// @f4 0x141223160
namespace f4m_141223160 {
extern unsigned int FUN_14108a550(const char* name);

extern unsigned int DAT_145a59528;
extern unsigned int DAT_145a59524;
extern unsigned int DAT_145ada964;
extern unsigned int DAT_145ada960;
extern unsigned int DAT_145a59504;
extern unsigned int DAT_145a59500;
extern unsigned int DAT_145adab24;
extern unsigned int DAT_145adab20;

inline unsigned int FirstKey()
{
    if ((DAT_145a59528 & 1) == 0) {
        DAT_145a59528 |= 1;
        DAT_145a59524 = FUN_14108a550("CombatCoveredPath");
    }
    return DAT_145a59524;
}

inline unsigned int SecondKey()
{
    if ((DAT_145ada964 & 1) == 0) {
        DAT_145ada964 |= 1;
        DAT_145ada960 = FUN_14108a550("CombatPathRequestFlight");
    }
    return DAT_145ada960;
}

inline unsigned int ThirdKey()
{
    if ((DAT_145a59504 & 1) == 0) {
        DAT_145a59504 |= 1;
        DAT_145a59500 = FUN_14108a550("CombatPathDestinationActor");
    }
    return DAT_145a59500;
}

// Returns a lazily computed combined key built from three looked-up keys.
unsigned int FUN_141223160()
{
    if ((DAT_145adab24 & 1) == 0) {
        DAT_145adab24 |= 1;
        DAT_145adab20 = FirstKey() ^ SecondKey() ^ ThirdKey();
    }
    return DAT_145adab20;
}
}   // namespace f4m_141223160

// @f4 0x141223240
namespace f4m_141223240 {
extern unsigned int FUN_14108a550(const char* name);

extern unsigned int DAT_145a59528;
extern unsigned int DAT_145a59524;
extern unsigned int DAT_145ada964;
extern unsigned int DAT_145ada960;
extern unsigned int DAT_145a594fc;
extern unsigned int DAT_145a594f8;
extern unsigned int DAT_145adaae4;
extern unsigned int DAT_145adaae0;

inline unsigned int FirstKey()
{
    if ((DAT_145a59528 & 1) == 0) {
        DAT_145a59528 |= 1;
        DAT_145a59524 = FUN_14108a550("CombatCoveredPath");
    }
    return DAT_145a59524;
}

inline unsigned int SecondKey()
{
    if ((DAT_145ada964 & 1) == 0) {
        DAT_145ada964 |= 1;
        DAT_145ada960 = FUN_14108a550("CombatPathRequestFlight");
    }
    return DAT_145ada960;
}

inline unsigned int ThirdKey()
{
    if ((DAT_145a594fc & 1) == 0) {
        DAT_145a594fc |= 1;
        DAT_145a594f8 = FUN_14108a550("CombatPathDestinationLocation");
    }
    return DAT_145a594f8;
}

// Returns a lazily computed combined key built from three looked-up keys.
unsigned int FUN_141223240()
{
    if ((DAT_145adaae4 & 1) == 0) {
        DAT_145adaae4 |= 1;
        DAT_145adaae0 = FirstKey() ^ SecondKey() ^ ThirdKey();
    }
    return DAT_145adaae0;
}
}   // namespace f4m_141223240

// @f4 0x141223320
namespace f4m_141223320 {
extern unsigned int FUN_14108a550(const char* name);

extern unsigned int DAT_145a59528;
extern unsigned int DAT_145a59524;
extern unsigned int DAT_145ada964;
extern unsigned int DAT_145ada960;
extern unsigned int DAT_145ada994;
extern unsigned int DAT_145ada990;
extern unsigned int DAT_145adab04;
extern unsigned int DAT_145adab00;

inline unsigned int FirstKey()
{
    if ((DAT_145a59528 & 1) == 0) {
        DAT_145a59528 |= 1;
        DAT_145a59524 = FUN_14108a550("CombatCoveredPath");
    }
    return DAT_145a59524;
}

inline unsigned int SecondKey()
{
    if ((DAT_145ada964 & 1) == 0) {
        DAT_145ada964 |= 1;
        DAT_145ada960 = FUN_14108a550("CombatPathRequestFlight");
    }
    return DAT_145ada960;
}

inline unsigned int ThirdKey()
{
    if ((DAT_145ada994 & 1) == 0) {
        DAT_145ada994 |= 1;
        DAT_145ada990 = FUN_14108a550("CombatPathDestinationRef");
    }
    return DAT_145ada990;
}

// Returns a lazily computed combined key built from three looked-up keys.
unsigned int FUN_141223320()
{
    if ((DAT_145adab04 & 1) == 0) {
        DAT_145adab04 |= 1;
        DAT_145adab00 = FirstKey() ^ SecondKey() ^ ThirdKey();
    }
    return DAT_145adab00;
}
}   // namespace f4m_141223320

// @f4 0x141223400
namespace f4m_141223400 {
extern unsigned int FUN_14108a550(const char* name);

extern unsigned int DAT_145a59528;
extern unsigned int DAT_145a59524;
extern unsigned int DAT_145ada984;
extern unsigned int DAT_145ada980;
extern unsigned int DAT_145a5ce34;
extern unsigned int DAT_145a5ce30;
extern unsigned int DAT_145adaba4;
extern unsigned int DAT_145adaba0;

inline unsigned int FirstKey()
{
    if ((DAT_145a59528 & 1) == 0) {
        DAT_145a59528 |= 1;
        DAT_145a59524 = FUN_14108a550("CombatCoveredPath");
    }
    return DAT_145a59524;
}

inline unsigned int SecondKey()
{
    if ((DAT_145ada984 & 1) == 0) {
        DAT_145ada984 |= 1;
        DAT_145ada980 = FUN_14108a550("CombatPathRequestFlyingAttack");
    }
    return DAT_145ada980;
}

inline unsigned int ThirdKey()
{
    if ((DAT_145a5ce34 & 1) == 0) {
        DAT_145a5ce34 |= 1;
        DAT_145a5ce30 = FUN_14108a550("CombatPathDestinationNone");
    }
    return DAT_145a5ce30;
}

// Returns a lazily computed combined key built from three looked-up keys.
unsigned int FUN_141223400()
{
    if ((DAT_145adaba4 & 1) == 0) {
        DAT_145adaba4 |= 1;
        DAT_145adaba0 = FirstKey() ^ SecondKey() ^ ThirdKey();
    }
    return DAT_145adaba0;
}
}   // namespace f4m_141223400

// @f4 0x1412234e0
namespace f4m_1412234e0 {
extern unsigned int FUN_14108a550(const char* name);

extern unsigned int DAT_145a59528;
extern unsigned int DAT_145a59524;
extern unsigned int DAT_145ada97c;
extern unsigned int DAT_145ada978;
extern unsigned int DAT_145a5ce34;
extern unsigned int DAT_145a5ce30;
extern unsigned int DAT_145adab84;
extern unsigned int DAT_145adab80;

inline unsigned int FirstKey()
{
    if ((DAT_145a59528 & 1) == 0) {
        DAT_145a59528 |= 1;
        DAT_145a59524 = FUN_14108a550("CombatCoveredPath");
    }
    return DAT_145a59524;
}

inline unsigned int SecondKey()
{
    if ((DAT_145ada97c & 1) == 0) {
        DAT_145ada97c |= 1;
        DAT_145ada978 = FUN_14108a550("CombatPathRequestHover");
    }
    return DAT_145ada978;
}

inline unsigned int ThirdKey()
{
    if ((DAT_145a5ce34 & 1) == 0) {
        DAT_145a5ce34 |= 1;
        DAT_145a5ce30 = FUN_14108a550("CombatPathDestinationNone");
    }
    return DAT_145a5ce30;
}

// Returns a lazily computed combined key built from three looked-up keys.
unsigned int FUN_1412234e0()
{
    if ((DAT_145adab84 & 1) == 0) {
        DAT_145adab84 |= 1;
        DAT_145adab80 = FirstKey() ^ SecondKey() ^ ThirdKey();
    }
    return DAT_145adab80;
}
}   // namespace f4m_1412234e0

// @f4 0x1412235c0
namespace f4m_1412235c0 {
extern uint32_t DAT_145adab60;
extern uint32_t DAT_145adab64;
extern uint32_t DAT_145a59524;
extern uint32_t DAT_145a59528;
extern uint32_t DAT_145ada970;
extern uint32_t DAT_145ada974;
extern uint32_t DAT_145a594f8;
extern uint32_t DAT_145a594fc;

uint32_t FUN_14108a550(const char* typeName);

inline uint32_t GetTypeId(uint32_t& typeId, uint32_t& initialization, const char* typeName)
{
    if (!(initialization & 1))
    {
        initialization |= 1;
        return typeId = FUN_14108a550(typeName);
    }
    return typeId;
}

uint32_t FUN_1412235c0()
{
    if (!(DAT_145adab64 & 1))
    {
        DAT_145adab64 |= 1;
        const uint32_t coveredPath = GetTypeId(DAT_145a59524, DAT_145a59528, "CombatCoveredPath");
        const uint32_t landing = GetTypeId(DAT_145ada970, DAT_145ada974, "CombatPathRequestLanding");
        const uint32_t destination = GetTypeId(DAT_145a594f8, DAT_145a594fc, "CombatPathDestinationLocation");
        return DAT_145adab60 = destination ^ landing ^ coveredPath;
    }
    return DAT_145adab60;
}
}   // namespace f4m_1412235c0

// @f4 0x1412236a0
namespace f4m_1412236a0 {
uint32_t FUN_14108a550(const char* name);

extern uint32_t DAT_145adaa24;
extern uint32_t DAT_145adaa20;
extern uint32_t DAT_145a59528;
extern uint32_t DAT_145a59524;
extern uint32_t DAT_145ada94c;
extern uint32_t DAT_145ada948;
extern uint32_t DAT_145ada98c;
extern uint32_t DAT_145ada988;

// Type id of the covered path object, looked up by name once.
inline uint32_t GetCoveredPathTypeID()
{
    if (!(DAT_145a59528 & 1)) {
        DAT_145a59528 |= 1;
        DAT_145a59524 = FUN_14108a550("CombatCoveredPath");
    }
    return DAT_145a59524;
}

// Type id of the multi-goal path request, looked up by name once.
inline uint32_t GetMultiGoalRequestTypeID()
{
    if (!(DAT_145ada94c & 1)) {
        DAT_145ada94c |= 1;
        DAT_145ada948 = FUN_14108a550("CombatPathRequestMultiGoal");
    }
    return DAT_145ada948;
}

// Type id of the destination-locations path part, looked up by name once.
inline uint32_t GetDestinationLocationsTypeID()
{
    if (!(DAT_145ada98c & 1)) {
        DAT_145ada98c |= 1;
        DAT_145ada988 = FUN_14108a550("CombatPathDestinationLocations");
    }
    return DAT_145ada988;
}

// Combined type id of the covered multi-goal path, computed once from its parts.
uint32_t FUN_1412236a0()
{
    if (!(DAT_145adaa24 & 1)) {
        DAT_145adaa24 |= 1;
        DAT_145adaa20 = GetCoveredPathTypeID() ^ GetMultiGoalRequestTypeID() ^ GetDestinationLocationsTypeID();
    }
    return DAT_145adaa20;
}
}   // namespace f4m_1412236a0

// @f4 0x141223780
namespace f4m_141223780 {
extern unsigned int FUN_14108a550(const char* name);

extern unsigned int DAT_145a59528;
extern unsigned int DAT_145a59524;
extern unsigned int DAT_145ada94c;
extern unsigned int DAT_145ada948;
extern unsigned int DAT_145ada99c;
extern unsigned int DAT_145ada998;
extern unsigned int DAT_145adaa44;
extern unsigned int DAT_145adaa40;

inline unsigned int FirstKey()
{
    if ((DAT_145a59528 & 1) == 0) {
        DAT_145a59528 |= 1;
        DAT_145a59524 = FUN_14108a550("CombatCoveredPath");
    }
    return DAT_145a59524;
}

inline unsigned int SecondKey()
{
    if ((DAT_145ada94c & 1) == 0) {
        DAT_145ada94c |= 1;
        DAT_145ada948 = FUN_14108a550("CombatPathRequestMultiGoal");
    }
    return DAT_145ada948;
}

inline unsigned int ThirdKey()
{
    if ((DAT_145ada99c & 1) == 0) {
        DAT_145ada99c |= 1;
        DAT_145ada998 = FUN_14108a550("CombatPathDestinationRefs");
    }
    return DAT_145ada998;
}

// Returns a lazily computed combined key built from three looked-up keys.
unsigned int FUN_141223780()
{
    if ((DAT_145adaa44 & 1) == 0) {
        DAT_145adaa44 |= 1;
        DAT_145adaa40 = FirstKey() ^ SecondKey() ^ ThirdKey();
    }
    return DAT_145adaa40;
}
}   // namespace f4m_141223780

// @f4 0x141223860
namespace f4m_141223860 {
extern unsigned int FUN_14108a550(const char* name);

extern unsigned int DAT_145a59528;
extern unsigned int DAT_145a59524;
extern unsigned int DAT_145ada96c;
extern unsigned int DAT_145ada968;
extern unsigned int DAT_145a594fc;
extern unsigned int DAT_145a594f8;
extern unsigned int DAT_145adab44;
extern unsigned int DAT_145adab40;

inline unsigned int FirstKey()
{
    if ((DAT_145a59528 & 1) == 0) {
        DAT_145a59528 |= 1;
        DAT_145a59524 = FUN_14108a550("CombatCoveredPath");
    }
    return DAT_145a59524;
}

inline unsigned int SecondKey()
{
    if ((DAT_145ada96c & 1) == 0) {
        DAT_145ada96c |= 1;
        DAT_145ada968 = FUN_14108a550("CombatPathRequestOrbit");
    }
    return DAT_145ada968;
}

inline unsigned int ThirdKey()
{
    if ((DAT_145a594fc & 1) == 0) {
        DAT_145a594fc |= 1;
        DAT_145a594f8 = FUN_14108a550("CombatPathDestinationLocation");
    }
    return DAT_145a594f8;
}

// Returns a lazily computed combined key built from three looked-up keys.
unsigned int FUN_141223860()
{
    if ((DAT_145adab44 & 1) == 0) {
        DAT_145adab44 |= 1;
        DAT_145adab40 = FirstKey() ^ SecondKey() ^ ThirdKey();
    }
    return DAT_145adab40;
}
}   // namespace f4m_141223860

// @f4 0x141223940
namespace f4m_141223940 {
extern unsigned int FUN_14108a550(const char* name);

extern unsigned int DAT_145a59528;
extern unsigned int DAT_145a59524;
extern unsigned int DAT_145ada044;
extern unsigned int DAT_145ada040;
extern unsigned int DAT_145a594fc;
extern unsigned int DAT_145a594f8;
extern unsigned int DAT_145adaac4;
extern unsigned int DAT_145adaac0;

inline unsigned int FirstKey()
{
    if ((DAT_145a59528 & 1) == 0) {
        DAT_145a59528 |= 1;
        DAT_145a59524 = FUN_14108a550("CombatCoveredPath");
    }
    return DAT_145a59524;
}

inline unsigned int SecondKey()
{
    if ((DAT_145ada044 & 1) == 0) {
        DAT_145ada044 |= 1;
        DAT_145ada040 = FUN_14108a550("CombatPathRequestRotatePath");
    }
    return DAT_145ada040;
}

inline unsigned int ThirdKey()
{
    if ((DAT_145a594fc & 1) == 0) {
        DAT_145a594fc |= 1;
        DAT_145a594f8 = FUN_14108a550("CombatPathDestinationLocation");
    }
    return DAT_145a594f8;
}

// Returns a lazily computed combined key built from three looked-up keys.
unsigned int FUN_141223940()
{
    if ((DAT_145adaac4 & 1) == 0) {
        DAT_145adaac4 |= 1;
        DAT_145adaac0 = FirstKey() ^ SecondKey() ^ ThirdKey();
    }
    return DAT_145adaac0;
}
}   // namespace f4m_141223940

// @f4 0x141223a20
namespace f4m_141223a20 {
extern unsigned int FUN_14108a550(const char* name);

extern unsigned int DAT_145a59528;
extern unsigned int DAT_145a59524;
extern unsigned int DAT_145ada944;
extern unsigned int DAT_145ada940;
extern unsigned int DAT_145a59504;
extern unsigned int DAT_145a59500;
extern unsigned int DAT_145adaa04;
extern unsigned int DAT_145adaa00;

inline unsigned int FirstKey()
{
    if ((DAT_145a59528 & 1) == 0) {
        DAT_145a59528 |= 1;
        DAT_145a59524 = FUN_14108a550("CombatCoveredPath");
    }
    return DAT_145a59524;
}

inline unsigned int SecondKey()
{
    if ((DAT_145ada944 & 1) == 0) {
        DAT_145ada944 |= 1;
        DAT_145ada940 = FUN_14108a550("CombatPathRequestStandard");
    }
    return DAT_145ada940;
}

inline unsigned int ThirdKey()
{
    if ((DAT_145a59504 & 1) == 0) {
        DAT_145a59504 |= 1;
        DAT_145a59500 = FUN_14108a550("CombatPathDestinationActor");
    }
    return DAT_145a59500;
}

// Returns a lazily computed combined key built from three looked-up keys.
unsigned int FUN_141223a20()
{
    if ((DAT_145adaa04 & 1) == 0) {
        DAT_145adaa04 |= 1;
        DAT_145adaa00 = FirstKey() ^ SecondKey() ^ ThirdKey();
    }
    return DAT_145adaa00;
}
}   // namespace f4m_141223a20

// @f4 0x141223b00
namespace f4m_141223b00 {
extern unsigned int FUN_14108a550(const char* name);

extern unsigned int DAT_145a59528;
extern unsigned int DAT_145a59524;
extern unsigned int DAT_145ada944;
extern unsigned int DAT_145ada940;
extern unsigned int DAT_145a594fc;
extern unsigned int DAT_145a594f8;
extern unsigned int DAT_145ada9c4;
extern unsigned int DAT_145ada9c0;

inline unsigned int FirstKey()
{
    if ((DAT_145a59528 & 1) == 0) {
        DAT_145a59528 |= 1;
        DAT_145a59524 = FUN_14108a550("CombatCoveredPath");
    }
    return DAT_145a59524;
}

inline unsigned int SecondKey()
{
    if ((DAT_145ada944 & 1) == 0) {
        DAT_145ada944 |= 1;
        DAT_145ada940 = FUN_14108a550("CombatPathRequestStandard");
    }
    return DAT_145ada940;
}

inline unsigned int ThirdKey()
{
    if ((DAT_145a594fc & 1) == 0) {
        DAT_145a594fc |= 1;
        DAT_145a594f8 = FUN_14108a550("CombatPathDestinationLocation");
    }
    return DAT_145a594f8;
}

// Returns a lazily computed combined key built from three looked-up keys.
unsigned int FUN_141223b00()
{
    if ((DAT_145ada9c4 & 1) == 0) {
        DAT_145ada9c4 |= 1;
        DAT_145ada9c0 = FirstKey() ^ SecondKey() ^ ThirdKey();
    }
    return DAT_145ada9c0;
}
}   // namespace f4m_141223b00

// @f4 0x141223be0
namespace f4m_141223be0 {
extern unsigned int FUN_14108a550(const char* name);

extern unsigned int DAT_145a59528;
extern unsigned int DAT_145a59524;
extern unsigned int DAT_145ada944;
extern unsigned int DAT_145ada940;
extern unsigned int DAT_145ada994;
extern unsigned int DAT_145ada990;
extern unsigned int DAT_145ada9e4;
extern unsigned int DAT_145ada9e0;

inline unsigned int FirstKey()
{
    if ((DAT_145a59528 & 1) == 0) {
        DAT_145a59528 |= 1;
        DAT_145a59524 = FUN_14108a550("CombatCoveredPath");
    }
    return DAT_145a59524;
}

inline unsigned int SecondKey()
{
    if ((DAT_145ada944 & 1) == 0) {
        DAT_145ada944 |= 1;
        DAT_145ada940 = FUN_14108a550("CombatPathRequestStandard");
    }
    return DAT_145ada940;
}

inline unsigned int ThirdKey()
{
    if ((DAT_145ada994 & 1) == 0) {
        DAT_145ada994 |= 1;
        DAT_145ada990 = FUN_14108a550("CombatPathDestinationRef");
    }
    return DAT_145ada990;
}

// Returns a lazily computed combined key built from three looked-up keys.
unsigned int FUN_141223be0()
{
    if ((DAT_145ada9e4 & 1) == 0) {
        DAT_145ada9e4 |= 1;
        DAT_145ada9e0 = FirstKey() ^ SecondKey() ^ ThirdKey();
    }
    return DAT_145ada9e0;
}
}   // namespace f4m_141223be0

// @f4 0x141223cc0
namespace f4m_141223cc0 {
extern unsigned int FUN_14108a550(const char* name);

extern unsigned int DAT_145a59528;
extern unsigned int DAT_145a59524;
extern unsigned int DAT_145ada95c;
extern unsigned int DAT_145ada958;
extern unsigned int DAT_145a594fc;
extern unsigned int DAT_145a594f8;
extern unsigned int DAT_145adaaa4;
extern unsigned int DAT_145adaaa0;

inline unsigned int FirstKey()
{
    if ((DAT_145a59528 & 1) == 0) {
        DAT_145a59528 |= 1;
        DAT_145a59524 = FUN_14108a550("CombatCoveredPath");
    }
    return DAT_145a59524;
}

inline unsigned int SecondKey()
{
    if ((DAT_145ada95c & 1) == 0) {
        DAT_145ada95c |= 1;
        DAT_145ada958 = FUN_14108a550("CombatPathRequestStraightPath");
    }
    return DAT_145ada958;
}

inline unsigned int ThirdKey()
{
    if ((DAT_145a594fc & 1) == 0) {
        DAT_145a594fc |= 1;
        DAT_145a594f8 = FUN_14108a550("CombatPathDestinationLocation");
    }
    return DAT_145a594f8;
}

// Returns a lazily computed combined key built from three looked-up keys.
unsigned int FUN_141223cc0()
{
    if ((DAT_145adaaa4 & 1) == 0) {
        DAT_145adaaa4 |= 1;
        DAT_145adaaa0 = FirstKey() ^ SecondKey() ^ ThirdKey();
    }
    return DAT_145adaaa0;
}
}   // namespace f4m_141223cc0

// @f4 0x141223da0
namespace f4m_141223da0 {
extern unsigned int FUN_14108a550(const char* name);

extern unsigned int DAT_145a59528;
extern unsigned int DAT_145a59524;
extern unsigned int DAT_145ada954;
extern unsigned int DAT_145ada950;
extern unsigned int DAT_145ada98c;
extern unsigned int DAT_145ada988;
extern unsigned int DAT_145adaa64;
extern unsigned int DAT_145adaa60;

inline unsigned int FirstKey()
{
    if ((DAT_145a59528 & 1) == 0) {
        DAT_145a59528 |= 1;
        DAT_145a59524 = FUN_14108a550("CombatCoveredPath");
    }
    return DAT_145a59524;
}

inline unsigned int SecondKey()
{
    if ((DAT_145ada954 & 1) == 0) {
        DAT_145ada954 |= 1;
        DAT_145ada950 = FUN_14108a550("CombatPathRequestWeightedMultiGoal");
    }
    return DAT_145ada950;
}

inline unsigned int ThirdKey()
{
    if ((DAT_145ada98c & 1) == 0) {
        DAT_145ada98c |= 1;
        DAT_145ada988 = FUN_14108a550("CombatPathDestinationLocations");
    }
    return DAT_145ada988;
}

// Returns a lazily computed combined key built from three looked-up keys.
unsigned int FUN_141223da0()
{
    if ((DAT_145adaa64 & 1) == 0) {
        DAT_145adaa64 |= 1;
        DAT_145adaa60 = FirstKey() ^ SecondKey() ^ ThirdKey();
    }
    return DAT_145adaa60;
}
}   // namespace f4m_141223da0

// @f4 0x141223e80
namespace f4m_141223e80 {
extern unsigned int FUN_14108a550(const char* name);

extern unsigned int DAT_145a59528;
extern unsigned int DAT_145a59524;
extern unsigned int DAT_145ada954;
extern unsigned int DAT_145ada950;
extern unsigned int DAT_145ada99c;
extern unsigned int DAT_145ada998;
extern unsigned int DAT_145adaa84;
extern unsigned int DAT_145adaa80;

inline unsigned int FirstKey()
{
    if ((DAT_145a59528 & 1) == 0) {
        DAT_145a59528 |= 1;
        DAT_145a59524 = FUN_14108a550("CombatCoveredPath");
    }
    return DAT_145a59524;
}

inline unsigned int SecondKey()
{
    if ((DAT_145ada954 & 1) == 0) {
        DAT_145ada954 |= 1;
        DAT_145ada950 = FUN_14108a550("CombatPathRequestWeightedMultiGoal");
    }
    return DAT_145ada950;
}

inline unsigned int ThirdKey()
{
    if ((DAT_145ada99c & 1) == 0) {
        DAT_145ada99c |= 1;
        DAT_145ada998 = FUN_14108a550("CombatPathDestinationRefs");
    }
    return DAT_145ada998;
}

// Returns a lazily computed combined key built from three looked-up keys.
unsigned int FUN_141223e80()
{
    if ((DAT_145adaa84 & 1) == 0) {
        DAT_145adaa84 |= 1;
        DAT_145adaa80 = FirstKey() ^ SecondKey() ^ ThirdKey();
    }
    return DAT_145adaa80;
}
}   // namespace f4m_141223e80

// @f4 0x141223f60
namespace f4m_141223f60 {
extern uint32_t FUN_14108a550(const char* name);
extern uint32_t FUN_1412218b0(void);

extern uint32_t DAT_145adabc0;
extern uint32_t DAT_145adabc4;
extern uint32_t DAT_145a594f0;
extern uint32_t DAT_145a594f4;
extern uint32_t DAT_145ada9a0;
extern uint32_t DAT_145ada9a4;

uint32_t FUN_141223f60(void)
{
    if (!(DAT_145adabc4 & 1)) {
        DAT_145adabc4 |= 1;

        uint32_t first;
        if (!(DAT_145a594f4 & 1)) {
            DAT_145a594f4 |= 1;
            first = FUN_14108a550("CombatPath");
            DAT_145a594f0 = first;
        } else {
            first = DAT_145a594f0;
        }

        uint32_t second;
        if (!(DAT_145ada9a4 & 1)) {
            DAT_145ada9a4 |= 1;
            second = FUN_14108a550("CombatPathDestinationFollowActor");
            DAT_145ada9a0 = second;
        } else {
            second = DAT_145ada9a0;
        }

        uint32_t combined = FUN_1412218b0() ^ second ^ first;
        DAT_145adabc0 = combined;
        return combined;
    }
    return DAT_145adabc0;
}
}   // namespace f4m_141223f60
