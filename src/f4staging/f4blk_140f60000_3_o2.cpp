// src/f4staging/f4blk_140f60000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Actor.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <xmmintrin.h>

// @f4 0x140f630c0
namespace f4m_140f630c0 {
extern unsigned char DAT_1458d51f8[];

class Object
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088(int count, uint32_t* values);
    virtual void unknown090();
    virtual void unknown098(void* source, uint32_t* values);
};

struct Container
{
    uint8_t unknown000[0x48];
    Object object;
};

void FUN_140f630c0(uint32_t* target, Container* container)
{
    container->object.unknown098(DAT_1458d51f8, target);
    container->object.unknown088(2, target + 1);
}
}   // namespace f4m_140f630c0

// @f4 0x140f63110
namespace f4m_140f63110 {
struct BGSEquipIndex
{
    uint32_t uiIndex;
};

struct TESObjectWEAP;

struct BGSObjectInstanceT
{
    uint8_t pad0[8];
    void* object;
};

struct CountedObject_140f63110
{
    virtual void Release(int flags) = 0;
    long refCount;
};

struct ParseContext_140f63110
{
    void* unk00;
    CountedObject_140f63110* object;
};

void FUN_140dffd00(Actor const& actor, BGSObjectInstanceT* weapon, BGSEquipIndex equipIndex);
float FUN_14065fa90(Actor const& actor, BGSObjectInstanceT* weapon, BGSEquipIndex equipIndex);

// src: PC_PDB_2019 0x140f63110
void FUN_140f63110(BGSEquipIndex aEquipIndex, Actor const& arActorC, float& arfVal)
{
    BGSObjectInstanceT weapon;
    FUN_140dffd00(arActorC, &weapon, aEquipIndex);
    float value = FUN_14065fa90(arActorC, &weapon, aEquipIndex);
    CountedObject_140f63110* counted = (CountedObject_140f63110 *)(weapon.object);
    arfVal = value;
    if (counted != 0 && _InterlockedDecrement(&counted->refCount) == 0)
        counted->Release(1);
}
}   // namespace f4m_140f63110

// @f4 0x140f63180
namespace f4m_140f63180 {
class Actor;

struct Counted_140f63180
{
    virtual void* Delete(uint32_t flags);
    volatile long refCount;                 // 0x08
};

struct WeaponInstance_140f63180
{
    void* object;                           // 0x00
    Counted_140f63180* extra;               // 0x08

    ~WeaponInstance_140f63180() throw()
    {
        Counted_140f63180* counted = extra;
        if (counted && _InterlockedDecrement(&counted->refCount) == 0)
            counted->Delete(1);
    }
};

struct EquipIndex_140f63180
{
    uint32_t index;
};

WeaponInstance_140f63180* FUN_140dffd00(const Actor* actor, WeaponInstance_140f63180* result, EquipIndex_140f63180 slot) throw();
float FUN_14065fa90(const Actor* actor, const WeaponInstance_140f63180* weapon, EquipIndex_140f63180 slot) throw();

class Channel_140f63180
{
public:
    void FUN_140f63180(const void* animationName, bool flag, const Actor& actor, float& speed);
};

void Channel_140f63180::FUN_140f63180(const void* animationName, bool flag, const Actor& actor, float& speed)
{
    EquipIndex_140f63180 slot = { 0 };
    WeaponInstance_140f63180 weapon;
    FUN_140dffd00(&actor, &weapon, slot);
    speed = FUN_14065fa90(&actor, &weapon, slot);
}
}   // namespace f4m_140f63180

// @f4 0x140f63240
namespace f4m_140f63240 {
struct Arg3;
struct Arg4;

struct Arg3
{
	char pad00[0x134];
	unsigned int u134;
};

struct Arg4
{
	unsigned int u0;
};



Arg4* FUN_140f63240(void*, void*, void*, Arg3* apArg3, Arg4* apArg4)
{
	apArg4->u0 = (apArg3->u134 >> 4) & 1;
	return apArg4;
}
}   // namespace f4m_140f63240

