// src/f4staging/f4blk_140e40000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x140e46010
namespace f4m_140e46010 {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

void FUN_140e46010(Obj* self, unsigned char v) { if (self->m_value) self->m_value[0x580] = v; }
}   // namespace f4m_140e46010

// @f4 0x140e46030
namespace f4m_140e46030 {
// The part's value at +0x410.  src: reasoned name
struct Part {
    char unknown000[0x410];
    void* value;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void* FUN_140e46030() const;
};

// The part's value, or null when there is no part.
void* Owner::FUN_140e46030() const
{
    return part ? part->value : 0;
}
}   // namespace f4m_140e46030

// @f4 0x140e46050
namespace f4m_140e46050 {
struct HandlerTarget
{
    char pad000[0x410];
    void* handler;
};

struct HandlerOwner
{
    char pad00[0x10];
    HandlerTarget* target;
};

// src: reasoned name (stores the handler on the target when one is attached)
void SetTargetHandler(HandlerOwner* owner, void* handler)
{
    if (owner->target)
        owner->target->handler = handler;
}
}   // namespace f4m_140e46050

// @f4 0x140e46070
namespace f4m_140e46070 {
// A 32-bit handle with a copy constructor.
struct Handle {
    uint32_t value;

    Handle(const Handle& other) : value(other.value) {}
};

extern const Handle DAT_1438cce04;  // the empty handle

struct Owner {
    uint64_t unk00;
    uint64_t unk08;
    char* linked;

    Handle FUN_140e46070() const;
};

// FUN_140e46070: the handle at +0x428 of the linked object, or the empty handle when nothing is linked.  src: reasoned name (placeholder kept)
Handle Owner::FUN_140e46070() const
{
    const Handle* source = linked ? (const Handle*)(linked + 0x428) : &DAT_1438cce04;
    return *source;
}
}   // namespace f4m_140e46070

// @f4 0x140e460a0
namespace f4m_140e460a0 {
struct FUN_140e460a0_Target
{
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
    uint64_t unk18;
};

extern "C" void FUN_140e460a0(FUN_140e460a0_Target* self, uint32_t* val_rdx)
{
    void* r8_val = self->unk10;
    if (r8_val != nullptr)
    {
        uint32_t rdx_val = *val_rdx;
        int32_t* target = (int32_t*)r8_val;
        target[0x428 / 4] = rdx_val;
    }
}
}   // namespace f4m_140e460a0

// @f4 0x140e460c0
namespace f4m_140e460c0 {
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset490(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[292];
    }
    return 0.0f;
}
}   // namespace f4m_140e460c0

// @f4 0x140e460e0
namespace f4m_140e460e0 {
// FUN_140e460e0: sets the float at +0x490 of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct Inner_140e460e0 {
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
    float    value;  // 490
};

struct Object_140e460e0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_140e460e0* inner;  // 10

    void FUN_140e460e0(float a_value);
};

void Object_140e460e0::FUN_140e460e0(float a_value)
{
    if (inner) {
        inner->value = a_value;
    }
}
}   // namespace f4m_140e460e0

// @f4 0x140e461d0
namespace f4m_140e461d0 {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x59b.  src: reasoned name
struct Part {
    char unknown000[0x59b];
    bool flag;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    bool FUN_140e461d0() const;
};

// The part's value, or the default when there is no part.
bool Owner::FUN_140e461d0() const
{
    return part ? part->flag : false;
}
}   // namespace f4m_140e461d0

// @f4 0x140e46270
namespace f4m_140e46270 {
// addr: 0x140e46270
// src: RTTI (BSHandleRefObject); PC_PDB_2019 0x140e46270 (AIProcess::ClearFaceGenLoadPending); Gamebryo (NiPointer<T>)

struct BSHandleRefObject_140e46270
{
	virtual void V00();
	virtual void DeleteThis();  // 08

