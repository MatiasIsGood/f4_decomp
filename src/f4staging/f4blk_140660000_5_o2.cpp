// src/f4staging/f4blk_140660000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include <stdint.h>

// @f4 0x140665030
namespace f4m_140665030 {
extern float DAT_14372d0e0;
extern float DAT_14372d110;
extern float DAT_14372d128;
extern float DAT_14372d0f8;
extern const float DAT_142c48d60;

// Falloff curve: (1 - (k0 * distance)^k1) * strength^k2 * k3.
float FUN_140665030(float strength, float distance) {
    float falloff = DAT_142c48d60 - powf(DAT_14372d0e0 * distance, DAT_14372d110);
    return falloff * (powf(strength, DAT_14372d128) * DAT_14372d0f8);
}
}   // namespace f4m_140665030

// @f4 0x1406652b0
namespace f4m_1406652b0 {
struct ActorValueInfo;

// Global settings; 0x140 holds the actor value the calculation reads.
struct GameSettings
{
    uint8_t pad000[0x140];
    ActorValueInfo* actorValue;  // 0x140
};

// Actor value owner; slot 1 reads a value.
class ActorValueOwner
{
public:
    virtual void Function00();
    virtual float GetActorValue(ActorValueInfo* info);
};

struct ItemBase
{
    uint8_t pad000[0x280];
    float weight;  // 0x280
};

struct ItemExtra
{
    uint8_t pad00[0xe8];
    float weight;  // 0xe8
};

// An item and its optional extra data.
struct ItemData
{
    ItemBase* base;    // 0x00
    ItemExtra* extra;  // 0x08
};

struct Actor;

extern const float DAT_14372d218;
extern const float DAT_14372d230;
extern const float DAT_14372d248;
extern Actor* DAT_145aa4388;

GameSettings* FUN_14006b1f0();
void FUN_140560d00(int entryPoint, Actor* actor, float* value);

// Computes the value from the owner's actor value plus the item's weight, then applies perk entry point 0x77.
float FUN_1406652b0(ActorValueOwner* owner, ItemData* item)
{
    float scale = DAT_14372d218;
    float offset = DAT_14372d230;
    ActorValueInfo* info = FUN_14006b1f0()->actorValue;
    float value = owner->GetActorValue(info) * scale + offset;
    if (item->base)
    {
        value += (item->extra ? item->extra->weight : item->base->weight) * DAT_14372d248;
    }
    FUN_140560d00(0x77, DAT_145aa4388, &value);
    return value;
}
}   // namespace f4m_1406652b0

