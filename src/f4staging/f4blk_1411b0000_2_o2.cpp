// src/f4staging/f4blk_1411b0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <type_traits>

// @f4 0x1411b2370
namespace f4m_1411b2370 {
struct UnkStruct_1410d8d10 {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" UnkStruct_1410d8d10* FUN_1411b5f90();

extern "C" uint32_t FUN_1411b2370()
{
    UnkStruct_1410d8d10* ptr = FUN_1411b5f90();
    uint32_t val = ptr->unk18;
    val += 3;
    val &= 0xfffffffc;
    return val;
}
}   // namespace f4m_1411b2370

// @f4 0x1411b2390
namespace f4m_1411b2390 {
void FUN_1411aeec0();

void FUN_1411b2390(void)
{
    FUN_1411aeec0();
    return;
}
}   // namespace f4m_1411b2390

// @f4 0x1411b23a0
namespace f4m_1411b23a0 {
void FUN_1411aef50();

void FUN_1411b23a0(void)
{
    FUN_1411aef50();
    return;
}
}   // namespace f4m_1411b23a0

// @f4 0x1411b23b0
namespace f4m_1411b23b0 {
void FUN_1411aefe0();

void FUN_1411b23b0(void)
{
    FUN_1411aefe0();
    return;
}
}   // namespace f4m_1411b23b0

// @f4 0x1411b23c0
namespace f4m_1411b23c0 {
void FUN_1411af070();

void FUN_1411b23c0(void)
{
    FUN_1411af070();
    return;
}
}   // namespace f4m_1411b23c0

// @f4 0x1411b23d0
namespace f4m_1411b23d0 {
void FUN_1411af100();

void FUN_1411b23d0(void)
{
    FUN_1411af100();
    return;
}
}   // namespace f4m_1411b23d0

// @f4 0x1411b23e0
namespace f4m_1411b23e0 {
void FUN_1411af190();

void FUN_1411b23e0(void)
{
    FUN_1411af190();
    return;
}
}   // namespace f4m_1411b23e0

// @f4 0x1411b23f0
namespace f4m_1411b23f0 {
void FUN_1411af220();

void FUN_1411b23f0(void)
{
    FUN_1411af220();
    return;
}
}   // namespace f4m_1411b23f0

// @f4 0x1411b2400
namespace f4m_1411b2400 {
void FUN_1411af2d0();

void FUN_1411b2400(void)
{
    FUN_1411af2d0();
    return;
}
}   // namespace f4m_1411b2400

// @f4 0x1411b2410
namespace f4m_1411b2410 {
void FUN_1411af380();

void FUN_1411b2410(void)
{
    FUN_1411af380();
    return;
}
}   // namespace f4m_1411b2410

// @f4 0x1411b2420
namespace f4m_1411b2420 {
void FUN_1411af430();

void FUN_1411b2420(void)
{
    FUN_1411af430();
    return;
}
}   // namespace f4m_1411b2420

// @f4 0x1411b2430
namespace f4m_1411b2430 {
void FUN_1411af4e0();

void FUN_1411b2430(void)
{
    FUN_1411af4e0();
    return;
}
}   // namespace f4m_1411b2430

// @f4 0x1411b2440
namespace f4m_1411b2440 {
void FUN_1411af590();

void FUN_1411b2440(void)
{
    FUN_1411af590();
    return;
}
}   // namespace f4m_1411b2440

// @f4 0x1411b2450
namespace f4m_1411b2450 {
extern "C" uint32_t DAT_145a594f8;
extern "C" uint32_t DAT_145a594fc;
extern "C" uint32_t FUN_14108a550(const char* name);

// An object whose destination subobject sits at 0x130.  src: reasoned name
struct DestinationOwner
{
    uint8_t m_auGap00[0x130];
    uint8_t m_kDestination[1];  // 0x130
};

// src: reasoned name — checks the cached destination-type hash and returns the subobject.
void* FUN_1411b2450(DestinationOwner* obj, uint32_t type)
{
    if ((DAT_145a594fc & 1) == 0)
    {
        DAT_145a594fc |= 1;
        DAT_145a594f8 = FUN_14108a550("CombatPathDestinationLocation");
    }

    if (DAT_145a594f8 == type && obj != NULL)
        return obj->m_kDestination;

    return NULL;
}
}   // namespace f4m_1411b2450

// @f4 0x1411b24c0
namespace f4m_1411b24c0 {
extern "C" {
uint32_t FUN_14108a550(const void* s);
extern const uint8_t DAT_142d0e8d8[];
extern uint32_t DAT_145a5ce34;
extern uint32_t DAT_145a5ce30;
}

void* FUN_1411b24c0(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(DAT_145a5ce34 & 1)) {
        DAT_145a5ce34 |= 1;
        val = FUN_14108a550(DAT_142d0e8d8);
        DAT_145a5ce30 = val;
    } else {
        val = DAT_145a5ce30;
    }
    if (val == id && obj) {
        return obj + 320;
    }
    return nullptr;
}
}   // namespace f4m_1411b24c0

