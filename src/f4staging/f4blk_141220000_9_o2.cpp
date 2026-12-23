// src/f4staging/f4blk_141220000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>

// @f4 0x141229000
namespace f4m_141229000 {
extern "C" {
uint32_t FUN_14108a550(const void* s);
extern const uint8_t DAT_142d7ab50[];
extern uint32_t DAT_145ada954;
extern uint32_t DAT_145ada950;
}

void* FUN_141229000(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(DAT_145ada954 & 1)) {
        DAT_145ada954 |= 1;
        val = FUN_14108a550(DAT_142d7ab50);
        DAT_145ada950 = val;
    } else {
        val = DAT_145ada950;
    }
    if (val == id && obj) {
        return obj + 232;
    }
    return nullptr;
}
}   // namespace f4m_141229000

// @f4 0x141229070
namespace f4m_141229070 {
struct Object;

struct Memberc0_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0xc0];
	Memberc0_Object kc0;
};

unsigned int FUN_1412218b0();

unsigned int FUN_141229070(Object* apThis, unsigned int auiArg1)
{
	unsigned int r0 = FUN_1412218b0();
	if ((unsigned int)r0 == (unsigned int)auiArg1)
	{
	if (apThis)
	{
	return (unsigned int)&apThis->kc0;
	}
	}
	return 0;
}
}   // namespace f4m_141229070

// @f4 0x1412290b0
namespace f4m_1412290b0 {
extern "C" {
uint32_t FUN_14108a550(const void* s);
extern const uint8_t DAT_142d7ab98[];
extern uint32_t DAT_145ada964;
extern uint32_t DAT_145ada960;
}

void* FUN_1412290b0(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(DAT_145ada964 & 1)) {
        DAT_145ada964 |= 1;
        val = FUN_14108a550(DAT_142d7ab98);
        DAT_145ada960 = val;
    } else {
        val = DAT_145ada960;
    }
    if (val == id && obj) {
        return obj + 184;
    }
    return nullptr;
}
}   // namespace f4m_1412290b0

// @f4 0x141229120
namespace f4m_141229120 {
extern "C" {
uint32_t FUN_14108a550(const void* s);
extern const uint8_t DAT_142d7ab98[];
extern uint32_t DAT_145ada964;
extern uint32_t DAT_145ada960;
}

void* FUN_141229120(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(DAT_145ada964 & 1)) {
        DAT_145ada964 |= 1;
        val = FUN_14108a550(DAT_142d7ab98);
        DAT_145ada960 = val;
    } else {
        val = DAT_145ada960;
    }
    if (val == id && obj) {
        return obj + 120;
    }
    return nullptr;
}
}   // namespace f4m_141229120

// @f4 0x141229190
namespace f4m_141229190 {
extern "C" {
uint32_t FUN_14108a550(const void* s);
extern const uint8_t DAT_142d7ab98[];
extern uint32_t DAT_145ada964;
extern uint32_t DAT_145ada960;
}

void* FUN_141229190(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(DAT_145ada964 & 1)) {
        DAT_145ada964 |= 1;
        val = FUN_14108a550(DAT_142d7ab98);
        DAT_145ada960 = val;
    } else {
        val = DAT_145ada960;
    }
    if (val == id && obj) {
        return obj + 176;
    }
    return nullptr;
}
}   // namespace f4m_141229190

// @f4 0x141229200
namespace f4m_141229200 {
extern "C" {
uint32_t FUN_14108a550(const void* s);
extern const uint8_t DAT_142d7ac00[];
extern uint32_t DAT_145ada984;
extern uint32_t DAT_145ada980;
}

void* FUN_141229200(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(DAT_145ada984 & 1)) {
        DAT_145ada984 |= 1;
        val = FUN_14108a550(DAT_142d7ac00);
        DAT_145ada980 = val;
    } else {
        val = DAT_145ada980;
    }
    if (val == id && obj) {
        return obj + 120;
    }
    return nullptr;
}
}   // namespace f4m_141229200

