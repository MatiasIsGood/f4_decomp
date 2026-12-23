// src/f4staging/f4blk_140280000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "NiPoint3.h"

// @f4 0x1402845b0
namespace f4m_1402845b0 {
// Does nothing (an empty override or callback).
void FUN_1402845b0()
{
}
}   // namespace f4m_1402845b0

// @f4 0x1402845c0
namespace f4m_1402845c0 {
struct VTable_1402845c0 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void (*unk20)(void*, uint32_t);
};

struct Obj_1402845c0 {
    uint8_t unk00[0x68];
    uint32_t unk68;
    uint8_t unk6c[0x8];
    float unk74;
};

extern "C" void FUN_1402845c0(Obj_1402845c0* self, VTable_1402845c0** obj)
{
    VTable_1402845c0* vtable = *obj;
    vtable->unk20(obj, self->unk68);
    VTable_1402845c0* vtable2 = *obj;
    float value = self->unk74;
    typedef void (*Func08)(void*, float);
    Func08 func = reinterpret_cast<Func08>(vtable2->unk08);
    func(obj, value);
}
}   // namespace f4m_1402845c0

// @f4 0x140284600
namespace f4m_140284600 {
class DispatchInterface140284600_1b {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface140284600_2f {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface140284600_38 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface140284600_55 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface140284600_74 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface140284600_8a {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface140284600_6b {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

uint64_t FUN_140284600(uint64_t arg1, uint64_t arg2)
{
    uint8_t outputValue1;
    uint32_t outputValue2;
    reinterpret_cast<DispatchInterface140284600_1b*>(arg2)->Invoke(reinterpret_cast<uintptr_t>(&outputValue2));
    const uint32_t value301 = outputValue2;
    *reinterpret_cast<uint32_t*>(arg1 + 0x68) = value301;
    reinterpret_cast<DispatchInterface140284600_2f*>(arg2)->Invoke(arg1 + 0x74);
    const uint64_t callResult561 = reinterpret_cast<DispatchInterface140284600_38*>(arg2)->Invoke();
    if (!(static_cast<uint32_t>(callResult561) >= 9)) {
        *reinterpret_cast<uint32_t*>(arg1 + 0x74) = 0x3f800000;
    }
    outputValue1 = 0;
    const uint64_t callResult851 = reinterpret_cast<DispatchInterface140284600_55*>(arg2)->Invoke();
    if (!(static_cast<uint32_t>(callResult851) >= 0x21)) {
        const uint64_t value961 = *reinterpret_cast<const uint64_t*>(arg2);
        reinterpret_cast<DispatchInterface140284600_6b*>(arg2)->Invoke(reinterpret_cast<uintptr_t>(&outputValue1));
    }
    const uint64_t callResult1161 = reinterpret_cast<DispatchInterface140284600_74*>(arg2)->Invoke();
    if (static_cast<uint32_t>(callResult1161) >= 2) {
        return callResult1161;
    } else {
        const uint64_t value1271 = *reinterpret_cast<const uint64_t*>(arg2);
        const uint64_t callResult1381 = reinterpret_cast<DispatchInterface140284600_8a*>(arg2)->Invoke(reinterpret_cast<uintptr_t>(&outputValue1));
        return callResult1381;
    }
}
}   // namespace f4m_140284600

// @f4 0x1402846a0
namespace f4m_1402846a0 {
// Stores a float in the object's field at offset 0x54.
void FUN_1402846a0(void* self, float value)
{
    *(float*)((uint8_t*)self + 0x54) = value;
}
}   // namespace f4m_1402846a0

// @f4 0x1402846b0
namespace f4m_1402846b0 {
void FUN_141b109b0(void* object);
void FUN_141b10c00(void* object);

// Takes the lock on construction and releases it on destruction.
struct ScopedLock
{
    ScopedLock(void* lock) : held(lock)
    {
        FUN_141b109b0(lock);
    }

    ~ScopedLock()
    {
        if (held != 0)
            FUN_141b10c00(held);
    }

    void* held;
};

struct Owner
{
    char pad00[0x60];
    void* unk60;        // 0x60 lock taken around the write
    int unk68;          // 0x68 value written under the lock
};

// Stores a value under the object's lock.
void FUN_1402846b0(Owner* self, int value)
{
    ScopedLock lock((void*)&self->unk60);

    self->unk68 = value;
}
}   // namespace f4m_1402846b0

// @f4 0x140284700
namespace f4m_140284700 {
// The object the outer record points to (virtual 0x28).
class FUN_140284700_Target
{
public:
    virtual void  Unk00();
    virtual void  Unk01();
    virtual void  Unk02();
    virtual void  Unk03();
    virtual void  Unk04();
    virtual void* Get(); // 0x28
};

struct FUN_140284700_Inner;

// Reasoned: a record whose part at 0x18 forwards to the target the record holds.
struct FUN_140284700_Outer
{
    FUN_140284700_Target* target; // 0x00
    uint8_t               unk08[0x10];
};

struct FUN_140284700_Inner
{
    void* FUN_140284700();
};

void* FUN_140284700_Inner::FUN_140284700()
{
    FUN_140284700_Outer* outer = reinterpret_cast<FUN_140284700_Outer*>(reinterpret_cast<char*>(this) - 0x18);
    return outer->target->Get();
}
}   // namespace f4m_140284700

// @f4 0x140284720
namespace f4m_140284720 {
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
// src: RTTI MovementHandlerAgentPlayerControls; reasoned movement-vector query.
void QueryDefaultPlayerMovementVector(const void *component, NiPoint3 *result) {
  void *controller = *reinterpret_cast<void *const *>(
      static_cast<const uint8_t *>(component) - 0x18);
  result->x = DAT_145c08da0;
  result->y = DAT_145c08da4;
  result->z = DAT_145c08da8;
  typedef void (*Query)(void *, NiPoint3 *);
  reinterpret_cast<Query>((*static_cast<void ***>(controller))[9])(controller,
                                                                  result);
}
}   // namespace f4m_140284720

// @f4 0x140284760
namespace f4m_140284760 {
struct Arg1;

struct Arg1
{
	float f0;
	float f4;
	float f8;
};

extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

void FUN_140284760(void*, Arg1* apArg1)
{
	apArg1->f0 = DAT_145c08da0;
	apArg1->f4 = DAT_145c08da4;
	float v0 = DAT_145c08da8;
	apArg1->f8 = v0;
}
}   // namespace f4m_140284760

// @f4 0x140284cb0
namespace f4m_140284cb0 {
class IMovementIdleAnimation
{
public:
    virtual ~IMovementIdleAnimation();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void ResetIdleState();      // 0x28
    virtual bool IsIdlePlaying();       // 0x30
    virtual bool TrySelectIdle();       // 0x38
};

class IMovementControllerRegisterInterface
{
public:
    virtual ~IMovementControllerRegisterInterface();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual IMovementIdleAnimation* QueryInterface(const void* id);   // 0x18
};

extern const char DAT_146594690[];

class MovementHandlerAgentPlayerControls
{
public:
    bool CheckIdleState();

