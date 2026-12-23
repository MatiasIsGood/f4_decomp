// src/f4staging/f4blk_140e40000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x140e438f0
namespace f4m_140e438f0 {
// src: PC_PDB_2019 0x140e438f0

class Actor;
class TESPackage;
class TESObjectREFR;
class TESTopicInfo;
class TESIdleForm;
class AIProcess;

struct SmartPtr_14000ac90 {
    TESObjectREFR* ptr;
};

struct MiddleHighProcessData {
    char reserved[0x49d];
    bool bIdleFlag;
};

struct RefCountBlock {
    long count;
    virtual void first();
    virtual void release();
};

class AIProcess {
public:
    void StartNewPackage(Actor* apActor, TESPackage* apPack);

private:
    void* pMiddleLow;              // +0x00
    MiddleHighProcessData* pMiddleHigh; // +0x08
    void* pHigh;                   // +0x10
};

extern "C" {
uint64_t FUN_140411410(Actor* actor, void* outHandle);
bool FUN_14000ac90(uint64_t handle, SmartPtr_14000ac90& outPtr);
void FUN_140436c30(unsigned int value, SmartPtr_14000ac90& ptr, int eventType);
TESTopicInfo* FUN_140718f40(TESPackage* pack, Actor* actor);
bool FUN_140e35510(AIProcess* process, Actor& actor, int defaultObject, TESIdleForm* idle, bool arg4, void* arg5);
void FUN_140e77f20(AIProcess* process, bool value);
void FUN_140e2b950(AIProcess* process, Actor* actor, TESPackage* pack);
bool FUN_140e2aaa0(AIProcess* process, Actor* actor, void* topic, TESTopicInfo* info, bool a, bool b, bool c, bool d);
}

void AIProcess::StartNewPackage(Actor* apActor, TESPackage* apPack)
{
    if (!apPack)
        return;

    unsigned int handleSlot;
    uint64_t handle = FUN_140411410(apActor, &handleSlot);

    SmartPtr_14000ac90 smartPtr;
    smartPtr.ptr = nullptr;
    FUN_14000ac90(handle, smartPtr);

    FUN_140436c30(*(unsigned int*)((char*)apPack + 0x14), smartPtr, 0);

    TESObjectREFR* refr = smartPtr.ptr;
    if (refr) {
        RefCountBlock* block = (RefCountBlock*)((char*)refr + 0x20);
        long oldValue = _InterlockedExchangeAdd(&block->count, -1) - 1;
        if ((oldValue & 0x3ff) == 0)
            block->release();
    }

    bool bHigh = false;
    if (pHigh) {
        bHigh = true;
        TESIdleForm* idle = *(TESIdleForm**)((char*)apPack + 0x78);
        if (idle) {
            FUN_140e35510(this, *apActor, 0x35, idle, bHigh, nullptr);
            FUN_140e77f20(this, bHigh);
        } else {
            pMiddleHigh->bIdleFlag = true;
        }
    }

    TESTopicInfo* info = FUN_140718f40(apPack, apActor);
    if (info) {
        void* topic = *(void**)((char*)info + 0x20);
        FUN_140e2aaa0(this, apActor, topic, info, false, true, bHigh, false);
    }

    FUN_140e2b950(this, apActor, apPack);
}
}   // namespace f4m_140e438f0

// @f4 0x140e43a10
namespace f4m_140e43a10 {
// addr: 0x140e43a10
// src: public symbol name, PC_PDB_2019 0x140e43a10

class Actor_140e43a10;
class TESTopic_140e43a10;
class TESTopicInfo_140e43a10;
class TESIdleForm_140e43a10;
class TESObjectREFR_140e43a10;

struct Handle_140e43a10
{
    Handle_140e43a10() : m_uiHandle(0) {}
    Handle_140e43a10(const Handle_140e43a10& arRhs) : m_uiHandle(arRhs.m_uiHandle) {}
    uint32_t m_uiHandle;
};

class RefObject_140e43a10
{
public:
    virtual void Unk_00();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }

    volatile long m_uiRefCount;
    long m_uiPad;
};

class Form_140e43a10
{
public:
    virtual void Unk_00();

    uint8_t pad_08[0x0c];
    uint32_t formID;
    uint64_t pad_18;
};

struct Handle_140e43a10;
class TESObjectREFR_140e43a10 : public Form_140e43a10, public RefObject_140e43a10
{
public:
    Handle_140e43a10 FUN_140411410();
};

class Actor_140e43a10 : public TESObjectREFR_140e43a10
{
};

template <class T>
class Pointer_140e43a10;

extern "C" bool FUN_14000ac90(const Handle_140e43a10& arHandle,
                              Pointer_140e43a10<TESObjectREFR_140e43a10>& arOut);

template <class T>
class Pointer_140e43a10
{
public:
    Pointer_140e43a10() : m_pObject(0) {}
    template <class H>
    Pointer_140e43a10(const H& h) : m_pObject(0)
    {
        FUN_14000ac90(h, *this);
    }

    T* m_pObject;
};

struct PackageEventAction_140e43a10
{
    TESIdleForm_140e43a10*  pIdle;
    TESTopic_140e43a10*     pTopic;
    TESTopicInfo_140e43a10* pTopicInfo;
};

class Package_140e43a10 : public Form_140e43a10
{
public:
    uint8_t pad_20[0x88];
    PackageEventAction_140e43a10 OnChange;
};

class TESTopicInfo_140e43a10
{
public:
    uint8_t pad_00[0x20];
    TESTopic_140e43a10* pTopic;
};

