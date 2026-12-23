// src/f4staging/f4blk_141130000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>

// @f4 0x141133120
namespace f4m_141133120 {
struct UnkStruct_1410d8d10 {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" UnkStruct_1410d8d10* FUN_1411367e0();

extern "C" uint32_t FUN_141133120()
{
    UnkStruct_1410d8d10* ptr = FUN_1411367e0();
    uint32_t val = ptr->unk18;
    val += 3;
    val &= 0xfffffffc;
    return val;
}
}   // namespace f4m_141133120

// @f4 0x141133140
namespace f4m_141133140 {
void FUN_14112f360();

void FUN_141133140(void)
{
    FUN_14112f360();
    return;
}
}   // namespace f4m_141133140

// @f4 0x141133150
namespace f4m_141133150 {
void FUN_14112f3f0();

void FUN_141133150(void)
{
    FUN_14112f3f0();
    return;
}
}   // namespace f4m_141133150

// @f4 0x141133160
namespace f4m_141133160 {
void FUN_14112f480();

void FUN_141133160(void)
{
    FUN_14112f480();
    return;
}
}   // namespace f4m_141133160

// @f4 0x141133170
namespace f4m_141133170 {
void FUN_14112f510();

void FUN_141133170(void)
{
    FUN_14112f510();
    return;
}
}   // namespace f4m_141133170

// @f4 0x141133180
namespace f4m_141133180 {
void FUN_14112f5a0();

void FUN_141133180(void)
{
    FUN_14112f5a0();
    return;
}
}   // namespace f4m_141133180

// @f4 0x141133190
namespace f4m_141133190 {
void FUN_14112f630();

void FUN_141133190(void)
{
    FUN_14112f630();
    return;
}
}   // namespace f4m_141133190

// @f4 0x1411331a0
namespace f4m_1411331a0 {
void FUN_14112f6c0();

void FUN_1411331a0(void)
{
    FUN_14112f6c0();
    return;
}
}   // namespace f4m_1411331a0

// @f4 0x1411331b0
namespace f4m_1411331b0 {
void FUN_14112f770();

void FUN_1411331b0(void)
{
    FUN_14112f770();
    return;
}
}   // namespace f4m_1411331b0

// @f4 0x1411331c0
namespace f4m_1411331c0 {
void FUN_14112f820();

void FUN_1411331c0(void)
{
    FUN_14112f820();
    return;
}
}   // namespace f4m_1411331c0

// @f4 0x1411331d0
namespace f4m_1411331d0 {
void FUN_14112f8d0();

void FUN_1411331d0(void)
{
    FUN_14112f8d0();
    return;
}
}   // namespace f4m_1411331d0

// @f4 0x1411331e0
namespace f4m_1411331e0 {
void FUN_14112f980();

void FUN_1411331e0(void)
{
    FUN_14112f980();
    return;
}
}   // namespace f4m_1411331e0

// @f4 0x1411331f0
namespace f4m_1411331f0 {
void FUN_14112fa30();

void FUN_1411331f0(void)
{
    FUN_14112fa30();
    return;
}
}   // namespace f4m_1411331f0

// @f4 0x141133200
namespace f4m_141133200 {
// The registered class id and the one-time initialization guard.
extern uint32_t DAT_145ad9360;
extern uint32_t DAT_145ad9364;

// Registers a form class name and returns its class id.
uint32_t FUN_14108a550(const char* className);

// Returns the class id of the flanking search, registering it once.
uint32_t FUN_141133200()
{
    if ((DAT_145ad9364 & 1) == 0)
    {
        DAT_145ad9364 |= 1;
        DAT_145ad9360 = FUN_14108a550("CombatFlankingSearch");
    }
    return DAT_145ad9360;
}
}   // namespace f4m_141133200

// @f4 0x141133240
namespace f4m_141133240 {
extern int DAT_145a59504;
extern int DAT_145a59500;
int FUN_14108a550(const char*);

void* FUN_141133240(void* a1, int a2)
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
        return static_cast<char*>(a1) + 0xd0;
    }
    return nullptr;
}
}   // namespace f4m_141133240

