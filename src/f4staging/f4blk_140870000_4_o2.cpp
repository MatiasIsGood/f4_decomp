// src/f4staging/f4blk_140870000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <type_traits>

// @f4 0x140874c30
namespace f4m_140874c30 {
// src: reasoned name. Gives a 16-bit high part (virtual slot 1).
class HighPartSource {
public:
    virtual void Unk00();
    virtual uint32_t High();  // 01 (reasoned name)
};

// src: reasoned name. A packed id: the source of the high part and the low 16 bits.
struct PackedIdParts {
    HighPartSource* source;  // 00
    uint16_t low;            // 08
};

// src: reasoned name (the first parameter is the unused owner). Packs the high part and the low 16 bits.
uint32_t FUN_140874c30(void* owner, const PackedIdParts* parts)
{
    return (parts->source->High() << 16) | parts->low;
}
}   // namespace f4m_140874c30

// @f4 0x140874c60
namespace f4m_140874c60 {
class SizedSource;

// src: reasoned name. A description whose 32-bit size is at +0x18.
struct SizedInfo {
    char unk00[0x18];
    uint32_t size;  // 18
};

SizedInfo* FUN_140879730(SizedSource* source);  // the description of the source

// src: reasoned name (one instance of a size getter template). Returns the source's size rounded up to a multiple
// of 4.
uint32_t FUN_140874c60(SizedSource* source)
{
    return (FUN_140879730(source)->size + 3) & ~3u;
}
}   // namespace f4m_140874c60

// @f4 0x140874c80
namespace f4m_140874c80 {
void FUN_140871900();

void FUN_140874c80(void)
{
    FUN_140871900();
    return;
}
}   // namespace f4m_140874c80

// @f4 0x140874c90
namespace f4m_140874c90 {
void FUN_140871990();

void FUN_140874c90(void)
{
    FUN_140871990();
    return;
}
}   // namespace f4m_140874c90

// @f4 0x140874ca0
namespace f4m_140874ca0 {
void FUN_140871a20();

void FUN_140874ca0(void)
{
    FUN_140871a20();
    return;
}
}   // namespace f4m_140874ca0

// @f4 0x140874cb0
namespace f4m_140874cb0 {
void FUN_140871ab0();

void FUN_140874cb0(void)
{
    FUN_140871ab0();
    return;
}
}   // namespace f4m_140874cb0

// @f4 0x140874cc0
namespace f4m_140874cc0 {
void FUN_140871b40();

void FUN_140874cc0(void)
{
    FUN_140871b40();
    return;
}
}   // namespace f4m_140874cc0

// @f4 0x140874cd0
namespace f4m_140874cd0 {
void FUN_140871bf0();

void FUN_140874cd0(void)
{
    FUN_140871bf0();
    return;
}
}   // namespace f4m_140874cd0

// @f4 0x140874ce0
namespace f4m_140874ce0 {
void FUN_140871ca0();

void FUN_140874ce0(void)
{
    FUN_140871ca0();
    return;
}
}   // namespace f4m_140874ce0

// @f4 0x140874cf0
namespace f4m_140874cf0 {
void FUN_140871d50();

void FUN_140874cf0(void)
{
    FUN_140871d50();
    return;
}
}   // namespace f4m_140874cf0

// @f4 0x140874d00
namespace f4m_140874d00 {
extern int32_t DAT_145a59538;
extern int32_t DAT_145a59534;

int32_t FUN_14108a550(const char* name);

int32_t FUN_140874d00()
{
    int32_t flag = DAT_145a59538;
    if ((flag & 1) == 0) {
        flag |= 1;
        const char* name = "CombatChargingSearch";
        DAT_145a59538 = flag;
        int32_t result = FUN_14108a550(name);
        DAT_145a59534 = result;
        return result;
    }
    return DAT_145a59534;
}
}   // namespace f4m_140874d00

// @f4 0x140874d60
namespace f4m_140874d60 {
void FUN_140859e90(void* object, void* first, void* second, void** member, void* third);

// Calls FUN_140859e90 with the address of a local holding the object's member at +0x10.
void FUN_140874d60(char* object, void* first, void* second, void* third)
{
    void* member = object + 0x10;
    FUN_140859e90(object, first, second, &member, third);
}
}   // namespace f4m_140874d60

// @f4 0x140874d90
namespace f4m_140874d90 {
struct Pair_1424d56b0 {
    void* member;
    void* extra;
};

void FUN_140859dc0(void* object, void* first, void* second, Pair_1424d56b0* pair, void* fourth);

// Calls FUN_140859dc0 with a local pair of the object's member at +0x10 and the third argument.
void FUN_140874d90(char* object, void* first, void* second, void* third, void* fourth)
{
    Pair_1424d56b0 pair;
    pair.member = object + 0x10;
    pair.extra = third;
    FUN_140859dc0(object, first, second, &pair, fourth);
}
}   // namespace f4m_140874d90

