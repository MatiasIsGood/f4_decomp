// src/f4staging/f4blk_141220000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x141228030
namespace f4m_141228030 {
extern "C" {
uint32_t FUN_14108a550(const void* s);
extern const uint8_t DAT_142d7ac40[];
extern uint32_t DAT_145ada994;
extern uint32_t DAT_145ada990;
}

void* FUN_141228030(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(DAT_145ada994 & 1)) {
        DAT_145ada994 |= 1;
        val = FUN_14108a550(DAT_142d7ac40);
        DAT_145ada990 = val;
    } else {
        val = DAT_145ada990;
    }
    if (val == id && obj) {
        return obj + 64;
    }
    return nullptr;
}
}   // namespace f4m_141228030

// @f4 0x1412280a0
namespace f4m_1412280a0 {
struct FUN_1412280a0_Path {
    uint8_t base[0x48];
    uint8_t destination[1];
};

uint32_t FUN_14108a550(const char* name);

extern uint32_t DAT_145a594f8;
extern uint32_t DAT_145a594fc;

// Returns the embedded destination when the requested type id is CombatPathDestinationLocation, otherwise null.
void* FUN_1412280a0(FUN_1412280a0_Path* path, uint32_t typeId)
{
    if (!(DAT_145a594fc & 1)) {
        DAT_145a594fc |= 1;
        DAT_145a594f8 = FUN_14108a550("CombatPathDestinationLocation");
    }
    if (DAT_145a594f8 == typeId && path) {
        return path->destination;
    }
    return 0;
}
}   // namespace f4m_1412280a0

// @f4 0x141228110
namespace f4m_141228110 {
extern "C" {
uint32_t FUN_14108a550(const void* s);
extern const uint8_t DAT_142d7ac20[];
extern uint32_t DAT_145ada98c;
extern uint32_t DAT_145ada988;
}

void* FUN_141228110(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(DAT_145ada98c & 1)) {
        DAT_145ada98c |= 1;
        val = FUN_14108a550(DAT_142d7ac20);
        DAT_145ada988 = val;
    } else {
        val = DAT_145ada988;
    }
    if (val == id && obj) {
        return obj + 96;
    }
    return nullptr;
}
}   // namespace f4m_141228110

// @f4 0x141228180
namespace f4m_141228180 {
extern "C" {
uint32_t FUN_14108a550(const void* s);
extern const uint8_t DAT_142d7ac78[];
extern uint32_t DAT_145ada99c;
extern uint32_t DAT_145ada998;
}

void* FUN_141228180(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(DAT_145ada99c & 1)) {
        DAT_145ada99c |= 1;
        val = FUN_14108a550(DAT_142d7ac78);
        DAT_145ada998 = val;
    } else {
        val = DAT_145ada998;
    }
    if (val == id && obj) {
        return obj + 64;
    }
    return nullptr;
}
}   // namespace f4m_141228180

// @f4 0x1412281f0
namespace f4m_1412281f0 {
struct Object;

struct Member118_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x118];
	Member118_Object k118;
};

unsigned int FUN_1412218b0();

unsigned int FUN_1412281f0(Object* apThis, unsigned int auiArg1)
{
	unsigned int r0 = FUN_1412218b0();
	if ((unsigned int)r0 == (unsigned int)auiArg1)
	{
	if (apThis)
	{
	return (unsigned int)&apThis->k118;
	}
	}
	return 0;
}
}   // namespace f4m_1412281f0

// @f4 0x141228230
namespace f4m_141228230 {
extern "C" {
uint32_t FUN_14108a550(const void* s);
extern const uint8_t DAT_142d7ab98[];
extern uint32_t DAT_145ada964;
extern uint32_t DAT_145ada960;
}

void* FUN_141228230(uint8_t* obj, uint32_t id)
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
        return obj + 272;
    }
    return nullptr;
}
}   // namespace f4m_141228230

