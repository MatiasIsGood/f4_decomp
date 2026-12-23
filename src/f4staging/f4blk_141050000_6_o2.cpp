// src/f4staging/f4blk_141050000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include <intrin.h>
#include "NiRefObject.h"

// @f4 0x1410560a0
namespace f4m_1410560a0 {
class HandleManager;
class ActorValueInfo;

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
    Handle m_handle;
};

// src: RTTI (Actor: its TESObjectREFR base is at 0; its own members are not used here)
class Actor : public TESObjectREFR
{
};

// src: RTTI (EffectSetting: TESForm at 0; its own members are not used here)
class EffectSetting : public TESForm
{
};

// src: PC_PDB_2019 (NiPointer<Actor>)
// Holds the pointer only: the reference it stands for is dropped by the caller.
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

// src: PC_PDB_2019 (CombatHandlePtr<Actor>: a cached pointer and a handle; the handle is only used when no pointer
// is cached)
template <class T>
class CombatHandlePtr
{
public:
    T* pObject;                         // 00
    BSPointerHandle<T> hObject;         // 08
};

// src: PC_PDB_2019 (CombatHandlePtrProxy<Actor>: the looked-up object at 00, the object it stands for at 08)
template <class T>
class CombatHandlePtrProxy
{
public:
    NiPointer<T> spObject;              // 00
    T* pObject;                         // 08
};

// src: reasoned name (the address of an object, also of a temporary)
template <class T>
inline const T* AddressOf(const T& arObject)
{
    return &arObject;
}

// src: reasoned name (the clock the combat timers are measured against)
extern float DAT_145ac7a08;

// src: PC_PDB_2019 (AITimer; 8 bytes)
// src: reasoned name (the two times the timer keeps)
class AITimer
{
public:
    // src: reasoned name (the time since the start has reached the target time)
    bool IsExpired() const { return DAT_145ac7a08 - fStartTime >= fTargetTime; }

    float fStartTime;           // 00
    float fTargetTime;          // 04
};

// src: PC_PDB_2019 (CombatBlackboardKey<AITimer>)
template <class T>
class CombatBlackboardKey
{
};

// src: PC_PDB_2019 (CombatBlackboard)
class CombatBlackboard
{
public:
    template <class T>
    T GetValue(const CombatBlackboardKey<T>& arKey) const;
};

// src: PC_PDB_2019 0x1409baf30
template <>
AITimer CombatBlackboard::GetValue<AITimer>(const CombatBlackboardKey<AITimer>& arKey) const;

// src: reasoned name (the blackboard key of the timer that spaces out the casts)
extern CombatBlackboardKey<AITimer> DAT_145ad7af0;

// src: PC_PDB_2019 (CombatController; its blackboard at 58)
class CombatController
{
public:
    uint64_t unk00;                         // 00
    uint64_t unk08;                         // 08
    uint64_t unk10;                         // 10
    uint64_t unk18;                         // 18
    uint64_t unk20;                         // 20
    uint64_t unk28;                         // 28
    uint64_t unk30;                         // 30
    uint64_t unk38;                         // 38
    void* pCombatGroup;                     // 40
    void* pCombatState;                     // 48
    void* pCombatInventory;                 // 50
    CombatBlackboard* pCombatBlackboard;    // 58
};

// src: PC_PDB_2019 (EffectItem)
// src: modding-community layout (magnitude, area and duration, then the effect setting at 10)
class EffectItem
{
public:
    float fMagnitude;                   // 00
    uint32_t uiArea;                    // 04
    uint32_t uiDuration;                // 08
    EffectSetting* pEffectSetting;      // 10
};

// src: PC_PDB_2019 (CombatInventoryItemMagic)
// src: reasoned layout (the effect of the spell at 38)
class CombatInventoryItemMagic
{
public:
    virtual ~CombatInventoryItemMagic();

    uint64_t unk08;                     // 08
    uint64_t unk10;                     // 10
    uint64_t unk18;                     // 18
    uint64_t unk20;                     // 20
    uint64_t unk28;                     // 28
    uint64_t unk30;                     // 30
    EffectItem* pEffect;                // 38
};

