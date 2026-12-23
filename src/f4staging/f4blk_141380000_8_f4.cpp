// src/f4staging/f4blk_141380000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141388140
namespace f4m_141388140 {
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    void* pData;
};

namespace BSScript {
class ErrorLogger {
public:
    enum Severity { kInfo = 0, kWarning = 1, kError = 2, kFatal = 3 };
};

class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsgAsFixedString(BSFixedString& arMsg) const = 0;
};

namespace Internal {
template <class T>
class CachedErrorMessageImpl : public ICachedErrorMessage {
public:
    CachedErrorMessageImpl(T aMessage) : Message(aMessage) {}
    virtual void GetErrorMsgAsFixedString(BSFixedString& arMsg) const;
    T Message;                 // 08
    BSFixedString CachedMsg;   // 10
};
}

class IVirtualMachine {
public:
    virtual void VUnk000();
    virtual void VUnk001();
    virtual void VUnk002();
    virtual void VUnk003();
    virtual void VUnk004();
    virtual void VUnk005();
    virtual void VUnk006();
    virtual void VUnk007();
    virtual void VUnk008();
    virtual void VUnk009();
    virtual void VUnk010();
    virtual void VUnk011();
    virtual void VUnk012();
    virtual void VUnk013();
    virtual void VUnk014();
    virtual void VUnk015();
    virtual void VUnk016();
    virtual void VUnk017();
    virtual void VUnk018();
    virtual void VUnk019();
    virtual void VUnk020();
    virtual void VUnk021();
    virtual void VUnk022();
    virtual void VUnk023();
    virtual void VUnk024();
    virtual void VUnk025();
    virtual void VUnk026();
    virtual void VUnk027();
    virtual void VUnk028();
    virtual void VUnk029();
    virtual void VUnk030();
    virtual void VUnk031();
    virtual void VUnk032();
    virtual void VUnk033();
    virtual void VUnk034();
    virtual void VUnk035();
    virtual void VUnk036();
    virtual void VUnk037();
    virtual void VUnk038();
    virtual void VUnk039();
    virtual void VUnk040();
    virtual void VUnk041();
    virtual void VUnk042();
    virtual void VUnk043();
    virtual void VUnk044();
    virtual void VUnk045();
    virtual void VUnk046();
    virtual void VUnk047();
    virtual void VUnk048();
    virtual void VUnk049();
    virtual void VUnk050();
    virtual void VUnk051();
    virtual void VUnk052();
    virtual void VUnk053();
    virtual void VUnk054();
    virtual void VUnk055();
    virtual void VUnk056();
    virtual void VUnk057();
    virtual void VUnk058();
    virtual void VUnk059();
    virtual void PostError(const ICachedErrorMessage& arMessage, unsigned int auiStackID, ErrorLogger::Severity aeSeverity);
};
}

class TESRace;

class TESForm {
public:
    virtual void VUnk000();
    virtual void VUnk001();
    virtual void VUnk002();
    virtual void VUnk003();
    virtual void VUnk004();
    virtual void VUnk005();
    virtual void VUnk006();
    virtual void VUnk007();
    virtual void VUnk008();
    virtual void VUnk009();
    virtual void VUnk010();
    virtual void VUnk011();
    virtual void VUnk012();
    virtual void VUnk013();
    virtual void VUnk014();
    virtual void VUnk015();
    virtual void VUnk016();
    virtual void VUnk017();
    virtual void VUnk018();
    virtual void VUnk019();
    virtual void VUnk020();
    virtual void VUnk021();
    virtual void VUnk022();
    virtual void VUnk023();
    virtual void VUnk024();
    virtual void VUnk025();
    virtual void VUnk026();
    virtual void VUnk027();
    virtual void VUnk028();
    virtual void VUnk029();
    virtual void VUnk030();
    virtual void VUnk031();
    virtual void VUnk032();
    virtual void VUnk033();
    virtual void VUnk034();
    virtual void VUnk035();
    virtual void VUnk036();
    virtual void VUnk037();
    virtual void VUnk038();
    virtual void VUnk039();
    virtual void VUnk040();
    virtual void VUnk041();
    virtual void VUnk042();
    virtual void VUnk043();
    virtual void VUnk044();
    virtual void VUnk045();
    virtual bool IsBoundObject() const;