// @f4 0x1411b2530
namespace f4m_1411b2530 {
extern "C" {
uint32_t FUN_14108a550(const void* s);
extern const uint8_t DAT_142d0e8d8[];
extern uint32_t DAT_145a5ce34;
extern uint32_t DAT_145a5ce30;
}

void* FUN_1411b2530(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(DAT_145a5ce34 & 1)) {
        DAT_145a5ce34 |= 1;
        val = FUN_14108a550(DAT_142d0e8d8);
        DAT_145a5ce30 = val;
    } else {
        val = DAT_145a5ce30;
    }
    if (val == id && obj) {
        return obj + 288;
    }
    return nullptr;
}
}   // namespace f4m_1411b2530

// @f4 0x1411b25a0
namespace f4m_1411b25a0 {
extern "C" {
uint32_t FUN_14108a550(const void* s);
extern const uint8_t DAT_142d08f58[];
extern uint32_t DAT_145a594fc;
extern uint32_t DAT_145a594f8;
}

void* FUN_1411b25a0(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(DAT_145a594fc & 1)) {
        DAT_145a594fc |= 1;
        val = FUN_14108a550(DAT_142d08f58);
        DAT_145a594f8 = val;
    } else {
        val = DAT_145a594f8;
    }
    if (val == id && obj) {
        return obj + 248;
    }
    return nullptr;
}
}   // namespace f4m_1411b25a0

// @f4 0x1411b2610
namespace f4m_1411b2610 {
// Combat path, virtual slot 8: returns the path's destination-policy part when asked for the type registered under
// "CombatPathDestinationNone" (registering it on first use), else null.

uint32_t FUN_14108a550(const char* a_typeName);

extern uint32_t DAT_145a5ce30;
extern uint32_t DAT_145a5ce34;

class CombatPathDestinationNone
{
public:
	uint64_t unk00;  // 00
};

class CombatPathBase1411b2610
{
public:
	uint64_t unk000;  // 000
	uint64_t unk008;  // 008
	uint64_t unk010;  // 010
	uint64_t unk018;  // 018
	uint64_t unk020;  // 020
	uint64_t unk028;  // 028
	uint64_t unk030;  // 030
	uint64_t unk038;  // 038
	uint64_t unk040;  // 040
	uint64_t unk048;  // 048
	uint64_t unk050;  // 050
	uint64_t unk058;  // 058
	uint64_t unk060;  // 060
	uint64_t unk068;  // 068
	uint64_t unk070;  // 070
	uint64_t unk078;  // 078
	uint64_t unk080;  // 080
	uint64_t unk088;  // 088
	uint64_t unk090;  // 090
	uint64_t unk098;  // 098
	uint64_t unk0A0;  // 0A0
	uint64_t unk0A8;  // 0A8
	uint64_t unk0B0;  // 0B0
	uint64_t unk0B8;  // 0B8
	uint64_t unk0C0;  // 0C0
	uint64_t unk0C8;  // 0C8
	uint64_t unk0D0;  // 0D0
	uint64_t unk0D8;  // 0D8
	uint64_t unk0E0;  // 0E0
	uint64_t unk0E8;  // 0E8
	uint64_t unk0F0;  // 0F0
	uint64_t unk0F8;  // 0F8
	uint64_t unk100;  // 100
};

class CombatPath1411b2610 : public CombatPathBase1411b2610, public CombatPathDestinationNone
{
public:
	void* FUN_1411b2610(uint32_t a_typeID);
};

void* CombatPath1411b2610::FUN_1411b2610(uint32_t a_typeID)
{
	if (!(DAT_145a5ce34 & 1)) {
		DAT_145a5ce34 |= 1;
		DAT_145a5ce30 = FUN_14108a550("CombatPathDestinationNone");
	}
	if (DAT_145a5ce30 == a_typeID)
		return static_cast<CombatPathDestinationNone*>(this);
	return 0;
}
}   // namespace f4m_1411b2610

