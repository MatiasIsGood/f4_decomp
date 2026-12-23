// src/f4staging/f4blk_141230000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include "NiPoint3.h"
#include <math.h>

// @f4 0x14123b010
namespace f4m_14123b010 {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void FUN_1411d9940(Obj* obj);
void FUN_1411dc520(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void FUN_14123b010(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        FUN_1411dc520(obj, 6);
        break;
    case 2:
        FUN_1411d9940(obj);
        break;
    }
}
}   // namespace f4m_14123b010

// @f4 0x14123b040
namespace f4m_14123b040 {
struct CombatPath;

struct PathRequest
{
    int state;
};

struct CombatPath
{
    uint8_t pathState[0x78];
    PathRequest request;
};

int FUN_1411ddfb0(PathRequest* request, CombatPath* path);
void FUN_1411d9940(CombatPath* path);
void FUN_1411dc520(CombatPath* path, uint32_t state);

void FUN_14123b040(CombatPath* path)
{
    switch (FUN_1411ddfb0(&path->request, path))
    {
    case 1:
        return FUN_1411dc520(path, 6);
    case 2:
        return FUN_1411d9940(path);
    }
}
}   // namespace f4m_14123b040

// @f4 0x14123b090
namespace f4m_14123b090 {
int FUN_1411dda00(uint8_t* field, void* object);
void FUN_1411dc520(void* object, int value);
void FUN_1411d9940(void* object);

struct Object
{
    uint8_t unknown000[0x40];
    uint8_t unknown040;
};

void FUN_14123b090(Object* object)
{
    int status = FUN_1411dda00(&object->unknown040, object);
    switch (status)
    {
    case 1:
        FUN_1411dc520(object, 6);
        break;
    case 2:
        FUN_1411d9940(object);
        break;
    }
}
}   // namespace f4m_14123b090

// @f4 0x14123b0e0
namespace f4m_14123b0e0 {
int FUN_1411dda00(uint8_t* field, void* object);
void FUN_1411dc520(void* object, int value);
void FUN_1411d9940(void* object);

struct Object
{
    uint8_t unknown000[0x40];
    uint8_t unknown040;
};

void FUN_14123b0e0(Object* object)
{
    int status = FUN_1411dda00(&object->unknown040, object);
    switch (status)
    {
    case 1:
        FUN_1411dc520(object, 6);
        break;
    case 2:
        FUN_1411d9940(object);
        break;
    }
}
}   // namespace f4m_14123b0e0

// @f4 0x14123b130
namespace f4m_14123b130 {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void FUN_1411d9940(Obj* obj);
void FUN_1411dc520(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void FUN_14123b130(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        FUN_1411dc520(obj, 6);
        break;
    case 2:
        FUN_1411d9940(obj);
        break;
    }
}
}   // namespace f4m_14123b130

// @f4 0x14123b160
namespace f4m_14123b160 {
int FUN_1411dda00(uint8_t* field, void* object);
void FUN_1411dc520(void* object, int value);
void FUN_1411d9940(void* object);

struct Object
{
    uint8_t unknown000[0x40];
    uint8_t unknown040;
};

void FUN_14123b160(Object* object)
{
    int status = FUN_1411dda00(&object->unknown040, object);
    switch (status)
    {
    case 1:
        FUN_1411dc520(object, 6);
        break;
    case 2:
        FUN_1411d9940(object);
        break;
    }
}
}   // namespace f4m_14123b160

// @f4 0x14123b1b0
namespace f4m_14123b1b0 {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void FUN_1411d9940(Obj* obj);
void FUN_1411dc520(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void FUN_14123b1b0(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        FUN_1411dc520(obj, 6);
        break;
    case 2:
        FUN_1411d9940(obj);
        break;
    }
}
}   // namespace f4m_14123b1b0

// @f4 0x14123b1e0
namespace f4m_14123b1e0 {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void FUN_1411d9940(Obj* obj);
void FUN_1411dc520(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void FUN_14123b1e0(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        FUN_1411dc520(obj, 6);
        break;
    case 2:
        FUN_1411d9940(obj);
        break;
    }
}
}   // namespace f4m_14123b1e0