// @f4 0x1411332b0
namespace f4m_1411332b0 {
extern int DAT_145a59504;
extern int DAT_145a59500;
int FUN_14108a550(const char*);

void* FUN_1411332b0(void* a1, int a2)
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
        return static_cast<char*>(a1) + 0xd0;
    }
    return nullptr;
}
}   // namespace f4m_1411332b0

// @f4 0x141133320
namespace f4m_141133320 {
extern "C" {
uint32_t FUN_14108a550(const void* s);
extern const uint8_t DAT_142d08f58[];
extern uint32_t DAT_145a594fc;
extern uint32_t DAT_145a594f8;
}

void* FUN_141133320(uint8_t* obj, uint32_t id)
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
        return obj + 280;
    }
    return nullptr;
}
}   // namespace f4m_141133320

// @f4 0x141133390
namespace f4m_141133390 {
extern int DAT_145a59504;
extern int DAT_145a59500;
int FUN_14108a550(const char*);

void* FUN_141133390(void* a1, int a2)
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
}   // namespace f4m_141133390

// @f4 0x141133400
namespace f4m_141133400 {
extern int DAT_145a59504;
extern int DAT_145a59500;
int FUN_14108a550(const char*);

void* FUN_141133400(void* a1, int a2)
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
}   // namespace f4m_141133400

// @f4 0x141133470
namespace f4m_141133470 {
extern "C" {
uint32_t FUN_14108a550(const void* s);
extern const uint8_t DAT_142d08f58[];
extern uint32_t DAT_145a594fc;
extern uint32_t DAT_145a594f8;
}

void* FUN_141133470(uint8_t* obj, uint32_t id)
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
        return obj + 224;
    }
    return nullptr;
}
}   // namespace f4m_141133470

// @f4 0x1411334e0
namespace f4m_1411334e0 {
extern int DAT_145a59504;
extern int DAT_145a59500;
int FUN_14108a550(const char*);

void* FUN_1411334e0(void* a1, int a2)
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
}   // namespace f4m_1411334e0

// @f4 0x141133550
namespace f4m_141133550 {
extern int DAT_145a59504;
extern int DAT_145a59500;
int FUN_14108a550(const char*);

void* FUN_141133550(void* a1, int a2)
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
}   // namespace f4m_141133550

// @f4 0x1411335c0
namespace f4m_1411335c0 {
extern "C" {
uint32_t FUN_14108a550(const void* s);
extern const uint8_t DAT_142d08f58[];
extern uint32_t DAT_145a594fc;
extern uint32_t DAT_145a594f8;
}

void* FUN_1411335c0(uint8_t* obj, uint32_t id)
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
        return obj + 192;
    }
    return nullptr;
}
}   // namespace f4m_1411335c0

// @f4 0x141133630
namespace f4m_141133630 {
extern int DAT_145a59504;
extern int DAT_145a59500;
int FUN_14108a550(const char*);

void* FUN_141133630(void* a1, int a2)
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
}   // namespace f4m_141133630

// @f4 0x1411336a0
namespace f4m_1411336a0 {
extern int DAT_145a59504;
extern int DAT_145a59500;
int FUN_14108a550(const char*);

void* FUN_1411336a0(void* a1, int a2)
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
}   // namespace f4m_1411336a0

// @f4 0x141133710
namespace f4m_141133710 {
extern "C" {
uint32_t FUN_14108a550(const void* s);
extern const uint8_t DAT_142d08f58[];
extern uint32_t DAT_145a594fc;
extern uint32_t DAT_145a594f8;
}

void* FUN_141133710(uint8_t* obj, uint32_t id)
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
}   // namespace f4m_141133710

// @f4 0x141133780
namespace f4m_141133780 {
struct PathRequest;

struct CombatPath
{
    PathRequest* GetRequest()
    {
        return reinterpret_cast<PathRequest*>(reinterpret_cast<uint8_t*>(this) + 0x110);
    }
};

uint32_t FUN_14112f0c0(CombatPath* path);

PathRequest* FUN_141133780(CombatPath* path, uint32_t requestType)
{
    if (FUN_14112f0c0(path) == requestType && path)
        return path->GetRequest();
    return 0;
}
}   // namespace f4m_141133780