    uint64_t SourceFiles;          // 08
    uint32_t iFormFlags;           // 10
    uint32_t iFormID;              // 14
    uint16_t sInGameFormFlags;     // 18
    uint8_t cFormType;             // 1a
};

class TESBoundObject : public TESForm {
};

class TESObjectARMO : public TESBoundObject {
public:
    bool UseArmor(TESRace* apRace);
};

class Actor;
template <class T, class H>
class BSPointerHandle {
public:
    BSPointerHandle(const BSPointerHandle& arOther) : uiHandle(arOther.uiHandle) {}
    uint32_t uiHandle;
};
template <int A, int B>
class BSUntypedPointerHandle {
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

class Actor {
public:
    ActorHandle GetActorHandle();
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
    TESRace* pRace;   // 418
};

class TaskQueueInterface {
public:
    void QueueEquipItem(ActorHandle aActor, TESBoundObject* apItem, bool abPreventRemoval, bool abSilent);
};
extern TaskQueueInterface* DAT_145ac64f0;   // TaskQueueInterface singleton

extern const char DAT_142d940a8[];   // race-restriction error text
extern const char DAT_142d940e0[];   // DAT_142d940e0
extern const char DAT_142d94108[];   // "Cannot equip a None item"

namespace GameScript {
void LogFormError(const TESForm* apForm, const char* apError, BSScript::IVirtualMachine* apVM, unsigned int auiStackID, BSScript::ErrorLogger::Severity aeSeverity);

namespace {
// src: PC_PDB_2019 0x141388140
void mem_Actor_EquipItem(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, Actor* apSelf, TESForm* arg1, bool arg2, bool arg3) {
    if (arg1) {
        if (arg1->IsBoundObject()) {
            if (arg1->cFormType == 0x1d && !static_cast<TESObjectARMO*>(arg1)->UseArmor(apSelf->pRace))
                LogFormError(arg1, DAT_142d940a8, apVM, auiStackID, BSScript::ErrorLogger::kError);
            else
            {
                TaskQueueInterface* pQueue = DAT_145ac64f0;
                pQueue->QueueEquipItem(apSelf->GetActorHandle(), static_cast<TESBoundObject*>(arg1), arg2, arg3);
            }
        } else {
            LogFormError(arg1, "has no 3d and cannot be equipped", apVM, auiStackID, BSScript::ErrorLogger::kError);
        }
    } else {
        apVM->PostError(BSScript::Internal::CachedErrorMessageImpl<const char*>(DAT_142d94108), auiStackID, BSScript::ErrorLogger::kError);
    }
}
}

void* ForceEmit = &mem_Actor_EquipItem;
}
}   // namespace f4m_141388140

// @f4 0x141388620
namespace f4m_141388620 {
class BSFixedString {
public:
    __forceinline BSFixedString() {
        FUN_141b41ca0();
    }
    ~BSFixedString();
    void FUN_141b41ca0();

    void* data;
};

namespace BSScript {

class ICachedErrorMessage;

class IVirtualMachine {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v1a();
    virtual void v1b();
    virtual void v1c();
    virtual void v1d();
    virtual void v1e();
    virtual void v1f();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v2a();
    virtual void v2b();
    virtual void v2c();
    virtual void v2d();
    virtual void v2e();
    virtual void v2f();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v3a();
    virtual void v3b();
    virtual void LogError(const ICachedErrorMessage& message, uint32_t stackID, uint32_t severity);
};

class __declspec(novtable) ICachedErrorMessage {
public:
    __forceinline ICachedErrorMessage() {
        FUN_14270a120();
    }
    __forceinline ~ICachedErrorMessage() {
        FUN_14270a140();
    }
    virtual void GetErrorMsg(BSFixedString& out) const = 0;

    void FUN_14270a120();
    void FUN_14270a140();
};

namespace Internal {

template <class T>
class CachedErrorMessageImpl : public ICachedErrorMessage {
public:
    __forceinline explicit CachedErrorMessageImpl(T message) : message(message) {}
    virtual void GetErrorMsg(BSFixedString& out) const;