// @f4 0x1411b2680
namespace f4m_1411b2680 {
extern "C" {
uint32_t FUN_14108a550(const void* s);
extern const uint8_t DAT_142d0e8d8[];
extern uint32_t DAT_145a5ce34;
extern uint32_t DAT_145a5ce30;
}

void* FUN_1411b2680(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(DAT_145a5ce34 & 1)) {
        DAT_145a5ce34 |= 1;
        val = FUN_14108a550(DAT_142d0e8d8);
        DAT_145a5ce30 = val;
    } else {
        val = DAT_145a5ce30;
    }
    if (val == id && obj) {
        return obj + 232;
    }
    return nullptr;
}
}   // namespace f4m_1411b2680

// @f4 0x1411b26f0
namespace f4m_1411b26f0 {
extern int DAT_145a594fc;
extern int DAT_145a594f8;
int FUN_14108a550(const char*);

void* FUN_1411b26f0(void* a1, int a2)
{
    int& flag = DAT_145a594fc;
    if ((flag & 1) == 0)
    {
        flag = flag | 1;
        int result = FUN_14108a550("CombatPathDestinationLocation");
        DAT_145a594f8 = result;
    }
    if (DAT_145a594f8 == a2 && a1 != nullptr)
    {
        return static_cast<char*>(a1) + 0xd8;
    }
    return nullptr;
}
}   // namespace f4m_1411b26f0

// @f4 0x1411b2760
namespace f4m_1411b2760 {
extern "C" {
    extern uint32_t DAT_145a5ce34;
    extern uint32_t DAT_145a5ce30;
    uint32_t FUN_14108a550(const char* name);
}

struct _Base_1411b2760 {
    uint8_t unk00[0xe8];
};

struct _Derived_1411b2760 : _Base_1411b2760 {
    uint32_t dummy;
};

// Looks up cached RTTI/type id for "CombatPathDestinationNone" and casts obj with offset adjustment.
// src: reasoned name
// src: RTTI
_Derived_1411b2760* Cast_1411b2760(void* obj, uint32_t typeId) {
    uint32_t guard = DAT_145a5ce34;
    uint32_t id;
    if (!(guard & 1)) {
        DAT_145a5ce34 = guard | 1;
        id = FUN_14108a550("CombatPathDestinationNone");
        DAT_145a5ce30 = id;
    } else {
        id = DAT_145a5ce30;
    }
    return (id == typeId && obj) ? (_Derived_1411b2760*)((uint8_t*)obj + 0xe8) : 0;
}
}   // namespace f4m_1411b2760

// @f4 0x1411b27d0
namespace f4m_1411b27d0 {
extern "C" {
uint32_t FUN_14108a550(const void* s);
extern const uint8_t DAT_142d0e8d8[];
extern uint32_t DAT_145a5ce34;
extern uint32_t DAT_145a5ce30;
}

void* FUN_1411b27d0(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(DAT_145a5ce34 & 1)) {
        DAT_145a5ce34 |= 1;
        val = FUN_14108a550(DAT_142d0e8d8);
        DAT_145a5ce30 = val;
    } else {
        val = DAT_145a5ce30;
    }
    if (val == id && obj) {
        return obj + 200;
    }
    return nullptr;
}
}   // namespace f4m_1411b27d0

// @f4 0x1411b2840
namespace f4m_1411b2840 {
extern "C" {
uint32_t FUN_14108a550(const void* s);
extern const uint8_t DAT_142d08f58[];
extern uint32_t DAT_145a594fc;
extern uint32_t DAT_145a594f8;
}

void* FUN_1411b2840(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(DAT_145a594fc & 1)) {
        DAT_145a594fc |= 1;
        val = FUN_14108a550(DAT_142d08f58);
        DAT_145a594f8 = val;
    } else {
        val = DAT_145a594f8;
    }
    if (val == id && obj) {
        return obj + 160;
    }
    return nullptr;
}
}   // namespace f4m_1411b2840

