// src/f4staging/f4blk_1403c0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x1403c92a0
namespace f4m_1403c92a0 {
// src: reasoned name (unknown) - element activation dispatch

struct Obj;

struct VTable
{
    void* slots[0xB1];                      // +0x000 .. +0x587
    void (*fn588)(Obj* self, bool flag);    // +0x588
};

struct Obj
{
    VTable* vtbl;                 // +0x000
    uint8_t pad1[0x1A - 8];
    uint8_t type;                 // +0x01A
    uint8_t pad2[0xE0 - 0x1B];
    Obj*    other;                // +0x0E0
    uint8_t pad3[0x478 - 0x0E8];
    int32_t field478;             // +0x478
};

void FUN_140480260(Obj* a1, uint32_t a2);
bool FUN_14040ec60(Obj* self);
bool FUN_1403f5e90(Obj* self);
bool FUN_140d74d60(Obj* self, int32_t which, bool flag);
void FUN_140d79250(Obj* self, int32_t idx);

void FUN_1403c92a0(int32_t* a1, Obj* a2)
{
    int32_t kind = a2->other->type;

    if (kind == 0x1F || kind == 0x2A)
    {
        a2->vtbl->fn588(a2, FUN_14040ec60(a2) == 0);
        return;
    }
    if (kind != 0x2D)
    {
        FUN_140480260(a2, kind);
        return;
    }

    Obj* target = (a2->type == 0x41) ? a2 : 0;
    if (target->field478 != 0)
    {
        if (!FUN_140d74d60(target, *a1, true))
            return;
    }
    if (FUN_1403f5e90(target))
        return;

    FUN_140d79250(target, -1);
    target->vtbl->fn588(target, FUN_14040ec60(target) == 0);
}
}   // namespace f4m_1403c92a0

// @f4 0x1403c93b0
namespace f4m_1403c93b0 {
class Object_1403c93b0
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void Slot61();
    virtual void Slot62();
    virtual void Slot63();
    virtual void Slot64();
    virtual void Slot65();
    virtual void Slot66();
    virtual void Slot67();
    virtual void Slot68();
    virtual void Slot69();
    virtual void Slot70();
    virtual void Slot71();
    virtual void Slot72();
    virtual void Slot73();
    virtual void Slot74();
    virtual void Slot75();
    virtual void Slot76();
    virtual void Slot77();
    virtual void Slot78();
    virtual void Slot79();
    virtual void Slot80();
    virtual void Slot81();
    virtual void Slot82();
    virtual void Slot83();
    virtual void Slot84();
    virtual void Slot85();
    virtual void Slot86();
    virtual void Slot87();
    virtual void Slot88();
    virtual void Slot89();
    virtual void Slot90();
    virtual void Slot91();
    virtual void Slot92();
    virtual void Slot93();
    virtual void Slot94();
    virtual void Slot95();
    virtual void Slot96();
    virtual void Slot97();
    virtual void Slot98();
    virtual void Slot99();
    virtual void Slot100();
    virtual void Slot101();
    virtual void Slot102();
    virtual void Slot103();
    virtual void Slot104();
    virtual void Slot105();
    virtual void Slot106();
    virtual void Slot107();
    virtual void Slot108();
    virtual void Slot109();
    virtual void Slot110();
    virtual void Slot111();
    virtual void Slot112();
    virtual void Slot113();
    virtual void Slot114();
    virtual void Slot115();
    virtual void Slot116();
    virtual void Slot117();
    virtual void Slot118();
    virtual void Slot119();
    virtual void Slot120();
    virtual void Slot121();
    virtual void Slot122();
    virtual void Slot123();
    virtual void Slot124();
    virtual void Slot125();
    virtual void Slot126();
    virtual void Slot127();
    virtual void Slot128();
    virtual void Slot129();
    virtual void Slot130();
    virtual void Slot131();
    virtual void Slot132();
    virtual void Slot133();
    virtual void Slot134();
    virtual void Slot135();
    virtual void Slot136();
    virtual void Slot137();
    virtual void Slot138();
    virtual void Slot139();
    virtual void Slot140();
    virtual void Slot141();
    virtual void Slot142();
    virtual void Slot143();
    virtual void Slot144();
    virtual void Slot145();
    virtual void Slot146();
    virtual void Slot147();
    virtual void Slot148();
    virtual void Slot149();
    virtual void Slot150();
    virtual void Slot151();
    virtual void Slot152();
    virtual void Slot153();
    virtual void Slot154();
    virtual void Slot155();
    virtual void Slot156();
    virtual void Slot157();
    virtual void Slot158();
    virtual void Slot159();
    virtual void Slot160();
    virtual void Slot161();
    virtual void Slot162();
    virtual void Slot163();
    virtual void Slot164();
    virtual void Slot165();
    virtual void Slot166();
    virtual void Slot167();
    virtual void Slot168();
    virtual void Slot169();
    virtual void Slot170();
    virtual void Slot171();
    virtual void Slot172();
    virtual void Slot173();
    virtual void Slot174();
    virtual void Slot175();
    virtual void Slot176();
    virtual void Slot177();
    virtual void Slot178();
    virtual void Slot179();
    virtual void Slot180();
    virtual void Slot181();
    virtual void Slot182();
    virtual void Slot183();
    virtual void Slot184();
    virtual void Slot185();
    virtual void Slot186();
    virtual void Slot187();
    virtual void Notify();                  // 0x5e0 (index 188)
    virtual void Slot189();
    virtual void Slot190();
    virtual void Detach(uint32_t flags);     // 0x5f8 (index 191)
};