// @f4 0x141229270
namespace f4m_141229270 {
extern "C" {
uint32_t FUN_14108a550(const void* s);
extern const uint8_t DAT_142d7abe8[];
extern uint32_t DAT_145ada97c;
extern uint32_t DAT_145ada978;
}

void* FUN_141229270(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(DAT_145ada97c & 1)) {
        DAT_145ada97c |= 1;
        val = FUN_14108a550(DAT_142d7abe8);
        DAT_145ada978 = val;
    } else {
        val = DAT_145ada978;
    }
    if (val == id && obj) {
        return obj + 120;
    }
    return nullptr;
}
}   // namespace f4m_141229270

// @f4 0x1412292e0
namespace f4m_1412292e0 {
extern "C" {
uint32_t FUN_14108a550(const void* s);
extern const uint8_t DAT_142d7abc8[];
extern uint32_t DAT_145ada974;
extern uint32_t DAT_145ada970;
}

void* FUN_1412292e0(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(DAT_145ada974 & 1)) {
        DAT_145ada974 |= 1;
        val = FUN_14108a550(DAT_142d7abc8);
        DAT_145ada970 = val;
    } else {
        val = DAT_145ada970;
    }
    if (val == id && obj) {
        return obj + 120;
    }
    return nullptr;
}
}   // namespace f4m_1412292e0

// @f4 0x141229350
namespace f4m_141229350 {
extern "C" {
uint32_t FUN_14108a550(const void* s);
extern const uint8_t DAT_142d7ab30[];
extern uint32_t DAT_145ada94c;
extern uint32_t DAT_145ada948;
}

void* FUN_141229350(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(DAT_145ada94c & 1)) {
        DAT_145ada94c |= 1;
        val = FUN_14108a550(DAT_142d7ab30);
        DAT_145ada948 = val;
    } else {
        val = DAT_145ada948;
    }
    if (val == id && obj) {
        return obj + 120;
    }
    return nullptr;
}
}   // namespace f4m_141229350

// @f4 0x1412293c0
namespace f4m_1412293c0 {
extern "C" {
uint32_t FUN_14108a550(const void* s);
extern const uint8_t DAT_142d7ab30[];
extern uint32_t DAT_145ada94c;
extern uint32_t DAT_145ada948;
}

void* FUN_1412293c0(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(DAT_145ada94c & 1)) {
        DAT_145ada94c |= 1;
        val = FUN_14108a550(DAT_142d7ab30);
        DAT_145ada948 = val;
    } else {
        val = DAT_145ada948;
    }
    if (val == id && obj) {
        return obj + 200;
    }
    return nullptr;
}
}   // namespace f4m_1412293c0

// @f4 0x141229430
namespace f4m_141229430 {
extern "C" {
uint32_t FUN_14108a550(const void* s);
extern const uint8_t DAT_142d7abb0[];
extern uint32_t DAT_145ada96c;
extern uint32_t DAT_145ada968;
}

void* FUN_141229430(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(DAT_145ada96c & 1)) {
        DAT_145ada96c |= 1;
        val = FUN_14108a550(DAT_142d7abb0);
        DAT_145ada968 = val;
    } else {
        val = DAT_145ada968;
    }
    if (val == id && obj) {
        return obj + 120;
    }
    return nullptr;
}
}   // namespace f4m_141229430

// @f4 0x1412294a0
namespace f4m_1412294a0 {
extern "C" {
uint32_t FUN_14108a550(const void* s);
extern const uint8_t DAT_142d74df0[];
extern uint32_t DAT_145ada044;
extern uint32_t DAT_145ada040;
}

void* FUN_1412294a0(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(DAT_145ada044 & 1)) {
        DAT_145ada044 |= 1;
        val = FUN_14108a550(DAT_142d74df0);
        DAT_145ada040 = val;
    } else {
        val = DAT_145ada040;
    }
    if (val == id && obj) {
        return obj + 120;
    }
    return nullptr;
}
}   // namespace f4m_1412294a0

