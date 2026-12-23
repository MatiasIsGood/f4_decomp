// src/f4staging/f4blk_140df0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <new>
#include "BSFixedString.h"

// @f4 0x140df9000
namespace f4m_140df9000 {
uint64_t FUN_140e923c0(uint64_t, uint64_t);
uint64_t FUN_140e92380(uint64_t);

void FUN_140df9000(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1 + 0x300);
    if (!(value131 == 0)) {
        const uint64_t value281 = *reinterpret_cast<const uint64_t*>(value131 + 0x58);
        if (!(value281 == 0)) {
            const uint32_t value371 = *reinterpret_cast<const uint32_t*>(arg2 + 0x16c);
            if (!((static_cast<uint8_t>((value371 >> 4)) & 1) == 0)) {
                FUN_140e92380(value281);
            }
            const uint32_t value551 = *reinterpret_cast<const uint32_t*>(arg2 + 0x16c);
            if (!((static_cast<uint8_t>((value551 >> 5)) & 1) == 0)) {
                const uint64_t value681 = *reinterpret_cast<const uint64_t*>(arg1 + 0x300);
                const uint64_t value781 = *reinterpret_cast<const uint64_t*>(value681 + 0x58);
                FUN_140e923c0(value781, arg2);
            }
        }
    }
}
}   // namespace f4m_140df9000

// @f4 0x140df9070
namespace f4m_140df9070 {
// src: PC_PDB_2019 0x140df9070

// Types this unit uses that the shared headers do not declare yet (standards Q5 debt).
struct TESFullName;
struct TESDescription;

// The form-state bits of TESForm::flags, read one at a time.
struct TESFormFlagBits {
    unsigned int bit0 : 5;
    unsigned int bit5 : 1;
    unsigned int bit6 : 1;
    unsigned int bit7 : 25;
};

// TESForm: the base of every plugin form.
class TESForm {
public:
    virtual ~TESForm();
    void* pStatic;
    union {
        unsigned int flags;
        TESFormFlagBits flagBits;
    };
    unsigned char formFlags;
    unsigned char unk15;
    unsigned char unk16;
    unsigned char unk17;
    unsigned int formID;
    unsigned int referenceID;
};

// An actor value and its metadata.  src: PC_PDB_2019 0x140df9070
class ActorValueInfo : public TESForm {
public:
    void* fullName_a;
    void* fullName_b;
    void* description_a;
    void* description_b;
    void* pModifiedCallback_a;
    void* pModifiedCallback_b;
    void* cFormEditorID_a;
    void* cFormEditorID_b;
    void* pDependentActorValues_a;
    void* pDependentActorValues_b;
    void* pDerivationFunction_a;
    void* pDerivationFunction_b;
    void* sEnumNames_a;
    void* sEnumNames_b;
    void* strAbbreviation;
    int iOldActorValue;
    unsigned int uFlags;
    int eAVType;
    unsigned int uiNumDependentActorValues;
    unsigned int uiEnumCount;
    int iFullCacheIndex;
    int iPermanentCacheIndex;
    float fDefaultValue;
    unsigned int uiSortIndex;
};

// One accumulated modifier on an actor value; the running total is the first member.
struct Modifiers {
    float fValue;
};

// ActorValueOwner: the interface an object implements so actors can read and write actor values
// through it.  src: PC_PDB_2019 0x140df9070
class ActorValueOwner {
public:
    virtual float GetFloat(const ActorValueInfo& arInfo) const;
    virtual int GetInt(const ActorValueInfo& arInfo) const;
    virtual bool GetBool(const ActorValueInfo& arInfo) const;
    virtual float GetCacheValue(const ActorValueInfo& arInfo) const;
};

// BSPointerHandleOwner: the handle a reference owns in the reference table.
class BSPointerHandleOwner {
public:
    virtual ~BSPointerHandleOwner();
    unsigned int hHandle;
    unsigned int unk0C;
};

// TESObjectREFR: a placed, movable form in the world. Only the bases this unit reaches through
// are modelled; the members past offset 96 are not touched here.
class TESReferenceOwner {
public:
    virtual ~TESReferenceOwner();
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
};

class TESObjectREFR : public TESForm, public BSPointerHandleOwner, public TESReferenceOwner, public ActorValueOwner {
public:
    void* hReference_a;
    void* hReference_b;
    void* pPersistable;
    void* pParentCell;
    void* position_a;
    void* position_b;
    void* position_c;
    void* angle_a;
    void* angle_b;
    void* angle_c;
    void* matrix_a;
    void* matrix_b;
    void* matrix_c;
    void* matrix_d;
    void* matrix_e;
    void* matrix_f;
    void* matrix_g;
    void* matrix_h;
    void* matrix_i;
    void* pWorldSpace;
    void* nodeName_a;
    void* nodeName_b;
};

// MagicTarget: the caster-facing half of an actor's magic.
class MagicTarget {
public:
    void* vtbl;
    void* unk08;
    void* unk10;
};

// ActorState: the shared state an actor and its reference share.
class ActorState {
public:
    void* vtbl;
    void* unk08;
};

// BSTEventSink: one link in a source's sink list.
template <class TEvent>
class BSTEventSink {
public:
    void* vtbl;
};

// BSTEventSource: the sink list an object fires events into.
template <class TEvent>
class BSTEventSource {
public:
    void* vtbl;
    void* pHead;
    void* pTail;
    void* pLock_a;
    void* pLock_b;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
};

// IPostAnimationChannelUpdateFunctor: callback into animation channel updates.
class IPostAnimationChannelUpdateFunctor {
public:
    void* vtbl;
};

// The events Actor subscribes to and fires.
struct BSMovementDataChangedEvent {
    void* unk00;
};
struct BSTransformDeltaEvent {
    void* unk00;
};
struct BSSubGraphActivationUpdate {
    void* unk00;
};
struct bhkCharacterMoveFinishEvent {
    void* unk00;
};
struct bhkNonSupportContactEvent {
    void* unk00;
};
struct bhkCharacterStateChangeEvent {
    void* unk00;
};
struct MovementMessageUpdateRequestImmediate {
    void* unk00;
};
struct ActorCPMEvent {
    void* unk00;
};
namespace PerkValueEvents {
struct PerkValueChangedEvent {
    void* unk00;
};
struct PerkEntryUpdatedEvent {
    void* unk00;
};
}  // namespace PerkValueEvents

// ActorValueStorage: the per-actor cache of actor values and their modifiers.
class ActorValueStorage {
public:
    void* unk000;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;