// src: PC_PDB_2019 (CombatMagicCaster: its CombatFormObject base, a counted object, is at 0)
// src: RTTI (the virtual functions: CheckStartCast in slot 6)
class CombatMagicCaster
{
public:
    virtual ~CombatMagicCaster();                                               // 00
    virtual void unk08();                                                       // 08
    virtual void unk10();                                                       // 10
    virtual void unk18();                                                       // 18
    virtual void unk20();                                                       // 20
    virtual void unk28();                                                       // 28
    virtual bool CheckStartCast(const CombatController* apCombatController);   // 30
    virtual void unk38();                                                       // 38
    virtual void unk40();                                                       // 40
    virtual void unk48();                                                       // 48
    // src: reasoned name (the actor the caster aims its spell at)
    virtual CombatHandlePtr<Actor> GetTarget(const CombatController* apCombatController) const;   // 50

protected:
    bool CheckCost(const CombatController* apCombatController) const;          // src: PC_PDB_2019 0x141054cc0
    bool CheckTargetValid(const CombatController* apCombatController) const;   // src: PC_PDB_2019 0x141054de0
    bool CheckAlreadyCast(const CombatController* apCombatController) const;   // src: PC_PDB_2019 0x141054e80

    long m_uiRefCount;                          // 08
    CombatInventoryItemMagic* pMagicItem;       // 10
    void* pMagic;                               // 18
};

// src: PC_PDB_2019 (AITimeStamp)
class AITimeStamp
{
public:
    float fTime;                // 00
};

// src: PC_PDB_2019 (CombatMagicCasterRestore; 0x30 bytes)
class CombatMagicCasterRestore : public CombatMagicCaster
{
public:
    virtual bool CheckStartCast(const CombatController* apCombatController);

    // src: PC_PDB_2019 0x1410563d0
    static bool CheckRestoreTarget(const CombatController* apCombatController, Actor* apTarget,
        const EffectSetting& arEffectSetting, const ActorValueInfo* apActorValue, bool abCheckMagnitude);

    AITimeStamp fCastStartTimeStamp;        // 20
    float fTotalMagnitude;                  // 24
    const ActorValueInfo* pActorValue;      // 28
};

// src: PC_PDB_2019 0x1410560a0
bool CombatMagicCasterRestore::CheckStartCast(const CombatController* apCombatController)
{
    // Q14: one result local and one return; with an early return of the result and a separate return of false,
    // the release loads the virtual table into rdx instead of rax.
    bool bResult = false;
    // Cast only when the wait since the last cast is over, the cost can be paid, the spell is not already
    // working and the target is valid.
    if (apCombatController->pCombatBlackboard->GetValue<AITimer>(DAT_145ad7af0).IsExpired() &&
        CheckCost(apCombatController) &&
        !CheckAlreadyCast(apCombatController) &&
        CheckTargetValid(apCombatController))
    {
        // Q14: the target is read through a pointer to the returned value; read from a named copy, the handle
        // and the cached pointer are addressed through the stack and the code is 5 bytes longer.
        const CombatHandlePtr<Actor>* pTargetPtr = AddressOf(GetTarget(apCombatController));
        // The target is looked up by its handle when it has one, else the cached pointer is used.
        // Q14: the looked-up pointer is also kept in a plain local that is released by hand; released through the
        // proxy's own pointer, that pointer is zeroed and reloaded through the stack.
        Actor* pLookedUp = 0;
        CombatHandlePtrProxy<Actor> sptarget;
        if (pTargetPtr->hObject.m_handle.m_handle) {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(pTargetPtr->hObject,
                sptarget.spObject);
            pLookedUp = sptarget.spObject;
            sptarget.pObject = pLookedUp;
        } else {
            sptarget.pObject = pTargetPtr->pObject;
        }
        Actor* pTarget = sptarget.pObject;
        // Q14: the effect setting is read into a local before the call; passed as an argument expression, its
        // loads take other registers.
        const EffectSetting* pEffectSetting = pMagicItem->pEffect->pEffectSetting;
        // See whether the target needs the restore.
        bResult = CheckRestoreTarget(apCombatController, pTarget, *pEffectSetting, pActorValue, false);
        // Drop the reference the lookup added.
        if (pLookedUp)
            pLookedUp->DecRefCount();
    }
    return bResult;
}
}   // namespace f4m_1410560a0