	uint32_t uiRefCountAndHandle;  // 08
};

struct MiddleHighProcessData_140e46270
{
	uint8_t unk000[0x59B];
	bool bFaceGenLoadPending;  // 59B
};

struct AIProcess_140e46270
{
	uint8_t unk00[0x10];
	MiddleHighProcessData_140e46270* middleHigh;  // 10
};

struct TESObjectREFR_140e46270
{
	uint8_t unk00[0x1A];
	uint8_t formType;                       // 1A
	uint8_t unk1B[5];
	BSHandleRefObject_140e46270 handleRef;  // 20
	uint8_t unk30[0x2D0];
	AIProcess_140e46270* currentProcess;    // 300
};

struct Actor_140e46270 : public TESObjectREFR_140e46270
{
};

template <class T>
struct NiPointer_140e46270
{
	~NiPointer_140e46270()
	{
		if (m_pObject) {
			BSHandleRefObject_140e46270* pRef = &m_pObject->handleRef;
			if (((_InterlockedExchangeAdd(reinterpret_cast<long*>(&pRef->uiRefCountAndHandle), -1) - 1) & 0x3FF) == 0)
				pRef->DeleteThis();
		}
	}
	T* m_pObject;
};

struct BSPointerHandle_140e46270
{
	uint32_t uiHandle;
};

// BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer
__declspec(noalias) bool FUN_14000ab60(BSPointerHandle_140e46270& arHandle, NiPointer_140e46270<TESObjectREFR_140e46270>& arSmartPointer) throw();

// AIProcess::ClearFaceGenLoadPending
void FUN_140e46270(void* apData)
{
	BSPointerHandle_140e46270 href;
	href.uiHandle = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(apData));
	NiPointer_140e46270<TESObjectREFR_140e46270> spref;
	spref.m_pObject = 0;
	FUN_14000ab60(href, spref);
	if (spref.m_pObject) {
		Actor_140e46270* pActor = spref.m_pObject->formType == 0x41 ? static_cast<Actor_140e46270*>(spref.m_pObject) : 0;
		if (pActor && pActor->currentProcess && pActor->currentProcess->middleHigh)
			pActor->currentProcess->middleHigh->bFaceGenLoadPending = false;
	}
}
}   // namespace f4m_140e46270

// @f4 0x140e462f0
namespace f4m_140e462f0 {
extern uint32_t DAT_1438cce04;

struct Inner_140e462f0
{
    char pad[0x274];
    uint32_t value;
};

struct Holder_140e462f0
{
    char pad[0x10];
    Inner_140e462f0* inner;
};

uint32_t* FUN_140e462f0(Holder_140e462f0* self, uint32_t* out)
{
    const uint32_t* p;
    if (self->inner)
        p = &self->inner->value;
    else
        p = &DAT_1438cce04;
    *out = *p;
    return out;
}
}   // namespace f4m_140e462f0

// @f4 0x140e46320
namespace f4m_140e46320 {
// src: RTTI (class key)
class TESObjectREFR;

// A handle into the object handle table: index and age bits.  src: modding community (Buffout 4 PDB)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t handle;
};

// A typed handle.  src: modding community (Buffout 4 PDB)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle(const BSPointerHandle& other) { this->handle = other.handle; }
};

// src: RTTI
class MiddleHighProcessData {
public:
    uint8_t pad000[0x274];
    BSPointerHandle<TESObjectREFR> pathLookAtTarget;
};

// An actor's AI state, in parts that exist only while the actor is processed at that level.  src: RTTI
class AIProcess {
public:
    void SetPathLookAtTarget(BSPointerHandle<TESObjectREFR> handle);

    uint8_t pad00[0x10];
    MiddleHighProcessData* middleHigh;
};

// Stores the handle when the process has its middleHigh part.  src: modding community (Buffout 4 PDB)
void AIProcess::SetPathLookAtTarget(BSPointerHandle<TESObjectREFR> handle)
{
    if (middleHigh) {
        middleHigh->pathLookAtTarget = handle;
    }
}
}   // namespace f4m_140e46320

// @f4 0x140e46340
namespace f4m_140e46340 {
extern uint32_t DAT_1438cce04;

void FUN_140e46340(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    if (value1 == 0) {
        return;
    }
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg2);
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(value1 + 0x274);
    if (value3 != value2) {
        return;
    }
    const uint32_t value4 = DAT_1438cce04;
    *reinterpret_cast<uint32_t*>(value1 + 0x274) = value4;
    return;
}
}   // namespace f4m_140e46340

// @f4 0x140e46370
namespace f4m_140e46370 {
struct Part;
int FUN_140e64270(Part* part);

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    int FUN_140e46370();
};

// Hands the part on when there is one.
int Owner::FUN_140e46370()
{
    if (part)
        return FUN_140e64270(part);
    return 0;
}
}   // namespace f4m_140e46370

// @f4 0x140e46930
namespace f4m_140e46930 {
class Actor;
class DetectionListener;
class HighProcessData;
class ActorKnowledge;
class AIProcess;

enum DETECTION_PRIORITY
{
    DETECTION_PRIORITY_0,
    DETECTION_PRIORITY_1,
    DETECTION_PRIORITY_2,
    DETECTION_PRIORITY_3
};

class ProcessLists
{
public:
    char pad[0x30];
    bool bDetectionEnabled;
};

extern ProcessLists* DAT_1458cee98;

class BGSAIOperationsMeter
{
public:
    void FUN_1406a2e70();
};
extern BGSAIOperationsMeter* DAT_145a01710;

class HighProcessData
{
public:
    char pad[0x4c0];
    DetectionListener* pDetectionListener;
};

class ActorKnowledge
{
public:
    void AddDetectionListener(DetectionListener* apListener, DETECTION_PRIORITY aePriority);
    void RemoveDetectionListener(DetectionListener* apListener);