// @f4 0x1411337c0
namespace f4m_1411337c0 {
extern "C" uint32_t FUN_14112f1a0(void* self);

extern "C" void* FUN_1411337c0(void* self, uint32_t value)
{
    uint32_t result = FUN_14112f1a0(self);
    if (result == value && self != nullptr) {
        return reinterpret_cast<uint8_t*>(self) + 0x110;
    }
    return nullptr;
}
}   // namespace f4m_1411337c0

// @f4 0x141133800
namespace f4m_141133800 {
// The path part of a combat path object.
struct CombatPathBase
{
    uint8_t pathData[0xd0];
};

// The destination interface of a combat path object.
struct CombatPathDestination
{
    uint64_t destinationData;
};

// A combat path combining a path with a destination (CombatPathT, RTTI).
struct CombatPath : CombatPathBase, CombatPathDestination
{
    CombatPathDestination* FUN_141133800(uint32_t type);
};

uint32_t FUN_14112f280(CombatPath* path);

// Returns the destination interface when the path is of the requested type, otherwise null.
CombatPathDestination* CombatPath::FUN_141133800(uint32_t type)
{
    CombatPath* path = this;
    if (FUN_14112f280(path) == type)
        return static_cast<CombatPathDestination*>(path);
    return 0;
}
}   // namespace f4m_141133800

// @f4 0x141133840
namespace f4m_141133840 {
struct Actor
{
    uint8_t unknown000[0xd8];
    uint8_t unknown0d8;
};

uint32_t FUN_14112f0c0();

uint8_t* FUN_141133840(Actor* object, uint32_t typeId)
{
    if (FUN_14112f0c0() == typeId && object != NULL)
        return &object->unknown0d8;
    return NULL;
}
}   // namespace f4m_141133840

// @f4 0x141133880
namespace f4m_141133880 {
struct Actor
{
    uint8_t unknown000[0xd8];
    uint8_t unknown0d8;
};

uint32_t FUN_14112f1a0();

uint8_t* FUN_141133880(Actor* object, uint32_t typeId)
{
    if (FUN_14112f1a0() == typeId && object != NULL)
        return &object->unknown0d8;
    return NULL;
}
}   // namespace f4m_141133880

// @f4 0x1411338c0
namespace f4m_1411338c0 {
int FUN_14112f280(void* a1);

void* FUN_1411338c0(void* a1, int a2)
{
    int result = FUN_14112f280(a1);
    if (result == a2 && a1 != nullptr)
    {
        return static_cast<char*>(a1) + 0x98;
    }
    return nullptr;
}
}   // namespace f4m_1411338c0

// @f4 0x141133900
namespace f4m_141133900 {
// FUN_141133900: combat path, virtual function slot 16: returns the path's request interface
// when the requested kind is this path's kind, null otherwise.

struct CombatPathPrimary
{
    unsigned char data[0xb8];
};

struct CombatPathRequestInterface
{
    unsigned char data[0x8];
};

struct CombatPathWithRequest : public CombatPathPrimary, public CombatPathRequestInterface
{
    CombatPathRequestInterface* FUN_141133900(int a_kind);
    int FUN_14112f0c0();
};

CombatPathRequestInterface* CombatPathWithRequest::FUN_141133900(int a_kind)
{
    CombatPathWithRequest* self = this;
    if (FUN_14112f0c0() == a_kind) {
        return self;
    }
    return 0;
}
}   // namespace f4m_141133900

// @f4 0x141133940
namespace f4m_141133940 {
// src: reasoned name. An object that may be of a given type; its type part starts at +0xb8.
struct TypedObjectb8 {
    char unk00[0xb8];
    char typedPart[1];  // b8
};

uint32_t FUN_14112f1a0(TypedObjectb8* object);  // the object's type id

// src: reasoned name (one instance of a typed-cast template). Returns the object's typed part when its type id
// is the one asked for, else null.
void* FUN_141133940(TypedObjectb8* object, uint32_t typeId)
{
    if (FUN_14112f1a0(object) == typeId && object) {
        return object->typedPart;
    }
    return 0;
}
}   // namespace f4m_141133940

