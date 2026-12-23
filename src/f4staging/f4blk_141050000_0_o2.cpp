// src/f4staging/f4blk_141050000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include <stddef.h>
#include <stdint.h>
#include <float.h>
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include <atomic>

// @f4 0x141050090
namespace f4m_141050090 {
class CombatInventoryItemMagic;

bool FUN_141050090(const CombatInventoryItemMagic*)
{
    return true;
}
}   // namespace f4m_141050090

// @f4 0x1410501c0
namespace f4m_1410501c0 {
struct Self1410501c0 {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; void* f040; int f048;
    float value;
};

// src: reasoned - float accessor at offset 0x4c
float FUN_1410501c0(Self1410501c0* self)
{
    return self->value;
}
}   // namespace f4m_1410501c0

// @f4 0x1410501d0
namespace f4m_1410501d0 {
struct Self1410501d0 {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; void* f040; void* f048;
    float value;
};

// src: reasoned - float accessor at offset 0x50
float FUN_1410501d0(Self1410501d0* self)
{
    return self->value;
}
}   // namespace f4m_1410501d0

// @f4 0x1410501e0
namespace f4m_1410501e0 {
// The optimal range of the item: the value at +0x4C plus a global share of the span up to the value at +0x50.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

extern float DAT_143722af0;   // a share of the span

// src: RTTI (CombatInventoryItem; bases CombatFormObject, CombatObjectBase)
class CombatInventoryItem : public NiRefObject
{
};

// src: RTTI (CombatInventoryItemMagic); the range fields are named by their offset
class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    float FUN_1410501e0();

    unsigned char unknown010[0x3C];
    float unknown04C;   // 04C
    float unknown050;   // 050
};

float CombatInventoryItemMagic::FUN_1410501e0()
{
    return (unknown050 - unknown04C) * DAT_143722af0 + unknown04C;
}
}   // namespace f4m_1410501e0

// @f4 0x141050200
namespace f4m_141050200 {
// The equip range of the item: the value at +0x50 when it is positive, otherwise the largest float.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (CombatInventoryItem; bases CombatFormObject, CombatObjectBase)
class CombatInventoryItem : public NiRefObject
{
};

// src: RTTI (CombatInventoryItemMagic); the range fields are named by their offset
class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    float FUN_141050200();

    unsigned char unknown010[0x3C];
    float unknown04C;   // 04C
    float unknown050;   // 050
};

float CombatInventoryItemMagic::FUN_141050200()
{
    return unknown050 > 0.0f ? unknown050 : FLT_MAX;
}
}   // namespace f4m_141050200

// @f4 0x141050220
namespace f4m_141050220 {
extern "C" void FUN_1410503a0(void* self, void* a, uint32_t b, float c);

struct Cls_141050220 {
    void* vtable;
    uint8_t unk08[0x1c];
    int32_t unk24;
};

extern "C" void FUN_141050220(Cls_141050220* self, void* a)
{
    uint32_t edi = static_cast<uint32_t>((self->unk24 >> 4) & 0xf);
    float xmm6 = reinterpret_cast<float(__fastcall*)(Cls_141050220*)>(
        reinterpret_cast<void**>(self->vtable)[6])(self);
    void* rax = reinterpret_cast<void*(__fastcall*)(Cls_141050220*)>(
        reinterpret_cast<void**>(self->vtable)[0x16])(self);
    FUN_1410503a0(a, rax, edi, xmm6);
}
}   // namespace f4m_141050220

// @f4 0x141050290
namespace f4m_141050290 {
// addr: 0x141050290
// src: Fallout 4 PC_PDB_2019 0x141050290 (CombatInventoryItemMagic::CalculateScore)

class TESForm_141050290;
class MagicItem_141050290;

class NiRefObject_141050290
{
public:
    virtual ~NiRefObject_141050290();
    virtual void DeleteThis() throw();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
        {
            DeleteThis();
        }
    }

    volatile long m_uiRefCount;
};

class TESFormBase_141050290
{
public:
    virtual ~TESFormBase_141050290();

    unsigned char pad08[0x18];
};

class Actor_141050290 : public TESFormBase_141050290, public NiRefObject_141050290
{
public:
};

template <class T>
class NiPointer_141050290
{
public:
    NiPointer_141050290(T* apObject = 0) : m_pObject(apObject) {}
    NiPointer_141050290(NiPointer_141050290&& arPointer) throw() : m_pObject(arPointer.m_pObject) { arPointer.m_pObject = 0; }
    ~NiPointer_141050290() throw()
    {
        if (m_pObject)
        {
            m_pObject->DecRefCount();
        }
    }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle_141050290
{
public:
    BSUntypedPointerHandle_141050290() : iHandle(0) {}
    BSUntypedPointerHandle_141050290(const BSUntypedPointerHandle_141050290& arHandle) : iHandle(arHandle.iHandle) {}

    unsigned int iHandle;
};

template <class T, class HANDLE = BSUntypedPointerHandle_141050290<21, 5> >
class BSPointerHandle_141050290
{
public:
    bool IsValid() const { return Handle.iHandle != 0; }