// @f4 0x141229510
namespace f4m_141229510 {
extern "C" {
uint32_t FUN_14108a550(const void* s);
extern const uint8_t DAT_142d7ab10[];
extern uint32_t DAT_145ada944;
extern uint32_t DAT_145ada940;
}

void* FUN_141229510(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(DAT_145ada944 & 1)) {
        DAT_145ada944 |= 1;
        val = FUN_14108a550(DAT_142d7ab10);
        DAT_145ada940 = val;
    } else {
        val = DAT_145ada940;
    }
    if (val == id && obj) {
        return obj + 184;
    }
    return nullptr;
}
}   // namespace f4m_141229510

// @f4 0x141229580
namespace f4m_141229580 {
extern "C" {
uint32_t FUN_14108a550(const void* s);
extern const uint8_t DAT_142d7ab10[];
extern uint32_t DAT_145ada944;
extern uint32_t DAT_145ada940;
}

void* FUN_141229580(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(DAT_145ada944 & 1)) {
        DAT_145ada944 |= 1;
        val = FUN_14108a550(DAT_142d7ab10);
        DAT_145ada940 = val;
    } else {
        val = DAT_145ada940;
    }
    if (val == id && obj) {
        return obj + 120;
    }
    return nullptr;
}
}   // namespace f4m_141229580

// @f4 0x1412295f0
namespace f4m_1412295f0 {
extern "C" {
uint32_t FUN_14108a550(const void* s);
extern const uint8_t DAT_142d7ab10[];
extern uint32_t DAT_145ada944;
extern uint32_t DAT_145ada940;
}

void* FUN_1412295f0(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(DAT_145ada944 & 1)) {
        DAT_145ada944 |= 1;
        val = FUN_14108a550(DAT_142d7ab10);
        DAT_145ada940 = val;
    } else {
        val = DAT_145ada940;
    }
    if (val == id && obj) {
        return obj + 176;
    }
    return nullptr;
}
}   // namespace f4m_1412295f0

// @f4 0x141229660
namespace f4m_141229660 {
extern "C" {
uint32_t FUN_14108a550(const void* s);
extern const uint8_t DAT_142d7ab78[];
extern uint32_t DAT_145ada95c;
extern uint32_t DAT_145ada958;
}

void* FUN_141229660(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(DAT_145ada95c & 1)) {
        DAT_145ada95c |= 1;
        val = FUN_14108a550(DAT_142d7ab78);
        DAT_145ada958 = val;
    } else {
        val = DAT_145ada958;
    }
    if (val == id && obj) {
        return obj + 120;
    }
    return nullptr;
}
}   // namespace f4m_141229660

// @f4 0x1412296d0
namespace f4m_1412296d0 {
extern "C" {
uint32_t FUN_14108a550(const void* s);
extern const uint8_t DAT_142d7ab50[];
extern uint32_t DAT_145ada954;
extern uint32_t DAT_145ada950;
}

void* FUN_1412296d0(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(DAT_145ada954 & 1)) {
        DAT_145ada954 |= 1;
        val = FUN_14108a550(DAT_142d7ab50);
        DAT_145ada950 = val;
    } else {
        val = DAT_145ada950;
    }
    if (val == id && obj) {
        return obj + 120;
    }
    return nullptr;
}
}   // namespace f4m_1412296d0

// @f4 0x141229740
namespace f4m_141229740 {
extern "C" {
uint32_t FUN_14108a550(const void* s);
extern const uint8_t DAT_142d7ab50[];
extern uint32_t DAT_145ada954;
extern uint32_t DAT_145ada950;
}

void* FUN_141229740(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(DAT_145ada954 & 1)) {
        DAT_145ada954 |= 1;
        val = FUN_14108a550(DAT_142d7ab50);
        DAT_145ada950 = val;
    } else {
        val = DAT_145ada950;
    }
    if (val == id && obj) {
        return obj + 200;
    }
    return nullptr;
}
}   // namespace f4m_141229740