// @f4 0x141133980
namespace f4m_141133980 {
int FUN_14112f280(void* a1);

void* FUN_141133980(void* a1, int a2)
{
    int result = FUN_14112f280(a1);
    if (result == a2 && a1 != nullptr)
    {
        return static_cast<char*>(a1) + 0x78;
    }
    return nullptr;
}
}   // namespace f4m_141133980

// @f4 0x1411339c0
namespace f4m_1411339c0 {
struct Actor
{
    uint8_t unknown000[0x80];
    uint8_t unknown080;
};

uint32_t FUN_14112f0c0(Actor* object);

uint8_t* FUN_1411339c0(Actor* object, uint32_t typeId)
{
    if (FUN_14112f0c0(object) == typeId && object != NULL)
        return &object->unknown080;
    return NULL;
}
}   // namespace f4m_1411339c0

// @f4 0x141133a00
namespace f4m_141133a00 {
struct Actor
{
    uint8_t unknown000[0x80];
    uint8_t unknown080;
};

uint32_t FUN_14112f1a0(Actor* object);

uint8_t* FUN_141133a00(Actor* object, uint32_t typeId)
{
    if (FUN_14112f1a0(object) == typeId && object != NULL)
        return &object->unknown080;
    return NULL;
}
}   // namespace f4m_141133a00

// @f4 0x141133a40
namespace f4m_141133a40 {
int FUN_14112f280(void* a1);

void* FUN_141133a40(void* a1, int a2)
{
    int result = FUN_14112f280(a1);
    if (result == a2 && a1 != nullptr)
    {
        return static_cast<char*>(a1) + 0x40;
    }
    return nullptr;
}
}   // namespace f4m_141133a40

// @f4 0x141133a80
namespace f4m_141133a80 {
void FUN_140872020();

void FUN_141133a80(void)
{
    FUN_140872020();
    return;
}
}   // namespace f4m_141133a80

// @f4 0x141133a90
namespace f4m_141133a90 {
void FUN_140872020();

void FUN_141133a90(void)
{
    FUN_140872020();
    return;
}
}   // namespace f4m_141133a90

// @f4 0x141133aa0
namespace f4m_141133aa0 {
void FUN_140872020();

void FUN_141133aa0(void)
{
    FUN_140872020();
    return;
}
}   // namespace f4m_141133aa0

// @f4 0x141133ab0
namespace f4m_141133ab0 {
void FUN_1408720a0();

void FUN_141133ab0(void)
{
    FUN_1408720a0();
    return;
}
}   // namespace f4m_141133ab0

// @f4 0x141133ac0
namespace f4m_141133ac0 {
void FUN_1408720a0();

void FUN_141133ac0(void)
{
    FUN_1408720a0();
    return;
}
}   // namespace f4m_141133ac0

// @f4 0x141133ad0
namespace f4m_141133ad0 {
void FUN_1408720a0();

void FUN_141133ad0(void)
{
    FUN_1408720a0();
    return;
}
}   // namespace f4m_141133ad0