// @f4 0x1410562e0
namespace f4m_1410562e0 {
extern float DAT_145ac7a08;

struct Actor_1410562e0
{
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual void V8();
    virtual void V9();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual void V15();
    virtual void V16();
    virtual void V17();
    virtual void V18();
    virtual void V19();
    virtual void V20();
    virtual void V21();
    virtual void V22();
    virtual void V23();
    virtual void V24();
    virtual void V25();
    virtual void V26();
    virtual void V27();
    virtual void V28();
    virtual void V29();
    virtual void V30();
    virtual void V31();
    virtual void V32();
    virtual void V33();
    virtual void V34();
    virtual void V35();
    virtual void V36();
    virtual void V37();
    virtual void V38();
    virtual void V39();
    virtual void V40();
    virtual void V41();
    virtual void V42();
    virtual void V43();
    virtual void V44();
    virtual void V45();
    virtual void V46();
    virtual void V47();
    virtual void V48();
    virtual void V49();
    virtual void V50();
    virtual void V51();
    virtual void V52();
    virtual void V53();
    virtual void V54();
    virtual void V55();
    virtual void V56();
    virtual void V57();
    virtual void V58();
    virtual void V59();
    virtual void V60();
    virtual void V61();
    virtual void V62();
    virtual void V63();
    virtual void V64();
    virtual void V65();
    virtual void V66();
    virtual void V67();
    virtual void V68();
    virtual void V69();
    virtual void V70();
    virtual void V71();
    virtual void V72();
    virtual void V73();
    virtual void V74();
    virtual void V75();
    virtual void V76();
    virtual void V77();
    virtual void V78();
    virtual void V79();
    virtual void V80();
    virtual void V81();
    virtual void V82();
    virtual void V83();
    virtual void V84();
    virtual void V85();
    virtual void V86();
    virtual void V87();
    virtual void V88();
    virtual void V89();
    virtual void V90();
    virtual void V91();
    virtual void V92();
    virtual void V93();
    virtual void V94();
    virtual void V95();
    virtual void V96();
    virtual void V97();
    virtual void V98();
    virtual void V99();
    virtual void V100();
    virtual void V101();
    virtual void V102();
    virtual void V103();
    virtual void V104();
    virtual int GetState();
};

struct Config_1410562e0
{
    char pad[0x44];
    float delay;            // 0x44
};

struct CombatMagicCasterRestore_1410562e0
{
    virtual void Pad0();
    char pad08[8];
    Config_1410562e0* config;       // 0x10
    Actor_1410562e0* actor;         // 0x18
    uint32_t timer;                 // 0x20
    float elapsed;                  // 0x24

    void FUN_1410562e0(void* context);
};

void FUN_141056720(CombatMagicCasterRestore_1410562e0* self, void* context, float value);

void CombatMagicCasterRestore_1410562e0::FUN_1410562e0(void* context)
{
    union { float f; uint32_t u; } start;
    start.f = DAT_145ac7a08;
    timer = start.u;
    if (actor->GetState() != 2)
    {
        elapsed = config->delay + elapsed;
        FUN_141056720(this, context, 0.0f);
    }
}
}   // namespace f4m_1410562e0

// @f4 0x141056520
namespace f4m_141056520 {
extern "C" float FUN_14123db00(void* self);
extern "C" void FUN_1409bb070(void* self, void* a, void* b);
extern "C" float DAT_145ac7a08;
extern "C" char DAT_145ad7af0;

struct Cls_141056520 {
    uint8_t unk00[0x58];
    void* field58;
};

struct Cls_141056520_arg {
    uint8_t unk00[0x38];
    void* field38;
};

extern "C" void FUN_141056520(Cls_141056520* self, Cls_141056520_arg* arg)
{
    void* rax = arg->field38;
    void* rdx = *reinterpret_cast<void**>(static_cast<uint8_t*>(rax) + 0x10);
    void* rcx = *reinterpret_cast<void**>(static_cast<uint8_t*>(rdx) + 0xd8);
    float xmm0 = FUN_14123db00(rcx);
    float buf[2];
    buf[0] = DAT_145ac7a08;
    buf[1] = xmm0;
    FUN_1409bb070(self->field58, &DAT_145ad7af0, buf);
}
}   // namespace f4m_141056520

