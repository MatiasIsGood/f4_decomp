// src/f4staging/f4blk_140660000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>
#include "NiRefObject.h"
#include <string.h>

// @f4 0x140666060
namespace f4m_140666060 {
// FUN_140666060: power-curve falloff: scales a_value by a_scale * (distance / range)^exponent,
// with distance clamped at zero. At or beyond the range the value is returned unchanged; a
// negative exponent at a positive distance yields the largest float of the value's sign.

extern float DAT_142c48d68;
extern float DAT_142c4b1f4;

float FUN_140666060(float a_value, float a_distance, float a_range, float a_scale, float a_exponent)
{
    if (!(a_distance >= 0.0f)) {
        a_distance = 0.0f;
    }
    if (!(a_distance >= a_range)) {
        if (a_distance > 0.0f && !(a_exponent >= 0.0f)) {
            return a_value > 0.0f ? DAT_142c48d68 : DAT_142c4b1f4;
        }
        a_value *= powf(a_distance / a_range, a_exponent) * a_scale;
    }
    return a_value;
}
}   // namespace f4m_140666060

// @f4 0x140666100
namespace f4m_140666100 {
extern float DAT_14372e210;
extern float DAT_14372e1f8;

float FUN_140666100(float input, float value)
{
    return DAT_14372e210 * value + DAT_14372e1f8;
}
}   // namespace f4m_140666100

// @f4 0x140666120
namespace f4m_140666120 {
extern float DAT_14372e240;
extern float DAT_14372e228;

float FUN_140666120(float input, float value)
{
    return DAT_14372e240 * value + DAT_14372e228;
}
}   // namespace f4m_140666120

// @f4 0x140666140
namespace f4m_140666140 {
extern const float DAT_14372e270;  // scale (1.5)
extern const float DAT_14372e258;  // offset (0.0)

// Linear curve using the shared scale and offset constants.
struct LinearCurve
{
    float FUN_140666140(float input) const;
};

// Evaluates the curve at the input.
float LinearCurve::FUN_140666140(float input) const
{
    return DAT_14372e270 * input + DAT_14372e258;
}
}   // namespace f4m_140666140

// @f4 0x140666160
namespace f4m_140666160 {
// The soul level for an actor level against the four threshold settings: 5 for a grand soul (or when asked for
// one), then 4, 3, 2 and 1 down to the lowest threshold.
// Written after the matched Skyrim SE source of the same function (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: CommonLibF4 Settings.h (SETTING_VALUE)
union SETTING_VALUE
{
    int8_t c;
    bool b;
    float f;
    uint8_t h;
    int32_t i;
    char* s;
    uint32_t u;
    uint32_t r;
    uint32_t a;
};

// src: RTTI (Setting), members and getters after CommonLibF4 Settings.h
class Setting
{
public:
    virtual ~Setting();

    float GetFloat() const { return _value.f; }
    uint32_t GetUInt() const { return _value.u; }

    SETTING_VALUE _value;   // 08
    const char* _key;       // 10
};

extern Setting DAT_14372e0b8;
extern Setting DAT_14372e0a0;
extern Setting DAT_14372e088;
extern Setting DAT_14372e070;

int32_t FUN_140666160(uint32_t actorLevel, bool grandSoul)
{
    if (grandSoul || actorLevel >= DAT_14372e0b8.GetUInt())
        return 5;
    if (actorLevel >= DAT_14372e0a0.GetUInt())
        return 4;
    if (actorLevel >= DAT_14372e088.GetUInt())
        return 3;
    return actorLevel < DAT_14372e070.GetUInt() ? 1 : 2;
}
}   // namespace f4m_140666160

// @f4 0x1406661a0
namespace f4m_1406661a0 {
uint64_t FUN_140560d00(uint32_t, uint64_t, uint64_t);

extern uint32_t DAT_14372e288;
extern uint64_t DAT_145aa4388;

uint32_t FUN_1406661a0()
{
    uint32_t outputValue1;
    const uint32_t value1 = DAT_14372e288;
    const uint64_t value2 = DAT_145aa4388;
    outputValue1 = value1;
    FUN_140560d00(0x13, value2, reinterpret_cast<uintptr_t>(&outputValue1));
    const uint32_t value5 = outputValue1;
    return value5;
}
}   // namespace f4m_1406661a0

