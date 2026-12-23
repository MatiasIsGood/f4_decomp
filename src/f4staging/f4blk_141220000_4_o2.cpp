// src/f4staging/f4blk_141220000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141224010
namespace f4m_141224010 {
uint32_t FUN_14108a550(const char* name);

extern uint32_t DAT_145adab1c;
extern uint32_t DAT_145adab18;
extern uint32_t DAT_145a594f4;
extern uint32_t DAT_145a594f0;
extern uint32_t DAT_145ada964;
extern uint32_t DAT_145ada960;
extern uint32_t DAT_145a59504;
extern uint32_t DAT_145a59500;

// Returns the combined type id of the combat path request, computed once from the three component type ids.
uint32_t FUN_141224010()
{
    if (!(DAT_145adab1c & 1)) {
        DAT_145adab1c |= 1;
        uint32_t first;
        if (!(DAT_145a594f4 & 1)) {
            DAT_145a594f4 |= 1;
            first = DAT_145a594f0 = FUN_14108a550("CombatPath");
        } else {
            first = DAT_145a594f0;
        }
        uint32_t second;
        if (!(DAT_145ada964 & 1)) {
            DAT_145ada964 |= 1;
            second = DAT_145ada960 = FUN_14108a550("CombatPathRequestFlight");
        } else {
            second = DAT_145ada960;
        }
        if (!(DAT_145a59504 & 1)) {
            DAT_145a59504 |= 1;
            DAT_145a59500 = FUN_14108a550("CombatPathDestinationActor");
        }
        DAT_145adab18 = DAT_145a59500 ^ second ^ first;
    }
    return DAT_145adab18;
}
}   // namespace f4m_141224010

