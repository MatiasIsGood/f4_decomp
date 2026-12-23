// src/f4staging/f4blk_140ea0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>

// @f4 0x140ea0630
namespace f4m_140ea0630 {
struct Inner_140ea0630;
void FUN_140e3c9c0(Inner_140ea0630* inner, void* owner, bool flag);

struct Owner_140ea0630 {
    char pad[0x300];
    Inner_140ea0630* inner;
};

void FUN_140ea0630(Owner_140ea0630* self) {
    FUN_140e3c9c0(self->inner, self, true);
}
}   // namespace f4m_140ea0630

// @f4 0x140ea0650
namespace f4m_140ea0650 {
// addr: 0x140ea0650
// src: PC_PDB_2019 0x140ea0650
// src: public symbol name, PC_PDB_2019 0x140ea0650

class NiAVObject_140ea0650;

class ExtraDataList_140ea0650
{
public:
    // ExtraDataList::SetRefractionPropertyExtra
    void FUN_14008aad0(bool abEnable, float afPower);
};

class AIProcess_140ea0650
{
public:
    // AIProcess::GetScriptRefractionPower
    float FUN_140e77ff0() const;
};

class PipboyManager_140ea0650
{
public:
    // PipboyManager::QPipboyActive
    bool FUN_140c1ffd0() const;
    // PipboyManager::RefreshPipboyRenderSurface
    void FUN_140c20a20();
};

// BSLightingShaderProperty::SetRefractionRecurse
void FUN_1427cd3f0(NiAVObject_140ea0650* apObject, bool abEnable, float afPower, bool abFirst);

extern PipboyManager_140ea0650* DAT_1459d9dd0;

// PlayerCharacter
class PlayerCharacter_140ea0650
{
public:
    virtual void v000();
    virtual void v001();
    virtual void v002();
    virtual void v003();
    virtual void v004();
    virtual void v005();
    virtual void v006();
    virtual void v007();
    virtual void v008();
    virtual void v009();
    virtual void v010();
    virtual void v011();
    virtual void v012();
    virtual void v013();
    virtual void v014();
    virtual void v015();
    virtual void v016();
    virtual void v017();
    virtual void v018();
    virtual void v019();
    virtual void v020();
    virtual void v021();
    virtual void v022();
    virtual void v023();
    virtual void v024();
    virtual void v025();
    virtual void v026();
    virtual void v027();
    virtual void v028();
    virtual void v029();
    virtual void v030();
    virtual void v031();
    virtual void v032();
    virtual void v033();
    virtual void v034();
    virtual void v035();
    virtual void v036();
    virtual void v037();
    virtual void v038();
    virtual void v039();
    virtual void v040();
    virtual void v041();
    virtual void v042();
    virtual void v043();
    virtual void v044();
    virtual void v045();
    virtual void v046();
    virtual void v047();
    virtual void v048();
    virtual void v049();
    virtual void v050();
    virtual void v051();
    virtual void v052();
    virtual void v053();
    virtual void v054();
    virtual void v055();
    virtual void v056();
    virtual void v057();
    virtual void v058();
    virtual void v059();
    virtual void v060();
    virtual void v061();
    virtual void v062();
    virtual void v063();
    virtual void v064();
    virtual void v065();
    virtual void v066();
    virtual void v067();
    virtual void v068();
    virtual void v069();
    virtual void v070();
    virtual void v071();
    virtual void v072();
    virtual void v073();
    virtual void v074();
    virtual void v075();
    virtual void v076();
    virtual void v077();
    virtual void v078();
    virtual void v079();
    virtual void v080();
    virtual void v081();
    virtual void v082();
    virtual void v083();
    virtual void v084();
    virtual void v085();
    virtual void v086();
    virtual void v087();
    virtual void v088();
    virtual void v089();
    virtual void v090();
    virtual void v091();
    virtual void v092();
    virtual void v093();
    virtual void v094();
    virtual void v095();
    virtual void v096();
    virtual void v097();
    virtual void v098();
    virtual void v099();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    // Get3D
    virtual NiAVObject_140ea0650* v139(bool abFirstPerson) const;