    const Modifiers* GetModifiers(const ActorValueInfo& arInfo) const;
};

// Actor: a living form that fights, talks and casts.  src: PC_PDB_2019 0x140df9070
class Actor : public TESObjectREFR,
              public MagicTarget,
              public ActorState,
              public BSTEventSink<BSMovementDataChangedEvent>,
              public BSTEventSink<BSTransformDeltaEvent>,
              public BSTEventSink<BSSubGraphActivationUpdate>,
              public BSTEventSink<bhkCharacterMoveFinishEvent>,
              public BSTEventSink<bhkNonSupportContactEvent>,
              public BSTEventSink<bhkCharacterStateChangeEvent>,
              public IPostAnimationChannelUpdateFunctor,
              public BSTEventSource<MovementMessageUpdateRequestImmediate>,
              public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>,
              public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>,
              public BSTEventSource<ActorCPMEvent> {
public:
    unsigned int m_uFlags;
    float fUpdateTargetTimer;
    float EditorLocCoord_x;
    float EditorLocCoord_y;
    float EditorLocCoord_z;
    float EditorLocRot_x;
    float EditorLocRot_y;
    float EditorLocRot_z;
    TESForm* pEditorLocForm;
    void* pEditorLocation;
    void* pCurrentProcess;
    void* pActorMover;
    void* pSpeakingAnimArchType;
    void* spMovementController;
    void* pInitialPackage;
    void* pCombatController;
    void* pVendorFaction;
    ActorValueStorage AVStorage;

private:
    float GetUncachedPermanentActorValue(const ActorValueInfo& arInfo) const;
};

// Actor::GetLocalModifiers is bound in the symbol map at 0x140df8ef0 under a decorated name
// (private, old mangling form) that this toolchain does not emit, so it is called through its
// placeholder name; the call passes 'this' in the first argument as a member call would.
extern Modifiers* FUN_140df8ef0(const Actor* pActor, const ActorValueInfo& arInfo);

float Actor::GetUncachedPermanentActorValue(const ActorValueInfo& arInfo) const {
    float fCacheValue = GetCacheValue(arInfo);
    const Modifiers* pModifiers = FUN_140df8ef0(this, arInfo);
    if (pModifiers == NULL) {
        pModifiers = AVStorage.GetModifiers(arInfo);
    }
    float fModifier = (pModifiers != NULL) ? pModifiers->fValue : 0.0f;
    return fModifier + fCacheValue;
}
}   // namespace f4m_140df9070