// @f4 0x140f63260
namespace f4m_140f63260 {
float FUN_140fe3da0(uint64_t, uint64_t);

extern uint64_t DAT_1458e2a30;
extern float DAT_145b5b6d0;

uint64_t FUN_140f63260(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5)
{
    const uint64_t value41 = DAT_1458e2a30;
    const float value191 = DAT_145b5b6d0;
    const float callResult271 = FUN_140fe3da0(value41, arg4);
    *reinterpret_cast<float*>(arg5) = (callResult271 * value191);
    return arg5;
}
}   // namespace f4m_140f63260

// @f4 0x140f632a0
namespace f4m_140f632a0 {
extern "C" {
float FUN_140e14c70(void* subject);
void* FUN_14006b1f0();
}

// Global service block; its context is passed to the subject's helper.
struct GlobalsBlock {
    unsigned char prefix[0x270];
    void* context;
};

// Polymorphic helper embedded in the subject.  Its scaling member produces the
// value that is divided by the subject's factor.
struct SubjectHelper {
    virtual void prepare() {}
    virtual float scale(void* context) { return 0.0f; }
};

struct Subject {
    unsigned char prefix[0x58];
    SubjectHelper helper;
};

void FUN_140f632a0(int category, int kind, int flags, Subject* subject, float* result)
{
    float factor = FUN_140e14c70(subject);
    float output = 0.0f;
    if (factor > 0.0f) {
        GlobalsBlock* globals = static_cast<GlobalsBlock*>(FUN_14006b1f0());
        float value = subject->helper.scale(globals->context);
        output = value / factor;
    }
    *result = output;
}
}   // namespace f4m_140f632a0

// @f4 0x140f63310
namespace f4m_140f63310 {
// The interface at 0x48 of the target (virtual 0x98).
class FUN_140f63310_Interface
{
public:
    virtual void Unk00(); virtual void Unk01(); virtual void Unk02(); virtual void Unk03();
    virtual void Unk04(); virtual void Unk05(); virtual void Unk06(); virtual void Unk07();
    virtual void Unk08(); virtual void Unk09(); virtual void Unk0A(); virtual void Unk0B();
    virtual void Unk0C(); virtual void Unk0D(); virtual void Unk0E(); virtual void Unk0F();
    virtual void Unk10(); virtual void Unk11(); virtual void Unk12();
    virtual void* Handle(void* a, void* b); // 0x98
};

struct FUN_140f63310_Target
{
    uint8_t                 unk00[0x48];
    FUN_140f63310_Interface handler; // 0x48
};

// Reasoned: a forwarding callback (the first and third arguments are not used).
void* FUN_140f63310(void*, void* a, void*, FUN_140f63310_Target* target, void* b)
{
    return target->handler.Handle(a, b);
}
}   // namespace f4m_140f63310

// @f4 0x140f63330
namespace f4m_140f63330 {
struct Slot48
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0(void*, void*);
};

struct Object
{
    uint8_t unknown000[0x48];
    Slot48 unknown048;
};

void FUN_140f63330(void* first, void* second, void* third, Object* object, void* fourth)
{
    object->unknown048.unknown0a0(second, fourth);
}
}   // namespace f4m_140f63330

// @f4 0x140f63350
namespace f4m_140f63350 {
uint64_t FUN_140d73a00(uint64_t);

uint64_t FUN_140f63350(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5)
{
    const uint64_t callResult1 = FUN_140d73a00(arg4);
    if (!(callResult1 == 0)) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(callResult1 + 0x300);
        *reinterpret_cast<uint8_t*>(arg5) = (static_cast<uint8_t>((value2 >> 8)) & 1);
        return arg5;
    }
    *reinterpret_cast<uint8_t*>(arg5) = 0;
    return arg5;
}
}   // namespace f4m_140f63350

