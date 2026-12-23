#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Actor.h"
#include <math.h>
#include <xmmintrin.h>

class BGSKeyword;
class HandleManager;

// A smart pointer to an object that holds its own reference count (the engine's NiPointer).
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;                          // 0x00
};

// Resolves a reference handle to the object it points to, when the object still exists.
template <class T, class TManager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arHandle,
                                                    NiPointer<TESObjectREFR>& arSmartPointer);
};

// The bound objects of references (the game's TESBoundObject; the shared headers declare it by name only).
class TESBoundObject : public TESForm
{
public:
    void* unk020;                         // 0x020
    void* unk028;                         // 0x028
    void* unk030;                         // 0x030
    void* unk038;                         // 0x038
    void* unk040;                         // 0x040
    void* unk048;                         // 0x048
    void* unk050;                         // 0x050
    void* unk058;                         // 0x058
    void* unk060;                         // 0x060
    void* unk068;                         // 0x068
    void* unk070;                         // 0x070
    void* unk078;                         // 0x078
    void* unk080;                         // 0x080
    void* unk088;                         // 0x088
    void* unk090;                         // 0x090
    void* unk098;                         // 0x098
    void* unk0a0;                         // 0x0A0
    void* unk0a8;                         // 0x0A8
    void* unk0b0;                         // 0x0B0
    void* unk0b8;                         // 0x0B8
    void* unk0c0;                         // 0x0C0
    void* unk0c8;                         // 0x0C8
    void* unk0d0;                         // 0x0D0
    void* unk0d8;                         // 0x0D8
    void* unk0e0;                         // 0x0E0
    void* unk0e8;                         // 0x0E8
    void* unk0f0;                         // 0x0F0
    void* unk0f8;                         // 0x0F8
    void* unk100;                         // 0x100
    void* unk108;                         // 0x108
    void* unk110;                         // 0x110
    void* unk118;                         // 0x118
    void* unk120;                         // 0x120
    void* unk128;                         // 0x128
    void* unk130;                         // 0x130
    void* unk138;                         // 0x138
    void* unk140;                         // 0x140
    void* unk148;                         // 0x148
    unsigned int unk150;                   // 0x150
    unsigned int unk154;                   // 0x154: the activatable flag of form type 0x22 (bit 1)
    void* unk158;                          // 0x158
    void* unk160;                          // 0x160
    void* unk168;                          // 0x168
    void* unk170;                          // 0x170
    unsigned int unk178;                   // 0x178
    unsigned int unk17c;                   // 0x17c: bit 25 turns activation off (furniture)

    // Furniture and activators that cannot be activated from the view caster carry this flag.
    bool DisablesActivation() const { return ((unk17c >> 25) & 1) != 0; }
};

// A node of the scene graph, up to its world transform.
class NiAVObject
{
public:
    void* unk000;                         // 0x000
    void* unk008;                         // 0x008
    void* unk010;                         // 0x010
    void* unk018;                         // 0x018
    void* unk020;                         // 0x020
    void* unk028;                         // 0x028
    void* unk030;                         // 0x030
    void* unk038;                         // 0x038
    void* unk040;                         // 0x040
    void* unk048;                         // 0x048
    void* unk050;                         // 0x050
    void* unk058;                         // 0x058
    void* unk060;                         // 0x060
    void* unk068;                         // 0x068
    NiPoint3A m_kWorldRot[3];              // 0x70
    NiPoint3A m_kWorldTranslate;           // 0xa0
};