    char pad00[0x50];
    float NewIdleSelectionDelay;                                   // 0x50
    float DisableLargeDeltaTimer;                                  // 0x54
    IMovementControllerRegisterInterface* pRegisterInterface;      // 0x58
    char pad60[0x8c - 0x60];
    bool WaitingForAnimation;                                      // 0x8c
    bool LargeDeltaAnimFailed;                                     // 0x8d
};

template <class T> inline T* QueryMovementInterface(IMovementControllerRegisterInterface* reg)
{
    return static_cast<T*>(reg->QueryInterface(DAT_146594690));
}
// src: PC_PDB_2019 0x140284cb0
bool MovementHandlerAgentPlayerControls::CheckIdleState()
{
    bool result = false;
    if (pRegisterInterface)
    {
        IMovementIdleAnimation* idle = QueryMovementInterface<IMovementIdleAnimation>(pRegisterInterface);
        if (idle)
        {
            if (WaitingForAnimation && !idle->IsIdlePlaying())
            {
                WaitingForAnimation = false;
                idle->ResetIdleState();
                result = idle->TrySelectIdle();
                if (!result)
                {
                    NewIdleSelectionDelay = 0.01f;
                    LargeDeltaAnimFailed = true;
                }
            }
            else
            {
                result = idle->TrySelectIdle();
            }
        }
    }
    return result;
}
}   // namespace f4m_140284cb0

// @f4 0x140284d60
namespace f4m_140284d60 {
// Type tags for the two control schemes this handler recognises.
extern uint64_t DAT_146594628;
extern uint64_t DAT_146594748;

struct ControlDescriptor {
    uint64_t type;
};

struct MovementHandlerAgentPlayerControls {
    uint8_t pad00[0x18];
    uint8_t field18[0x18];
    uint8_t field30[1];
};

// Returns the sub-controller matching the descriptor's type tag, or null.
void* FUN_140284d60(MovementHandlerAgentPlayerControls* self, const ControlDescriptor* desc)
{
    uint64_t type = desc->type;
    if (type == DAT_146594628) {
        if (!self) return nullptr;
        return &self->field18;
    }
    if (type == DAT_146594748) {
        if (!self) return nullptr;
        return &self->field30;
    }
    return nullptr;
}
}   // namespace f4m_140284d60

// @f4 0x140284da0
namespace f4m_140284da0 {
// An object with at least two virtual functions.
struct VirtualOwner {
    virtual void unk00();
    virtual void unk08();
};

// FUN_140284da0: forwards to the object that contains this sub-object, 0x30 bytes before it.  src: reasoned name (placeholder kept)
void FUN_140284da0(char* self)
{
    VirtualOwner* owner = (VirtualOwner*)(self - 0x30);
    owner->unk08();
}
}   // namespace f4m_140284da0

// @f4 0x140284f80
namespace f4m_140284f80 {
// An object; slot 4 writes a 32-bit value and returns a status.
struct Source140284f80 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void* GetValue(uint32_t* value);
};

// Read the source's value into `*value` (through a local) and pass its status back.
void* FUN_140284f80(Source140284f80* source, uint32_t* value)
{
    uint32_t result;
    void* status = source->GetValue(&result);
    *value = result;
    return status;
}
}   // namespace f4m_140284f80

// @f4 0x140284fb0
namespace f4m_140284fb0 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentPlayerControls, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>
extern const void* const DAT_142c695d8;
// vtable of AutoRegisterCreator<MovementHandlerAgentPlayerControls, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>
extern const void* const DAT_142c695f8;

class BSFixedString;

void* FUN_140282470();
void FUN_140282840(void* creators, const BSFixedString& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<MovementHandlerAgentPlayerControls, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the MovementAgent
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_MovementHandlerAgentPlayerControls(const void** creator, const BSFixedString& key)
{
    *creator = &DAT_142c695d8;
    const void* self = creator;
    FUN_140282840(static_cast<char*>(FUN_140282470()) + 8, key, &self);
    *creator = &DAT_142c695f8;
    return creator;
}
}   // namespace f4m_140284fb0
