// src/f4staging/f4blk_141220000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>

// @f4 0x141227000
namespace f4m_141227000 {
struct CombatPathDestinationLocation;

struct RotatingCombatPath
{
    CombatPathDestinationLocation* Destination()
    {
        const size_t destinationOffset = 0xa0;
        return reinterpret_cast<CombatPathDestinationLocation*>(reinterpret_cast<char*>(this) + destinationOffset);
    }
};

extern uint32_t DAT_145a594fc;
extern uint32_t DAT_145a594f8;
uint32_t FUN_14108a550(const char* typeName);

inline uint32_t DestinationLocationType()
{
    uint32_t type;
    if (!(DAT_145a594fc & 1))
    {
        DAT_145a594fc |= 1;
        type = DAT_145a594f8 = FUN_14108a550("CombatPathDestinationLocation");
    }
    else
    {
        type = DAT_145a594f8;
    }
    return type;
}

CombatPathDestinationLocation* FUN_141227000(RotatingCombatPath* path, uint32_t requestedType)
{
    if (DestinationLocationType() == requestedType && path)
        return path->Destination();
    return 0;
}
}   // namespace f4m_141227000

// @f4 0x141227070
namespace f4m_141227070 {
extern int DAT_145a59504;
extern int DAT_145a59500;
int FUN_14108a550(const char*);

void* FUN_141227070(void* a1, int a2)
{
    int& flag = DAT_145a59504;
    if ((flag & 1) == 0)
    {
        flag = flag | 1;
        int result = FUN_14108a550("CombatPathDestinationActor");
        DAT_145a59500 = result;
    }
    if (DAT_145a59500 == a2 && a1 != nullptr)
    {
        return static_cast<char*>(a1) + 0x98;
    }
    return nullptr;
}
}   // namespace f4m_141227070

// @f4 0x1412270e0
namespace f4m_1412270e0 {
extern "C" {
uint32_t FUN_14108a550(const void* s);
extern const uint8_t DAT_142d08f58[];
extern uint32_t DAT_145a594fc;
extern uint32_t DAT_145a594f8;
}

void* FUN_1412270e0(uint8_t* obj, uint32_t id)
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
}   // namespace f4m_1412270e0

// @f4 0x141227150
namespace f4m_141227150 {
extern "C" {
uint32_t FUN_14108a550(const void* s);
extern const uint8_t DAT_142d7ac40[];
extern uint32_t DAT_145ada994;
extern uint32_t DAT_145ada990;
}

void* FUN_141227150(uint8_t* obj, uint32_t id)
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
        return obj + 152;
    }
    return nullptr;
}
}   // namespace f4m_141227150

// @f4 0x1412271c0
namespace f4m_1412271c0 {
extern "C" {
uint32_t FUN_14108a550(const void* s);
extern const uint8_t DAT_142d08f58[];
extern uint32_t DAT_145a594fc;
extern uint32_t DAT_145a594f8;
}

void* FUN_1412271c0(uint8_t* obj, uint32_t id)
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
}   // namespace f4m_1412271c0

// @f4 0x141227230
namespace f4m_141227230 {
extern "C" {
uint32_t FUN_14108a550(const void* s);
extern const uint8_t DAT_142d7ac20[];
extern uint32_t DAT_145ada98c;
extern uint32_t DAT_145ada988;
}

void* FUN_141227230(uint8_t* obj, uint32_t id)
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
        return obj + 184;
    }
    return nullptr;
}
}   // namespace f4m_141227230

// @f4 0x1412272a0
namespace f4m_1412272a0 {
extern "C" {
uint32_t FUN_14108a550(const void* s);
extern const uint8_t DAT_142d7ac78[];
extern uint32_t DAT_145ada99c;
extern uint32_t DAT_145ada998;
}

void* FUN_1412272a0(uint8_t* obj, uint32_t id)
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
        return obj + 152;
    }
    return nullptr;
}
}   // namespace f4m_1412272a0

// @f4 0x141227310
namespace f4m_141227310 {
extern "C" {
uint32_t FUN_14108a550(const void* s);
extern const uint8_t DAT_142d7ac98[];
extern uint32_t DAT_145ada9a4;
extern uint32_t DAT_145ada9a0;
}

void* FUN_141227310(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(DAT_145ada9a4 & 1)) {
        DAT_145ada9a4 |= 1;
        val = FUN_14108a550(DAT_142d7ac98);
        DAT_145ada9a0 = val;
    } else {
        val = DAT_145ada9a0;
    }
    if (val == id && obj) {
        return obj + 120;
    }
    return nullptr;
}
}   // namespace f4m_141227310