// A reference's own virtual slots behind the ones TESForm declares (slots 74 and up).
class TESObjectREFRFull : public TESObjectREFR
{
public:
    virtual void unresolved_vfunc_74();
    virtual void unresolved_vfunc_75();
    virtual void unresolved_vfunc_76();
    virtual void unresolved_vfunc_77();
    virtual void unresolved_vfunc_78();
    virtual void unresolved_vfunc_79();
    virtual void unresolved_vfunc_80();
    virtual void unresolved_vfunc_81();
    virtual void unresolved_vfunc_82();
    virtual void unresolved_vfunc_83();
    virtual void unresolved_vfunc_84();
    virtual void unresolved_vfunc_85();
    virtual void unresolved_vfunc_86();
    virtual void unresolved_vfunc_87();
    virtual void unresolved_vfunc_88();
    virtual void unresolved_vfunc_89();
    virtual void unresolved_vfunc_90();
    virtual void unresolved_vfunc_91();
    virtual void unresolved_vfunc_92();
    virtual void unresolved_vfunc_93();
    virtual void unresolved_vfunc_94();
    virtual void unresolved_vfunc_95();
    virtual void unresolved_vfunc_96();
    virtual void unresolved_vfunc_97();
    virtual void unresolved_vfunc_98();
    virtual void unresolved_vfunc_99();
    virtual void unresolved_vfunc_100();
    virtual void unresolved_vfunc_101();
    virtual void unresolved_vfunc_102();
    virtual void unresolved_vfunc_103();
    virtual void unresolved_vfunc_104();
    virtual void unresolved_vfunc_105();
    virtual void unresolved_vfunc_106();
    virtual void unresolved_vfunc_107();
    virtual void unresolved_vfunc_108();
    virtual void unresolved_vfunc_109();
    virtual void unresolved_vfunc_110();
    virtual void unresolved_vfunc_111();
    virtual void unresolved_vfunc_112();
    virtual void unresolved_vfunc_113();
    virtual void unresolved_vfunc_114();
    virtual void unresolved_vfunc_115();
    virtual void unresolved_vfunc_116();
    virtual void unresolved_vfunc_117();
    virtual void unresolved_vfunc_118();
    virtual void unresolved_vfunc_119();
    virtual void unresolved_vfunc_120();
    virtual void unresolved_vfunc_121();
    virtual void unresolved_vfunc_122();
    virtual void unresolved_vfunc_123();
    virtual void unresolved_vfunc_124();
    virtual void unresolved_vfunc_125();
    virtual void unresolved_vfunc_126();
    virtual void unresolved_vfunc_127();
    virtual void unresolved_vfunc_128();
    virtual void unresolved_vfunc_129();
    virtual void unresolved_vfunc_130();
    virtual void unresolved_vfunc_131();
    virtual void unresolved_vfunc_132();
    virtual void unresolved_vfunc_133();
    virtual void unresolved_vfunc_134();
    virtual void unresolved_vfunc_135();
    virtual void unresolved_vfunc_136();
    virtual void unresolved_vfunc_137();
    virtual void unresolved_vfunc_138();
    virtual void unresolved_vfunc_139();
    virtual const NiAVObject* Get3D() const;   // slot 140 (+0x460)
};

// The keyword interface's second slot (the shared header leaves its signature open).
class KeywordFormSlots
{
public:
    virtual ~KeywordFormSlots();           // slot 0
    virtual bool HasKeyword(const BGSKeyword* apKeyword, bool ab) const;   // slot 1 (+0x8)
};

// The actor state's slot 36 (the shared header leaves its signature open).
class ActorStateSlots
{
public:
    virtual ~ActorStateSlots();            // slot 0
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
    virtual void unresolved_vfunc_17();
    virtual void unresolved_vfunc_18();
    virtual void unresolved_vfunc_19();
    virtual void unresolved_vfunc_20();
    virtual void unresolved_vfunc_21();
    virtual void unresolved_vfunc_22();
    virtual void unresolved_vfunc_23();
    virtual void unresolved_vfunc_24();
    virtual void unresolved_vfunc_25();
    virtual void unresolved_vfunc_26();
    virtual void unresolved_vfunc_27();
    virtual void unresolved_vfunc_28();
    virtual void unresolved_vfunc_29();
    virtual void unresolved_vfunc_30();
    virtual void unresolved_vfunc_31();
    virtual void unresolved_vfunc_32();
    virtual void unresolved_vfunc_33();
    virtual void unresolved_vfunc_34();
    virtual void unresolved_vfunc_35();
    virtual int GetSitSleepState() const;   // slot 36 (+0x120)
};

// The player character (the shared headers declare it by name only).
class PlayerCharacter : public Actor
{
public:
    Actor* GetActorDoingPlayerCommand();
};