extern "C" void FUN_140436c30(unsigned int auiFormID,
                              const Pointer_140e43a10<TESObjectREFR_140e43a10>& arRef,
                              int aeType);
extern "C" TESTopicInfo_140e43a10* FUN_140718f70(Package_140e43a10* apPack,
                                                 Actor_140e43a10* apActor);

class Process_140e43a10
{
public:
    void* pMiddleLow;
    void* pMiddleHigh;
    void* pHigh;

    void FUN_140e43a10(Actor_140e43a10* apActor, Package_140e43a10* apPack);
};

extern "C" bool FUN_140e35510(Process_140e43a10* apThis, Actor_140e43a10& arActor, int aeObject,
                              TESIdleForm_140e43a10* apIdle, bool abUnk,
                              TESObjectREFR_140e43a10* apTarget);
extern "C" bool FUN_140e2aaa0(Process_140e43a10* apThis, Actor_140e43a10* apActor,
                              TESTopic_140e43a10* apTopic, TESTopicInfo_140e43a10* apInfo,
                              bool abUnk1, bool abUnk2, bool abUnk3, bool abUnk4);

void Process_140e43a10::FUN_140e43a10(Actor_140e43a10* apActor, Package_140e43a10* apPack)
{
    if (!apPack)
        return;

    Pointer_140e43a10<TESObjectREFR_140e43a10> spActor(apActor->FUN_140411410());
    FUN_140436c30(apPack->formID, spActor, 2);
    if (spActor.m_pObject)
        spActor.m_pObject->DecRefCount();

    bool bHighProcess = false;
    if (pHigh)
    {
        TESIdleForm_140e43a10* pIdle = apPack->OnChange.pIdle;
        bHighProcess = true;
        if (pIdle)
            FUN_140e35510(this, *apActor, 0x35, pIdle, true, 0);
    }

    TESTopicInfo_140e43a10* pInfo = FUN_140718f70(apPack, apActor);
    if (pInfo)
        FUN_140e2aaa0(this, apActor, pInfo->pTopic, pInfo, false, true, bHighProcess, false);
}
}   // namespace f4m_140e43a10

// @f4 0x140e43eb0
namespace f4m_140e43eb0 {
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset494(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[293];
    }
    return 0.0f;
}
}   // namespace f4m_140e43eb0

// @f4 0x140e43ed0
namespace f4m_140e43ed0 {
void FUN_140e43ed0(uint64_t arg1, float arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    if (!(value1 == 0)) {
        *reinterpret_cast<float*>(value1 + 0x494) = arg2;
    }
}
}   // namespace f4m_140e43ed0

// @f4 0x140e43ef0
namespace f4m_140e43ef0 {
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset498(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[294];
    }
    return 0.0f;
}
}   // namespace f4m_140e43ef0

// @f4 0x140e43f10
namespace f4m_140e43f10 {
// FUN_140e43f10: sets the float at +0x498 of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct Inner_140e43f10 {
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
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    uint64_t unk3E0;  // 3E0
    uint64_t unk3E8;  // 3E8
    uint64_t unk3F0;  // 3F0
    uint64_t unk3F8;  // 3F8
    uint64_t unk400;  // 400
    uint64_t unk408;  // 408
    uint64_t unk410;  // 410
    uint64_t unk418;  // 418
    uint64_t unk420;  // 420
    uint64_t unk428;  // 428
    uint64_t unk430;  // 430
    uint64_t unk438;  // 438
    uint64_t unk440;  // 440
    uint64_t unk448;  // 448
    uint64_t unk450;  // 450
    uint64_t unk458;  // 458
    uint64_t unk460;  // 460
    uint64_t unk468;  // 468
    uint64_t unk470;  // 470
    uint64_t unk478;  // 478
    uint64_t unk480;  // 480
    uint64_t unk488;  // 488
    uint64_t unk490;  // 490
    float    value;  // 498
};

struct Object_140e43f10 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_140e43f10* inner;  // 10

    void FUN_140e43f10(float a_value);
};

void Object_140e43f10::FUN_140e43f10(float a_value)
{
    if (inner) {
        inner->value = a_value;
    }
}
}   // namespace f4m_140e43f10

// @f4 0x140e43f30
namespace f4m_140e43f30 {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

int FUN_140e43f30(Obj* self) { return self->m_value ? *(int*)(self->m_value + 0x478) : 0; }
}   // namespace f4m_140e43f30

// @f4 0x140e43f50
namespace f4m_140e43f50 {
struct FUN_140e43f50_Data
{
    uint8_t unk000[0x478];
    int32_t total; // 0x478
};

// Reasoned: adds to the total of the optional data at 0x10.
struct FUN_140e43f50_Owner
{
    void FUN_140e43f50(int32_t amount);

    uint8_t             unk00[0x10];
    FUN_140e43f50_Data* data; // 0x10
};

void FUN_140e43f50_Owner::FUN_140e43f50(int32_t amount)
{
    if (data)
        data->total += amount;
}
}   // namespace f4m_140e43f50

// @f4 0x140e43f70
namespace f4m_140e43f70 {
// The part's setting at +0x478.  src: reasoned name
struct Part {
    char unknown000[0x478];
    uint32_t setting;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void FUN_140e43f70(uint32_t value);
};

// Sets the part's setting, if there is a part.
void Owner::FUN_140e43f70(uint32_t value)
{
    if (part)
        part->setting = value;
}
}   // namespace f4m_140e43f70