    char pad_0008[0xF8];
    ExtraDataList_140ea0650* extraList;      // 0x100
    char pad_0108[0x1F8];
    AIProcess_140ea0650* currentProcess;     // 0x300

    // PlayerCharacter::SetRefraction
    void FUN_140ea0650(bool abEnable, float afRefractionPower);
};

void PlayerCharacter_140ea0650::FUN_140ea0650(bool abEnable, float afRefractionPower)
{
    float fPower = afRefractionPower;
    if (abEnable && !(afRefractionPower > 0.0f) && currentProcess)
        fPower = currentProcess->FUN_140e77ff0();
    bool bEnable = abEnable;
    if (abEnable && !(fPower > 0.0f))
        bEnable = false;
    FUN_1427cd3f0(v139(true), bEnable, fPower, true);
    FUN_1427cd3f0(v139(false), bEnable, fPower, true);
    extraList->FUN_14008aad0(bEnable, afRefractionPower);
    if (DAT_1459d9dd0->FUN_140c1ffd0())
        DAT_1459d9dd0->FUN_140c20a20();
}
}   // namespace f4m_140ea0650

// @f4 0x140ea0b10
namespace f4m_140ea0b10 {
// src: PC_PDB_2019 0x140ea0b10

class TESForm {
public:
};

class TESWorldSpace : public TESForm {
public:
};

class TESObjectCELL : public TESForm {
public:
    char pad_00[0x40];
    unsigned char cCellFlags;
    char pad_41[0xc8 - 0x41];
    TESWorldSpace* pWorldSpace;      // +0xc8

    bool IsInteriorCell() const throw() { return (cCellFlags & 1) != 0; }
    TESWorldSpace* GetWorldSpace() const throw() { return IsInteriorCell() ? 0 : pWorldSpace; }
};

struct __declspec(align(16)) NiPoint3A {
    union {
        struct { float x, y, z; };
        __m128 m;
    };
    NiPoint3A& operator=(const NiPoint3A& o) throw() { m = o.m; return *this; }
};

struct BSHandleRefObject {
    virtual ~BSHandleRefObject() throw();
    virtual void DeleteThis() throw();
    volatile long m_refCount;