// @f4 0x1406661f0
namespace f4m_1406661f0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void FUN_140006840(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1406661f0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006840(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406661f0

// @f4 0x140666270
namespace f4m_140666270 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140666270(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140666270

// @f4 0x140666300
namespace f4m_140666300 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_140666300(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140666300

// @f4 0x140666320
namespace f4m_140666320 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_140666320(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140666320

// @f4 0x140666390
namespace f4m_140666390 {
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

bool FUN_140666390(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400041b0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140666390

// @f4 0x1406663e0
namespace f4m_1406663e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1406663e0(ManagedObject* const& object)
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
}   // namespace f4m_1406663e0

// @f4 0x140666440
namespace f4m_140666440 {
// FUN_140666440: the pointer at +0x270 of the object FUN_14006b1f0 returns.
// src: reasoned (name unknown)
struct Inner_140666440 {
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
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    void*    value;  // 270
};

Inner_140666440* FUN_14006b1f0();

void* FUN_140666440()
{
    return FUN_14006b1f0()->value;
}
}   // namespace f4m_140666440

// @f4 0x140666480
namespace f4m_140666480 {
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

int FUN_140666480(FlagHolder14b5* self, void* unused, void* arg)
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
}   // namespace f4m_140666480

// @f4 0x1406664e0
namespace f4m_1406664e0 {
// FUN_1406664e0: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item_1406664e0;

class Checker_1406664e0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item_1406664e0* a_item);  // 20
};

struct Callback_1406664e0 {
    bool*              result;   // 00
    Checker_1406664e0* checker;  // 08

    uint32_t FUN_1406664e0(void* a_key, Item_1406664e0* a_item);
};

uint32_t Callback_1406664e0::FUN_1406664e0(void* a_key, Item_1406664e0* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}
}   // namespace f4m_1406664e0

// @f4 0x140666520
namespace f4m_140666520 {
extern "C" void* DAT_1459dcbb0;

struct TargetStruct
{
    uint8_t unk00[0x14];
    uint32_t unk14;
};

struct CompareStruct
{
    uint8_t unk00[0x14];
    uint32_t unk14;
};

extern "C" bool FUN_140666520(TargetStruct* self, void* unused)
{
    CompareStruct* comp = (CompareStruct*)DAT_1459dcbb0;
    if (comp != nullptr)
    {
        if (comp->unk14 == self->unk14)
        {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140666520

// @f4 0x140666540
namespace f4m_140666540 {
extern "C" void* DAT_1459dcde0;

struct TargetStruct
{
    uint8_t unk00[0x14];
    uint32_t unk14;
};

struct CompareStruct
{
    uint8_t unk00[0x14];
    uint32_t unk14;
};

extern "C" bool FUN_140666540(TargetStruct* self, void* unused)
{
    CompareStruct* comp = (CompareStruct*)DAT_1459dcde0;
    if (comp != nullptr)
    {
        if (comp->unk14 == self->unk14)
        {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140666540

// @f4 0x140666560
namespace f4m_140666560 {
struct TESForm {
    char baseFields[0x14];
    uint32_t formID;
};

void FUN_141b10f40(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor&, uint32_t, uint32_t, uint32_t);
extern uint32_t DAT_14372e298;
extern TESForm *DAT_1459de318, *DAT_1459de350, *DAT_1459de388;
extern TESForm *DAT_1459de3c0, *DAT_1459de3f8, *DAT_1459de430;

struct FormIDArray : BSScrapArrayAllocator, BSTArrayBase {
    void Reserve(uint32_t wanted) {
        if (wanted > capacity) {
            BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
            FUN_141b10f40(this, allocator, capacity, wanted, sizeof(uint32_t));
        }
    }

    void Append(const TESForm* form) {
        uint32_t id = form ? form->formID : 0;
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
        uint32_t index = AddUninitialized(allocator, capacity, sizeof(id));
        new (static_cast<uint32_t*>(data) + index) uint32_t(id);
    }
};

// src: reasoned from reserving space and collecting the IDs of six global forms.
void AppendGlobalFormIDs(FormIDArray& ids) {
    ids.Reserve(ids.size + DAT_14372e298);
    ids.Append(DAT_1459de318);
    ids.Append(DAT_1459de350);
    ids.Append(DAT_1459de388);
    ids.Append(DAT_1459de3c0);
    ids.Append(DAT_1459de3f8);
    ids.Append(DAT_1459de430);
}
}   // namespace f4m_140666560

// @f4 0x140666780
namespace f4m_140666780 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140666780(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140666780

// @f4 0x1406667d0
namespace f4m_1406667d0 {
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

bool FUN_1406667d0(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1406667d0

// @f4 0x1406668e0
namespace f4m_1406668e0 {
// The phoneme source data passed in by the caller.  src: layout derived from the
// field offsets used by this function.
struct PhonemeSetupData {
    void*    field_0;   // 0x00
    void*    field_8;   // 0x08
    uint32_t field_10;  // 0x10
    uint32_t field_14;  // 0x14
    uint32_t field_18;  // 0x18
    uint32_t field_1C;  // 0x1C
    uint32_t field_20;  // 0x20
    uint32_t field_24;  // 0x24
    uint32_t field_28;  // 0x28
    uint32_t field_2C;  // 0x2C
    uint32_t field_30;  // 0x30
    uint8_t  field_34;  // 0x34
};

struct BGShkPhonemeController;

// First three slots are unused here; slot 3 receives the phoneme setup data.
struct BGShkPhonemeControllerVTable {
    void* slot0;
    void* slot1;
    void* slot2;
    void (*slot3)(BGShkPhonemeController* self, void* data, void* field8);
};

struct BGShkPhonemeController {
    BGShkPhonemeControllerVTable* vtable;  // 0x00
    uint32_t field_8;                      // 0x08
    uint32_t field_C;                      // 0x0C
    uint32_t field_10;                     // 0x10
    uint32_t field_14;                     // 0x14
    uint32_t field_18;                     // 0x18
    uint32_t field_1C;                     // 0x1C
    uint16_t field_20;                     // 0x20
};

extern "C" uint16_t FUN_140687ae0(void* arg);

bool FUN_1406668e0(BGShkPhonemeController* pThis, PhonemeSetupData* pData)
{
    pThis->field_8 = pData->field_10;
    pThis->vtable->slot3(pThis, (char*)pData + 0x54, pData->field_8);
    if (pData->field_34) {
        pThis->field_20 = FUN_140687ae0(&pData->field_34);
        return true;
    }
    return false;
}
}   // namespace f4m_1406668e0

// @f4 0x140666940
namespace f4m_140666940 {
extern const char DAT_142c5f408[];   // "F"
extern const char DAT_142ce9b18[];   // "BSFaceGenNiNodeSkinned"

// NiRefObject.h is layout-only for the reference count; BSFixedString.h has no members yet, so the
// string handle is declared here with the members this controller uses.
class BSFixedString  // src: CommonLibF4
{
public:
    BSFixedString(const char* apString) throw();                 // Q14: nothrow callees
    BSFixedString& operator=(BSFixedString&& arString) throw();  // Q14: nothrow callees
    ~BSFixedString() throw();                                    // Q14: nothrow callees
    const char* pData;
};

class NiRTTI;
extern const NiRTTI DAT_145a01260;   // BSFaceGenNiNode::ms_RTTI

// The engine's runtime type record; IsKindOf walks the base chain.
class NiRTTI  // src: CommonLibF4
{
public:
    const char* m_pcName;
    const NiRTTI* m_pkBaseRTTI;
};

class NiObject : public NiRefObject  // src: CommonLibF4
{
public:
    virtual const NiRTTI* GetRTTI() const;   // slot 2 (+0x10)

    bool IsKindOf(const NiRTTI* apRTTI) const
    {
        for (const NiRTTI* pRTTI = GetRTTI(); pRTTI; pRTTI = pRTTI->m_pkBaseRTTI)
        {
            if (pRTTI == apRTTI)
                return true;
        }
        return false;
    }

    static bool IsKindOf(const NiRTTI* apRTTI, const NiObject* apObject)
    {
        if (!apObject)
            return false;
        return apObject->IsKindOf(apRTTI);
    }
};

class NiAVObject : public NiObject  // src: PDB 1.10.155
{
public:
};

template <class T>
class NiPointer  // src: CommonLibF4
{
public:
    T* m_pObject;

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
};

class BShkNonTransformController  // src: PDB 1.10.155
{
public:
    virtual ~BShkNonTransformController();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual bool FindTarget(const char* apName, NiAVObject* apRoot);

    unsigned int uiSource;              // 0x8
    unsigned char pad_000c[0x4];
    NiPointer<NiAVObject> spTarget;     // 0x10 (the base declares NiPointer<NiRefObject>)
};

class BShkFloatController : public BShkNonTransformController  // src: PDB 1.10.155
{
public:
};

class BGShkPhonemeController : public BShkFloatController  // src: PDB 1.10.155
{
public:
    virtual bool FindTarget(const char* apName, NiAVObject* apRoot);

    BSFixedString TargetName;
    unsigned short nTarget;
    short iTargetState;
};

// Moves the phoneme controller onto apRoot (or onto the face gen node when apName is "F") and keeps
// the target string and the countdown state in step with the base controller's lookup.
// src: PC_PDB_2019 0x140666940
bool BGShkPhonemeController::FindTarget(const char* apName, NiAVObject* apRoot)
{
    if (_stricmp(apName, DAT_142c5f408) == 0)
        apName = DAT_142ce9b18;

    // The base looks the name up; a phoneme target has to be a BSFaceGenNiNode to stay attached.

    bool bResult = BShkNonTransformController::FindTarget(apName, apRoot);
    if (bResult)
    {
        iTargetState = -1;
        bResult = NiObject::IsKindOf(&DAT_145a01260, spTarget.m_pObject);
        if (!bResult)
            spTarget = 0;
    }
    else
    {
        // Nothing found yet: hold the countdown and keep the current root as a provisional target.
        iTargetState--;
        if (iTargetState >= 1)
        {
            spTarget = apRoot;
            TargetName = BSFixedString(apName);
        }
        else
        {
            spTarget = 0;
            iTargetState = 0;
        }
    }
    return bResult;
}
}   // namespace f4m_140666940

// @f4 0x140666b00
namespace f4m_140666b00 {
struct FixedString {
    const void* entry;
};

struct NameTableEntry {
    FixedString name;
    void* value;
    NameTableEntry* next;
};

void FUN_141b41e60(FixedString* name);

struct NameTable {
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    NameTableEntry* endOfChain;
    NameTableEntry inlineEntries[32];
    NameTableEntry* entries;
};

typedef void (*ReleaseEntry)(FixedString& name, void*& value);

void FUN_140666b00(NameTable* table, ReleaseEntry release, bool resetStorage)
{
    NameTableEntry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->capacity;
        if (remaining) {
            do {
                --remaining;
                if (entry->next) {
                    release(entry->name, entry->value);
                    entry->next = 0;
                    FUN_141b41e60(&entry->name);
                }
                ++entry;
            } while (remaining);
        }

        if (resetStorage) {
            table->capacity = 0;
            table->entries = 0;
        }
    } else {
        table->capacity = 0;
    }

    const uint32_t capacity = table->capacity;
    table->freeCount = capacity;
    table->nextFree = capacity;
}
}   // namespace f4m_140666b00

// @f4 0x140666ba0
namespace f4m_140666ba0 {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry_140666ba0
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry_140666ba0* m_next;     // 10

	ScatterEntry_140666ba0(const BSFixedString& a_key, void* const& a_value, ScatterEntry_140666ba0* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void FUN_141b10830(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void FUN_140667600(ScatterEntry_140666ba0* a_entry, ScatterEntry_140666ba0* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable_140666ba0
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry_140666ba0* m_eolPtr;   // 10

	ScatterEntry_140666ba0* FUN_140667740(ScatterEntry_140666ba0* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry_140666ba0* Find(ScatterEntry_140666ba0* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry_140666ba0* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool FUN_140666ba0(ScatterEntry_140666ba0* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable_140666ba0::FUN_140666ba0(ScatterEntry_140666ba0* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry_140666ba0* entry = &a_entries[a_hash & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry_140666ba0(a_key, a_value, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry_140666ba0* found = Find(entry, a_key);
			if (found) {
				found->m_value = a_value;
				inserted = true;
			} else {
				ScatterEntry_140666ba0* freeEntry = FUN_140667740(a_entries);
				if (freeEntry) {
					unsigned int hash;
					FUN_141b10830(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry_140666ba0* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						FUN_140667600(freeEntry, entry->m_next, a_key, a_value);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry_140666ba0* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry_140666ba0), entry, sizeof(ScatterEntry_140666ba0));
						prev->m_next = freeEntry;
						FUN_140667600(entry, m_eolPtr, a_key, a_value);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace f4m_140666ba0

// @f4 0x140666d10
namespace f4m_140666d10 {
void FUN_141b10830(uint32_t* crc, const void* key, uint32_t seed); // CRC-32 of a pointer

// src: modding community (BSTHashMap)
struct HashMap_140666d10
{
    void FUN_140666d10(void* const* key, void* value, void* extra);
    bool FUN_140666ba0(void* entries, uint32_t hash, void* const* key, void* value, void* extra); // tries to insert
    void FUN_1406679a0();                                                                       // grows the table

    uint8_t unk000[0x318];
    void*   entries; // 0x318
};

// insert: retries after growing the table until the entry fits.
void HashMap_140666d10::FUN_140666d10(void* const* key, void* value, void* extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    uint32_t h = hash;
    while (!FUN_140666ba0(entries, h, key, value, extra))
        FUN_1406679a0();
}
}   // namespace f4m_140666d10

// @f4 0x140666db0
namespace f4m_140666db0 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGShkPhonemeController, BShkNonTransformController>, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32>>
extern const void* const DAT_142ce9ad0;
// vtable of AutoRegisterCreator<BGShkPhonemeController, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32>>
extern const void* const DAT_142ce9af0;

class BSFixedString;

void* FUN_140667840();
void FUN_140667bb0(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGShkPhonemeController, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32>>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the BShkNonTransformController
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGShkPhonemeController(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142ce9ad0;
    const void* self = creator;
    FUN_140667bb0(static_cast<char*>(FUN_140667840()) + 8, key, &self);
    *creator = &DAT_142ce9af0;
    return creator;
}
}   // namespace f4m_140666db0

// @f4 0x140666e00
namespace f4m_140666e00 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGShkPhonemeController, BShkNonTransformController>, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32>>
extern const void* const DAT_142ce9ad0;

class BSFixedString;

void* FUN_140667840();
void FUN_140667bb0(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<BGShkPhonemeController, BShkNonTransformController>, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32>>
// (constructor): registers the creator under its key with the BShkNonTransformController factory manager.
const void** AutoRegisterFactory_BGShkPhonemeController(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142ce9ad0;
    const void* self = creator;
    FUN_140667bb0(static_cast<char*>(FUN_140667840()) + 8, key, &self);
    return creator;
}
}   // namespace f4m_140666e00

// @f4 0x140666f00
namespace f4m_140666f00 {
void FUN_141b41d70(void*, void*, void*);

void* FUN_140666f00(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_141b41d70(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace f4m_140666f00

// @f4 0x140666f30
namespace f4m_140666f30 {
struct BSFixedString_140666f30
{
    void FUN_141b41d70(const char* text); // constructor

    const char* data;
};

struct Entry_140666f30
{
    Entry_140666f30* FUN_140666f30(void* value, const char* name, const uint64_t* data);

    BSFixedString_140666f30 name;  // 0x00
    uint64_t                data;  // 0x08
    void*                   value; // 0x10
};

// Constructor: the name, a copy of the data and the value.
Entry_140666f30* Entry_140666f30::FUN_140666f30(void* value, const char* name, const uint64_t* data)
{
    this->name.FUN_141b41d70(name);
    this->data = *data;
    this->value = value;
    return this;
}
}   // namespace f4m_140666f30