// @f4 0x140874de0
namespace f4m_140874de0 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.

struct Actor
{
    uint8_t unknown000[0xd0];
    uint8_t unknown0d0;
};

extern uint32_t DAT_145a59500;
extern uint32_t DAT_145a59504;

uint32_t FUN_14108a550(const char* className);

uint8_t* FUN_140874de0(Actor* object, uint32_t typeID)
{
    uint32_t cachedTypeID;
    if ((DAT_145a59504 & 1) == 0)
    {
        DAT_145a59504 |= 1;
        cachedTypeID = FUN_14108a550("CombatPathDestinationActor");
        DAT_145a59500 = cachedTypeID;
    }
    else
    {
        cachedTypeID = DAT_145a59500;
    }
    if (cachedTypeID == typeID && object != NULL)
        return &object->unknown0d0;
    return NULL;
}
}   // namespace f4m_140874de0

// @f4 0x140874e50
namespace f4m_140874e50 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.

extern uint32_t DAT_145a594fc;
extern uint32_t DAT_145a594f8;

struct Location
{
    uint8_t unknown000[0x120];
    uint8_t unknown120;
};

uint32_t FUN_14108a550(const char* className);

uint8_t* FUN_140874e50(Location* object, uint32_t typeID)
{
    uint32_t cachedTypeID;
    if ((DAT_145a594fc & 1) == 0)
    {
        DAT_145a594fc |= 1;
        cachedTypeID = FUN_14108a550("CombatPathDestinationLocation");
        DAT_145a594f8 = cachedTypeID;
    }
    else
    {
        cachedTypeID = DAT_145a594f8;
    }
    if (cachedTypeID == typeID && object != NULL)
        return &object->unknown120;
    return NULL;
}
}   // namespace f4m_140874e50

// @f4 0x140874ec0
namespace f4m_140874ec0 {
struct CombatPathDestinationActor
{
    uint32_t targetHandle;
};

struct CombatPath
{
    std::aligned_storage<0x98, 8>::type pathState;
    CombatPathDestinationActor destination;
};

extern uint32_t DAT_145a59504;
extern uint32_t DAT_145a59500;

uint32_t FUN_14108a550(const char* typeName);

CombatPathDestinationActor* FUN_140874ec0(CombatPath* path, uint32_t requestedType)
{
    if (!(DAT_145a59504 & 1))
    {
        DAT_145a59504 |= 1;
        DAT_145a59500 = FUN_14108a550("CombatPathDestinationActor");
    }
    if (DAT_145a59500 == requestedType && path)
    {
        return &path->destination;
    }
    return 0;
}
}   // namespace f4m_140874ec0

// @f4 0x140874f30
namespace f4m_140874f30 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.

struct Location
{
    uint8_t unknown000[0xe8];
    uint8_t unknown0e8;
};

extern uint32_t DAT_145a594fc;
extern uint32_t DAT_145a594f8;

uint32_t FUN_14108a550(const char* className);

uint8_t* FUN_140874f30(Location* object, uint32_t typeId)
{
    uint32_t flags = DAT_145a594fc;
    uint32_t cachedTypeId;
    if ((flags & 1) == 0)
    {
        DAT_145a594fc = flags | 1;
        cachedTypeId = FUN_14108a550("CombatPathDestinationLocation");
        DAT_145a594f8 = cachedTypeId;
    }
    else
    {
        cachedTypeId = DAT_145a594f8;
    }
    if (cachedTypeId == typeId && object != NULL)
        return &object->unknown0e8;
    return NULL;
}
}   // namespace f4m_140874f30

// @f4 0x140874fa0
namespace f4m_140874fa0 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.

extern uint32_t DAT_145a59504;
extern uint32_t DAT_145a59500;

struct Actor
{
    uint8_t unknown000[0x78];
    uint8_t unknown078;
};

uint32_t FUN_14108a550(const char* name);

uint8_t* FUN_140874fa0(Actor* actor, uint32_t typeId)
{
    uint32_t flags = DAT_145a59504;
    uint32_t cachedTypeId;
    if ((flags & 1) == 0)
    {
        DAT_145a59504 = flags | 1;
        cachedTypeId = FUN_14108a550("CombatPathDestinationActor");
        DAT_145a59500 = cachedTypeId;
    }
    else
    {
        cachedTypeId = DAT_145a59500;
    }
    if (cachedTypeId == typeId && actor != NULL)
        return &actor->unknown078;
    return NULL;
}
}   // namespace f4m_140874fa0
