// src/f4staging/f4blk_140ff0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include <intrin.h>

// @f4 0x140ff46a0
namespace f4m_140ff46a0 {
struct AimPoint {
  float x, y, z;
  AimPoint() {}
  AimPoint(float xx, float yy, float zz) : x(xx), y(yy), z(zz) {}
  AimPoint &operator=(const AimPoint &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  AimPoint operator-(const AimPoint &p) const {
    return AimPoint(x - p.x, y - p.y, z - p.z);
  }
  AimPoint operator*(float w) const { return AimPoint(x * w, y * w, z * w); }
  AimPoint &operator+=(const AimPoint &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  float lengthSquared() const { return x * x + y * y + z * z; }
};
struct Actor;
extern AimPoint DAT_145c08da0;
extern float DAT_1437224f0, DAT_1437224d8;
struct AimSetting {
  const void *type;
  float value;
};
extern AimSetting *DAT_1437b3610[];
extern unsigned FUN_141b12cf0();
extern float FUN_141b12e50(float, float);
extern AimPoint FUN_1410aed20(Actor *, int);
extern float FUN_140d86590(Actor *);
struct ProjectileAim {
  char controller[0x34];
  unsigned flags;
  char targetData[0x3c];
  AimPoint origin, target;
  char trackingData[0xc];
  AimPoint offset;
  char varianceState[0x10];
  float variance;
  bool hasFlag(unsigned bit) const { return ((flags >> bit) & 1) != 0; }
};
void FUN_140ff46a0(ProjectileAim *aim, Actor *actor, const AimPoint &location,
                   int slot) {
  if (aim->hasFlag(6))
    return;
  aim->offset = DAT_145c08da0;
  if (!actor || aim->variance <= 0.0f)
    return;
  float scale = DAT_1437b3610[slot]->value;
  if (slot && !aim->hasFlag(15) &&
      (aim->target - aim->origin).lengthSquared() >
          DAT_1437224f0 * DAT_1437224f0) {
    int adjacent = 3;
    if (slot == 3)
      adjacent = FUN_141b12cf0() < 0x7fffffffu ? 2 : 4;
    AimPoint adjacentPoint = FUN_1410aed20(actor, adjacent);
    AimPoint delta = adjacentPoint - location;
    float blend = FUN_141b12e50(0.0f, DAT_1437224d8 * aim->variance);
    float weight = 1.0f - blend;
    aim->offset += delta * blend;
    scale = weight * scale + blend * DAT_1437b3610[adjacent]->value;
  }
  float spread = FUN_140d86590(actor) * (scale * aim->variance) * 0.5f;
  aim->offset +=
      AimPoint(FUN_141b12e50(-spread, spread), FUN_141b12e50(-spread, spread),
               FUN_141b12e50(-spread, spread));
}
}   // namespace f4m_140ff46a0

// @f4 0x140ff4bc0
namespace f4m_140ff4bc0 {
// The command's vtable.  src: RTTI (??_7CombatDisableAimController@@6B@)
extern "C" void* DAT_142d59468;

// CombatAimController constructor (the aim-controller base class).
// src: reasoned name (0x140fef110, installs ??_7CombatAimController@@6B@)
extern "C" void FUN_140fef110(void* self, void* owner, uint32_t mode);

// Turns the controller on or off.  src: reasoned name
extern "C" void FUN_140ff4d90(void* self, bool active);

// The option bits a combat command is created with.  src: reasoned name
struct CommandOptions
{
    uint32_t bits;  // 0x00
};

// An aim controller that disables aiming while it is active.  src: RTTI
// (??_7CombatDisableAimController@@6B@)
struct CombatDisableAimController
{
    void* vtable;             // 0x00
    uint8_t base008[0x2c];    // 0x08  the CombatAimController part
    uint32_t flags;           // 0x34

    CombatDisableAimController(void* owner, uint32_t mode, CommandOptions options);
};

// src: RTTI (??_7CombatDisableAimController@@6B@)
CombatDisableAimController::CombatDisableAimController(void* owner, uint32_t mode,
                                                       CommandOptions options)
{
    FUN_140fef110(this, owner, mode);
    this->vtable = &DAT_142d59468;
    this->flags |= options.bits | 0x11;
    if ((this->flags & 0x80000000u) != 0)
        FUN_140ff4d90(this, true);
}
}   // namespace f4m_140ff4bc0

// @f4 0x140ff4c10
namespace f4m_140ff4c10 {
struct CombatAimState;
struct CombatAimController
{
    const void* dispatch;
    uintptr_t referenceState;
    CombatAimState* aimState;
    uint8_t controllerState[0x1c];
    uint32_t flags;
};

extern const void* DAT_142d59468[];
extern const void* DAT_142d591a8[];
extern const void* DAT_142d59178[];

void FUN_140ff4d90(CombatAimController* controller, uint32_t state);
void FUN_1408a0170(CombatAimState* aimState, CombatAimController* controller);
void FUN_14108a530(CombatAimController* controller);

void FUN_140ff4c10(CombatAimController* controller)
{
    controller->dispatch = DAT_142d59468;
    if (controller->flags & 0x80000000u)
    {
        FUN_140ff4d90(controller, 0);
    }

    controller->dispatch = DAT_142d591a8;
    CombatAimState* aimState = controller->aimState;
    if (aimState)
    {
        FUN_1408a0170(aimState, controller);
    }

    controller->dispatch = DAT_142d59178;
    return FUN_14108a530(controller);
}
}   // namespace f4m_140ff4c10

// @f4 0x140ff4c70
namespace f4m_140ff4c70 {
class HandleManager;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    // Q14: the copy constructor is written out; with the implicit one the saved registers are stored through rsp
    // instead of r11 and the function comes out 2 bytes longer.
    BSPointerHandle() { m_handle.m_handle = 0; }
    BSPointerHandle(const BSPointerHandle& arHandle) : m_handle(arHandle.m_handle) {}