struct World_1403c93b0
{
    char pad00[0x360];
    uint32_t flags;
};

bool FUN_140cdcf60(World_1403c93b0* world, Object_1403c93b0* object, uint32_t mode);
void FUN_140cdc9d0(World_1403c93b0* world, Object_1403c93b0* object, uint32_t mode);
bool FUN_1403ee090(Object_1403c93b0* object, void* arg, uint32_t mode);
void* FUN_140411410(Object_1403c93b0* object, void* out);
void FUN_140d241c0(void* value);

extern World_1403c93b0* DAT_145a73360;
extern Object_1403c93b0* DAT_1459d6fd0;

void FUN_1403c93b0(Object_1403c93b0* object, void* arg)
{
    object->Notify();
    FUN_140cdc9d0(DAT_145a73360, object, 0);
    bool handled = false;
    if (bool(DAT_145a73360->flags >> 1 & 1))
    {
        if (FUN_140cdcf60(DAT_145a73360, object, 8))
            handled = FUN_1403ee090(object, arg, 0);
    }
    if (!handled && object != DAT_1459d6fd0)
    {
        object->Detach(0);
        char buffer[8];
        FUN_140d241c0(FUN_140411410(object, buffer));
    }
}
}   // namespace f4m_1403c93b0

// @f4 0x1403c9460
namespace f4m_1403c9460 {
extern "C" void* FUN_1403dd760(void* self);

struct FUN_1403c9460_Struct {
    void* unk00;
};

struct FUN_1403c9460_Ref {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    volatile long refCount;
};

extern "C" int FUN_1403c9460(FUN_1403c9460_Struct* self, void* value)
{
    void* result = FUN_1403dd760(self->unk00);
    if (result != nullptr) {
        *reinterpret_cast<void**>(result) = value;
        if (value != nullptr) {
            _InterlockedIncrement(&reinterpret_cast<FUN_1403c9460_Ref*>(value)->refCount);
        }
    }
    return 1;
}
}   // namespace f4m_1403c9460

// @f4 0x1403c94b0
namespace f4m_1403c94b0 {
struct RefObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t tag;
    uint8_t unk1B;
    uint32_t unk1C;
    uint32_t unk20;
    uint32_t unk24;
    volatile long refCount;
    uint8_t unk2C[0x2D4];
    void* linked;
};

struct Settings
{
    uint8_t unk000[0x360];
    uint32_t flags;
};

struct GameConfig
{
    uint8_t unk000[0x100D];
    uint8_t allowAttach;
};

struct Owner
{
    void* item;
};

struct RefPtr
{
    RefObject* object;
};

extern Settings* DAT_145a73360;
extern GameConfig* DAT_1458cf080;

bool FUN_1403f4da0(RefObject* object);
RefObject* FUN_140153690(RefObject* object, int32_t index);
bool FUN_140131f50(RefObject* object);
RefPtr* FUN_1403dd760(void* item);
void FUN_140d9a9f0(RefObject* object, bool enable);

