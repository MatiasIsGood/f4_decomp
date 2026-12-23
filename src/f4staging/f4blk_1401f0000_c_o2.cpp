// src/f4staging/f4blk_1401f0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x1401fc230
namespace f4m_1401fc230 {
// Compares two values according to a comparison mode (1..6).
int FUN_1401fc230(int aMode, unsigned int aValue, unsigned int aTest)
{
	int result = 0;
	switch (aMode) {
	case 1: result = aValue == aTest; break;
	case 2: result = aTest >= 1; break;
	case 4: result = aValue != aTest; break;
	case 5: result = aTest == 0; break;
	case 3: result = aTest == 1; break;
	case 6: if (aTest == 0 || aTest == aValue) result = 1; break;
	}
	return result;
}
}   // namespace f4m_1401fc230

// @f4 0x1401fc2c0
namespace f4m_1401fc2c0 {
// True unless the id is set and equals the other.
bool FUN_1401fc2c0(int id, int other)
{
    if (id && id == other)
        return false;
    return true;
}
}   // namespace f4m_1401fc2c0

// @f4 0x1401fc2e0
namespace f4m_1401fc2e0 {
struct ActorValueOwner;
struct ActorValueOwnerTable {
  const void *unknown00;
  float (*GetValue)(ActorValueOwner *owner, const void *value);
};
struct ActorValueOwner {
  const ActorValueOwnerTable *vtable;
};
extern const void *FUN_14006b1f0();
// src: reasoned integer value query through the embedded actor-value owner.
int32_t QueryEmbeddedActorValue(void *actor) {
  if (actor) {
    const uint8_t *definitions = static_cast<const uint8_t *>(FUN_14006b1f0());
    const void *value = *reinterpret_cast<void *const *>(definitions + 0x408);
    ActorValueOwner *owner = reinterpret_cast<ActorValueOwner *>(
        static_cast<uint8_t *>(actor) + 0x58);
    return static_cast<int32_t>(owner->vtable->GetValue(owner, value));
  }
  return 0;
}
}   // namespace f4m_1401fc2e0

// @f4 0x1401fc360
namespace f4m_1401fc360 {
class TESForm;
class ActorValueInfo;

class ActorValue
{
public:
    char pad00[0x408];
    ActorValueInfo* pAV1;       // 0x408
    ActorValueInfo* pAV2;       // 0x410
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetValue(const ActorValueInfo* apInfo);
};

class TESObjectREFR
{
public:
    char pad00[0x58];
    ActorValueOwner actorValueOwner;    // 0x58
    char pad60[0xe0 - 0x60];
    TESForm* pBaseForm;                 // 0xe0
};

class TESObjectACTI
{
public:
    static bool IsSwitch(const TESForm* apForm);
};

class BGSOpenCloseForm
{
public:
    enum OPEN_STATE { OPEN_STATE_NONE = 0, OPEN_STATE_OPEN = 1 };
    static OPEN_STATE GetOpenState(const TESObjectREFR* apRef);
};

namespace Workshop { bool ItemNeedsRepair(const TESObjectREFR* apRef); }

namespace PowerUtils {
bool ItemIsPowerReceiver(const TESObjectREFR& arRefr);
bool ItemInterruptsPower(TESObjectREFR& arRefr);
}

static float getPowerValue(TESObjectREFR& ref, bool first) {
    ActorValue& values = BSTSingletonImplicit<ActorValue>::QInstance();
    ActorValueInfo* info = first ? values.pAV1 : values.pAV2;
    return ref.actorValueOwner.GetValue(info);
}
// src: PC_PDB_2019 0x1401fc360
bool PowerUtils::ItemInterruptsPower(TESObjectREFR& arRefr) {
    return !ItemIsPowerReceiver(arRefr) && ((TESObjectACTI::IsSwitch(arRefr.pBaseForm) && BGSOpenCloseForm::GetOpenState(&arRefr) == BGSOpenCloseForm::OPEN_STATE_OPEN) || Workshop::ItemNeedsRepair(&arRefr) || (static_cast<int>(getPowerValue(arRefr, true)) && !(getPowerValue(arRefr, false) > 0.0f)));
}
}   // namespace f4m_1401fc360