// @f4 0x14123b210
namespace f4m_14123b210 {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void FUN_1411d9940(Obj* obj);
void FUN_1411dc520(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void FUN_14123b210(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        FUN_1411dc520(obj, 6);
        break;
    case 2:
        FUN_1411d9940(obj);
        break;
    }
}
}   // namespace f4m_14123b210

// @f4 0x14123b240
namespace f4m_14123b240 {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void FUN_1411d9940(Obj* obj);
void FUN_1411dc520(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void FUN_14123b240(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        FUN_1411dc520(obj, 6);
        break;
    case 2:
        FUN_1411d9940(obj);
        break;
    }
}
}   // namespace f4m_14123b240

// @f4 0x14123b270
namespace f4m_14123b270 {
int FUN_1411ddfb0(uint8_t* field, void* object);
void FUN_1411dc520(void* object, int value);
void FUN_1411d9940(void* object);

struct Object
{
    uint8_t unknown000[0x40];
    uint8_t unknown040;
};

void FUN_14123b270(Object* object)
{
    int status = FUN_1411ddfb0(&object->unknown040, object);
    switch (status)
    {
    case 1:
        FUN_1411dc520(object, 6);
        break;
    case 2:
        FUN_1411d9940(object);
        break;
    }
}
}   // namespace f4m_14123b270

// @f4 0x14123b2c0
namespace f4m_14123b2c0 {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void FUN_1411d9940(Obj* obj);
void FUN_1411dc520(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void FUN_14123b2c0(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        FUN_1411dc520(obj, 6);
        break;
    case 2:
        FUN_1411d9940(obj);
        break;
    }
}
}   // namespace f4m_14123b2c0

// @f4 0x14123b2f0
namespace f4m_14123b2f0 {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void FUN_1411d9940(Obj* obj);
void FUN_1411dc520(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void FUN_14123b2f0(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        FUN_1411dc520(obj, 6);
        break;
    case 2:
        FUN_1411d9940(obj);
        break;
    }
}
}   // namespace f4m_14123b2f0

// @f4 0x14123b320
namespace f4m_14123b320 {
int FUN_1411dda00(uint8_t* field, void* object);
void FUN_1411dc520(void* object, int value);
void FUN_1411d9940(void* object);

struct Object
{
    uint8_t unknown000[0x40];
    uint8_t unknown040;
};

void FUN_14123b320(Object* object)
{
    int status = FUN_1411dda00(&object->unknown040, object);
    switch (status)
    {
    case 1:
        FUN_1411dc520(object, 6);
        break;
    case 2:
        FUN_1411d9940(object);
        break;
    }
}
}   // namespace f4m_14123b320

// @f4 0x14123b370
namespace f4m_14123b370 {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void FUN_1411d9940(Obj* obj);
void FUN_1411dc520(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void FUN_14123b370(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        FUN_1411dc520(obj, 6);
        break;
    case 2:
        FUN_1411d9940(obj);
        break;
    }
}
}   // namespace f4m_14123b370

// @f4 0x14123b3a0
namespace f4m_14123b3a0 {
int FUN_1411dda00(void* request, void* path);
void FUN_1411dc520(void* path, int state);
void FUN_1411d9940(void* path);

// src: RTTI CombatPathT; REASONED dispatches the embedded request's state.
void UpdateCombatPathRequestState(void* path) {
    switch (FUN_1411dda00(static_cast<unsigned char*>(path) + 0x40, path)) {
    case 1:
        FUN_1411dc520(path, 6);
        break;
    case 2:
        FUN_1411d9940(path);
        break;
    }
}
}   // namespace f4m_14123b3a0

// @f4 0x14123b3f0
namespace f4m_14123b3f0 {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void FUN_1411d9940(Obj* obj);
void FUN_1411dc520(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void FUN_14123b3f0(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        FUN_1411dc520(obj, 6);
        break;
    case 2:
        FUN_1411d9940(obj);
        break;
    }
}
}   // namespace f4m_14123b3f0

// @f4 0x14123b420
namespace f4m_14123b420 {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void FUN_1411d9940(Obj* obj);
void FUN_1411dc520(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void FUN_14123b420(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        FUN_1411dc520(obj, 6);
        break;
    case 2:
        FUN_1411d9940(obj);
        break;
    }
}
}   // namespace f4m_14123b420