// @f4 0x1412282a0
namespace f4m_1412282a0 {
extern "C" uint32_t DAT_145ada964;
extern "C" uint32_t DAT_145ada960;
extern "C" const char DAT_142d7ab98[];
extern "C" uint32_t FUN_14108a550(const char* name);
void* FUN_1412282a0(char* self, uint32_t id) {
    uint32_t v;
    if ((DAT_145ada964 & 1) == 0) {
        DAT_145ada964 |= 1;
        v = FUN_14108a550(DAT_142d7ab98);
        DAT_145ada960 = v;
    } else {
        v = DAT_145ada960;
    }
    if (v == id && self) {
        return self + 0xd0;
    }
    return 0;
}
}   // namespace f4m_1412282a0

// @f4 0x141228310
namespace f4m_141228310 {
// reasoned name: virtual slot 16 of a CombatPathT instantiation (RTTI); returns the sub-object at 0x108 when the type id matches
int FUN_14108a550(const char* name) throw();
extern int DAT_145ada960;
extern unsigned int DAT_145ada964;

char* FUN_141228310(char* self, int typeId)
{
    if (!(DAT_145ada964 & 1)) {
        DAT_145ada964 |= 1;
        DAT_145ada960 = FUN_14108a550("CombatPathRequestFlight");
    }
    if (DAT_145ada960 == typeId && self) {
        return self + 0x108;
    }
    return 0;
}
}   // namespace f4m_141228310

// @f4 0x141228380
namespace f4m_141228380 {
extern "C" uint32_t DAT_145ada984;
extern "C" uint32_t DAT_145ada980;
extern "C" const char DAT_142d7ac00[];
extern "C" uint32_t FUN_14108a550(const char* name);
void* FUN_141228380(char* self, uint32_t id) {
    uint32_t v;
    if ((DAT_145ada984 & 1) == 0) {
        DAT_145ada984 |= 1;
        v = FUN_14108a550(DAT_142d7ac00);
        DAT_145ada980 = v;
    } else {
        v = DAT_145ada980;
    }
    if (v == id && self) {
        return self + 0xd0;
    }
    return 0;
}
}   // namespace f4m_141228380

// @f4 0x1412283f0
namespace f4m_1412283f0 {
extern "C" uint32_t DAT_145ada97c;
extern "C" uint32_t DAT_145ada978;
extern "C" const char DAT_142d7abe8[];
extern "C" uint32_t FUN_14108a550(const char* name);
void* FUN_1412283f0(char* self, uint32_t id) {
    uint32_t v;
    if ((DAT_145ada97c & 1) == 0) {
        DAT_145ada97c |= 1;
        v = FUN_14108a550(DAT_142d7abe8);
        DAT_145ada978 = v;
    } else {
        v = DAT_145ada978;
    }
    if (v == id && self) {
        return self + 0xd0;
    }
    return 0;
}
}   // namespace f4m_1412283f0

// @f4 0x141228460
namespace f4m_141228460 {
extern "C" uint32_t DAT_145ada974;
extern "C" uint32_t DAT_145ada970;
extern "C" const char DAT_142d7abc8[];
extern "C" uint32_t FUN_14108a550(const char* name);
void* FUN_141228460(char* self, uint32_t id) {
    uint32_t v;
    if ((DAT_145ada974 & 1) == 0) {
        DAT_145ada974 |= 1;
        v = FUN_14108a550(DAT_142d7abc8);
        DAT_145ada970 = v;
    } else {
        v = DAT_145ada970;
    }
    if (v == id && self) {
        return self + 0xd0;
    }
    return 0;
}
}   // namespace f4m_141228460

// @f4 0x1412284d0
namespace f4m_1412284d0 {
extern "C" uint32_t DAT_145ada94c;
extern "C" uint32_t DAT_145ada948;
extern "C" const char DAT_142d7ab30[];
extern "C" uint32_t FUN_14108a550(const char* name);
void* FUN_1412284d0(char* self, uint32_t id) {
    uint32_t v;
    if ((DAT_145ada94c & 1) == 0) {
        DAT_145ada94c |= 1;
        v = FUN_14108a550(DAT_142d7ab30);
        DAT_145ada948 = v;
    } else {
        v = DAT_145ada948;
    }
    if (v == id && self) {
        return self + 0xd0;
    }
    return 0;
}
}   // namespace f4m_1412284d0