// @f4 0x1411b28b0
namespace f4m_1411b28b0 {
extern "C" {
uint32_t FUN_14108a550(const void* s);
extern const uint8_t DAT_142d0e8d8[];
extern uint32_t DAT_145a5ce34;
extern uint32_t DAT_145a5ce30;
}

void* FUN_1411b28b0(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(DAT_145a5ce34 & 1)) {
        DAT_145a5ce34 |= 1;
        val = FUN_14108a550(DAT_142d0e8d8);
        DAT_145a5ce30 = val;
    } else {
        val = DAT_145a5ce30;
    }
    if (val == id && obj) {
        return obj + 176;
    }
    return nullptr;
}
}   // namespace f4m_1411b28b0

// @f4 0x1411b2920
namespace f4m_1411b2920 {
struct CombatPathDestinationNone {};

struct SearchWanderPath
{
    std::aligned_storage<0x90, 8>::type pathAndRequest;
    CombatPathDestinationNone destination;
};

extern uint32_t DAT_145a5ce30;
extern uint32_t DAT_145a5ce34;
uint32_t FUN_14108a550(const char* typeName);

CombatPathDestinationNone* FUN_1411b2920(SearchWanderPath* path, uint32_t type)
{
    uint32_t destinationType;
    const uint32_t initialized = DAT_145a5ce34;
    if (!(initialized & 1))
    {
        DAT_145a5ce34 = initialized | 1;
        destinationType = FUN_14108a550("CombatPathDestinationNone");
        DAT_145a5ce30 = destinationType;
    }
    else
    {
        destinationType = DAT_145a5ce30;
    }
    if (destinationType == type && path)
        return &path->destination;
    return 0;
}
}   // namespace f4m_1411b2920

// @f4 0x1411b2990
namespace f4m_1411b2990 {
// The sub-object handed out at 0xD0.
struct SubObject
{
    int unk00;
};

// The object being queried.
struct SomeObject
{
    void* unk000;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    SubObject target;  // D0
};

uint32_t FUN_1411aec20(SomeObject* object);

// Hands out the sub-object when the object reports the wanted kind.
SubObject* FUN_1411b2990(SomeObject* object, uint32_t kind)
{
    if (FUN_1411aec20(object) == kind && object != 0)
        return &object->target;
    return 0;
}
}   // namespace f4m_1411b2990

// @f4 0x1411b29d0
namespace f4m_1411b29d0 {
struct Actor
{
    uint8_t unknown000[0xd0];
    uint8_t unknown0d0;
};

uint32_t FUN_1411aed00(Actor* object, uint32_t typeId);

uint8_t* FUN_1411b29d0(Actor* object, uint32_t typeId)
{
    if (FUN_1411aed00(object, typeId) == typeId && object != NULL)
        return &object->unknown0d0;
    return NULL;
}
}   // namespace f4m_1411b29d0

// @f4 0x1411b2a10
namespace f4m_1411b2a10 {
struct Actor
{
    uint8_t unknown000[0xd0];
    uint8_t unknown0d0;
};

uint32_t FUN_1411aede0(Actor* object, uint32_t typeId);

uint8_t* FUN_1411b2a10(Actor* object, uint32_t typeId)
{
    if (FUN_1411aede0(object, typeId) == typeId && object != NULL)
        return &object->unknown0d0;
    return NULL;
}
}   // namespace f4m_1411b2a10

// @f4 0x1411b2a50
namespace f4m_1411b2a50 {
int FUN_1411aec20(void* a1);

void* FUN_1411b2a50(void* a1, int a2)
{
    int result = FUN_1411aec20(a1);
    if (result == a2 && a1 != nullptr)
    {
        return static_cast<char*>(a1) + 0x98;
    }
    return nullptr;
}
}   // namespace f4m_1411b2a50

// @f4 0x1411b2a90
namespace f4m_1411b2a90 {
int FUN_1411aed00(void* a1);

void* FUN_1411b2a90(void* a1, int a2)
{
    int result = FUN_1411aed00(a1);
    if (result == a2 && a1 != nullptr)
    {
        return static_cast<char*>(a1) + 0x98;
    }
    return nullptr;
}
}   // namespace f4m_1411b2a90