// @f4 0x14123b450
namespace f4m_14123b450 {
int FUN_1411ddfb0(uint8_t* field, void* object);
void FUN_1411dc520(void* object, int value);
void FUN_1411d9940(void* object);

struct Object
{
    uint8_t unknown000[0x40];
    uint8_t unknown040;
};

void FUN_14123b450(Object* object)
{
    int status = FUN_1411ddfb0(&object->unknown040, object);
    switch (status)
    {
    case 1:
        FUN_1411dc520(object, 6);
        break;
    case 2:
        FUN_1411d9940(object);
        break;
    }
}
}   // namespace f4m_14123b450

// @f4 0x14123b650
namespace f4m_14123b650 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1458cd0a0;

void FUN_14000eea0(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_14123b650(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_14000eea0((char*)DAT_1458cd0a0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_14123b650

// @f4 0x14123b6a0
namespace f4m_14123b6a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14123b6a0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14123b6a0

// @f4 0x14123b6f0
namespace f4m_14123b6f0 {
// The object passed in is forwarded unchanged to the helper; its result carries a
// float at offset 0x20 which is returned to the caller.
struct ResultWithFloatAt20 {
    char pad[0x20];
    float value;
};

extern "C" ResultWithFloatAt20* FUN_140dfcb30(void* object);

// FUN_14123b6f0: name unknown (flagged Q9).
float FUN_14123b6f0(void* object) {
    return FUN_140dfcb30(object)->value;
}
}   // namespace f4m_14123b6f0

// @f4 0x14123b710
namespace f4m_14123b710 {
char* FUN_140dfcb30(void* object);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
float FUN_14123b710(void* p0)
{
    char* r1 = FUN_140dfcb30(p0);
    float v2 = *reinterpret_cast<float*>((r1 + 0x24));
    return v2;
}
}   // namespace f4m_14123b710

// @f4 0x14123b730
namespace f4m_14123b730 {
extern "C" void* FUN_140dfcb30(void* self);

extern "C" float FUN_14123b730(void* self)
{
    void* a = FUN_140dfcb30(self);
    float value = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(a) + 0x20);
    void* b = FUN_140dfcb30(self);
    value -= *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(b) + 0x24);
    return value;
}
}   // namespace f4m_14123b730

// @f4 0x14123b770
namespace f4m_14123b770 {
extern "C" void* FUN_140dfcb30(void* self);

extern "C" float FUN_14123b770(void* self)
{
    void* a = FUN_140dfcb30(self);
    float hi = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(a) + 0x24);
    void* b = FUN_140dfcb30(self);
    float lo = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(b) + 0x20);
    return hi - lo;
}
}   // namespace f4m_14123b770

// @f4 0x14123b7b0
namespace f4m_14123b7b0 {
extern "C" void* FUN_140dfcb30(void* self);
extern "C" float FUN_14123b8e0(void* self);
extern "C" float DAT_14371cbe0;

extern "C" float FUN_14123b7b0(void* self)
{
    void* obj = FUN_140dfcb30(self);
    float xmm6 = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(obj) + 0x20);
    float xmm0 = FUN_14123b8e0(self);
    float xmm1 = DAT_14371cbe0;
    if (!(xmm0 > xmm1)) {
        xmm0 = xmm1;
    }
    return xmm0 * xmm6;
}
}   // namespace f4m_14123b7b0

// @f4 0x14123b800
namespace f4m_14123b800 {
struct Actor;
struct MovementType;

struct MovementTuning
{
    const void* vtable;
    uint32_t referenceCount;
    const char* name;
    MovementType* type;
    float scale;
    float offset;
};

extern float DAT_14371cbe0;
const MovementTuning* FUN_140dfcb30(const Actor* actor);
float FUN_14123b8e0(const Actor* actor);

float FUN_14123b800(const Actor* actor)
{
    const float scale = FUN_140dfcb30(actor)->scale;
    float movement = FUN_14123b8e0(actor);
    const float minimum = DAT_14371cbe0;
    if (!(movement > minimum))
    {
        movement = minimum;
    }
    const MovementTuning* tuning = FUN_140dfcb30(actor);
    return movement * scale - tuning->offset;
}
}   // namespace f4m_14123b800