    char pad[0x48];
    uint32_t uiFlags;

    bool IsListening() const { return (uiFlags >> 1) & 1; }
};

class AIProcess
{
public:
    ActorKnowledge* CreateActorKnowledge(Actor* apOwner, Actor* apTarget);
    void UpdateDetection(Actor* apOwner, Actor* apTarget);

    char pad00[0x10];
    HighProcessData* pHigh;
};

class Actor
{
public:
    char pad[0x300];
    AIProcess* pCurrentProcess;
};

ActorKnowledge* FUN_140e64270(HighProcessData* pHigh, Actor* apTarget);
bool FUN_140e64d70(Actor* apOwner, Actor* apTarget);

// src: PC_PDB_2019 0x140e46930
void AIProcess::UpdateDetection(Actor* apOwner, Actor* apTarget)
{
    if (pHigh && apTarget->pCurrentProcess && apTarget->pCurrentProcess->pHigh && DAT_1458cee98->bDetectionEnabled)
    {
        ActorKnowledge* pKnowledge = FUN_140e64270(pHigh, apTarget);
        if (FUN_140e64d70(apOwner, apTarget))
        {
            if (!pKnowledge)
            {
                pKnowledge = CreateActorKnowledge(apOwner, apTarget);
                pKnowledge->AddDetectionListener(pHigh->pDetectionListener, DETECTION_PRIORITY_3);
            }
            else if (!pKnowledge->IsListening())
            {
                pKnowledge->AddDetectionListener(pHigh->pDetectionListener, DETECTION_PRIORITY_3);
            }
        }
        else if (pKnowledge)
        {
            pKnowledge->RemoveDetectionListener(pHigh->pDetectionListener);
        }
        DAT_145a01710->FUN_1406a2e70();
    }
}
}   // namespace f4m_140e46930

// @f4 0x140e46a30
namespace f4m_140e46a30 {
struct Item_140e46a30 { void* key; void* value; };

struct List_140e46a30
{
    Item_140e46a30* data;
    uint32_t cap; uint32_t pad; uint32_t size;
    Item_140e46a30* begin() { return size == 0 ? 0 : data; }
    Item_140e46a30* end() { return size == 0 ? 0 : data + size; }
};

struct Inner_140e46a30
{
    char pad[0x2e8];
    List_140e46a30 list;        // 0x2e8
};

void FUN_140f5d870(void* value);

struct Owner_140e46a30
{
    char pad[0x10];
    Inner_140e46a30* inner;     // 0x10

    void FUN_140e46a30();
};

void Owner_140e46a30::FUN_140e46a30()
{
    Inner_140e46a30* p = inner;
    if (p)
    {
        Item_140e46a30* it = p->list.begin();
        Item_140e46a30* last = p->list.end();
        for (; it != last; ++it)
            FUN_140f5d870(it->value);
    }
}
}   // namespace f4m_140e46a30

// @f4 0x140e46d90
namespace f4m_140e46d90 {
struct Timer_140e46d90 {
    uint8_t unk00;
};

struct Effect_140e46d90 {
    uint8_t unk00;
};

struct State_140e46d90 {
    uint32_t unk00[0x10];
    uint32_t mode40;              // 0x40
    uint8_t unk44[4];
    uint64_t target48;            // 0x48
    int32_t unk50;                // 0x50
    uint32_t unk54;               // 0x54
    uint8_t unk58[0x2b0];
    Effect_140e46d90 effect308;   // 0x308
    uint8_t unk309[0xc3];
    Timer_140e46d90 timer3cc;     // 0x3cc
    uint8_t unk3cd[0x1b9];
    uint8_t active586;            // 0x586
};

struct Owner_140e46d90 {
    uint8_t unk00[0x10];
    State_140e46d90* state;       // 0x10
};

void FUN_141ac8110(Timer_140e46d90* timer);
void FUN_140e65f50(Effect_140e46d90* effect, bool flag);

void FUN_140e46d90(Owner_140e46d90* owner, bool reset)
{
    State_140e46d90* state = owner->state;
    if (!state)
        return;
    if (reset) {
        state->target48 = 0;
        owner->state->unk50 = -1;
        owner->state->unk54 = 0;
        owner->state->mode40 = 0;
        if (!owner->state->active586)
            return;
        FUN_141ac8110(&owner->state->timer3cc);
        if (owner->state)
            FUN_140e65f50(&owner->state->effect308, true);
        owner->state->active586 = 0;
    } else {
        state->mode40 = state->target48 ? 6 : 0;
        FUN_141ac8110(&owner->state->timer3cc);
        if (owner->state)
            FUN_140e65f50(&owner->state->effect308, true);
    }
}
}   // namespace f4m_140e46d90