int32_t FUN_1403c94b0(Owner* owner, RefObject** slot, uint8_t* out)
{
    int32_t value = (*slot != 0 && !FUN_1403f4da0(*slot)
        && (FUN_140153690(*slot, -1) == 0
            || FUN_140131f50(FUN_140153690(*slot, -1)))) ? 1 : 0;
    *out = (uint8_t)value;
    if (*out)
    {
        RefObject* found = *slot;
        RefObject* form = found->tag == 0x41 ? found : 0;
        bool blocked = (DAT_145a73360->flags >> 1) & 1;
        if (form != 0 && form->linked != 0
            && !blocked
            && DAT_1458cf080->allowAttach == 0)
        {
            FUN_140d9a9f0(form, true);
            *out = FUN_1403f4da0(form) ? 0 : 1;
        }
        if (*out)
        {
            RefPtr* target = FUN_1403dd760(owner->item);
            if (target != 0)
            {
                target->object = *slot;
                RefObject* object = *slot;
                if (object != 0)
                    _InterlockedIncrement(&object->refCount);
                target->object = object;
            }
        }
    }
    return 1;
}
}   // namespace f4m_1403c94b0

// @f4 0x1403c95c0
namespace f4m_1403c95c0 {
// addr: 0x1403c95c0
// src: reasoned from disassembly
extern "C" void FUN_141cd6220(void* mgr);
struct ParticleEvent_1403c95c0 { float f; unsigned long long a; unsigned long long b; unsigned int c; };
struct Saved_1403c95c0 { unsigned int old; };
extern void* DAT_14609a030;
extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_1403c95c0() {
    Saved_1403c95c0 s; s.old = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x3e;
    if (DAT_14609a030) {
        FUN_141cd6220(DAT_14609a030);
        ParticleEvent_1403c95c0 ev;
        ev.a = 0; ev.b = 0; ev.c = 0; ev.f = 0.0f;
        (*(void(***)(void*, void*))DAT_14609a030)[0x210/8](DAT_14609a030, &ev);
    }
    DAT_146a8c9c0 = s.old;
}
}   // namespace f4m_1403c95c0

// @f4 0x1403c9660
namespace f4m_1403c9660 {
extern "C" void FUN_141cbcdc0(void* a, void* b);
extern "C" void FUN_1427af460(void* a, void* b);
extern "C" void* DAT_1458d0aa8;

struct RefCounted_1403c9660 {
    void** vtable;
    long refCount;
};

extern "C" int FUN_1403c9660(void** self, RefCounted_1403c9660** other)
{
    RefCounted_1403c9660* obj = *other;
    if (obj != nullptr) {
        FUN_141cbcdc0(*self, obj);
        FUN_1427af460(DAT_1458d0aa8, *other);
    }
    RefCounted_1403c9660* p = *other;
    if (p != nullptr) {
        if (_InterlockedDecrement(&p->refCount) == 0) {
            void** vt = p->vtable;
            reinterpret_cast<void(*)(RefCounted_1403c9660*)>(vt[1])(p);
        }
    }
    return 1;
}
}   // namespace f4m_1403c9660

// @f4 0x1403c96c0
namespace f4m_1403c96c0 {
extern "C" void FUN_141cbce60(void* a, void* b);
extern "C" void FUN_1427af590(void* a, void* b);
extern "C" void* DAT_1458d0aa8;

struct RefCounted_1403c9660 {
    void** vtable;
    long refCount;
};

extern "C" int FUN_1403c96c0(void** self, RefCounted_1403c9660** other)
{
    RefCounted_1403c9660* obj = *other;
    if (obj != nullptr) {
        FUN_141cbce60(*self, obj);
        FUN_1427af590(DAT_1458d0aa8, *other);
    }
    RefCounted_1403c9660* p = *other;
    if (p != nullptr) {
        if (_InterlockedDecrement(&p->refCount) == 0) {
            void** vt = p->vtable;
            reinterpret_cast<void(*)(RefCounted_1403c9660*)>(vt[1])(p);
        }
    }
    return 1;
}
}   // namespace f4m_1403c96c0