// @f4 0x1411b2ad0
namespace f4m_1411b2ad0 {
int FUN_1411aede0(void* a1);

void* FUN_1411b2ad0(void* a1, int a2)
{
    int result = FUN_1411aede0(a1);
    if (result == a2 && a1 != nullptr)
    {
        return static_cast<char*>(a1) + 0x98;
    }
    return nullptr;
}
}   // namespace f4m_1411b2ad0

// @f4 0x1411b2b10
namespace f4m_1411b2b10 {
int FUN_1411aec20(void* a1);

void* FUN_1411b2b10(void* a1, int a2)
{
    int result = FUN_1411aec20(a1);
    if (result == a2 && a1 != nullptr)
    {
        return static_cast<char*>(a1) + 0x78;
    }
    return nullptr;
}
}   // namespace f4m_1411b2b10

// @f4 0x1411b2b50
namespace f4m_1411b2b50 {
int FUN_1411aed00(void* a1);

void* FUN_1411b2b50(void* a1, int a2)
{
    int result = FUN_1411aed00(a1);
    if (result == a2 && a1 != nullptr)
    {
        return static_cast<char*>(a1) + 0x78;
    }
    return nullptr;
}
}   // namespace f4m_1411b2b50

// @f4 0x1411b2b90
namespace f4m_1411b2b90 {
int FUN_1411aede0(void* a1);

void* FUN_1411b2b90(void* a1, int a2)
{
    int result = FUN_1411aede0(a1);
    if (result == a2 && a1 != nullptr)
    {
        return static_cast<char*>(a1) + 0x78;
    }
    return nullptr;
}
}   // namespace f4m_1411b2b90

// @f4 0x1411b2bd0
namespace f4m_1411b2bd0 {
int FUN_1411aec20(void* a1);

void* FUN_1411b2bd0(void* a1, int a2)
{
    int result = FUN_1411aec20(a1);
    if (result == a2 && a1 != nullptr)
    {
        return static_cast<char*>(a1) + 0x40;
    }
    return nullptr;
}
}   // namespace f4m_1411b2bd0

// @f4 0x1411b2c10
namespace f4m_1411b2c10 {
int FUN_1411aed00(void* a1);

void* FUN_1411b2c10(void* a1, int a2)
{
    int result = FUN_1411aed00(a1);
    if (result == a2 && a1 != nullptr)
    {
        return static_cast<char*>(a1) + 0x40;
    }
    return nullptr;
}
}   // namespace f4m_1411b2c10

// @f4 0x1411b2c50
namespace f4m_1411b2c50 {
int FUN_1411aede0(void* a1);

void* FUN_1411b2c50(void* a1, int a2)
{
    int result = FUN_1411aede0(a1);
    if (result == a2 && a1 != nullptr)
    {
        return static_cast<char*>(a1) + 0x40;
    }
    return nullptr;
}
}   // namespace f4m_1411b2c50

// @f4 0x1411b2c90
namespace f4m_1411b2c90 {
void FUN_140872020();

void FUN_1411b2c90(void)
{
    FUN_140872020();
    return;
}
}   // namespace f4m_1411b2c90

// @f4 0x1411b2ca0
namespace f4m_1411b2ca0 {
void FUN_140872020();

void FUN_1411b2ca0(void)
{
    FUN_140872020();
    return;
}
}   // namespace f4m_1411b2ca0

// @f4 0x1411b2cb0
namespace f4m_1411b2cb0 {
void FUN_140872020();

void FUN_1411b2cb0(void)
{
    FUN_140872020();
    return;
}
}   // namespace f4m_1411b2cb0

// @f4 0x1411b2cc0
namespace f4m_1411b2cc0 {
void FUN_1408720a0();

void FUN_1411b2cc0(void)
{
    FUN_1408720a0();
    return;
}
}   // namespace f4m_1411b2cc0

// @f4 0x1411b2cd0
namespace f4m_1411b2cd0 {
void FUN_1408720a0();

void FUN_1411b2cd0(void)
{
    FUN_1408720a0();
    return;
}
}   // namespace f4m_1411b2cd0

// @f4 0x1411b2ce0
namespace f4m_1411b2ce0 {
void FUN_1408720a0();

void FUN_1411b2ce0(void)
{
    FUN_1408720a0();
    return;
}
}   // namespace f4m_1411b2ce0