// @f4 0x1412297b0
namespace f4m_1412297b0 {
// FUN_1412297b0: returns the embedded member at +0x88 when the type id matches.
int FUN_1412218b0();

struct Obj_1412297b0 {
    char pad[0x88];
    char member[8];
};

void* FUN_1412297b0(Obj_1412297b0* self, int type)
{
    if (FUN_1412218b0() == type && self) {
        return &self->member;
    }
    return 0;
}
}   // namespace f4m_1412297b0

// @f4 0x1412297f0
namespace f4m_1412297f0 {
struct FlightPathRequestInterface;

struct CombatPathRequestFlight
{
    unsigned char pathRequestState[0x80];
    unsigned char flightInterface;
};

extern uint32_t DAT_145ada960;
extern uint32_t DAT_145ada964;
uint32_t FUN_14108a550(const char* typeName);

FlightPathRequestInterface* FUN_1412297f0(CombatPathRequestFlight* request, uint32_t requestedType)
{
    uint32_t flightType;
    if ((DAT_145ada964 & 1) == 0)
    {
        DAT_145ada964 |= 1;
        flightType = FUN_14108a550("CombatPathRequestFlight");
        DAT_145ada960 = flightType;
    }
    else
    {
        flightType = DAT_145ada960;
    }

    if (flightType == requestedType && request)
        return reinterpret_cast<FlightPathRequestInterface*>(&request->flightInterface);
    return 0;
}
}   // namespace f4m_1412297f0

// @f4 0x141229860
namespace f4m_141229860 {
struct FlightPathRequest {};
struct CombatPathRequest
{
    uint8_t requestState[0x40];
    FlightPathRequest flight;
};

extern uint32_t DAT_145ada960;
extern uint32_t DAT_145ada964;
uint32_t FUN_14108a550(const char* name);

FlightPathRequest* FUN_141229860(CombatPathRequest* request, uint32_t type)
{
    uint32_t flightType;
    if (!(DAT_145ada964 & 1))
    {
        DAT_145ada964 |= 1;
        flightType = FUN_14108a550("CombatPathRequestFlight");
        DAT_145ada960 = flightType;
    }
    else
        flightType = DAT_145ada960;

    if (flightType == type && request)
        return &request->flight;
    return 0;
}
}   // namespace f4m_141229860

// @f4 0x1412298d0
namespace f4m_1412298d0 {
extern "C" {
uint32_t FUN_14108a550(const void* s);
extern const uint8_t DAT_142d7ab98[];
extern uint32_t DAT_145ada964;
extern uint32_t DAT_145ada960;
}

void* FUN_1412298d0(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(DAT_145ada964 & 1)) {
        DAT_145ada964 |= 1;
        val = FUN_14108a550(DAT_142d7ab98);
        DAT_145ada960 = val;
    } else {
        val = DAT_145ada960;
    }
    if (val == id && obj) {
        return obj + 120;
    }
    return nullptr;
}
}   // namespace f4m_1412298d0

// @f4 0x141229940
namespace f4m_141229940 {
extern "C" {
uint32_t FUN_14108a550(const void* s);
extern const uint8_t DAT_142d7ac00[];
extern uint32_t DAT_145ada984;
extern uint32_t DAT_145ada980;
}

void* FUN_141229940(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(DAT_145ada984 & 1)) {
        DAT_145ada984 |= 1;
        val = FUN_14108a550(DAT_142d7ac00);
        DAT_145ada980 = val;
    } else {
        val = DAT_145ada980;
    }
    if (val == id && obj) {
        return obj + 64;
    }
    return nullptr;
}
}   // namespace f4m_141229940

// @f4 0x1412299b0
namespace f4m_1412299b0 {
extern "C" {
uint32_t FUN_14108a550(const void* s);
extern const uint8_t DAT_142d7abe8[];
extern uint32_t DAT_145ada97c;
extern uint32_t DAT_145ada978;
}

void* FUN_1412299b0(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(DAT_145ada97c & 1)) {
        DAT_145ada97c |= 1;
        val = FUN_14108a550(DAT_142d7abe8);
        DAT_145ada978 = val;
    } else {
        val = DAT_145ada978;
    }
    if (val == id && obj) {
        return obj + 64;
    }
    return nullptr;
}
}   // namespace f4m_1412299b0