// @f4 0x141056580
namespace f4m_141056580 {
// src: reasoned layout from these functions: the save buffer (data at +8, capacity at +0x10, size at +0x14)
struct CasterRestoreSaveBuffer {
    void* vtable;
    char* data;         // 08
    uint32_t capacity;  // 10
    uint32_t size;      // 14
};

void FUN_140d0a110(CasterRestoreSaveBuffer* buffer, uint32_t size);  // grows the buffer to at least the size

// src: reasoned name: appends one value to the buffer, growing it first when needed
template <class T>
inline void CasterRestoreWrite(CasterRestoreSaveBuffer* buffer, T value)
{
    uint32_t size = buffer->size + sizeof(T);
    if (size > buffer->capacity) {
        FUN_140d0a110(buffer, size);
    }
    *reinterpret_cast<T*>(buffer->data + buffer->size) = value;
    buffer->size = size;
}

void FUN_14108bad0(CasterRestoreSaveBuffer* buffer, void* object);       // writes a combat object reference
void FUN_140e8f180(void* value, CasterRestoreSaveBuffer* buffer);         // saves the member at +0x20
void FUN_140d09aa0(CasterRestoreSaveBuffer* buffer, void* form, int unk);  // writes a form reference

// src: RTTI (.?AVCombatMagicCasterRestore@@, a CombatMagicCaster); fields from this function
struct CombatMagicCasterRestoreSaveView {
    void* vtable;
    void* unk08;
    void* unk10;         // 10
    void* unk18;
    uint32_t unk20;      // 20
    float unk24;         // 24
    void* unk28;         // 28
};

void FUN_14108be40(CombatMagicCasterRestoreSaveView* caster, CasterRestoreSaveBuffer* buffer);  // CombatObject's save

// src: RTTI (slot 3 of CombatMagicCasterRestore's vtable); the function's name is not known. Saves the base object,
// the object at +0x10, the member at +0x20, the float at +0x24 and the form at +0x28.
void FUN_141056580(CombatMagicCasterRestoreSaveView* caster, CasterRestoreSaveBuffer* buffer)
{
    FUN_14108be40(caster, buffer);
    FUN_14108bad0(buffer, caster->unk10);
    FUN_140e8f180(&caster->unk20, buffer);
    CasterRestoreWrite(buffer, caster->unk24);
    FUN_140d09aa0(buffer, caster->unk28, 0);
}
}   // namespace f4m_141056580

// @f4 0x141056610
namespace f4m_141056610 {
class CasterRestoreLoadBuffer;

class ActorValueInfo : public TESForm {
};

// src: modding community (NiRefObject: vtable, then the reference count at +8; slot 1 deletes the object)
class CasterRestoreCaster {
public:
    virtual void v00();
    virtual void DeleteThis();
    virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05(); virtual void v06();
    virtual void v07(); virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16();
    virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21();
    virtual void* v22();   // slot 22: the value stored at +0x18
    volatile long refCount;  // 08
};

// src: modding community (NiPointer: holds one reference)
struct CasterRestorePointer {
    CasterRestoreCaster* object;
    CasterRestorePointer& operator=(CasterRestoreCaster* other) throw()
    {
        CasterRestoreCaster* old = object;
        if (old != other) {
            if (other) {
                _InterlockedIncrement(&other->refCount);
            }
            object = other;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                old->DeleteThis();
            }
        }
        return *this;
    }
};

CasterRestoreCaster* FUN_14108b010(CasterRestoreLoadBuffer* buffer);                                     // reads a caster
void FUN_140d06bc0(CasterRestoreLoadBuffer* buffer, uint32_t* formID);                                   // reads a form ID
void FUN_140d06e20(CasterRestoreLoadBuffer* buffer, void* data, uint32_t size, uint32_t elementSize);    // reads raw bytes
TESForm* FUN_140152c90(uint32_t formID);                                                                 // TESForm::GetFormByID (modding-community name)

// src: RTTI (.?AVCombatMagicCasterRestore@@, a CombatMagicCaster); fields from this function
struct CasterRestoreLoadView {
    uint8_t unk00[0x10];
    CasterRestorePointer unk10;   // 10
    void* unk18;                  // 18
    uint8_t unk20[4];             // 20
    uint32_t unk24;               // 24
    ActorValueInfo* unk28;        // 28
};