// @f4 0x140f63390
namespace f4m_140f63390 {
uint64_t FUN_140d73a00(uint64_t);

uint64_t FUN_140f63390(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5)
{
    const uint64_t callResult1 = FUN_140d73a00(arg4);
    if (!(callResult1 == 0)) {
        const uint8_t value2 = *reinterpret_cast<const uint8_t*>(callResult1 + 0x303);
        *reinterpret_cast<uint8_t*>(arg5) = (static_cast<uint8_t>(static_cast<uint32_t>(value2)) & 1);
        return arg5;
    }
    *reinterpret_cast<uint8_t*>(arg5) = 0;
    return arg5;
}
}   // namespace f4m_140f63390

// @f4 0x140f633d0
namespace f4m_140f633d0 {
extern __declspec(align(16)) float DAT_146543e20[4];
extern float DAT_142c48d60;

void* FUN_140d73a00(void* object);

struct Transform_140f633d0
{
    uint8_t unk000[0x280];
    __declspec(align(16)) float components[4];
};

void FUN_140f633d0(void* unused1, void* unused2, void* unused3, void* object, float* result)
{
    Transform_140f633d0* transform = (Transform_140f633d0*)FUN_140d73a00(object);
    if (transform)
    {
        __m128 scaled = _mm_mul_ps(*(__m128*)transform->components, *(__m128*)DAT_146543e20);
        __m128 sumYX = _mm_add_ps(_mm_shuffle_ps(scaled, scaled, 0x55), _mm_shuffle_ps(scaled, scaled, 0));
        __m128 total = _mm_add_ps(sumYX, _mm_shuffle_ps(scaled, scaled, 0xaa));
        _mm_store_ss(result, total);
    }
    else
    {
        *result = DAT_142c48d60;
    }
}
}   // namespace f4m_140f633d0

// @f4 0x140f63620
namespace f4m_140f63620 {
extern const float DAT_142c48d60;

float FUN_140f63440(float current, float target, float* p0, float* p1, float a, float b, float c) throw();

struct Obj_140f63620
{
    virtual void v0();
    virtual float Compute(void* arg);
    float value;        // 0x08
    float f0c;
    float f10;
    float f14;
    float f18;
    float f1c;

    void FUN_140f63620(void* unused1, void* unused2, void* arg, float* out);
};

void Obj_140f63620::FUN_140f63620(void* unused1, void* unused2, void* arg, float* out)
{
    float target = Compute(arg);
    float result = FUN_140f63440(value, target, &f0c, &f10, f14, f18, f1c);
    *out = result;
    float a = result < 0.0f ? -result : result;
    if (!(a >= DAT_142c48d60))
        *out = 0.0f;
    value = *out;
}
}   // namespace f4m_140f63620

// @f4 0x140f636a0
namespace f4m_140f636a0 {
struct Object
{
    virtual void unknown000();
    virtual float unknown008();
    float value008;
    uint32_t unknown00c;
    uint32_t unknown010;
};

void FUN_140f636a0(Object* object)
{
    float value = object->unknown008();
    object->unknown00c = 0;
    object->unknown010 = 0;
    object->value008 = value;
}
}   // namespace f4m_140f636a0

// @f4 0x140f636d0
namespace f4m_140f636d0 {
extern unsigned char DAT_142d4bba0[];
extern unsigned char DAT_142d4bbb8[];
extern float DAT_14379b5c8;
extern float DAT_14379b5e0;
extern float DAT_14379b5f8;

uint64_t FUN_140f636d0(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d4bba0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = 0;
    const float value4 = DAT_14379b5c8;
    *reinterpret_cast<float*>(arg1 + 0x14) = value4;
    const float value6 = DAT_14379b5e0;
    *reinterpret_cast<float*>(arg1 + 0x18) = value6;
    const float value8 = DAT_14379b5f8;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d4bbb8);
    *reinterpret_cast<uint32_t*>(arg1 + 0x20) = 0x3f800000;
    *reinterpret_cast<float*>(arg1 + 0x1c) = value8;
    return arg1;
}
}   // namespace f4m_140f636d0