// @f4 0x140df9490
namespace f4m_140df9490 {
extern "C" void FUN_140df9500(void* self, void* a, float b, float c);

struct Cls_140df9490 {
    uint8_t unk00[0x58];
    void* vtable58;
};

extern "C" void FUN_140df9490(Cls_140df9490* self, void* a)
{
    void* vt = self->vtable58;
    float f0 = reinterpret_cast<float(__fastcall*)(void*)>(reinterpret_cast<void**>(vt)[2])(reinterpret_cast<char*>(self) + 0x58);
    void* vt2 = self->vtable58;
    float f1 = reinterpret_cast<float(__fastcall*)(void*, void*)>(reinterpret_cast<void**>(vt2)[1])(reinterpret_cast<char*>(self) + 0x58, a);
    FUN_140df9500(self, a, f0, f1 - f0);
}
}   // namespace f4m_140df9490

// @f4 0x140df9650
namespace f4m_140df9650 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140df9650(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_140df9650

// @f4 0x140df9680
namespace f4m_140df9680 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140df9680(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_140df9680

// @f4 0x140df96a0
namespace f4m_140df96a0 {
extern void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
extern void FUN_141b10d00(BSTArrayBase* base);
extern "C" int FUN_142936bcc(void (*function)());

// BSSpinLock as the event source declares it: both words are shared between threads.  src: modding community
struct EventSourceSpinLock {
    EventSourceSpinLock() : owningThread(0), lockCount(0) {}
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
};

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class BSTEventSource_140df96a0 {
public:
    BSTEventSource_140df96a0() : notifying(false) {}
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

extern uint32_t DAT_145ac6ff8;
extern BSTEventSource_140df96a0 DAT_145ac6fa0;
void FUN_142bde8b0();

// src: reasoned name (function-local static BSTEventSource<Event> singleton: guarded construction, atexit destructor)
BSTEventSource_140df96a0* GetEventSource_140df96a0()
{
    if (!(DAT_145ac6ff8 & 1)) {
        DAT_145ac6ff8 |= 1;
        DAT_145ac6fa0.BSTEventSource_140df96a0::BSTEventSource_140df96a0();
        FUN_142936bcc(FUN_142bde8b0);
    }
    return &DAT_145ac6fa0;
}
}   // namespace f4m_140df96a0

// @f4 0x140df9740
namespace f4m_140df9740 {
struct Manager;

// The scratch value the call fills in.  src: reasoned name
struct Scratch {
    void* value;
};

Manager* FUN_140df96a0();
void FUN_140dfbf60(Manager* manager, Scratch* scratch);

// Runs the step on the current manager.
void FUN_140df9740()
{
    Scratch scratch;
    FUN_140dfbf60(FUN_140df96a0(), &scratch);
}
}   // namespace f4m_140df9740

// @f4 0x140df9770
namespace f4m_140df9770 {
uint64_t FUN_14006b1f0();

void FUN_140df9770(int64_t argument1,int64_t argument2,char argument3)



{

  int64_t value1;

  int64_t value2;

  

  value1 = *(int64_t *)(argument1 + 0x300);

  if (value1 != 0) {

    value2 = FUN_14006b1f0();

    if (argument2 == *(int64_t *)(value2 + 0xd8)) {

      value1 = *(int64_t *)(value1 + 0x58);

      if (value1 != 0) {

        if (argument3 != '\0') {

          *(uint32_t *)(value1 + 0x2c) = *(uint32_t *)(value1 + 0x2c) | 0x200000;

          return;

        }

        *(uint32_t *)(value1 + 0x2c) = *(uint32_t *)(value1 + 0x2c) & 0xffdfffff;

        return;

      }

    }

    else {

      value2 = FUN_14006b1f0();

      if (argument2 == *(int64_t *)(value2 + 8)) {

        value1 = *(int64_t *)(value1 + 0x58);

        if (value1 != 0) {

          if (argument3 != '\0') {

            *(uint32_t *)(value1 + 0x2c) = *(uint32_t *)(value1 + 0x2c) | 0x400000;

            return;

          }

          *(uint32_t *)(value1 + 0x2c) = *(uint32_t *)(value1 + 0x2c) & 0xffbfffff;

          return;

        }

      }

      else {

        value2 = FUN_14006b1f0();

        if (argument2 == *(int64_t *)(value2 + 0x240)) {

          value1 = *(int64_t *)(value1 + 0x58);

          if (value1 != 0) {

            if (argument3 != '\0') {

              *(uint32_t *)(value1 + 0x2c) = *(uint32_t *)(value1 + 0x2c) | 0x800000;

              return;

            }

            *(uint32_t *)(value1 + 0x2c) = *(uint32_t *)(value1 + 0x2c) & 0xff7fffff;

            return;

          }

        }

        else {

          value2 = FUN_14006b1f0();

          if ((argument2 == *(int64_t *)(value2 + 0x1d0)) &&

             (value1 = *(int64_t *)(value1 + 0x58), value1 != 0)) {

            if (argument3 != '\0') {

              *(uint32_t *)(value1 + 0x2c) = *(uint32_t *)(value1 + 0x2c) | 0x1000000;

              return;

            }

            *(uint32_t *)(value1 + 0x2c) = *(uint32_t *)(value1 + 0x2c) & 0xfeffffff;

          }

        }

      }

    }

  }

  return;

}
}   // namespace f4m_140df9770

// @f4 0x140df98e0
namespace f4m_140df98e0 {
void FUN_141626a10(char*, char*, float);
extern char DAT_1458d5390[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140df98e0(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg1);
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>(arg0);
        float value3 = *reinterpret_cast<float*>(value2);
        FUN_141626a10(value1, DAT_1458d5390, value3);
    }
    return 1;
}
}   // namespace f4m_140df98e0

// @f4 0x140df9920
namespace f4m_140df9920 {
class Unknown140df9920Value;

// The value holder at 0x58 of the actor; the class is not identified yet.
class Unknown140df9920Values {
public:
    virtual void Unk00();
    virtual float Unk08(Unknown140df9920Value* value);
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30(int kind, Unknown140df9920Value* value, float amount);
};

// The block at 0x418 of the actor; the class is not identified yet.
class Unknown140df9920Data {
public:
    bool IsFlag19Set() const { return (unk1d8 >> 19) & 1; }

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
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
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
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint32_t unk1d8;
};

// The actor; the class is not identified yet.
class Unknown140df9920 {
public:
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
    Unknown140df9920Values unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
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
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t unk3b0;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t unk3d0;
    uint64_t unk3d8;
    uint64_t unk3e0;
    uint64_t unk3e8;
    uint64_t unk3f0;
    uint64_t unk3f8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    Unknown140df9920Data* unk418;
};

// The table of values returned by FUN_14006b1f0; the class is not identified yet.
class Unknown14006b1f0 {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Unknown140df9920Value* unk20;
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
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    Unknown140df9920Value* unk118;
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
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    Unknown140df9920Value* unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    Unknown140df9920Value* unk328;
    Unknown140df9920Value* unk330;
};

class Unknown1459dbd88;

Unknown14006b1f0* FUN_14006b1f0();
float FUN_140661380(Unknown140df9920* actor);
void FUN_140d78810(Unknown140df9920* actor);
void FUN_140ca6590(Unknown140df9920* actor, Unknown140df9920Value* value);
void FUN_1403f7040(Unknown140df9920* actor, Unknown1459dbd88* sound);
void FUN_1403f70e0(Unknown140df9920* actor, Unknown1459dbd88* sound);
void FUN_140d7e890(Unknown140df9920* actor);
void FUN_140d7eb20(Unknown140df9920* actor, bool flag);

extern Unknown140df9920* DAT_1459d6fd0;
extern bool DAT_143794548;
extern Unknown1459dbd88* DAT_1459dbd88;
extern Unknown1459dbd88* DAT_1459dbdc0;
extern Unknown1459dbd88* DAT_1459dbdf8;
extern Unknown1459dbd88* DAT_1459dbe30;

// Reacts to a change of one of the actor's values.
void FUN_140df9920(Unknown140df9920* actor, Unknown140df9920Value* value, bool changed)
{
    if (changed && actor) {
        bool depleted = !(actor->unk58.Unk08(value) > 0.0f);
        if (actor == DAT_1459d6fd0) {
            Unknown140df9920Value* current = FUN_14006b1f0()->unk20;
            Unknown140df9920Value* target = FUN_14006b1f0()->unk20;
            actor->unk58.Unk30(1, target, FUN_140661380(actor) - actor->unk58.Unk08(current));
            if (depleted && DAT_143794548 && !actor->unk418->IsFlag19Set()) {
                FUN_140ca6590(actor, value);
            }
        } else if (depleted && !actor->unk418->IsFlag19Set()) {
            if (value == FUN_14006b1f0()->unk1f8) {
                FUN_140d78810(actor);
            }
            FUN_140ca6590(actor, value);
        }
        Unknown1459dbd88* sound = nullptr;
        if (value == FUN_14006b1f0()->unk1f8) {
            sound = DAT_1459dbd88;
        } else if (value == FUN_14006b1f0()->unk118) {
            sound = DAT_1459dbdc0;
        } else if (value == FUN_14006b1f0()->unk328) {
            sound = DAT_1459dbdf8;
        } else if (value == FUN_14006b1f0()->unk330) {
            sound = DAT_1459dbe30;
        }
        if (sound) {
            if (depleted) {
                FUN_1403f7040(actor, sound);
            } else {
                FUN_1403f70e0(actor, sound);
            }
        }
        FUN_140d7e890(actor);
        FUN_140d7eb20(actor, false);
    }
}
}   // namespace f4m_140df9920

// @f4 0x140df9ae0
namespace f4m_140df9ae0 {
struct Actor;
struct BGSAction;

struct BGSKeyword;

struct ActorValueInfo;

struct ActionInputData { // ActionInput::Data  // src: PDB 1.10.155
    union {
        float fData;
        int iData;
        unsigned int uiData;
    };
};

struct ActionInput { // src: PDB 1.10.155
    void** vftable;
    void* spRef;
    void* spTargetRef;
    BGSAction* pAction;
    int ePriority;
    ActionInputData ActionData;
};

struct ActionOutput { // src: PDB 1.10.155
    BSFixedString AnimEvent;
    BSFixedString TargetAnimEvent;
    int iResult;
    void* pSequence;
    void* pAnimObjIdle;
    unsigned int uiSequenceIndex;
};

struct BGSActionData : ActionInput, ActionOutput { // src: PDB 1.10.155
    unsigned int uiFlags;
};

struct TESActionData : BGSActionData { // src: PDB 1.10.155
};

struct ActorState { // src: PDB 1.10.155
    union {
        struct {
            unsigned int nMoveMode : 14;
            unsigned int nFlyState : 3;
            unsigned int nLifeState : 4;
            unsigned int nKnockState : 4;
            unsigned int nMeleeAttackState : 3;
            unsigned int bTalkingToPlayer : 1;
            unsigned int bForceRun : 1;
            unsigned int bForceSneak : 1;
            unsigned int bHeadTracking : 1;
        };
        volatile unsigned int uFlags;
    };
};

struct IKeywordFormBaseVtbl {
    void* dtr;
    bool (*HasKeyword)(void* apSelf, const BGSKeyword* apKeyword, const void* apInstance);
};

struct ActorValueOwnerVtbl {
    void* dtr;
    float (*GetActorValue)(void* apSelf, const ActorValueInfo* apInfo);
};

struct ActorVtbl { // src: reasoned
    char pad0[0x600];
    bool (*IsDead)(Actor* apSelf, bool abIncludeDead);
};

struct Actor
{
    ActorVtbl* vtable;                      // 0x00
    char pad08[0x40];                       // 0x08
    void* pAnimationGraphManagerHolder;     // 0x48
    IKeywordFormBaseVtbl* pKeywordFormVtbl; // 0x50
    ActorValueOwnerVtbl* pValueOwnerVtbl;   // 0x58
    char pad60[0xd0];                       // 0x60
    ActorState State;                       // 0x130
};

struct ActorValue { // src: PDB 1.10.155
    char pad000[0x128];
    ActorValueInfo* pLEFT_MOBILITY_CONDITION;
    char pad130[0xd8];
    ActorValueInfo* pRIGHT_MOBILITY_CONDITION;
};

struct PlayerControls;

extern "C" {
extern const unsigned char DAT_142c4a270[];
extern const unsigned char DAT_142c4a2a8[];
extern const unsigned char DAT_1458d5360[];
extern Actor* DAT_1459d6fd0;
extern void* DAT_1459da218;
extern BGSKeyword* DAT_1459dbe68;
extern BGSKeyword* DAT_1459dbea0;
extern BGSKeyword* DAT_1459dbf10;
extern Actor* DAT_145aa4388;

ActorValue* FUN_14006b1f0();                             // ActorValue::QInstance  // src: PDB 1.10.155
void FUN_14016a880(ActionInput* pInput);                 // ActionInput::~ActionInput  // src: PDB 1.10.155
void FUN_14016a990(ActionInput* pInput, int ePriority, Actor* arRef, BGSAction* pAction, void* pTargetRef,
                   ActionInputData actionData);          // ActionInput::ActionInput  // src: PDB 1.10.155
void FUN_1403f7040(Actor* apActor, const BGSKeyword* apKeyword); // TESObjectREFR::AddKeyword  // src: PDB 1.10.155
void FUN_1403f70e0(Actor* apActor, const BGSKeyword* apKeyword); // TESObjectREFR::RemoveKeyword  // src: PDB 1.10.155
void FUN_14081d3d0(void* pManager, const BSFixedString* apName, bool abValue); // IAnimationGraphManagerHolder::SetGraphVariable  // src: PDB 1.10.155
void FUN_140d7e890(Actor* apActor);                      // Actor::HandleDefaultAnimationsSwitch  // src: PDB 1.10.155
void FUN_140d7eb20(Actor* apActor, bool abEquip);        // Actor::HandleItemEquip  // src: PDB 1.10.155
bool FUN_140d89d90(Actor* apActor);                      // Actor::IsKnockedOut  // src: PDB 1.10.155
bool FUN_140d89db0(Actor* apActor);                      // Actor::IsKnockedDown  // src: PDB 1.10.155
void FUN_140daeec0(Actor* apActor);                      // Actor::ClearPath  // src: PDB 1.10.155
void FUN_140db7dd0(Actor* apActor);                      // Actor::ForceUpdateCachedMovementType  // src: PDB 1.10.155
bool FUN_140db8460(Actor* apActor);                      // Actor::GetWantSprinting  // src: PDB 1.10.155
bool FUN_140df76c0(Actor* apActor);                      // Actor::GetMobilityCrippled  // src: PDB 1.10.155
void FUN_140eb9000(Actor* apActor);                      // PlayerCharacter::ToggleControllerSprint  // src: PDB 1.10.155
void FUN_140f42fe0(void* pControls, int aeAction, int aePriority); // PlayerControls::DoAction  // src: PDB 1.10.155
bool FUN_140f92190(Actor* apActor, TESActionData* pData, bool abForce); // BGSAnimationSystemUtils::RunActionOnActor  // src: PDB 1.10.155
void FUN_141b41ca0(BSFixedString* pString);              // BSFixedString::BSFixedString  // src: PDB 1.10.155
void FUN_141b41e60(BSFixedString* pString);              // BSFixedString::~BSFixedString  // src: PDB 1.10.155
}

// MobilityConditionModified  // src: PDB 1.10.155
void FUN_140df9ae0(Actor* apActor, const ActorValueInfo* arInfo, bool abCrippleStatusChanged)
{
    if (apActor == nullptr)
        return;

    if (!abCrippleStatusChanged)
        return;

    if (apActor->vtable->IsDead(apActor, true))
        return;

    if (apActor == DAT_1459d6fd0
        && FUN_140df76c0(DAT_145aa4388)
        && FUN_140db8460(DAT_145aa4388))
    {
        FUN_140f42fe0(DAT_1459da218, 0x37, 2);
        FUN_140eb9000(DAT_145aa4388);
    }

    const BGSKeyword* injuredKeywords[2];
    injuredKeywords[0] = DAT_1459dbe68;
    injuredKeywords[1] = DAT_1459dbea0;

    unsigned int injuredCount = 0;
    const BGSKeyword** ppKeyword = injuredKeywords;
    for (unsigned __int64 remaining = 2; remaining != 0; --remaining)
    {
        if (apActor->pKeywordFormVtbl->HasKeyword(&apActor->pKeywordFormVtbl, *ppKeyword, nullptr))
            ++injuredCount;
        ++ppKeyword;
    }

    const BGSKeyword* pMobilityKeyword = injuredKeywords[0];
    ActorValue* pValues = FUN_14006b1f0();
    if (arInfo != pValues->pRIGHT_MOBILITY_CONDITION)
    {
        pValues = FUN_14006b1f0();
        if (arInfo != pValues->pLEFT_MOBILITY_CONDITION)
            goto SetMovementState;
        pMobilityKeyword = injuredKeywords[1];
    }

    float fMobilityValue = 0.0f;
    if (pMobilityKeyword != nullptr)
    {
        if (!(apActor->pValueOwnerVtbl->GetActorValue(&apActor->pValueOwnerVtbl, arInfo) > fMobilityValue))
            FUN_1403f7040(apActor, pMobilityKeyword);
        else
            FUN_1403f70e0(apActor, pMobilityKeyword);
    }

SetMovementState:
    unsigned int healedCount = 0;
    ppKeyword = injuredKeywords;
    for (unsigned __int64 remaining = 2; remaining != 0; --remaining)
    {
        if (apActor->pKeywordFormVtbl->HasKeyword(&apActor->pKeywordFormVtbl, *ppKeyword, nullptr))
            ++healedCount;
        ++ppKeyword;
    }

    if (injuredCount < 2)
    {
        if (healedCount == 2)
        {
            if (apActor != DAT_1459d6fd0
                && !FUN_140d89d90(apActor)
                && apActor->State.nLifeState != 7)
            {
                FUN_140daeec0(apActor);
                apActor->State.uFlags &= 0xFEFFFFFF;
                apActor->State.uFlags |= 0xE00000;
            }
            FUN_14081d3d0(&apActor->pAnimationGraphManagerHolder,
                          (const BSFixedString*)DAT_1458d5360, false);
            goto UpdateAnimations;
        }
    }

    if (injuredCount == 2 && healedCount < 2)
    {
        if (apActor != DAT_1459d6fd0 && FUN_140d89db0(apActor))
            apActor->State.nKnockState = 0;
        FUN_14081d3d0(&apActor->pAnimationGraphManagerHolder,
                      (const BSFixedString*)DAT_1458d5360, true);

        ActionInputData actionData;
        actionData.fData = 0.0f;
        TESActionData action;
        FUN_14016a990(&action, 2, apActor, (BGSAction*)DAT_1459dbf10, nullptr, actionData);
        FUN_141b41ca0(&action.AnimEvent);
        FUN_141b41ca0(&action.TargetAnimEvent);
        action.pSequence = nullptr;
        action.pAnimObjIdle = nullptr;
        action.vftable = (void**)DAT_142c4a2a8;
        action.iResult = 0;
        action.uiSequenceIndex = 0;
        action.uiFlags = 0;
        FUN_140f92190(apActor, &action, false);
        action.vftable = (void**)DAT_142c4a270;
        FUN_141b41e60(&action.TargetAnimEvent);
        FUN_141b41e60(&action.AnimEvent);
        FUN_14016a880(&action);
    }

UpdateAnimations:
    FUN_140d7e890(apActor);
    FUN_140d7eb20(apActor, false);
    FUN_140db7dd0(apActor);
}
}   // namespace f4m_140df9ae0

// @f4 0x140df9e20
namespace f4m_140df9e20 {
class ActorValueInfo;
class PlayerCharacter;

// src: PC_PDB_2019 (ACTOR_VALUE_MODIFIER)
enum ACTOR_VALUE_MODIFIER
{
    ACTOR_VALUE_MODIFIER_PERMANENT = 0,
    ACTOR_VALUE_MODIFIER_TEMPORARY = 1,
    ACTOR_VALUE_MODIFIER_DAMAGE = 2
};

// src: PC_PDB_2019 (BSTSingletonImplicit<T>)
template <class T>
struct BSTSingletonImplicit
{
    static T& QInstance();
};

// src: PC_PDB_2019 (ActorValue, reduced: the actor value used here)
class ActorValue : public BSTSingletonImplicit<ActorValue>
{
public:
    char unk00[0x170];
    ActorValueInfo* Perception;             // 170
};

// src: PC_PDB_2019 (ActorValueOwner)
class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& arInfo);
    virtual float GetPermanentActorValue(const ActorValueInfo& arInfo);
    virtual float GetBaseActorValue(const ActorValueInfo& arInfo);
    virtual void SetBaseActorValue(const ActorValueInfo& arInfo, float afValue);
    virtual void ModBaseActorValue(const ActorValueInfo& arInfo, float afValue);
    virtual void ModActorValue(ACTOR_VALUE_MODIFIER aeModifier, const ActorValueInfo& arInfo, float afValue);
    virtual float GetModifier(ACTOR_VALUE_MODIFIER aeModifier, const ActorValueInfo& arInfo);
    virtual void RestoreActorValue(const ActorValueInfo& arInfo, float afValue);
};

// src: PC_PDB_2019 (Actor, reduced: the ActorValueOwner base at 0x58)
class Actor
{
public:
    char unk00[0x58];
    ActorValueOwner kAVOwner;               // 58
};

// src: PC_PDB_2019 (PlayerCharacter, reduced)
class PlayerCharacter : public Actor
{
public:
    void UpdateConcussionIMod(bool abEnable);
};

// The player character singleton.
extern PlayerCharacter* DAT_1459d6fd0;

namespace
{
    // src: PC_PDB_2019 0x140df9e20 (Game/AI/Actor_ActorValueOwner.cpp)
    // When the head is crippled or healed, damages perception down to nothing or restores what was taken, and updates
    // the player's concussion image space.
    void PerceptionConditionModified(Actor* apActor, bool abCrippleStatusChanged, float afNewValue)
    {
        if (abCrippleStatusChanged && apActor)
        {
            if (afNewValue > 0.0f)
            {
                const ActorValueInfo& kDamaged = *ActorValue::QInstance().Perception;
                const ActorValueInfo& kRestored = *ActorValue::QInstance().Perception;
                apActor->kAVOwner.RestoreActorValue(kRestored,
                    apActor->kAVOwner.GetModifier(ACTOR_VALUE_MODIFIER_DAMAGE, kDamaged) * -1.0f);
                if (apActor == DAT_1459d6fd0)
                    static_cast<PlayerCharacter*>(apActor)->UpdateConcussionIMod(false);
            }
            else
            {
                const ActorValueInfo& kPermanent = *ActorValue::QInstance().Perception;
                const ActorValueInfo& kDamaged = *ActorValue::QInstance().Perception;
                apActor->kAVOwner.ModActorValue(ACTOR_VALUE_MODIFIER_DAMAGE, kDamaged,
                    -apActor->kAVOwner.GetPermanentActorValue(kPermanent));
                if (apActor == DAT_1459d6fd0)
                    static_cast<PlayerCharacter*>(apActor)->UpdateConcussionIMod(true);
            }
        }
    }
}
}   // namespace f4m_140df9e20