void FUN_14108b4b0(CasterRestoreLoadView* caster, CasterRestoreLoadBuffer* buffer);  // the base class's load
void FUN_140e8f200(void* value, CasterRestoreLoadBuffer* buffer);                    // loads the member at +0x20

// src: RTTI (slot 4 of CombatMagicCasterRestore's vtable); the function's name is not known. Loads the base, the
// caster at +0x10 (and the value its slot 22 gives, at +0x18), the member at +0x20, the field at +0x24 and the
// actor value at +0x28 (read as a form ID).
void FUN_141056610(CasterRestoreLoadView* restore, CasterRestoreLoadBuffer* buffer)
{
    FUN_14108b4b0(restore, buffer);
    restore->unk10 = FUN_14108b010(buffer);
    restore->unk18 = restore->unk10.object->v22();
    FUN_140e8f200(restore->unk20, buffer);
    FUN_140d06e20(buffer, &restore->unk24, 4, 4);
    uint32_t formID = 0;
    FUN_140d06bc0(buffer, &formID);
    restore->unk28 = dynamic_cast<ActorValueInfo*>(FUN_140152c90(formID));
}
}   // namespace f4m_141056610

// @f4 0x1410566e0
namespace f4m_1410566e0 {
extern uint32_t DAT_145ad80c4, DAT_145ad80c0;
extern const char DAT_142d5d1d8[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatMagicCasterRestore; caches the registered type ID.
uint32_t FUN_1410566e0() {
    if (!(DAT_145ad80c4 & 1)) {
        DAT_145ad80c4 |= 1;
        return DAT_145ad80c0 = FUN_14108a550(DAT_142d5d1d8);
    }
    return DAT_145ad80c0;
}
}   // namespace f4m_1410566e0

// @f4 0x141056940
namespace f4m_141056940 {
extern float DAT_143721d58;

struct Object
{
    uint8_t pad0[0x10];
    void* field;
};

struct NestedObject
{
    uint8_t pad0[0x40];
    float field;
};

int FUN_141056940(Object* apObject)
{
    NestedObject* pNestedObject = static_cast<NestedObject*>(apObject->field);
    if (DAT_143721d58 > pNestedObject->field)
    {
        return 5;
    }
    return 4;
}
}   // namespace f4m_141056940

// @f4 0x141056c10
namespace f4m_141056c10 {
struct Arg1;
struct Local10;

struct Arg1
{
	char pad00[0x58];
	unsigned __int64 u58;
};

struct Local10
{
	float f0;
	float f4;
};

extern float DAT_145ac7a08;
extern char DAT_145ad7b00[];
void FUN_1409bb070(unsigned __int64, void*, void*);

void FUN_141056c10(void*, Arg1* apArg1)
{
	Local10 kLocal10;
	unsigned __int64 v0 = apArg1->u58;
	float v1 = DAT_145ac7a08;
	kLocal10.f0 = v1;
	kLocal10.f4 = 30.0f;
	FUN_1409bb070(v0, DAT_145ad7b00, &kLocal10);
}
}   // namespace f4m_141056c10

// @f4 0x141056c50
namespace f4m_141056c50 {
extern uint32_t DAT_145ad80cc, DAT_145ad80c8;
extern const char DAT_142d5d278[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatMagicCasterSummon; caches the registered type ID.
uint32_t FUN_141056c50() {
    if (!(DAT_145ad80cc & 1)) {
        DAT_145ad80cc |= 1;
        return DAT_145ad80c8 = FUN_14108a550(DAT_142d5d278);
    }
    return DAT_145ad80c8;
}
}   // namespace f4m_141056c50

// @f4 0x141056cb0
namespace f4m_141056cb0 {
extern float DAT_143721d58;

struct Object
{
    uint8_t pad0[0x10];
    void* field;
};

struct NestedObject
{
    uint8_t pad0[0x40];
    float field;
};

int FUN_141056cb0(Object* apObject)
{
    NestedObject* pNestedObject = static_cast<NestedObject*>(apObject->field);
    if (DAT_143721d58 > pNestedObject->field)
    {
        return 5;
    }
    return 4;
}
}   // namespace f4m_141056cb0

// @f4 0x141056cd0
namespace f4m_141056cd0 {
struct TimeRange {
    float start;
    float duration;
};

struct TimerKey;
extern TimerKey DAT_145ad7b10;
extern float DAT_145ac7a08;

struct TimerList {
    TimeRange* FUN_1409baf30(TimeRange* out, const TimerKey& key);
};

struct Timed {
    bool FUN_14089e260();
    bool FUN_141056cd0(void* unused);