    T message;
    BSFixedString cached;
};

}
}

extern const char DAT_142d941a0[];
class Actor;
class SpellItem;
struct MagicManager;
extern MagicManager* DAT_1459d75c8;
void FUN_140e1c040(MagicManager* manager, Actor* actor, SpellItem* spell, uint32_t source);
void FUN_141394170(BSScript::IVirtualMachine* vm, const char* message, uint32_t stackID, uint32_t severity);

// Papyrus Actor.EquipSpell.
void FUN_141388620(BSScript::IVirtualMachine* vm, uint32_t stackID, Actor* actor, SpellItem* spell, uint32_t source) {
    if (spell) {
        if (source >= 3) {
            FUN_141394170(vm, DAT_142d941a0, stackID, 2);
        } else {
            FUN_140e1c040(DAT_1459d75c8, actor, spell, source);
        }
    } else {
        BSScript::Internal::CachedErrorMessageImpl<const char*> error("Cannot equip a None spell");
        vm->LogError(error, stackID, 2);
    }
}
}   // namespace f4m_141388620

// @f4 0x141388af0
namespace f4m_141388af0 {
// src: PC_PDB_2019 (BSFixedString)
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    void* pData;
};

namespace BSScript
{
class ICachedErrorMessage
{
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& aMessage) const = 0;
};

namespace Internal
{
template <class F> class CachedErrorMessageImpl : public ICachedErrorMessage
{
public:
    CachedErrorMessageImpl(const F& aErrorFunctor) : errorFunctor(aErrorFunctor) {}
    virtual void GetErrorMsg(BSFixedString& aMessage) const;

    F errorFunctor;
    BSFixedString cachedMessage;
};
} // namespace Internal

enum ErrorLogger_Severity
{
    Severity_Info,
    Severity_Warning,
    Severity_Error,
    Severity_Fatal
};

class IVirtualMachine
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void Slot58();
    virtual void Slot60();
    virtual void Slot68();
    virtual void Slot70();
    virtual void Slot78();
    virtual void Slot80();
    virtual void Slot88();
    virtual void Slot90();
    virtual void Slot98();
    virtual void SlotA0();
    virtual void SlotA8();
    virtual void SlotB0();
    virtual void SlotB8();
    virtual void SlotC0();
    virtual void SlotC8();
    virtual void SlotD0();
    virtual void SlotD8();
    virtual void SlotE0();
    virtual void SlotE8();
    virtual void SlotF0();
    virtual void SlotF8();
    virtual void Slot100();
    virtual void Slot108();
    virtual void Slot110();
    virtual void Slot118();
    virtual void Slot120();
    virtual void Slot128();
    virtual void Slot130();
    virtual void Slot138();
    virtual void Slot140();
    virtual void Slot148();
    virtual void Slot150();
    virtual void Slot158();
    virtual void Slot160();
    virtual void Slot168();
    virtual void Slot170();
    virtual void Slot178();
    virtual void Slot180();
    virtual void Slot188();
    virtual void Slot190();
    virtual void Slot198();
    virtual void Slot1A0();
    virtual void Slot1A8();
    virtual void Slot1B0();
    virtual void Slot1B8();
    virtual void Slot1C0();
    virtual void Slot1C8();
    virtual void Slot1D0();
    virtual void Slot1D8();
    virtual void PostError(const ICachedErrorMessage& arErrorFunctor, unsigned int auiStackID, ErrorLogger_Severity aeSeverity);
};
} // namespace BSScript

class SpellItem;

// src: PC_PDB_2019 (MagicItem)
class MagicItem
{
public:
    void* pVTable;
    void* SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

// src: PC_PDB_2019 (Actor)
class Actor
{
public:
    enum SlotTypes
    {
        kLeftHand = 0,
        kRightHand = 1,
        kVoice = 2,
        kPowerOrShout = 3,
        kSlotTypeCount = 4
    };

    SpellItem* GetSelectedSpellPower() const;