// @f4 0x141229a20
namespace f4m_141229a20 {
extern "C" {
uint32_t FUN_14108a550(const void* s);
extern const uint8_t DAT_142d7abc8[];
extern uint32_t DAT_145ada974;
extern uint32_t DAT_145ada970;
}

void* FUN_141229a20(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(DAT_145ada974 & 1)) {
        DAT_145ada974 |= 1;
        val = FUN_14108a550(DAT_142d7abc8);
        DAT_145ada970 = val;
    } else {
        val = DAT_145ada970;
    }
    if (val == id && obj) {
        return obj + 64;
    }
    return nullptr;
}
}   // namespace f4m_141229a20

// @f4 0x141229a90
namespace f4m_141229a90 {
extern unsigned int DAT_145ada94c;
extern unsigned int DAT_145ada948;
unsigned int FUN_14108a550(const char* name);

struct CombatPathRequestMultiGoalPath {
    char pad[0x40];
    int member;
};

void* FUN_141229a90(CombatPathRequestMultiGoalPath* object, unsigned int typeId)
{
    if ((DAT_145ada94c & 1) == 0) {
        DAT_145ada94c |= 1;
        DAT_145ada948 = FUN_14108a550("CombatPathRequestMultiGoal");
    }
    if (DAT_145ada948 == typeId && object != 0) {
        return &object->member;
    }
    return 0;
}
}   // namespace f4m_141229a90

// @f4 0x141229b00
namespace f4m_141229b00 {
extern "C" {
uint32_t FUN_14108a550(const void* s);
extern const uint8_t DAT_142d7ab30[];
extern uint32_t DAT_145ada94c;
extern uint32_t DAT_145ada948;
}

void* FUN_141229b00(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(DAT_145ada94c & 1)) {
        DAT_145ada94c |= 1;
        val = FUN_14108a550(DAT_142d7ab30);
        DAT_145ada948 = val;
    } else {
        val = DAT_145ada948;
    }
    if (val == id && obj) {
        return obj + 144;
    }
    return nullptr;
}
}   // namespace f4m_141229b00

// @f4 0x141229b70
namespace f4m_141229b70 {
extern "C" {
uint32_t FUN_14108a550(const void* s);
extern const uint8_t DAT_142d7abb0[];
extern uint32_t DAT_145ada96c;
extern uint32_t DAT_145ada968;
}

void* FUN_141229b70(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(DAT_145ada96c & 1)) {
        DAT_145ada96c |= 1;
        val = FUN_14108a550(DAT_142d7abb0);
        DAT_145ada968 = val;
    } else {
        val = DAT_145ada968;
    }
    if (val == id && obj) {
        return obj + 64;
    }
    return nullptr;
}
}   // namespace f4m_141229b70

// @f4 0x141229be0
namespace f4m_141229be0 {
extern "C" {
uint32_t FUN_14108a550(const void* s);
extern const uint8_t DAT_142d74df0[];
extern uint32_t DAT_145ada044;
extern uint32_t DAT_145ada040;
}

void* FUN_141229be0(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(DAT_145ada044 & 1)) {
        DAT_145ada044 |= 1;
        val = FUN_14108a550(DAT_142d74df0);
        DAT_145ada040 = val;
    } else {
        val = DAT_145ada040;
    }
    if (val == id && obj) {
        return obj + 64;
    }
    return nullptr;
}
}   // namespace f4m_141229be0

// @f4 0x141229c50
namespace f4m_141229c50 {
extern "C" {
uint32_t FUN_14108a550(const void* s);
extern const uint8_t DAT_142d7ab10[];
extern uint32_t DAT_145ada944;
extern uint32_t DAT_145ada940;
}

void* FUN_141229c50(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(DAT_145ada944 & 1)) {
        DAT_145ada944 |= 1;
        val = FUN_14108a550(DAT_142d7ab10);
        DAT_145ada940 = val;
    } else {
        val = DAT_145ada940;
    }
    if (val == id && obj) {
        return obj + 128;
    }
    return nullptr;
}
}   // namespace f4m_141229c50