    uint8_t unk00[0x58];
    TimerList* timers;
};

// Returns whether the timer has expired.
bool Timed::FUN_141056cd0(void* unused) {
    if (!FUN_14089e260()) {
        TimeRange range;
        const TimeRange* current = timers->FUN_1409baf30(&range, DAT_145ad7b10);
        if (DAT_145ac7a08 - current->start >= current->duration) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_141056cd0

// @f4 0x141056d20
namespace f4m_141056d20 {
class CombatBlackboard;
class CombatController;
class MagicItem;

class AITimer {
public:
    float fStartTime;
    float fTimer;

    bool IsFinished() const;
};

extern float DAT_145ac7a08;

inline bool AITimer::IsFinished() const {
    return (DAT_145ac7a08 - fStartTime) >= fTimer;
}

template <class T>
class CombatBlackboardKey {
public:
    uint32_t uiKey;
};

extern CombatBlackboardKey<AITimer> DAT_145ad7b10;

class CombatBlackboard {
public:
    template <class T>
    T GetValue(const CombatBlackboardKey<T>& arKey) const;
};

class CombatEventSource {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

class CombatController : public CombatEventSource {
public:
    void* pCombatGroup;
    void* pCombatState;
    void* pCombatInventory;
    CombatBlackboard* pCombatBlackboard;
};

struct StaggerTargetFilter {
};

extern bool FUN_14105a940(const CombatController* apCombatController,
                          const MagicItem* apMagicItem,
                          const StaggerTargetFilter& arFilter);

class CombatMagicCaster {
public:
    virtual ~CombatMagicCaster();

protected:
    bool CheckCost(const CombatController* apCombatController) const;
    bool CheckAlreadyCast(const CombatController* apCombatController) const;

    uint64_t unk08;
    MagicItem* pMagicItem;
    uint64_t unk18;
};

class CombatMagicCasterStagger : public CombatMagicCaster {
public:
    virtual bool CheckStartCast(const CombatController* apCombatController);
};

// src: PC_PDB_2019 0x141056d20
bool CombatMagicCasterStagger::CheckStartCast(const CombatController* apCombatController) {
    bool bResult = false;
    if (apCombatController->pCombatBlackboard->GetValue(DAT_145ad7b10).IsFinished() &&
        CheckCost(apCombatController) &&
        !CheckAlreadyCast(apCombatController)) {
        if (FUN_14105a940(apCombatController, pMagicItem, StaggerTargetFilter())) {
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_141056d20

// @f4 0x141056dd0
namespace f4m_141056dd0 {
// The engine's type-cast helper: the address of a type-id field is resolved to
// an intrusive reference-counted object, which is written through out.
// src: RTTI (call site and type-id layout)
extern void FUN_140023870(const uint32_t* typeId, struct CountedObject** out);

// The counted part of an engine object.  Its second virtual slot releases the
// object when the low ten bits of the count reach zero.  src: RTTI (vtable)
struct RefCounted
{
    virtual void slot00() {}
    virtual void release() {}
    volatile long refCount; // +0x08
};

// An engine object with the counted header embedded at +0x20.  src: RTTI
struct CountedObject
{
    uint64_t unk00, unk08, unk10, unk18;
    RefCounted header; // +0x20
    uint8_t pad[0x104];
    uint32_t flags;
};

// The descriptor returned by the caster lookup.  src: reasoned name
struct CasterLookup
{
    CountedObject* object; // +0x00
    uint32_t typeId;       // +0x08
};

// The lookup output the virtual call fills.  src: reasoned name
struct LookupOutput
{
    uint64_t value;
};

// Locals grouped for the lookup.  src: reasoned name
struct CallLocals
{
    CountedObject* counted; // +0x00
    CountedObject* target;  // +0x08
    LookupOutput output;    // +0x10
};

// The virtual table of the caster.  src: RTTI
struct CasterVTable
{
    void (*vf00)(void*);
    void (*vf01)(void*);
    void (*vf02)(void*);
    void (*vf03)(void*);
    void (*vf04)(void*);
    void (*vf05)(void*);
    void (*vf06)(void*);
    void (*vf07)(void*);
    void (*vf08)(void*);
    void (*vf09)(void*);
    CasterLookup* (*getLookup)(void* self, LookupOutput* out, void* arg); // +0x50
};

// A magic caster whose first word is its virtual table.  src: reasoned name
struct MagicCaster
{
    CasterVTable* vtable;
};

// CombatMagicCasterStagger, virtual function slot 7.  src: RTTI + owner
bool CombatMagicCasterStagger_IsStaggered(MagicCaster* self, void* arg)
{
    CallLocals locals;
    bool result = false;
    CasterLookup* lookup = self->vtable->getLookup(self, &locals.output, arg);

    locals.counted = nullptr;
    uint32_t typeId = lookup->typeId;
    if (typeId != 0)
    {
        FUN_140023870(&lookup->typeId, &locals.counted);
        locals.target = locals.counted;
    }
    else
    {
        locals.target = lookup->object;
    }

    if (locals.target == nullptr || ((uint8_t)(locals.target->flags >> 9) & 1))
        result = true;

    if (locals.counted != nullptr)
    {
        RefCounted* header = &locals.counted->header;
        long remaining = _InterlockedDecrement(&header->refCount);
        if ((remaining & 0x3ff) == 0)
            header->release();
    }
    return result;
}
}   // namespace f4m_141056dd0

// @f4 0x141056e60
namespace f4m_141056e60 {
float FUN_141b12e50(float minimum, float maximum);
void FUN_1409bb070(void* graph, const void* variable, const float* values);

extern float DAT_143722088;
extern float DAT_1437220a0;
extern float DAT_145ac7a08;
extern char DAT_145ad7b10;

struct CombatActorState {
    uint64_t unk00;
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
    void* graph;
};

// The stagger reaction of a combat magic caster.  src: RTTI
class CombatMagicCasterStagger {
public:
    void FUN_141056e60(CombatActorState* state);
};

// Picks a random stagger strength and sends it with the fixed direction to the actor's graph.
void CombatMagicCasterStagger::FUN_141056e60(CombatActorState* state) {
    float strength = FUN_141b12e50(DAT_143722088, DAT_1437220a0);
    float values[2] = { DAT_145ac7a08, strength };
    FUN_1409bb070(state->graph, &DAT_145ad7b10, values);
}
}   // namespace f4m_141056e60

// @f4 0x141056ec0
namespace f4m_141056ec0 {
extern uint32_t DAT_145ad80d4, DAT_145ad80d0;
extern const char DAT_142d5d308[];
uint32_t FUN_14108a550(const char* typeName);

// src: string CombatMagicCasterStagger; caches the registered type ID.
uint32_t FUN_141056ec0() {
    if (!(DAT_145ad80d4 & 1)) {
        DAT_145ad80d4 |= 1;
        return DAT_145ad80d0 = FUN_14108a550(DAT_142d5d308);
    }
    return DAT_145ad80d0;
}
}   // namespace f4m_141056ec0

// @f4 0x141056f00
namespace f4m_141056f00 {
class CombatMagicCasterDisarm;

unsigned int FUN_141056f00(const CombatMagicCasterDisarm*)
{
    return 0x4u;
}
}   // namespace f4m_141056f00

// @f4 0x141056f10
namespace f4m_141056f10 {
class HandleManager;
class BSHandleRefObject : public NiRefObject {
public:
  void Release() throw() {
    if (!(_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) &
          0x3ff))
      DeleteThis();
  }
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() throw() : ptr(0) {}

  ~NiPointer() throw() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) throw() {
    if (ptr != value) {
      T *old = ptr;
      if (value)
        value->IncRefCount();
      ptr = value;
      if (old)
        old->Release();
    }
  }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};

template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits = 0) throw() { this->value = bits; }
  BSPointerHandle(const BSPointerHandle &h) throw() { this->value = h.value; }
  const unsigned *Raw() const { return &this->value; }
};

struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
};
class Actor : public TESObjectREFR {
public:
  bool CanBeDisarmed() const throw();
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  // @f4-second-body 0x140023870
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = DAT_1438cd030[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->m_uiRefCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
extern const ActorHandle DAT_1438cce04;

struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, ActorHandle h) throw()
      : direct(ptr), handle(ptr ? DAT_1438cce04 : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  ~ActorRef() throw() {}
  explicit ActorRef(const ActorSource &source) throw() {
    if (source.handle.value) {
      ActorManager::GetSmartPointer(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};

extern float DAT_145ac7a08;
class AITimer {
public:
  float fStartTime, fTargetTime;
  bool IsExpired() const throw() {
    return DAT_145ac7a08 - fStartTime >= fTargetTime;
  }
};
template <class T> class CombatBlackboardKey;
class CombatBlackboard {
public:
  template <class T>
  T GetValue(const CombatBlackboardKey<T> &arKey) const throw();
};
extern const CombatBlackboardKey<AITimer> DAT_145ad7b20;

struct CombatInventory {
  char inventoryState[0x1c4];
  float fEffectiveDistanceMin;
};
extern float FUN_1410b83e0(Actor *, TESObjectREFR *) throw();
extern float DAT_1437220b8;
class CombatController {
public:
  char state[0x50];
  CombatInventory *pCombatInventory;
  CombatBlackboard *pBlackboard; // 58
  char state2[0x8];
  unsigned hAttacker, hTarget; // 68
  char actorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget; // 178
  ActorSource Attacker() const throw() {
    return ActorSource(spCachedAttacker, ActorHandle(hAttacker));
  }
  ActorSource Target() const throw() {
    return ActorSource(spCachedTarget, ActorHandle(hTarget));
  }
  bool IsFleeing() const throw();
};

class MagicItem {
public:
  struct Methods {
    void *magicItemMethods[107];
    int (*GetDelivery)(const MagicItem *) throw();
  } *methods;
  int GetDelivery() const throw() { return methods->GetDelivery(this); }
};
class CombatInventoryItemMagic {
public:
  struct Methods {
    void *inventoryItemMethods[22];
    MagicItem *(*GetMagicItem)(const CombatInventoryItemMagic *) throw();
  } *methods;
  MagicItem *GetMagicItem() const throw() {
    return methods->GetMagicItem(this);
  }
};

class CombatMagicCaster {
protected:
  static bool CheckCost(const CombatController *apCombatController,
                        const CombatInventoryItemMagic *apMagicItem) throw();
  static bool
  CheckTargetValid(const CombatController *apCombatController, Actor *apTarget,
                   const CombatInventoryItemMagic *apMagicItem) throw();
};
class CombatMagicCasterDisarm : public CombatMagicCaster {
public:
  static bool
  CheckShouldEquip(const CombatController *apCombatController,
                   const CombatInventoryItemMagic *apMagicItem) throw();
};

// src: PC_PDB_2019 0x141056f10
bool CombatMagicCasterDisarm::CheckShouldEquip(
    const CombatController *apCombatController,
    const CombatInventoryItemMagic *apMagicItem) throw() {
  bool result = false;
  if (!apCombatController->IsFleeing() &&
      apCombatController->pBlackboard->GetValue(DAT_145ad7b20).IsExpired()) {
    ActorSource target = apMagicItem->GetMagicItem()->GetDelivery() == 0
                             ? apCombatController->Attacker()
                             : apCombatController->Target();
    ActorRef sptarget(target);
    if (sptarget.actor && sptarget.actor->CanBeDisarmed()) {
      ActorRef spattacker(apCombatController->Attacker());
      if (CheckCost(apCombatController, apMagicItem) &&
          CheckTargetValid(apCombatController, sptarget.actor, apMagicItem)) {
        float range = FUN_1410b83e0(sptarget.actor, spattacker.actor);
        if (range + DAT_1437220b8 >
            apCombatController->pCombatInventory->fEffectiveDistanceMin)
          result = true;
      }
    }
  }
  return result;
}
}   // namespace f4m_141056f10
