// src/f4staging/f4blk_141250000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <stddef.h>

// @f4 0x1412555d0
namespace f4m_1412555d0 {
extern "C" bool FUN_140db0240(void* self);

struct Cls_1412555d0 {
    uint8_t unk00[0x20];
    uint32_t unk20;
    uint8_t unk24[0xd0];
    float unk_f4;
};

struct Vtbl_1412555d0 {
    uint8_t unk00[0x638];
    void* unk638;
    uint8_t unk640[0x268];
    bool (*unk8a8)(void* self);
};

extern "C" float FUN_1412555d0(Cls_1412555d0* self, void** param)
{
    void* obj = *param;
    Vtbl_1412555d0* vtbl = *reinterpret_cast<Vtbl_1412555d0**>(obj);
    if (vtbl->unk8a8(obj)) {
        return self->unk_f4;
    }
    if (FUN_140db0240(*param) && self->unk20 != 5) {
        return 0.0f;
    }
    void* obj2 = *param;
    Vtbl_1412555d0* vtbl2 = *reinterpret_cast<Vtbl_1412555d0**>(obj2);
    return reinterpret_cast<float(*)(void*)>(vtbl2->unk638)(obj2);
}
}   // namespace f4m_1412555d0

// @f4 0x141255650
namespace f4m_141255650 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_141255650(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_141255650

// @f4 0x141255680
namespace f4m_141255680 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_141255680(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_141255680

// @f4 0x141255990
namespace f4m_141255990 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_141255990(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141255990

// @f4 0x141255a10
namespace f4m_141255a10 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_141255a10(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141255a10

// @f4 0x141255ac0
namespace f4m_141255ac0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_141255ac0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_141255ac0

// @f4 0x141255ae0
namespace f4m_141255ae0 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_141255ae0(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_141255ae0

// @f4 0x141255b30
namespace f4m_141255b30 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141255b30(void* context, ManagedObject* const& object)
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
}   // namespace f4m_141255b30

// @f4 0x141255b80
namespace f4m_141255b80 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141255b80(ManagedObject* const& object)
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
}   // namespace f4m_141255b80

// @f4 0x141255c40
namespace f4m_141255c40 {
struct EntryFilter141255c40 { const uint8_t* acceptedType; void** receiver; };
void FUN_140011500(void* receiver, const void* const* entry);

int FUN_141255c40(const EntryFilter141255c40* self, const void* const* entry)
{
    const void* incoming = *entry;
    uint8_t expected = *self->acceptedType;
    uint8_t actual = static_cast<const uint8_t*>(incoming)[0x1a];
    if (actual == expected) {
        FUN_140011500(*self->receiver, entry);
    }
    return 1;
}
}   // namespace f4m_141255c40

// @f4 0x141255c80
namespace f4m_141255c80 {
void FUN_1400115b0(void* apArg1);

int FUN_141255c80(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_141255c80

// @f4 0x141255cc0
namespace f4m_141255cc0 {
struct Form_141255cc0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_141255cc0
{
    void* unk00;
};

void FUN_1400115b0(void* collector, Form_141255cc0** form);

struct Functor_141255cc0
{
    const uint8_t* formType;
    Collector_141255cc0** collector;

    uint32_t operator()(Form_141255cc0** form) const
    {
        if ((*form)->formType == *formType)
            FUN_1400115b0((*collector)->unk00, form);
        return 1;
    }
};

uint32_t FUN_141255cc0(Functor_141255cc0* self, Form_141255cc0** form)
{
    return (*self)(form);
}
}   // namespace f4m_141255cc0

// @f4 0x141255cf0
namespace f4m_141255cf0 {
struct NiPoint2 {
    float x;
    float y;
};

struct NiQuaternion {
    float w;
    float x;
    float y;
    float z;
};

extern NiQuaternion DAT_143848c00; // identity rotation
extern NiPoint2 DAT_145c08fd8;     // zero vector

class TESCamera;

class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : refCount(0) {}
    uint32_t refCount;
};

class BSInputEventUser
{
public:
    BSInputEventUser() : inputEventHandlingEnabled(true) {}
    virtual ~BSInputEventUser() {}
    bool inputEventHandlingEnabled;
};

class TESCameraState : public BSIntrusiveRefCounted, public BSInputEventUser
{
public:
    TESCameraState(TESCamera* camera, uint32_t id) : camera(camera), id(id) {}
    TESCamera* camera;
    uint32_t id;
};

class TweenMenuCameraState : public TESCameraState
{
public:
    TweenMenuCameraState(TESCamera* camera, uint32_t id);
    virtual ~TweenMenuCameraState();

    NiQuaternion initialRotation;
    uint32_t tweenState;
    NiPoint2 initialOffset;
    NiPoint2 currentOffset;
    float tweenTimer;
    float tweenDuration;
    bool tweenComplete;
};

// src: RTTI (TweenMenuCameraState vtable)
TweenMenuCameraState::TweenMenuCameraState(TESCamera* camera, uint32_t id)
    : TESCameraState(camera, id), initialRotation(DAT_143848c00), tweenState(0), initialOffset(DAT_145c08fd8),
      currentOffset(DAT_145c08fd8), tweenTimer(0), tweenDuration(0), tweenComplete(false)
{
}
}   // namespace f4m_141255cf0

// @f4 0x141255d60
namespace f4m_141255d60 {
float FUN_14124d1b0(char*);
extern char* DAT_145c08fd8;
extern float DAT_143805468;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
float FUN_141255d60(char* arg0)
{
    *reinterpret_cast<uint8_t*>((arg0 + 0x54)) = 0;
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x18));
    float result2 = FUN_14124d1b0(value1);
    *reinterpret_cast<uint32_t*>((arg0 + 0x4C)) = 0;
    *reinterpret_cast<float*>((arg0 + 0x38)) = result2;
    float value3 = DAT_143805468;
    *reinterpret_cast<float*>((arg0 + 0x50)) = value3;
    char* value4 = DAT_145c08fd8;
    *reinterpret_cast<char**>((arg0 + 0x3C)) = value4;
    char* value5 = DAT_145c08fd8;
    *reinterpret_cast<char**>((arg0 + 0x44)) = value5;
    return result2;
}
}   // namespace f4m_141255d60

// @f4 0x141255dc0
namespace f4m_141255dc0 {
// Ends the tween menu camera state: the camera's world field of view returns to the value saved at +0x38.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (TESCamera)
class TESCamera
{
public:
    virtual ~TESCamera();
};

// src: RTTI (PlayerCamera); worldFOV after CommonLibF4 TESCamera.h
class PlayerCamera : public TESCamera
{
public:
    unsigned char unknown008[0x160];
    float worldFOV;   // 168
};

// src: RTTI (TESCameraState); camera after CommonLibF4 TESCamera.h
class TESCameraState
{
public:
    virtual ~TESCameraState();

    unsigned char unknown008[0x10];
    TESCamera* camera;   // 018
};

// src: RTTI (TweenMenuCameraState); the saved value is named in our own words
class TweenMenuCameraState : public TESCameraState
{
public:
    void FUN_141255dc0();   // TweenMenuCameraState's End (src: CommonLibF4 TESCamera.h, slot 0A)

    unsigned char unknown020[0x18];
    float savedWorldFOV;   // 038
};

void TweenMenuCameraState::FUN_141255dc0()
{
    static_cast<PlayerCamera*>(camera)->worldFOV = savedWorldFOV;
}
}   // namespace f4m_141255dc0

// @f4 0x141255f40
namespace f4m_141255f40 {
// Four floats copied member-wise (user assignment).
struct Quat_141255f40 {
    uint32_t x, y, z, w;
    Quat_141255f40() {}
    void Set(uint32_t a, uint32_t b, uint32_t c, uint32_t d) { x = a; y = b; z = c; w = d; }
    Quat_141255f40(const Quat_141255f40& o) : x(o.x), y(o.y), z(o.z), w(o.w) {}
    Quat_141255f40& operator=(const Quat_141255f40& o) { x = o.x; y = o.y; z = o.z; w = o.w; return *this; }
};

void FUN_141ba9370(Quat_141255f40* out, float a, float b, float c);
Quat_141255f40* FUN_140805f60(Quat_141255f40* lhs, Quat_141255f40* rhs);

// src: RTTI (TweenMenuCameraState, virtual slot 12)
class TweenMenuCameraState_141255f40 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void FUN_141255f40(Quat_141255f40* out);

    char pad[0x20];
    Quat_141255f40 base;
    float unk38;
    float yaw;
    float pitch;
};

void TweenMenuCameraState_141255f40::FUN_141255f40(Quat_141255f40* out)
{
    Quat_141255f40 offset;
    FUN_141ba9370(&offset, yaw, 0.0f, pitch);
    Quat_141255f40 q = base;
    Quat_141255f40 r = *FUN_140805f60(&q, &offset);
    *out = r;
}
}   // namespace f4m_141255f40