    Handle m_handle;
};

// src: PC_PDB_2019 (BGSEquipIndex, a 4-byte index of an equipped item)
class BGSEquipIndex
{
public:
    uint32_t iIndex;
};

// src: PC_PDB_2019 (Actor: its TESObjectREFR base is at 0)
class Actor : public TESObjectREFR
{
public:
    // src: PC_PDB_2019 0x140e00a20
    bool IsAttacking(BGSEquipIndex aEquipIndex) const;
};

// src: PC_PDB_2019 (NiPointer<Actor>)
// Q14: this stand-in has no destructor; the reference it holds is dropped by hand where it is used.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023870
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

// src: reasoned name (the null actor handle)
extern BSPointerHandle<Actor> DAT_1438cce04;

// src: PC_PDB_2019 (CombatHandlePtr<Actor>: a cached pointer and a handle; the handle is only used when no pointer
// is cached)
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr() : pObject(0) {}
    CombatHandlePtr(T* apObject, BSPointerHandle<T> ahObject)
        : pObject(apObject), hObject(apObject ? DAT_1438cce04 : ahObject) {}

    T* pObject;                         // 00
    BSPointerHandle<T> hObject;         // 08
};

// src: PC_PDB_2019 (CombatController)
// src: reasoned layout (the attacker's handle at 68 and its cached pointer at 178)
class CombatController
{
public:
    // src: reasoned name (the actor this controller fights for)
    CombatHandlePtr<Actor> GetAttackerPtr() const
    {
        return CombatHandlePtr<Actor>(pAttacker, hAttacker);
    }

    uint64_t unk0;                      // 0
    uint64_t unk8;                      // 8
    uint64_t unk10;                     // 10
    uint64_t unk18;                     // 18
    uint64_t unk20;                     // 20
    uint64_t unk28;                     // 28
    uint64_t unk30;                     // 30
    uint64_t unk38;                     // 38
    uint64_t unk40;                     // 40
    uint64_t unk48;                     // 48
    uint64_t unk50;                     // 50
    uint64_t unk58;                     // 58
    uint64_t unk60;                     // 60
    BSPointerHandle<Actor> hAttacker;   // 68
    uint32_t unk6c;                     // 6c
    uint64_t unk70;                     // 70
    uint64_t unk78;                     // 78
    uint64_t unk80;                     // 80
    uint64_t unk88;                     // 88
    uint64_t unk90;                     // 90
    uint64_t unk98;                     // 98
    uint64_t unka0;                     // a0
    uint64_t unka8;                     // a8
    uint64_t unkb0;                     // b0
    uint64_t unkb8;                     // b8
    uint64_t unkc0;                     // c0
    uint64_t unkc8;                     // c8
    uint64_t unkd0;                     // d0
    uint64_t unkd8;                     // d8
    uint64_t unke0;                     // e0
    uint64_t unke8;                     // e8
    uint64_t unkf0;                     // f0
    uint64_t unkf8;                     // f8
    uint64_t unk100;                    // 100
    uint64_t unk108;                    // 108
    uint64_t unk110;                    // 110
    uint64_t unk118;                    // 118
    uint64_t unk120;                    // 120
    uint64_t unk128;                    // 128
    uint64_t unk130;                    // 130
    uint64_t unk138;                    // 138
    uint64_t unk140;                    // 140
    uint64_t unk148;                    // 148
    uint64_t unk150;                    // 150
    uint64_t unk158;                    // 158
    uint64_t unk160;                    // 160
    uint64_t unk168;                    // 168
    uint64_t unk170;                    // 170
    Actor* pAttacker;                   // 178
};

// src: PC_PDB_2019 (CombatAimController)
// src: reasoned layout (its combat controller at 10)
class CombatAimController
{
public:
    virtual ~CombatAimController();