// @f4 0x140665520
namespace f4m_140665520 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140665520(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140665520

// @f4 0x1406655a0
namespace f4m_1406655a0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406655a0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406655a0

// @f4 0x140665620
namespace f4m_140665620 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140665620(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140665620

// @f4 0x1406656a0
namespace f4m_1406656a0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458d0800;
void FUN_14010d0b0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406656a0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14010d0b0(&DAT_1458d0800->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406656a0

// @f4 0x140665720
namespace f4m_140665720 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cf070;
void FUN_14010ced0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140665720(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14010ced0(&DAT_1458cf070->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140665720

// @f4 0x1406657b0
namespace f4m_1406657b0 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1406657b0(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1406657b0

// @f4 0x1406657d0
namespace f4m_1406657d0 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_1406657d0(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1406657d0

// @f4 0x140665840
namespace f4m_140665840 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1438ccfd0;

void FUN_1400041b0(DispatchSink* sink, Record* record);

bool FUN_140665840(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400041b0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140665840

// @f4 0x140665890
namespace f4m_140665890 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140665890(ManagedObject* const& object)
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
}   // namespace f4m_140665890

// @f4 0x1406658f0
namespace f4m_1406658f0 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void FUN_14000e040(DispatchSink* sink, Record* record);

bool FUN_1406658f0(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1406658f0

// @f4 0x140665940
namespace f4m_140665940 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140665940(ManagedObject* const& object)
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
}   // namespace f4m_140665940

// @f4 0x1406659a0
namespace f4m_1406659a0 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_1406659a0(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_1406659a0

// @f4 0x1406659c0
namespace f4m_1406659c0 {
extern void* DAT_1458d0800;
void FUN_1400ee6d0(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool FUN_1406659c0(void* object) {
    FUN_1400ee6d0(DAT_1458d0800, object);
    return true;
}
}   // namespace f4m_1406659c0

// @f4 0x1406659f0
namespace f4m_1406659f0 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void FUN_140109b50(void* database, void** handle);

bool FUN_1406659f0(void*, void** handle)
{
    FUN_140109b50(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_1406659f0

// @f4 0x140665a10
namespace f4m_140665a10 {
extern void* DAT_1458cf070;
void FUN_140109b50(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool FUN_140665a10(void* object) {
    FUN_140109b50(DAT_1458cf070, object);
    return true;
}
}   // namespace f4m_140665a10

// @f4 0x140665a80
namespace f4m_140665a80 {
// FUN_140665a80: the pointer at +0xD0 of the object FUN_14006b1f0 returns.
// src: reasoned (name unknown)
struct Inner_140665a80 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    void*    value;  // D0
};

Inner_140665a80* FUN_14006b1f0();

void* FUN_140665a80()
{
    return FUN_14006b1f0()->value;
}
}   // namespace f4m_140665a80

// @f4 0x140665aa0
namespace f4m_140665aa0 {
// FUN_140665aa0: the pointer at +0x140 of the object FUN_14006b1f0 returns.
// src: reasoned (name unknown)
struct Inner_140665aa0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    void*    value;  // 140
};

Inner_140665aa0* FUN_14006b1f0();

void* FUN_140665aa0()
{
    return FUN_14006b1f0()->value;
}
}   // namespace f4m_140665aa0

// @f4 0x140665b30
namespace f4m_140665b30 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140665b30(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140665b30

// @f4 0x140665b80
namespace f4m_140665b80 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void FUN_14000e040(DispatchSink* sink, Record* record);

bool FUN_140665b80(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140665b80

// @f4 0x140665bf0
namespace f4m_140665bf0 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int FUN_140665bf0(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_140665bf0

// @f4 0x140665c50
namespace f4m_140665c50 {
// FUN_140665c50: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item_140665c50;

class Checker_140665c50 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item_140665c50* a_item);  // 20
};

struct Callback_140665c50 {
    bool*              result;   // 00
    Checker_140665c50* checker;  // 08

    uint32_t FUN_140665c50(void* a_key, Item_140665c50* a_item);
};

uint32_t Callback_140665c50::FUN_140665c50(void* a_key, Item_140665c50* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}
}   // namespace f4m_140665c50

// @f4 0x140665c90
namespace f4m_140665c90 {
extern "C" float FUN_142936d92(float base, float exponent);
extern "C" float DAT_142c48d60;
extern "C" float DAT_14372d340;
extern "C" float DAT_14372d358;
extern "C" float DAT_14372de38;
extern "C" float DAT_14372d370;

extern "C" float FUN_140665c90(float a, int b, int c, float d, bool f, bool e)
{
    float one = DAT_142c48d60;
    float x7 = static_cast<float>(b);
    x7 = x7 * DAT_14372d340;
    if (!(x7 > one)) {
        x7 = one;
    }
    float x3 = d;
    if (!(x3 > one)) {
        x3 = one;
    }
    float x0;
    if (!e && c >= 1) {
        x0 = static_cast<float>(c) * DAT_14372d358;
    } else {
        x0 = one;
    }
    float x1 = DAT_14372de38;
    x0 = FUN_142936d92(x0 * x3, x1);
    x7 = x7 * a;
    x0 = x0 * x7;
    float x6 = one;
    if (f) {
        x6 = DAT_14372d370;
    }
    return x6 * x0;
}
}   // namespace f4m_140665c90

// @f4 0x140665d50
namespace f4m_140665d50 {
extern "C" float powf(float value, float exponent);

extern float DAT_142c48d60;
extern float DAT_14372d388;
extern float DAT_14372d3a0;
extern float DAT_14372d3b8;
extern float DAT_14372d3d0;
extern float DAT_14372de50;
extern float DAT_14372de68;

struct Node_140665d50
{
    virtual void unk00(); 
    virtual void unk08(); 
    virtual void unk10(); 
    virtual void unk18(); 
    virtual void unk20(); 
    virtual void unk28(); 
    virtual void unk30(); 
    virtual void unk38(); 
    virtual void unk40(); 
    virtual void unk48(); 
    virtual bool unk50(); 
};

float FUN_140665d50(Node_140665d50* node, float value, int count)
{
    int clamped = count > 0 ? count : 0;
    float scaledCount = (float)clamped;

    if (node != 0 && node->unk50())
    {
        float probability = powf(DAT_14372d3b8 * scaledCount, DAT_14372de68);
        float adjustedValue = DAT_14372d3d0 * value;
        return (DAT_142c48d60 - probability) * adjustedValue;
    }
    else
    {
        float probability = powf(DAT_14372d388 * scaledCount, DAT_14372de50);
        float adjustedValue = DAT_14372d3a0 * value;
        return (DAT_142c48d60 - probability) * adjustedValue;
    }
}
}   // namespace f4m_140665d50

// @f4 0x140665df0
namespace f4m_140665df0 {
extern "C" float DAT_14372d400;
extern "C" float DAT_14372d3e8;

float FUN_140665df0(float scalar)
{
    float multiplier = DAT_14372d400;
    float offset = DAT_14372d3e8;
    
    float result = (scalar * multiplier) + offset;
    
    return result;
}
}   // namespace f4m_140665df0

// @f4 0x140665e10
namespace f4m_140665e10 {
extern float DAT_142c48d60;
extern float DAT_14372d568;
extern float DAT_14372d550;
extern float DAT_14372d580;

float FUN_140665e10(int a, int b, float c, int d)
{
    float factor = DAT_142c48d60;
    if (b > 0) {
        float fb = (float)b;
        float ratio = c / fb;
        factor -= ratio * ratio;
    }
    float result = DAT_14372d568 * factor * (float)a;
    result += DAT_14372d550;
    result -= (float)d * DAT_14372d580;
    return result;
}
}   // namespace f4m_140665e10

// @f4 0x140665e70
namespace f4m_140665e70 {
extern volatile float DAT_142c4b198;
extern float DAT_14372d718;
extern float DAT_14372d700;
// src: PC_PDB_2019 0x140665e70
float FUN_140665e70(int aiWillpower, int aiStuntedMagicka, float afMaxMagicka)
{
    if (aiStuntedMagicka > 0) return 0.0f;
    float scaled = afMaxMagicka * DAT_142c4b198;
    return (static_cast<float>(aiWillpower) * DAT_14372d718 + DAT_14372d700) * scaled;

}
}   // namespace f4m_140665e70

// @f4 0x140665eb0
namespace f4m_140665eb0 {
extern float DAT_14372d730;
extern float DAT_14372d748;

float FUN_140665eb0(int first, int second, int third)
{
    float firstValue = (float)first;
    float secondValue = (float)second;
    float thirdValue = (float)third;
    return thirdValue * DAT_14372d730 + firstValue + secondValue * DAT_14372d748;
}
}   // namespace f4m_140665eb0

// @f4 0x140665ef0
namespace f4m_140665ef0 {
extern "C" float DAT_14372d790;
extern "C" float DAT_14372d7a8;

extern "C" float FUN_140665ef0(float scalar)
{
    float multiplier = DAT_14372d790;
    float scale = DAT_14372d7a8;
    
    float result = (scalar * multiplier) * scale;
    
    return result;
}
}   // namespace f4m_140665ef0

// @f4 0x140665f10
namespace f4m_140665f10 {
// truncates a float toward zero
int FUN_140665f10(float value)
{
    return (int)value;
}
}   // namespace f4m_140665f10

// @f4 0x140665f60
namespace f4m_140665f60 {
extern "C" float DAT_14372d430;
extern "C" float DAT_14372d418;

float FUN_140665f60(float scalar)
{
    float multiplier = DAT_14372d430;
    float offset = DAT_14372d418;
    
    float result = (scalar * multiplier) + offset;
    
    return result;
}
}   // namespace f4m_140665f60

// @f4 0x140665fc0
namespace f4m_140665fc0 {
extern const float DAT_14372db08;
extern const float DAT_14372daf0;

// Maps a 0-100 rating (clamped at 100) linearly: the lower the rating, the larger the result.
float FUN_140665fc0(int32_t rating) {
    int32_t clamped = rating < 100 ? rating : 100;
    return static_cast<float>(100 - clamped) * DAT_14372db08 + DAT_14372daf0;
}
}   // namespace f4m_140665fc0

// @f4 0x140665ff0
namespace f4m_140665ff0 {
uint64_t FUN_14006b1f0();

extern float DAT_14372e1b0;
extern float DAT_14372e1e0;
extern float DAT_14372e1c8;

float FUN_140665ff0(uint64_t arg1, float arg2, float arg3)
{
    const float value1 = DAT_14372e1b0;
    const uint64_t callResult1 = FUN_14006b1f0();
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(callResult1 + 0x270);
    if (!(arg1 != value3)) {
        const float value4 = DAT_14372e1e0;
        const float value5 = DAT_14372e1c8;
        return (((value4 * arg3) + value5) * arg2);
    }
    return value1;
}
}   // namespace f4m_140665ff0