    char pad000[0x3e8];
    MagicItem* pSelectedSpell[kSlotTypeCount];
};

// GameScript::`anonymous namespace'::mem_Actor_GetEquippedSpell
// src: PC_PDB_2019 0x141388af0
SpellItem* FUN_141388af0(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, Actor* apSelf, unsigned int arg1)
{
    SpellItem* pSpell = 0;
    if (arg1 < Actor::kSlotTypeCount)
    {
        Actor::SlotTypes eSlot = (Actor::SlotTypes)arg1;
        MagicItem* pItem = apSelf->pSelectedSpell[eSlot];
        if (pItem)
        {
            if (pItem->cFormType == 0x19)
                pSpell = reinterpret_cast<SpellItem*>(pItem);
        }
        else if (eSlot == Actor::kVoice)
        {
            pSpell = apSelf->GetSelectedSpellPower();
        }
    }
    else
    {
        apVM->PostError(BSScript::Internal::CachedErrorMessageImpl<const char*>("Invalid casting source specified"), auiStackID, BSScript::Severity_Error);
    }
    return pSpell;
}
}   // namespace f4m_141388af0

// @f4 0x141388d00
namespace f4m_141388d00 {
// src: PC_PDB_2019 (BSFixedString)
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    void* pData;
};

namespace BSScript
{
class ICachedErrorMessage
{
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& aMessage) const = 0;
};

namespace Internal
{
template <class F> class CachedErrorMessageImpl : public ICachedErrorMessage
{
public:
    CachedErrorMessageImpl(const F& aErrorFunctor) : errorFunctor(aErrorFunctor) {}
    virtual void GetErrorMsg(BSFixedString& aMessage) const;

    F errorFunctor;
    BSFixedString cachedMessage;
};
} // namespace Internal

enum ErrorLogger_Severity
{
    Severity_Info,
    Severity_Warning,
    Severity_Error,
    Severity_Fatal
};

class IVirtualMachine
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void Slot58();
    virtual void Slot60();
    virtual void Slot68();
    virtual void Slot70();
    virtual void Slot78();
    virtual void Slot80();
    virtual void Slot88();
    virtual void Slot90();
    virtual void Slot98();
    virtual void SlotA0();
    virtual void SlotA8();
    virtual void SlotB0();
    virtual void SlotB8();
    virtual void SlotC0();
    virtual void SlotC8();
    virtual void SlotD0();
    virtual void SlotD8();
    virtual void SlotE0();
    virtual void SlotE8();
    virtual void SlotF0();
    virtual void SlotF8();
    virtual void Slot100();
    virtual void Slot108();
    virtual void Slot110();
    virtual void Slot118();
    virtual void Slot120();
    virtual void Slot128();
    virtual void Slot130();
    virtual void Slot138();
    virtual void Slot140();
    virtual void Slot148();
    virtual void Slot150();
    virtual void Slot158();
    virtual void Slot160();
    virtual void Slot168();
    virtual void Slot170();
    virtual void Slot178();
    virtual void Slot180();
    virtual void Slot188();
    virtual void Slot190();
    virtual void Slot198();
    virtual void Slot1A0();
    virtual void Slot1A8();
    virtual void Slot1B0();
    virtual void Slot1B8();
    virtual void Slot1C0();
    virtual void Slot1C8();
    virtual void Slot1D0();
    virtual void Slot1D8();
    virtual void PostError(const ICachedErrorMessage& arErrorFunctor, unsigned int auiStackID, ErrorLogger_Severity aeSeverity);
};
} // namespace BSScript

class TESFaction;

// src: PC_PDB_2019 (Actor)
class Actor
{
public:
    int GetFactionRank(const TESFaction* apFaction, bool abIsPlayer) const;
};

extern Actor* DAT_1459d6fd0;

// GameScript::`anonymous namespace'::mem_Actor_GetFactionRank
// src: PC_PDB_2019 0x141388d00
int FUN_141388d00(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, Actor* apSelf, TESFaction* arg1)
{
    int result = 0;
    if (arg1)
    {
        result = apSelf->GetFactionRank(arg1, apSelf == DAT_1459d6fd0);
    }
    else
    {
        apVM->PostError(BSScript::Internal::CachedErrorMessageImpl<const char*>("Cannot get the faction rank with a None faction"), auiStackID, BSScript::Severity_Error);
    }
    return result;
}
}   // namespace f4m_141388d00