// @f4 0x141228540
namespace f4m_141228540 {
extern "C" {
uint32_t FUN_14108a550(const void* s);
extern const uint8_t DAT_142d7ab30[];
extern uint32_t DAT_145ada94c;
extern uint32_t DAT_145ada948;
}

void* FUN_141228540(uint8_t* obj, uint32_t id)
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
        return obj + 288;
    }
    return nullptr;
}
}   // namespace f4m_141228540

// @f4 0x1412285b0
namespace f4m_1412285b0 {
extern "C" uint32_t DAT_145ada96c;
extern "C" uint32_t DAT_145ada968;
extern "C" const char DAT_142d7abb0[];
extern "C" uint32_t FUN_14108a550(const char* name);
void* FUN_1412285b0(char* self, uint32_t id) {
    uint32_t v;
    if ((DAT_145ada96c & 1) == 0) {
        DAT_145ada96c |= 1;
        v = FUN_14108a550(DAT_142d7abb0);
        DAT_145ada968 = v;
    } else {
        v = DAT_145ada968;
    }
    if (v == id && self) {
        return self + 0xd0;
    }
    return 0;
}
}   // namespace f4m_1412285b0

// @f4 0x141228620
namespace f4m_141228620 {
// Lazily initialised type id and its one-time init sentinel.
extern "C" {
extern int DAT_145ada044;
extern int DAT_145ada040;
int FUN_14108a550(const char* aName);
}

// CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestRotatePath,
// CombatPathDestinationLocation>.  Only the queried sub-object is materialised.
struct CombatPathT {
    void* unk00;   // 0x00
    void* unk08;   // 0x08
    void* unk10;   // 0x10
    void* unk18;   // 0x18
    void* unk20;   // 0x20
    void* unk28;   // 0x28
    void* unk30;   // 0x30
    void* unk38;   // 0x38
    void* unk40;   // 0x40
    void* unk48;   // 0x48
    void* unk50;   // 0x50
    void* unk58;   // 0x58
    void* unk60;   // 0x60
    void* unk68;   // 0x68
    void* unk70;   // 0x70
    void* unk78;   // 0x78
    void* unk80;   // 0x80
    void* unk88;   // 0x88
    void* unk90;   // 0x90
    void* unk98;   // 0x98
    void* unka0;   // 0xa0
    void* unka8;   // 0xa8
    void* unkb0;   // 0xb0
    void* unkb8;   // 0xb8
    void* unkc0;   // 0xc0
    void* unkc8;   // 0xc8
    void* rotatePath; // 0xd0
};

// Returns the rotate-path sub-object when the requested type id matches.
extern "C" void* FUN_141228620(CombatPathT* aThis, int aType) {
    int id;
    if (!(DAT_145ada044 & 1)) {
        DAT_145ada044 |= 1;
        id = FUN_14108a550("CombatPathRequestRotatePath");
        DAT_145ada040 = id;
    } else {
        id = DAT_145ada040;
    }
    if (id == aType && aThis)
        return &aThis->rotatePath;
    return 0;
}
}   // namespace f4m_141228620

// @f4 0x141228690
namespace f4m_141228690 {
extern "C" {
uint32_t FUN_14108a550(const void* s);
extern const uint8_t DAT_142d7ab10[];
extern uint32_t DAT_145ada944;
extern uint32_t DAT_145ada940;
}

void* FUN_141228690(uint8_t* obj, uint32_t id)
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
        return obj + 272;
    }
    return nullptr;
}
}   // namespace f4m_141228690

// @f4 0x141228700
namespace f4m_141228700 {
extern "C" uint32_t DAT_145ada944;
extern "C" uint32_t DAT_145ada940;
extern "C" const char DAT_142d7ab10[];
extern "C" uint32_t FUN_14108a550(const char* name);
void* FUN_141228700(char* self, uint32_t id) {
    uint32_t v;
    if ((DAT_145ada944 & 1) == 0) {
        DAT_145ada944 |= 1;
        v = FUN_14108a550(DAT_142d7ab10);
        DAT_145ada940 = v;
    } else {
        v = DAT_145ada940;
    }
    if (v == id && self) {
        return self + 0xd0;
    }
    return 0;
}
}   // namespace f4m_141228700