// @f4 0x141229cc0
namespace f4m_141229cc0 {
extern "C" {
uint32_t FUN_14108a550(const void* s);
extern const uint8_t DAT_142d7ab10[];
extern uint32_t DAT_145ada944;
extern uint32_t DAT_145ada940;
}

void* FUN_141229cc0(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(DAT_145ada944 & 1)) {
        DAT_145ada944 |= 1;
        val = FUN_14108a550(DAT_142d7ab10);
        DAT_145ada940 = val;
    } else {
        val = DAT_145ada940;
    }
    if (val == id && obj) {
        return obj + 64;
    }
    return nullptr;
}
}   // namespace f4m_141229cc0

// @f4 0x141229d30
namespace f4m_141229d30 {
extern "C" {
uint32_t FUN_14108a550(const void* s);
extern const uint8_t DAT_142d7ab10[];
extern uint32_t DAT_145ada944;
extern uint32_t DAT_145ada940;
}

void* FUN_141229d30(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(DAT_145ada944 & 1)) {
        DAT_145ada944 |= 1;
        val = FUN_14108a550(DAT_142d7ab10);
        DAT_145ada940 = val;
    } else {
        val = DAT_145ada940;
    }
    if (val == id && obj) {
        return obj + 120;
    }
    return nullptr;
}
}   // namespace f4m_141229d30

// @f4 0x141229da0
namespace f4m_141229da0 {
extern "C" {
uint32_t FUN_14108a550(const void* s);
extern const uint8_t DAT_142d7ab78[];
extern uint32_t DAT_145ada95c;
extern uint32_t DAT_145ada958;
}

void* FUN_141229da0(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(DAT_145ada95c & 1)) {
        DAT_145ada95c |= 1;
        val = FUN_14108a550(DAT_142d7ab78);
        DAT_145ada958 = val;
    } else {
        val = DAT_145ada958;
    }
    if (val == id && obj) {
        return obj + 64;
    }
    return nullptr;
}
}   // namespace f4m_141229da0

// @f4 0x141229e10
namespace f4m_141229e10 {
extern "C" {
uint32_t FUN_14108a550(const void* s);
extern const uint8_t DAT_142d7ab50[];
extern uint32_t DAT_145ada954;
extern uint32_t DAT_145ada950;
}

void* FUN_141229e10(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(DAT_145ada954 & 1)) {
        DAT_145ada954 |= 1;
        val = FUN_14108a550(DAT_142d7ab50);
        DAT_145ada950 = val;
    } else {
        val = DAT_145ada950;
    }
    if (val == id && obj) {
        return obj + 64;
    }
    return nullptr;
}
}   // namespace f4m_141229e10

// @f4 0x141229e80
namespace f4m_141229e80 {
extern "C" {
uint32_t FUN_14108a550(const void* s);
extern const uint8_t DAT_142d7ab50[];
extern uint32_t DAT_145ada954;
extern uint32_t DAT_145ada950;
}

void* FUN_141229e80(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(DAT_145ada954 & 1)) {
        DAT_145ada954 |= 1;
        val = FUN_14108a550(DAT_142d7ab50);
        DAT_145ada950 = val;
    } else {
        val = DAT_145ada950;
    }
    if (val == id && obj) {
        return obj + 144;
    }
    return nullptr;
}
}   // namespace f4m_141229e80

// @f4 0x141229ef0
namespace f4m_141229ef0 {
void FUN_140872020();

void FUN_141229ef0(void)
{
    FUN_140872020();
    return;
}
}   // namespace f4m_141229ef0

// @f4 0x141229f00
namespace f4m_141229f00 {
void FUN_140872020();

void FUN_141229f00(void)
{
    FUN_140872020();
    return;
}
}   // namespace f4m_141229f00

// @f4 0x141229f10
namespace f4m_141229f10 {
void FUN_140872020();

void FUN_141229f10(void)
{
    FUN_140872020();
    return;
}
}   // namespace f4m_141229f10