// @f4 0x1401fc4b0
namespace f4m_1401fc4b0 {
struct FUN_1401fc4b0_Part;
void FUN_141d70d60(FUN_1401fc4b0_Part* part, bool a, bool b);

// Reasoned: applies the flag to this object's part (virtual at 0x460).
class FUN_1401fc4b0_Object
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk00A();
    virtual void Unk00B();
    virtual void Unk00C();
    virtual void Unk00D();
    virtual void Unk00E();
    virtual void Unk00F();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk01A();
    virtual void Unk01B();
    virtual void Unk01C();
    virtual void Unk01D();
    virtual void Unk01E();
    virtual void Unk01F();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk02A();
    virtual void Unk02B();
    virtual void Unk02C();
    virtual void Unk02D();
    virtual void Unk02E();
    virtual void Unk02F();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk03A();
    virtual void Unk03B();
    virtual void Unk03C();
    virtual void Unk03D();
    virtual void Unk03E();
    virtual void Unk03F();
    virtual void Unk040();
    virtual void Unk041();
    virtual void Unk042();
    virtual void Unk043();
    virtual void Unk044();
    virtual void Unk045();
    virtual void Unk046();
    virtual void Unk047();
    virtual void Unk048();
    virtual void Unk049();
    virtual void Unk04A();
    virtual void Unk04B();
    virtual void Unk04C();
    virtual void Unk04D();
    virtual void Unk04E();
    virtual void Unk04F();
    virtual void Unk050();
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();
    virtual void Unk057();
    virtual void Unk058();
    virtual void Unk059();
    virtual void Unk05A();
    virtual void Unk05B();
    virtual void Unk05C();
    virtual void Unk05D();
    virtual void Unk05E();
    virtual void Unk05F();
    virtual void Unk060();
    virtual void Unk061();
    virtual void Unk062();
    virtual void Unk063();
    virtual void Unk064();
    virtual void Unk065();
    virtual void Unk066();
    virtual void Unk067();
    virtual void Unk068();
    virtual void Unk069();
    virtual void Unk06A();
    virtual void Unk06B();
    virtual void Unk06C();
    virtual void Unk06D();
    virtual void Unk06E();
    virtual void Unk06F();
    virtual void Unk070();
    virtual void Unk071();
    virtual void Unk072();
    virtual void Unk073();
    virtual void Unk074();
    virtual void Unk075();
    virtual void Unk076();
    virtual void Unk077();
    virtual void Unk078();
    virtual void Unk079();
    virtual void Unk07A();
    virtual void Unk07B();
    virtual void Unk07C();
    virtual void Unk07D();
    virtual void Unk07E();
    virtual void Unk07F();
    virtual void Unk080();
    virtual void Unk081();
    virtual void Unk082();
    virtual void Unk083();
    virtual void Unk084();
    virtual void Unk085();
    virtual void Unk086();
    virtual void Unk087();
    virtual void Unk088();
    virtual void Unk089();
    virtual void Unk08A();
    virtual void Unk08B();    virtual FUN_1401fc4b0_Part* GetPart(); // 0x460

    void FUN_1401fc4b0(bool flag);
};

void FUN_1401fc4b0_Object::FUN_1401fc4b0(bool flag)
{
    FUN_141d70d60(GetPart(), true, flag);
}
}   // namespace f4m_1401fc4b0

// @f4 0x1401fc4e0
namespace f4m_1401fc4e0 {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    void* m10; // +0x10
};

extern int DAT_1458e0a88;
extern void* DAT_1458d4f30;
extern void* DAT_1458d5450;
extern void* DAT_1458d5458;
extern void* DAT_1458d5460;
extern void* DAT_1458d5468;
extern void* DAT_1458d5470;
extern void* DAT_1458e0a80;
void* FUN_141b41d40(void*, const char*);
void* FUN_142936bcc(void (*)());
void FUN_142b60270();

bool FUN_1401fc4e0(Object* apArg1)
{
    if ((DAT_1458e0a88 & 1) == 0)
    {
        DAT_1458e0a88 = DAT_1458e0a88 | 1;
        FUN_141b41d40(&DAT_1458e0a80, "WorkshopConnectPoints");
        FUN_142936bcc(FUN_142b60270);
    }
    if (((((((apArg1->m0 != 0 && (void*)apArg1->m0->m10 != (void*)DAT_1458d5450) && (void*)apArg1->m0->m10 != (void*)DAT_1458d5458) && (void*)apArg1->m0->m10 != (void*)DAT_1458d5460) && (void*)apArg1->m0->m10 != (void*)DAT_1458d5468) && (void*)apArg1->m0->m10 != (void*)DAT_1458d5470) && (void*)apArg1->m0->m10 != (void*)DAT_1458d4f30) && (void*)apArg1->m0->m8 == (void*)DAT_1458e0a80)
    {
        return true;
    }
    return false;
}
}   // namespace f4m_1401fc4e0