// The player's camera, up to the heading this function reads.
class PlayerCamera
{
public:
    void* unk000;                         // 0x000
    void* unk008;                         // 0x008
    void* unk010;                         // 0x010
    void* unk018;                         // 0x018
    void* unk020;                         // 0x020
    void* unk028;                         // 0x028
    void* unk030;                         // 0x030
    void* unk038;                         // 0x038
    void* unk040;                         // 0x040
    void* unk048;                         // 0x048
    void* unk050;                         // 0x050
    void* unk058;                         // 0x058
    void* unk060;                         // 0x060
    void* unk068;                         // 0x068
    void* unk070;                         // 0x070
    void* unk078;                         // 0x078
    void* unk080;                         // 0x080
    void* unk088;                         // 0x088
    void* unk090;                         // 0x090
    void* unk098;                         // 0x098
    void* unk0a0;                         // 0x0A0
    void* unk0a8;                         // 0x0A8
    void* unk0b0;                         // 0x0B0
    void* unk0b8;                         // 0x0B8
    void* unk0c0;                         // 0x0C0
    void* unk0c8;                         // 0x0C8
    void* unk0d0;                         // 0x0D0
    void* unk0d8;                         // 0x0D8
    void* unk0e0;                         // 0x0E0
    void* unk0e8;                         // 0x0E8
    void* unk0f0;                         // 0x0F0
    void* unk0f8;                         // 0x0F8
    void* unk100;                         // 0x100
    void* unk108;                         // 0x108
    void* unk110;                         // 0x110
    void* unk118;                         // 0x118
    void* unk120;                         // 0x120
    void* unk128;                         // 0x128
    void* unk130;                         // 0x130
    void* unk138;                         // 0x138
    void* unk140;                         // 0x140
    void* unk148;                         // 0x148
    void* unk150;                         // 0x150
    void* unk158;                         // 0x158
    void* unk160;                         // 0x160
    void* unk168;                         // 0x168
    void* unk170;                         // 0x170
    void* unk178;                         // 0x178
    void* unk180;                         // 0x180
    void* unk188;                         // 0x188
    unsigned int unk190;                   // 0x190
    float fCameraHeading;                  // 0x194
};

class ActorValueInfo;