    void IncRef() throw() { _InterlockedIncrement(&m_refCount); }
    void DecRef() throw() {
        if (((_InterlockedExchangeAdd(&m_refCount, -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
    NiPointer() throw() : m_pObject(0) {}
    ~NiPointer() throw() {
        if (m_pObject)
            m_pObject->DecRef();
    }
    NiPointer& operator=(T* pNew) throw() {
        if (m_pObject != pNew) {
            T* pOld = m_pObject;
            if (pNew)
                pNew->IncRef();
            m_pObject = pNew;
            if (pOld)
                pOld->DecRef();
        }
        return *this;
    }
    T* operator->() const throw() { return m_pObject; }
    operator T*() const throw() { return m_pObject; }
};

class Actor {
public:
    char pad_00[0x20];
    BSHandleRefObject m_refObj;      // +0x20
    char pad_30[0xb8 - 0x30];
    TESObjectCELL* pParentCell;      // +0xb8
    char pad_c0[0xd0 - 0xc0];
    NiPoint3A kLocation;             // +0xd0

    void IncRef() throw() { m_refObj.IncRef(); }
    void DecRef() throw() { m_refObj.DecRef(); }
    bool GetMount(NiPointer<Actor>& apMount) const throw();
};

class PlayerCharacter : public Actor {
public:
    char pad_e0[0x700 - 0xe0];
    NiPoint3A LastKnownGoodPosition; // +0x700
    char pad_710[0xc20 - 0x710];
    TESForm* pLastKnownGoodLocation; // +0xc20
    char pad_c28[3600 - 0xc28];

    void SetLastKnownGoodPosition();
};

// src: PC_PDB_2019 0x140ea0b10
void PlayerCharacter::SetLastKnownGoodPosition()
{
    NiPointer<Actor> spactorToMove;
    if (!GetMount(spactorToMove))
        spactorToMove = this;

    LastKnownGoodPosition = spactorToMove->kLocation;

    if (spactorToMove->pParentCell && spactorToMove->pParentCell->GetWorldSpace())
        pLastKnownGoodLocation = spactorToMove->pParentCell->GetWorldSpace();
    else
        pLastKnownGoodLocation = spactorToMove->pParentCell;
}
}   // namespace f4m_140ea0b10

// @f4 0x140ea0c00
namespace f4m_140ea0c00 {
// The player's biped: the first-person one when the player is not visible in third person and has one, otherwise the
// actor's own.
// Written from the game's code with CommonLibF4's names.


// Private stand-ins until include/ has the types.

// src: RTTI (BipedAnim)
class BipedAnim;

// src: CommonLibF4 BSTSmartPointer.h (one pointer)
template <class T>
class BSTSmartPointer
{
public:
    T* get() const { return _ptr; }

    T* _ptr;
};

// src: RTTI (TESObjectREFR); slots 00-8D named by their offset, Is3rdPersonVisible (8E) after CommonLibF4 TESObjectREFRs.h
class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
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
    virtual void unknown0A0();
    virtual void unknown0A8();
    virtual void unknown0B0();
    virtual void unknown0B8();
    virtual void unknown0C0();
    virtual void unknown0C8();
    virtual void unknown0D0();
    virtual void unknown0D8();
    virtual void unknown0E0();
    virtual void unknown0E8();
    virtual void unknown0F0();
    virtual void unknown0F8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1A0();
    virtual void unknown1A8();
    virtual void unknown1B0();
    virtual void unknown1B8();
    virtual void unknown1C0();
    virtual void unknown1C8();
    virtual void unknown1D0();
    virtual void unknown1D8();
    virtual void unknown1E0();
    virtual void unknown1E8();
    virtual void unknown1F0();
    virtual void unknown1F8();
    virtual void unknown200();
    virtual void unknown208();
    virtual void unknown210();
    virtual void unknown218();
    virtual void unknown220();
    virtual void unknown228();
    virtual void unknown230();
    virtual void unknown238();
    virtual void unknown240();
    virtual void unknown248();
    virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();
    virtual void unknown270();
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2A0();
    virtual void unknown2A8();
    virtual void unknown2B0();
    virtual void unknown2B8();
    virtual void unknown2C0();
    virtual void unknown2C8();
    virtual void unknown2D0();
    virtual void unknown2D8();
    virtual void unknown2E0();
    virtual void unknown2E8();
    virtual void unknown2F0();
    virtual void unknown2F8();
    virtual void unknown300();
    virtual void unknown308();
    virtual void unknown310();
    virtual void unknown318();
    virtual void unknown320();
    virtual void unknown328();
    virtual void unknown330();
    virtual void unknown338();
    virtual void unknown340();
    virtual void unknown348();
    virtual void unknown350();
    virtual void unknown358();
    virtual void unknown360();
    virtual void unknown368();
    virtual void unknown370();
    virtual void unknown378();
    virtual void unknown380();
    virtual void unknown388();
    virtual void unknown390();
    virtual void unknown398();
    virtual void unknown3A0();
    virtual void unknown3A8();
    virtual void unknown3B0();
    virtual void unknown3B8();
    virtual void unknown3C0();
    virtual void unknown3C8();
    virtual void unknown3D0();
    virtual void unknown3D8();
    virtual void unknown3E0();
    virtual void unknown3E8();
    virtual void unknown3F0();
    virtual void unknown3F8();
    virtual void unknown400();
    virtual void unknown408();
    virtual void unknown410();
    virtual void unknown418();
    virtual void unknown420();
    virtual void unknown428();
    virtual void unknown430();
    virtual void unknown438();
    virtual void unknown440();
    virtual void unknown448();
    virtual void unknown450();
    virtual void unknown458();
    virtual void unknown460();
    virtual void unknown468();
    virtual bool Is3rdPersonVisible() const;
};

// src: RTTI (Actor; TESObjectREFR first)
class Actor : public TESObjectREFR
{
public:
    const BSTSmartPointer<BipedAnim>& FUN_140d88810() const;   // Actor::GetBiped() (src: CommonLibF4 TESObjectREFRs.h, slot A2)
};

// src: RTTI (PlayerCharacter; Actor first), firstPersonBipedAnim after CommonLibF4 PlayerCharacter.h
class PlayerCharacter : public Actor
{
public:
    const BSTSmartPointer<BipedAnim>& GetBiped() const;   // src: CommonLibF4 TESObjectREFRs.h (TESObjectREFR slot A2; vtable from the f4decomp symbol map)

    unsigned char unknown008[0xB68];
    BSTSmartPointer<BipedAnim> firstPersonBipedAnim;   // B70
};

const BSTSmartPointer<BipedAnim>& PlayerCharacter::GetBiped() const
{
    if (!Is3rdPersonVisible() && firstPersonBipedAnim.get())
        return firstPersonBipedAnim;
    return FUN_140d88810();
}
}   // namespace f4m_140ea0c00

// @f4 0x140ea0c40
namespace f4m_140ea0c40 {
extern "C" void FUN_140ea0c40(void* self)
{
    uint8_t* obj = reinterpret_cast<uint8_t*>(self);
    void** vtable = *reinterpret_cast<void***>(obj);
    typedef bool (*Func470)(void*);
    bool result = reinterpret_cast<Func470>(vtable[0x470 / 8])(obj);
    typedef void (*Func508)(void*, uint8_t);
    reinterpret_cast<Func508>(vtable[0x508 / 8])(obj, result ? 0 : 1);
}
}   // namespace f4m_140ea0c40

// @f4 0x140ea0c80
namespace f4m_140ea0c80 {
// The player's biped: the first-person one when asked for it, otherwise the actor's own (Actor's version of the slot without the flag).
// Written from the game's code with CommonLibF4's names.


// Private stand-ins until include/ has the types.

// src: RTTI (BipedAnim)
class BipedAnim;

// src: CommonLibF4 BSTSmartPointer.h (one pointer)
template <class T>
class BSTSmartPointer
{
public:
    T* _ptr;
};

// src: RTTI (Actor)
class Actor
{
public:
    virtual ~Actor();

    const BSTSmartPointer<BipedAnim>& FUN_140d88810() const;   // Actor::GetBiped() (src: CommonLibF4 TESObjectREFRs.h, slot A2)
};

// src: RTTI (PlayerCharacter; Actor first), firstPersonBipedAnim after CommonLibF4 PlayerCharacter.h
class PlayerCharacter : public Actor
{
public:
    const BSTSmartPointer<BipedAnim>& GetBiped(bool firstPerson) const;   // src: CommonLibF4 TESObjectREFRs.h (TESObjectREFR slot A1; vtable from the f4decomp symbol map)

    unsigned char unknown008[0xB68];
    BSTSmartPointer<BipedAnim> firstPersonBipedAnim;   // B70
};

const BSTSmartPointer<BipedAnim>& PlayerCharacter::GetBiped(bool firstPerson) const
{
    if (firstPerson)
        return firstPersonBipedAnim;
    return FUN_140d88810();
}
}   // namespace f4m_140ea0c80

// @f4 0x140ea0ca0
namespace f4m_140ea0ca0 {
struct TargetStruct
{
    uint8_t unk00[0xb70];
    void* unk1b0;
};

extern "C" bool FUN_140ea0ca0(TargetStruct* self, void** other)
{
    void* val = self->unk1b0;
    if (val != nullptr)
    {
        if (val == other[0])
        {
            return true;
        }
    }

    return false;
}
}   // namespace f4m_140ea0ca0

// @f4 0x140ea0cc0
namespace f4m_140ea0cc0 {
extern void* DAT_145ac64f0;
void FUN_140d5d3f0(void*);

void FUN_140ea0cc0()
{
    FUN_140d5d3f0(DAT_145ac64f0);
}
}   // namespace f4m_140ea0cc0

// @f4 0x140ea0ce0
namespace f4m_140ea0ce0 {
struct Object_140ea0ce0
{
    void* vtable;
    uint8_t unk08[0xa8 - 0x08];
    float unka8;
    uint8_t unkac[0xd8 - 0xac];
    float unkd8;
};

extern "C" float FUN_140d86b20(Object_140ea0ce0* actor);
extern "C" Object_140ea0ce0* FUN_140d3c6b0();

struct Vtable_140ea0ce0
{
    void* unk00[0x470 / sizeof(void*)];
    bool (*unk470)(Object_140ea0ce0* actor);
};

float FUN_140ea0ce0(Object_140ea0ce0* actor)
{
    Vtable_140ea0ce0* vtable = (Vtable_140ea0ce0*)actor->vtable;
    if (vtable->unk470(actor))
        return FUN_140d86b20(actor);

    Object_140ea0ce0* other = FUN_140d3c6b0();
    return other->unka8 - actor->unkd8;
}
}   // namespace f4m_140ea0ce0

// @f4 0x140ea0d30
namespace f4m_140ea0d30 {
class NiAVObject;
class BipedAnim;

class TESForm {
public:
    virtual ~TESForm();
};

class TESObjectWEAP : public TESForm {
public:
    uint8_t GetWeaponType() const { return *((const uint8_t*)this + 0x2cf); }
};

template <class T>
class BGSObjectInstanceT {
public:
    T* pObject;
    void* pInstanceData;
};

class BGSEquipIndex {
public:
    uint32_t uiIndex;
};

enum BIPED_OBJECT { BIPED_OBJECT_NONE = 0 };

class BipedHolder {
public:
    BipedAnim* pBiped;
};

class VATS;
extern VATS* DAT_1458e2a30;
class VATS {
public:
    void QuitVATSPlayback(bool a, bool b, bool c);
    int GetMode() const { return *(const int*)((const char*)this + 0x40); }
};

class TESObjectREFR : public TESForm {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void vf140();
    virtual void vf141();
    virtual void vf142();
    virtual void vf143();
    virtual void vf144();
    virtual void vf145();
    virtual void vf146();
    virtual void vf147();
    virtual void vf148();
    virtual void vf149();
    virtual void vf150();
    virtual void vf151();
    virtual void vf152();
    virtual void vf153();
    virtual void vf154();
    virtual void vf155();
    virtual void vf156();
    virtual void vf157();
    virtual void vf158();
    virtual void vf159();
    virtual BipedHolder* GetBiped(bool abFirstPerson);
    virtual NiAVObject* Get3D() const;
};

class BipedAnim {
public:
    static BIPED_OBJECT GetBipedObject(TESObjectREFR* arRef, TESForm* apObject, BGSEquipIndex aEquipIndex);
    void RemoveBipedWeapon(BIPED_OBJECT aeObject, bool abQueue3DTasks);
};

namespace PerkUtilities { void RemoveGrenadeTrajectory(); }

class Actor : public TESObjectREFR {
public:
    virtual void RemoveWeapon(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, BGSEquipIndex aEquipIndex, bool abQueue3DTasks);
};

class PlayerCharacter : public Actor {
public:
    virtual void RemoveWeapon(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, BGSEquipIndex aEquipIndex, bool abQueue3DTasks);
};

// src: PC_PDB_2019 0x140ea0d30
void PlayerCharacter::RemoveWeapon(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, BGSEquipIndex aEquipIndex, bool abQueue3DTasks)
{
    if (TESObjectREFR::Get3D()) {
        BipedHolder* holder = GetBiped(true);
        if (DAT_1458e2a30 && DAT_1458e2a30->GetMode() == 1)
            DAT_1458e2a30->QuitVATSPlayback(false, true, false);
        BipedAnim* biped = holder->pBiped;
        if (biped) {
            BIPED_OBJECT slot = BipedAnim::GetBipedObject(this, arWeapon.pObject, aEquipIndex);
            biped->RemoveBipedWeapon(slot, abQueue3DTasks);
        }
        Actor::RemoveWeapon(arWeapon, aEquipIndex, abQueue3DTasks);
        if (arWeapon.pObject) {
            uint8_t t = arWeapon.pObject->GetWeaponType();
            if ((uint8_t)(t - 10) <= 1)
                PerkUtilities::RemoveGrenadeTrajectory();
        }
    }
}
}   // namespace f4m_140ea0d30

// @f4 0x140ea0e00
namespace f4m_140ea0e00 {
struct Type_1458d0898;

struct Type_1458d0898
{
	char pad00[0x1e0];
	unsigned int u1e0;
};

extern Type_1458d0898* DAT_1458d0898;
unsigned char FUN_140e04080();

unsigned char FUN_140ea0e00()
{
	unsigned char r0 = FUN_140e04080();
	if ((unsigned char)r0)
	{
	Type_1458d0898* v0 = DAT_1458d0898;
	if (DAT_1458d0898->u1e0 <= 0)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_140ea0e00

// @f4 0x140ea0e40
namespace f4m_140ea0e40 {
extern int DAT_1458e2998;
extern const char* DAT_143731d38;
extern const char* DAT_14372e840;
extern const char* DAT_14372e828;
extern const char* DAT_14372e858;
extern void* DAT_1458d0ae8;
extern char DAT_142c4bb83[];
extern char DAT_142d45538[];
extern void* DAT_142c9a440[];

struct Session_140ea0e40
{
    uint8_t unk00[0xf8];          
    void* unkF8;                   
    uint8_t unk100[0xb00];        
    void* unkC00;                  
};

struct RefCounted_140ea0e40
{
    virtual void unk00(uint32_t flags) = 0;

    uint32_t refCount;             
};

struct CellInterface_140ea0e40
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual const char* unk40();
};

struct Record_140ea0e40
{
    uint8_t unk00[0x68];                  
    CellInterface_140ea0e40 unk68;        
    uint8_t unk70[0x25f];                 
    uint8_t kind;                         
};

struct Holder_140ea0e40
{
    Record_140ea0e40* record;             
    RefCounted_140ea0e40* owner;          
};

struct Object_140ea0e40
{
    void** vtable;                        
    uint32_t unk08;                       
    void (*unk10)();                      
};

struct Locals_140ea0e40
{
    Holder_140ea0e40 holder;              
    char formatBuffer[0x100];             
};

extern "C" void FUN_140dffd00(Session_140ea0e40* session, Holder_140ea0e40* holder, int context);
extern "C" void* FUN_140e11000(Session_140ea0e40* session, int context);
extern "C" const char* FUN_1401ac610(void* target, Record_140ea0e40* record, uint32_t flags);
extern "C" void FUN_1412ada10(void* ui, const char* title, const char* message, void* callback, uint32_t flags, uint8_t extra);
extern "C" void FUN_1412ada60(void* ui, const char* title, const char* message, void* callback, uint32_t flags, uint8_t extra, uint8_t extra2);
extern "C" void FUN_140ea0fd0();

int FormatTextBuffer(char* buffer, uint64_t size, const char* format, ...);
void* AllocateDefaultAlignedBytes(uint64_t size);

void FUN_140ea0e40(Session_140ea0e40* session, void* argument)
{
    Locals_140ea0e40 locals;

    FUN_140dffd00(session, &locals.holder, DAT_1458e2998);

    Record_140ea0e40* record = locals.holder.record;
    RefCounted_140ea0e40* owner = locals.holder.owner;

    if (owner != 0 && _InterlockedDecrement(reinterpret_cast<long*>(&owner->refCount)) == 0)
        owner->unk00(1);

    if (argument == 0)
        return;

    const char* message;
    if (record == 0 || record->kind == 0)
    {
        message = DAT_14372e828;
    }
    else if (record->kind == 8)
    {
        message = DAT_143731d38;
    }
    else if (FUN_140e11000(session, DAT_1458e2998) != 0)
    {
        message = DAT_14372e840;
    }
    else
    {
        void* target = session->unkF8;
        session->unkC00 = argument;

        const char* detail;
        if (target != 0)
            detail = FUN_1401ac610(target, record, 0);
        else
            detail = record->unk68.unk40();

        FormatTextBuffer(locals.formatBuffer, 0x100, DAT_142d45538, DAT_14372e858, detail);

        Object_140ea0e40* callback = static_cast<Object_140ea0e40*>(AllocateDefaultAlignedBytes(0x18));
        if (callback != 0)
        {
            void** callbackVtable = DAT_142c9a440;
            callback->unk08 = 0;
            callback->vtable = callbackVtable;
            callback->unk10 = FUN_140ea0fd0;
        }

        FUN_1412ada60(DAT_1458d0ae8, DAT_142c4bb83, locals.formatBuffer, callback, 0x1a, 0, 0);
        return;
    }

    FUN_1412ada10(DAT_1458d0ae8, DAT_142c4bb83, message, 0, 0x1a, 0);
}
}   // namespace f4m_140ea0e40
