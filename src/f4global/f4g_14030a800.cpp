#include "f4_common.h"
#include "Actor.h"
#include "NiPointer.h"
#include "Setting.h"

class TESNPC;
class TESFaction;
class TESKey;

// src: PC_PDB_2019 for the component; reasoned names for the bounds of a bound object.
class TESBoundObject : public TESForm {
public:
    struct BoundPoint {
        short x;
        short y;
        short z;
    };

    BoundPoint boundMin;
    BoundPoint boundMax;
    BaseFormComponent objectTemplate;
    BSTArray<void*, BSTArrayHeapAllocator> objectTemplateItems;
    BaseFormComponent previewTransform;
    TESForm* pPreviewTransform;
    BGSSoundTagComponent* pSoundTagComponent;
};

// src: PC_PDB_2019 for the component and GetFactionRank.
class TESActorBaseData : public BaseFormComponent {
public:
    char GetFactionRank(const TESFaction* apFaction, bool abIsPlayer) const;
};

// src: reasoned layout for the actor base's form and faction data.
class TESActorBase : public TESBoundObject, public TESActorBaseData {};

// src: PC_PDB_2019 for the class; its record is not read here.
class TESNPC : public TESActorBase {};

// src: reasoned name for the global's numeric value and editor identifier.
class TESGlobal : public TESForm {
public:
    char* pEditorID;
    unsigned short sEditorIDLength;
    unsigned short sEditorIDCapacity;
    char cValueType;
    float fValue;
};

// src: reasoned names for lock level, key, and state.
struct REFR_LOCK {
    enum { kLocked = 1 };

    unsigned char cBaseLevel;
    TESKey* pKey;
    unsigned char cFlags;
    unsigned int uiNumTries;
};

// src: PC_PDB_2019 for the door lock layout.
class DoorLock {
public:
    REFR_LOCK LockData;
    TESObjectCELL* pDoorCell;
    TESObjectCELL* pTeleportDoorCell;
    TESForm* pOwnershipForm;
    int iOwnershipRank;
    TESGlobal* pOwnershipGlobal;

    bool IsAnOwner(Actor* apActor, bool abUseFaction) const;
};

// src: PC_PDB_2019 for the class and GetOwnerFactionFriendshipValue.
class PlayerCharacter : public Actor {};

// src: PC_PDB_2019 for the relationship between two actor bases.
class BGSRelationship {
public:
    static int GetRelationshipFavorPointsValue(const TESNPC* apNPC1, const TESNPC* apNPC2);
};

// The vtable of a reference as far as this function calls it: slot 127 returns the bound object the reference stands
// in for, null for a plain reference or an actor (the base object is used then). The shared headers do not list the
// virtuals of TESObjectREFR yet, so the slots before it are unnamed.
class TESObjectREFRVirtuals {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk3A();
    virtual void Unk3B();
    virtual void Unk3C();
    virtual void Unk3D();
    virtual void Unk3E();
    virtual void Unk3F();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk4A();
    virtual void Unk4B();
    virtual void Unk4C();
    virtual void Unk4D();
    virtual void Unk4E();
    virtual void Unk4F();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual void Unk58();
    virtual void Unk59();
    virtual void Unk5A();
    virtual void Unk5B();
    virtual void Unk5C();
    virtual void Unk5D();
    virtual void Unk5E();
    virtual void Unk5F();
    virtual void Unk60();
    virtual void Unk61();
    virtual void Unk62();
    virtual void Unk63();
    virtual void Unk64();
    virtual void Unk65();
    virtual void Unk66();
    virtual void Unk67();
    virtual void Unk68();
    virtual void Unk69();
    virtual void Unk6A();
    virtual void Unk6B();
    virtual void Unk6C();
    virtual void Unk6D();
    virtual void Unk6E();
    virtual void Unk6F();
    virtual void Unk70();
    virtual void Unk71();
    virtual void Unk72();
    virtual void Unk73();
    virtual void Unk74();
    virtual void Unk75();
    virtual void Unk76();
    virtual void Unk77();
    virtual void Unk78();
    virtual void Unk79();
    virtual void Unk7A();
    virtual void Unk7B();
    virtual void Unk7C();
    virtual void Unk7D();
    virtual void Unk7E();
    virtual TESBoundObject* GetLeveledBaseObject();   // slot 127 (+0x3f8)
};

