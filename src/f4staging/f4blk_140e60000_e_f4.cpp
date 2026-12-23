// src/f4staging/f4blk_140e60000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "TESForm.h"
#include "MemoryManager.h"
#include "BSTArray.h"

// @f4 0x140e6e8c0
namespace f4m_140e6e8c0 {
extern int DAT_1438cce00;struct Allocator{void FUN_141b0f450(int*);void* FUN_141b0efd0(size_t,unsigned,bool);};extern Allocator DAT_1438cc980;
inline void* Allocate(size_t n){if(DAT_1438cce00!=2)DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);return DAT_1438cc980.FUN_141b0efd0(n,0,false);}
class TESForm{public:virtual void Delete();};class BGSEquipSlot:public TESForm{};TESForm* FUN_140152c90(unsigned);
class BGSLoadFormBuffer{public:void FUN_140d06bc0(unsigned*);void FUN_140d06e20(void*,unsigned,unsigned);};class EquippedItem;
struct Instance{void* base;void* extra;void FUN_1402f8100(BGSLoadFormBuffer*);};struct Index{unsigned value;void FUN_1402abb70(BGSLoadFormBuffer*);};
class EquippedWeaponData{public:virtual void Delete();virtual void Release();virtual void Save();virtual void Load(BGSLoadFormBuffer*,EquippedItem*);long count;unsigned unk0c;
unsigned long long unk10;unsigned long long unk18;unsigned long long unk20;unsigned long long unk28;unsigned long long unk30;unsigned long long unk38;unsigned long long unk40;unsigned long long unk48;unsigned long long unk50;unsigned long long unk58;unsigned long long unk60;unsigned long long unk68;unsigned long long unk70;unsigned long long unk78;unsigned long long unk80;unsigned long long unk88;unsigned long long unk90;unsigned long long unk98;unsigned long long unka0;EquippedWeaponData();static void* operator new(size_t n){return Allocate(n);}};
extern unsigned DAT_145ac7a04,DAT_145ac7a00;extern char DAT_142d42780[];void FUN_141b10470(unsigned*,const char*,unsigned,bool);
class EquippedItem{public:Instance item;BGSEquipSlot* slot;Index index;EquippedWeaponData* data;void LoadGame(BGSLoadFormBuffer*);};
// src: PC_PDB_2019 0x140e6e8c0
void EquippedItem::LoadGame(BGSLoadFormBuffer* b){item.FUN_1402f8100(b);unsigned formid=0;b->FUN_140d06bc0(&formid);slot=dynamic_cast<BGSEquipSlot*>(FUN_140152c90(formid));index.FUN_1402abb70(b);unsigned type=0;b->FUN_140d06e20(&type,4,4);if(type){unsigned crc;if(!(DAT_145ac7a04&1)){DAT_145ac7a04|=1;unsigned generated;FUN_141b10470(&generated,DAT_142d42780,0,false);crc=generated;DAT_145ac7a00=crc;}else crc=DAT_145ac7a00;EquippedWeaponData* created=0;if(type==crc)created=new EquippedWeaponData;EquippedWeaponData* old=data;if(old!=created){if(created)_InterlockedIncrement(&created->count);data=created;if(old&&!_InterlockedDecrement(&old->count))old->Release();}data->Load(b,this);}}
}   // namespace f4m_140e6e8c0

// @f4 0x140e6eaf0
namespace f4m_140e6eaf0 {
extern uint32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
BSTArrayHeapAllocator* FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
BSTArrayBase* FUN_141b10d00(BSTArrayBase* base);

extern volatile long DAT_145c08e70;  // live NiRefObject count

class NiRefObject
{
public:
    NiRefObject() : uiRefCount(0) { _InterlockedIncrement(&DAT_145c08e70); }
    virtual ~NiRefObject();

    uint32_t uiRefCount;
};

class EquippedItemData : public NiRefObject
{
public:
    virtual ~EquippedItemData();
};

class Actor;
class TESAmmo;
class MuzzleFlash;
class NiAVObject;
class QueuedFile;
class BSCloneReserver;
class BGSSoundKeywordMapping;

class BGSAimModel : public TESForm
{
public:
    struct Data
    {
        float fMinConeDegrees;
    };

    Data AimModelData;  // +0x20
};

class AimModel
{
public:
    void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return DAT_1438cc980.Allocate(size, 0, false);
    }
    void operator delete(void* memory);

    AimModel(Actor& arActor, const BGSAimModel::Data& arData);