// The registry of the actor values (the shared headers declare it by name only).
class ActorValue
{
public:
    void* unk000;                         // 0x000
    void* unk008;                         // 0x008
    void* unk010;                         // 0x010
    void* unk018;                         // 0x018
    void* unk020;                         // 0x020
    void* unk028;                         // 0x028
    void* unk030;                         // 0x030
    void* unk038;                         // 0x038
    void* unk040;                         // 0x040
    void* unk048;                         // 0x048
    void* unk050;                         // 0x050
    void* unk058;                         // 0x058
    void* unk060;                         // 0x060
    void* unk068;                         // 0x068
    void* unk070;                         // 0x070
    void* unk078;                         // 0x078
    void* unk080;                         // 0x080
    void* unk088;                         // 0x088
    void* unk090;                         // 0x090
    void* unk098;                         // 0x098
    void* unk0a0;                         // 0x0A0
    void* unk0a8;                         // 0x0A8
    void* unk0b0;                         // 0x0B0
    void* unk0b8;                         // 0x0B8
    void* unk0c0;                         // 0x0C0
    void* unk0c8;                         // 0x0C8
    void* unk0d0;                         // 0x0D0
    void* unk0d8;                         // 0x0D8
    void* unk0e0;                         // 0x0E0
    void* unk0e8;                         // 0x0E8
    void* unk0f0;                         // 0x0F0
    void* unk0f8;                         // 0x0F8
    void* unk100;                         // 0x100
    void* unk108;                         // 0x108
    void* unk110;                         // 0x110
    void* unk118;                         // 0x118
    void* unk120;                         // 0x120
    void* unk128;                         // 0x128
    void* unk130;                         // 0x130
    void* unk138;                         // 0x138
    void* unk140;                         // 0x140
    void* unk148;                         // 0x148
    void* unk150;                         // 0x150
    void* unk158;                         // 0x158
    void* unk160;                         // 0x160
    void* unk168;                         // 0x168
    void* unk170;                         // 0x170
    void* unk178;                         // 0x178
    void* unk180;                         // 0x180
    void* unk188;                         // 0x188
    void* unk190;                         // 0x190
    void* unk198;                         // 0x198
    void* unk1a0;                         // 0x1A0
    void* unk1a8;                         // 0x1A8
    void* unk1b0;                         // 0x1B0
    void* unk1b8;                         // 0x1B8
    void* unk1c0;                         // 0x1C0
    void* unk1c8;                         // 0x1C8
    void* unk1d0;                         // 0x1D0
    void* unk1d8;                         // 0x1D8
    void* unk1e0;                         // 0x1E0
    void* unk1e8;                         // 0x1E8
    void* unk1f0;                         // 0x1F0
    void* unk1f8;                         // 0x1F8
    void* unk200;                         // 0x200
    void* unk208;                         // 0x208
    void* unk210;                         // 0x210
    void* unk218;                         // 0x218
    void* unk220;                         // 0x220
    void* unk228;                         // 0x228
    void* unk230;                         // 0x230
    void* unk238;                         // 0x238
    void* unk240;                         // 0x240
    void* unk248;                         // 0x248
    void* unk250;                         // 0x250
    void* unk258;                         // 0x258
    void* unk260;                         // 0x260
    void* unk268;                         // 0x268
    void* unk270;                         // 0x270
    void* unk278;                         // 0x278
    void* unk280;                         // 0x280
    void* unk288;                         // 0x288
    void* unk290;                         // 0x290
    void* unk298;                         // 0x298
    void* unk2a0;                         // 0x2A0
    void* unk2a8;                         // 0x2A8
    void* unk2b0;                         // 0x2B0
    void* unk2b8;                         // 0x2B8
    void* unk2c0;                         // 0x2C0
    void* unk2c8;                         // 0x2C8
    void* unk2d0;                         // 0x2D0
    void* unk2d8;                         // 0x2D8
    void* unk2e0;                         // 0x2E0
    void* unk2e8;                         // 0x2E8
    void* unk2f0;                         // 0x2F0
    void* unk2f8;                         // 0x2F8
    void* unk300;                         // 0x300
    void* unk308;                         // 0x308
    void* unk310;                         // 0x310
    void* unk318;                         // 0x318
    void* unk320;                         // 0x320
    void* unk328;                         // 0x328
    void* unk330;                         // 0x330
    void* unk338;                         // 0x338
    void* unk340;                         // 0x340
    void* unk348;                         // 0x348
    ActorValueInfo* unk350;                // 0x350: the value a workshop object reads before Workshop::IsPowered
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

// callees
bool FUN_14040baa0(const TESObjectREFR* apThis);            // TESObjectREFR::HasDisplayFullName
Actor* FUN_140154ec0(const TESObjectREFR* apThis);          // TESObjectREFR::GetAsActor
bool FUN_140da74b0(const Actor* apThis, bool abAllow);      // Actor::GetCanDoFavor
const NiPoint3& FUN_140d704e0(const Actor* apThis);         // Actor::GetLocationOnActor
bool FUN_14047bb90(const TESObjectREFR* apThis);            // TESObjectREFR::QIsUpright
bool FUN_14047c800(const TESObjectREFR* apThis, Actor* apActor, bool ab);   // TESObjectREFR::HasUsersOtherThan
const BGSKeyword* FUN_1401e29d0();                          // PowerArmor::GetPipboyLightOverrideKeyword
unsigned int* AIProcess_GetCurrentFurnitureHandle(void* apProcess, unsigned int* apOutHandle);
namespace ActorUtils
{
    bool PlayerCanCommandHealTarget(const Actor& arActor);
}
namespace Workshop
{
    bool IsWorkshopItem(const TESObjectREFR& arRef);
    bool IsPowered(TESObjectREFR& arRef);
}

class TESObjectCELL
{
public:
    float GetNorthRotation();
};

// The game keeps the player in a smart pointer; the object itself is reached through it.
template <class T>
class PlayerHolder
{
public:
    T* operator->() const { return m_pObject; }
    T& operator*() const { return *m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;                          // 0x00
};

extern PlayerHolder<PlayerCharacter> DAT_145aa4388;      // the player
extern PlayerCamera* DAT_1458ceb28;         // PlayerCamera::pinstanceS
extern const float DAT_145a5f6f4;           // src: PC_PDB_2019 (const float DEG_180): half a turn
extern float DAT_143758e38;                 // largest angle between the view and the reference
extern float DAT_143758e68;                 // smallest facing value of furniture

// The view caster of the activation trace.
class ViewCaster
{
private:
    bool IsActivatable(const TESObjectREFR* apRef) const;
};

// The flags of an actor (the shared header carries NiTFlags<unsigned int, Actor> as bytes).
inline unsigned int ActorFlags(const Actor& arActor)
{
    return reinterpret_cast<const unsigned int&>(arActor.m_uFlags);
}

// Whether the actor is a teammate (bit 26 of the flags).
inline bool IsTeammateFlag(const Actor& arActor)
{
    return ((ActorFlags(arActor) >> 26) & 1) != 0;
}

// Whether the actor is in the command state (bit 31 of the actor's flags word at 0x43c).
inline bool IsCommandState(const Actor& arActor)
{
    return ((arActor.uiFlags >> 31) & 1) != 0;
}

// src: modding community (the form type numbers of this game version)
const int FORM_ID_LIGHT = 0x22;
const int FORM_ID_STATIC = 0x24;
const int FORM_ID_STATIC_COLLECTION = 0x25;
const int FORM_ID_FURNITURE = 0x2a;
const int FORM_ID_TERMINAL = 0x37;

// Wraps an angle into [aMin, aMax).
template <class T>
__forceinline T ClampAngle(T aMin, T aValue, T aMax)
{
    if (aMin > aMax)
        return aValue;

    if (aValue > aMax)
        aValue = fmodf(aValue - aMin, aMax - aMin) + aMin;
    else if (aValue < aMin)
        aValue = fmodf(aValue - aMin, aMax - aMin) + aMax;

    return aValue;
}

// Whether the player stands in front of the terminal and, for a workshop terminal, whether it has power.
__forceinline bool IsTerminalUsable(const TESObjectREFR* apRef)
{
    const NiAVObject* pNode = static_cast<const TESObjectREFRFull*>(apRef)->Get3D();
    const NiPoint3 kAxis(0.0f, 1.0f, 0.0f);
    const NiPoint3A* pRot = pNode->m_kWorldRot;
    const float fDirX = pRot[0].x * kAxis.x + pRot[1].x * kAxis.y + pRot[2].x * kAxis.z;
    const float fDirY = pRot[0].y * kAxis.x + pRot[1].y * kAxis.y + pRot[2].y * kAxis.z;

    NiPoint3 kvec;
    kvec = FUN_140d704e0(DAT_145aa4388) - apRef->data.Location;
    kvec.Unitize();

    // The terminal's front is its negative Y axis, so the sign of the dot product is turned.
    // Q14: the turn is written out for a positive, a negative and a zero dot product. The three arms give the same
    // value and fold into one, but only with them does the sign mask stay in a register as it does in the game.
    const float fDot = kvec.x * fDirX + kvec.y * fDirY;
    const float fFacing = fDot > 0.0f ? -fDot : fDot < 0.0f ? -fDot : -fDot;
    if (DAT_143758e68 > fFacing)
        return false;

    if (fFacing > 1.0f)
        return false;

    bool bResult = true;
    if (Workshop::IsWorkshopItem(*apRef))
    {
        const ActorValueInfo* pPower = BSTSingletonImplicit<ActorValue>::QInstance().unk350;
        if (apRef->GetBaseActorValue(*pPower) > 0.0f)
            bResult = Workshop::IsPowered(*const_cast<TESObjectREFR*>(apRef));
    }
    return bResult;
}

// src: PC_PDB_2019 0x1409dfec0
bool ViewCaster::IsActivatable(const TESObjectREFR* apRef) const
{
    // Every failed test leaves through the one exit at the end, which clears the result.
    bool bResult = false;
    Actor* pActor;
    if (!apRef)
        goto Fail;

    if (!FUN_14040baa0(apRef))
        goto Fail;

    // An actor sitting on or sleeping in furniture that turns activation off cannot be activated.
    bool bCanActivate = true;
    pActor = FUN_140154ec0(apRef);
    if (pActor)
    {
        AIProcess* pProcess = pActor->pCurrentProcess;
        if (pProcess)
        {
            if (reinterpret_cast<const ActorStateSlots*>(static_cast<const ActorState*>(pActor))->GetSitSleepState())
            {
                BSUntypedPointerHandle<21, 5> furnitureHandle;
                const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >* pFurnitureHandle =
                    reinterpret_cast<const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >*>(
                        AIProcess_GetCurrentFurnitureHandle(pProcess, &furnitureHandle.iBits));
                NiPointer<TESObjectREFR> spfurn;
                BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(*pFurnitureHandle, spfurn);
                if (spfurn)
                {
                    const TESBoundObject* pFurniture = spfurn->data.pObjectReference;
                    if (pFurniture && pFurniture->DisablesActivation())
                        bCanActivate = false;
                }
            }

            if (!bCanActivate)
                goto Fail;
        }

        // In command mode a teammate that cannot be told to heal is activatable only if the second test passes.
        const bool bCommandTarget = (IsTeammateFlag(*pActor) || FUN_140da74b0(pActor, false)) &&
                                    IsCommandState(*pActor);
        if (IsCommandState(*DAT_145aa4388) || bCommandTarget)
        {
            if (IsTeammateFlag(*pActor) && !ActorUtils::PlayerCanCommandHealTarget(*pActor))
                bCanActivate = ActorUtils::PlayerCanCommandHealTarget(*pActor);
        }
    }

    if (!bCanActivate)
        goto Fail;

    // Water is not activated while the player commands a follower.
    if (apRef->IsWater())
    {
        if (DAT_145aa4388->GetActorDoingPlayerCommand())
            goto Fail;

        if (IsCommandState(*DAT_145aa4388))
            goto Fail;
    }

    // Anything but water must lie within the view angle around the camera's heading.
    bResult = true;
    if (!apRef->IsWater())
    {
        const __m128 kDelta = _mm_sub_ps(_mm_load_ps(&apRef->data.Location.x), _mm_load_ps(&DAT_145aa4388->data.Location.x));
        NiPoint3 displacementVec;
        displacementVec.x = _mm_cvtss_f32(kDelta);
        displacementVec.y = _mm_cvtss_f32(_mm_shuffle_ps(kDelta, kDelta, 0x55));
        displacementVec.z = _mm_cvtss_f32(_mm_shuffle_ps(kDelta, kDelta, 0xaa));

        float fViewAngle = DAT_1458ceb28->fCameraHeading;
        if (DAT_145aa4388->pParentCell)
            fViewAngle += DAT_145aa4388->pParentCell->GetNorthRotation();

        if ((displacementVec.x != 0.0f) || (displacementVec.y != 0.0f))
        {
            float fRefAngle = displacementVec.GetUnclampedZAngleFromVector();
            if (DAT_145aa4388->pParentCell)
                fRefAngle += DAT_145aa4388->pParentCell->GetNorthRotation();

            const float fAngle = ClampAngle(-DAT_145a5f6f4, fRefAngle - fViewAngle, DAT_145a5f6f4);
            if (fabsf(fAngle) > DAT_143758e38)
                goto Fail;
        }
    }

    // The rest depends on the type of the base object.
    const TESBoundObject* pBaseObject = apRef->data.pObjectReference;
    const ENUM_FORM_ID eFormType = static_cast<ENUM_FORM_ID>(pBaseObject->cFormType);
    switch (eFormType)
    {
    case FORM_ID_LIGHT:
        bResult = ((pBaseObject->unk154 >> 1) & 1) != 0;
        break;

    case FORM_ID_STATIC:
    case FORM_ID_STATIC_COLLECTION:
        goto Fail;

    case FORM_ID_FURNITURE:
    case FORM_ID_TERMINAL:
        {
            const BGSKeyword* pKeyword = FUN_1401e29d0();
            if (!reinterpret_cast<const KeywordFormSlots*>(static_cast<const IKeywordFormBase*>(apRef))->HasKeyword(pKeyword, false))
                bResult = FUN_14047bb90(apRef);
            else
                bResult = !FUN_14047c800(apRef, DAT_145aa4388, false);

            if (bResult && eFormType == FORM_ID_TERMINAL)
                bResult = IsTerminalUsable(apRef);
        }
        break;

    default:
        break;
    }

Return:
    return bResult;

Fail:
    bResult = false;
    goto Return;
}