// src: PC_PDB_2019 0x140da4320
TESNPC* FUN_140da4320(const Actor* apActor);   // Actor::GetNPC
// src: PC_PDB_2019 0x14040bc80
TESBoundObject* FUN_14040bc80(const TESObjectREFR* apRef);   // TESObjectREFR::GetOriginalObjectReference

// src: PC_PDB_2019 0x140eb7540
int FUN_140eb7540(PlayerCharacter* apPlayer, TESFaction* apFaction);   // PlayerCharacter::GetOwnerFactionFriendshipValue
extern NiPointer<PlayerCharacter> pPlayer;
extern SettingT<GameSettingCollection> iCrimeGoldTrespass;

// src: PC_PDB_2019 0x1459d6fd0
extern TESObjectREFR* DAT_1459d6fd0;   // TESObjectREFR::pPlayerRefr

// src: modding community form types (faction 0x0E, NPC 0x2D).
enum { kFactionFormType = 0x0E, kNPCFormType = 0x2D };

// src: PC_PDB_2019 0x14030a800
bool DoorLock::IsAnOwner(Actor* apActor, bool abUseFaction) const
{
    if (pOwnershipForm && apActor)
    {
        bool bIsOwner = true;
        // Q14: a meaning-preserving def of the flag through a merge node: it keeps the flag a value the compiler reads
        // back (dil) at every return instead of folding it to a constant true.
        bIsOwner = pDoorCell != nullptr ? true : bIsOwner;
        TESBoundObject* pBaseObject = reinterpret_cast<TESObjectREFRVirtuals*>(apActor)->GetLeveledBaseObject();
        if (!pBaseObject)
        {
            pBaseObject = apActor->data.pObjectReference;
        }
        TESActorBase* pActorBase = nullptr;
        if (pBaseObject->cFormType == kNPCFormType)
        {
            pActorBase = dynamic_cast<TESActorBase*>(pBaseObject);
        }
        if (pOwnershipForm == FUN_14040bc80(apActor))
        {
            return bIsOwner;
        }
        TESFaction* pFaction = nullptr;
        if (pOwnershipForm && pOwnershipForm->cFormType == kFactionFormType)
        {
            pFaction = reinterpret_cast<TESFaction*>(pOwnershipForm);
        }
        if (!pFaction || !abUseFaction)
        {
            if (apActor == DAT_1459d6fd0)
            {
                int iTrespassGold = iCrimeGoldTrespass.uValue.i;
                int iFavor = BGSRelationship::GetRelationshipFavorPointsValue(FUN_140da4320(pPlayer), static_cast<const TESNPC*>(pBaseObject));
                if (iTrespassGold > iFavor)
                {
                    bIsOwner = true;
                }
            }
            else if (!pOwnershipGlobal || pOwnershipGlobal->fValue == 0.0f)
            {
                bIsOwner = false;
            }
        }
        if (pFaction && pActorBase)
        {
            if (pActorBase->GetFactionRank(pFaction, apActor == DAT_1459d6fd0) < iOwnershipRank)
            {
                bIsOwner = false;
                if (apActor == DAT_1459d6fd0)
                {
                    int iTrespassGold = iCrimeGoldTrespass.uValue.i;
                    if (iTrespassGold <= FUN_140eb7540(pPlayer, pFaction))
                    {
                        bIsOwner = true;
                    }
                    return bIsOwner;
                }
            }
            else
            {
                return bIsOwner;
            }
        }
        return bIsOwner;
    }
    return false;
}