    HANDLE Handle;
};

// BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer
bool FUN_140023870(const BSPointerHandle_141050290<Actor_141050290>& arHandle, NiPointer_141050290<Actor_141050290>& arSmartPointer) throw();

// The invalid (null) actor handle.
extern const BSPointerHandle_141050290<Actor_141050290> g_1438cce04;

class TBO_InstanceData_141050290
{
public:
    virtual void DeleteThis(unsigned int auiFlags) throw();

    void DecRef()
    {
        if (_InterlockedDecrement(&iRefCount) == 0)
            DeleteThis(1);
    }

    volatile long iRefCount;
};

class BGSObjectInstance_141050290
{
public:
    ~BGSObjectInstance_141050290() throw()
    {
        if (pInstanceData)
            pInstanceData->DecRef();
    }

    TESForm_141050290* pObject;
    TBO_InstanceData_141050290* pInstanceData;
};

// BGSObjectInstance::BGSObjectInstance
void FUN_1402f7b50(BGSObjectInstance_141050290* apInstance, TESForm_141050290* apObject, TBO_InstanceData_141050290* apInstanceData) throw();

class CombatController_141050290
{
public:
    unsigned char pad00[0x68];
    BSPointerHandle_141050290<Actor_141050290> hAttacker;
    unsigned char pad6c[0x178 - 0x6c];
    NiPointer_141050290<Actor_141050290> spCachedAttacker;
};

struct CombatInventoryItem_141050290
{
    enum TYPE_141050290
    {
        kType0 = 0
    };
};

// A combat actor reference: its cached pointer, or its handle when there is none.
struct CombatActorRef_141050290
{
    CombatActorRef_141050290(BSPointerHandle_141050290<Actor_141050290> aHandle, Actor_141050290* apCachedActor) throw() :
        pCachedActor(apCachedActor),
        hActor(apCachedActor ? g_1438cce04 : aHandle)
    {
    }

    Actor_141050290* pCachedActor;
    BSPointerHandle_141050290<Actor_141050290> hActor;
};

// A combat actor resolved from its reference, keeping a reference while it lives.
struct CombatActorLookup_141050290
{
    CombatActorLookup_141050290(const CombatActorRef_141050290& arRef) throw()
    {
        if (arRef.hActor.IsValid())
        {
            FUN_140023870(arRef.hActor, spActor);
            pActor = spActor;
        }
        else
        {
            pActor = arRef.pCachedActor;
        }
    }

    NiPointer_141050290<Actor_141050290> spActor;
    Actor_141050290* pActor;
};

struct CombatActorPointer_141050290
{
    CombatActorPointer_141050290(CombatActorLookup_141050290&& arLookup) throw() :
        spActor(static_cast<NiPointer_141050290<Actor_141050290>&&>(arLookup.spActor)),
        pActor(arLookup.pActor)
    {
    }

    NiPointer_141050290<Actor_141050290> spActor;
    Actor_141050290* pActor;
};

// CombatUtilities::CalculateItemMaxRange
float FUN_1410b7eb0(Actor_141050290* apActor, const BGSObjectInstance_141050290& arInstance, TESForm_141050290* apAmmo) throw();

// CombatInventoryItemMagic::CalculateScore (with a known maximum range)
float FUN_1410503a0(CombatController_141050290* apCombatController, MagicItem_141050290* apMagic, CombatInventoryItem_141050290::TYPE_141050290 aeType, float afMaxRange) throw();

class CombatInventoryItemMagic_141050290
{
public:
    static float FUN_141050290(CombatController_141050290* apCombatController, MagicItem_141050290* apMagic, CombatInventoryItem_141050290::TYPE_141050290 aeType);
};

// CombatInventoryItemMagic::CalculateScore
float CombatInventoryItemMagic_141050290::FUN_141050290(CombatController_141050290* apCombatController, MagicItem_141050290* apMagic, CombatInventoryItem_141050290::TYPE_141050290 aeType)
{
    CombatActorPointer_141050290 spattacker(CombatActorLookup_141050290(CombatActorRef_141050290(apCombatController->hAttacker, apCombatController->spCachedAttacker)));
    BGSObjectInstance_141050290 kInstance;
    FUN_1402f7b50(&kInstance, (TESForm_141050290*)apMagic, 0);
    return FUN_1410503a0(apCombatController, apMagic, aeType, FUN_1410b7eb0(spattacker.pActor, kInstance, 0));
}
}   // namespace f4m_141050290