// @f4 0x1401fc580
namespace f4m_1401fc580 {
extern const unsigned char DAT_1401fc6b4[0x1fc6b4] = {1};

extern void* DAT_145aa4388;
extern int DAT_1438cce04;
extern float DAT_1436dbcd8;
extern uint8_t DAT_1436dbca8;
extern float DAT_1436dbcc0;
extern float DAT_1467230d0;
extern uint8_t DAT_1436dbc90;
extern float DAT_142c66a50;
extern float DAT_142c5bf74;
extern float DAT_142c66a54;
extern float DAT_1436dbc60;
extern float DAT_1436dbc48;
extern float DAT_1436dbc78;
extern float DAT_142c5442c;
extern float DAT_142c66a48;
extern float DAT_142c66a4c;
extern float DAT_142c66a5c;
extern float DAT_142c66a58;
extern float DAT_142c48d60;
extern unsigned char DAT_140000000[];
void FUN_1428340f0(float, float, float);
void FUN_142834180();

void FUN_1401fc580(int aeColor)
{
    int color = aeColor;
    float f0 = DAT_1436dbcd8;
    if (*(int*)((uint8_t*)DAT_145aa4388 + 0xb1c) != DAT_1438cce04)
        color = 1;
    uint8_t flag = DAT_1436dbca8;
    float f1 = DAT_1436dbcc0;
    DAT_1467230d0 = flag != 0 ? f1 : f0;

    switch (color) {
    case 1:
        DAT_1467230d0 = flag != 0 ? f0 : f1;

    case 0:
        if (DAT_1436dbc90 != 0) {
            FUN_1428340f0(DAT_142c66a54, DAT_142c5bf74, DAT_142c66a50);
            return;
        }
        FUN_142834180();
        return;
    case 2:
        FUN_1428340f0(DAT_1436dbc48, DAT_1436dbc60, DAT_1436dbc78);
        return;
    case 4:
        {
            float sub = DAT_142c5442c;
            float blue = DAT_1436dbc78;
            float green = DAT_1436dbc60;
            float red = DAT_1436dbc48;
            FUN_1428340f0(red - sub, green - sub, blue - sub);
            return;
        }
    case 3:
        FUN_1428340f0(DAT_142c66a5c, DAT_142c66a4c, DAT_142c66a48);
        return;
    case 5:
        {
            float green = DAT_142c66a58;
            float red = DAT_142c48d60;
            float blue = 0.0f;
            FUN_1428340f0(red, green, blue);
            return;
        }
    default:
        FUN_142834180();
        return;
    }
}
}   // namespace f4m_1401fc580

// @f4 0x1401fc6e0
namespace f4m_1401fc6e0 {
extern void FUN_1401e82a0(bool flag);
void FUN_1401fc6e0()
{
    FUN_1401e82a0(true);
}
}   // namespace f4m_1401fc6e0

// @f4 0x1401fc6f0
namespace f4m_1401fc6f0 {
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

struct NiAVObject;

struct VatsEffectTarget
{
    volatile long refCount;
};

struct BSTSmartPointerVatsEffectTarget
{
    VatsEffectTarget* ptr;
};

void FUN_1401e8220(bool a, bool b);
void FUN_141b0f450(void* pool, int* state);
void* FUN_141b0efd0(void* pool, size_t size, uint32_t flags, bool aligned);
VatsEffectTarget* FUN_1401e7d70(VatsEffectTarget* target, NiAVObject* object);
void FUN_1401e83e0(const BSTSmartPointerVatsEffectTarget& target);
void FUN_1401e7e60(VatsEffectTarget* target);
void FUN_141b0f2e0(void* pool, void* block, bool aligned);

namespace {

// src: PC_PDB_2019 0x1401fc6f0
void SetHightlightedItem(NiAVObject* apObject)
{
    FUN_1401e8220(false, true);

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

    VatsEffectTarget* sptarget = static_cast<VatsEffectTarget*>(
        FUN_141b0efd0(DAT_1438cc980, 0xA8u, 0, false));

    if (sptarget)
        sptarget = FUN_1401e7d70(sptarget, apObject);

    BSTSmartPointerVatsEffectTarget smartTarget;
    smartTarget.ptr = sptarget;

    if (smartTarget.ptr)
        _InterlockedIncrement(&smartTarget.ptr->refCount);

    FUN_1401e83e0(smartTarget);

    sptarget = smartTarget.ptr;
    if (sptarget) {
        if (_InterlockedDecrement(&sptarget->refCount) == 0) {
            FUN_1401e7e60(sptarget);

            if (DAT_1438cce00 != 2)
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

            FUN_141b0f2e0(DAT_1438cc980, sptarget, false);
        }
    }
}

}
}   // namespace f4m_1401fc6f0