// @f4 0x141229f20
namespace f4m_141229f20 {
void FUN_140872020();

void FUN_141229f20(void)
{
    FUN_140872020();
    return;
}
}   // namespace f4m_141229f20

// @f4 0x141229f30
namespace f4m_141229f30 {
void FUN_140872020();

void FUN_141229f30(void)
{
    FUN_140872020();
    return;
}
}   // namespace f4m_141229f30

// @f4 0x141229f40
namespace f4m_141229f40 {
// src: PC_PDB_2019 0x141229f40
class CombatCoveredPath;
class CombatPathRequestHover;
class CombatPathDestinationNone;

template <class Path>
class CombatSharedPathT
{
public:
    static unsigned int GetClassType();
};

template <class Path, class Request, class Destination>
class CombatPathT
{
public:
    virtual unsigned int GetPathType() const;
};

// src: PC_PDB_2019 0x141229f40
template <>
unsigned int CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestHover,
                         CombatPathDestinationNone>::GetPathType() const
{
    return CombatSharedPathT<CombatCoveredPath>::GetClassType();
}
}   // namespace f4m_141229f40

// @f4 0x141229f50
namespace f4m_141229f50 {
void FUN_140872020();

void FUN_141229f50(void)
{
    FUN_140872020();
    return;
}
}   // namespace f4m_141229f50

// @f4 0x141229f60
namespace f4m_141229f60 {
void FUN_140872020();

void FUN_141229f60(void)
{
    FUN_140872020();
    return;
}
}   // namespace f4m_141229f60

// @f4 0x141229f70
namespace f4m_141229f70 {
void FUN_140872020();

void FUN_141229f70(void)
{
    FUN_140872020();
    return;
}
}   // namespace f4m_141229f70

// @f4 0x141229f80
namespace f4m_141229f80 {
void FUN_140872020();

void FUN_141229f80(void)
{
    FUN_140872020();
    return;
}
}   // namespace f4m_141229f80

// @f4 0x141229f90
namespace f4m_141229f90 {
void FUN_140872020();

void FUN_141229f90(void)
{
    FUN_140872020();
    return;
}
}   // namespace f4m_141229f90

// @f4 0x141229fa0
namespace f4m_141229fa0 {
void FUN_140872020();

void FUN_141229fa0(void)
{
    FUN_140872020();
    return;
}
}   // namespace f4m_141229fa0

// @f4 0x141229fb0
namespace f4m_141229fb0 {
// src: PC_PDB_2019 0x141229fb0
class CombatCoveredPath;
class CombatPathRequestStraightPath;
class CombatPathDestinationLocation;

template <class Path>
class CombatSharedPathT
{
public:
    static unsigned int GetClassType();
};

template <class Path, class Request, class Destination>
class CombatPathT
{
public:
    virtual unsigned int GetPathType() const;
};

// src: PC_PDB_2019 0x141229fb0
template <>
unsigned int CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestStraightPath,
                         CombatPathDestinationLocation>::GetPathType() const
{
    return CombatSharedPathT<CombatCoveredPath>::GetClassType();
}
}   // namespace f4m_141229fb0

// @f4 0x141229fc0
namespace f4m_141229fc0 {
void FUN_140872020();

void FUN_141229fc0(void)
{
    FUN_140872020();
    return;
}
}   // namespace f4m_141229fc0

// @f4 0x141229fd0
namespace f4m_141229fd0 {
void FUN_140872020();

void FUN_141229fd0(void)
{
    FUN_140872020();
    return;
}
}   // namespace f4m_141229fd0

// @f4 0x141229fe0
namespace f4m_141229fe0 {
void FUN_140872020();

void FUN_141229fe0(void)
{
    FUN_140872020();
    return;
}
}   // namespace f4m_141229fe0

// @f4 0x141229ff0
namespace f4m_141229ff0 {
void FUN_140872020();

void FUN_141229ff0(void)
{
    FUN_140872020();
    return;
}
}   // namespace f4m_141229ff0