// @f4 0x1410503a0
namespace f4m_1410503a0 {
// src: modding community (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* m_pObject;
};

// src: PC_PDB_2019 (TESCombatStyle, reduced to the general-data score multipliers it reads)
class TESCombatStyle : public TESForm
{
public:
    float fOffensiveMult;         // 20
    float fDefensiveMult;         // 24
    float fGroupOffensiveMult;    // 28
    float fMeleeScoreMult;        // 2c
    float fMagicScoreMult;        // 30
    float fRangedScoreMult;       // 34
    float fShoutScoreMult;        // 38
    float fUnarmedScoreMult;      // 3c
    float fStaffScoreMult;        // 40
};

// src: PC_PDB_2019 (CombatController, reduced)
class CombatController
{
public:
    char cEventSource[0x80];                  // 00 CombatEventSource base and the fields up to the combat style
    TESCombatStyle* pCurrentCombatStyle;      // 80
};

class MagicItem;

// src: PC_PDB_2019 (CombatInventoryItem::TYPE)
class CombatInventoryItem
{
public:
    enum TYPE
    {
        kMagic = 4,
        kStaff = 6
    };
};

// src: RTTI (CombatMagicItemData)
class CombatMagicItemData
{
public:
    CombatMagicItemData(const MagicItem* apMagic, CombatController* apCombatController) throw();
    bool GatherData() throw();

    void* pVTable;                         // 00
    void* pEffect;                         // 08
    const MagicItem* pMagic;               // 10
    CombatController* pCombatController;   // 18
    NiPointer<TESObjectREFR> spCaster;     // 20
    NiPointer<TESObjectREFR> spTarget;     // 28
    void* pData30;                         // 30
    float fRange;                          // 38
    void* pData40;                         // 40
    float fScore;                          // 48
};

// src: reasoned name (the minimum range past which the score is doubled)
extern float DAT_14371ea70;
// src: reasoned name (the long-range multiplier)
extern float DAT_143722bf8;

// src: PC_PDB_2019 (CombatInventoryItemMagic)
class CombatInventoryItemMagic
{
public:
    static float CalculateScore(CombatController* apCombatController, MagicItem* apMagic, CombatInventoryItem::TYPE aeType, float afMaxRange) throw();
};

// src: PC_PDB_2019 0x1410503a0
float CombatInventoryItemMagic::CalculateScore(CombatController* apCombatController, MagicItem* apMagic, CombatInventoryItem::TYPE aeType, float afMaxRange)
{
    float fScore = -1.0f;
    if (apMagic)
    {
        CombatMagicItemData data(apMagic, apCombatController);
        if (data.GatherData())
        {
            fScore = 1.0f;
            switch (aeType)
            {
            case CombatInventoryItem::kMagic:
                fScore = apCombatController->pCurrentCombatStyle->fMagicScoreMult;
                break;
            case CombatInventoryItem::kStaff:
                fScore = apCombatController->pCurrentCombatStyle->fStaffScoreMult;
                break;
            }
            if (afMaxRange > DAT_14371ea70)
                fScore *= DAT_143722bf8;
            fScore *= data.fScore;
        }
    }
    return fScore;
}
}   // namespace f4m_1410503a0

// @f4 0x1410504a0
namespace f4m_1410504a0 {
extern float DAT_142c48d60;
extern float DAT_14371ea70[4];
extern float DAT_143722bf8;

struct Inner
{
    uint8_t unknown000[0x30];
    float unknown030;
    uint8_t unknown034[0xc];
    float unknown040;
};

struct Object
{
    uint8_t unknown000[0x80];
    Inner* inner;
};

float FUN_1410504a0(Object* object, float value, uint32_t mode, float scale)
{
    float result = DAT_142c48d60;
    switch (mode)
    {
    case 4:
        result = object->inner->unknown030;
        break;
    case 6:
        result = object->inner->unknown040;
        break;
    }
    if (DAT_14371ea70[0] < scale)
        result *= DAT_143722bf8;
    return result;
}
}   // namespace f4m_1410504a0

// @f4 0x1410504f0
namespace f4m_1410504f0 {
struct Owner { char pad00[0x10]; };
struct RefCountedRef;
struct LookupResult { void* value; RefCountedRef* keeper; };
struct RefCountedRef { virtual void DeleteThis(uint32_t flags); int32_t refCount; };
extern "C" void FUN_1402f7bf0(LookupResult* result, void* source);
void* FUN_1410504f0(Owner* self)
{
    LookupResult result;
    FUN_1402f7bf0(&result, (char*)self + 0x10);

    RefCountedRef* keeper = result.keeper;
    void* value = result.value;
    if (keeper != NULL && _InterlockedDecrement((long*)&keeper->refCount) == 0)
        keeper->DeleteThis(1);

    return value;
}
}   // namespace f4m_1410504f0