// @f4 0x140f63730
namespace f4m_140f63730 {
// Object whose vtable is installed here (src: RTTI ActorMovementDeltaSmoothedChannel<Actor,float>).
struct ActorMovementDeltaSmoothedChannel_Actor_float {
    const void* const* vtable;
};

// vtable of ActorMovementDeltaSmoothedChannel<Actor,float> (src: RTTI .?AV?$ActorMovementDeltaSmoothedChannel@VActor@@M@@)
extern const void* const DAT_142d4bba0[];

// src: RTTI (constructor of ActorMovementDeltaSmoothedChannel<Actor,float> with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructActorMovementDeltaSmoothedChannel_Actor_float_140f63730(ActorMovementDeltaSmoothedChannel_Actor_float* object)
{
    object->vtable = DAT_142d4bba0;
}
}   // namespace f4m_140f63730

// @f4 0x140f63750
namespace f4m_140f63750 {
float FUN_1403f8540(uint64_t);

float FUN_140f63750(uint64_t arg1, uint64_t arg2)
{
    const float callResult121 = FUN_1403f8540(arg2);
    const float value171 = 1.1920929e-07f;
    *reinterpret_cast<float*>(arg1 + 0x20) = callResult121;
    if (!(callResult121 >= value171)) {
        *reinterpret_cast<uint32_t*>(arg1 + 0x20) = 0x3f800000;
    }
    return callResult121;
}
}   // namespace f4m_140f63750

// @f4 0x140f63790
namespace f4m_140f63790 {
struct ScaledResultOwner {
    uint8_t unk00[0x20];
    float scale;   // 20
};

class ScaledResultSource;
float FUN_140db8820(ScaledResultSource* source);   // the value scaled

// src: the function's name is not known. Returns FUN_140db8820(second argument) times the owner's +0x20 scale.
float FUN_140f63790(ScaledResultOwner* owner, ScaledResultSource* source)
{
    return FUN_140db8820(source) * owner->scale;
}
}   // namespace f4m_140f63790

// @f4 0x140f637c0
namespace f4m_140f637c0 {
// Smoothing parameters (the float values of three game settings).
extern float DAT_14379b610;
extern float DAT_14379b628;
extern float DAT_14379b640;

// vtable of PlayerFirstSpeedSmoothedChannel<Actor, float>
extern const void* DAT_142d4bbd0[];

// src: RTTI (??_7?$PlayerFirstSpeedSmoothedChannel@VActor@@M@@6B@ stored by this constructor)
struct PlayerFirstSpeedSmoothedChannel
{
    const void* const* vtable;  // 00
    uint64_t current;           // 08
    float value;                // 10
    float smoothRate;           // 14
    float minDelta;             // 18
    float maxDelta;             // 1C
    float scale;                // 20

    void InitSmoothing(float rate, float minimum, float maximum)
    {
        current = 0;
        value = 0.0f;
        smoothRate = rate;
        minDelta = minimum;
        maxDelta = maximum;
        scale = 1.0f;
    }

    PlayerFirstSpeedSmoothedChannel* FUN_140f637c0();
};

// Constructor: clears the running state and loads the smoothing parameters.
PlayerFirstSpeedSmoothedChannel* PlayerFirstSpeedSmoothedChannel::FUN_140f637c0()
{
    InitSmoothing(DAT_14379b610, DAT_14379b628, DAT_14379b640);
    vtable = DAT_142d4bbd0;
    return this;
}
}   // namespace f4m_140f637c0

// @f4 0x140f63810
namespace f4m_140f63810 {
// Object whose vtable is installed here (src: RTTI ActorMovementDeltaSmoothedChannel<Actor,float>).
struct ActorMovementDeltaSmoothedChannel_Actor_float {
    const void* const* vtable;
};

// vtable of ActorMovementDeltaSmoothedChannel<Actor,float> (src: RTTI .?AV?$ActorMovementDeltaSmoothedChannel@VActor@@M@@)
extern const void* const DAT_142d4bba0[];

// src: RTTI (constructor of ActorMovementDeltaSmoothedChannel<Actor,float> with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructActorMovementDeltaSmoothedChannel_Actor_float_140f63810(ActorMovementDeltaSmoothedChannel_Actor_float* object)
{
    object->vtable = DAT_142d4bba0;
}
}   // namespace f4m_140f63810