    uint64_t unk8;                      // 08
    CombatController* pCombatController;    // 10
    uint64_t unk18;                     // 18
    uint64_t unk20;                     // 20
};

// src: PC_PDB_2019 (AITimer: the time a timer was started and the time it runs out)
class AITimer
{
public:
    float fStartTime;                   // 00
    float fTargetTime;                  // 04

    // src: reasoned name (starts the timer now with no target)
    void Start(float afNow) { fStartTime = afNow; fTargetTime = 0; }
};

// src: PC_PDB_2019 (CombatDisableAimController: its CombatAimController base is at 0; 0x40 bytes)
// src: reasoned layout (two states at 28 and 2c, flags at 34, a timer at 38)
class CombatDisableAimController : public CombatAimController
{
public:
    virtual void Update();
    // src: PC_PDB_2019 0x140ff4d90
    void SetAttackingDisabled(bool abDisabled);

    uint32_t uiDisabledState;           // 28
    uint32_t uiCurrentState;            // 2c
    uint32_t unk30;                     // 30
    uint32_t uiFlags;                   // 34
    AITimer Timer;                      // 38
};

// src: reasoned name (the current game time)
extern float DAT_145ac7a08;
// src: reasoned name (the equip index of the default weapon slot)
extern BGSEquipIndex DAT_1436e000c;

// src: PC_PDB_2019 (CombatHandlePtrProxy<Actor>: holds the looked-up object, or the cached pointer when there was
// no handle to look up)
template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(CombatHandlePtr<T> aPtr)
    {
        if (aPtr.hObject.m_handle.m_handle) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(aPtr.hObject, spObject);
            pObject = spObject;
        } else {
            pObject = aPtr.pObject;
        }
    }

    // src: reasoned name (the object the proxy stands for)
    T* GetPointer() const { return pObject; }

    NiPointer<T> spObject;              // 00
    T* pObject;                         // 08
};

// src: PC_PDB_2019 0x140ff4c70
void CombatDisableAimController::Update()
{
    // Restart the timer now.
    Timer.Start(DAT_145ac7a08);
    // Q14: the flag is tested as a shifted byte; 'uiFlags & 0x40000000' tests the dword in place.
    if ((uint8_t)(uiFlags >> 30) & 1) {
        // Look up the actor this controller's combat controller fights for.
        CombatController* pController = pCombatController;
        CombatHandlePtrProxy<Actor> spattacker(pController ? pController->GetAttackerPtr() : CombatHandlePtr<Actor>());
        // Q14: the looked-up reference is copied out and dropped by hand at the end; a proxy that drops it in its
        // own destructor keeps the pointer only in its stack slot and reads it back for the release.
        Actor* pLookedUp = spattacker.spObject;
        // Aiming stays enabled while the attacker is attacking; otherwise take the disabled state.
        uint32_t uiState = 0;
        if (!spattacker.GetPointer()->IsAttacking(DAT_1436e000c))
            uiState = uiDisabledState;
        uiCurrentState = uiState;
        // Let the attacker attack again if attacking was disabled.
        if (uiFlags & 0x80000000)
            SetAttackingDisabled(false);
        if (pLookedUp)
            pLookedUp->DecRefCount();
    }
}
}   // namespace f4m_140ff4c70

// @f4 0x140ff4e90
namespace f4m_140ff4e90 {
// FUN_140ff4e90: 57 bytes.
// src: disasm analysis - singleton getter with lazy initialization
extern "C" uint32_t DAT_145ad7294;  // init flag
extern "C" uint32_t DAT_145ad7290;  // cached singleton (32-bit handle)
extern "C" uint32_t FUN_14108a550(const char* name);

uint32_t FUN_140ff4e90(void)
{
    uint32_t flag = DAT_145ad7294;
    
    if ((flag & 1) == 0) {
        // Slow path: initialize
        flag |= 1;
        DAT_145ad7294 = flag;

        uint32_t result = FUN_14108a550("CombatDisableAimController");
        DAT_145ad7290 = result;

        return result;
    }

    // Fast path: return cached
    return DAT_145ad7290;
}
}   // namespace f4m_140ff4e90

// @f4 0x140ff4ed0
namespace f4m_140ff4ed0 {
struct Object;
struct Arg2;

struct Object
{
	void** pVtable;
	char pad08[0x1c];
	unsigned int u24;
};

struct Arg2
{
	unsigned int u0;
};

extern void* DAT_142d59518[];
void FUN_140fef110(Object*, unsigned __int64, unsigned int);

Object* FUN_140ff4ed0(Object* apThis, unsigned __int64 auiArg1, Arg2* apArg2, unsigned int auiArg3)
{
	FUN_140fef110(apThis, auiArg1, (unsigned int)auiArg3);
	apThis->pVtable = DAT_142d59518;
	apThis->u24 = apArg2->u0;
	return apThis;
}
}   // namespace f4m_140ff4ed0