// @f4 0x141227380
namespace f4m_141227380 {
extern int DAT_145a59504;
extern int DAT_145a59500;
int FUN_14108a550(const char*);

void* FUN_141227380(void* a1, int a2)
{
    int& flag = DAT_145a59504;
    if ((flag & 1) == 0)
    {
        flag = flag | 1;
        int result = FUN_14108a550("CombatPathDestinationActor");
        DAT_145a59500 = result;
    }
    if (DAT_145a59500 == a2 && a1 != nullptr)
    {
        return static_cast<char*>(a1) + 0x78;
    }
    return nullptr;
}
}   // namespace f4m_141227380

// @f4 0x1412273f0
namespace f4m_1412273f0 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.

extern uint32_t DAT_145a594fc;
extern uint32_t DAT_145a594f8;

struct Location
{
    uint8_t unknown000[0x80];
    uint8_t unknown080;
};

uint32_t FUN_14108a550(const char* className);

uint8_t* FUN_1412273f0(Location* object, uint32_t typeId)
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
        return &object->unknown080;
    return NULL;
}
}   // namespace f4m_1412273f0

// @f4 0x141227460
namespace f4m_141227460 {
extern const char DAT_142d7ac40[];  // "CombatPathDestinationRef"
extern unsigned int DAT_145ada990;  // cached class type of the destination
extern unsigned int DAT_145ada994;  // local static guard of the class type

// CombatObjectBase::GenerateClassType  // src: PDB 1.10.155
unsigned int FUN_14108a550(const char* apName);

// CombatPathDestinationRef, embedded in the path object as a base subobject at +0x78.  // src: PDB 1.10.155
struct CombatPathDestinationRef
{
    virtual void UpdateRef(void* apPath, void* apTarget);
};

// CombatPathT<CombatCoveredPath,CombatPathRequestFlight,CombatPathDestinationRef>  // src: PDB 1.10.155
struct CombatPathT_FlightRef
{
    unsigned char coveredPathState[0x78];  // CombatCoveredPath base state
    CombatPathDestinationRef destination;  // embedded destination subobject
};

// Returns the destination subobject when auiType is the destination's class type, else null.
CombatPathDestinationRef* FUN_141227460(CombatPathT_FlightRef* apPath, unsigned int auiType)
{
    unsigned int classType;
    if ((DAT_145ada994 & 1) == 0)
    {
        DAT_145ada994 |= 1;
        classType = FUN_14108a550(DAT_142d7ac40);
        DAT_145ada990 = classType;
    }
    else
    {
        classType = DAT_145ada990;
    }
    if (classType == auiType && apPath != nullptr)
        return &apPath->destination;
    return nullptr;
}
}   // namespace f4m_141227460

// @f4 0x1412274d0
namespace f4m_1412274d0 {
extern "C" {
uint32_t FUN_14108a550(const void* s);
extern const uint8_t DAT_142d0e8d8[];
extern uint32_t DAT_145a5ce34;
extern uint32_t DAT_145a5ce30;
}

void* FUN_1412274d0(uint8_t* obj, uint32_t id)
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
        return obj + 136;
    }
    return nullptr;
}
}   // namespace f4m_1412274d0

// @f4 0x141227540
namespace f4m_141227540 {
extern "C" {
uint32_t FUN_14108a550(const void* s);
extern const uint8_t DAT_142d0e8d8[];
extern uint32_t DAT_145a5ce34;
extern uint32_t DAT_145a5ce30;
}

void* FUN_141227540(uint8_t* obj, uint32_t id)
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
        return obj + 152;
    }
    return nullptr;
}
}   // namespace f4m_141227540

// @f4 0x1412275b0
namespace f4m_1412275b0 {
extern "C" {
uint32_t FUN_14108a550(const void* s);
extern const uint8_t DAT_142d08f58[];
extern uint32_t DAT_145a594fc;
extern uint32_t DAT_145a594f8;
}

void* FUN_1412275b0(uint8_t* obj, uint32_t id)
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
        return obj + 144;
    }
    return nullptr;
}
}   // namespace f4m_1412275b0