    // Members not modelled yet; the object is 0xa0 bytes.
    uint64_t unk0;
    uint64_t unk8;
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
};

class TBO_InstanceData;

class BGSObjectInstance
{
public:
    TESForm* pObject;
    TBO_InstanceData* pInstanceData;
};

class TESObjectWEAP
{
public:
    struct InstanceData
    {
        uint64_t unk0;
        uint64_t unk8;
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
        BGSAimModel* pAimModel;  // +0x88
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
        uint32_t unk130;
        uint8_t unk134;
        uint8_t unk135;
        uint8_t unk136;
        uint8_t eType;  // +0x137
    };

    // Base classes not modelled yet; weaponData starts at +0x198.
    uint64_t unk0;
    uint64_t unk8;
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
    InstanceData weaponData;  // +0x198
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
public:
    T* GetObject() const { return (T*)pObject; }
    typename T::InstanceData* GetInstanceData() const { return (typename T::InstanceData*)pInstanceData; }
};

class BGSEquipIndex
{
public:
    uint32_t uiIndex;
};

enum ATTACK_STATE_ENUM
{
    ATTACK_STATE_NONE = 0
};

template <class T>
class NiPointer
{
public:
    NiPointer() : pObject(0) {}

    T* pObject;
};

class BSSoundHandle
{
public:
    BSSoundHandle() : uiSoundID(0xffffffff), bAssumeSuccess(false), eState(0) {}

    uint32_t uiSoundID;
    bool bAssumeSuccess;
    uint8_t eState;
};

template <class T, class Allocator>
class BSTArray
{
public:
    BSTArray()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }

    Allocator allocator;
    BSTArrayBase base;
};

struct FireLocationEntry;

class EquippedWeaponData : public EquippedItemData
{
public:
    EquippedWeaponData(Actor* apActor, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, BGSEquipIndex aEquipIndex);
    virtual ~EquippedWeaponData();

    void PreloadWeapon(Actor* apActor, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon);
    void SetupFireSounds(const Actor& arActor, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon);
    void GenerateFireLocationData(const Actor& arActor, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, BGSEquipIndex aEquipIndex);

    TESAmmo* pAmmo;  // +0x10
    uint32_t uiAmmoCount;  // +0x18
    AimModel* pAimModel;  // +0x20
    MuzzleFlash* pMuzzleFlash;  // +0x28
    NiAVObject* pFireNode;  // +0x30
    ATTACK_STATE_ENUM eAttackState;  // +0x38
    BSTArray<FireLocationEntry, BSTArrayHeapAllocator> FireLocationArray;  // +0x40
    NiPointer<QueuedFile> spWeaponPreload;  // +0x58
    NiPointer<QueuedFile> spProjectilePreload;  // +0x60
    NiPointer<BSCloneReserver> spReserveProjectileClones;  // +0x68
    BSSoundHandle hIdleSound;  // +0x70
    BSSoundHandle hAttackSound;  // +0x78
    BSSoundHandle hReverbSound;  // +0x80
    BSSoundHandle hPrevAttack;  // +0x88
    BSSoundHandle hPrevReverb;  // +0x90
    const BGSSoundKeywordMapping* pAttackSoundData;  // +0x98
    bool bReverbSoundIsTail;  // +0xa0
};

class BGSAimModelStandIn;

// src: PC_PDB_2019 0x140e6eaf0
EquippedWeaponData::EquippedWeaponData(Actor* apActor, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, BGSEquipIndex aEquipIndex)
    : pAmmo(0), uiAmmoCount(0), pAimModel(0), pMuzzleFlash(0), pFireNode(0), eAttackState(ATTACK_STATE_NONE),
      pAttackSoundData(0), bReverbSoundIsTail(false)
{
    TESObjectWEAP::InstanceData* pData = arWeapon.GetInstanceData();
    BGSAimModel* pAimModelForm = pData ? pData->pAimModel : arWeapon.GetObject()->weaponData.pAimModel;
    pAimModel = pAimModelForm ? new AimModel(*apActor, pAimModelForm->AimModelData) : 0;
    PreloadWeapon(apActor, arWeapon);
    SetupFireSounds(*apActor, arWeapon);
    uint8_t eType = arWeapon.GetObject()->weaponData.eType;
    if (eType == 10 || eType == 11)
        GenerateFireLocationData(*apActor, arWeapon, aEquipIndex);
}
}   // namespace f4m_140e6eaf0
