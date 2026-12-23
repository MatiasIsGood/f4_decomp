// src/f4staging/f4blk_140400000_5_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140405810
namespace f4m_140405810 {
class NiAVObject;
class BSMultiBoundRoom;
class BSPortal;
class BGSKeyword;
class TBO_InstanceData;
class TESEffectShader;
class ShaderReferenceEffect;
class TESBoundObject;
class TESObjectREFR;

// src: PC_PDB_2019 (BSReadWriteLock)
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

// src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

class BSExtraData;

// src: PC_PDB_2019 (BaseExtraList)
class BaseExtraList
{
public:
    bool HasExtra(unsigned char aucType) const;
    BSExtraData* GetExtraData(unsigned char aucType) const;

    BSExtraData* pHead;
    BSExtraData** ppTail;
    unsigned char* pPresence;
};

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    bool HasType(unsigned char aucType)
    {
        BSAutoReadLock kLock(&ExtraRWLock);
        return ExtraData.HasExtra(aucType);
    }
    BSExtraData* GetByType(unsigned char aucType)
    {
        BSAutoReadLock kLock(&ExtraRWLock);
        return ExtraData.GetExtraData(aucType);
    }
    void SetRoom(BSMultiBoundRoom* apRoom);
    void SetPortal(BSPortal* apPortal);
    float GetCurrentCharge() const;

    unsigned int uiRefCount;
    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
};

// src: PC_PDB_2019 (BSTSmartPointer<ExtraDataList,BSTSmartPointerIntrusiveRefCount>)
template <class T> class BSTSmartPointer
{
public:
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }

    T* pObject;
};