// @f4 0x141227620
namespace f4m_141227620 {
extern "C" {
uint32_t FUN_14108a550(const void* s);
extern const uint8_t DAT_142d7ac20[];
extern uint32_t DAT_145ada98c;
extern uint32_t DAT_145ada988;
}

void* FUN_141227620(uint8_t* obj, uint32_t id)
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
        return obj + 128;
    }
    return nullptr;
}
}   // namespace f4m_141227620

// @f4 0x141227690
namespace f4m_141227690 {
extern "C" {
uint32_t FUN_14108a550(const void* s);
extern const uint8_t DAT_142d7ac78[];
extern uint32_t DAT_145ada99c;
extern uint32_t DAT_145ada998;
}

void* FUN_141227690(uint8_t* obj, uint32_t id)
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
        return obj + 120;
    }
    return nullptr;
}
}   // namespace f4m_141227690

// @f4 0x141227700
namespace f4m_141227700 {
extern "C" {
uint32_t FUN_14108a550(const void* s);
extern const uint8_t DAT_142d08f58[];
extern uint32_t DAT_145a594fc;
extern uint32_t DAT_145a594f8;
}

void* FUN_141227700(uint8_t* obj, uint32_t id)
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
        return obj + 136;
    }
    return nullptr;
}
}   // namespace f4m_141227700

// @f4 0x141227770
namespace f4m_141227770 {
extern "C" {
uint32_t FUN_14108a550(const void* s);
extern const uint8_t DAT_142d08f58[];
extern uint32_t DAT_145a594fc;
extern uint32_t DAT_145a594f8;
}

void* FUN_141227770(uint8_t* obj, uint32_t id)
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
        return obj + 128;
    }
    return nullptr;
}
}   // namespace f4m_141227770

// @f4 0x1412277e0
namespace f4m_1412277e0 {
extern int DAT_145a59504;
extern int DAT_145a59500;
int FUN_14108a550(const char*);

void* FUN_1412277e0(void* a1, int a2)
{
    int& flag = DAT_145a59504;
    if ((flag & 1) == 0)
    {
        flag = flag | 1;
        int result = FUN_14108a550("CombatPathDestinationActor");
        DAT_145a59500 = result;
    }
    if (DAT_145a59500 == a2 && a1 != nullptr)
    {
        return static_cast<char*>(a1) + 0x78;
    }
    return nullptr;
}
}   // namespace f4m_1412277e0

// @f4 0x141227850
namespace f4m_141227850 {
extern "C" {
uint32_t FUN_14108a550(const void* s);
extern const uint8_t DAT_142d08f58[];
extern uint32_t DAT_145a594fc;
extern uint32_t DAT_145a594f8;
}

void* FUN_141227850(uint8_t* obj, uint32_t id)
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
        return obj + 128;
    }
    return nullptr;
}
}   // namespace f4m_141227850

// @f4 0x1412278c0
namespace f4m_1412278c0 {
extern "C" {
uint32_t FUN_14108a550(const void* s);
extern const uint8_t DAT_142d7ac40[];
extern uint32_t DAT_145ada994;
extern uint32_t DAT_145ada990;
}

void* FUN_1412278c0(uint8_t* obj, uint32_t id)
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
        return obj + 120;
    }
    return nullptr;
}
}   // namespace f4m_1412278c0

// @f4 0x141227930
namespace f4m_141227930 {
extern "C" {
uint32_t FUN_14108a550(const void* s);
extern const uint8_t DAT_142d08f58[];
extern uint32_t DAT_145a594fc;
extern uint32_t DAT_145a594f8;
}

void* FUN_141227930(uint8_t* obj, uint32_t id)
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
        return obj + 128;
    }
    return nullptr;
}
}   // namespace f4m_141227930