// @f4 0x140e46e60
namespace f4m_140e46e60 {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

int FUN_140e46e60(Obj* self) { return self->m_value ? *(int*)(self->m_value + 0x40) : 0; }
}   // namespace f4m_140e46e60

// @f4 0x140e46e80
namespace f4m_140e46e80 {
// The part's setting at +0x40.  src: reasoned name
struct Part {
    char unknown000[0x40];
    uint32_t setting;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void FUN_140e46e80(uint32_t value);
};

// Sets the part's setting, if there is a part.
void Owner::FUN_140e46e80(uint32_t value)
{
    if (part)
        part->setting = value;
}
}   // namespace f4m_140e46e80

// @f4 0x140e46ea0
namespace f4m_140e46ea0 {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

void* FUN_140e46ea0(Obj* self) { return self->m_value ? *(void**)(self->m_value + 0x48) : 0; }
}   // namespace f4m_140e46ea0

// @f4 0x140e46ec0
namespace f4m_140e46ec0 {
struct BaseStruct
{
    uint8_t unk00[0x10];
    void* unk10;
};

struct DataStruct
{
    uint8_t unk00[0x50];
    uint32_t unk50;
};

extern "C" uint32_t FUN_140e46ec0(BaseStruct* self)
{
    void* data_ptr = self->unk10;

    if (data_ptr != nullptr)
    {
        DataStruct* data = (DataStruct*)data_ptr;
        return data->unk50;
    }
    else
    {
        return 0xffffffff;
    }
}
}   // namespace f4m_140e46ec0

// @f4 0x140e46ee0
namespace f4m_140e46ee0 {
// The part's setting at +0x50.  src: reasoned name
struct Part {
    char unknown000[0x50];
    uint32_t setting;
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void FUN_140e46ee0(uint32_t value);
};

// Sets the part's setting, if there is a part.
void Owner::FUN_140e46ee0(uint32_t value)
{
    if (part)
        part->setting = value;
}
}   // namespace f4m_140e46ee0

// @f4 0x140e46f00
namespace f4m_140e46f00 {
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset54(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[21];
    }
    return 0.0f;
}
}   // namespace f4m_140e46f00

// @f4 0x140e46f20
namespace f4m_140e46f20 {
// FUN_140e46f20: sets the float at +0x54 of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct Inner_140e46f20 {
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
    uint32_t unk50;  // 50
    float    value;  // 54
};

struct Object_140e46f20 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    Inner_140e46f20* inner;  // 10

    void FUN_140e46f20(float a_value);
};

void Object_140e46f20::FUN_140e46f20(float a_value)
{
    if (inner) {
        inner->value = a_value;
    }
}
}   // namespace f4m_140e46f20

// @f4 0x140e46f40
namespace f4m_140e46f40 {
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset58(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[22];
    }
    return 0.0f;
}
}   // namespace f4m_140e46f40

// @f4 0x140e46f60
namespace f4m_140e46f60 {
struct Target_140e46f60
{
    uint8_t unk00[0x58];
    float   value; // 0x58
};

struct Owner_140e46f60
{
    void FUN_140e46f60(float value);

    uint8_t           unk00[0x10];
    Target_140e46f60* target; // 0x10
};

// Passes the value on to the target, when there is one.
void Owner_140e46f60::FUN_140e46f60(float value)
{
    if (target)
    {
        target->value = value;
    }
}
}   // namespace f4m_140e46f60

// @f4 0x140e46f80
namespace f4m_140e46f80 {
extern "C" void* FUN_14006b1f0();

struct Cls_140e46f80 {
    uint8_t unk00[0x10];
    uint8_t* unk10;
};

struct Cls_140e46f80_arg {
    uint8_t unk00[0x170];
    uint32_t unk170;
};

extern "C" float FUN_140e46f80(Cls_140e46f80* self, Cls_140e46f80_arg* arg)
{
    uint8_t* p = self->unk10;
    if (p == nullptr) {
        return 0.0f;
    }
    if (arg->unk170 == 5U) {
        return *reinterpret_cast<float*>(p + 0x60);
    }
    void* r = FUN_14006b1f0();
    if (arg == *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(r) + 0xd8)) {
        return *reinterpret_cast<float*>(self->unk10 + 0x5c);
    }
    r = FUN_14006b1f0();
    if (arg == *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(r) + 0x240)) {
        return *reinterpret_cast<float*>(self->unk10 + 0x64);
    }
    r = FUN_14006b1f0();
    if (arg == *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(r) + 8)) {
        return *reinterpret_cast<float*>(self->unk10 + 0x68);
    }
    r = FUN_14006b1f0();
    if (arg == *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(r) + 0x1d0)) {
        return *reinterpret_cast<float*>(self->unk10 + 0x6c);
    }
    return 0.0f;
}
}   // namespace f4m_140e46f80