// src: PC_PDB_2019 (NiPointer<NiAVObject>)
template <class T> class NiPointer
{
public:
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (LOADED_REF_DATA)
struct LOADED_REF_DATA
{
    void* HandleList;
    NiPointer<NiAVObject> m_spData3D;
};

// src: PC_PDB_2019 (BGSObjectInstanceExtra)
class BGSObjectInstanceExtra
{
public:
    void RecreateSubsegmentDamage(const TESObjectREFR& arRef, bool abForce) const;
};

// src: PC_PDB_2019 (MagicSystem::CastingType)
namespace MagicSystem
{
enum CastingType
{
    kConstantEffect = 0,
    kFireAndForget = 1,
    kConcentration = 2,
    kScroll = 3
};
}

// src: PC_PDB_2019 (BGSReferenceEffect)
class BGSReferenceEffect
{
public:
    char pad000[0x28];
    TESEffectShader* pEffectShader;
};

// src: PC_PDB_2019 (EffectSetting)
class EffectSetting
{
public:
    char pad000[0xb0];
    TESEffectShader* pEnchantEffect;
    char pad0b8[0x88];
    BGSReferenceEffect* pEnchantVisuals;
};

// src: PC_PDB_2019 (MagicItem)
class MagicItem
{
public:
    virtual ~MagicItem();
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual void Unk040();
    virtual void Unk048();
    virtual void Unk050();
    virtual void Unk058();
    virtual void Unk060();
    virtual void Unk068();
    virtual void Unk070();
    virtual void Unk078();
    virtual void Unk080();
    virtual void Unk088();
    virtual void Unk090();
    virtual void Unk098();
    virtual void Unk0A0();
    virtual void Unk0A8();
    virtual void Unk0B0();
    virtual void Unk0B8();
    virtual void Unk0C0();
    virtual void Unk0C8();
    virtual void Unk0D0();
    virtual void Unk0D8();
    virtual void Unk0E0();
    virtual void Unk0E8();
    virtual void Unk0F0();
    virtual void Unk0F8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual void Unk198();
    virtual void Unk1A0();
    virtual void Unk1A8();
    virtual void Unk1B0();
    virtual void Unk1B8();
    virtual void Unk1C0();
    virtual void Unk1C8();
    virtual void Unk1D0();
    virtual void Unk1D8();
    virtual void Unk1E0();
    virtual void Unk1E8();
    virtual void Unk1F0();
    virtual void Unk1F8();
    virtual void Unk200();
    virtual void Unk208();
    virtual void Unk210();
    virtual void Unk218();
    virtual void Unk220();
    virtual void Unk228();
    virtual void Unk230();
    virtual void Unk238();
    virtual void Unk240();
    virtual void Unk248();
    virtual void Unk250();
    virtual void Unk258();
    virtual void Unk260();
    virtual void Unk268();
    virtual void Unk270();
    virtual void Unk278();
    virtual void Unk280();
    virtual void Unk288();
    virtual void Unk290();
    virtual void Unk298();
    virtual void Unk2A0();
    virtual void Unk2A8();
    virtual void Unk2B0();
    virtual void Unk2B8();
    virtual void Unk2C0();
    virtual void Unk2C8();
    virtual void Unk2D0();
    virtual void Unk2D8();
    virtual void Unk2E0();
    virtual void Unk2E8();
    virtual void Unk2F0();
    virtual void Unk2F8();
    virtual void Unk300();
    virtual void Unk308();
    virtual void Unk310();
    virtual void Unk318();
    virtual void Unk320();
    virtual void Unk328();
    virtual void Unk330();
    virtual void Unk338();
    virtual void Unk340();
    virtual MagicSystem::CastingType GetCastingType() const;

    EffectSetting* GetAVEffect();
};

// src: PC_PDB_2019 (EnchantmentItem)
class EnchantmentItem : public MagicItem
{
};

class TESForm;

// src: PC_PDB_2019 (TESEnchantableForm)
class TESEnchantableForm
{
public:
    static EnchantmentItem* GetFormEnchanting(TESForm* apForm, const ExtraDataList* apExtraList);
};

// src: PC_PDB_2019 (ReferenceEffect)
class ReferenceEffect
{
public:
    template <class T, class E>
    static E* InstantiateTransientHitEffect(TESObjectREFR* apTarget, T* apEffect, float afDuration, TESObjectREFR* apAggressor, bool abFaceTarget,
                                            bool abAttachToCamera, NiAVObject* apAttachRoot, bool abInterfaceEffect);
};

// src: PC_PDB_2019 (TESForm)
class TESForm
{
public:
    virtual ~TESForm();
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual void Unk040();
    virtual void Unk048();
    virtual void Unk050();
    virtual void Unk058();
    virtual void Unk060();
    virtual void Unk068();
    virtual void Unk070();
    virtual void Unk078();
    virtual void Unk080();
    virtual void Unk088();
    virtual void Unk090();
    virtual void Unk098();
    virtual void Unk0A0();
    virtual void Unk0A8();
    virtual void Unk0B0();
    virtual void Unk0B8();
    virtual void Unk0C0();
    virtual void Unk0C8();
    virtual void Unk0D0();
    virtual void Unk0D8();
    virtual void Unk0E0();
    virtual void Unk0E8();
    virtual void Unk0F0();
    virtual void Unk0F8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual void Unk198();
    virtual void Unk1A0();
    virtual void Unk1A8();
    virtual void Unk1B0();
    virtual void Unk1B8();
    virtual void Unk1C0();
    virtual void Unk1C8();
    virtual void Unk1D0();
    virtual void Unk1D8();
    virtual void Unk1E0();
    virtual void Unk1E8();
    virtual void Unk1F0();
    virtual void Unk1F8();
    virtual void Unk200();
    virtual void Unk208();
    virtual void Unk210();
    virtual void Unk218();
    virtual void Unk220();
    virtual void Unk228();
    virtual void Unk230();
    virtual void Unk238();
    virtual void Unk240();
    virtual void Unk248();
    virtual void Unk250();
    virtual void Unk258();
    virtual void Unk260();
    virtual void Unk268();
    virtual void Unk270();
    virtual void Unk278();
    virtual void Unk280();
    virtual void Unk288();
    virtual void Unk290();
    virtual void Unk298();
    virtual void Unk2A0();
    virtual void Unk2A8();
    virtual void Unk2B0();
    virtual void Unk2B8();
    virtual void Unk2C0();
    virtual void Unk2C8();
    virtual void Unk2D0();
    virtual void Unk2D8();
    virtual void Unk2E0();
    virtual void Unk2E8();
    virtual void Unk2F0();
    virtual void Unk2F8();
    virtual void Unk300();
    virtual void Unk308();
    virtual void Unk310();
    virtual void Unk318();
    virtual void Unk320();
    virtual void Unk328();
    virtual void Unk330();
    virtual void Unk338();
    virtual void Unk340();
    virtual void Unk348();
    virtual void Unk350();
    virtual void Unk358();
    virtual void Unk360();
    virtual void Unk368();
    virtual void Unk370();
    virtual void Unk378();
    virtual void Unk380();
    virtual void Unk388();
    virtual void Unk390();
    virtual void Unk398();
    virtual void Unk3A0();
    virtual void Unk3A8();
    virtual void Unk3B0();
    virtual void Unk3B8();
    virtual void Unk3C0();
    virtual void Unk3C8();
    virtual void Unk3D0();
    virtual void Unk3D8();
    virtual void Unk3E0();
    virtual void Unk3E8();
    virtual void Unk3F0();
    virtual void Unk3F8();
    virtual void Unk400();
    virtual void Unk408();
    virtual void Unk410();
    virtual void Unk418();
    virtual bool DetachHavok(NiAVObject* ap3D);
    virtual void Unk428();
    virtual void Unk430();
    virtual void Unk438();
    virtual void Unk440();
    virtual void Unk448();
    virtual void Unk450();
    virtual void Unk458();
    virtual NiAVObject* Get3D() const;

    void* SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

// The handle object, event sinks and animation graph holder of a reference.
class TESObjectREFRBases
{
public:
    virtual ~TESObjectREFRBases();

    char pad028[0x28];
};

// src: PC_PDB_2019 (IKeywordFormBase)
class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
};

// src: PC_PDB_2019 (OBJ_REFR)
struct OBJ_REFR
{
    float Angle[4];
    float Location[4];
    TESBoundObject* pObjectReference;
};

// src: PC_PDB_2019 (TESObjectREFR)
class TESObjectREFR : public TESForm, public TESObjectREFRBases, public IKeywordFormBase
{
public:
    void Set3DSimple(NiAVObject* ap3D, bool abQueue3DTasks);
    void Set3DVerySimple(NiAVObject* ap3D);

protected:
    void NotifyObstacleManagerOn3DChange(NiAVObject* ap3D);
    void UpdateDynamicNavmesh(bool abHas3D);

public:
    char pad058[0x60];
    void* pParentCell;
    OBJ_REFR data;
    char pad0e8[0x8];
    LOADED_REF_DATA* pLoadedData;
    void* pInventoryList;
    BSTSmartPointer<ExtraDataList> spExtraList;
};

// src: PC_PDB_2019 (TaskQueueInterface)
class TaskQueueInterface
{
public:
    void QueueHavokDetach(TESObjectREFR* apRef);
    void QueueAttachEnchantmentVisuals(TESObjectREFR* apRef);
};

namespace PowerArmor
{
void HandleFurniture3DLoad(TESObjectREFR& arRef);
}

// PowerArmor::GetPipboyLightOverrideKeyword.
BGSKeyword* FUN_1401e29d0();

// The room and portal markers.
extern TESBoundObject* DAT_1459d6f00;
extern TESBoundObject* DAT_1459d6f08;
extern TaskQueueInterface* DAT_145ac64f0;
// The length of the enchantment shader.
extern const float DAT_142c4b1f0;
// The reference whose 3D is being set up on this thread, and that 3D.
extern __declspec(thread) TESObjectREFR* DAT_146a8c720;
extern __declspec(thread) NiAVObject* DAT_146a8c718;

// src: PC_PDB_2019 0x140405810
void TESObjectREFR::Set3DSimple(NiAVObject* ap3D, bool abQueue3DTasks)
{
    NotifyObstacleManagerOn3DChange(ap3D);
    if (!ap3D)
    {
        if (data.pObjectReference == DAT_1459d6f00)
            spExtraList->SetRoom(0);
        else if (data.pObjectReference == DAT_1459d6f08)
            spExtraList->SetPortal(0);
    }

    NiAVObject* pOld3D = 0;
    if (this == DAT_146a8c720)
        pOld3D = DAT_146a8c718;
    else if (pLoadedData)
        pOld3D = pLoadedData->m_spData3D;
    if (pOld3D && pOld3D != ap3D)
    {
        if (abQueue3DTasks)
            DAT_145ac64f0->QueueHavokDetach(this);
        else
            DetachHavok(0);
    }

    Set3DVerySimple(ap3D);
    UpdateDynamicNavmesh(ap3D != 0);

    if (abQueue3DTasks)
    {
        DAT_145ac64f0->QueueAttachEnchantmentVisuals(this);
    }
    else if (Get3D())
    {
        EnchantmentItem* pEnchantment = TESEnchantableForm::GetFormEnchanting(reinterpret_cast<TESForm*>(data.pObjectReference), spExtraList);
        if (pEnchantment && (pEnchantment->GetCastingType() == MagicSystem::kConstantEffect || spExtraList->GetCurrentCharge() != 0.0f))
        {
            EffectSetting* pEffect = pEnchantment->GetAVEffect();
            if (pEffect)
            {
                TESEffectShader* pShader = pEffect->pEnchantVisuals ? pEffect->pEnchantVisuals->pEffectShader : pEffect->pEnchantEffect;
                if (pShader)
                    ReferenceEffect::InstantiateTransientHitEffect<TESEffectShader, ShaderReferenceEffect>(this, pShader, DAT_142c4b1f0, 0, false, false, 0, false);
            }
        }
    }

    if (spExtraList->HasType(0x35))
    {
        BGSObjectInstanceExtra* pInstance = reinterpret_cast<BGSObjectInstanceExtra*>(spExtraList->GetByType(0x35));
        if (pInstance)
            pInstance->RecreateSubsegmentDamage(*this, false);
    }

    if (ap3D && HasKeyword(FUN_1401e29d0(), 0))
        PowerArmor::HandleFurniture3DLoad(*this);
}
}   // namespace f4m_140405810