// @f4 0x140f63830
namespace f4m_140f63830 {
float FUN_1403f8540(uint64_t);

float FUN_140f63830(uint64_t arg1, uint64_t arg2)
{
    const float callResult121 = FUN_1403f8540(arg2);
    const float value171 = 1.1920929e-07f;
    *reinterpret_cast<float*>(arg1 + 0x20) = callResult121;
    if (!(callResult121 >= value171)) {
        *reinterpret_cast<uint32_t*>(arg1 + 0x20) = 0x3f800000;
    }
    return callResult121;
}
}   // namespace f4m_140f63830

// @f4 0x140f63870
namespace f4m_140f63870 {
struct ScaledResultOwner {
    uint8_t unk00[0x20];
    float scale;   // 20
};

class ScaledResultSource;
float FUN_140db8820(ScaledResultSource* source);   // the value scaled

// src: the function's name is not known. Returns FUN_140db8820(second argument) times the owner's +0x20 scale.
float FUN_140f63870(ScaledResultOwner* owner, ScaledResultSource* source)
{
    return FUN_140db8820(source) * owner->scale;
}
}   // namespace f4m_140f63870

// @f4 0x140f638a0
namespace f4m_140f638a0 {
extern unsigned char DAT_142d4bba0[];
extern unsigned char DAT_142d4bbe8[];
extern float DAT_14379b5c8;
extern float DAT_14379b5e0;
extern float DAT_14379b5f8;

uint64_t FUN_140f638a0(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d4bba0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = 0;
    const float value4 = DAT_14379b5c8;
    *reinterpret_cast<float*>(arg1 + 0x14) = value4;
    const float value6 = DAT_14379b5e0;
    *reinterpret_cast<float*>(arg1 + 0x18) = value6;
    const float value8 = DAT_14379b5f8;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d4bbe8);
    *reinterpret_cast<float*>(arg1 + 0x1c) = value8;
    return arg1;
}
}   // namespace f4m_140f638a0

// @f4 0x140f638f0
namespace f4m_140f638f0 {
// Object whose vtable is installed here (src: RTTI ActorMovementDeltaSmoothedChannel<Actor,float>).
struct ActorMovementDeltaSmoothedChannel_Actor_float {
    const void* const* vtable;
};

// vtable of ActorMovementDeltaSmoothedChannel<Actor,float> (src: RTTI .?AV?$ActorMovementDeltaSmoothedChannel@VActor@@M@@)
extern const void* const DAT_142d4bba0[];

// src: RTTI (constructor of ActorMovementDeltaSmoothedChannel<Actor,float> with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructActorMovementDeltaSmoothedChannel_Actor_float_140f638f0(ActorMovementDeltaSmoothedChannel_Actor_float* object)
{
    object->vtable = DAT_142d4bba0;
}
}   // namespace f4m_140f638f0

// @f4 0x140f63910
namespace f4m_140f63910 {
struct Result
{
    uint8_t unknown000[0x8];
    float value;
};

struct SubObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040(Result* result);
};

struct Outer
{
    uint8_t unknown000[0x128];
    SubObject subObject;
};

extern float DAT_14379b56c;

float FUN_140f63910(void* context, Outer* object)
{
    Result result;
    Result* resultPointer = &result;
    object->subObject.unknown040(resultPointer);
    return -(DAT_14379b56c * result.value);
}
}   // namespace f4m_140f63910

// @f4 0x140f63950
namespace f4m_140f63950 {
extern unsigned char DAT_142d4bba0[];
extern unsigned char DAT_142d4bc00[];
extern float DAT_14379b5c8;
extern float DAT_14379b5e0;
extern float DAT_14379b5f8;

uint64_t FUN_140f63950(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d4bba0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = 0;
    const float value4 = DAT_14379b5c8;
    *reinterpret_cast<float*>(arg1 + 0x14) = value4;
    const float value6 = DAT_14379b5e0;
    *reinterpret_cast<float*>(arg1 + 0x18) = value6;
    const float value8 = DAT_14379b5f8;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d4bc00);
    *reinterpret_cast<float*>(arg1 + 0x1c) = value8;
    return arg1;
}
}   // namespace f4m_140f63950