// @f4 0x14123b870
namespace f4m_14123b870 {
extern "C" void* FUN_140dfcb30(void* self);
extern "C" float FUN_14123b8e0(void* self);
extern "C" float DAT_14371cbe0;

extern "C" float FUN_14123b870(void* self)
{
    void* a = FUN_140dfcb30(self);
    float xmm6 = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(a) + 0x24);
    void* b = FUN_140dfcb30(self);
    float xmm7 = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(b) + 0x20);
    float xmm0 = FUN_14123b8e0(self);
    float xmm1 = DAT_14371cbe0;
    if (!(xmm0 > xmm1)) {
        xmm0 = xmm1;
    }
    xmm0 = xmm0 * xmm7;
    xmm6 = xmm6 - xmm0;
    return xmm6;
}
}   // namespace f4m_14123b870

// @f4 0x14123b8e0
namespace f4m_14123b8e0 {
class TESCombatStyle {
public:
    uint8_t unk000[0x28];
    float fOffensiveMult;
};
class CombatTargetLocation;
bool FUN_141092220(const CombatTargetLocation* pLoc, const NiPoint3& akOrigin, const NiPoint3& akTarget, float afAngle);
struct ActorHandle { uint32_t iBits; };
class Actor {
public:
    uint8_t unk000[0x14];
    uint32_t uiHandle;
    uint8_t unk018[0xd0 - 0x18];
    NiPoint3 kLocation;
    uint8_t unkdc[0x380 - 0xdc];
    uint32_t uiProcessStamp;
    uint8_t unk384[0x490 - 0x384];
};
class PlayerCharacter : public Actor {
public:
    uint8_t unk490[0xcc4 - 0x490];
    uint32_t uiGroupCount;
};
class CombatTargetMap;
CombatTargetLocation* FUN_141095ce0(const CombatTargetMap* pMap, uint32_t auiID, const ActorHandle& arHandle);
ActorHandle* FUN_1400233e0(ActorHandle* apOut, const Actor* apActor);
TESCombatStyle* FUN_140dfcb30(const Actor* apActor);
bool FUN_140dab700(const Actor* pActor, const NiPoint3& akPoint, float afAngle);
extern uint32_t DAT_145aa4390;
extern PlayerCharacter* DAT_145aa4388;
extern CombatTargetMap* DAT_145ad8390;
extern const float DAT_142c48d60;
extern const float DAT_14371cbf8;
extern const float DAT_145adabf0;
extern const float DAT_142c49180;
class CombatAIFormulas {
public:
    static float CalcGroupOffensiveMult(const Actor* apActor);
};
// src: PC_PDB_2019 0x14123b8e0
float CombatAIFormulas::CalcGroupOffensiveMult(const Actor* apActor)
{
    float fMult = DAT_142c48d60;
    if (apActor->uiProcessStamp == DAT_145aa4390 && DAT_145aa4388->uiGroupCount > 1) {
        TESCombatStyle* pStyle = FUN_140dfcb30(apActor);
        if (pStyle->fOffensiveMult < fMult) {
            float fCone = DAT_145adabf0 * DAT_14371cbf8 * DAT_142c49180;
            if (FUN_140dab700(DAT_145aa4388, apActor->kLocation, fCone)) {
                ActorHandle kHandle;
                uint32_t uiPlayerID = DAT_145aa4388->uiHandle;
                CombatTargetLocation* pLoc = FUN_141095ce0(DAT_145ad8390, uiPlayerID, *FUN_1400233e0(&kHandle, apActor));
                if (pLoc) {
                    if (!FUN_141092220(pLoc, DAT_145aa4388->kLocation, apActor->kLocation, fMult))
                        return powf(pStyle->fOffensiveMult, (float)DAT_145aa4388->uiGroupCount - fMult);
                }
                return fMult;
            }
            return powf(pStyle->fOffensiveMult, (float)DAT_145aa4388->uiGroupCount - fMult);
        } else {
            return fMult;
        }
    }
    return fMult;
}
}   // namespace f4m_14123b8e0

// @f4 0x14123ba30
namespace f4m_14123ba30 {
// Linear interpolation from start to end by t, with t passed first.  src: reasoned name
float LerpByFactor(float t, float start, float end)
{
    return (end - start) * t + start;
}
}   // namespace f4m_14123ba30