// @f4 0x1412279a0
namespace f4m_1412279a0 {
// ?$CombatPathT@VCombatCoveredPath@@VCombatPathRequestWeightedMultiGoal@@VCombatPathDestinationLocations,
// virtual function slot 8.  Resolves the destination-locations subobject by its cached type id.
// src: RTTI (vtable/class key in the executable)

extern uint32_t DAT_145ada98c;  // one-time initialization flag
extern uint32_t DAT_145ada988;  // cached type id of "CombatPathDestinationLocations"

uint32_t FUN_14108a550(const char* name);

// The covered combat path and its destination block.  src: RTTI
struct CombatPathT {
    void* vftable;                  // +0x00
    uint64_t unk08;                 // +0x08
    uint64_t unk10;                 // +0x10
    uint64_t unk18;                 // +0x18
    uint64_t unk20;                 // +0x20
    uint64_t unk28;                 // +0x28
    uint64_t unk30;                 // +0x30
    uint64_t unk38;                 // +0x38
    uint64_t unk40;                 // +0x40
    uint64_t unk48;                 // +0x48
    uint64_t unk50;                 // +0x50
    uint64_t unk58;                 // +0x58
    uint64_t unk60;                 // +0x60
    uint64_t unk68;                 // +0x68
    uint64_t unk70;                 // +0x70
    void* destinationVftable;       // +0x78
    float unk80;                    // +0x80
    float unk84;                    // +0x84
    float unk88;                    // +0x88
    float unk8C;                    // +0x8C
    void* unk90;                    // +0x90
    void* destination;              // +0x98
};

void* FUN_1412279a0(CombatPathT* self, uint32_t typeId)
{
    if (!(DAT_145ada98c & 1)) {
        DAT_145ada98c |= 1;
        DAT_145ada988 = FUN_14108a550("CombatPathDestinationLocations");
    }
    if (DAT_145ada988 == typeId && self)
        return &self->destination;
    return 0;
}
}   // namespace f4m_1412279a0

// @f4 0x141227a10
namespace f4m_141227a10 {
extern uint32_t DAT_145ada998;
extern uint32_t DAT_145ada99c;

uint32_t FUN_14108a550( const char* name ) throw();

struct CombatCoveredPath // src: RTTI
{
    uint64_t unk00[15];
};

struct CombatPathRequestWeightedMultiGoal // src: RTTI
{
};

struct CombatPathDestinationRefs // src: RTTI
{
    uint64_t unk00;
};

template <class Path, class Request, class Destination>
struct CombatPathT : public Path, public Destination // src: RTTI
{
    Destination* FUN_141227a10( uint32_t typeId );
};

template <class Path, class Request, class Destination>
Destination* CombatPathT<Path, Request, Destination>::FUN_141227a10( uint32_t typeId )
{
    if ( ( DAT_145ada99c & 1 ) == 0 )
    {
        DAT_145ada99c |= 1;
        DAT_145ada998 = FUN_14108a550( "CombatPathDestinationRefs" );
    }
    if ( DAT_145ada998 == typeId )
    {
        return static_cast<Destination*>( this );
    }
    return nullptr;
}

template struct CombatPathT<CombatCoveredPath, CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs>;
}   // namespace f4m_141227a10

// @f4 0x141227a80
namespace f4m_141227a80 {
// src: RTTI (naming pattern of the CombatPathDestination*_QueryDestination family)
struct CombatPathWithFollowActor;
struct CombatPathDestinationFollowActor;

extern "C" uint32_t FUN_14108a550(const char* name);
extern "C" uint32_t DAT_145ada9a4;
extern "C" uint32_t DAT_145ada9a0;

// Returns the follow-actor destination subobject when the requested type ID matches.
CombatPathDestinationFollowActor* CombatPathDestinationFollowActor_QueryDestination(
    CombatPathWithFollowActor* path, uint32_t typeID)
{
    if (!(DAT_145ada9a4 & 1)) {
        DAT_145ada9a4 |= 1;
        DAT_145ada9a0 = FUN_14108a550("CombatPathDestinationFollowActor");
    }
    if (DAT_145ada9a0 == typeID && path)
        return (CombatPathDestinationFollowActor*)((char*)path + 0x40);
    return nullptr;
}
}   // namespace f4m_141227a80

// @f4 0x141227af0
namespace f4m_141227af0 {
extern int DAT_145a59504;
extern int DAT_145a59500;
int FUN_14108a550(const char*);

void* FUN_141227af0(void* a1, int a2)
{
    int& flag = DAT_145a59504;
    if ((flag & 1) == 0)
    {
        flag = flag | 1;
        int result = FUN_14108a550("CombatPathDestinationActor");
        DAT_145a59500 = result;
    }
    if (DAT_145a59500 == a2 && a1 != nullptr)
    {
        return static_cast<char*>(a1) + 0x40;
    }
    return nullptr;
}
}   // namespace f4m_141227af0

// @f4 0x141227b60
namespace f4m_141227b60 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.

extern uint32_t DAT_145a594fc;
extern uint32_t DAT_145a594f8;