// @f4 0x141050540
namespace f4m_141050540 {
struct ActorHandle_141050540 { unsigned iBits; };
struct CombatHandlePtr_141050540 { struct Actor_141050540* spObject; struct Actor_141050540* pObject; };
struct ActorLookup_141050540 { struct Actor_141050540* pCached; ActorHandle_141050540 h; };

struct MagicCaster_141050540
{
    virtual void m0() {}
    virtual void m1() {}
    virtual void m2() {}
    virtual void m3() {}
    virtual void m4() {}
    virtual void m5() {}
    virtual void m6() {}
    virtual void m7() {}
    virtual void m8() {}
    virtual void m9() {}
    virtual void m10() {}
    virtual void m11() {}
    virtual void m12() {}
    virtual void m13() {}
    virtual void m14() {}
    virtual void m15() {}
    virtual void m16() {}
    virtual void m17() {}
    virtual void m18() {}
    virtual void m19() {}
    virtual void m20() {}
    virtual void m21() {}
    virtual int GetState() { return 0; }
    char pad8[0x28 - 8];
    void* pCurrentSpell;
};

struct RefCountedObject_141050540
{
    virtual void destroying() {}
    virtual void DeleteThis() {}
    volatile long m_uiRefCount;
};

struct Actor_141050540
{
    virtual void a0() {}
    virtual void a1() {}
    virtual void a2() {}
    virtual void a3() {}
    virtual void a4() {}
    virtual void a5() {}
    virtual void a6() {}
    virtual void a7() {}
    virtual void a8() {}
    virtual void a9() {}
    virtual void a10() {}
    virtual void a11() {}
    virtual void a12() {}
    virtual void a13() {}
    virtual void a14() {}
    virtual void a15() {}
    virtual void a16() {}
    virtual void a17() {}
    virtual void a18() {}
    virtual void a19() {}
    virtual void a20() {}
    virtual void a21() {}
    virtual void a22() {}
    virtual void a23() {}
    virtual void a24() {}
    virtual void a25() {}
    virtual void a26() {}
    virtual void a27() {}
    virtual void a28() {}
    virtual void a29() {}
    virtual void a30() {}
    virtual void a31() {}
    virtual void a32() {}
    virtual void a33() {}
    virtual void a34() {}
    virtual void a35() {}
    virtual void a36() {}
    virtual void a37() {}
    virtual void a38() {}
    virtual void a39() {}
    virtual void a40() {}
    virtual void a41() {}
    virtual void a42() {}
    virtual void a43() {}
    virtual void a44() {}
    virtual void a45() {}
    virtual void a46() {}
    virtual void a47() {}
    virtual void a48() {}
    virtual void a49() {}
    virtual void a50() {}
    virtual void a51() {}
    virtual void a52() {}
    virtual void a53() {}
    virtual void a54() {}
    virtual void a55() {}
    virtual void a56() {}
    virtual void a57() {}
    virtual void a58() {}
    virtual void a59() {}
    virtual void a60() {}
    virtual void a61() {}
    virtual void a62() {}
    virtual void a63() {}
    virtual void a64() {}
    virtual void a65() {}
    virtual void a66() {}
    virtual void a67() {}
    virtual void a68() {}
    virtual void a69() {}
    virtual void a70() {}
    virtual void a71() {}
    virtual void a72() {}
    virtual void a73() {}
    virtual void a74() {}
    virtual void a75() {}
    virtual void a76() {}
    virtual void a77() {}
    virtual void a78() {}
    virtual void a79() {}
    virtual void a80() {}
    virtual void a81() {}
    virtual void a82() {}
    virtual void a83() {}
    virtual void a84() {}
    virtual void a85() {}
    virtual void a86() {}
    virtual void a87() {}
    virtual void a88() {}
    virtual void a89() {}
    virtual void a90() {}
    virtual void a91() {}
    virtual void a92() {}
    virtual void a93() {}
    virtual void a94() {}
    virtual void a95() {}
    virtual void a96() {}
    virtual void a97() {}
    virtual void a98() {}
    virtual void a99() {}
    virtual void a100() {}
    virtual void a101() {}
    virtual void a102() {}
    virtual void a103() {}
    virtual void a104() {}
    virtual void a105() {}
    virtual void a106() {}
    virtual void a107() {}
    virtual void a108() {}
    virtual void a109() {}
    virtual void a110() {}
    virtual void a111() {}
    virtual void a112() {}
    virtual void a113() {}
    virtual void a114() {}
    virtual void a115() {}
    virtual void a116() {}
    virtual void a117() {}
    virtual void a118() {}
    virtual void a119() {}
    virtual void a120() {}
    virtual void a121() {}
    virtual void a122() {}
    virtual void a123() {}
    virtual MagicCaster_141050540* GetMagicCaster(unsigned source) { return 0; }
    char pad8[0x20 - 8];
    RefCountedObject_141050540 handleRefObject;
};

struct CombatController_141050540
{
    char pad0[0x68];
    ActorHandle_141050540 hAttacker;
    char pad6c[0x178 - 0x6c];
    Actor_141050540* spCachedAttacker;
};

extern unsigned char DAT_1438cce04[];

void FUN_140023870(ActorHandle_141050540* handle, CombatHandlePtr_141050540* result) throw();
bool FUN_140e13a10(const Actor_141050540* actor) throw();
unsigned FUN_140e11730(Actor_141050540* actor, void* source) throw();

struct CombatInventoryItemMagic_141050540
{
    virtual void b0() {}
    virtual void b1() {}
    virtual void b2() {}
    virtual void b3() {}
    virtual void b4() {}
    virtual void b5() {}
    virtual void b6() {}
    virtual void b7() {}
    virtual void b8() {}
    virtual void b9() {}
    virtual void b10() {}
    virtual bool FUN_141050540(CombatController_141050540* apCombatController) const throw();
    char pad8[0x28 - 8];
    void* pSource;
};

// addr: 0x141050540
// src: Fallout 4 PC_PDB_2019 0x141050540 (CombatInventoryItemMagic::CheckBusy)
bool CombatInventoryItemMagic_141050540::FUN_141050540(CombatController_141050540* apCombatController) const throw()
{
    CombatHandlePtr_141050540 spattacker;
    ActorLookup_141050540 attackerLookup;
    ActorHandle_141050540 hAttackerBits = apCombatController->hAttacker;
    Actor_141050540* pAttacker = apCombatController->spCachedAttacker;
    ActorHandle_141050540* pSelected = (ActorHandle_141050540*)DAT_1438cce04;
    if (pAttacker == nullptr)
        pSelected = &hAttackerBits;
    unsigned iBits = pSelected->iBits;
    attackerLookup.pCached = pAttacker;
    attackerLookup.h.iBits = iBits;
    spattacker.spObject = nullptr;
    Actor_141050540* held = nullptr;
    if (iBits != 0)
    {
        FUN_140023870(&attackerLookup.h, &spattacker);
        held = spattacker.spObject;
        spattacker.pObject = held;
    }
    else
    {
        spattacker.pObject = pAttacker;
    }
    pAttacker = spattacker.pObject;

    MagicCaster_141050540* caster = pAttacker->GetMagicCaster(FUN_140e11730(pAttacker, pSource));
    bool busy = caster->pCurrentSpell != nullptr || (caster->GetState() == 1 && FUN_140e13a10(pAttacker));

    if (held != nullptr)
    {
        RefCountedObject_141050540* ref = &held->handleRefObject;
        if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0)
            ref->DeleteThis();
    }
    return busy;
}
}   // namespace f4m_141050540