// @f4 0x1401fc7d0
namespace f4m_1401fc7d0 {
int FUN_1401ffdb0(__int64, __int64, int);

struct RequiredItem
{
    void* form;
    uint32_t count;
};

class RequiredItemArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    bool empty() const { return size == 0; }
    RequiredItem* begin() const { return empty() ? 0 : static_cast<RequiredItem*>(data); }
    RequiredItem* end() const { return empty() ? 0 : static_cast<RequiredItem*>(data) + size; }
};

struct ConstructibleObject
{
    uint8_t pad0[0x50];
    RequiredItemArray* pRequiredItemA;
};

struct ItemCheckContext
{
    bool* abRepair;
    void* arspWorkshopCont;
    bool* bhasAll;
    unsigned int* uiminimumBuildCount;
};

bool FUN_1401fc7d0(__int64 arRecipe, __int64 arspWorkshopCont, bool abRepair, unsigned int* aruiBuildCount)
{
    bool bhasAll = true;
    *aruiBuildCount = 0;
    unsigned int uiminimumBuildCount = (unsigned int)-1;
    if (*(void**)arspWorkshopCont != 0) {
        ItemCheckContext ctx = { &abRepair, (void*)arspWorkshopCont, &bhasAll, &uiminimumBuildCount };
        RequiredItemArray* items = (&((ConstructibleObject*)arRecipe)->pRequiredItemA)[0];
        if (items != 0) {
            for (RequiredItem& item : *items) {
                if (FUN_1401ffdb0((__int64)&ctx, (__int64)item.form, (int)item.count) == 0) {
                    break;
                }
            }
        }
    }
    if (bhasAll && uiminimumBuildCount < 0xffffffffu) {
        *aruiBuildCount = uiminimumBuildCount;
    }
    return bhasAll;
}
}   // namespace f4m_1401fc7d0

// @f4 0x1401fc8a0
namespace f4m_1401fc8a0 {
// For a reference: applies the given object (FUN_14040c060) and angle (FUN_14040bf90), then adds the reference's
// handle to one of two global handle lists depending on the flag. Real name unknown.

struct ObjectRefHandle
{
    uint32_t handle;
};

struct HandleList;
extern HandleList DAT_1458df740;
extern HandleList DAT_1458df758;
void FUN_14021f080(HandleList* list, const ObjectRefHandle& handle);

struct TESObjectREFR;
void FUN_14040c060(TESObjectREFR* ref, void* object);
void FUN_14040bf90(TESObjectREFR* ref, float angle);
const ObjectRefHandle& FUN_140411410(TESObjectREFR* ref, ObjectRefHandle* handle);   // CreateRefHandle

void FUN_1401fc8a0(TESObjectREFR* ref, void* object, float angle, bool useSecondList)
{
    if (ref) {
        FUN_14040c060(ref, object);
        FUN_14040bf90(ref, angle);
        ObjectRefHandle handle;
        const ObjectRefHandle& h = FUN_140411410(ref, &handle);
        if (useSecondList)
            FUN_14021f080(&DAT_1458df758, h);
        else
            FUN_14021f080(&DAT_1458df740, h);
    }
}
}   // namespace f4m_1401fc8a0

// @f4 0x1401fcdd0
namespace f4m_1401fcdd0 {
class Part_1401fcdd0
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void Apply(const void* what, void* value);   // 0x30
};

struct Object_1401fcdd0;

Part_1401fcdd0* FUN_141d7f810(Object_1401fcdd0* object);
bool FUN_141d810c0(Object_1401fcdd0* object, void* key);
extern char DAT_143828620;

struct Functor_1401fcdd0
{
    void* key;              // 0x00
    void* value;            // 0x08

    int FUN_1401fcdd0(Object_1401fcdd0* object);
};

int Functor_1401fcdd0::FUN_1401fcdd0(Object_1401fcdd0* object)
{
    uint8_t applied = 0;
    if (object)
    {
        Part_1401fcdd0* part = FUN_141d7f810(object);
        if (part && FUN_141d810c0(object, key))
        {
            part->Apply(&DAT_143828620, value);
            applied = 1;
        }
    }
    return applied != 0;
}
}   // namespace f4m_1401fcdd0