// @f4 0x140df9f30
namespace f4m_140df9f30 {
extern const float DAT_142c4b1b0;

struct Manager
{
    uint8_t unk00[0x10];
    void* unk10;
};

Manager* FUN_14006b1f0();

struct ValueSink
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void SetValue(void* owner, float value);
};

struct SinkOwner
{
    uint8_t unk00[0x58];
    ValueSink sink;

    int FUN_140d7a520();
    void FUN_140df9f30(bool enabled, float amount);
};

void SinkOwner::FUN_140df9f30(bool enabled, float amount)
{
    if (enabled)
    {
        if (amount > 0.0f)
        {
            void* owner = FUN_14006b1f0()->unk10;
            sink.SetValue(owner, static_cast<float>(FUN_140d7a520()));
        }
        else
        {
            void* owner = FUN_14006b1f0()->unk10;
            sink.SetValue(owner, DAT_142c4b1b0);
        }
    }
}
}   // namespace f4m_140df9f30

// @f4 0x140df9fe0
namespace f4m_140df9fe0 {
// Lambda body from Game/AI/Actor_ActorValueOwner.cpp (src: PC_PDB_2019 source file): restores one actor value by its
// restore rate times the elapsed time, skipping values flagged as not restored (ActorValueInfo::uFlags bit 28).
// The lambda's own name is not in the symbol map.

namespace BSContainer
{
    enum ForEachResult
    {
        FER_STOP = 0,
        FER_CONTINUE = 1
    };
}

class ActorValueInfo
{
public:
    bool GetNoRestore() const { return (uFlags >> 28) & 1; }