// @f4 0x141050640
namespace f4m_141050640 {
// Reasoned: whether both objects (0x10, 0x38) are set.
struct FUN_141050640_Object
{
    bool FUN_141050640() const;

    uint8_t unk00[0x10];
    void*   first;  // 0x10
    uint8_t unk18[0x20];
    void*   second; // 0x38
};

bool FUN_141050640_Object::FUN_141050640() const
{
    if (first && second)
        return true;
    return false;
}
}   // namespace f4m_141050640

// @f4 0x141050660
namespace f4m_141050660 {
// src: PC_PDB_2019 0x141050660 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method and parameter names, slots, bases, layouts, the save helpers' layering)

// src: PDB 1.10.155 (member)
class BGSSaveLoadBuffer
{
public:
    char* pBuffer;
};

// src: PDB 1.10.155 (members, the virtual destructor, SaveDataEndian, ExpandBuffer, the SaveData overloads used here
// and SaveSimpleData, with their parameters); SaveData writes a value of its own size directly and hands any other size
// to SaveDataEndian, and SaveSimpleData grows the buffer when needed, as the game's own copies of them do (SaveData for
// unsigned int 0x140043fe0, float 0x1400088c0; SaveSimpleData<unsigned int> 0x140041a70, SaveSimpleData<float>
// 0x1400086d0)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveData(const unsigned int* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(unsigned int))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(unsigned int), aiUnusuedMetaDataArg);
    }
    void SaveData(const float* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(float))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(float), aiUnusuedMetaDataArg);
    }

    template <class T>
    void SaveSimpleData(T aData)
    {
        unsigned int newPosition = iBufferPosition + sizeof(T);
        if (newPosition > iBufferSize)
            ExpandBuffer(newPosition);
        *reinterpret_cast<T*>(Buffer.pBuffer + iBufferPosition) = aData;
        iBufferPosition = newPosition;
    }