// @f4 0x140f639a0
namespace f4m_140f639a0 {
// Object whose vtable is installed here (src: RTTI ActorMovementDeltaSmoothedChannel<Actor,float>).
struct ActorMovementDeltaSmoothedChannel_Actor_float {
    const void* const* vtable;
};

// vtable of ActorMovementDeltaSmoothedChannel<Actor,float> (src: RTTI .?AV?$ActorMovementDeltaSmoothedChannel@VActor@@M@@)
extern const void* const DAT_142d4bba0[];

// src: RTTI (constructor of ActorMovementDeltaSmoothedChannel<Actor,float> with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructActorMovementDeltaSmoothedChannel_Actor_float_140f639a0(ActorMovementDeltaSmoothedChannel_Actor_float* object)
{
    object->vtable = DAT_142d4bba0;
}
}   // namespace f4m_140f639a0

// @f4 0x140f639c0
namespace f4m_140f639c0 {
extern float DAT_14379b56c;  // the scale

float FUN_140db88c0(void* object);  // the measured value

// src: reasoned name (the first parameter is the unused owner). Returns the object's value scaled by DAT_14379b56c.
float FUN_140f639c0(void* owner, void* object)
{
    return FUN_140db88c0(object) * DAT_14379b56c;
}
}   // namespace f4m_140f639c0

// @f4 0x140f639e0
namespace f4m_140f639e0 {
struct Integer {
    int value;
};

Integer* FUN_140f639e0(Integer* integer)
{
    integer->value = 0;
    return integer;
}
}   // namespace f4m_140f639e0

// @f4 0x140f63b70
namespace f4m_140f63b70 {
struct Object;

struct Object
{
	float f0;
};

unsigned __int64 FUN_140db8860(unsigned __int64);

void FUN_140f63b70(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned __int64 r0 = FUN_140db8860(auiArg1);
	unsigned __int64 v0 = r0;
	float v1 = apThis->f0 / 6.2831855f;
	apThis->f0 = v1;
}
}   // namespace f4m_140f63b70

// @f4 0x140f63ba0
namespace f4m_140f63ba0 {
struct Integer {
    int value;
};

Integer* FUN_140f63ba0(Integer* integer)
{
    integer->value = 0;
    return integer;
}
}   // namespace f4m_140f63ba0

// @f4 0x140f63c80
namespace f4m_140f63c80 {
struct Obj {
    int m_value;
};

void FUN_140f63c80(Obj* self) { self->m_value = 0; }
}   // namespace f4m_140f63c80

// @f4 0x140f63c90
namespace f4m_140f63c90 {
struct Integer {
    int value;
};

Integer* FUN_140f63c90(Integer* integer)
{
    integer->value = 0;
    return integer;
}
}   // namespace f4m_140f63c90

// @f4 0x140f63d80
namespace f4m_140f63d80 {
struct Obj {
    int m_value;
};

void FUN_140f63d80(Obj* self) { self->m_value = 0; }
}   // namespace f4m_140f63d80

// @f4 0x140f63d90
namespace f4m_140f63d90 {
extern unsigned char DAT_142d4bba0[];
extern unsigned char DAT_142d4bc18[];
extern float DAT_14379b5c8;
extern float DAT_14379b5e0;
extern float DAT_14379b5f8;

uint64_t FUN_140f63d90(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d4bba0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = 0;
    const float value4 = DAT_14379b5c8;
    *reinterpret_cast<float*>(arg1 + 0x14) = value4;
    const float value6 = DAT_14379b5e0;
    *reinterpret_cast<float*>(arg1 + 0x18) = value6;
    const float value8 = DAT_14379b5f8;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d4bc18);
    *reinterpret_cast<float*>(arg1 + 0x1c) = value8;
    return arg1;
}
}   // namespace f4m_140f63d90