struct Location
{
    uint8_t unknown000[0x48];
    uint8_t unknown048;
};

uint32_t FUN_14108a550(const char* name);

uint8_t* FUN_141227b60(Location* object, uint32_t typeId)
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
    if (cachedTypeID == typeId && object != NULL)
        return &object->unknown048;
    return NULL;
}
}   // namespace f4m_141227b60

// @f4 0x141227bd0
namespace f4m_141227bd0 {
// One-bit initialization guard and the cached RTTI type id for CombatPathDestinationRef.
// src: the two adjacent data symbols hold the guard and the lazily registered type id.
extern "C" int DAT_145ada990;
extern "C" int DAT_145ada994;

// Registers a class name with the runtime type registry and returns its type id.
extern "C" int FUN_14108a550(const char* className);

// Stand-in for ?$CombatPathT<CombatPath, CombatPathRequestFlight, CombatPathDestinationRef>.
// The destination reference owned by the path lives at offset 0x40.
struct CombatPathTStandIn {
    int unk00;
};

// Returns the destination reference at +0x40 when the requested type matches this path's destination.
void* FUN_141227bd0(void* self, int requestedType)
{
    int flags = DAT_145ada994;
    void* path = self;
    int wanted = requestedType;
    int typeId;
    if ((flags & 1) == 0) {
        DAT_145ada994 = flags | 1;
        typeId = FUN_14108a550("CombatPathDestinationRef");
        DAT_145ada990 = typeId;
    } else {
        typeId = DAT_145ada990;
    }
    if (typeId != wanted || path == nullptr)
        return nullptr;
    return (char*)path + 0x40;
}
}   // namespace f4m_141227bd0

// @f4 0x141227c40
namespace f4m_141227c40 {
// Combat path destination with no target point.
struct CombatPathDestinationNone
{
    uint64_t data;
};

// Combat path assembled from a request part and a destination part (CombatPathT<...>).
struct CombatPathFlyingAttack
{
    uint8_t pad00[0x50];
    CombatPathDestinationNone destination;  // 0x50

    void* FUN_141227c40(uint32_t typeID);
};

extern uint32_t DAT_145a5ce30;  // cached type ID of CombatPathDestinationNone
extern uint32_t DAT_145a5ce34;  // guard bits for the cached ID

uint32_t FUN_14108a550(const char* typeName);

// Returns the destination part when asked for CombatPathDestinationNone by type ID, else null.
void* CombatPathFlyingAttack::FUN_141227c40(uint32_t typeID)
{
    if (!(DAT_145a5ce34 & 1))
    {
        DAT_145a5ce34 |= 1;
        DAT_145a5ce30 = FUN_14108a550("CombatPathDestinationNone");
    }
    if (DAT_145a5ce30 == typeID && this)
        return &destination;
    return 0;
}
}   // namespace f4m_141227c40

// @f4 0x141227cb0
namespace f4m_141227cb0 {
// src: PDB 1.10.155 CombatPathT<CombatPath, CombatPathRequestHover, CombatPathDestinationNone>
struct CombatPathTHover;

unsigned __fastcall FUN_14108a550(const char* aName);  // CombatObjectBase::GenerateClassType  // src: PDB 1.10.155

extern const char DAT_142d0e8d8[];  // "CombatPathDestinationNone"
extern unsigned DAT_145a5ce30;
extern unsigned DAT_145a5ce34;

// CombatPathT<CombatPath, CombatPathRequestHover, CombatPathDestinationNone>::GetPathDestination  // src: PDB 1.10.155
CombatPathTHover* __fastcall FUN_141227cb0(CombatPathTHover* thisPtr, unsigned int auiType)
{
    unsigned int ClassType;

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
        return (CombatPathTHover*)((char*)thisPtr + 0x60);
    else
        return nullptr;
}
}   // namespace f4m_141227cb0

// @f4 0x141227d20
namespace f4m_141227d20 {
extern "C" {
uint32_t FUN_14108a550(const void* s);
extern const uint8_t DAT_142d08f58[];
extern uint32_t DAT_145a594fc;
extern uint32_t DAT_145a594f8;
}

void* FUN_141227d20(uint8_t* obj, uint32_t id)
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
        return obj + 88;
    }
    return nullptr;
}
}   // namespace f4m_141227d20