protected:
    void ExpandBuffer(unsigned int);

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

// src: PDB 1.10.155 (base)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
};

class BGSLoadFormBuffer;

class EffectItem;

// src: PDB 1.10.155 (base, GetEffectItemIndex)
class MagicItem : public TESForm
{
public:
    unsigned int GetEffectItemIndex(EffectItem* apEffect) const;
};

// src: PDB 1.10.155 (SaveGame; the size, 0xC)
class CombatRange
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

private:
    uint8_t unknown000[0xC];
};

// src: PDB 1.10.155 (the virtual destructor, DeleteThis, GetObjectType, SaveGame and LoadGame in slots 0 to 4, slots 5
// to 20; the size, 0x38)
class CombatInventoryItem
{
public:
    virtual ~CombatInventoryItem();
    virtual void DeleteThis();
    virtual unsigned int GetObjectType() const = 0;
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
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
    virtual void unknown0a0();

private:
    uint8_t unknown008[0x30];
};

// src: PDB 1.10.155 (base, members, SaveGame, CreateCaster and GetMagic in slots 21 and 22; the size, 0x58)
class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;
    virtual void unknown0a8() = 0;
    virtual MagicItem* GetMagic() const;

private:
    EffectItem* pEffect;
    float fDuration;
    float fMagnitude;
    float fCost;
    CombatRange Range;
};

// Saves the inventory item, then the spell's range, duration, magnitude and cost, and the index of its effect in its
// magic item. The metadata argument is unused by these writes and the game's code shows no value for it: written 0.
void CombatInventoryItemMagic::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const
{
    CombatInventoryItem::SaveGame(apSaveGameBuffer);
    Range.SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveData(&fDuration, sizeof(fDuration), 0);
    apSaveGameBuffer->SaveData(&fMagnitude, sizeof(fMagnitude), 0);
    apSaveGameBuffer->SaveData(&fCost, sizeof(fCost), 0);
    unsigned int uieffectIndex = GetMagic()->GetEffectItemIndex(pEffect);
    apSaveGameBuffer->SaveData(&uieffectIndex, sizeof(uieffectIndex), 0);
}
}   // namespace f4m_141050660

// @f4 0x141050760
namespace f4m_141050760 {
uint64_t FUN_14108b4b0();
uint64_t FUN_1402f8100(uint64_t, uint64_t);
uint64_t FUN_140d06e20(uint64_t, uint64_t, uint32_t, uint32_t);
uint64_t FUN_14104d980(uint64_t, uint64_t);
uint64_t FUN_1408ab020(uint64_t, uint64_t);
uint64_t FUN_1408aaae0(uint64_t, uint64_t);
class DispatchInterface141050760_bd {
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
    virtual void ReservedSlot19() = 0;
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual uint64_t Invoke() = 0;
};

void FUN_141050760(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    FUN_14108b4b0();
    FUN_1402f8100(arg1 + 0x10, arg2);
    FUN_140d06e20(arg2, arg1 + 0x20, 4, 4);
    FUN_14104d980(arg1 + 0x28, arg2);
    FUN_1408ab020(arg1 + 0x24, arg2);
    FUN_1408aaae0(arg1 + 0x4c, arg2);
    FUN_140d06e20(arg2, arg1 + 0x40, 4, 4);
    FUN_140d06e20(arg2, arg1 + 0x44, 4, 4);
    FUN_140d06e20(arg2, arg1 + 0x48, 4, 4);
    outputValue1 = 0;
    FUN_140d06e20(arg2, reinterpret_cast<uintptr_t>(&outputValue1), 4, 4);
    const uint64_t callResult11 = reinterpret_cast<DispatchInterface141050760_bd*>(arg1)->Invoke();
    if (!(callResult11 == 0)) {
        const uint32_t value14 = outputValue1;
        const uint32_t value15 = *reinterpret_cast<const uint32_t*>(callResult11 + 0xa8);
        if (!(value15 <= value14)) {
            const uint64_t value16 = *reinterpret_cast<const uint64_t*>(callResult11 + 0x98);
            const uint64_t value17 = *reinterpret_cast<const uint64_t*>(value16 + (static_cast<uint64_t>(value14) * 8));
            *reinterpret_cast<uint64_t*>(arg1 + 0x38) = value17;
            return;
        }
        *reinterpret_cast<uint64_t*>(arg1 + 0x38) = 0;
        return;
    }
    *reinterpret_cast<uint64_t*>(arg1 + 0x38) = 0;
    return;
}
}   // namespace f4m_141050760