// @f4 0x141228770
namespace f4m_141228770 {
extern "C" {
uint32_t FUN_14108a550(const void* s);
extern const uint8_t DAT_142d7ab10[];
extern uint32_t DAT_145ada944;
extern uint32_t DAT_145ada940;
}

void* FUN_141228770(uint8_t* obj, uint32_t id)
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
        return obj + 264;
    }
    return nullptr;
}
}   // namespace f4m_141228770

// @f4 0x1412287e0
namespace f4m_1412287e0 {
extern "C" uint32_t DAT_145ada95c;
extern "C" uint32_t DAT_145ada958;
extern "C" const char DAT_142d7ab78[];
extern "C" uint32_t FUN_14108a550(const char* name);
void* FUN_1412287e0(char* self, uint32_t id) {
    uint32_t v;
    if ((DAT_145ada95c & 1) == 0) {
        DAT_145ada95c |= 1;
        v = FUN_14108a550(DAT_142d7ab78);
        DAT_145ada958 = v;
    } else {
        v = DAT_145ada958;
    }
    if (v == id && self) {
        return self + 0xd0;
    }
    return 0;
}
}   // namespace f4m_1412287e0

// @f4 0x141228850
namespace f4m_141228850 {
extern "C" uint32_t DAT_145ada954;
extern "C" uint32_t DAT_145ada950;
extern "C" const char DAT_142d7ab50[];
extern "C" uint32_t FUN_14108a550(const char* name);
void* FUN_141228850(char* self, uint32_t id) {
    uint32_t v;
    if ((DAT_145ada954 & 1) == 0) {
        DAT_145ada954 |= 1;
        v = FUN_14108a550(DAT_142d7ab50);
        DAT_145ada950 = v;
    } else {
        v = DAT_145ada950;
    }
    if (v == id && self) {
        return self + 0xd0;
    }
    return 0;
}
}   // namespace f4m_141228850

// @f4 0x1412288c0
namespace f4m_1412288c0 {
extern "C" {
uint32_t FUN_14108a550(const void* s);
extern const uint8_t DAT_142d7ab50[];
extern uint32_t DAT_145ada954;
extern uint32_t DAT_145ada950;
}

void* FUN_1412288c0(uint8_t* obj, uint32_t id)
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
        return obj + 288;
    }
    return nullptr;
}
}   // namespace f4m_1412288c0

// @f4 0x141228930
namespace f4m_141228930 {
struct Object;

struct Membere0_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0xe0];
	Membere0_Object ke0;
};

unsigned int FUN_1412218b0();

unsigned int FUN_141228930(Object* apThis, unsigned int auiArg1)
{
	unsigned int r0 = FUN_1412218b0();
	if ((unsigned int)r0 == (unsigned int)auiArg1)
	{
	if (apThis)
	{
	return (unsigned int)&apThis->ke0;
	}
	}
	return 0;
}
}   // namespace f4m_141228930

// @f4 0x141228970
namespace f4m_141228970 {
extern "C" {
uint32_t FUN_14108a550(const void* s);
extern const uint8_t DAT_142d7ab98[];
extern uint32_t DAT_145ada964;
extern uint32_t DAT_145ada960;
}

void* FUN_141228970(uint8_t* obj, uint32_t id)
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
        return obj + 216;
    }
    return nullptr;
}
}   // namespace f4m_141228970

// @f4 0x1412289e0
namespace f4m_1412289e0 {
extern "C" {
uint32_t FUN_14108a550(const void* s);
extern const uint8_t DAT_142d7ab98[];
extern uint32_t DAT_145ada964;
extern uint32_t DAT_145ada960;
}

void* FUN_1412289e0(uint8_t* obj, uint32_t id)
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
        return obj + 152;
    }
    return nullptr;
}
}   // namespace f4m_1412289e0