// @f4 0x140f63de0
namespace f4m_140f63de0 {
// Object whose vtable is installed here (src: RTTI ActorMovementDeltaSmoothedChannel<Actor,float>).
struct ActorMovementDeltaSmoothedChannel_Actor_float {
    const void* const* vtable;
};

// vtable of ActorMovementDeltaSmoothedChannel<Actor,float> (src: RTTI .?AV?$ActorMovementDeltaSmoothedChannel@VActor@@M@@)
extern const void* const DAT_142d4bba0[];

// src: RTTI (constructor of ActorMovementDeltaSmoothedChannel<Actor,float> with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructActorMovementDeltaSmoothedChannel_Actor_float_140f63de0(ActorMovementDeltaSmoothedChannel_Actor_float* object)
{
    object->vtable = DAT_142d4bba0;
}
}   // namespace f4m_140f63de0

// @f4 0x140f63e00
namespace f4m_140f63e00 {
// src: PC_PDB_2019 (IAnimationGraphManagerHolder: the bool graph variable getter is slot 17)
class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual void unresolved_vfunc_7();
    virtual void unresolved_vfunc_8();
    virtual void unresolved_vfunc_9();
    virtual void unresolved_vfunc_10();
    virtual void unresolved_vfunc_11();
    virtual void unresolved_vfunc_12();
    virtual void unresolved_vfunc_13();
    virtual void unresolved_vfunc_14();
    virtual void unresolved_vfunc_15();
    virtual void unresolved_vfunc_16();
    virtual bool GetGraphVariableImpl(unsigned int aGraphVarId, bool& arOut) const;   // slot 17 (+0x88)
};

// src: PC_PDB_2019 (TESObjectREFR: the bases before its IAnimationGraphManagerHolder, 0x48 bytes)
class TESObjectREFRHead
{
public:
    virtual ~TESObjectREFRHead();

    char cData08[0x48 - 8];
};

// src: PC_PDB_2019 (Actor: its IAnimationGraphManagerHolder at 0x48)
class Actor : public TESObjectREFRHead, public IAnimationGraphManagerHolder
{
};

// The absolute value of a float.
inline float NiAbs(float afValue)
{
    return afValue < 0.0f ? -afValue : afValue;
}

// src: PC_PDB_2019 (PlayerControls: this frame's look input, its vertical part at 0x50)
class PlayerControls
{
public:
    char cData00[0x50];
    float fLookInputY;   // 0x50
};

extern PlayerControls* DAT_1459da218;   // PlayerControls::GetSingleton()
extern const float DAT_142d4bc40;   // -180: the most the player looks down

// src: PC_PDB_2019 (ActorMovementDeltaSmoothedChannel<T, V>: the smoothed value at 0x08)
template <class T, class V>
class ActorMovementDeltaSmoothedChannel
{
public:
    virtual ~ActorMovementDeltaSmoothedChannel();

private:
    virtual V GetCurrentMovementDelta(const T& arActorC) = 0;

protected:
    V kValue;            // 0x08
    V kTarget;           // 0x0c
    unsigned int uiPad10;
};

// src: PC_PDB_2019 (PlayerControllerYSmoothedChannel<T, V>: the player's vertical look, in degrees)
template <class T, class V>
class PlayerControllerYSmoothedChannel : public ActorMovementDeltaSmoothedChannel<T, V>
{
private:
    virtual V GetCurrentMovementDelta(const T& arActorC);

    float fSmoothing[3];   // 0x14
};

// The vertical look the player asks for this frame (in degrees, added to the current value and kept within half a
// turn either way), while the actor's graph allows it; otherwise none.
// src: PC_PDB_2019 0x140f63e00
template <class T, class V>
V PlayerControllerYSmoothedChannel<T, V>::GetCurrentMovementDelta(const T& arActorC)
{
    float fResult = 0.0f;
    bool abacceptInput = false;
    arActorC.GetGraphVariableImpl(15, abacceptInput);
    if (abacceptInput)
    {
        const float fDelta = DAT_1459da218->fLookInputY * 180.0f;
        if (NiAbs(fDelta) > 1.0f)
        {
            fResult = fDelta + this->kValue;
            if (fResult > 180.0f)
                fResult = 180.0f;
            else if (!(fResult >= DAT_142d4bc40))
                fResult = DAT_142d4bc40;
        }
    }
    return fResult;
}