// @f4 0x141050870
namespace f4m_141050870 {
class CombatInventoryItemMagic;

unsigned int FUN_141050870(const CombatInventoryItemMagic*)
{
    return 0x4u;
}
}   // namespace f4m_141050870

// @f4 0x141050880
namespace f4m_141050880 {
uint32_t FUN_141050880(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(value1 + 0x38);
    if (!((value2 & 1) == 0)) {
        if (!(static_cast<uint32_t>(arg2) == 0)) {
            return 0;
        }
        const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0x24);
        return (static_cast<uint32_t>((static_cast<int32_t>(value3) >> 4)) & 15);
    }
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0x24);
    return (static_cast<uint32_t>((static_cast<int32_t>(value3) >> 4)) & 15);
}
}   // namespace f4m_141050880

// @f4 0x1410508b0
namespace f4m_1410508b0 {
uint64_t FUN_1402f7bf0(uint64_t, uint64_t);
class DispatchInterface1410508b0_31 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

uint64_t FUN_1410508b0(uint64_t arg1)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    uint64_t result;
    FUN_1402f7bf0(reinterpret_cast<uintptr_t>(&localState1), arg1 + 0x10);
    const uint64_t value201 = localState1.value2;
    const uint64_t value251 = localState1.value1;
    if (!(value201 == 0)) {
        const uint32_t atomicValue351 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value201 + 0x8)->fetch_sub(1) - 1);
        if (!(atomicValue351 != 0)) {
            const uint64_t value411 = *reinterpret_cast<const uint64_t*>(value201);
            reinterpret_cast<DispatchInterface1410508b0_31*>(value201)->Invoke(1);
        }
    }
    if (!(value251 == 0)) {
        const uint64_t value561 = *reinterpret_cast<const uint64_t*>(value251 + 0xd0);
        result = value561;
    } else {
        result = static_cast<uint64_t>(0);
    }
    return result;
}
}   // namespace f4m_1410508b0

// @f4 0x141050910
namespace f4m_141050910 {
class CombatInventoryItemStaff;
enum class CombatInventoryItemType { kStaff = 6, kPotion = 7, kScroll = 8 };

// src: RTTI and the item type shared by each caster specialization.
CombatInventoryItemType GetType(const CombatInventoryItemStaff*)
{
    return CombatInventoryItemType::kStaff;
}
}   // namespace f4m_141050910

// @f4 0x141050920
namespace f4m_141050920 {
class CombatInventoryItemPotion;

// src: RTTI (slot 11 of CombatInventoryItemPotion's vtable, shared with 16 other vtables); the function's name is not known. It returns false.
bool FUN_141050920(CombatInventoryItemPotion* object)
{
    return false;
}
}   // namespace f4m_141050920

// @f4 0x141050930
namespace f4m_141050930 {
class CombatInventoryItemPotion;
enum class CombatInventoryItemType { kStaff = 6, kPotion = 7, kScroll = 8 };

// src: RTTI and the item type shared by each caster specialization.
CombatInventoryItemType GetType(const CombatInventoryItemPotion*)
{
    return CombatInventoryItemType::kPotion;
}
}   // namespace f4m_141050930

// @f4 0x141050940
namespace f4m_141050940 {
class CombatInventoryItemScroll;
enum class CombatInventoryItemType { kStaff = 6, kPotion = 7, kScroll = 8 };

// src: RTTI and the item type shared by each caster specialization.
CombatInventoryItemType GetType(const CombatInventoryItemScroll*)
{
    return CombatInventoryItemType::kScroll;
}
}   // namespace f4m_141050940

// @f4 0x141050950
namespace f4m_141050950 {
unsigned __int64* FUN_141050950(unsigned __int64* destination, unsigned __int64 value)
{
    *destination = value;
    return destination;
}
}   // namespace f4m_141050950

// @f4 0x141050960
namespace f4m_141050960 {
void FUN_140011500(void* target);

int32_t FUN_141050960(void** owner)
{
    FUN_140011500(*owner);
    return true;
}
}   // namespace f4m_141050960

// @f4 0x141050990
namespace f4m_141050990 {
void FUN_1400115b0(void* target);

int32_t FUN_141050990(void** owner)
{
    FUN_1400115b0(*owner);
    return true;
}
}   // namespace f4m_141050990

// @f4 0x1410509f0
namespace f4m_1410509f0 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd8;