// @f4 0x141227d90
namespace f4m_141227d90 {
extern const char DAT_142d7ac20[];  // "CombatPathDestinationLocations"
extern unsigned DAT_145ada988;
extern unsigned DAT_145ada98c;

extern unsigned FUN_14108a550(const char* className);  // src: PDB 1.10.155 CombatObjectBase::GenerateClassType

struct CombatPathDestinationLocations {};  // src: PDB 1.10.155

struct CombatPathMultiGoalLayout {
    unsigned char reserved[0x48];
    CombatPathDestinationLocations destinationLocations;
};

// CombatPathT<CombatPath,CombatPathRequestMultiGoal,CombatPathDestinationLocations>::GetPathDestination  // src: PDB 1.10.155
CombatPathDestinationLocations* FUN_141227d90(CombatPathMultiGoalLayout* thisPtr, unsigned int auiType) {
    unsigned int classType;
    if ((DAT_145ada98c & 1u) == 0) {
        DAT_145ada98c |= 1u;
        classType = FUN_14108a550(DAT_142d7ac20);
        DAT_145ada988 = classType;
    } else {
        classType = DAT_145ada988;
    }
    if (classType == auiType && thisPtr != nullptr)
        return &thisPtr->destinationLocations;
    return nullptr;
}
}   // namespace f4m_141227d90

// @f4 0x141227e00
namespace f4m_141227e00 {
extern uint32_t FUN_14108a550(const char* name);

extern uint32_t DAT_145ada99c;
extern uint32_t DAT_145ada998;

struct CombatPathDestinationRefs {
    uint32_t refCount;
};

struct CombatPathWithRefs {
    void* vtable;
    uint8_t pathData[0x38];
    CombatPathDestinationRefs destination;
};

inline uint32_t GetCombatPathDestinationRefsNameID()
{
    if (!(DAT_145ada99c & 1)) {
        DAT_145ada99c |= 1;
        DAT_145ada998 = FUN_14108a550("CombatPathDestinationRefs");
    }
    return DAT_145ada998;
}

// src: STRING "CombatPathDestinationRefs" (returns the destination part when the requested type id matches)
CombatPathDestinationRefs* CombatPathDestinationRefs_QueryDestination(CombatPathWithRefs* path, uint32_t typeId)
{
    if (GetCombatPathDestinationRefsNameID() == typeId && path)
        return &path->destination;
    return 0;
}
}   // namespace f4m_141227e00

// @f4 0x141227e70
namespace f4m_141227e70 {
extern "C" {
uint32_t FUN_14108a550(const void* s);
extern const uint8_t DAT_142d08f58[];
extern uint32_t DAT_145a594fc;
extern uint32_t DAT_145a594f8;
}

void* FUN_141227e70(uint8_t* obj, uint32_t id)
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
        return obj + 80;
    }
    return nullptr;
}
}   // namespace f4m_141227e70

// @f4 0x141227ee0
namespace f4m_141227ee0 {
extern "C" {
uint32_t FUN_14108a550(const void* s);
extern const uint8_t DAT_142d08f58[];
extern uint32_t DAT_145a594fc;
extern uint32_t DAT_145a594f8;
}

void* FUN_141227ee0(uint8_t* obj, uint32_t id)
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
        return obj + 72;
    }
    return nullptr;
}
}   // namespace f4m_141227ee0

// @f4 0x141227f50
namespace f4m_141227f50 {
extern int DAT_145a59504;
extern int DAT_145a59500;
int FUN_14108a550(const char*);

void* FUN_141227f50(void* a1, int a2)
{
    int& flag = DAT_145a59504;
    if ((flag & 1) == 0)
    {
        flag = flag | 1;
        int result = FUN_14108a550("CombatPathDestinationActor");
        DAT_145a59500 = result;
    }
    if (DAT_145a59500 == a2 && a1 != nullptr)
    {
        return static_cast<char*>(a1) + 0x40;
    }
    return nullptr;
}
}   // namespace f4m_141227f50

// @f4 0x141227fc0
namespace f4m_141227fc0 {
extern "C" {
uint32_t FUN_14108a550(const void* s);
extern const uint8_t DAT_142d08f58[];
extern uint32_t DAT_145a594fc;
extern uint32_t DAT_145a594f8;
}

void* FUN_141227fc0(uint8_t* obj, uint32_t id)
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
        return obj + 72;
    }
    return nullptr;
}
}   // namespace f4m_141227fc0