// @f4 0x141228a50
namespace f4m_141228a50 {
extern "C" uint32_t DAT_145ada964;
extern "C" uint32_t DAT_145ada960;
extern "C" const char DAT_142d7ab98[];
extern "C" uint32_t FUN_14108a550(const char* name);
void* FUN_141228a50(char* self, uint32_t id) {
    uint32_t v;
    if ((DAT_145ada964 & 1) == 0) {
        DAT_145ada964 |= 1;
        v = FUN_14108a550(DAT_142d7ab98);
        DAT_145ada960 = v;
    } else {
        v = DAT_145ada960;
    }
    if (v == id && self) {
        return self + 0xd0;
    }
    return 0;
}
}   // namespace f4m_141228a50

// @f4 0x141228ac0
namespace f4m_141228ac0 {
extern "C" {
uint32_t FUN_14108a550(const void* s);
extern const uint8_t DAT_142d7ac00[];
extern uint32_t DAT_145ada984;
extern uint32_t DAT_145ada980;
}

void* FUN_141228ac0(uint8_t* obj, uint32_t id)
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
        return obj + 152;
    }
    return nullptr;
}
}   // namespace f4m_141228ac0

// @f4 0x141228b30
namespace f4m_141228b30 {
extern "C" {
uint32_t FUN_14108a550(const void* s);
extern const uint8_t DAT_142d7abe8[];
extern uint32_t DAT_145ada97c;
extern uint32_t DAT_145ada978;
}

void* FUN_141228b30(uint8_t* obj, uint32_t id)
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
        return obj + 152;
    }
    return nullptr;
}
}   // namespace f4m_141228b30

// @f4 0x141228ba0
namespace f4m_141228ba0 {
extern "C" {
uint32_t FUN_14108a550(const void* s);
extern const uint8_t DAT_142d7abc8[];
extern uint32_t DAT_145ada974;
extern uint32_t DAT_145ada970;
}

void* FUN_141228ba0(uint8_t* obj, uint32_t id)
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
        return obj + 152;
    }
    return nullptr;
}
}   // namespace f4m_141228ba0

// @f4 0x141228c10
namespace f4m_141228c10 {
extern "C" {
uint32_t FUN_14108a550(const void* s);
extern const uint8_t DAT_142d7ab30[];
extern uint32_t DAT_145ada94c;
extern uint32_t DAT_145ada948;
}

void* FUN_141228c10(uint8_t* obj, uint32_t id)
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
        return obj + 152;
    }
    return nullptr;
}
}   // namespace f4m_141228c10

// @f4 0x141228c80
namespace f4m_141228c80 {
extern "C" {
uint32_t FUN_14108a550(const void* s);
extern const uint8_t DAT_142d7ab30[];
extern uint32_t DAT_145ada94c;
extern uint32_t DAT_145ada948;
}

void* FUN_141228c80(uint8_t* obj, uint32_t id)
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
        return obj + 232;
    }
    return nullptr;
}
}   // namespace f4m_141228c80

// @f4 0x141228cf0
namespace f4m_141228cf0 {
extern "C" {
uint32_t FUN_14108a550(const void* s);
extern const uint8_t DAT_142d7abb0[];
extern uint32_t DAT_145ada96c;
extern uint32_t DAT_145ada968;
}

void* FUN_141228cf0(uint8_t* obj, uint32_t id)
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
        return obj + 152;
    }
    return nullptr;
}
}   // namespace f4m_141228cf0

// @f4 0x141228d60
namespace f4m_141228d60 {
extern "C" {
uint32_t FUN_14108a550(const void* s);
extern const uint8_t DAT_142d74df0[];
extern uint32_t DAT_145ada044;
extern uint32_t DAT_145ada040;
}

void* FUN_141228d60(uint8_t* obj, uint32_t id)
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
        return obj + 152;
    }
    return nullptr;
}
}   // namespace f4m_141228d60