// @f4 0x1403c9a60
namespace f4m_1403c9a60 {
extern unsigned char DAT_143828470[];
void FUN_141d7fb80(void*, void*, void*);

int FUN_1403c9a60(void* apArg1, void* apArg2)
{
    FUN_141d7fb80(apArg2, DAT_143828470, DAT_143828470);
    return 0;
}
}   // namespace f4m_1403c9a60

// @f4 0x1403c9a90
namespace f4m_1403c9a90 {
extern unsigned char DAT_143828470[];
void FUN_141d7fb80(void*, void*, void*);

int FUN_1403c9a90(void* apArg1)
{
    FUN_141d7fb80(apArg1, DAT_143828470, DAT_143828470);
    return 0;
}
}   // namespace f4m_1403c9a90

// @f4 0x1403c9c90
namespace f4m_1403c9c90 {
extern "C" void FUN_1403ac500(void* self, void* a, bool flag);

struct Cls_1403c9c90 {
    uint8_t unk00[0x110];
    void* ptr110;
};

extern "C" int FUN_1403c9c90(void* self, Cls_1403c9c90* obj)
{
    void* p = obj->ptr110;
    if (p != nullptr) {
        void** vt = *reinterpret_cast<void***>(p);
        typedef void* (__fastcall *Fn)(void*);
        void* r = reinterpret_cast<Fn>(vt[0x5b0 / 8])(p);
        if (r != nullptr) {
            return 1;
        }
    }
    FUN_1403ac500(obj, *reinterpret_cast<void**>(self), true);
    return 1;
}
}   // namespace f4m_1403c9c90

// @f4 0x1403c9cf0
namespace f4m_1403c9cf0 {
// addr: 0x1403c9cf0
// src: reasoned

struct NiRTTI_1403c9cf0;
struct NiObjectNET_1403c9cf0;
struct RunAnimationsParams_1403c9cf0;

struct BSPointerHandle_1403c9cf0 {
    uint32_t handle;
    BSPointerHandle_1403c9cf0() : handle(0) {}
    BSPointerHandle_1403c9cf0(const BSPointerHandle_1403c9cf0& other) : handle(other.handle) {}
};

extern NiRTTI_1403c9cf0 DAT_1458d4be0;
extern "C" void* FUN_141b97e00(const NiObjectNET_1403c9cf0* self, const NiRTTI_1403c9cf0* rtti);
extern "C" int32_t FUN_1403c7e30(BSPointerHandle_1403c9cf0 refHandle, const RunAnimationsParams_1403c9cf0& params);

struct NiTimeController_1403c9cf0 {
    uint8_t unk00[0x90];
    struct NiAVObject_1403c9cf0* targetObject;
};

struct NiObjectNET_1403c9cf0 {
    uint8_t unk00[0x10];
};

struct CollisionObject_1403c9cf0 {
    uint8_t unk00[0x20];
    uint16_t flags;

    bool HasFlagBit13() const {
        return ((uint8_t)(flags >> 13) & 1) != 0;
    }
};

struct NiAVObjectVtable_1403c9cf0 {
    uint8_t pad[0x460];
    NiObjectNET_1403c9cf0* (*getControllerTarget)(NiAVObject_1403c9cf0*);
};

struct NiAVObject_1403c9cf0 {
    NiAVObjectVtable_1403c9cf0* vtable;
    uint8_t unk08[0xe8];
    CollisionObject_1403c9cf0* collisionObject;
};

struct RefHandleData_1403c9cf0 {
    BSPointerHandle_1403c9cf0 handle;
    int32_t queuedResult;
};

struct AttachedRefData_1403c9cf0 {
    RefHandleData_1403c9cf0* refData;
    NiAVObject_1403c9cf0* object;
};

struct RunAnimVisitor_1403c9cf0 {
    const RunAnimationsParams_1403c9cf0* params;

    int32_t FUN_1403c9cf0(AttachedRefData_1403c9cf0* data, uint8_t* outFlag) const;
};

int32_t RunAnimVisitor_1403c9cf0::FUN_1403c9cf0(AttachedRefData_1403c9cf0* data, uint8_t* outFlag) const {
    *outFlag = 1;
    NiAVObject_1403c9cf0* obj = data->object;
    bool useController = false;
    if (obj->collisionObject) {
        useController = obj->collisionObject->HasFlagBit13();
    }
    if (useController) {
        NiObjectNET_1403c9cf0* target = obj->vtable->getControllerTarget(obj);
        NiTimeController_1403c9cf0* controller = static_cast<NiTimeController_1403c9cf0*>(FUN_141b97e00(target, &DAT_1458d4be0));
        if (controller) {
            data->object = controller->targetObject;
            *outFlag = 0;
            return 1;
        }
    } else {
        data->refData->queuedResult = FUN_1403c7e30(data->refData->handle, *params);
    }
    return 1;
}
}   // namespace f4m_1403c9cf0