// @f4 0x141133ae0
namespace f4m_141133ae0 {
extern uint32_t DAT_145a59528, DAT_145a59524;
extern const char DAT_142d09110[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatCoveredPath; caches the registered type ID.
uint32_t FUN_141133ae0() {
    if (!(DAT_145a59528 & 1)) {
        DAT_145a59528 |= 1;
        return DAT_145a59524 = FUN_14108a550(DAT_142d09110);
    }
    return DAT_145a59524;
}
}   // namespace f4m_141133ae0

// @f4 0x141133b20
namespace f4m_141133b20 {
extern uint32_t DAT_145a59528, DAT_145a59524;
extern const char DAT_142d09110[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatCoveredPath; caches the registered type ID.
uint32_t FUN_141133b20() {
    if (!(DAT_145a59528 & 1)) {
        DAT_145a59528 |= 1;
        return DAT_145a59524 = FUN_14108a550(DAT_142d09110);
    }
    return DAT_145a59524;
}
}   // namespace f4m_141133b20

// @f4 0x141133b60
namespace f4m_141133b60 {
extern uint32_t DAT_145a59528, DAT_145a59524;
extern const char DAT_142d09110[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatCoveredPath; caches the registered type ID.
uint32_t FUN_141133b60() {
    if (!(DAT_145a59528 & 1)) {
        DAT_145a59528 |= 1;
        return DAT_145a59524 = FUN_14108a550(DAT_142d09110);
    }
    return DAT_145a59524;
}
}   // namespace f4m_141133b60

// @f4 0x141133ba0
namespace f4m_141133ba0 {
extern uint32_t DAT_145a594f4, DAT_145a594f0;
extern const char DAT_142d08f48[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatPath; caches the registered type ID.
uint32_t FUN_141133ba0() {
    if (!(DAT_145a594f4 & 1)) {
        DAT_145a594f4 |= 1;
        return DAT_145a594f0 = FUN_14108a550(DAT_142d08f48);
    }
    return DAT_145a594f0;
}
}   // namespace f4m_141133ba0

// @f4 0x141133be0
namespace f4m_141133be0 {
extern uint32_t DAT_145a594f4, DAT_145a594f0;
extern const char DAT_142d08f48[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatPath; caches the registered type ID.
uint32_t FUN_141133be0() {
    if (!(DAT_145a594f4 & 1)) {
        DAT_145a594f4 |= 1;
        return DAT_145a594f0 = FUN_14108a550(DAT_142d08f48);
    }
    return DAT_145a594f0;
}
}   // namespace f4m_141133be0

// @f4 0x141133c20
namespace f4m_141133c20 {
extern uint32_t DAT_145a594f4, DAT_145a594f0;
extern const char DAT_142d08f48[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatPath; caches the registered type ID.
uint32_t FUN_141133c20() {
    if (!(DAT_145a594f4 & 1)) {
        DAT_145a594f4 |= 1;
        return DAT_145a594f0 = FUN_14108a550(DAT_142d08f48);
    }
    return DAT_145a594f0;
}
}   // namespace f4m_141133c20

// @f4 0x141133c90
namespace f4m_141133c90 {
// FUN_141133c90: qword getter at far offset 0x110.
// src: reasoned â€” far-offset getter via byte arithmetic (Q4).
long long FUN_141133c90(void* self) { return *(long long*)((char*)self + 0x110); }
}   // namespace f4m_141133c90

// @f4 0x141133ca0
namespace f4m_141133ca0 {
// FUN_141133ca0: qword getter at far offset 0x110.
// src: reasoned â€” far-offset getter via byte arithmetic (Q4).
long long FUN_141133ca0(void* self) { return *(long long*)((char*)self + 0x110); }
}   // namespace f4m_141133ca0

// @f4 0x141133cb0
namespace f4m_141133cb0 {
struct Object {
    uint8_t pad0[0xd0];
    void* field_d0;
};

void* FUN_141133cb0(Object* obj)
{
    return obj->field_d0;
}
}   // namespace f4m_141133cb0

// @f4 0x141133cc0
namespace f4m_141133cc0 {
struct Object {
    uint8_t pad0[0xd8];
    void* field;
};

void* FUN_141133cc0(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_141133cc0

// @f4 0x141133cd0
namespace f4m_141133cd0 {
struct Object {
    uint8_t pad0[0xd8];
    void* field;
};

void* FUN_141133cd0(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_141133cd0

// @f4 0x141133ce0
namespace f4m_141133ce0 {
struct Object {
    uint8_t pad0[0x98];
    void* field;
};

void* FUN_141133ce0(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_141133ce0

// @f4 0x141133cf0
namespace f4m_141133cf0 {
struct Object {
    uint8_t pad0[0xb8];
    void* field;
};

void* FUN_141133cf0(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_141133cf0

// @f4 0x141133d00
namespace f4m_141133d00 {
struct Object {
    uint8_t pad0[0xb8];
    void* field;
};

void* FUN_141133d00(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_141133d00

// @f4 0x141133d10
namespace f4m_141133d10 {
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

void* FUN_141133d10(UnkObject* self) {
    return self->unk78;
}
}   // namespace f4m_141133d10

// @f4 0x141133d20
namespace f4m_141133d20 {
void *FUN_141133d20(const void *object) {
  const char *bytes = static_cast<const char *>(object);
  return *reinterpret_cast<void *const *>(bytes + 0x80);
}
}   // namespace f4m_141133d20

// @f4 0x141133d30
namespace f4m_141133d30 {
struct Object {
    uint8_t pad0[0x80];
    void* field;
};

void* FUN_141133d30(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_141133d30

// @f4 0x141133d40
namespace f4m_141133d40 {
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

void* FUN_141133d40(UnkObject* self) {
    return self->unk40;
}
}   // namespace f4m_141133d40

// @f4 0x141133d50
namespace f4m_141133d50 {
__int64 FUN_141133d50(const __int64* value)
{
    return *value;
}
}   // namespace f4m_141133d50

// @f4 0x141133d60
namespace f4m_141133d60 {
__int64 FUN_141133d60(const __int64* value)
{
    return *value;
}
}   // namespace f4m_141133d60

// @f4 0x141133d70
namespace f4m_141133d70 {
__int64 FUN_141133d70(const __int64* value)
{
    return *value;
}
}   // namespace f4m_141133d70

// @f4 0x141133d80
namespace f4m_141133d80 {
// FUN_141133d80: qword getter at far offset 0x110.
// src: reasoned â€” far-offset getter via byte arithmetic (Q4).
long long FUN_141133d80(void* self) { return *(long long*)((char*)self + 0x110); }
}   // namespace f4m_141133d80

// @f4 0x141133d90
namespace f4m_141133d90 {
// FUN_141133d90: qword getter at far offset 0x110.
// src: reasoned â€” far-offset getter via byte arithmetic (Q4).
long long FUN_141133d90(void* self) { return *(long long*)((char*)self + 0x110); }
}   // namespace f4m_141133d90

// @f4 0x141133da0
namespace f4m_141133da0 {
struct Object {
    uint8_t pad0[0xd0];
    void* field_d0;
};

void* FUN_141133da0(Object* obj)
{
    return obj->field_d0;
}
}   // namespace f4m_141133da0

// @f4 0x141133db0
namespace f4m_141133db0 {
struct Object {
    uint8_t pad0[0xd8];
    void* field;
};

void* FUN_141133db0(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_141133db0

// @f4 0x141133dc0
namespace f4m_141133dc0 {
struct Object {
    uint8_t pad0[0xd8];
    void* field;
};

void* FUN_141133dc0(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_141133dc0

// @f4 0x141133dd0
namespace f4m_141133dd0 {
struct Object {
    uint8_t pad0[0x98];
    void* field;
};

void* FUN_141133dd0(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_141133dd0

// @f4 0x141133de0
namespace f4m_141133de0 {
struct Object {
    uint8_t pad0[0xb8];
    void* field;
};

void* FUN_141133de0(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_141133de0

// @f4 0x141133df0
namespace f4m_141133df0 {
struct Object {
    uint8_t pad0[0xb8];
    void* field;
};

void* FUN_141133df0(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_141133df0

// @f4 0x141133e00
namespace f4m_141133e00 {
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

void* FUN_141133e00(UnkObject* self) {
    return self->unk78;
}
}   // namespace f4m_141133e00

// @f4 0x141133e10
namespace f4m_141133e10 {
struct Object {
    uint8_t pad0[0x80];
    void* field;
};

void* FUN_141133e10(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_141133e10

// @f4 0x141133e20
namespace f4m_141133e20 {
struct Object {
    uint8_t pad0[0x80];
    void* field;
};

void* FUN_141133e20(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_141133e20

// @f4 0x141133e30
namespace f4m_141133e30 {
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

void* FUN_141133e30(UnkObject* self) {
    return self->unk40;
}
}   // namespace f4m_141133e30

// @f4 0x141133e40
namespace f4m_141133e40 {
void FUN_14112f0c0();

void FUN_141133e40(void)
{
    FUN_14112f0c0();
    return;
}
}   // namespace f4m_141133e40

// @f4 0x141133e50
namespace f4m_141133e50 {
void FUN_14112f1a0();

void FUN_141133e50(void)
{
    FUN_14112f1a0();
    return;
}
}   // namespace f4m_141133e50

// @f4 0x141133e60
namespace f4m_141133e60 {
void FUN_14112f280();

void FUN_141133e60(void)
{
    FUN_14112f280();
    return;
}
}   // namespace f4m_141133e60

// @f4 0x141133e70
namespace f4m_141133e70 {
void FUN_14112f0c0();

void FUN_141133e70(void)
{
    FUN_14112f0c0();
    return;
}
}   // namespace f4m_141133e70

// @f4 0x141133e80
namespace f4m_141133e80 {
void FUN_14112f1a0();

void FUN_141133e80(void)
{
    FUN_14112f1a0();
    return;
}
}   // namespace f4m_141133e80

// @f4 0x141133e90
namespace f4m_141133e90 {
void FUN_14112f280();

void FUN_141133e90(void)
{
    FUN_14112f280();
    return;
}
}   // namespace f4m_141133e90

// @f4 0x141133ea0
namespace f4m_141133ea0 {
void FUN_14112f0c0();

void FUN_141133ea0(void)
{
    FUN_14112f0c0();
    return;
}
}   // namespace f4m_141133ea0

// @f4 0x141133eb0
namespace f4m_141133eb0 {
void FUN_14112f1a0();

void FUN_141133eb0(void)
{
    FUN_14112f1a0();
    return;
}
}   // namespace f4m_141133eb0

// @f4 0x141133ec0
namespace f4m_141133ec0 {
void FUN_14112f280();

void FUN_141133ec0(void)
{
    FUN_14112f280();
    return;
}
}   // namespace f4m_141133ec0

// @f4 0x141133ed0
namespace f4m_141133ed0 {
void FUN_14112f0c0();

void FUN_141133ed0(void)
{
    FUN_14112f0c0();
    return;
}
}   // namespace f4m_141133ed0

// @f4 0x141133ee0
namespace f4m_141133ee0 {
void FUN_14112f1a0();

void FUN_141133ee0(void)
{
    FUN_14112f1a0();
    return;
}
}   // namespace f4m_141133ee0

// @f4 0x141133ef0
namespace f4m_141133ef0 {
void FUN_14112f280();

void FUN_141133ef0(void)
{
    FUN_14112f280();
    return;
}
}   // namespace f4m_141133ef0

// @f4 0x141133f00
namespace f4m_141133f00 {
extern uint32_t DAT_145ad9388;
extern uint32_t DAT_145ad938c;

void FUN_141b10470(uint32_t* id, const char* name, uint32_t arg3, uint32_t arg4);

struct Policy141133f00;

struct Owner141133f00 {
    uint8_t unk000[0x200];
    Policy141133f00 * policy;
};

// The distract search policy part of the object when the type id names it, otherwise nothing.
Policy141133f00* FUN_141133f00(Owner141133f00* owner, uint32_t typeId)
{
    if (!(DAT_145ad938c & 1)) {
        DAT_145ad938c |= 1;
        uint32_t id = 0;
        FUN_141b10470(&id, "CombatPathingSearchPolicyDistract", 0, 0);
        DAT_145ad9388 = id;
    }
    if (DAT_145ad9388 == typeId && owner)
        return reinterpret_cast<Policy141133f00*>(&owner->policy);
    return nullptr;
}
}   // namespace f4m_141133f00

// @f4 0x141133f80
namespace f4m_141133f80 {
extern "C" {
void FUN_141b10470(uint32_t* out, const void* s, uint32_t a, uint32_t b);
extern const uint8_t DAT_142d6c2a0[];
extern uint32_t DAT_145ad938c;
extern uint32_t DAT_145ad9388;
}

void* FUN_141133f80(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(DAT_145ad938c & 1)) {
        DAT_145ad938c |= 1;
        uint32_t tmp = 0;
        FUN_141b10470(&tmp, DAT_142d6c2a0, 0, 0);
        val = tmp;
        DAT_145ad9388 = val;
    } else {
        val = DAT_145ad9388;
    }
    if (val == id && obj) {
        return obj + 512;
    }
    return nullptr;
}
}   // namespace f4m_141133f80