// @f4 0x14123ba90
namespace f4m_14123ba90 {
// Blends between the two ranges depending on the factor.  src: reasoned name
float FUN_14123ba90(float fFactor, float fFrom, float fMiddle, float fTo)
{
    float fResult;

    if (fFactor > 0.0f)
        fResult = (fTo - fMiddle) * fFactor + fMiddle;
    else
        fResult = (fMiddle - fFrom) * (fFactor + 1.0f) + fFrom;

    return fResult;
}
}   // namespace f4m_14123ba90

// @f4 0x14123bb50
namespace f4m_14123bb50 {
// Linear interpolation from start to end by t.  src: reasoned name
float Lerp(float start, float end, float t)
{
    return (end - start) * t + start;
}
}   // namespace f4m_14123bb50

// @f4 0x14123bb70
namespace f4m_14123bb70 {
// A comparer whose test is whether a 16-bit key equals the value it is given.
struct KeyComparer
{
	bool FUN_14123bb70(const unsigned short& a_key, unsigned short a_value) const;
};

bool KeyComparer::FUN_14123bb70(const unsigned short& a_key, unsigned short a_value) const
{
	return a_key == a_value;
}
}   // namespace f4m_14123bb70

// @f4 0x14123bb80
namespace f4m_14123bb80 {
struct UnkObject_14123bb80 {
    uint16_t unk00;
};

// Compares the object's 16-bit value with a candidate.
bool FUN_14123bb80(UnkObject_14123bb80* obj, uint16_t candidate)
{
    return obj->unk00 == candidate;
}
}   // namespace f4m_14123bb80

// @f4 0x14123bb90
namespace f4m_14123bb90 {
// A global singleton instance.
extern char DAT_14123bb80[];

// Returns the global instance at DAT_14123bb80.
void* FUN_14123bb90()
{
    return DAT_14123bb80;
}
}   // namespace f4m_14123bb90

// @f4 0x14123bba0
namespace f4m_14123bba0 {
void* FUN_14123bba0(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_14123bba0

// @f4 0x14123bbb0
namespace f4m_14123bbb0 {
struct Node_14123bbb0
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node_14123bbb0* a_node, Node_14123bbb0* a_other);

extern MatchFunc** DAT_145a5cf50;

struct NodeRef_14123bbb0
{
    Node_14123bbb0* node;
};

uint32_t FUN_14123bbb0(NodeRef_14123bbb0* a_this, Node_14123bbb0* a_node)
{
    if ((a_node->flags & 0x80) ||
        DAT_145a5cf50[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace f4m_14123bbb0

// @f4 0x14123bc20
namespace f4m_14123bc20 {
struct Node_14123bc20
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node_14123bc20* a_node, Node_14123bc20* a_other);

extern MatchFunc** DAT_145a5cf50;

struct NodeRef_14123bc20
{
    Node_14123bc20* node;
};

uint32_t FUN_14123bc20(NodeRef_14123bc20* a_this, Node_14123bc20* a_node)
{
    if ((a_node->flags & 0x80) ||
        DAT_145a5cf50[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace f4m_14123bc20

// @f4 0x14123bc90
namespace f4m_14123bc90 {
struct Node_14123bc90 {
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*PredFn_14123bc90)(Node_14123bc90*, Node_14123bc90*);
extern PredFn_14123bc90** DAT_145a5cf50;

// src: reasoned name (evaluate node predicate via 2D dispatch table)
int FUN_14123bc90(Node_14123bc90** a, Node_14123bc90* b) {
    if ((b->flags & 0x80) != 0) {
        Node_14123bc90* n = *a;
        if (DAT_145a5cf50[b->type][n->type](b, n) != ((b->flags & 1) != 0)) {
            return false;
        }
    }
    return true;
}
}   // namespace f4m_14123bc90

// @f4 0x14123bd00
namespace f4m_14123bd00 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_14123bd00(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14123bd00

// @f4 0x14123bd80
namespace f4m_14123bd80 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_14123bd80(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14123bd80

// @f4 0x14123be10
namespace f4m_14123be10 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_14123be10(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14123be10

// @f4 0x14123be30
namespace f4m_14123be30 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_14123be30(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14123be30

// @f4 0x14123be80
namespace f4m_14123be80 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14123be80(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14123be80

// @f4 0x14123bed0
namespace f4m_14123bed0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14123bed0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14123bed0

// @f4 0x14123bfe0
namespace f4m_14123bfe0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_14123bfe0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14123bfe0