void FUN_140006840(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_1410509f0(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_140006840((char*)DAT_1438ccfd8 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_1410509f0

// @f4 0x141050a70
namespace f4m_141050a70 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_141050a70(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141050a70

// @f4 0x141050af0
namespace f4m_141050af0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_141050af0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141050af0

// @f4 0x141050b80
namespace f4m_141050b80 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_141050b80(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_141050b80

// @f4 0x141050ba0
namespace f4m_141050ba0 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* apManager, void* apArg);

bool FUN_141050ba0(void* apArg)
{
	FUN_140004050(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_141050ba0

// @f4 0x141050bf0
namespace f4m_141050bf0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141050bf0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_141050bf0

// @f4 0x141050c40
namespace f4m_141050c40 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141050c40(ManagedObject* const& object)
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
}   // namespace f4m_141050c40

// @f4 0x141050cc0
namespace f4m_141050cc0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141050cc0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_141050cc0

// @f4 0x141050d10
namespace f4m_141050d10 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141050d10(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_141050d10

// @f4 0x141050d90
namespace f4m_141050d90 {
// src: modding community (TESForm_141050d90, formType at 0x1A)
struct TESForm_141050d90
{
    uint64_t vtable;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint16_t unk18;
    uint8_t formType;
};

void FUN_140011500(void* array, TESForm_141050d90* const& form);

struct FormTypeFilter_141050d90
{
    const uint8_t* formType;
    void** array;
};

uint32_t FUN_141050d90(const FormTypeFilter_141050d90* filter, TESForm_141050d90* const& form)
{
    if (form->formType == *filter->formType)
    {
        FUN_140011500(*filter->array, form);
    }
    return 1;
}
}   // namespace f4m_141050d90

// @f4 0x141050dd0
namespace f4m_141050dd0 {
void FUN_1400115b0(void* apArg1);

int FUN_141050dd0(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_141050dd0

// @f4 0x141050e60
namespace f4m_141050e60 {
struct Form_141050e60
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_141050e60
{
    void* unk00;
};

void FUN_1400115b0(void* collector, Form_141050e60** form);

struct Functor_141050e60
{
    const uint8_t* formType;
    Collector_141050e60** collector;

    uint32_t operator()(Form_141050e60** form) const
    {
        if ((*form)->formType == *formType)
            FUN_1400115b0((*collector)->unk00, form);
        return 1;
    }
};

uint32_t FUN_141050e60(Functor_141050e60* self, Form_141050e60** form)
{
    return (*self)(form);
}
}   // namespace f4m_141050e60

// @f4 0x141050ee0
namespace f4m_141050ee0 {
// Each element is tested against two values carried by the caller's context.
int FUN_141050f60(void* element, void* first, void* second);

struct MatchContext {
    void* first;
    void* second;
};

struct PointerList {
    void** entries;
    uint64_t allocator;
    uint32_t count;

    void** begin() const { return count == 0 ? 0 : entries; }
    void** end() const { return count == 0 ? 0 : entries + count; }
};

// Returns the failing test result, or 1 when every entry passed.
int FUN_141050ee0(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = FUN_141050f60(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_141050ee0

// @f4 0x141050f60
namespace f4m_141050f60 {
struct SearchTreeNode;

// A pointer walk over a node array.
struct SearchTreeNodeIter {
    SearchTreeNode** ptr;
    SearchTreeNodeIter(SearchTreeNode** p) : ptr(p) {}
    bool operator!=(const SearchTreeNodeIter& other) const { return ptr != other.ptr; }
    void operator++() { ++ptr; }
    SearchTreeNode* operator*() const { return *ptr; }
};

struct SearchTreeNodeArray {
    SearchTreeNode** data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;
    SearchTreeNodeIter begin() const { return SearchTreeNodeIter(size == 0 ? 0 : data); }
    SearchTreeNodeIter end() const { return SearchTreeNodeIter(size == 0 ? 0 : data + size); }
};

struct SearchTreeKey {
    void* value;
};

struct SearchTreeNode {
    char header[0x20];
    SearchTreeNodeArray children;
    uint32_t flags;
    void* value;

    bool IsSearchable() const { return !((flags >> 1) & 1); }
};

// src: reasoned name (walks the tree; returns 0 once a leaf holding the key's value is found, 1 to keep searching)
int SearchTreeNode_FindValue(SearchTreeNode* node, void* context, SearchTreeKey** key)
{
    if (node->children.size != 0) {
        if (node->IsSearchable()) {
            int result = 1;
            for (SearchTreeNode* child : node->children) {
                result = SearchTreeNode_FindValue(child, context, key);
                if (result != 1) {
                    break;
                }
            }
            return result;
        }
        return 1;
    }
    return node->value != (*key)->value;
}
}   // namespace f4m_141050f60