// @f4 0x1411b2cf0
namespace f4m_1411b2cf0 {
extern uint32_t DAT_145a59528, DAT_145a59524;
extern const char DAT_142d09110[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatCoveredPath; caches the registered type ID.
uint32_t FUN_1411b2cf0() {
    if (!(DAT_145a59528 & 1)) {
        DAT_145a59528 |= 1;
        return DAT_145a59524 = FUN_14108a550(DAT_142d09110);
    }
    return DAT_145a59524;
}
}   // namespace f4m_1411b2cf0

// @f4 0x1411b2d30
namespace f4m_1411b2d30 {
extern uint32_t DAT_145a59528, DAT_145a59524;
extern const char DAT_142d09110[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatCoveredPath; caches the registered type ID.
uint32_t FUN_1411b2d30() {
    if (!(DAT_145a59528 & 1)) {
        DAT_145a59528 |= 1;
        return DAT_145a59524 = FUN_14108a550(DAT_142d09110);
    }
    return DAT_145a59524;
}
}   // namespace f4m_1411b2d30

// @f4 0x1411b2d70
namespace f4m_1411b2d70 {
extern uint32_t DAT_145a59528;
extern uint32_t DAT_145a59524;
uint32_t FUN_14108a550(const char* typeName);

uint32_t FUN_1411b2d70()
{
    if (!(DAT_145a59528 & 1))
    {
        DAT_145a59528 |= 1;
        DAT_145a59524 = FUN_14108a550("CombatCoveredPath");
    }
    return DAT_145a59524;
}
}   // namespace f4m_1411b2d70

// @f4 0x1411b2db0
namespace f4m_1411b2db0 {
extern uint32_t DAT_145a594f4, DAT_145a594f0;
extern const char DAT_142d08f48[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatPath; caches the registered type ID.
uint32_t FUN_1411b2db0() {
    if (!(DAT_145a594f4 & 1)) {
        DAT_145a594f4 |= 1;
        return DAT_145a594f0 = FUN_14108a550(DAT_142d08f48);
    }
    return DAT_145a594f0;
}
}   // namespace f4m_1411b2db0

// @f4 0x1411b2df0
namespace f4m_1411b2df0 {
extern uint32_t DAT_145a594f4, DAT_145a594f0;
extern const char DAT_142d08f48[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatPath; caches the registered type ID.
uint32_t FUN_1411b2df0() {
    if (!(DAT_145a594f4 & 1)) {
        DAT_145a594f4 |= 1;
        return DAT_145a594f0 = FUN_14108a550(DAT_142d08f48);
    }
    return DAT_145a594f0;
}
}   // namespace f4m_1411b2df0

// @f4 0x1411b2e30
namespace f4m_1411b2e30 {
extern uint32_t DAT_145a594f4, DAT_145a594f0;
extern const char DAT_142d08f48[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatPath; caches the registered type ID.
uint32_t FUN_1411b2e30() {
    if (!(DAT_145a594f4 & 1)) {
        DAT_145a594f4 |= 1;
        return DAT_145a594f0 = FUN_14108a550(DAT_142d08f48);
    }
    return DAT_145a594f0;
}
}   // namespace f4m_1411b2e30

// @f4 0x1411b2ea0
namespace f4m_1411b2ea0 {
struct Object {
    uint8_t pad0[0xd0];
    void* field_d0;
};

void* FUN_1411b2ea0(Object* obj)
{
    return obj->field_d0;
}
}   // namespace f4m_1411b2ea0

// @f4 0x1411b2eb0
namespace f4m_1411b2eb0 {
struct Object {
    uint8_t pad0[0xd0];
    void* field_d0;
};

void* FUN_1411b2eb0(Object* obj)
{
    return obj->field_d0;
}
}   // namespace f4m_1411b2eb0

// @f4 0x1411b2ec0
namespace f4m_1411b2ec0 {
struct Object {
    uint8_t pad0[0xd0];
    void* field_d0;
};

void* FUN_1411b2ec0(Object* obj)
{
    return obj->field_d0;
}
}   // namespace f4m_1411b2ec0

// @f4 0x1411b2ed0
namespace f4m_1411b2ed0 {
struct Object {
    uint8_t pad0[0x98];
    void* field;
};

void* FUN_1411b2ed0(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_1411b2ed0

// @f4 0x1411b2ee0
namespace f4m_1411b2ee0 {
struct Object {
    uint8_t pad0[0x98];
    void* field;
};

void* FUN_1411b2ee0(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_1411b2ee0

// @f4 0x1411b2ef0
namespace f4m_1411b2ef0 {
struct Object {
    uint8_t pad0[0x98];
    void* field;
};

void* FUN_1411b2ef0(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_1411b2ef0

// @f4 0x1411b2f00
namespace f4m_1411b2f00 {
struct UnkObject {
    uint64_t unk00;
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
    void* unk78;
};

void* FUN_1411b2f00(UnkObject* self) {
    return self->unk78;
}
}   // namespace f4m_1411b2f00

// @f4 0x1411b2f10
namespace f4m_1411b2f10 {
struct UnkObject {
    uint64_t unk00;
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
    void* unk78;
};

void* FUN_1411b2f10(UnkObject* self) {
    return self->unk78;
}
}   // namespace f4m_1411b2f10

// @f4 0x1411b2f20
namespace f4m_1411b2f20 {
struct UnkObject {
    uint64_t unk00;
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
    void* unk78;
};

void* FUN_1411b2f20(UnkObject* self) {
    return self->unk78;
}
}   // namespace f4m_1411b2f20

// @f4 0x1411b2f30
namespace f4m_1411b2f30 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
};

void* FUN_1411b2f30(UnkObject* self) {
    return self->unk40;
}
}   // namespace f4m_1411b2f30

// @f4 0x1411b2f40
namespace f4m_1411b2f40 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
};

void* FUN_1411b2f40(UnkObject* self) {
    return self->unk40;
}
}   // namespace f4m_1411b2f40

// @f4 0x1411b2f50
namespace f4m_1411b2f50 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
};

void* FUN_1411b2f50(UnkObject* self) {
    return self->unk40;
}
}   // namespace f4m_1411b2f50

// @f4 0x1411b2f60
namespace f4m_1411b2f60 {
__int64 FUN_1411b2f60(const __int64* value)
{
    return *value;
}
}   // namespace f4m_1411b2f60

// @f4 0x1411b2f70
namespace f4m_1411b2f70 {
__int64 FUN_1411b2f70(const __int64* value)
{
    return *value;
}
}   // namespace f4m_1411b2f70

// @f4 0x1411b2f80
namespace f4m_1411b2f80 {
__int64 FUN_1411b2f80(const __int64* value)
{
    return *value;
}
}   // namespace f4m_1411b2f80

// @f4 0x1411b2f90
namespace f4m_1411b2f90 {
struct Object {
    uint8_t pad0[0xd0];
    void* field_d0;
};

void* FUN_1411b2f90(Object* obj)
{
    return obj->field_d0;
}
}   // namespace f4m_1411b2f90

// @f4 0x1411b2fa0
namespace f4m_1411b2fa0 {
struct Object {
    uint8_t pad0[0xd0];
    void* field_d0;
};

void* FUN_1411b2fa0(Object* obj)
{
    return obj->field_d0;
}
}   // namespace f4m_1411b2fa0

// @f4 0x1411b2fb0
namespace f4m_1411b2fb0 {
struct Object {
    uint8_t pad0[0xd0];
    void* field_d0;
};

void* FUN_1411b2fb0(Object* obj)
{
    return obj->field_d0;
}
}   // namespace f4m_1411b2fb0

// @f4 0x1411b2fc0
namespace f4m_1411b2fc0 {
struct Object {
    uint8_t pad0[0x98];
    void* field;
};

void* FUN_1411b2fc0(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_1411b2fc0

// @f4 0x1411b2fd0
namespace f4m_1411b2fd0 {
struct Object {
    uint8_t pad0[0x98];
    void* field;
};

void* FUN_1411b2fd0(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_1411b2fd0

// @f4 0x1411b2fe0
namespace f4m_1411b2fe0 {
struct Object {
    uint8_t pad0[0x98];
    void* field;
};

void* FUN_1411b2fe0(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_1411b2fe0

// @f4 0x1411b2ff0
namespace f4m_1411b2ff0 {
struct UnkObject {
    uint64_t unk00;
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
    void* unk78;
};

void* FUN_1411b2ff0(UnkObject* self) {
    return self->unk78;
}
}   // namespace f4m_1411b2ff0