// @f4 0x1412240f0
namespace f4m_1412240f0 {
extern unsigned int FUN_14108a550(const char* name);

extern unsigned int DAT_145a594f4;
extern unsigned int DAT_145a594f0;
extern unsigned int DAT_145ada964;
extern unsigned int DAT_145ada960;
extern unsigned int DAT_145a594fc;
extern unsigned int DAT_145a594f8;
extern unsigned int DAT_145adaadc;
extern unsigned int DAT_145adaad8;

inline unsigned int FirstKey()
{
    if ((DAT_145a594f4 & 1) == 0) {
        DAT_145a594f4 |= 1;
        DAT_145a594f0 = FUN_14108a550("CombatPath");
    }
    return DAT_145a594f0;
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
unsigned int FUN_1412240f0()
{
    if ((DAT_145adaadc & 1) == 0) {
        DAT_145adaadc |= 1;
        DAT_145adaad8 = FirstKey() ^ SecondKey() ^ ThirdKey();
    }
    return DAT_145adaad8;
}
}   // namespace f4m_1412240f0

// @f4 0x1412241d0
namespace f4m_1412241d0 {
extern unsigned int FUN_14108a550(const char* name);

extern unsigned int DAT_145a594f4;
extern unsigned int DAT_145a594f0;
extern unsigned int DAT_145ada964;
extern unsigned int DAT_145ada960;
extern unsigned int DAT_145ada994;
extern unsigned int DAT_145ada990;
extern unsigned int DAT_145adaafc;
extern unsigned int DAT_145adaaf8;

inline unsigned int FirstKey()
{
    if ((DAT_145a594f4 & 1) == 0) {
        DAT_145a594f4 |= 1;
        DAT_145a594f0 = FUN_14108a550("CombatPath");
    }
    return DAT_145a594f0;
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
unsigned int FUN_1412241d0()
{
    if ((DAT_145adaafc & 1) == 0) {
        DAT_145adaafc |= 1;
        DAT_145adaaf8 = FirstKey() ^ SecondKey() ^ ThirdKey();
    }
    return DAT_145adaaf8;
}
}   // namespace f4m_1412241d0

// @f4 0x1412242b0
namespace f4m_1412242b0 {
extern unsigned int FUN_14108a550(const char* name);

extern unsigned int DAT_145a594f4;
extern unsigned int DAT_145a594f0;
extern unsigned int DAT_145ada984;
extern unsigned int DAT_145ada980;
extern unsigned int DAT_145a5ce34;
extern unsigned int DAT_145a5ce30;
extern unsigned int DAT_145adab9c;
extern unsigned int DAT_145adab98;

inline unsigned int FirstKey()
{
    if ((DAT_145a594f4 & 1) == 0) {
        DAT_145a594f4 |= 1;
        DAT_145a594f0 = FUN_14108a550("CombatPath");
    }
    return DAT_145a594f0;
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
unsigned int FUN_1412242b0()
{
    if ((DAT_145adab9c & 1) == 0) {
        DAT_145adab9c |= 1;
        DAT_145adab98 = FirstKey() ^ SecondKey() ^ ThirdKey();
    }
    return DAT_145adab98;
}
}   // namespace f4m_1412242b0

// @f4 0x141224390
namespace f4m_141224390 {
extern uint32_t FUN_14108a550(const char* name);

extern uint32_t DAT_145a594f4;
extern uint32_t DAT_145a594f0;
extern uint32_t DAT_145ada97c;
extern uint32_t DAT_145ada978;
extern uint32_t DAT_145a5ce34;
extern uint32_t DAT_145a5ce30;
extern uint32_t DAT_145adab7c;
extern uint32_t DAT_145adab78;

inline uint32_t GetCombatPathTypeID()
{
    if (!(DAT_145a594f4 & 1)) {
        DAT_145a594f4 |= 1;
        DAT_145a594f0 = FUN_14108a550("CombatPath");
    }
    return DAT_145a594f0;
}

inline uint32_t GetCombatPathRequestHoverNameID()
{
    if (!(DAT_145ada97c & 1)) {
        DAT_145ada97c |= 1;
        DAT_145ada978 = FUN_14108a550("CombatPathRequestHover");
    }
    return DAT_145ada978;
}

inline uint32_t GetCombatPathDestinationNoneNameID()
{
    if (!(DAT_145a5ce34 & 1)) {
        DAT_145a5ce34 |= 1;
        DAT_145a5ce30 = FUN_14108a550("CombatPathDestinationNone");
    }
    return DAT_145a5ce30;
}

// src: STRING "CombatPathRequestHover" (type id combined from the base path type, the request and the destination)
uint32_t CombatPathRequestHoverDestinationNone_GetTypeID()
{
    if (!(DAT_145adab7c & 1)) {
        DAT_145adab7c |= 1;
        DAT_145adab78 =
            GetCombatPathTypeID() ^ GetCombatPathRequestHoverNameID() ^ GetCombatPathDestinationNoneNameID();
    }
    return DAT_145adab78;
}
}   // namespace f4m_141224390

// @f4 0x141224470
namespace f4m_141224470 {
extern unsigned int FUN_14108a550(const char* name);

extern unsigned int DAT_145a594f4;
extern unsigned int DAT_145a594f0;
extern unsigned int DAT_145ada974;
extern unsigned int DAT_145ada970;
extern unsigned int DAT_145a594fc;
extern unsigned int DAT_145a594f8;
extern unsigned int DAT_145adab5c;
extern unsigned int DAT_145adab58;

inline unsigned int FirstKey()
{
    if ((DAT_145a594f4 & 1) == 0) {
        DAT_145a594f4 |= 1;
        DAT_145a594f0 = FUN_14108a550("CombatPath");
    }
    return DAT_145a594f0;
}

inline unsigned int SecondKey()
{
    if ((DAT_145ada974 & 1) == 0) {
        DAT_145ada974 |= 1;
        DAT_145ada970 = FUN_14108a550("CombatPathRequestLanding");
    }
    return DAT_145ada970;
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
unsigned int FUN_141224470()
{
    if ((DAT_145adab5c & 1) == 0) {
        DAT_145adab5c |= 1;
        DAT_145adab58 = FirstKey() ^ SecondKey() ^ ThirdKey();
    }
    return DAT_145adab58;
}
}   // namespace f4m_141224470

// @f4 0x141224550
namespace f4m_141224550 {
extern unsigned int FUN_14108a550(const char* name);

extern unsigned int DAT_145a594f4;
extern unsigned int DAT_145a594f0;
extern unsigned int DAT_145ada94c;
extern unsigned int DAT_145ada948;
extern unsigned int DAT_145ada98c;
extern unsigned int DAT_145ada988;
extern unsigned int DAT_145adaa1c;
extern unsigned int DAT_145adaa18;

inline unsigned int FirstKey()
{
    if ((DAT_145a594f4 & 1) == 0) {
        DAT_145a594f4 |= 1;
        DAT_145a594f0 = FUN_14108a550("CombatPath");
    }
    return DAT_145a594f0;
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
    if ((DAT_145ada98c & 1) == 0) {
        DAT_145ada98c |= 1;
        DAT_145ada988 = FUN_14108a550("CombatPathDestinationLocations");
    }
    return DAT_145ada988;
}

// Returns a lazily computed combined key built from three looked-up keys.
unsigned int FUN_141224550()
{
    if ((DAT_145adaa1c & 1) == 0) {
        DAT_145adaa1c |= 1;
        DAT_145adaa18 = FirstKey() ^ SecondKey() ^ ThirdKey();
    }
    return DAT_145adaa18;
}
}   // namespace f4m_141224550

// @f4 0x141224630
namespace f4m_141224630 {
extern unsigned int FUN_14108a550(const char* name);

extern unsigned int DAT_145a594f4;
extern unsigned int DAT_145a594f0;
extern unsigned int DAT_145ada94c;
extern unsigned int DAT_145ada948;
extern unsigned int DAT_145ada99c;
extern unsigned int DAT_145ada998;
extern unsigned int DAT_145adaa3c;
extern unsigned int DAT_145adaa38;

inline unsigned int FirstKey()
{
    if ((DAT_145a594f4 & 1) == 0) {
        DAT_145a594f4 |= 1;
        DAT_145a594f0 = FUN_14108a550("CombatPath");
    }
    return DAT_145a594f0;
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
unsigned int FUN_141224630()
{
    if ((DAT_145adaa3c & 1) == 0) {
        DAT_145adaa3c |= 1;
        DAT_145adaa38 = FirstKey() ^ SecondKey() ^ ThirdKey();
    }
    return DAT_145adaa38;
}
}   // namespace f4m_141224630

// @f4 0x141224710
namespace f4m_141224710 {
extern unsigned int FUN_14108a550(const char* name);

extern unsigned int DAT_145a594f4;
extern unsigned int DAT_145a594f0;
extern unsigned int DAT_145ada96c;
extern unsigned int DAT_145ada968;
extern unsigned int DAT_145a594fc;
extern unsigned int DAT_145a594f8;
extern unsigned int DAT_145adab3c;
extern unsigned int DAT_145adab38;

inline unsigned int FirstKey()
{
    if ((DAT_145a594f4 & 1) == 0) {
        DAT_145a594f4 |= 1;
        DAT_145a594f0 = FUN_14108a550("CombatPath");
    }
    return DAT_145a594f0;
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
unsigned int FUN_141224710()
{
    if ((DAT_145adab3c & 1) == 0) {
        DAT_145adab3c |= 1;
        DAT_145adab38 = FirstKey() ^ SecondKey() ^ ThirdKey();
    }
    return DAT_145adab38;
}
}   // namespace f4m_141224710

// @f4 0x1412247f0
namespace f4m_1412247f0 {
extern unsigned int FUN_14108a550(const char* name);

extern unsigned int DAT_145a594f4;
extern unsigned int DAT_145a594f0;
extern unsigned int DAT_145ada044;
extern unsigned int DAT_145ada040;
extern unsigned int DAT_145a594fc;
extern unsigned int DAT_145a594f8;
extern unsigned int DAT_145adaabc;
extern unsigned int DAT_145adaab8;

inline unsigned int FirstKey()
{
    if ((DAT_145a594f4 & 1) == 0) {
        DAT_145a594f4 |= 1;
        DAT_145a594f0 = FUN_14108a550("CombatPath");
    }
    return DAT_145a594f0;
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
unsigned int FUN_1412247f0()
{
    if ((DAT_145adaabc & 1) == 0) {
        DAT_145adaabc |= 1;
        DAT_145adaab8 = FirstKey() ^ SecondKey() ^ ThirdKey();
    }
    return DAT_145adaab8;
}
}   // namespace f4m_1412247f0

// @f4 0x1412248d0
namespace f4m_1412248d0 {
extern unsigned int FUN_14108a550(const char* name);

extern unsigned int DAT_145a594f4;
extern unsigned int DAT_145a594f0;
extern unsigned int DAT_145ada944;
extern unsigned int DAT_145ada940;
extern unsigned int DAT_145a59504;
extern unsigned int DAT_145a59500;
extern unsigned int DAT_145ada9fc;
extern unsigned int DAT_145ada9f8;

inline unsigned int FirstKey()
{
    if ((DAT_145a594f4 & 1) == 0) {
        DAT_145a594f4 |= 1;
        DAT_145a594f0 = FUN_14108a550("CombatPath");
    }
    return DAT_145a594f0;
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
unsigned int FUN_1412248d0()
{
    if ((DAT_145ada9fc & 1) == 0) {
        DAT_145ada9fc |= 1;
        DAT_145ada9f8 = FirstKey() ^ SecondKey() ^ ThirdKey();
    }
    return DAT_145ada9f8;
}
}   // namespace f4m_1412248d0

// @f4 0x1412249b0
namespace f4m_1412249b0 {
extern unsigned int FUN_14108a550(const char* name);

extern unsigned int DAT_145a594f4;
extern unsigned int DAT_145a594f0;
extern unsigned int DAT_145ada944;
extern unsigned int DAT_145ada940;
extern unsigned int DAT_145a594fc;
extern unsigned int DAT_145a594f8;
extern unsigned int DAT_145ada9bc;
extern unsigned int DAT_145ada9b8;

inline unsigned int FirstKey()
{
    if ((DAT_145a594f4 & 1) == 0) {
        DAT_145a594f4 |= 1;
        DAT_145a594f0 = FUN_14108a550("CombatPath");
    }
    return DAT_145a594f0;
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
unsigned int FUN_1412249b0()
{
    if ((DAT_145ada9bc & 1) == 0) {
        DAT_145ada9bc |= 1;
        DAT_145ada9b8 = FirstKey() ^ SecondKey() ^ ThirdKey();
    }
    return DAT_145ada9b8;
}
}   // namespace f4m_1412249b0

// @f4 0x141224a90
namespace f4m_141224a90 {
extern unsigned int FUN_14108a550(const char* name);

extern unsigned int DAT_145a594f4;
extern unsigned int DAT_145a594f0;
extern unsigned int DAT_145ada944;
extern unsigned int DAT_145ada940;
extern unsigned int DAT_145ada994;
extern unsigned int DAT_145ada990;
extern unsigned int DAT_145ada9dc;
extern unsigned int DAT_145ada9d8;

inline unsigned int FirstKey()
{
    if ((DAT_145a594f4 & 1) == 0) {
        DAT_145a594f4 |= 1;
        DAT_145a594f0 = FUN_14108a550("CombatPath");
    }
    return DAT_145a594f0;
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
unsigned int FUN_141224a90()
{
    if ((DAT_145ada9dc & 1) == 0) {
        DAT_145ada9dc |= 1;
        DAT_145ada9d8 = FirstKey() ^ SecondKey() ^ ThirdKey();
    }
    return DAT_145ada9d8;
}
}   // namespace f4m_141224a90

// @f4 0x141224b70
namespace f4m_141224b70 {
extern unsigned int FUN_14108a550(const char* name);

extern unsigned int DAT_145a594f4;
extern unsigned int DAT_145a594f0;
extern unsigned int DAT_145ada95c;
extern unsigned int DAT_145ada958;
extern unsigned int DAT_145a594fc;
extern unsigned int DAT_145a594f8;
extern unsigned int DAT_145adaa9c;
extern unsigned int DAT_145adaa98;

inline unsigned int FirstKey()
{
    if ((DAT_145a594f4 & 1) == 0) {
        DAT_145a594f4 |= 1;
        DAT_145a594f0 = FUN_14108a550("CombatPath");
    }
    return DAT_145a594f0;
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
unsigned int FUN_141224b70()
{
    if ((DAT_145adaa9c & 1) == 0) {
        DAT_145adaa9c |= 1;
        DAT_145adaa98 = FirstKey() ^ SecondKey() ^ ThirdKey();
    }
    return DAT_145adaa98;
}
}   // namespace f4m_141224b70

// @f4 0x141224c50
namespace f4m_141224c50 {
extern unsigned int FUN_14108a550(const char* name);

extern unsigned int DAT_145a594f4;
extern unsigned int DAT_145a594f0;
extern unsigned int DAT_145ada954;
extern unsigned int DAT_145ada950;
extern unsigned int DAT_145ada98c;
extern unsigned int DAT_145ada988;
extern unsigned int DAT_145adaa5c;
extern unsigned int DAT_145adaa58;

inline unsigned int FirstKey()
{
    if ((DAT_145a594f4 & 1) == 0) {
        DAT_145a594f4 |= 1;
        DAT_145a594f0 = FUN_14108a550("CombatPath");
    }
    return DAT_145a594f0;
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
unsigned int FUN_141224c50()
{
    if ((DAT_145adaa5c & 1) == 0) {
        DAT_145adaa5c |= 1;
        DAT_145adaa58 = FirstKey() ^ SecondKey() ^ ThirdKey();
    }
    return DAT_145adaa58;
}
}   // namespace f4m_141224c50

// @f4 0x141224d30
namespace f4m_141224d30 {
extern unsigned int FUN_14108a550(const char* name);

extern unsigned int DAT_145a594f4;
extern unsigned int DAT_145a594f0;
extern unsigned int DAT_145ada954;
extern unsigned int DAT_145ada950;
extern unsigned int DAT_145ada99c;
extern unsigned int DAT_145ada998;
extern unsigned int DAT_145adaa7c;
extern unsigned int DAT_145adaa78;

inline unsigned int FirstKey()
{
    if ((DAT_145a594f4 & 1) == 0) {
        DAT_145a594f4 |= 1;
        DAT_145a594f0 = FUN_14108a550("CombatPath");
    }
    return DAT_145a594f0;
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
unsigned int FUN_141224d30()
{
    if ((DAT_145adaa7c & 1) == 0) {
        DAT_145adaa7c |= 1;
        DAT_145adaa78 = FirstKey() ^ SecondKey() ^ ThirdKey();
    }
    return DAT_145adaa78;
}
}   // namespace f4m_141224d30

// @f4 0x141224e10
namespace f4m_141224e10 {
void FUN_141b10470(uint32_t* out, const void* src, uint32_t mode, uint32_t seed);
void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);

extern uint32_t DAT_145adabbc;
extern uint32_t DAT_145adabb8;
extern uint32_t DAT_145ada9ac;
extern uint32_t DAT_145ada9a8;
extern uint32_t DAT_145a5ce5c;
extern uint32_t DAT_145a5ce58;
extern "C" const char DAT_142d7ad20[];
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
    if (!(DAT_145ada9ac & 1)) {
        DAT_145ada9ac |= 1;
        DAT_145ada9a8 = StringHash(DAT_142d7ad20);
    }
    return DAT_145ada9a8;
}

inline uint32_t SearchPolicy()
{
    if (!(DAT_145a5ce5c & 1)) {
        DAT_145a5ce5c |= 1;
        DAT_145a5ce58 = StringHash(DAT_142d0ebb0);
    }
    return DAT_145a5ce58;
}

uint32_t FUN_141224e10()
{
    if (!(DAT_145adabbc & 1)) {
        DAT_145adabbc |= 1;
        uint64_t key = ((uint64_t)GoalPolicy() << 32) | SearchPolicy();
        DAT_145adabb8 = StringHash(DAT_142d0aaf8) ^ KeyHash(key);
    }
    return DAT_145adabb8;
}
}   // namespace f4m_141224e10

// @f4 0x141224f20
namespace f4m_141224f20 {
extern uint32_t DAT_145ada9a4, DAT_145ada9a0;
extern const char DAT_142d7ac98[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatPathDestinationFollowActor; caches the registered type ID.
uint32_t FUN_141224f20() {
    if (!(DAT_145ada9a4 & 1)) {
        DAT_145ada9a4 |= 1;
        return DAT_145ada9a0 = FUN_14108a550(DAT_142d7ac98);
    }
    return DAT_145ada9a0;
}
}   // namespace f4m_141224f20

// @f4 0x141224f60
namespace f4m_141224f60 {
extern uint32_t DAT_145ada98c, DAT_145ada988;
extern const char DAT_142d7ac20[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatPathDestinationLocations; caches the registered type ID.
uint32_t FUN_141224f60() {
    if (!(DAT_145ada98c & 1)) {
        DAT_145ada98c |= 1;
        return DAT_145ada988 = FUN_14108a550(DAT_142d7ac20);
    }
    return DAT_145ada988;
}
}   // namespace f4m_141224f60

// @f4 0x141224fa0
namespace f4m_141224fa0 {
extern uint32_t DAT_145ada994, DAT_145ada990;
extern const char DAT_142d7ac40[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatPathDestinationRef; caches the registered type ID.
uint32_t FUN_141224fa0() {
    if (!(DAT_145ada994 & 1)) {
        DAT_145ada994 |= 1;
        return DAT_145ada990 = FUN_14108a550(DAT_142d7ac40);
    }
    return DAT_145ada990;
}
}   // namespace f4m_141224fa0

// @f4 0x141224fe0
namespace f4m_141224fe0 {
extern uint32_t DAT_145ada99c, DAT_145ada998;
extern const char DAT_142d7ac78[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatPathDestinationRefs; caches the registered type ID.
uint32_t FUN_141224fe0() {
    if (!(DAT_145ada99c & 1)) {
        DAT_145ada99c |= 1;
        return DAT_145ada998 = FUN_14108a550(DAT_142d7ac78);
    }
    return DAT_145ada998;
}
}   // namespace f4m_141224fe0