// @f4 0x1403c9db0
namespace f4m_1403c9db0 {
// Flickering-light filter of TESObjectCELL::RunAnimations.  // src: PC_PDB_2019 0x1403c9db0

struct NiPoint3_1403c9db0 {
    float x;
    float y;
    float z;
};

class NiPoint3A_1403c9db0 {
public:
    NiPoint3A_1403c9db0() {}
    NiPoint3A_1403c9db0(const NiPoint3_1403c9db0& pt) { x = pt.x; y = pt.y; z = pt.z; }

    NiPoint3A_1403c9db0 operator-(const NiPoint3A_1403c9db0& pt) const
    {
        NiPoint3A_1403c9db0 r;
        _mm_store_ps(&r.x, _mm_sub_ps(_mm_load_ps(&x), _mm_load_ps(&pt.x)));
        return r;
    }

    float SqrLength() const { return y * y + x * x + z * z; }

    union {
        __m128 m_quad;
        struct {
            float x;
            float y;
            float z;
            float w;
        };
    };
};

class BSHandleRefObject_1403c9db0 {
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            ((void(__fastcall*)(BSHandleRefObject_1403c9db0*))m_vtable[1])(this);
    }

    void** m_vtable;
    volatile long m_uiRefCount;
};

class TESObjectREFR_1403c9db0 {
public:
    char pad00[0x20];
    BSHandleRefObject_1403c9db0 handleRef;
    char pad30[0xd0 - 0x30];
    NiPoint3A_1403c9db0 location;
};

struct BSPointerHandle_1403c9db0 {
    unsigned int iBits;
};

struct RunAnimationsParams_1403c9db0;

struct SmartPtr_14000ac90 {
    TESObjectREFR_1403c9db0* m_pObject;
};

class NiPointer_1403c9db0 {
public:
    NiPointer_1403c9db0() : m_pObject(nullptr) {}
    ~NiPointer_1403c9db0()
    {
        if (m_pObject)
            m_pObject->handleRef.DecRefCount();
    }
    operator TESObjectREFR_1403c9db0*() const { return m_pObject; }
    TESObjectREFR_1403c9db0* operator->() const { return m_pObject; }

    TESObjectREFR_1403c9db0* m_pObject;
};

extern "C" {
void FUN_14000ac90(const BSPointerHandle_1403c9db0* handle, SmartPtr_14000ac90* out);
void FUN_1403c8230(BSPointerHandle_1403c9db0* handle, const RunAnimationsParams_1403c9db0* params);
}

struct FlickerFunctor_1403c9db0 {
    const NiPoint3_1403c9db0& cameraPos;
    const float& maxDistanceSq;
    const RunAnimationsParams_1403c9db0& params;
};

int FUN_1403c9db0(const FlickerFunctor_1403c9db0* self,
    const BSPointerHandle_1403c9db0* arLight, bool* abRemove)
{
    SmartPtr_14000ac90 resolved;
    resolved.m_pObject = nullptr;
    FUN_14000ac90(arLight, &resolved);
    NiPointer_1403c9db0 spref;
    spref.m_pObject = resolved.m_pObject;
    bool missing = (spref.m_pObject == nullptr);
    TESObjectREFR_1403c9db0* object = spref.m_pObject;
    *abRemove = missing;

    if (!missing)
    {
        NiPoint3A_1403c9db0 delta = object->location - NiPoint3A_1403c9db0(self->cameraPos);
        if (!(delta.SqrLength() >= self->maxDistanceSq))
        {
            BSPointerHandle_1403c9db0 handle = *arLight;
            FUN_1403c8230(&handle, &self->params);
        }
    }

    return 1;
}
}   // namespace f4m_1403c9db0