// @f4 0x141228dd0
namespace f4m_141228dd0 {
extern "C" {
uint32_t FUN_14108a550(const void* s);
extern const uint8_t DAT_142d7ab10[];
extern uint32_t DAT_145ada944;
extern uint32_t DAT_145ada940;
}

void* FUN_141228dd0(uint8_t* obj, uint32_t id)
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
        return obj + 216;
    }
    return nullptr;
}
}   // namespace f4m_141228dd0

// @f4 0x141228e40
namespace f4m_141228e40 {
extern "C" {
uint32_t FUN_14108a550(const void* s);
extern const uint8_t DAT_142d7ab10[];
extern uint32_t DAT_145ada944;
extern uint32_t DAT_145ada940;
}

void* FUN_141228e40(uint8_t* obj, uint32_t id)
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
        return obj + 152;
    }
    return nullptr;
}
}   // namespace f4m_141228e40

// @f4 0x141228eb0
namespace f4m_141228eb0 {
extern "C" uint32_t DAT_145ada944;
extern "C" uint32_t DAT_145ada940;
extern "C" const char DAT_142d7ab10[];
extern "C" uint32_t FUN_14108a550(const char* name);
void* FUN_141228eb0(char* self, uint32_t id) {
    uint32_t v;
    if ((DAT_145ada944 & 1) == 0) {
        DAT_145ada944 |= 1;
        v = FUN_14108a550(DAT_142d7ab10);
        DAT_145ada940 = v;
    } else {
        v = DAT_145ada940;
    }
    if (v == id && self) {
        return self + 0xd0;
    }
    return 0;
}
}   // namespace f4m_141228eb0

// @f4 0x141228f20
namespace f4m_141228f20 {
extern int DAT_145ada95c;
extern int DAT_145ada958;

int FUN_14108a550(const char* name);

// Stand-in for CombatPathT<...>; only the requested sub-object field is needed.
struct CombatPath {
    char reserved[0x98];
    void* straightPathRequest;
};

// Virtual slot 16 of CombatPathT<CombatSharedPathT<CombatPath>,
// CombatPathRequestStraightPath, CombatPathDestinationLocation>: returns the
// embedded straight-path request object when the requested type id matches.
// src: RTTI (owner) plus a reasoned name for the slot's behaviour.
void* GetStraightPathRequest(void* self, int id)
{
    int guard = DAT_145ada95c;
    int typeId;
    if ((guard & 1) == 0) {
        DAT_145ada95c = guard | 1;
        typeId = FUN_14108a550("CombatPathRequestStraightPath");
        DAT_145ada958 = typeId;
    } else {
        typeId = DAT_145ada958;
    }
    if (typeId != id || self == NULL) {
        return NULL;
    }
    return &((CombatPath*)self)->straightPathRequest;
}
}   // namespace f4m_141228f20

// @f4 0x141228f90
namespace f4m_141228f90 {
// The path part of the combat path object.
struct CombatPathData
{
    uint8_t pathData[0x98];
};

// The request part (CombatPathRequestWeightedMultiGoal), the second base at 0x98.
struct WeightedMultiGoalRequest
{
    uint64_t requestData;
};

// CombatPathT<CombatSharedPathT<CombatPath, ..., CombatPathRequestWeightedMultiGoal, ...>, CombatPathDestinationLocations>
class WeightedMultiGoalCombatPath : public CombatPathData, public WeightedMultiGoalRequest
{
public:
    WeightedMultiGoalRequest* FUN_141228f90(uint32_t type);
};

extern uint32_t DAT_145ada954;
extern uint32_t DAT_145ada950;

uint32_t FUN_14108a550(const char* typeName);

// Returns the request part when asked for the request type, otherwise null.
WeightedMultiGoalRequest* WeightedMultiGoalCombatPath::FUN_141228f90(uint32_t type)
{
    if (!(DAT_145ada954 & 1))
    {
        DAT_145ada954 |= 1;
        DAT_145ada950 = FUN_14108a550("CombatPathRequestWeightedMultiGoal");
    }
    if (DAT_145ada950 == type)
        return this;
    return 0;
}
}   // namespace f4m_141228f90