template class PlayerControllerYSmoothedChannel<Actor, float>;
}   // namespace f4m_140f63e00

// @f4 0x140f63e90
namespace f4m_140f63e90 {
extern unsigned char DAT_142d4bba0[];
extern unsigned char DAT_142d4bc30[];
extern float DAT_14379b5c8;
extern float DAT_14379b5e0;
extern float DAT_14379b5f8;

uint64_t FUN_140f63e90(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d4bba0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = 0;
    const float value4 = DAT_14379b5c8;
    *reinterpret_cast<float*>(arg1 + 0x14) = value4;
    const float value6 = DAT_14379b5e0;
    *reinterpret_cast<float*>(arg1 + 0x18) = value6;
    const float value8 = DAT_14379b5f8;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d4bc30);
    *reinterpret_cast<float*>(arg1 + 0x1c) = value8;
    return arg1;
}
}   // namespace f4m_140f63e90

// @f4 0x140f63ee0
namespace f4m_140f63ee0 {
// Object whose vtable is installed here (src: RTTI ActorMovementDeltaSmoothedChannel<Actor,float>).
struct ActorMovementDeltaSmoothedChannel_Actor_float {
    const void* const* vtable;
};

// vtable of ActorMovementDeltaSmoothedChannel<Actor,float> (src: RTTI .?AV?$ActorMovementDeltaSmoothedChannel@VActor@@M@@)
extern const void* const DAT_142d4bba0[];

// src: RTTI (constructor of ActorMovementDeltaSmoothedChannel<Actor,float> with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructActorMovementDeltaSmoothedChannel_Actor_float_140f63ee0(ActorMovementDeltaSmoothedChannel_Actor_float* object)
{
    object->vtable = DAT_142d4bba0;
}
}   // namespace f4m_140f63ee0

// @f4 0x140f63f90
namespace f4m_140f63f90 {
struct Type_1459da218;
struct Arg4;

struct Type_1459da218
{
	char pad00[0x54];
	float f54;
};

struct Arg4
{
	float f0;
};

extern Type_1459da218* DAT_1459da218;

Arg4* FUN_140f63f90(void*, void*, void*, void*, Arg4* apArg4)
{
	float v0 = DAT_1459da218->f54 * 100.0f;
	apArg4->f0 = v0;
	return apArg4;
}
}   // namespace f4m_140f63f90

// @f4 0x140f63fc0
namespace f4m_140f63fc0 {
class Actor;
class BSFixedString;

struct NiPoint2
{
    float x;
    float y;
};

class PlayerControlsData
{
public:
    NiPoint2 moveInputVec;            // 00
    NiPoint2 lookInputVec;            // 08
    NiPoint2 lookInputVecNormalized;  // 10
};

class PlayerControls
{
public:
    uint8_t inputAndEventSinkBases[0x44];  // 00: BSInputEventReceiver, the event sinks, IMovementPlayerControls
    PlayerControlsData data;               // 44
};

extern PlayerControls* DAT_1459da218;  // PlayerControls singleton

// src: RTTI ".?AV?$PlayerControllerYRawChannel@VActor@@M@@"; operator() is the channel's value functor
template <class TOwner, class TValue>
class PlayerControllerYRawChannel
{
public:
    void operator()(BSFixedString& channelName, bool initial, TOwner& owner, TValue& value)
    {
        value = DAT_1459da218->data.lookInputVecNormalized.y * 100.0f;
    }
};

template class PlayerControllerYRawChannel<Actor, float>;
}   // namespace f4m_140f63fc0

// @f4 0x140f63ff0
namespace f4m_140f63ff0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_140f63ff0(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_140f63ff0