// @f4 0x1403c9ea0
namespace f4m_1403c9ea0 {
struct ObjectFlagBits
{
    uint64_t lowFlags : 32;
    uint64_t middleFlags : 5;
    uint64_t hasUnitWeights : 1;
};

struct WeightedObject;

struct SceneObject
{
    virtual void Destroy();
    virtual void Delete();
    virtual const void* GetType() const;
    virtual void* AsGeometry();
    virtual void* AsNode();
    virtual void* AsSwitchNode();
    virtual WeightedObject* AsWeightedObject();

    ObjectFlagBits& Flags()
    {
        return *reinterpret_cast<ObjectFlagBits*>(reinterpret_cast<char*>(this) + 0x108);
    }
};

struct ObjectWeights
{
    float primary;
    float secondary;
    float animationWeight;
    float animationRate;
    float blendTime;
    float blendWeight;
};

struct WeightedObject : SceneObject
{
    ObjectWeights& Weights()
    {
        return *reinterpret_cast<ObjectWeights*>(reinterpret_cast<char*>(this) + 0x1a0);
    }
};

int FUN_1403c9ea0(void*, SceneObject* object)
{
    const unsigned enabledBit = 14;
    if (object && static_cast<uint8_t>((object->Flags().lowFlags >> enabledBit) & 1))
    {
        WeightedObject* weighted = object->AsWeightedObject();
        if (weighted)
        {
            weighted->Weights().blendWeight = 1.0f;
            weighted->Weights().secondary = 1.0f;
            weighted->Weights().primary = 1.0f;
            weighted->Flags().hasUnitWeights = 1;
        }
    }
    return 1;
}
}   // namespace f4m_1403c9ea0

// @f4 0x1403c9f10
namespace f4m_1403c9f10 {
struct SceneNode;

struct SceneNodeBase {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual SceneNode* GetNodeObject();
};

struct SceneNode : SceneNodeBase {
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
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t flags108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    float    scaleA0;
    float    unk1A4_f;
    float    unk1A8;
    float    unk1AC;
    float    unk1B0;
    float    unk1B4_f;
};

int FUN_1403c9f10(SceneNode* node)
{
    if (node == 0)
        return 1;

    uint32_t flags = (uint32_t)(node->flags108 >> 14);
    if ((flags & 1) == 0)
        return 1;

    SceneNode* target = node->GetNodeObject();
    if (target == 0)
        return 1;

    uint64_t bit37 = 0x2000000000ULL;
    target->unk1B4_f = 1.0f;
    target->unk1A4_f = 1.0f;
    (&target->scaleA0)[0] = 1.0f;
    target->flags108 |= bit37;
    return 1;
}
}   // namespace f4m_1403c9f10

// @f4 0x1403c9fb0
namespace f4m_1403c9fb0 {
// src: PC_PDB_2019 0x1403c9fb0

extern "C" bool FUN_14040ee40(void* apRef);
extern "C" void* FUN_140093a10(void* apList);
extern const void* DAT_1459d6ef8;

typedef void* (__fastcall* PFN_460)(void*);
typedef void (__fastcall* PFN_168)(void*, unsigned char);

void ProcessReference(void* aThis, void* apRef)
{
    int kind = ((int*)((void**)aThis)[0])[0];
    if (kind != 0)
    {
        if (kind != 4)
            return;
        void* base = ((void**)apRef)[0xe0 / 8];
        if (((unsigned char*)base)[0x1a] == 0x22)
            return;
        if (FUN_14040ee40(apRef))
            return;
        if (FUN_140093a10(((void**)apRef)[0x100 / 8]))
            return;
        if (base == DAT_1459d6ef8)
            return;
        void** vt = *(void***)apRef;
        void* obj = ((PFN_460)vt[0x460 / 8])(apRef);
        void** ovt = *(void***)obj;
        ((PFN_168)ovt[0x168 / 8])(obj, *(unsigned char*)((void**)aThis)[1]);
        return;
    }
    void* match = ((unsigned char*)apRef)[0x1a] == 0x41 ? apRef : 0;
    if (!match)
        return;
    void** vt = *(void***)apRef;
    void* obj = ((PFN_460)vt[0x460 / 8])(apRef);
    void** ovt = *(void***)obj;
    ((PFN_168)ovt[0x168 / 8])(obj, *(unsigned char*)((void**)aThis)[1]);
}
}   // namespace f4m_1403c9fb0