    char pad000[0x16c];
    unsigned int uFlags;    // 16c
};

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& arInfo);
    virtual float GetPermanentActorValue(const ActorValueInfo& arInfo);
    virtual float GetBaseActorValue(const ActorValueInfo& arInfo);
    virtual void SetBaseActorValue(const ActorValueInfo& arInfo, float afValue);
    virtual void ModBaseActorValue(const ActorValueInfo& arInfo, float afDelta);
    virtual void ModActorValue(int aeModifier, const ActorValueInfo& arInfo, float afDelta);
    virtual float GetModifier(int aeModifier, const ActorValueInfo& arInfo);
    virtual void RestoreActorValue(const ActorValueInfo& arInfo, float afAmount);   // 40
};

class Actor
{
public:
    float GetRestoreActorValueRate(const ActorValueInfo& arInfo);

    char pad000[0x58];
    ActorValueOwner kActorValueOwner;   // 58
};

struct RestoreActorValuesFunctor
{
    BSContainer::ForEachResult FUN_140df9fe0(const ActorValueInfo& arInfo);

    Actor* pActor;          // 00
    float* pfTimeDelta;     // 08
};

BSContainer::ForEachResult RestoreActorValuesFunctor::FUN_140df9fe0(const ActorValueInfo& arInfo)
{
    if (!arInfo.GetNoRestore())
    {
        Actor* pOwner = pActor;
        float fTimeDelta = *pfTimeDelta;
        float fRate = pOwner->GetRestoreActorValueRate(arInfo);
        if (fRate > 0.0f)
            pOwner->kActorValueOwner.RestoreActorValue(arInfo, fRate * fTimeDelta);
    }
    return BSContainer::FER_CONTINUE;
}
}   // namespace f4m_140df9fe0
